#![no_std]
#![no_main]
use circuit::{Circuit, Inputs};
use core::arch::global_asm;

global_asm!(r#"
.section .text.start,"ax"
.global _start
_start:
    lui sp, 0x100
    call run
1:  j 1b

.section .text.measure,"ax"
.global measure
measure:
    addi sp, sp, -16
    sw ra, 12(sp)
.global tick_begin
tick_begin:
    jal ra, step
.global tick_end
tick_end:
    lw ra, 12(sp)
    addi sp, sp, 16
    ret
"#);

extern "C" {
    fn measure(circuit: *mut (), stimulus: u32, rst: u32) -> u32;
}

#[no_mangle]
extern "C" fn step(circuit: &mut Circuit, stimulus: u32, rst: u32) -> u32 {
    circuit.set_inputs(Inputs { p_stimulus: stimulus, p_rst: rst });
    circuit.tick();
    circuit.get_outputs().p_result
}

#[no_mangle]
extern "C" fn run() -> ! {
    let mut circuit = unsafe { Circuit::attach() };
    let mut stimulus = 1u32;
    unsafe {
        core::ptr::write_volatile(0x100008 as *mut u32, core::mem::size_of::<Circuit>() as u32);
        for i in 0..33 {
            stimulus = stimulus.wrapping_mul(1664525).wrapping_add(1013904223);
            let result = measure((&mut circuit as *mut Circuit).cast(), stimulus, (i == 0) as u32);
            core::ptr::write_volatile(0x100000 as *mut u32, result);
        }
        core::ptr::write_volatile(0x100004 as *mut u32, 1);
    }
    loop { core::hint::spin_loop(); }
}

#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
