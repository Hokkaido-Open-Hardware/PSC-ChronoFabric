//! The SPI loader jumps to DDR3 in M mode, with both L1 caches disabled.
//! Keep the PSC-OS supervisor kernel and its user ECALL ABI unchanged.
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
        "la t0, {main}", "csrw mepc, t0", "mret",
        stack = sym MACHINE_STACK,
        trap = sym machine_trap_entry,
        main = sym kernel_main,
    );
}
