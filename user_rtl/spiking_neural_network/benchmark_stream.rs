#![no_std]
#![no_main]

#[cfg(not(tile_dma))]
use circuit::{Circuit, Inputs};
use core::arch::{asm, global_asm};
use core::ptr::{read_volatile, write_volatile};
#[cfg(not(tile_dma))]
use stream::Stream;

#[cfg(not(tile_dma))]
#[allow(dead_code)]
mod stream;
#[cfg(tile_dma)]
#[allow(dead_code)]
mod tile_dma;
include!("experiment.rs");
global_asm!(include_str!("measure.s"));

#[repr(C)]
struct Command {
    reset: u32,
    drive: u32,
    mask: u32,
}

struct Context {
    #[cfg(not(tile_dma))]
    circuit: Circuit,
    #[cfg(not(tile_dma))]
    stream: Stream,
    #[cfg(tile_dma)]
    dma: tile_dma::TileDma,
    #[cfg(tile_dma)]
    tail: u32,
    bank: bool,
}

impl Context {
    fn buffer(&self, bank: bool) -> *mut u32 {
        #[cfg(not(tile_dma))]
        return self.stream.buffer(bank);
        #[cfg(tile_dma)]
        return (self.dma.data_begin() + u32::from(bank) * 0x20000) as *mut u32;
    }

    #[cfg(tile_dma)]
    fn update(&mut self, drive_even: u32, drive_odd: u32) {
        use tile_dma::{Input, Offset, Output, Plan, Reduction, Region};
        const WORDS: u32 = NEURONS.div_ceil(4) as u32;
        let source = self.buffer(self.bank) as u32;
        let target = self.buffer(!self.bank) as u32;
        let regions = [
            Region { start: source, end: source + 4 * WORDS },
            Region { start: target, end: target + 4 * WORDS },
        ];
        let mut inputs = [Input::Keep; 11];
        inputs[0] = Input::Array {
            region: 0, offset: Offset::new(0, -1), boundary: self.tail << 31,
        };
        for i in 0..8 {
            inputs[3 + i] = Input::Array { region: 0, offset: Offset::new(0, i as i16), boundary: 0 };
        }
        let outputs: [Output; 8] = core::array::from_fn(|i| Output {
            port: i as u8, offset: Offset::new(0, i as i16), region: Some(1), reduce: None,
        });
        self.dma.set_ports(1, &[drive_even, drive_odd]).unwrap();
        self.dma.configure(&Plan {
            rows: 1, cols: WORDS as u16, stride: WORDS as u16, tile_rows: 1, tile_cols: 8,
            regions: &regions, inputs: &inputs, outputs: &outputs,
            reductions: [Reduction::DISABLED; 2], replay: true,
        }).unwrap();
        self.dma.execute(0).unwrap();
        if !VERIFY_IN_WINDOW {
            // Fetch only the next ring's boundary word while the state remains
            // device-owned. A one-element reduction returns it over MMIO.
            use tile_dma::Operation;
            let offset = Offset::new(0, 0);
            self.dma.configure(&Plan {
                rows: 1, cols: 1, stride: 1, tile_rows: 1, tile_cols: 1,
                regions: &[Region { start: target + 4 * (WORDS - 1), end: target + 4 * WORDS }],
                inputs: &[Input::Array { region: 0, offset, boundary: 0 }],
                outputs: &[Output { port: 0, offset, region: None, reduce: Some((0, 32)) }],
                reductions: [
                    Reduction { operation: Operation::Or, ..Reduction::DISABLED },
                    Reduction::DISABLED,
                ],
                replay: true,
            }).unwrap();
            let [last_word, _] = self.dma.execute(PROBE_PC).unwrap();
            self.set_tail(last_word);
        }
    }

    #[cfg(tile_dma)]
    fn set_tail(&mut self, last_word: u32) {
        self.tail = (last_word >> (((NEURONS - 1) % 4) * 8 + 7)) & 1;
    }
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
        let state = context.buffer(false);
        initialize(state);
        #[cfg(tile_dma)]
        context.set_tail(unsafe { read_volatile(state.add((NEURONS - 1) / 4)) });
        *result = [1, 0, 0];
        return;
    }
    let drive_even = packed_drive(command.drive, command.mask);
    let drive_odd = packed_drive(command.drive, command.mask >> 4);
    #[cfg(not(tile_dma))]
    {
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
    }
    #[cfg(tile_dma)]
    context.update(drive_even, drive_odd);
    context.bank = !context.bank;
    let [hash, spikes] = if VERIFY_IN_WINDOW {
        let state = context.buffer(context.bank);
        let result = check_state(state);
        #[cfg(tile_dma)]
        context.set_tail(unsafe { read_volatile(state.add((NEURONS - 1) / 4)) });
        result
    } else {
        [0, 0]
    };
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
    #[cfg(not(tile_dma))]
    let mut context = {
        let circuit = unsafe { Circuit::attach() };
        let last = (NEURONS - 1) % 32;
        let stream = unsafe { Stream::attach(TILES - 1, last / 4, 8 * (last % 4) + 7, 31,
                                             FIRST_PORT, CARRY_PORT) };
        Context { circuit, stream, bank: false }
    };
    #[cfg(tile_dma)]
    let mut context = Context {
        dma: unsafe { tile_dma::TileDma::attach(circuit::CODE, circuit::PLE_LANES,
                                                circuit::PLE_SCRATCH_WORDS).unwrap() },
        tail: 0,
        bank: false,
    };
    let mut result = [0; 3];
    for command in COMMANDS {
        unsafe { measure(command, &mut result, (&mut context as *mut Context).cast()) };
        for word in result {
            emit(word);
        }
    }
    let [hash, spikes] = check_state(context.buffer(context.bank));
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
