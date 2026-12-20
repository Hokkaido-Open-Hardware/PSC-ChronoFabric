// U-mode PSC-OS diagnostic. No direct MMIO and no delay loops.
#![no_std]
#![no_main]

use core::arch::asm;
use core::fmt::{self, Write};
#[allow(dead_code)]
mod syscall;
use syscall::{PleProgram, PLE_INSTALL, PLE_NO_ENTRY, PLE_STEP, SYS_PLE};
include!("transport.rs");
include!("fixture.rs");

struct Console;
impl Write for Console {
    fn write_str(&mut self, s: &str) -> fmt::Result {
        for b in s.bytes() {
            unsafe { asm!("ecall", inout("a0") b as u32 => _, in("a3") syscall::SYS_PUTCHAR) }
        }
        Ok(())
    }
}

fn exit(status: u32) -> ! {
    unsafe { asm!("ecall", in("a0") status, in("a3") syscall::SYS_EXIT, options(noreturn)) }
}

fn install(code: &[u64], count: usize, rows: Option<&[u16]>, eval: u32) -> Result<(), i32> {
    let program = PleProgram {
        hardware_lanes: 8,
        active_lanes: 8,
        wide: 1,
        code: code.as_ptr() as u32,
        code_slots: code.len() as u32,
        seeds: 0,
        seed_words: 0,
        input_words: 4,
        output_words: count as u32,
        output_state_rows: rows.map_or(0, |r| r.as_ptr() as u32),
        eval_pc: eval,
        async_pc: PLE_NO_ENTRY,
    };
    ple_call(PLE_INSTALL, &program as *const _ as u32, 0)
}

fn step(t: usize) -> Result<[u32; 64], i32> {
    let mut out = [0; 64];
    ple_call(PLE_STEP, INPUT[t].as_ptr() as u32, out.as_mut_ptr() as u32)?;
    Ok(out)
}

fn run() -> Result<u32, i32> {
    let mut failures = 0;
    let mut diff = 0;
    install(&CODE, 4, None, EVAL)?;
    for (t, expected) in OUTPUT.iter().enumerate() {
        let got = step(t)?;
        if &got[..4] != expected {
            if diff < 2 {
                let _ = writeln!(Console, "OUT tick={t} ref={expected:?} got={:?}", &got[..4]);
            }
            diff += 1;
        }
    }
    let _ = writeln!(Console, "OUT mismatched ticks={diff}/64");
    failures += diff;

    // State output and eval_pc cannot be used together in the PSC-OS ABI.
    // Reinstall before each independent pass. Check every row, even on invalid ticks.
    for (start, end) in [(0, 64), (64, 100)] {
        let mut rows = [0u16; 64];
        for (i, row) in rows.iter_mut().enumerate() {
            *row = (start + i) as u16;
        }
        install(&CODE, end - start, Some(&rows), PLE_NO_ENTRY)?;
        let mut errors = [0; 5];
        for t in 0..64 {
            let out = step(t)?;
            for r in start..end {
                let got = out[r - start];
                let expected = match r {
                    0 => OUTPUT[t][2],
                    1 => OUTPUT[t][1],
                    _ => STATE[t][r - 2] as u32,
                };
                let layer = match r {
                    0..=1 => 0,
                    2..=17 => 3,
                    18..=81 => 2,
                    82..=97 => 1,
                    _ => 4,
                };
                if got != expected {
                    if errors[layer] < 2 {
                        let name = ["score", "hidden1", "hidden2", "hidden3", "valid"][layer];
                        let _ =
                            writeln!(Console, "{name} tick={t} row={r} ref={expected} got={got}");
                    }
                    errors[layer] += 1;
                    failures += 1;
                }
            }
        }
        let _ = writeln!(
            Console,
            "rows [{start},{end}) errors [score,h1,h2,h3,valid]={errors:?}"
        );
    }
    for (base, code) in [(0, &TEMP0), (64, &TEMP1), (0, &TEMP2), (64, &TEMP3)] {
        install(code, 64, None, PLE_NO_ENTRY)?;
        let out = step(0)?;
        let mut bad = 0;
        for (i, &got) in out.iter().enumerate() {
            let idx = (i + base) ^ 7;
            let expected = code[idx] as u32;
            if got != expected {
                if bad < 3 {
                    let _ = writeln!(Console, "TEMP idx={idx} ref={expected:08x} got={got:08x}");
                }
                failures += 1;
                bad += 1;
            }
        }
        let _ = writeln!(Console, "TEMP base={base} errors={bad}/64");
    }
    Ok(failures)
}

#[no_mangle]
#[link_section = ".text.start"]
pub extern "C" fn _start(_: u32, _: u32) -> ! {
    match run() {
        Ok(0) => {
            let _ = writeln!(Console, "NNDIAG2 PASS");
            exit(0)
        }
        Ok(_) => {
            let _ = writeln!(Console, "NNDIAG2 MISMATCH");
            exit(1)
        }
        Err(e) => {
            let _ = writeln!(Console, "NNDIAG2 SYS_PLE error {e}");
            exit(2)
        }
    }
}

#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! {
    exit(3)
}
