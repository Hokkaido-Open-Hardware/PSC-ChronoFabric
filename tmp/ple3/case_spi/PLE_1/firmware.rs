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
    circuit.set_inputs(Inputs { p_stim:stimulus,p_reset_n:1-rst });
    circuit.tick();
    let o=circuit.get_outputs();let mut h=0u32;
h=h.rotate_left(5).wrapping_add(o.p_pins)^0x9e3779b9;
h
}

#[no_mangle]
extern "C" fn run() -> ! {
    let mut circuit = unsafe { Circuit::attach() };
    
    unsafe {
        core::ptr::write_volatile(0x100008 as *mut u32, core::mem::size_of::<Circuit>() as u32);
        circuit.set_inputs(Inputs {p_reset_n:1,p_stim:0}); for i in 0..33 {
            let stimulus=[1444518131, 1472149999, 231193293, 29661889, 1600559693, 3060072622, 480549412, 3143913622, 3596943420, 1275758716, 1220526681, 4196358340, 639090869, 3558031557, 2529450622, 1961916525, 3850795676, 28512417, 3930085472, 752321128, 1359342089, 2107959450, 1955651653, 1149313731, 2021009496, 3981750947, 2467922594, 2134911098, 3024404723, 2831612589, 1608175855, 1219152457, 661461181][i];
            let result = measure((&mut circuit as *mut Circuit).cast(), stimulus, (i == 0) as u32);
            core::ptr::write_volatile(0x100000 as *mut u32, result);
        }
        core::ptr::write_volatile(0x100004 as *mut u32, 1);
    }
    loop { core::hint::spin_loop(); }
}

#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
