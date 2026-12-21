//! AE350 EXTS timer interrupts do not arrive as PSC-ONE machine timer IRQs.
//! Use the core cycle counter with the selected AE350 PLL setting.
use core::arch::asm;

const CYCLES_PER_US: u64 = match option_env!("AE350_CORE_MHZ") {
    Some(mhz) => match mhz.as_bytes() {
        b"80" => 80,
        b"800" => 800,
        _ => panic!("Unsupported AE350 frequency"),
    },
    None => 800,
};
static mut START: Option<u64> = None;

unsafe fn cycles() -> u64 {
    loop {
        let (high, low, check): (u32, u32, u32);
        asm!("rdcycleh {high}", "rdcycle {low}", "rdcycleh {check}",
             high = out(reg) high, low = out(reg) low, check = out(reg) check,
             options(nostack));
        if high == check {
            return ((high as u64) << 32) | low as u64;
        }
    }
}

pub unsafe fn timer_measure_begin() -> i32 {
    if matches!(START, Some(_)) {
        return -1;
    }
    START = Some(cycles());
    0
}

pub unsafe fn timer_measure_read_us() -> i32 {
    match START {
        Some(start) => (cycles().wrapping_sub(start) / CYCLES_PER_US) as i32,
        None => -1,
    }
}

unsafe fn end(divisor: u64) -> i32 {
    let Some(start) = START else { return -1 };
    START = None;
    (cycles().wrapping_sub(start) / (CYCLES_PER_US * divisor)) as i32
}

pub unsafe fn timer_measure_end_us() -> i32 {
    end(1)
}

pub unsafe fn timer_measure_end() -> i32 {
    end(1000)
}
