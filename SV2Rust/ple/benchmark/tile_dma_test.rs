#![no_std]
#![no_main]
#![allow(dead_code)]

use core::arch::global_asm;
use core::ptr::{read_volatile, write_volatile};

mod tile_dma;
use tile_dma::{Error, Input, Offset, Operation, Output, Plan, Reduction, Region};
include!("experiment.rs");

global_asm!(
    r#"
.section .text.start,"ax"
.global _start
_start:
    lui sp, 0x100
    call run
1:  j 1b
"#
);

const STRIDE: usize = 10;
const GUARD: u32 = 0x55aa_55aa;
const OPERATIONS: [Operation; 6] = [
    Operation::Sum,
    Operation::Xor,
    Operation::And,
    Operation::Or,
    Operation::Min,
    Operation::Max,
];

fn summary(slot: usize, signed: bool, values: &[u8]) -> u32 {
    let mut result = 3;
    for &score in values {
        let value = if signed && score & 8 != 0 {
            u32::from(score) | 16
        } else {
            u32::from(score)
        };
        let sign = if signed { 16 } else { 0 };
        result = match slot {
            0 => (result + value) & 31,
            1 => result ^ value,
            2 => result & value,
            3 => result | value,
            4 if (value ^ sign) < (result ^ sign) => value,
            5 if (value ^ sign) > (result ^ sign) => value,
            _ => result,
        };
    }
    result
}

fn run_case(
    dma: &mut tile_dma::TileDma,
    rows: usize,
    cols: usize,
    seed: &[u8],
    expected: &[([u8; 70], [u8; 70])],
) {
    let base = dma.data_begin();
    let regions = [
        Region {
            start: base,
            end: base + (4 * rows * STRIDE) as u32,
        },
        Region {
            start: base + 0x1000,
            end: base + 0x1000 + (4 * rows * STRIDE) as u32,
        },
    ];
    for row in 0..rows {
        for col in 0..STRIDE {
            let value = if col < cols {
                u32::from(seed[row * cols + col])
            } else {
                GUARD
            };
            unsafe {
                write_volatile(
                    (regions[0].start as *mut u32).add(row * STRIDE + col),
                    value,
                );
                write_volatile(
                    (regions[1].start as *mut u32).add(row * STRIDE + col),
                    GUARD,
                );
            }
        }
    }
    dma.publish_cpu_writes();
    for (pass, (&operation, (want, scores))) in OPERATIONS.iter().zip(expected).enumerate() {
        let source = (pass % 2) as u8;
        let destination = source ^ 1;
        let inputs: [Input; 20] = core::array::from_fn(|port| {
            let tile_index = port / 5;
            let (dy, dx) = [(0, 0), (-1, 0), (1, 0), (0, -1), (0, 1)][port % 5];
            Input::Array {
                region: source,
                offset: Offset::new((tile_index / 2) as i16 + dy, (tile_index % 2) as i16 + dx),
                boundary: 0,
            }
        });
        let outputs: [Output; 12] = core::array::from_fn(|i| {
            let tile_index = i / 3;
            let offset = Offset::new((tile_index / 2) as i16, (tile_index % 2) as i16);
            if i % 3 == 0 {
                Output {
                    port: (tile_index * 2) as u8,
                    offset,
                    region: Some(destination),
                    reduce: None,
                }
            } else {
                Output {
                    port: (tile_index * 2 + 1) as u8,
                    offset,
                    region: None,
                    reduce: Some(((i % 3 - 1) as u8, 4)),
                }
            }
        });
        let unsigned = Reduction {
            operation,
            width: 5,
            signed: false,
            initial: 3,
        };
        let plan = Plan {
            rows: rows as u16,
            cols: cols as u16,
            stride: STRIDE as u16,
            tile_rows: 2,
            tile_cols: 2,
            regions: &regions,
            inputs: &inputs,
            outputs: &outputs,
            reductions: [
                unsigned,
                Reduction {
                    signed: true,
                    ..unsigned
                },
            ],
            replay: true,
        };
        dma.configure(&plan).unwrap();
        let results = dma.execute(0).unwrap();
        for (slot, result) in results.into_iter().enumerate() {
            assert_eq!(result, summary(pass, slot == 1, &scores[..rows * cols]));
        }
        dma.acquire_cpu();
        for row in 0..rows {
            for col in 0..STRIDE {
                let want = if col < cols {
                    u32::from(want[row * cols + col])
                } else {
                    GUARD
                };
                let address = regions[destination as usize].start as *const u32;
                assert_eq!(
                    unsafe { read_volatile(address.add(row * STRIDE + col)) },
                    want
                );
            }
        }
        if pass == 0 {
            let alias = [Output {
                region: Some(source),
                ..outputs[0]
            }];
            let invalid = Plan {
                outputs: &alias,
                ..plan
            };
            assert_eq!(dma.configure(&invalid), Err(Error::Aliasing));
        }
    }
}

