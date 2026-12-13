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
h=h.rotate_left(5).wrapping_add(o.p_fetch)^0x9e3779b9;
h=h.rotate_left(5).wrapping_add(o.p_load_addr)^0x9e3779b9;
h=h.rotate_left(5).wrapping_add(o.p_load_data)^0x9e3779b9;
h=h.rotate_left(5).wrapping_add(o.p_pins)^0x9e3779b9;
h=h.rotate_left(5).wrapping_add(o.p_store_addr)^0x9e3779b9;
h=h.rotate_left(5).wrapping_add(o.p_store_data)^0x9e3779b9;
h=h.rotate_left(5).wrapping_add(o.p_wb_addr)^0x9e3779b9;
h=h.rotate_left(5).wrapping_add(o.p_wb_data)^0x9e3779b9;
h
}

#[no_mangle]
extern "C" fn run() -> ! {
    let mut circuit = unsafe { Circuit::attach() };
    
    unsafe {
        core::ptr::write_volatile(0x100008 as *mut u32, core::mem::size_of::<Circuit>() as u32);
        circuit.set_inputs(Inputs {p_reset_n:1,p_stim:0}); for i in 0..33 {
            let stimulus=[1444519411, 1472150767, 231194317, 29663169, 1600560973, 3060072878, 480550436, 3143914902, 3596944700, 1275759740, 1220526937, 4196359364, 639090869, 3558031557, 2529451646, 1961916781, 3850795676, 28512417, 3930085728, 752322408, 1359343113, 2107959450, 1955651653, 1149313731, 2021010520, 3981750947, 2467922850, 2134912378, 3024405747, 2831613869, 1608175855, 1219153481, 661461181][i];
            let result = measure((&mut circuit as *mut Circuit).cast(), stimulus, (i == 0) as u32);
            core::ptr::write_volatile(0x100000 as *mut u32, result);
        }
        core::ptr::write_volatile(0x100004 as *mut u32, 1);
    }
    loop { core::hint::spin_loop(); }
}

#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
