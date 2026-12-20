//! The SPI loader jumps to DDR3 in M mode, with both L1 caches disabled.
//! Enable only instruction caching once the executable image is in DDR3.
use crate::kernel::{
    kernel::kernel_main, kernel_process::MACHINE_STACK, kernel_trap::machine_trap_entry,
};

#[unsafe(naked)]
#[no_mangle]
#[link_section = ".text.boot"]
pub unsafe extern "C" fn boot() -> ! {
    core::arch::naked_asm!(
        "li a0, 0",
        "j {enter}",
        enter = sym enter_supervisor,
    );
}

// M-mode, before kernel_main initializes BSS. The console uses polled MMIO.
// Return the original a0 so warm restarts still restore the saved data image.
extern "C" fn report_cache(warm: u32, ctl: u32) -> u32 {
    crate::s_print!(
        "mcache_ctl before S-mode=0x{ctl:08x} IC_EN={} DC_EN={}\n",
        ctl & 1,
        (ctl >> 1) & 1
    );
    warm
}

#[unsafe(naked)]
#[no_mangle]
pub unsafe extern "C" fn enter_supervisor(_warm: u32) -> ! {
    core::arch::naked_asm!(
        "csrw mie, zero",
        "csrw satp, zero",
        "sfence.vma",
        "la sp, __kernel_stack_top",
        "la t0, {stack}", "li t1, 4096", "add t0, t0, t1",
        "csrw mscratch, t0",
        "la t0, {trap}", "csrw mtvec, t0",
        // NAPOT: 16 MiB DDR3 RWX, 64 KiB EXTS RW. Sv32 restricts U-mode.
        "li t0, 0x001fffff", "csrw pmpaddr0, t0",
        "li t0, 0x3a001fff", "csrw pmpaddr1, t0",
        "li t0, 0x1b1f", "csrw pmpcfg0, t0",
        "li t0, 0xb1ff", "csrw medeleg, t0",
        "csrw mideleg, zero",
        "csrw sscratch, zero",
        "li t0, 1", "csrw mcounteren, t0", "csrw scounteren, t0",
        "li t0, 0x800", "csrw mstatus, t0",
        "la t0, {main}", "csrw mepc, t0",
        // The loader already fenced its DDR3 writes. Synchronize instruction
        // fetch again with IC_EN set, on both cold boot and warm restart.
        "csrci 0x7ca, 2", // DC_EN = 0
        "csrsi 0x7ca, 1", // IC_EN = 1, preserve all other fields
        "fence.i",
        "csrr a1, 0x7ca",
        "call {report}",
        "mret",
        report = sym report_cache,
        stack = sym MACHINE_STACK,
        trap = sym machine_trap_entry,
        main = sym kernel_main,
    );
}