fn errors(dma: &mut tile_dma::TileDma) {
    let base = dma.data_begin();
    let regions = [Region {
        start: base,
        end: base + 32,
    }];
    let inputs = [Input::Array {
        region: 0,
        offset: Offset::new(0, 0),
        boundary: 0,
    }];
    let invalid_outputs = [Output {
        port: 63,
        offset: Offset::new(0, 0),
        region: Some(0),
        reduce: None,
    }];
    let valid_outputs = [Output {
        port: 0,
        ..invalid_outputs[0]
    }];
    let plan = Plan {
        rows: 1,
        cols: 1,
        stride: 1,
        tile_rows: 1,
        tile_cols: 1,
        regions: &regions,
        inputs: &inputs,
        outputs: &invalid_outputs,
        reductions: [Reduction::DISABLED; 2],
        replay: true,
    };
    dma.configure(&plan).unwrap();
    assert_eq!(dma.execute(0), Err(Error::Hardware(10)));
    dma.configure(&Plan {
        outputs: &valid_outputs,
        ..plan
    })
    .unwrap();
    let write =
        |offset: usize, value| unsafe { write_volatile((0x1000_b000 + offset) as *mut u32, value) };
    // Bypass Rust validation to exercise the device's address and setup checks.
    write(216, 0x20000);
    assert_eq!(dma.execute(0), Err(Error::Hardware(9)));
    write(212, 0xffff_fffc);
    assert_eq!(dma.execute(0), Err(Error::Hardware(9)));
    write(200, 0);
    assert_eq!(dma.execute(0), Err(Error::Hardware(8)));
    assert_eq!(dma.execute(1024), Err(Error::InvalidProgram));
    let constants = [Input::Constant(1); 20];
    dma.configure(&Plan {
        inputs: &constants,
        outputs: &valid_outputs,
        ..plan
    })
    .unwrap();
    assert_eq!(dma.execute(0), Ok([0, 0]));

    // A launch with an incomplete descriptor must fail before issuing a read.
    write(220, 0);
    write(224, 0);
    write(232, 0);
    assert_eq!(dma.execute(0), Err(Error::Hardware(8)));
}

#[no_mangle]
extern "C" fn run() -> ! {
    let mut dma = unsafe {
        tile_dma::TileDma::attach(
            circuit::CODE,
            circuit::PLE_LANES,
            circuit::PLE_SCRATCH_WORDS,
        )
        .unwrap()
    };
    for &(rows, cols, seed, expected) in CASES {
        run_case(&mut dma, rows, cols, seed, expected);
    }
    errors(&mut dma);
    finish(0x5449_4c45)
}

fn finish(word: u32) -> ! {
    unsafe {
        write_volatile(0x100000 as *mut u32, word);
        write_volatile(0x100004 as *mut u32, 1);
    }
    loop {
        core::hint::spin_loop();
    }
}

#[panic_handler]
fn panic(info: &core::panic::PanicInfo) -> ! {
    finish(0xfefe_0000 | info.location().map_or(0, |loc| loc.line()))
}
