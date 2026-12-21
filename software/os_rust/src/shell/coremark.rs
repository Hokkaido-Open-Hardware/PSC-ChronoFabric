//! Single-context EEMBC CoreMark. All reporting uses the shell's U-mode ABI.
use crate::api::user::print;
use core::ffi::{c_char, CStr};

#[repr(C)]
#[derive(Default)]
struct Measurement {
    cycles: u64,
    validated: u32,
    list: u16,
    matrix: u16,
    state: u16,
    final_crc: u16,
}

extern "C" {
    static psc_coremark_compiler: c_char;
    fn psc_coremark_measure(hz: u32, seed: u32, iterations: u32, out: *mut Measurement);
}

struct Run {
    iterations: u32,
    result: Measurement,
}

fn measure(hz: u32, seed: u32) -> Result<Run, &'static str> {
    // Each attempt re-enters official main with fresh data. Aim for 12 s
    // to tolerate cold caches in the pilot. Bound retries on a faulty timer.
    let mut iterations = 10;
    for _ in 0..4 {
        let mut result = Measurement::default();
        // The foreground shell owns the static dataset until main returns.
        unsafe { psc_coremark_measure(hz, seed, iterations, &mut result) }
        if result.cycles == 0 {
            return Err("cycle counter did not advance");
        }
        if result.cycles >= 10 * u64::from(hz) {
            return Ok(Run { iterations, result });
        }
        let target = 12 * u128::from(hz) * u128::from(iterations);
        let next = target.div_ceil(u128::from(result.cycles));
        if next > i32::MAX as u128 {
            return Err("iteration count out of range");
        }
        iterations = next as u32;
    }
    Err("could not reach the 10 second minimum")
}

fn report(label: &str, run: &Run, hz: u32) {
    let m = &run.result;
    let hz = u64::from(hz);
    let seconds = m.cycles / hz;
    let fraction = (m.cycles % hz) * 1_000_000 / hz;
    let crc = if m.validated == 1 { "PASS" } else { "FAIL" };
    print(format_args!(
        "{label}\nIterations: {}\nTotal CPU cycles: {}\nTotal time: {seconds}.{fraction:06} s\n\
         CRC: {crc} (list 0x{:04x}, matrix 0x{:04x}, state 0x{:04x}, final 0x{:04x})\n",
        run.iterations, m.cycles, m.list, m.matrix, m.state, m.final_crc
    ));
}

pub(super) fn run() {
    let (cpu, memory) = if cfg!(feature = "ae350") {
        ("AE350", "DDR3")
    } else {
        ("PSC CPU_V1", "SDRAM")
    };
    let hz: u32 = env!("COREMARK_CPU_HZ").parse().unwrap();
    // C exports the compiler's NUL-terminated version string in .rodata.
    let compiler = unsafe { CStr::from_ptr(&raw const psc_coremark_compiler) }
        .to_str()
        .unwrap_or("unknown");
    print(format_args!(
        "CoreMark 1.0\nCPU: {cpu}\nCPU frequency (configured): {hz} Hz\n\
         Dataset: 2000 bytes (2 KB)\nCode, stack, static data: {memory}\n\
         Compiler version: {compiler}\nCompiler flags: {}\n\
         Running performance and validation (at least 10 s each)...\n",
        env!("COREMARK_FLAGS")
    ));
    let runs = measure(hz, 0).and_then(|perf| measure(hz, 0x3415).map(|check| (perf, check)));
    let (perf, validation) = match runs {
        Ok(pair) => pair,
        Err(reason) => return print(format_args!("coremark: {reason}, score invalid\n")),
    };
    report("Performance (0, 0, 0x66)", &perf, hz);
    report("Validation (0x3415, 0x3415, 0x66)", &validation, hz);
    if perf.result.validated != 1 || validation.result.validated != 1 {
        return print(format_args!("coremark: validation failed, score invalid\n"));
    }
    // The upstream integer seconds output loses precision. Scale directly
    // from performance cycles, rounding only once per displayed value.
    let cycles = u128::from(perf.result.cycles);
    let n = u128::from(perf.iterations);
    let score = (n * u128::from(hz) * 1000 + cycles / 2) / cycles;
    let per_mhz = (n * 1_000_000_000_000 + cycles / 2) / cycles;
    print(format_args!(
        "CoreMark (Iterations/sec): {}.{:03}\nCoreMark/MHz: {}.{:06}\n",
        score / 1000,
        score % 1000,
        per_mhz / 1_000_000,
        per_mhz % 1_000_000
    ));
}
