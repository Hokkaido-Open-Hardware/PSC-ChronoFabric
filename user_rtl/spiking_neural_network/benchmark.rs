#![no_std]
#![no_main]

use circuit::{Circuit, Inputs};
use core::arch::global_asm;
use core::ptr::{addr_of_mut, read_volatile, write_volatile};

include!("sweeps.rs");

static mut CIRCUIT: Circuit = Circuit::new();

global_asm!(include_str!("measure.s"));

extern "C" {
    fn measure(input: *const (), result: *mut [u32; 3]);
}

#[no_mangle]
extern "C" fn run_window(input: *const Inputs, result: &mut [u32; 3]) {
    // The bare-metal harness calls this function serially on one CPU.
    let circuit = unsafe { &mut *addr_of_mut!(CIRCUIT) };
    let mut input = unsafe { read_volatile(input) };
    let reset = input.p_rst != 0;
    circuit.set_inputs(input);
    circuit.tick();
    let first = circuit.get_outputs();
    assert_eq!(first.p_valid | first.p_done | first.p_ready, 0);

    // The first edge asserts reset or accepts a sweep. In either case it
    // is followed by exactly NEURONS rising edges with the command low.
    input.p_rst = 0;
    input.p_start = 0;
    circuit.set_inputs(input);
    let mut hash = 0x811c_9dc5u32;
    let mut spikes = 0;
    let mut id = 0;
    while id < NEURONS {
        circuit.tick();
        let out = circuit.get_outputs();
        // Fold every output port, including ID and handshake timing.
        let word = out.p_potential | out.p_spike << 7 | out.p_neuron_id << 8
            | out.p_valid << 25 | out.p_done << 26 | out.p_ready << 27;
        hash = (hash ^ word).wrapping_mul(0x0100_0193);
        spikes += out.p_spike;
        id += 1;
    }
    *result = [u32::from(reset), hash, spikes];
}

fn emit(word: u32) {
    unsafe { write_volatile(0x1000_1000 as *mut u32, word); }
}

fn stop() -> ! {
    emit(0xee01);
    loop { core::hint::spin_loop(); }
}

#[no_mangle]
extern "C" fn run() -> ! {
    let mut result = [0; 3];
    for input in &COMMANDS {
        unsafe { measure((input as *const Inputs).cast(), &mut result); }
        for word in result {
            emit(word);
        }
    }
    stop()
}

#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! {
    emit(0xfefe_dead);
    stop()
}
