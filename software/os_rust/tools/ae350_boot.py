"""Exercise the Tang 138K Flash image and both SD images with Unicorn 2.1.4.

Unicorn executes the guest page tables, mret, sret and both trap handlers.
The harness supplies EXTS devices and the trap entry state for ECALL.
"""
import binascii
from pathlib import Path
import sys
import tempfile

from unicorn import Uc, UC_ARCH_RISCV, UC_MODE_RISCV32, UC_HOOK_CODE, UC_HOOK_INTR
from unicorn import riscv_const as reg

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "build/tang138k"
XIP = 0x80000000
sys.path.insert(0, str(ROOT.parents[1] / "hardware/sim/python_tool"))
sys.path.insert(0, str(ROOT.parents[1] / "firmware/sim"))
import make_sdcard
from ae350_cache import model_mcache_ctl


def ecall(cpu, cause, _):
    # Unicorn reports ECALL with PC already advanced and does not vector it.
    pc = cpu.reg_read(reg.UC_RISCV_REG_PC) - 4
    priv = cpu.reg_read(reg.UC_RISCV_REG_PRIV)
    # Unicorn 2.1.4 also reports 8 for an S-mode ECALL. Check the actual
    # instruction in the identity-mapped kernel before deriving scause/mcause.
    if priv == 1 and cause == 8:
        assert cpu.mem_read(pc, 4) == bytes.fromhex("73 00 00 00")
        cause = 9
    assert (cause, priv) in ((8, 0), (9, 1)), (cause, priv, hex(pc))
    cpu.reg_write(reg.UC_RISCV_REG_PRIV, 3)
    delegated = cpu.reg_read(reg.UC_RISCV_REG_MEDELEG) & (1 << cause)
    assert bool(delegated) == (cause == 8)
    assert cpu.reg_read(reg.UC_RISCV_REG_SATP) >> 31
    if delegated:
        status = cpu.reg_read(reg.UC_RISCV_REG_SSTATUS)
        cpu.reg_write(reg.UC_RISCV_REG_SSTATUS, (status & ~0x122) | ((status & 2) << 4))
        cpu.reg_write(reg.UC_RISCV_REG_SEPC, pc)
        cpu.reg_write(reg.UC_RISCV_REG_SCAUSE, cause)
        cpu.reg_write(reg.UC_RISCV_REG_STVAL, 0)
        vector = cpu.reg_read(reg.UC_RISCV_REG_STVEC)
        cpu.reg_write(reg.UC_RISCV_REG_PRIV, 1)
    else:
        assert cpu.reg_read(reg.UC_RISCV_REG_A7) == 7  # supervisor warm restart
        status = cpu.reg_read(reg.UC_RISCV_REG_MSTATUS)
        cpu.reg_write(reg.UC_RISCV_REG_MSTATUS, (status & ~0x1888) | 0x800 | ((status & 8) << 4))
        cpu.reg_write(reg.UC_RISCV_REG_MEPC, pc)
        cpu.reg_write(reg.UC_RISCV_REG_MCAUSE, cause)
        cpu.reg_write(reg.UC_RISCV_REG_MTVAL, 0)
        vector = cpu.reg_read(reg.UC_RISCV_REG_MTVEC)
    assert 0x200000 <= vector < 0x400000 and vector % 4 == 0
    cpu.reg_write(reg.UC_RISCV_REG_PC, vector)


def model_kernel_cache(cpu, ctl):
    # Unicorn lacks mcache_ctl. Match the exact M-mode instructions in the
    # loaded kernel, leave fence.i to the CPU, and retain state across exit.
    kernel = (BUILD / "kernel.bin").read_bytes()
    sequence = bytes.fromhex("73 70 a1 7c  73 e0 a0 7c  0f 10 00 00  f3 25 a0 7c")
    start = 0x200000 + kernel.index(sequence)

    def access(uc, pc, size, _):
        nonlocal ctl
        assert uc.reg_read(reg.UC_RISCV_REG_PRIV) == 3
        if pc == start:
            assert uc.mem_read(pc, len(sequence)) == sequence
            ctl &= ~2
        elif pc == start + 4:
            ctl |= 1
        else:
            uc.reg_write(reg.UC_RISCV_REG_A1, ctl)
        uc.reg_write(reg.UC_RISCV_REG_PC, pc + 4)

    for offset in (0, 4, 12):
        cpu.hook_add(UC_HOOK_CODE, access, begin=start + offset, end=start + offset)


