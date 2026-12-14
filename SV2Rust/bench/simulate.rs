#![no_std]
#![no_main]
use circuit::{Circuit, Inputs};
use core::arch::global_asm;
use core::ptr::{read_volatile, write_volatile};

global_asm!(r#"
.section .text.start,"ax"
.global _start
_start:
    lui sp, 0x100
    call run
1:  j 1b
"#);

include!("vectors.rs");

fn emit(word: u32) {
    unsafe { write_volatile(0x100000 as *mut u32, word); }
}

#[no_mangle]
extern "C" fn run() -> ! {
    let mut circuit = Circuit::default();
    for input in &VECTORS {
        circuit.set_inputs(unsafe { read_volatile(input) });
        circuit.tick();
        report(circuit.get_outputs());
    }
    unsafe { write_volatile(0x100004 as *mut u32, 1); }
    loop { core::hint::spin_loop(); }
}

#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
