// The generated Circuit owns exclusive access to this peripheral.
#[inline(always)]
pub(crate) fn write(reg: usize, value: u32) {
    unsafe { core::ptr::write_volatile((0x1000_b000 + reg) as *mut u32, value) }
}
#[inline(always)]
pub(crate) fn read(reg: usize) -> u32 {
    unsafe { core::ptr::read_volatile((0x1000_b000 + reg) as *const u32) }
}
pub fn counters() -> [u32; 4] { [read(56), read(60), read(64), read(68)] }
pub fn error_code() -> u32 { read(72) }
pub fn processing_elements() -> u32 { read(8) }

#[inline(always)]
pub(crate) fn check_completion() {
    let status = read(16);
    if status != 0 {
        wait_or_report_error(status);
    }
}

#[cold]
fn wait_or_report_error(mut status: u32) {
    while status & 1 != 0 {
        core::hint::spin_loop();
        status = read(16);
    }
    assert!(status & 2 == 0, "PLE error {}", error_code());
}

pub(crate) fn install(code: &[u64], state_words: usize, seeds: &[u32], wide: bool) {
    assert!(read(0) == 0x504c4531 && read(4) == 1);
    write(12, 1);
    write(40, u32::from(wide) << 31);
    for &op in code { write(44, op as u32); write(44, (op >> 32) as u32); }
    write(48, 0);
    for _ in 0..state_words { write(52, 0); }
    write(48, 0);
    for &seed in seeds { write(80, seed); }
    assert!(error_code() == 0);
}