def run(disk, missing_user=False):
    cpu = Uc(UC_ARCH_RISCV, UC_MODE_RISCV32)
    cpu.mem_map(0, 0x1000000)
    cpu.mem_map(XIP, 0x200000)
    fw = (ROOT.parents[1] / "firmware/build/ae350_fw.bin").read_bytes()
    cpu.mem_write(XIP, fw)
    initial = 0x803 if missing_user else 0
    model_mcache_ctl(cpu, XIP, fw, initial)
    model_kernel_cache(cpu, initial & ~3)
    cpu.hook_add(UC_HOOK_INTR, ecall)
    commands = b"hello\rfat32_ls\rprimes 10\rrun HELLO.ELF\rexit\rhello\r"
    rx = bytearray(commands)
    output = bytearray()
    lba = 0
    position = 0
    pending = False
    crc = 0
    block = b""

    def write(uc, offset, size, value, _):
        nonlocal lba, position, block, pending, crc
        assert size == 4 and uc.reg_read(reg.UC_RISCV_REG_PRIV) != 0
        if offset == 0:
            output.append(value)
            if (output.endswith(b"PSC_OS>") and not rx) or output.endswith(b"USER.MEM load failed"):
                uc.emu_stop()
        elif offset == 0x6004:
            lba = value
        elif offset == 0x6008:
            assert value in (1, 2, 4)
            pending = value == 2
            if pending:
                disk.seek(lba * 512)
                block = disk.read(512)
                assert len(block) == 512
                crc = binascii.crc_hqx(block, 0)
                position = 0
        else:
            assert offset == 0x4000, hex(offset)  # LED

    def read(uc, offset, size, _):
        nonlocal position, pending
        assert size == 4 and uc.reg_read(reg.UC_RISCV_REG_PRIV) != 0
        if offset == 8:
            return 2 if rx else 0
        if offset == 4:
            return rx.pop(0)
        if offset == 0x1000:
            return 3  # switches released
        if offset == 0x6008:
            if pending:
                pending = False
                return 0
            return 4 | (crc << 16)
        assert offset == 0x6000 and position < 512, (hex(offset), position)
        position += 4
        return int.from_bytes(block[position - 4:position], "little")

    cpu.mmio_map(0xe8000000, 65536, read, None, write, None)
    try:
        cpu.emu_start(XIP, 0, timeout=60_000_000)
    finally:
        print(output.decode(errors="replace"))
    for stage, ctl in (("before", initial), ("after", initial & ~3)):
        line = (f"mcache_ctl {stage} clear=0x{ctl:08x} IC_EN={ctl & 1} "
                f"DC_EN={(ctl >> 1) & 1}\r\n")
        assert output.count(line.encode()) == 1
    expected = (initial & ~3) | 1
    report = f"mcache_ctl before S-mode=0x{expected:08x} IC_EN=1 DC_EN=0\n".encode()
    assert output.count(report + b"PSC-OS Rust / Tang Mega 138K / AE350 S-mode") == (1 if missing_user else 2)
    if missing_user:
        assert b"FAT32: find failed" in output and b"USER.MEM load failed" in output
        assert b"kernel panic" in output and b"PSC_OS>" not in output
        print("PASS missing USER.MEM stopped before U-mode")
        return
    assert not rx and output.count(b"PSC_OS>") == commands.count(b"\r") + 1
    assert output.count(b"Hello world from shell!") == 2
    assert output.count(b"AE350 S-mode") == output.count(b"KERNEL: USER.MEM loaded") == 2
    assert b"KERNEL.MEM " in output and b"USER.MEM " in output
    assert b"total primes: 4 (0..10)" in output
    assert b"Hello from PSC-ONE ELF C++!" in output and b"run: exit 0" in output
    print("PASS Tang 138K RV32 XIP, FAT32, Sv32 shell, ELF and warm restart")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Enable Python assertions")
    with tempfile.TemporaryDirectory(dir=BUILD) as tmp:
        path = Path(tmp) / "sdcard.img"
        make_sdcard.build(path, [(BUILD / name).read_bytes() for name in
                                 ("KERNEL.MEM", "USER.MEM", "HELLO.ELF")],
                          (*make_sdcard.NAMES, b"HELLO   ELF"))
        with path.open("rb") as image:
            run(image)
        make_sdcard.build(path, [(BUILD / "KERNEL.MEM").read_bytes()], (b"KERNEL  MEM",))
        with path.open("rb") as image:
            run(image, missing_user=True)
