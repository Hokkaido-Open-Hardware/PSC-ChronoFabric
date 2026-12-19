import os
from pathlib import Path

import cocotb
from cocotb.clock import Clock
from cocotb.triggers import Event, FallingEdge, RisingEdge, Timer, with_timeout


@cocotb.test()
async def run_design(dut):
    work = Path(os.environ["FPGA_WORK"])
    image = Path(os.environ["FPGA_IMAGE"])
    soc = dut.u_chip.u_soc
    assert len(dut.PLE_GPIO) == 32, "simulation requires the full GPIO word"
    dut.rst.value = 1
    await Timer(1, unit="ns")
    rom = soc.u_bt_rom.u_test_rom.Test_rom
    words = image.read_text().splitlines()
    assert len(words) <= len(rom), "firmware exceeds boot ROM capacity"
    for index, word in enumerate(words):
        rom[index].value = int(word, 16)
    if hasattr(dut, "clock_RISCV"):
        from cocotb_tb.cpu.tang138k_clocks import start_clocks
        await start_clocks(dut)
    else:
        mhz = int(os.getenv("FPGA_SIM_CLK_MHZ", "100"))
        period_ps, remainder = divmod(1_000_000, mhz)
        assert not remainder and period_ps % 2 == 0, "CPU half-period must be an integer number of ps"
        dut._log.info("CPU_V1 clock: %d MHz (%d ps)", mhz, period_ps)
        cocotb.start_soon(Clock(dut.clock, period_ps, unit="ps").start())
    dut.PLE_CLK.value = 0
    await Timer(500, unit="ns")
    dut.rst.value = 0

    ticks = int(os.environ["TICKS"])
    stride = int(os.environ["OUTPUT_WORDS"])
    fixed_period = os.getenv("PLE_CLK_PERIOD_NS")
    period = int(fixed_period) if fixed_period else 20_000
    assert period >= 40, "PLE_CLK must span main-clock samples"
    clock_mode = "fixed period" if fixed_period else "minimum period; wait for each tick's output"
    dut._log.info("PLE_CLK: %d ns (%s)", period, clock_mode)
    edges = 0
    outputs = 0
    tick_done = Event()

    async def drive_clock():
        nonlocal edges
        for tick in range(ticks):
            tick_done.clear()
            edges += 1
            dut.PLE_CLK.value = 1
            await Timer(period // 2, unit="ns")
            dut.PLE_CLK.value = 0
            await Timer(period - period // 2, unit="ns")
            if fixed_period:
                assert outputs == (tick + 1) * stride, f"CPU missed PLE_CLK deadline at tick {tick + 1}"
            else:
                await tick_done.wait()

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
                    if outputs == edges * stride:
                        tick_done.set()

    await with_timeout(observe(), 50 + (period * ticks // 1_000_000), "ms")
