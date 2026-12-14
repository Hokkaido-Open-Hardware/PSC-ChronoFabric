#![no_std]
#![no_main]
use circuit::{Circuit, Inputs};
use core::arch::global_asm;
use core::ptr::write_volatile;

global_asm!(r#"
.section .text.start,"ax"
.global _start
_start:
    lui sp, 0x100
    call run
1:  j 1b
"#);

include!("vectors.rs");

const PLE_GPIO_DATA: *mut u32 = 0x1000_C000 as *mut u32;
const PLE_GPIO_OE: *mut u32 = 0x1000_C004 as *mut u32;
const PLE_CLOCK_EDGES: *const u32 = 0x1000_C008 as *const u32;
const PIO_DATA: *mut u32 = 0x1000_1000 as *mut u32;
const TEST_END: u32 = 0xEE01;

fn emit(word: u32) {
    unsafe { write_volatile(PLE_GPIO_DATA, word); }
}

#[no_mangle]
extern "C" fn run() -> ! {
    unsafe { write_volatile(PLE_GPIO_OE, u32::MAX); }
    let mut circuit = Circuit::default();
    for (tick, input) in VECTORS.iter().enumerate() {
        while unsafe { core::ptr::read_volatile(PLE_CLOCK_EDGES) } <= tick as u32 {
            core::hint::spin_loop();
        }
        circuit.set_inputs(unsafe { core::ptr::read_volatile(input) });
        circuit.tick();
        report(circuit.get_outputs());
    }
    unsafe {
        write_volatile(PIO_DATA, TEST_END);
    }
    loop { core::hint::spin_loop(); }
}

#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
