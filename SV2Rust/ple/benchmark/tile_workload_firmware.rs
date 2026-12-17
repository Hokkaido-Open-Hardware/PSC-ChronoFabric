#![no_std]
#![no_main]
#![allow(dead_code)]

use core::arch::global_asm;
use core::ptr::{read_volatile, write_volatile};
use tile_dma::Offset;

mod tile_dma;
#[cfg(ple)]
mod tile_ple;
include!("experiment.rs");

const TILE_ROWS: usize = 2;
const TILE_COLS: usize = 4;
const SITE_INPUTS: usize = INPUTS.len();
const SITE_OUTPUTS: usize = circuit::OUTPUT_WORDS / circuit::REPLICAS;
const PLANE_BYTES: usize = (ROWS * STRIDE * 4 + 31) & !31;
const GUARD: u32 = 0x55aa_55aa;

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

#[cfg(not(any(ple, dma)))]
global_asm!(
    r#"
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

extern "C" {
    fn measure(engine: *mut (), accumulators: *mut u32);
}

#[cfg(ple)]
type ManagedPle = tile_ple::TilePle<'static, { circuit::INPUT_WORDS }, { circuit::OUTPUT_WORDS }>;

struct Engine {
    base: usize,
    #[cfg(ple)]
    ple: ManagedPle,
    #[cfg(dma)]
    dma: tile_dma::TileDma,
}

fn sample(plane: usize, row: usize, col: usize) -> u32 {
    let n = (row * COLS + col) as u32;
    let bits = n
        .wrapping_mul(0x9e37_79b9)
        .rotate_right((plane * 9 + 3) as u32);
    (bits ^ ((plane + 1) as u32 * 0x0101_0101) ^ (n >> (plane + 1))) & SOURCE_MASKS[plane]
}

fn address(base: usize, plane: usize, row: usize, col: usize) -> *mut u32 {
    (base + plane * PLANE_BYTES + 4 * (row * STRIDE + col)) as *mut u32
}

fn offset(lane: usize) -> Offset {
    Offset::new((lane / TILE_COLS) as i16, (lane % TILE_COLS) as i16)
}

#[cfg(not(any(ple, dma)))]
#[no_mangle]
extern "C" fn evaluate_cpu(
    input: &[u32; circuit::INPUT_WORDS],
    output: &mut [u32; circuit::OUTPUT_WORDS],
) {
    *output = circuit::evaluate(input);
}

#[cfg(not(dma))]
#[no_mangle]
extern "C" fn step(engine: &mut Engine, accumulators: &mut [u32; 2]) {
    for tile_row in (0..ROWS).step_by(TILE_ROWS) {
        for tile_col in (0..COLS).step_by(TILE_COLS) {
            let inputs: [u32; circuit::INPUT_WORDS] = core::array::from_fn(|port| {
                let site = offset(port / SITE_INPUTS);
                let (plane, dy, dx) = INPUTS[port % SITE_INPUTS];
                let row = (tile_row as i32 + i32::from(site.row) + i32::from(dy)) as usize;
                let col = (tile_col as i32 + i32::from(site.col) + i32::from(dx)) as usize;
                if row < ROWS && col < COLS {
                    unsafe { read_volatile(address(engine.base, plane as usize, row, col)) }
                } else {
                    0
                }
            });
            #[cfg(ple)]
            let outputs = engine.ple.evaluate(&inputs);
            #[cfg(not(ple))]
            let outputs = {
                extern "C" {
                    fn measure_kernel(input: *const u32, output: *mut u32);
                }
                let mut outputs = [0; circuit::OUTPUT_WORDS];
                unsafe { measure_kernel(inputs.as_ptr(), outputs.as_mut_ptr()) };
                outputs
            };
            for lane in 0..circuit::REPLICAS {
                let site = offset(lane);
                let row = tile_row + site.row as usize;
                let col = tile_col + site.col as usize;
                if row < ROWS && col < COLS {
                    let output = outputs[lane * SITE_OUTPUTS];
                    unsafe {
                        write_volatile(address(engine.base, SOURCE_MASKS.len(), row, col), output)
                    };
                    accumulators[0] = accumulators[0].wrapping_add(output);
                    if SITE_OUTPUTS > 1 {
                        accumulators[1] =
                            accumulators[1].wrapping_add(outputs[lane * SITE_OUTPUTS + 1]);
                    }
                }
            }
        }
    }
}

#[cfg(dma)]
#[no_mangle]
extern "C" fn step(engine: &mut Engine, accumulators: &mut [u32; 2]) {
    use tile_dma::{Input, Operation, Output, Plan, Reduction, Region};
    let regions: [Region; SOURCE_MASKS.len() + 1] = core::array::from_fn(|plane| Region {
        start: (engine.base + plane * PLANE_BYTES) as u32,
        end: (engine.base + (plane + 1) * PLANE_BYTES) as u32,
    });
    let inputs: [Input; circuit::INPUT_WORDS] = core::array::from_fn(|port| {
        let site = offset(port / SITE_INPUTS);
        let (region, dy, dx) = INPUTS[port % SITE_INPUTS];
        Input::Array {
            region,
            offset: Offset::new(site.row + dy, site.col + dx),
            boundary: 0,
        }
    });
    let outputs: [Output; circuit::OUTPUT_WORDS] = core::array::from_fn(|port| {
        let output = port % SITE_OUTPUTS;
        Output {
            region: (output == 0).then_some(SOURCE_MASKS.len() as u8),
            port: port as u8,
            offset: offset(port / SITE_OUTPUTS),
            reduce: Some((output as u8, 32)),
        }
    });
    let sum = Reduction {
        operation: Operation::Sum,
        width: 32,
        signed: false,
        initial: 0,
    };
    engine
        .dma
        .configure(&Plan {
            rows: ROWS as u16,
            cols: COLS as u16,
            stride: STRIDE as u16,
            tile_rows: TILE_ROWS as u16,
            tile_cols: TILE_COLS as u16,
            regions: &regions,
            inputs: &inputs,
            outputs: &outputs,
            reductions: [sum; 2],
            replay: true,
        })
        .unwrap();
    *accumulators = engine.dma.execute(0).unwrap();
}

#[no_mangle]
extern "C" fn run() -> ! {
    assert_eq!(TILE_ROWS * TILE_COLS, circuit::REPLICAS);
    assert_eq!(circuit::INPUT_WORDS, circuit::REPLICAS * SITE_INPUTS);
    #[cfg(dma)]
    let dma = unsafe {
        tile_dma::TileDma::attach(
            circuit::CODE,
            circuit::PLE_LANES,
            circuit::PLE_SCRATCH_WORDS,
        )
        .unwrap()
    };
    let mut engine = Engine {
        #[cfg(dma)]
        base: dma.data_begin() as usize,
        #[cfg(not(dma))]
        base: 0x0014_0000,
        #[cfg(dma)]
        dma,
        #[cfg(ple)]
        ple: unsafe {
            ManagedPle::attach(
                circuit::CODE,
                circuit::PLE_LANES,
                circuit::PLE_SCRATCH_WORDS,
                &circuit::INPUT_MASKS,
            )
        },
    };
    let output_plane = SOURCE_MASKS.len();
    for row in 0..ROWS {
        for col in 0..STRIDE {
            for plane in 0..=output_plane {
                let value = if plane != output_plane && col < COLS {
                    sample(plane, row, col)
                } else {
                    GUARD
                };
                unsafe { write_volatile(address(engine.base, plane, row, col), value) };
            }
        }
    }
    #[cfg(dma)]
    engine.dma.publish_cpu_writes();
    let mut accumulators = [0; 2];
    unsafe {
        measure(
            (&mut engine as *mut Engine).cast(),
            accumulators.as_mut_ptr(),
        )
    };
    #[cfg(dma)]
    engine.dma.acquire_cpu();

    for value in accumulators {
        emit(value);
    }
    for row in 0..ROWS {
        for col in 0..STRIDE {
            let value = unsafe { read_volatile(address(engine.base, output_plane, row, col)) };
            if col < COLS {
                emit(value);
            } else {
                assert_eq!(value, GUARD);
            }
        }
    }
    stop()
}

fn emit(word: u32) {
    unsafe { write_volatile(0x100000 as *mut u32, word) }
}

fn stop() -> ! {
    unsafe { write_volatile(0x100004 as *mut u32, 1) };
    loop {
        core::hint::spin_loop();
    }
}

#[panic_handler]
fn panic(info: &core::panic::PanicInfo) -> ! {
    emit(0xfefe_0000 | info.location().map_or(0, |loc| loc.line()));
    stop()
}
