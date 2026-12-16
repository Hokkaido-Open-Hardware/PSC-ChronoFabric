import os
from pathlib import Path

import cocotb
from cocotb.clock import Clock
from cocotb.triggers import FallingEdge, RisingEdge, Timer, with_timeout


@cocotb.test()
async def run_design(dut):
    work = Path(os.environ["FPGA_WORK"])
    image = Path(os.environ["FPGA_IMAGE"])
    soc = dut.u_chip.u_soc
    dut.rst.value = 1
    await Timer(1, unit="ns")
    rom = soc.u_bt_rom.u_test_rom.Test_rom
    words = image.read_text().splitlines()
    assert len(words) <= len(rom), "firmware exceeds boot ROM capacity"
    for index, word in enumerate(words):
        rom[index].value = int(word, 16)
    cocotb.start_soon(Clock(dut.clock, 10, unit="ns").start())
    dut.PLE_CLK.value = 0
    await Timer(500, unit="ns")
    dut.rst.value = 0

    ticks = int(os.environ["TICKS"])
    stride = int(os.environ["OUTPUT_WORDS"])
    period = int(os.environ["PLE_CLK_PERIOD_NS"])
    assert period >= 40, "PLE_CLK must span main-clock samples"
    edges = 0
    outputs = 0

    async def drive_clock():
        nonlocal edges
        for tick in range(ticks):
            assert outputs == tick * stride, f"CPU missed PLE_CLK deadline at tick {tick}"
            edges += 1
            dut.PLE_CLK.value = 1
            await Timer(period // 2, unit="ns")
            dut.PLE_CLK.value = 0
            await Timer(period - period // 2, unit="ns")

    async def observe():
        nonlocal outputs
        clock_task = None
        with (work / "trace.log").open("w") as trace:
            while True:
                await RisingEdge(soc.mmio_valid)
                addr = int(soc.mmio_addr.value)
                if not int(soc.mmio_rw.value):
                    if addr == 0x1000c008 and clock_task is None:
                        clock_task = cocotb.start_soon(drive_clock())
                    continue
                if addr == 0x10001000 and int(soc.mmio_wdata.value) == 0xee01:
                    assert edges == ticks and outputs == ticks * stride
                    await clock_task
                    return
                if addr == 0x1000c000:
                    assert edges == outputs // stride + 1, "GPIO write outside its PLE_CLK cycle"
                    await RisingEdge(soc.mmio_wready_ple_gpio)
                    await FallingEdge(dut.clock)
                    print(f"{int(dut.PLE_GPIO.value):08x}", file=trace)
                    outputs += 1

    await with_timeout(observe(), 50 + (period * ticks // 1_000_000), "ms")
