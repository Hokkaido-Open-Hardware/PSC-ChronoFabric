#![no_std]
#![no_main]

use circuit::{Circuit, Inputs, Outputs};
use core::arch::asm;
use core::fmt::{self, Write};

#[allow(dead_code)]
#[path = "syscall.rs"]
mod syscall;

include!("vectors.rs");

struct Console;

impl Write for Console {
    fn write_str(&mut self, text: &str) -> fmt::Result {
        for byte in text.bytes() {
            unsafe {
                asm!("ecall", inout("a0") byte as u32 => _, in("a3") syscall::SYS_PUTCHAR);
            }
        }
        Ok(())
    }
}

fn exit(code: u32) -> ! {
    unsafe { asm!("ecall", in("a0") code, in("a3") syscall::SYS_EXIT, options(noreturn)) }
}

mod timing;
include!("clock.rs");
use syscall::{FPGA_AUTO, FPGA_BENCH, FPGA_MONITOR};
use timing::Stats;

#[inline(always)]
fn now() -> u64 {
    timing::cycles(|| unsafe {
        let (hi, lo, check);
        asm!("rdcycleh {0}", "rdcycle {1}", "rdcycleh {2}",
             out(reg) hi, out(reg) lo, out(reg) check, options(nostack));
        (hi, lo, check)
    })
}

fn stop_requested() -> bool {
    let byte: u32;
    unsafe {
        asm!("ecall",out("a0") byte,in("a3") syscall::SYS_GETCHAR_TIMEOUT);
    }
    matches!(byte, 3 | 113)
}

const SAMPLES: u64 = 10_000;

fn check_ple<T>(result: Result<T, i32>) -> Option<T> {
    match result {
        Ok(value) => Some(value),
        Err(code) => {
            let _ = writeln!(Console, "PSC-OS PLE error {code}");
            None
        }
    }
}

// Each invocation owns fresh state. Only the original unpaced run prints vectors.
#[inline(never)]
fn run<const BATCH: bool>(target: u32, bench: bool, monitor: bool) -> Option<Stats> {
    let mut circuit = check_ple(open_circuit())?;
    let mut stats = Stats::default();
    let budget = CPU_CLOCK_HZ.checked_div(target).unwrap_or(0) as u64;
    let mut inputs = VECTORS.iter().cycle();
    let mut release = None;
    let limit = if bench { SAMPLES } else { VECTORS.len() as u64 };
    let mut fraction = 0u64;
    let remainder = CPU_CLOCK_HZ.checked_rem(target).unwrap_or(0) as u64;
    // Bounded stack use (2 KiB). Defer statistics until after the timed burst.
    // Keep the release timeline across batches so collection delays stay visible.
    let mut samples = [(0u64, 0u64); 128];
    loop {
        let count = if !BATCH || monitor && target < 256 {
            1
        } else if monitor {
            samples.len()
        } else {
            (limit - stats.ticks).min(samples.len() as u64) as usize
        };
        for sample in &mut samples[..count] {
            let start = loop {
                let stamp = now();
                if !BATCH || release.is_none_or(|r| (stamp.wrapping_sub(r) as i64) >= 0) {
                    break stamp;
                }
            };
            let input = inputs.next()?;
            let input = unsafe { core::ptr::read_volatile(input) };
            let result = core::hint::black_box(step_circuit(&mut circuit, input));
            let end = now();
            let output = check_ple(result)?;
            let scheduled = release.unwrap_or(start);
            *sample = (end.wrapping_sub(start), start.wrapping_sub(scheduled));
            if BATCH {
                // Distribute fractional periods without division in the hot path.
                fraction += remainder;
                let carry = target != 0 && fraction >= target as u64;
                if carry {
                    fraction -= target as u64;
                }
                let next = scheduled.wrapping_add(budget + carry as u64);
                release = Some(if (end.wrapping_sub(next) as i64) > 0 {
                    end
                } else {
                    next
                });
            } else if !bench {
                let _ = writeln!(Console, "tick {}: {:?}", stats.ticks, output);
            }
        }
        for &(elapsed, delay) in &samples[..count] {
            stats.record(elapsed, budget, delay)?;
        }
        if monitor {
            if (stats.ticks % 256 == 0 || target < 256) && stop_requested() {
                break;
            }
        } else if stats.ticks == limit {
            break;
        }
    }
    Some(stats)
}

fn execute(flags: u32, mut target: u32) -> Option<()> {
    if target > CPU_CLOCK_HZ {
        return None;
    }
    let mut overhead = u64::MAX;
    for _ in 0..16 {
        let a = now();
        overhead = overhead.min(now().wrapping_sub(a));
    }
    if overhead == 0 {
        return None;
    }
    if flags & (FPGA_BENCH | FPGA_AUTO) != 0 {
        // Reuse the paced loop with zero period. Every release is immediately
        // ready, while the input, tick and output instructions stay identical.
        let stats = run::<true>(0, true, false)?;
        stats.report(&mut Console, CPU_CLOCK_HZ, 0, overhead).ok()?;
        if flags & FPGA_BENCH != 0 {
            return Some(());
        }
        target = stats.safe(CPU_CLOCK_HZ);
        if target == 0 {
            return None;
        }
    }
    let monitor = flags & FPGA_MONITOR != 0;
    if monitor {
        let _ = writeln!(Console, "Monitoring until q or Ctrl-C");
    }
    if target == 0 {
        run::<false>(0, false, false)
    } else {
        run::<true>(target, false, monitor)
    }?
    .report(&mut Console, CPU_CLOCK_HZ, target, overhead)
    .ok()
}

#[no_mangle]
#[link_section = ".text.start"]
pub extern "C" fn _start(flags: u32, target: u32) -> ! {
    if execute(flags, target).is_none() {
        let _ = writeln!(
            Console,
            "Timing unavailable: check CPU_V1 cycle CSR, clock range or counter overflow"
        );
        exit(1)
    }
    exit(0)
}

#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! {
    exit(1)
}
