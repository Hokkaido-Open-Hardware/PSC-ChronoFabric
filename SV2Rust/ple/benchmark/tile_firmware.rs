#![no_std]
#![no_main]
#![allow(dead_code)]

use core::arch::global_asm;
use core::ptr::write_volatile;

#[cfg(not(conventional))]
mod ising_tile;
#[cfg(not(conventional))]
mod tile;
#[cfg(tile_dma)]
mod tile_dma;
#[cfg(ple)]
mod tile_ple;

include!("experiment.rs");

#[repr(C)]
#[derive(Clone, Copy)]
struct Command {
    flags: u32,
    index: u32,
    config: u32,
    sample: bool,
}

#[repr(C)]
#[derive(Default)]
struct Snapshot {
    flags: u32,
    sweeps: u32,
    energy: u32,
    count: u32,
}

const STATE_BASE: usize = 0x80000;
const STATE_END: usize = 0xc0000;
const SITES: usize = ROWS * COLS;

global_asm!(
    r#"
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
"#
);

extern "C" {
    fn measure(engine: *mut (), command: *const Command, snapshot: *mut Snapshot);
}

#[cfg(all(not(conventional), not(ple), not(tile_dma)))]
global_asm!(
    r#"
.section .text.measure,"ax"
.global measure_kernel
measure_kernel:
    addi sp, sp, -16
    sw ra, 12(sp)
.global kernel_begin
kernel_begin:
    jal ra, evaluate_cpu
.global kernel_end
kernel_end:
    lw ra, 12(sp)
    addi sp, sp, 16
    ret
"#
);

#[cfg(all(not(conventional), not(ple), not(tile_dma)))]
#[no_mangle]
extern "C" fn evaluate_cpu(
    input: &[u32; circuit::INPUT_WORDS],
    output: &mut [u32; circuit::OUTPUT_WORDS],
) {
    *output = circuit::evaluate(input);
}

#[cfg(all(not(conventional), not(tile_dma)))]
struct Engine<'a> {
    ising: ising_tile::Ising<'a>,
    #[cfg(ple)]
    ple: tile_ple::TilePle<'a, { circuit::INPUT_WORDS }, { circuit::OUTPUT_WORDS }>,
}

#[cfg(conventional)]
type Engine = circuit::Circuit;

#[cfg(not(conventional))]
fn input(command: &Command) -> ising_tile::Inputs {
    ising_tile::Inputs {
        rst: command.flags & 1 != 0,
        start: command.flags & 2 != 0,
        step_en: command.flags & 4 != 0,
        config: if command.flags & 8 != 0 {
            Some((command.index as usize, command.config))
        } else {
            None
        },
    }
}

#[cfg(all(not(conventional), not(tile_dma)))]
#[no_mangle]
extern "C" fn step(engine: &mut Engine, command: &Command, snapshot: &mut Snapshot) {
    #[cfg(ple)]
    let evaluate = |ports: &[u32; circuit::INPUT_WORDS]| engine.ple.evaluate(ports);
    #[cfg(not(ple))]
    let evaluate = |ports: &[u32; circuit::INPUT_WORDS]| {
        extern "C" {
            fn measure_kernel(input: *const u32, output: *mut u32);
        }
        let mut output = [0; circuit::OUTPUT_WORDS];
        unsafe {
            measure_kernel(ports.as_ptr(), output.as_mut_ptr());
        }
        output
    };
    let ising = &mut engine.ising;
    ising.tick(input(command), evaluate);
    *snapshot = snapshot_for(
        &ising.schedule,
        ising_tile::energy(&ising.grid) as u32,
        ising.grid.words().iter().map(|word| word & 1).sum(),
    );
}

#[cfg(not(conventional))]
fn snapshot_for(schedule: &ising_tile::Schedule, energy: u32, count: u32) -> Snapshot {
    Snapshot {
        flags: u32::from(schedule.busy)
            | (u32::from(schedule.done) << 1)
            | ((schedule.temperature as u32) << 2)
            | ((schedule.color as u32) << 5),
        sweeps: schedule.sweeps,
        energy,
        count,
    }
}

