// Foreground PSC-OS application for the 100,000-neuron LIF ring.
#![no_std]
#![no_main]
use circuit::{Circuit, Inputs};
use core::arch::asm;
use core::fmt::{self, Write};
#[allow(dead_code)]
mod syscall;
include!("vectors.rs");

struct Console;

impl Write for Console {
    fn write_str(&mut self, s: &str) -> fmt::Result {
        for ch in s.bytes() {
            unsafe { asm!("ecall", inout("a0") ch as u32 => _, in("a3") syscall::SYS_PUTCHAR) }
        }
        Ok(())
    }
}

fn exit(status: u32) -> ! {
    unsafe { asm!("ecall", in("a0") status, in("a3") syscall::SYS_EXIT, options(noreturn)) }
}

type Tile = [u32; 8];

// Read the full RV32 counter even when the low word rolls over mid-sample.
#[cfg(timed)]
fn cycles() -> u64 {
    loop {
        let (hi, lo, check): (u32, u32, u32);
        unsafe {
            asm!("rdcycleh {0}", "rdcycle {1}", "rdcycleh {2}",
                 out(reg) hi, out(reg) lo, out(reg) check, options(nostack));
        }
        if hi == check {
            return (u64::from(hi) << 32) | u64::from(lo);
        }
    }
}

fn update(circuit: &mut Circuit, t: usize, prev: u32, old: Tile) -> Result<Tile, i32> {
    let v = Inputs {
        p_predecessor: prev,
        p_drive_even: DRIVES[t][0],
        p_drive_odd: DRIVES[t][1],
        p_old0: old[0],
        p_old1: old[1],
        p_old2: old[2],
        p_old3: old[3],
        p_old4: old[4],
        p_old5: old[5],
        p_old6: old[6],
        p_old7: old[7],
    };
    #[cfg(ple)]
    let z = circuit.step(v)?;
    #[cfg(not(ple))]
    let z = {
        circuit.set_inputs(v);
        circuit.tick();
        circuit.get_outputs()
    };
    Ok([
        z.p_next0, z.p_next1, z.p_next2, z.p_next3, z.p_next4, z.p_next5, z.p_next6, z.p_next7,
    ])
}

fn run() -> Result<(), i32> {
    #[cfg(ple)]
    let mut circuit = Circuit::open()?;
    #[cfg(not(ple))]
    let mut circuit = Circuit::default();
    let _ = writeln!(Console, "SNN {NAME} neurons={} sweeps={STEPS}", TILES * 32);
    // Include the wrap prepass, SYS_PLE, spike counts and word comparisons.
    // Installation and UART reporting are outside the timed region on success.
    #[cfg(timed)]
    let start = cycles();
    // The ELF page budget cannot hold a 100 kB state vector. Process each tile
    // through all sweeps and pass its OLD final spike to the next tile per sweep.
    // A spike travels at most one neuron per sweep. For <=32 sweeps the last
    // tile alone determines the initial wrap inputs, independent of its left edge.
    let mut carry = [0u32; STEPS];
    let mut tail = [0; 8];
    for t in 0..STEPS {
        carry[t] = tail[7] >> 31;
        tail = update(&mut circuit, t, 0, tail)?;
    }
    let wrap = carry;
    let mut spikes = [0u32; STEPS];
    let mut errors = 0;
    for tile in 0..TILES {
        let mut old = [0u32; 8];
        for t in 0..STEPS {
            let prev = carry[t];
            carry[t] = old[7] >> 31;
            old = update(&mut circuit, t, prev, old)?;
            for (i, &word) in old.iter().enumerate() {
                spikes[t] += (word & 0x80808080).count_ones();
                if word != EXPECTED[t][i] {
                    if errors < 3 {
                        let expected = EXPECTED[t][i];
                        let _ = writeln!(
                            Console,
                            "sweep={t} tile={tile} word={i} ref={expected:08x} got={word:08x}"
                        );
                    }
                    errors += 1;
                }
            }
        }
    }
    #[cfg(timed)]
    {
        let elapsed = cycles().wrapping_sub(start);
        if elapsed == 0 {
            return Err(1);
        }
        if errors == 0 && carry == wrap {
            const HZ: u64 = 800_000_000;
            let total_us = elapsed / (HZ / 1_000_000);
            let avg_us = total_us / STEPS as u64;
            let rate = (TILES * 32 * STEPS) as u64 * HZ / elapsed;
            let milli_hz = 1000 * STEPS as u64 * HZ / elapsed;
            let _ = writeln!(
                Console,
                "AE350 800 MHz cycles={elapsed} total_us={total_us}"
            );
            let _ = writeln!(
                Console,
                "avg_us/sweep={avg_us} sweeps/s={}.{:03} neuron_updates/s={rate}",
                milli_hz / 1000,
                milli_hz % 1000
            );
        }
    }
    for (t, n) in spikes.iter().enumerate() {
        let _ = writeln!(Console, "sweep {t} spikes={n}");
    }
    let _ = writeln!(
        Console,
        "SNN {NAME} word errors={errors}/{}",
        TILES * STEPS * 8
    );
    if errors != 0 || carry != wrap {
        return Err(1);
    }
    Ok(())
}

#[no_mangle]
#[link_section = ".text.start"]
pub extern "C" fn _start(_: u32, _: u32) -> ! {
    match run() {
        Ok(()) => {
            let _ = writeln!(Console, "SNN {NAME} PASS");
            exit(0)
        }
        Err(e) => {
            let _ = writeln!(Console, "SNN {NAME} FAIL {e}");
            exit(1)
        }
    }
}

#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! {
    exit(2)
}
