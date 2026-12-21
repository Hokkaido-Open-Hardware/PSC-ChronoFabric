"""Run both RV32 shell images with synthetic cycle reads. No performance claims."""
from pathlib import Path
import re
import subprocess

from unicorn import Uc, UC_ARCH_RISCV, UC_MODE_RISCV32, UC_HOOK_CODE, UC_HOOK_INTR
from unicorn import riscv_const as reg

ROOT = Path(__file__).resolve().parents[1]
BASE = 0x400000


def check(board, hz, cpu, memory, case):
    build = ROOT / "build" / board
    names = subprocess.check_output(
        ["riscv64-unknown-elf-nm", build / "user.elf"], text=True
    )
    symbols = {name: int(addr, 16) for addr, name in
               re.findall(r"^([0-9a-f]+) . (\w+)$", names, re.M)}
    uc = Uc(UC_ARCH_RISCV, UC_MODE_RISCV32)
    uc.mem_map(BASE, 0x100000)
    uc.mem_write(BASE, (build / "shell.bin").read_bytes())
    uc.reg_write(reg.UC_RISCV_REG_PRIV, 0)
    if case == "bad_crc":
        # Corrupt only the emulated validation reference, never the ELF.
        addr = symbols["list_known_crc"] + 4 * 2
        assert uc.mem_read(addr, 2) == bytes.fromhex("c1 e3")
        uc.mem_write(addr, b"\x00\x00")

    rx = bytearray(b"help\rcoremark extra\rcoremark\rhello\r")
    output = bytearray()
    measured = False

    def console(machine, cause, _):
        assert cause == 8 and not measured, (cause, "syscall during measurement")
        service = machine.reg_read(reg.UC_RISCV_REG_A3)
        if service == 1:
            output.append(machine.reg_read(reg.UC_RISCV_REG_A0))
            if not rx and output.endswith(b"PSC_OS>"):
                machine.emu_stop()
        elif service == 3:
            machine.reg_write(reg.UC_RISCV_REG_A0, rx.pop(0))
        else:
            assert service == 50, service
            machine.reg_write(reg.UC_RISCV_REG_A0, 3)

    uc.hook_add(UC_HOOK_INTR, console)
    # Force a split read to retry, then wrap the full 64-bit counter. The
    # AE350 performance interval also crosses two low-word rollovers.
    durations = {
        "ok": [6 * hz, 9 * hz, 25 * hz // 2, 6 * hz, 10 * hz],
        "stopped": [0],
        "short": [9 * hz] * 4,
        "bad_crc": [10 * hz, 10 * hz],
    }[case]
    reads = []
    for duration in durations:
        start = (1 << 64) - 100
        end = (start + duration) % (1 << 64)
        reads.extend([0xfffffffe, 0, 0xffffffff,
                      start >> 32, start & 0xffffffff, start >> 32,
                      end >> 32, end & 0xffffffff, end >> 32])

    def counter(machine, pc, size, _):
        nonlocal measured
        insn = int.from_bytes(machine.mem_read(pc, 4), "little")
        assert insn >> 20 in (0xc80, 0xc00)
        measured = not (pc == symbols["stop_time"] + 8)
        machine.reg_write(reg.UC_RISCV_REG_X0 + ((insn >> 7) & 31), reads.pop(0))
        machine.reg_write(reg.UC_RISCV_REG_PC, pc + size)

    for func in ("start_time", "stop_time"):
        pc = symbols[func]
        uc.hook_add(UC_HOOK_CODE, counter, begin=pc, end=pc + 8)
    uc.emu_start(BASE, 0, timeout=30_000_000)
    text = output.decode()
    assert not rx and not reads and "Hello world from shell!" in text, text
    assert "coremark (2 KB" in text and "usage: coremark" in text
    assert f"CPU: {cpu}\n" in text and f"(configured): {hz} Hz" in text
    assert f"Code, stack, static data: {memory}" in text
    assert "Compiler version:" in text and "-march=rv32im_zicsr_zifencei" in text
    if case == "ok":
        assert "CRC: PASS (list 0xe714, matrix 0x1fd7, state 0x8e3a" in text, text
        assert "CRC: PASS (list 0xe3c1, matrix 0x0747, state 0x8d84" in text, text
        assert f"Iterations: 27\nTotal CPU cycles: {25*hz//2}\nTotal time: 12.500000 s" in text
        assert "Iterations: 20\n" in text and "Total time: 10.000000 s" in text
        assert "CoreMark (Iterations/sec): 2.160\n" in text
        assert f"CoreMark/MHz: {2.16e6/hz:.6f}\n" in text
    else:
        assert "score invalid" in text and "CoreMark/MHz" not in text, text
        assert {"stopped": "did not advance", "short": "10 second minimum",
                "bad_crc": "CRC: FAIL"}[case] in text, text
    print(f"PASS {board} {case} (synthetic counter)")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Enable Python assertions")
    for profile in [("tang138k", 800_000_000, "AE350", "DDR3"),
                    ("tang20k", 60_000_000, "PSC CPU_V1", "SDRAM")]:
        for mode in ("ok", "stopped", "short", "bad_crc"):
            check(*profile, mode)
