//! Integer-only virtual clock analysis. All rates are derived after sampling.
use core::fmt::{self, Write};

const MARGIN: u32 = 20;
const KEEP: u128 = (100 - MARGIN) as u128;

#[inline(always)]
pub fn cycles(mut sample: impl FnMut() -> (u32, u32, u32)) -> u64 {
    loop {
        let (hi, lo, check) = sample();
        if hi == check {
            return (hi as u64) << 32 | lo as u64;
        }
    }
}

#[derive(Default)]
pub struct Stats {
    pub ticks: u64,
    total: u64,
    min: u64,
    max: u64,
    misses: u64,
    overrun: u64,
    worst_tick: u64,
    actual: u64,
    late_start: u64,
}

impl Stats {
    pub fn record(&mut self, elapsed: u64, budget: u64, delay: u64) -> Option<()> {
        if elapsed == 0 {
            return None;
        }
        // E2E samples exclude pacing. A missed release still counts against the deadline.
        let response = elapsed.checked_add(delay)?;
        self.total = self.total.checked_add(elapsed)?;
        self.min = if self.ticks == 0 {
            elapsed
        } else {
            self.min.min(elapsed)
        };
        self.max = self.max.max(elapsed);
        self.ticks += 1;
        if budget != 0 && response > budget {
            self.misses += 1;
            if response - budget > self.overrun {
                self.overrun = response - budget;
                self.worst_tick = self.ticks;
                self.actual = elapsed;
                self.late_start = delay;
            }
        }
        Some(())
    }

    pub fn safe(&self, clock: u32) -> u32 {
        if self.max == 0 {
            return 0;
        }
        (clock as u128 * KEEP / (100 * self.max as u128)) as u32
    }

    fn status(&self, clock: u32, target: u32) -> &'static str {
        let demand = target as u128 * self.max as u128;
        if demand * 100 <= clock as u128 * KEEP {
            "PASS"
        } else if demand <= clock as u128 {
            "WARNING"
        } else {
            "FAIL"
        }
    }

    pub fn report(
        &self,
        w: &mut impl Write,
        clock: u32,
        target: u32,
        overhead: u64,
    ) -> fmt::Result {
        self.write_report(w, clock, target, overhead, None)
    }

    /// One sample is a full sweep. The caller chooses the counter's clock.
    pub fn report_sweeps(
        &self,
        w: &mut impl Write,
        clock: u32,
        mode: &str,
        neurons: u32,
    ) -> fmt::Result {
        self.write_report(w, clock, 0, 0, Some((mode, neurons)))
    }

    fn write_report(
        &self,
        w: &mut impl Write,
        clock: u32,
        target: u32,
        overhead: u64,
        sweep: Option<(&str, u32)>,
    ) -> fmt::Result {
        if self.ticks == 0 || clock == 0 || target > clock {
            return Err(fmt::Error);
        }
        let c = clock as u128;
        let n = self.ticks as u128;
        let max = self.max as u128;
        let t = target as u128;
        writeln!(
            w,
            "==================================================\n\
             PSC-FPGA Virtual Logic Timing Report\n\
            =================================================="
        )?;
        writeln!(w, "System Clock       : {}", Hz(c, 1))?;
        if let Some((mode, neurons)) = sweep {
            writeln!(w, "Execution Mode     : {mode}")?;
            writeln!(w, "Measured Ticks     : {} (1 tick = 1 sweep)", self.ticks)?;
            writeln!(w, "Neurons per Tick   : {neurons}")?;
            writeln!(
                w,
                "Neuron updates/s   : {}",
                Decimal(c * n * neurons as u128, self.total as u128)
            )?;
        } else {
            writeln!(
                w,
                "Execution Mode     : Rust (E2E)\n\
                Measured Ticks     : {}\n\
                Counter read pair  : {} clk (included)",
                self.ticks, overhead
            )?;
        }
        writeln!(
            w,
            "--- Execution Cycles ---\n\
            Min Cycles         : {} clk/tick\n\
            Avg Cycles         : {} clk/tick\n\
            Max Cycles         : {} clk/tick",
            self.min,
            Decimal(self.total as u128, n),
            self.max
        )?;
        writeln!(
            w,
            "--- Virtual Clock Frequency ---\n\
            Peak Fmax          : {}\n\
            Average Fmax       : {}\n\
            Worst Fmax         : {}\n\
            Safe Fmax          : {}\n\
            Safety Margin      : {} %",
            Hz(c, self.min as u128),
            Hz(c * n, self.total as u128),
            Hz(c, max),
            Hz(c * KEEP, 100 * max),
            MARGIN
        )?;
        if t != 0 {
            let budget = c / t;
            let safe = c * KEEP;
            let demand = t * max * 100;
            writeln!(
                w,
                "--- Timing Analysis ---\n\
            Target Clock       : {}\n\
            Cycle Budget       : {} clk\n\
            Worst Cycles       : {} clk\n\
            Cycle Slack        : {}{} clk\n\
            Clock Margin       : {}{}\n\
            Utilization        : {} %\n\
            Timing Status      : {}",
                Hz(t, 1),
                budget as u64,
                self.max,
                sign(budget, max),
                budget.abs_diff(max) as u64,
                sign(safe, demand),
                Hz(safe.abs_diff(demand), 100 * max),
                Decimal(max * 100, budget),
                self.status(clock, target)
            )?;
            if self.misses > 0 {
                writeln!(
                    w,
                    "[WARNING] Virtual clock timing violation!\n\
            Tick               : {}\n\
            Actual Cycles      : {} clk\n\
            Start Delay        : {} clk\n\
            Overrun            : +{} clk",
                    self.worst_tick, self.actual, self.late_start, self.overrun
                )?;
            }
            writeln!(
                w,
                "Deadline Miss Count: {}\n\
            Maximum Overrun Cycles: {}\n\
            Total Tick Count   : {}\n\
            Deadline Miss Rate : {} %",
                self.misses,
                self.overrun,
                self.ticks,
                Decimal(self.misses as u128 * 100, n)
            )?;
        }
        writeln!(
            w,
            "Observed virtual timing only. No WCET or physical FPGA Fmax guarantee.\n\
            =================================================="
        )
    }
}