#[cfg(tile_dma)]
struct Engine {
    dma: tile_dma::TileDma,
    schedule: ising_tile::Schedule,
    base: u32,
    cpu_owned: bool,
    energy: u32,
    count: u32,
}

#[cfg(tile_dma)]
impl Engine {
    fn acquire(&mut self) {
        if !self.cpu_owned {
            self.dma.acquire_cpu();
            self.cpu_owned = true;
        }
    }

    fn grid(&mut self) -> tile::Grid<'_, u32> {
        assert!(self.cpu_owned);
        let layout = tile::Layout::new(ROWS, COLS, TILE_ROWS, TILE_COLS).unwrap();
        let start = self.base as usize;
        unsafe { tile::Grid::from_sdram(layout, start, start..start + 4 * SITES).unwrap() }
    }

    fn summarize(&mut self) {
        let grid = self.grid();
        let energy = ising_tile::energy(&grid) as u32;
        let count = grid.words().iter().map(|word| word & 1).sum();
        self.energy = energy;
        self.count = count;
    }

    fn phase(&mut self) {
        use tile_dma::{Input, Offset, Operation, Output, Plan, Reduction, Region};
        const REPLICAS: usize = 8;
        assert!(TILE_ROWS == 4 && TILE_COLS == 4 && circuit::REPLICAS == REPLICAS);
        let mut inputs = [Input::Keep; circuit::INPUT_WORDS];
        let mut outputs = [Output {
            port: 0,
            offset: Offset::new(0, 0),
            region: None,
            reduce: None,
        }; circuit::OUTPUT_WORDS];
        for i in 0..REPLICAS {
            let row = (i / 2) as i16;
            let col = (2 * (i % 2) + ((i / 2 ^ self.schedule.color) & 1)) as i16;
            let site = Offset::new(row, col);
            for (port, (dy, dx)) in [(0, 0), (0, 1), (0, -1), (1, 0), (-1, 0)]
                .into_iter()
                .enumerate()
            {
                inputs[2 + 5 * i + port] = Input::Array {
                    region: 0,
                    offset: Offset::new(row + dy, col + dx),
                    boundary: 0x8000_0000,
                };
            }
            outputs[i * 3] = Output {
                port: (i * 3) as u8,
                offset: site,
                region: Some(0),
                reduce: None,
            };
            outputs[i * 3 + 1] = Output {
                port: (i * 3 + 1) as u8,
                offset: site,
                region: None,
                reduce: Some((0, 5)),
            };
            outputs[i * 3 + 2] = Output {
                port: (i * 3 + 2) as u8,
                offset: site,
                region: None,
                reduce: Some((1, 2)),
            };
        }
        let sum = Reduction {
            operation: Operation::Sum,
            width: 32,
            signed: true,
            initial: 0,
        };
        let only_store: [Output; REPLICAS] = core::array::from_fn(|i| outputs[i * 3]);
        let plan = Plan {
            rows: ROWS as u16,
            cols: COLS as u16,
            stride: COLS as u16,
            tile_rows: TILE_ROWS as u16,
            tile_cols: TILE_COLS as u16,
            regions: &[Region {
                start: self.base,
                end: self.base + (4 * SITES) as u32,
            }],
            inputs: &inputs,
            outputs: if DMA_REDUCE { &outputs } else { &only_store },
            reductions: if DMA_REDUCE {
                [sum; 2]
            } else {
                [Reduction::DISABLED; 2]
            },
            replay: DMA_REPLAY,
        };
        self.dma.configure(&plan).unwrap();
        self.dma.set_ports(0, &self.schedule.thresholds()).unwrap();
        self.cpu_owned = false;
        let [energy, count] = self.dma.execute(0).unwrap();
        self.schedule.complete_phase();
        if DMA_REDUCE {
            self.energy = self.energy.wrapping_add(energy);
            self.count = self.count.wrapping_add(count);
        } else {
            self.acquire();
            self.summarize();
        }
    }
}

