//! Cold reset from SPI flash after DDR3 calibration.
#[unsafe(naked)]
#[no_mangle]
#[link_section = ".text.reset"]
unsafe extern "C" fn _start() -> ! {
    core::arch::naked_asm!(
        ".option norelax",
        "csrci mstatus, 8",
        "csrw mie, zero",
        "la t0, 4f",
        "csrw mtvec, t0",
        // Pass both snapshots to main. The RAM setup below only uses t0-t3.
        "csrr a0, 0x7ca",
        "csrci 0x7ca, 3", // Andes mcache_ctl.IC_EN, DC_EN
        "csrr a1, 0x7ca",
        "la gp, __global_pointer$",
        "la sp, _stack_top",
        "la t0, __data_load",
        "la t1, __data_start",
        "la t2, __data_end",
        "1: bgeu t1, t2, 2f",
        "lw t3, 0(t0)",
        "sw t3, 0(t1)",
        "addi t0, t0, 4",
        "addi t1, t1, 4",
        "j 1b",
        "2: la t1, __bss_start",
        "la t2, __bss_end",
        "3: bgeu t1, t2, 5f",
        "sw zero, 0(t1)",
        "addi t1, t1, 4",
        "j 3b",
        ".balign 4",
        "4: j 4b", // unexpected machine trap
        "5: tail {main}",
        main = sym crate::main,
    )
}
