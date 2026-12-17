// U-mode transport. PSC-OS retains ownership of the MMIO and the uploaded program.
fn ple_call(command: u32, first: u32, second: u32) -> Result<(), i32> {
    let status: u32;
    unsafe {
        core::arch::asm!("ecall", inout("a0") command => status,
                         in("a1") first, in("a2") second, in("a3") SYS_PLE,
                         options(nostack));
    }
    match status as i32 {
        0 => Ok(()),
        error => Err(error),
    }
}