fn sign(a: u128, b: u128) -> char {
    if a < b {
        '-'
    } else {
        '+'
    }
}
struct Decimal(u128, u128);
impl fmt::Display for Decimal {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        let rounded = (self.0 * 100 + self.1 / 2) / self.1;
        // A utilization above 2^64 percent can require two groups on RV32.
        let whole = rounded / 100;
        if whole > u64::MAX as u128 {
            let base = 1_000_000_000u128;
            return write!(
                f,
                "{}{:09}.{:02}",
                (whole / base) as u64,
                (whole % base) as u32,
                (rounded % 100) as u32
            );
        }
        write!(f, "{}.{:02}", whole as u64, (rounded % 100) as u32)
    }
}
struct Hz(u128, u128);
impl fmt::Display for Hz {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        let (scale, unit) = if self.0 >= 1_000_000 * self.1 {
            (1_000_000, "MHz")
        } else if self.0 >= 1000 * self.1 {
            (1000, "kHz")
        } else {
            (1, "Hz")
        };
        write!(f, "{} {}", Decimal(self.0, self.1 * scale), unit)
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn sweep_rates_use_total_cycles_and_counter_clock() {
        for (hz, scale) in [(80_000_000, 1), (800_000_000, 10)] {
            let mut s = Stats::default();
            for cycles in [1_000_000, 3_000_000] {
                s.record(cycles * scale, 0, 0).unwrap();
            }
            let mut output = String::new();
            s.report_sweeps(&mut output, hz, "Compute", 100_000).unwrap();
            assert!(output.contains("Measured Ticks     : 2 (1 tick = 1 sweep)"));
            assert!(output.contains("Average Fmax       : 40.00 Hz"));
            assert!(output.contains("Neuron updates/s   : 4000000.00"));
            assert!(output.contains(&format!("Avg Cycles         : {}.00", 2_000_000 * scale)));
        }
    }
    #[test]
    fn frequencies_and_deadlines() {
        let mut s = Stats::default();
        for e in [380, 385, 450] {
            s.record(e, 405, 0).unwrap();
        }
        let mut report = String::new();
        s.report(&mut report, 81_000_000, 200_000, 20).unwrap();
        println!("{report}");
        for part in [
            "405.00 clk/tick",
            "213.16 kHz",
            "200.00 kHz",
            "180.00 kHz",
            "144.00 kHz",
            "-45 clk",
            "-56.00 kHz",
            "111.11 %",
            "33.33 %",
            "FAIL",
        ] {
            assert!(report.contains(part), "{part}");
        }
        assert_eq!((s.misses, s.overrun, s.worst_tick), (1, 45, 3));
        assert_eq!(s.safe(81_000_000), 144_000);
        for (hz, status) in [
            (144000, "PASS"),
            (144001, "WARNING"),
            (180000, "WARNING"),
            (180001, "FAIL"),
        ] {
            assert_eq!(s.status(81_000_000, hz), status);
        }
        assert_eq!(s.status(80_999_999, 144_000), "WARNING");
        assert_eq!(s.status(80_999_999, 180_000), "FAIL");
    }
    #[test]
    fn delayed_start() {
        let mut s = Stats::default();
        s.record(90, 100, 10).unwrap();
        s.record(90, 100, 11).unwrap();
        assert_eq!((s.max, s.misses, s.overrun), (90, 1, 1));
    }
    #[test]
    fn rollover_and_limits() {
        let mut samples = [(7, u32::MAX, 8), (8, 1, 8)].into_iter();
        assert_eq!(cycles(|| samples.next().unwrap()), (8u64 << 32) + 1);
        let mut s = Stats::default();
        assert!(s.record(0, 0, 0).is_none());
        s.record(u64::MAX, u64::MAX, 0).unwrap();
        assert_eq!(s.misses, 0);
        assert!(s.record(1, 0, 0).is_none());
        assert_eq!(s.safe(u32::MAX), 0);
        let mut report = String::new();
        s.report(&mut report, 1, 1, 1).unwrap();
        assert!(report.contains("1844674407370955161500.00 %"));
        assert!(s.report(&mut report, 1, 2, 1).is_err());
        assert!(Stats::default().report(&mut report, 1, 0, 1).is_err());
        assert_eq!(Hz(101, 2).to_string(), "50.50 Hz");
    }
}
