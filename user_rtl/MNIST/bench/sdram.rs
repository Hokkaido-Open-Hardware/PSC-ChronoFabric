// Tang Nano 20K stream banks share SDRAM with CPU_V1. Only one writer
// owns a bank at a time. As in the PSC-OS cache driver, the dummy load
// waits for both cache controllers to finish the requested maintenance.
use core::ptr::{read_volatile, write_volatile};
const INPUT: usize = 0x0014_0000;
const OUTPUT: usize = 0x0016_0000;

pub fn put(tile: usize, line: [u32; 8]) {
    for (j, word) in line.into_iter().enumerate() {
        unsafe { write_volatile((INPUT + tile * 32 + j * 4) as *mut u32, word) }
    }
}

fn maintain(addr: usize, command: usize) {
    unsafe {
        core::arch::asm!(
            "fence rw, rw",
            "csrw 0x7f0, {command}",
            "csrw 0x7f0, zero",
            "lw zero, 0({addr})",
            "fence rw, rw",
            command = in(reg) command,
            addr = in(reg) addr,
        );
    }
}

pub fn publish() {
    maintain(INPUT, 2);
}

pub fn acquire() {
    maintain(OUTPUT, 2);
    maintain(OUTPUT, 1);
}

pub fn accumulate(tile: usize, sums: &mut [i32; 4]) {
    for (j, sum) in sums.iter_mut().enumerate() {
        *sum += unsafe { read_volatile((OUTPUT + tile * 32 + j * 4) as *const i32) };
    }
}
