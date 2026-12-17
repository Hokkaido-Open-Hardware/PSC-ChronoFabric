#![no_std]
#![no_main]

use circuit::{Circuit, Inputs, Outputs};
use core::arch::global_asm;
use core::ptr::{addr_of_mut, read_volatile, write_volatile};

include!("sweeps.rs");
include!("backend.rs");
global_asm!(include_str!("measure.s"));

#[repr(C)]
#[derive(Clone, Copy)]
struct Command {
    reset: u32,
    drive: u32,
    mask: u32,
}

const TILE_WORDS: usize = 8;
const TILE_NEURONS: usize = 4 * TILE_WORDS;
const TILES: usize = NEURONS.div_ceil(TILE_NEURONS);
type Tile = [u32; TILE_WORDS];
static mut STATE: [Tile; TILES] = [[0; TILE_WORDS]; TILES];

extern "C" {
    fn measure(command: *const Command, result: *mut [u32; 3], circuit: *mut ());
}

fn packed_drive(drive: u32, mask: u32) -> u32 {
    let mut word = 0;
    for lane in 0..4 {
        if mask & (1 << lane) != 0 {
            word |= drive << (8 * lane);
        }
    }
    word
}

#[inline(always)]
fn tile_inputs(old: Tile, predecessor: u32, drive: [u32; 2]) -> Inputs {
    Inputs {
        p_predecessor: predecessor, p_drive_even: drive[0], p_drive_odd: drive[1],
        p_old0: old[0], p_old1: old[1], p_old2: old[2], p_old3: old[3],
        p_old4: old[4], p_old5: old[5], p_old6: old[6], p_old7: old[7],
    }
}

#[inline(always)]
fn pack_outputs(out: Outputs) -> Tile {
    [out.p_next0, out.p_next1, out.p_next2, out.p_next3,
     out.p_next4, out.p_next5, out.p_next6, out.p_next7]
}

const HASH_OFFSET: u32 = 0x811c_9dc5;
const HASH_PRIME: u32 = 0x0100_0193;
const VALID: u32 = 1 << 25;
const DONE: u32 = 1 << 26;
const READY: u32 = 1 << 27;

struct SweepDigest {
    hash: u32,
    spikes: u32,
    record_prefix: u32,
}

impl SweepDigest {
    #[inline(always)]
    fn hash_byte(&mut self, byte: u8, flags: u32) {
        let record = self.record_prefix | u32::from(byte) | flags;
        self.hash = (self.hash ^ record).wrapping_mul(HASH_PRIME);
        self.record_prefix += 1 << 8;
    }

    // Keep the digest loop out of the MMIO input and launch instruction stream.
    #[inline(never)]
    fn record_words(&mut self, words: &[u32]) {
        for &word in words {
            for byte in word.to_le_bytes() {
                self.hash_byte(byte, 0);
            }
            // Sum four byte-sized spike flags in the high byte (maximum sum is 4).
            let spike_flags = (word >> 7) & 0x0101_0101;
            self.spikes += spike_flags.wrapping_mul(0x0101_0101) >> 24;
        }
    }

    fn record_last_tile(&mut self, tile: &Tile) {
        const LAST_NEURON: usize = (NEURONS - 1) % TILE_NEURONS;
        let word_index = LAST_NEURON / 4;
        let byte_index = LAST_NEURON % 4;
        self.record_words(&tile[..word_index]);
        let bytes = tile[word_index].to_le_bytes();
        for &byte in &bytes[..byte_index] {
            self.hash_byte(byte, 0);
            self.spikes += u32::from(byte >> 7);
        }
        self.hash_byte(bytes[byte_index], DONE | READY);
        self.spikes += u32::from(bytes[byte_index] >> 7);
    }
}

#[allow(dead_code)]
fn serial_sweep(circuit: &mut Circuit, states: &mut [Tile; TILES],
                drive: [u32; 2], mut prev: u32, digest: &mut SweepDigest) {
    for (index, tile) in states.iter_mut().enumerate() {
        let old = *tile;
        circuit.set_inputs(tile_inputs(old, prev, drive));
        *tile = pack_outputs(circuit.get_outputs());
        prev = old[TILE_WORDS - 1] >> 31;
        if VERIFY_IN_WINDOW {
            if index + 1 == TILES {
                digest.record_last_tile(tile);
            } else {
                digest.record_words(tile);
            }
        }
    }
}

#[no_mangle]
extern "C" fn run_window(command: *const Command, result: &mut [u32; 3], circuit: *mut ()) {
    // The harness invokes measure serially, with one owner of the tile and SDRAM state.
    let command = unsafe { read_volatile(command) };
    let circuit = unsafe { &mut *circuit.cast::<Circuit>() };
    let states = unsafe { &mut *addr_of_mut!(STATE) };
    let mut digest = SweepDigest { hash: HASH_OFFSET, spikes: 0, record_prefix: VALID };
    if command.reset != 0 {
        states.fill([0; TILE_WORDS]);
        for i in 0..NEURONS {
            let word = u32::from(i + 1 == NEURONS) * READY;
            digest.hash = (digest.hash ^ word).wrapping_mul(HASH_PRIME);
        }
    } else {
        let drive = [packed_drive(command.drive, command.mask),
                     packed_drive(command.drive, command.mask >> 4)];
        let last = (NEURONS - 1) % TILE_NEURONS;
        let prev = (states[TILES - 1][last / 4] >> (8 * (last % 4) + 7)) & 1;
        sweep(circuit, states, drive, prev, &mut digest);
    }
    *result = [command.reset, digest.hash, digest.spikes];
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
    let mut circuit = open_tile();
    let mut result = [0; 3];
    for command in COMMANDS {
        unsafe { measure(command, &mut result, (&mut circuit as *mut Circuit).cast()); }
        if !VERIFY_IN_WINDOW && command.reset == 0 {
            // Keep the output oracle for kernel-only measurement.
            let states = unsafe { &*addr_of_mut!(STATE) };
            let mut digest = SweepDigest { hash: HASH_OFFSET, spikes: 0, record_prefix: VALID };
            for tile in &states[..TILES - 1] {
                digest.record_words(tile);
            }
            digest.record_last_tile(&states[TILES - 1]);
            result = [0, digest.hash, digest.spikes];
        }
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
