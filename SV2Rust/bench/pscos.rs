#![no_std]
#![no_main]

use circuit::{Circuit, Inputs};
use core::arch::asm;
use core::fmt::{self, Write};

#[allow(dead_code)]
#[path = "syscall.rs"]
mod syscall;

include!("vectors.rs");

struct Console;

impl Write for Console {
    fn write_str(&mut self, text: &str) -> fmt::Result {
        for byte in text.bytes() {
            unsafe {
                asm!("ecall", inout("a0") byte as u32 => _, in("a3") syscall::SYS_PUTCHAR);
            }
        }
        Ok(())
    }
}

fn exit(code: u32) -> ! {
    unsafe { asm!("ecall", in("a0") code, in("a3") syscall::SYS_EXIT, options(noreturn)) }
}

// PSC-OS supplies a 16-byte aligned stack and restores the shell on SYS_EXIT.
#[no_mangle]
#[link_section = ".text.start"]
pub extern "C" fn _start() -> ! {
    let mut circuit = Circuit::default();
    for (tick, input) in VECTORS.iter().enumerate() {
        circuit.set_inputs(unsafe { core::ptr::read_volatile(input) });
        circuit.tick();
        let _ = writeln!(Console, "tick {}: {:?}", tick, circuit.get_outputs());
    }
    exit(0)
}

#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! {
    exit(1)
}
