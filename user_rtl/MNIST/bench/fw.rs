#![no_std]
#![no_main]
use core::ptr::{read_volatile, write_volatile};
core::arch::global_asm!(
    r#"
.section .text.start,"ax"
.global _start
_start:
    lui sp, 0x100
    call run
1:  j 1b
"#
);
fn mark(n: u32) {
    let addr = if cfg!(nano) { 0x1000_1000 } else { 0x100000 };
    unsafe { write_volatile(addr as *mut u32, n) }
}
fn out(n: u32) {
    let addr = if cfg!(nano) { 0x1000_c000 } else { 0x100004 };
    unsafe { write_volatile(addr as *mut u32, n) }
}
fn image(i: usize) -> u32 {
    unsafe { read_volatile((0x500000 + 4 * i) as *const u32) }
}
fn model(i: usize) -> u32 {
    unsafe { read_volatile((0x400000 + 4 * i) as *const u32) }
}
// The external window uses word addresses relative to the first input line.
#[cfg(not(native))]
fn write(offset: usize, v: u32) {
    unsafe { write_volatile((0x1000_b000 + offset) as *mut u32, v) }
}
#[cfg(not(native))]
fn read(offset: usize) -> u32 {
    unsafe { read_volatile((0x1000_b000 + offset) as *const u32) }
}

#[cfg(all(nano, stream))]
mod sdram;
include!("layers.rs");
#[cfg(native)]
fn dense(a: &[u8], base: usize, b: &mut [u8], shift: u32, scores: &mut [i32; 12]) {
    let count = if shift == 0 { 3 } else { b.len() / 4 };
    for g in 0..count {
        let row = base + g * (4 + a.len());
        let mut sums = [
            model(row) as i32,
            model(row + 1) as i32,
            model(row + 2) as i32,
            model(row + 3) as i32,
        ];
        for (i, &x) in a.iter().enumerate() {
            let w = model(row + 4 + i).to_le_bytes();
            for j in 0..4 {
                sums[j] += x as i32 * w[j] as i8 as i32
            }
        }
        for j in 0..4 {
            if shift == 0 {
                scores[4 * g + j] = sums[j]
            } else {
                b[4 * g + j] = ((sums[j].max(0) + (1 << (shift - 1))) >> shift).min(255) as u8
            }
        }
    }
}
fn infer() -> ([i32; 12], usize) {
    let mut x = [0u32; 196];
    let mut a = [0u8; 128];
    let mut b = [0u8; 64];
    let mut scores = [0i32; 12];
    mark(1);
    for (i, x) in x.iter_mut().enumerate() {
        *x = image(i)
    }
    core::hint::black_box(&x);
    mark(2);
    dense(
        unsafe { core::slice::from_raw_parts(x.as_ptr().cast(), 784) },
        0,
        &mut a,
        10,
        &mut scores,
    );
    dense(&a, 25216, &mut b, 8, &mut scores);
    dense(&b, 27328, &mut [], 0, &mut scores);
    let mut d = 0;
    for j in 1..10 {
        if scores[j] > scores[d] {
            d = j
        }
    }
    (scores, d)
}
#[no_mangle]
extern "C" fn run() -> ! {
    #[cfg(not(native))]
    let _installed = unsafe { circuit::Circuit::attach() };
    #[cfg(stream)]
    {
        assert_eq!(read(144), 0x53545231);
        #[cfg(nano)]
        assert_eq!(read(176), 0x0012_0000);
        #[cfg(not(nano))]
        assert_eq!(read(184), 0x534e4e31);
        write(168, 0);
        write(148, 0x5d);
        write(156, 8 << 6);
    }
    let (s, d) = infer();
    core::hint::black_box((&s, d));
    mark(4);
    for &v in &s[..10] {
        out(v as u32)
    }
    out(d as u32);
    mark(3);
    loop {}
}
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! {
    out(0xdeadbeef);
    mark(3);
    loop {}
}
