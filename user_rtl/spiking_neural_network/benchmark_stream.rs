#![no_std]
#![no_main]

use circuit::{Circuit, Inputs};
use core::arch::{asm, global_asm};
use core::ptr::{read_volatile, write_volatile};
use stream::Stream;

#[allow(dead_code)]
mod stream;
include!("experiment.rs");
global_asm!(include_str!("measure.s"));

#[repr(C)]
struct Command {
    reset: u32,
    drive: u32,
    mask: u32,
}

struct Context {
    circuit: Circuit,
    stream: Stream,
    bank: bool,
}

const TILES: usize = NEURONS.div_ceil(32);
const PAIRS: usize = NEURONS / 2;
const SEEDED_PAIRS: usize = NEURONS * SEED_PERCENT / 100;

extern "C" {
    fn measure(command: *const Command, result: *mut [u32; 3], context: *mut ());
}

fn maintain(address: *const u32, command: usize) {
    unsafe {
        asm!(
            "fence rw,rw",
            "csrw 0x7f0, {command}",
            "csrw 0x7f0, zero",
            "lw zero, 0({address})",
            "fence rw,rw",
            command = in(reg) command,
            address = in(reg) address,
        );
    }
}

fn initialize(state: *mut u32) {
    let mut accumulator = 0;
    for word in 0..TILES * 8 {
        let mut packed = 0;
        for lane in 0..2 {
            let pair = 2 * word + lane;
            let mut values = if DENSE_BACKGROUND { 0x2020 } else { 0 };
            if SEED_PERCENT > 0 && SEED_PERCENT <= 50 && pair < PAIRS {
                accumulator += SEEDED_PAIRS;
                let active = if DISPERSED {
                    if accumulator >= PAIRS {
                        accumulator -= PAIRS;
                        true
                    } else {
                        false
                    }
                } else {
                    pair < SEEDED_PAIRS
                };
                if active {
                    values = 0x7f80; // The predecessor spikes and its neighbor will fire.
                }
            }
            packed |= values << (16 * lane);
        }
        unsafe { write_volatile(state.add(word), packed) };
    }
    maintain(state, 2);
}

fn packed_drive(drive: u32, mask: u32) -> u32 {
    let mut packed = 0;
    for lane in 0..4 {
        if mask & (1 << lane) != 0 {
            packed |= drive << (8 * lane);
        }
    }
    packed
}

fn check_state(state: *mut u32) -> [u32; 2] {
    maintain(state, 2);
    maintain(state, 1);
    let mut hash = 0x811c_9dc5_u32;
    let mut spikes = 0;
    let mut prefix = 1 << 25;
    let last_word = (NEURONS - 1) / 4;
    let last_lane = (NEURONS - 1) % 4;
    for word in 0..last_word {
        let data = unsafe { read_volatile(state.add(word)) };
        for byte in data.to_le_bytes() {
            hash = (hash ^ (prefix | u32::from(byte))).wrapping_mul(0x0100_0193);
            prefix += 1 << 8;
        }
        let spike_flags = (data >> 7) & 0x0101_0101;
        spikes += spike_flags.wrapping_mul(0x0101_0101) >> 24;
    }
    let bytes = unsafe { read_volatile(state.add(last_word)) }.to_le_bytes();
    for &byte in &bytes[..last_lane] {
        hash = (hash ^ (prefix | u32::from(byte))).wrapping_mul(0x0100_0193);
        prefix += 1 << 8;
        spikes += u32::from(byte >> 7);
    }
    let end = prefix | u32::from(bytes[last_lane]) | 1 << 26 | 1 << 27;
    hash = (hash ^ end).wrapping_mul(0x0100_0193);
    spikes += u32::from(bytes[last_lane] >> 7);
    [hash, spikes]
}

#[no_mangle]
extern "C" fn run_window(command: &Command, result: &mut [u32; 3], context: &mut Context) {
    if command.reset != 0 {
        context.bank = false;
        initialize(context.stream.buffer(false));
        *result = [1, 0, 0];
        return;
    }
    let drive_even = packed_drive(command.drive, command.mask);
    let drive_odd = packed_drive(command.drive, command.mask >> 4);
    context.circuit.set_inputs(Inputs { p_drive_even: drive_even, p_drive_odd: drive_odd,
                                        ..Inputs::default() });
    let options = if drive_even | drive_odd == 0 { OPTIONS } else { OPTIONS & !stream::ZERO_INPUT };
    unsafe { context.stream.configure(context.bank, options) };
    for offset in (0..TILES).step_by(BATCH_TILES) {
        let count = BATCH_TILES.min(TILES - offset);
        if POLL_COMPLETION {
            context.stream.start(ENTRY, offset, count);
            while !context.stream.is_idle() {}
        } else {
            context.stream.execute(ENTRY, offset, count);
        }
    }
    context.bank = !context.bank;
    let [hash, spikes] = if VERIFY_IN_WINDOW { check_state(context.stream.buffer(context.bank)) }
                         else { [0, 0] };
    *result = [0, hash, spikes];
}

fn emit(value: u32) {
    unsafe { write_volatile(0x1000_1000 as *mut u32, value) };
}

fn stop() -> ! {
    emit(0xee01);
    loop { core::hint::spin_loop(); }
}

#[no_mangle]
extern "C" fn run() -> ! {
    let circuit = unsafe { Circuit::attach() };
    let last = (NEURONS - 1) % 32;
    let stream = unsafe { Stream::attach(TILES - 1, last / 4, 8 * (last % 4) + 7, 31,
                                         FIRST_PORT, CARRY_PORT) };
    let mut context = Context { circuit, stream, bank: false };
    let mut result = [0; 3];
    for command in COMMANDS {
        unsafe { measure(command, &mut result, (&mut context as *mut Context).cast()) };
        for word in result {
            emit(word);
        }
    }
    let [hash, spikes] = check_state(context.stream.buffer(context.bank));
    for word in [2, hash, spikes] {
        emit(word);
    }
    stop()
}

#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! {
    emit(0xfefe_dead);
    stop()
}