#[cfg(tile_dma)]
#[no_mangle]
extern "C" fn step(engine: &mut Engine, command: &Command, snapshot: &mut Snapshot) {
    let input = input(command);
    if engine.schedule.phase_requested(input) {
        engine.phase();
    } else if input.rst || !engine.schedule.busy && (input.start || input.config.is_some()) {
        engine.acquire();
        let state = unsafe { core::slice::from_raw_parts_mut(engine.base as *mut u32, SITES) };
        if engine.schedule.control(input, state, COLS) {
            engine.summarize();
            engine.dma.publish_cpu_writes();
        }
    }
    *snapshot = snapshot_for(&engine.schedule, engine.energy, engine.count);
}

#[cfg(conventional)]
#[no_mangle]
extern "C" fn step(engine: &mut Engine, command: &Command, snapshot: &mut Snapshot) {
    engine.set_inputs(circuit::Inputs {
        p_rst: command.flags & 1,
        p_start: command.flags >> 1 & 1,
        p_step_en: command.flags >> 2 & 1,
        p_cfg_we: command.flags >> 3 & 1,
        p_cfg_index: command.index,
        p_cfg_data: command.config,
        p_read_index: command.index,
    });
    engine.tick();
    let out = engine.get_outputs();
    *snapshot = Snapshot {
        flags: out.p_busy
            | (out.p_done << 1)
            | (out.p_temperature_level << 2)
            | (out.p_color_phase << 5),
        sweeps: out.p_sweep_count,
        energy: out.p_energy,
        count: out.p_spin_up_count,
    };
}

fn emit(word: u32) {
    unsafe {
        write_volatile(0x100000 as *mut u32, word);
    }
}

fn stop() -> ! {
    unsafe {
        write_volatile(0x100004 as *mut u32, 1);
    }
    loop {
        core::hint::spin_loop();
    }
}

#[no_mangle]
extern "C" fn run() -> ! {
    #[cfg(conventional)]
    let mut engine = Engine::default();
    #[cfg(conventional)]
    let mut debug = [0; SITES];
    #[cfg(all(not(conventional), not(tile_dma)))]
    let mut engine = {
        assert!(SITES * 4 <= STATE_END - STATE_BASE);
        unsafe {
            core::ptr::write_bytes(STATE_BASE as *mut u32, 0, SITES);
        }
        let layout = tile::Layout::new(ROWS, COLS, TILE_ROWS, TILE_COLS).unwrap();
        let grid =
            unsafe { tile::Grid::from_sdram(layout, STATE_BASE, STATE_BASE..STATE_END).unwrap() };
        Engine {
            ising: ising_tile::Ising::new(grid, DWELL),
            #[cfg(ple)]
            ple: unsafe {
                tile_ple::TilePle::attach(
                    circuit::CODE,
                    circuit::PLE_LANES,
                    circuit::PLE_SCRATCH_WORDS,
                    &circuit::INPUT_MASKS,
                )
            },
        }
    };
    #[cfg(tile_dma)]
    let mut engine = {
        let dma = unsafe {
            tile_dma::TileDma::attach(
                circuit::CODE,
                circuit::PLE_LANES,
                circuit::PLE_SCRATCH_WORDS,
            )
            .unwrap()
        };
        let base = dma.data_begin();
        Engine {
            dma,
            schedule: ising_tile::Schedule::new(DWELL),
            base,
            cpu_owned: true,
            energy: 0,
            count: 0,
        }
    };
    for command in COMMANDS {
        let mut snapshot = Snapshot::default();
        unsafe {
            measure((&mut engine as *mut Engine).cast(), command, &mut snapshot);
        }
        if command.sample {
            for word in [
                snapshot.flags,
                snapshot.sweeps,
                snapshot.energy,
                snapshot.count,
            ] {
                emit(word);
            }
            #[cfg(conventional)]
            let state = {
                engine.debug_grid(&mut debug);
                &debug[..]
            };
            #[cfg(all(not(conventional), not(tile_dma)))]
            let state = engine.ising.grid.words();
            #[cfg(tile_dma)]
            engine.acquire();
            #[cfg(tile_dma)]
            let grid = engine.grid();
            #[cfg(tile_dma)]
            let state = grid.words();
            for &word in state.iter() {
                emit(word);
            }
        }
    }
    stop()
}

#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! {
    emit(0xfefe_dead);
    stop()
}
