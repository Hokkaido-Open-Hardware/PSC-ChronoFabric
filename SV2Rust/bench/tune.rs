#![no_std]
#![no_main]
use circuit::{Circuit, Inputs, Outputs};
use core::arch::global_asm;
use core::ptr::{read_volatile, write_volatile};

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
    fn measure(circuit: *mut (), input: *const (), output: *mut ());
}

include!("vectors.rs");

#[no_mangle]
extern "C" fn step(circuit: &mut Circuit, input: *const Inputs, output: &mut Outputs) {
    circuit.set_inputs(unsafe { read_volatile(input) });
    circuit.tick();
    *output = circuit.get_outputs();
}

fn emit(word: u32) {
    unsafe { write_volatile(0x100000 as *mut u32, word); }
}

fn stop() -> ! {
    unsafe { write_volatile(0x100004 as *mut u32, 1); }
    loop { core::hint::spin_loop(); }
}

#[no_mangle]
extern "C" fn run() -> ! {
    let mut circuit = open_circuit();
    let mut output = Outputs::default();
    for input in &VECTORS {
        unsafe {
            measure((&mut circuit as *mut Circuit).cast(),
                    (input as *const Inputs).cast(),
                    (&mut output as *mut Outputs).cast());
        }
        report(output);
    }
    stop()
}

#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! {
    emit(0xfefe_dead);
    stop()
}
