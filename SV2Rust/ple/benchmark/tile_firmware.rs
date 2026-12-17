#![no_std]
#![no_main]
#![allow(dead_code)]

use core::arch::global_asm;
use core::ptr::write_volatile;

#[cfg(not(conventional))]
mod ising_tile;
#[cfg(not(conventional))]
mod tile;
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

#[cfg(all(not(conventional), not(ple)))]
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

#[cfg(all(not(conventional), not(ple)))]
#[no_mangle]
extern "C" fn evaluate_cpu(
    input: &[u32; circuit::INPUT_WORDS],
    output: &mut [u32; circuit::OUTPUT_WORDS],
) {
    *output = circuit::evaluate(input);
}

#[cfg(not(conventional))]
struct Engine<'a> {
    ising: ising_tile::Ising<'a>,
    #[cfg(ple)]
    ple: tile_ple::TilePle<'a, { circuit::INPUT_WORDS }, { circuit::OUTPUT_WORDS }>,
}

#[cfg(conventional)]
type Engine = circuit::Circuit;

#[cfg(not(conventional))]
#[no_mangle]
extern "C" fn step(engine: &mut Engine, command: &Command, snapshot: &mut Snapshot) {
    let input = ising_tile::Inputs {
        rst: command.flags & 1 != 0,
        start: command.flags & 2 != 0,
        step_en: command.flags & 4 != 0,
        config: if command.flags & 8 != 0 {
            Some((command.index as usize, command.config))
        } else {
            None
        },
    };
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
    ising.tick(input, evaluate);
    *snapshot = Snapshot {
        flags: u32::from(ising.busy)
            | (u32::from(ising.done) << 1)
            | ((ising.temperature as u32) << 2)
            | ((ising.color as u32) << 5),
        sweeps: ising.sweeps,
        energy: ising.energy() as u32,
        count: ising.grid.words().iter().map(|word| word & 1).sum(),
    };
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
    #[cfg(not(conventional))]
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
            #[cfg(not(conventional))]
            let state = engine.ising.grid.words();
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
