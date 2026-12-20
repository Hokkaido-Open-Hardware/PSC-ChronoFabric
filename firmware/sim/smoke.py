"""Run the SPI image on Unicorn RV32 with the PSC EXTS, GPIO UART and SD RTL."""
from contextlib import contextmanager
from pathlib import Path
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_RISCV, UC_MODE_RISCV32, UC_PROT_READ, UC_PROT_EXEC
from unicorn import UC_HOOK_MEM_FETCH_UNMAPPED, UC_HOOK_MEM_READ_UNMAPPED
from ae350_cache import model_mcache_ctl

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT.parent / "hardware/sim/python_tool"))
import make_sdcard

XIP = 0x80000000
ENTRY = 0x00200000
BANNER = b"PSC-ChronoFabric: SD payload running in DDR3"


def run(sd, flash, code, capture, bad_crc=0):
    cpu = Uc(UC_ARCH_RISCV, UC_MODE_RISCV32)
    pages = []

    def fetch(uc, access, address, size, value, _):
        page = address & ~4095
        offset = page - XIP
        if not 0 <= offset < len(code):
            return False
        print(f"{page:08x}", file=flash.stdin, flush=True)
        data = bytes.fromhex(flash.stdout.readline())
        assert data == code[offset:offset + 4096].ljust(4096, b"\xff"), hex(page)
        uc.mem_map(page, 4096, UC_PROT_READ | UC_PROT_EXEC)
        uc.mem_write(page, data)
        pages.append(hex(page))
        return True

    cpu.hook_add(UC_HOOK_MEM_FETCH_UNMAPPED | UC_HOOK_MEM_READ_UNMAPPED, fetch)
    cpu.mem_map(0x10000, 0x10000)
    cpu.mem_map(ENTRY, 0x200000)
    # Synthetic values exercise each enable bit and preservation of bit 11.
    initial = {0: 0x801, 2: 0x802, 3: 0x803}[bad_crc]
    model_mcache_ctl(cpu, XIP, code, initial)

    uart = bytearray()
    leds = []
    reads = []
    words = lba = edges = card_reads = 0

    def transfer(offset, write=False, value=0):
        nonlocal edges, card_reads
        address = 0xe8000000 + offset
        print(f"{int(write)} {address:08x} {value:08x}", file=sd.stdin, flush=True)
        line = sd.stdout.readline()
        data, clocks, count = line.split()
        edges, card_reads = int(clocks), int(count)
        return int(data, 16)

    def write(uc, offset, size, value, _):
        nonlocal lba, words
        assert size == 4
        if offset == 0x4000:
            leds.append(value)
            if BANNER in uart:
                uc.emu_stop()
            return
        if offset == 0:
            uart.append(value)
            if b"bootloader panic" in uart and value == 10:
                uc.emu_stop()
        elif offset == 0x6004:
            lba = value
        elif offset == 0x6008 and value == 2:
            reads.append(lba)
            words = 0
        transfer(offset, True, value)

    def read(uc, offset, size, _):
        nonlocal words
        assert size == 4
        data = transfer(offset)
        if offset == 0x6000:
            words += 1
        elif offset == 0x6008 and words == 128 and len(reads) <= bad_crc:
            # Corrupt only the CRC field returned to software after draining the FIFO.
            data ^= 1 << 16
        return data

    cpu.mmio_map(0xe8000000, 65536, read, None, write, None)
    cpu.emu_start(XIP, 0, count=30_000_000)
    # Drain the last frame, then compare MMIO writes with the actual 8N1 stream.
    for _ in range(2048):
        status = transfer(8)
        if not status & 0x11:
            break
    else:
        raise AssertionError("GPIO UART TX timeout")
    assert uart.startswith(b"PSC-ChronoFabric / Tang Mega 138K / AE350\r\n"), uart
    assert (f"mcache_ctl before clear=0x{initial:08x} IC_EN={initial & 1} "
            f"DC_EN={(initial >> 1) & 1}\r\n").encode() in uart, uart
    assert b"mcache_ctl after clear=0x00000800 IC_EN=0 DC_EN=0\r\n" in uart, uart
    assert capture.read_bytes() == uart, (capture.read_bytes(), uart)
    # With RX unread, the loopback must retain the first byte until read.
    assert status & 2 and transfer(4) == uart[0] and not transfer(8) & 2
    assert edges > 0 and card_reads == len(reads), (edges, card_reads, reads, uart)
    assert leds and leds[0] == 1, uart
    assert uart.count(b"CRC NG") == bad_crc, uart
    if bad_crc == 3:
        assert reads == [0, 0, 0] and b"CRC FAILED" in uart and leds[-1] == 63, uart
        assert b"JUMP TO" not in uart
    else:
        assert reads[:bad_crc + 1] == [0] * (bad_crc + 1)
        assert b"JUMP TO 00200000" in uart and BANNER in uart and leds == [1, 1], uart
        payload = (ROOT / "payload/build/payload.bin").read_bytes()
        assert cpu.mem_read(ENTRY, len(payload)) == payload
    print(f"PASS: SPI pages={pages}, {bad_crc} CRC errors, SD reads={reads}, SD SCK edges={edges}, "
          f"GPIO UART={len(uart)} bytes, LEDs={leds}")


@contextmanager
def simulator(command, cwd):
    with subprocess.Popen(command, cwd=cwd, stdin=subprocess.PIPE,
                          stdout=subprocess.PIPE, text=True) as process:
        try:
            yield process
        finally:
            process.stdin.close()
            try:
                status = process.wait(timeout=10)
            except subprocess.TimeoutExpired:
                process.kill()
                raise
        if status:
            raise subprocess.CalledProcessError(status, command)


def main():
    if not __debug__:
        raise RuntimeError("Smoke tests require Python assertions")
    with tempfile.TemporaryDirectory(dir=ROOT / "build") as tmp:
        path = Path(tmp) / "sdcard/sdcard.img"
        data = (ROOT / "payload/build/KERNEL.MEM").read_bytes()
        make_sdcard.build(path, [data], [b"KERNEL  MEM"])
        make_sdcard.export_hex(path)
        code = (ROOT / "build/ae350_fw.bin").read_bytes()
        (Path(tmp) / "flash.hex").write_text("@600000\n" + code.hex("\n") + "\n")
        with simulator(["vvp", ROOT / "build/spi_read.vvp"], tmp) as flash:
            for failures in (0, 2, 3):
                with simulator([ROOT / "build/sd/Vsd_tb"], tmp) as sd:
                    run(sd, flash, code, Path(tmp) / "gpio_uart.bin", failures)


if __name__ == "__main__":
    main()
