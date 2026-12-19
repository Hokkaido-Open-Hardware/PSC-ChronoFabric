"""Drive the Tang Mega CPU_V1 and fabric inputs independently in cocotb."""
import os

import cocotb
from cocotb.clock import Clock
from cocotb.triggers import RisingEdge
from cocotb.utils import get_sim_time


async def check_period(dut, signal, label, period_ps):
    await RisingEdge(signal)
    start = get_sim_time(unit="ps")
    await RisingEdge(signal)
    measured = get_sim_time(unit="ps") - start
    assert measured == period_ps, f"{label} period {measured} ps, expected {period_ps} ps"
    dut._log.info("Measured %s period %d ps (%.3f MHz)", label, measured, 1_000_000 / measured)


async def start_clocks(dut):
    cpu_mhz = int(os.getenv("FPGA_SIM_CLK_MHZ", "800"))
    cpu_ps, remainder = divmod(1_000_000, cpu_mhz)
    assert cpu_ps > 0 and not remainder and cpu_ps % 2 == 0
    fabric_ps = 12_500
    dut.rst.value = 1
    cocotb.start_soon(Clock(dut.clock_RISCV, cpu_ps, unit="ps").start(start_high=False))
    cocotb.start_soon(Clock(dut.clock, fabric_ps, unit="ps").start(start_high=False))
    core = dut.u_chip.u_soc.u_rv_core_axi
    await check_period(dut, core.u_core.clock, "CPU_V1", cpu_ps)
    await check_period(dut, dut.u_chip.clk_x1, "clk_x1", fabric_ps)
    if hasattr(core, "sdram_ple"):
        await check_period(dut, core.sdram_ple.u_ple.clock, "PLE", fabric_ps)
    elif os.getenv("ENABLE_PLE") == "1":
        raise AssertionError("Expected the CPU_V1 SDRAM PLE")
