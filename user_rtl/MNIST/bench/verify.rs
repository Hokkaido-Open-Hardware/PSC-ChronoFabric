// Functional check only. Run the firmware's layer code with a local
// stream window and an interpreter for the emitted VLIW subset.
use std::cell::RefCell;
use std::fs;
include!("layers.rs");

struct Window {
    code: Vec<[u64; 8]>,
    data: Vec<u32>,
    cursor: usize,
    lines: usize,
}

fn words(path: &str) -> Vec<u32> {
    fs::read(path)
        .unwrap()
        .chunks_exact(4)
        .map(|v| u32::from_le_bytes(v.try_into().unwrap()))
        .collect()
}

thread_local! {
    static MODEL: Vec<u32> = words("model.bin");
    static DEVICE: RefCell<Window> = RefCell::new(Window {
        code: vec![], data: vec![0; 65536], cursor:0, lines:0
    });
}

fn model(i: usize) -> u32 {
    MODEL.with(|w| w[i])
}

fn execute(code: &[[u64; 8]], input: &[u32], output: &mut [u32]) {
    let mut reg = [0u32; 256];
    reg[128..136].copy_from_slice(input);
    for row in code {
        // All sources in a bundle see the same pre-write values.
        let mut writes = [(255, 0); 8];
        for (lane, &ins) in row.iter().enumerate() {
            let op = ins >> 58;
            if op == 63 {
                continue;
            }
            let a = reg[(ins >> 38) as u8 as usize];
            let b = reg[(ins >> 30) as u8 as usize];
            let d = (ins >> 46 & 127) as usize;
            let val = match op {
                0 => a,
                8 => a.wrapping_add(b),
                10 => a.checked_shl(b).unwrap_or(0),
                11 => a.checked_shr(b).unwrap_or(0),
                12 => ((a as i32) >> b.min(31)) as u32,
                34 => ins as u32,
                37 => {
                    output[d] = a;
                    continue;
                }
                38 => {
                    assert_eq!(ins as u32, 0);
                    return;
                }
                41 => (a & 65535) * (b & 65535),
                _ => panic!("unexpected op {op}"),
            };
            writes[lane] = (d, val & (u32::MAX >> (31 - ((ins >> 53) & 31))));
        }
        for (d, v) in writes {
            reg[d] = v;
        }
    }
    panic!("missing END");
}

fn write(port: usize, v: u32) {
    DEVICE.with_borrow_mut(|dev| match port {
        184 => dev.cursor = v as usize,
        188 => {
            assert!(dev.cursor < 32768);
            dev.data[dev.cursor] = v;
            dev.cursor += 1;
        }
        152 => dev.lines = (v as usize & 4095) + 1,
        160 => assert_eq!(v as usize, (dev.lines - 1) << 12),
        164 => {
            assert_eq!(v, 0);
            assert_eq!(dev.cursor, dev.lines * 8);
            let (src, dst) = dev.data.split_at_mut(32768);
            for i in 0..dev.lines {
                execute(&dev.code, &src[i * 8..][..8], &mut dst[i * 8..][..8]);
            }
        }
        _ => panic!(),
    })
}
fn read(port: usize) -> u32 {
    if port == 180 {
        return 0;
    }
    assert_eq!(port, 188);
    DEVICE.with_borrow_mut(|dev| {
        assert!((32768..32768 + dev.lines * 8).contains(&dev.cursor));
        dev.cursor += 1;
        dev.data[dev.cursor - 1]
    })
}

fn main() {
    let name = std::env::args().nth(1).unwrap();
    let instructions: Vec<_> = fs::read_to_string(format!("{name}/code.hex"))
        .unwrap()
        .lines()
        .map(|s| u64::from_str_radix(s, 16).unwrap())
        .collect();
    DEVICE.with_borrow_mut(|dev| {
        dev.code = instructions
            .chunks_exact(8)
            .map(|r| r.try_into().unwrap())
            .collect()
    });
    let reference = words("rust.bin");
    let images = fs::read("images.bin").unwrap();
    let labels = fs::read("labels.bin").unwrap();
    let mut correct = 0;
    for (n, x) in images.chunks_exact(784).enumerate() {
        let mut scores = [0; 12];
        let mut a = [0; 128];
        let mut b = [0; 64];
        dense(x, 0, &mut a, 10, &mut scores);
        dense(&a, 25216, &mut b, 8, &mut scores);
        dense(&b, 27328, &mut [], 0, &mut scores);
        let mut best = 0;
        for j in 0..10 {
            assert_eq!(
                scores[j] as u32,
                reference[10 * n + j],
                "image {n} score {j}"
            );
            if scores[j] > scores[best] {
                best = j;
            }
        }
        correct += usize::from(best == labels[n] as usize);
    }
    assert_eq!(images.len(), 7840000);
    // Check the empty input case and a two-batch first layer.
    for x in [0u8, 255] {
        let mut a = [0; 128];
        dense(&[x; 784], 0, &mut a, 10, &mut [0; 12]);
        for (i, &v) in a.iter().enumerate() {
            let row = i / 4 * 788;
            let mut acc = model(row + i % 4) as i32;
            for k in 0..784 {
                acc += x as i32 * model(row + 4 + k).to_le_bytes()[i % 4] as i8 as i32;
            }
            assert_eq!(v, ((acc.max(0) + 512) >> 10).min(255) as u8);
        }
    }
    println!("PASS {name} VLIW 100000 scores, {correct}/10000 correct, zero and full layers");
}
