//! Own the SDRAM PLE for the single foreground ELF. MMIO stays in S mode.

use crate::{
    board::PLE_BASE,
    kernel::{
        kernel_syscall::user_accessible,
        syscall::{PleProgram, PLE_INSTALL, PLE_NO_ENTRY, PLE_STEP, PLE_STEP_WITH_RESET},
        types::{PAGE_R, PAGE_W},
    },
};
use core::{mem::size_of, ptr};

const MAGIC: u32 = 0x504c4531;
const MAX_ROWS: u32 = 1024;
const STATE_WORDS: u32 = 512;
const PORTS: u32 = 64;
const END: u64 = 38 << 58;
const IMM: u64 = (34 << 58) | (31 << 53);
const OUT: u64 = (37 << 58) | (31 << 53);
const ABSENT: i32 = -1;
const INVALID: i32 = -2;
const FAULT: i32 = -3;

#[derive(Clone, Copy)]
struct Session {
    input_words: u32,
    output_words: u32,
    eval_pc: u32,
    async_pc: u32,
    state_output: bool,
    output_rows: [u16; PORTS as usize],
}

// SYS_ELF_RUN serializes foreground ELFs. The dispatcher allows only the owner.
static mut SESSION: Option<Session> = None;

#[inline(always)]
unsafe fn read(offset: u32) -> u32 {
    ptr::read_volatile((PLE_BASE + offset) as *const u32)
}

#[inline(always)]
unsafe fn write(offset: u32, value: u32) {
    ptr::write_volatile((PLE_BASE + offset) as *mut u32, value);
}

unsafe fn completed() -> Result<(), i32> {
    for _ in 0..1_000_000 {
        let status = read(16);
        if status & 1 == 0 {
            return if status & 2 == 0 { Ok(()) } else { Err(FAULT) };
        }
    }
    Err(FAULT)
}

unsafe fn upload(word: u64) {
    write(44, word as u32);
    write(44, (word >> 32) as u32);
}

unsafe fn zero_state() {
    write(48, 0);
    for _ in 0..STATE_WORDS {
        // State writes also update the seed bank.
        write(52, 0);
    }
}

unsafe fn clear(lanes: u32) -> Result<(), i32> {
    write(12, 1);
    zero_state();
    write(24, 0);
    for _ in 0..PORTS {
        write(28, 0);
    }
    write(40, 1 << 31);
    // This kernel-owned program erases temporaries and output ports, then swaps the
    // state banks so the host can zero the second bank through the same register.
    for dest in 0..128 {
        upload(IMM | ((dest as u64) << 46));
    }
    for dest in 0..PORTS {
        upload(OUT | ((dest as u64) << 46));
    }
    upload(END | 2);
    for _ in 1..lanes {
        upload(0);
    }
    write(20, 0);
    completed()?;
    zero_state();
    write(12, 1);
    Ok(())
}

unsafe fn user_array<T>(address: u32, count: u32, access: u32) -> bool {
    count == 0
        || (address as usize % core::mem::align_of::<T>() == 0
            && user_accessible(address, count * size_of::<T>() as u32, access))
}

unsafe fn install(address: u32) -> Result<(), i32> {
    if !user_array::<PleProgram>(address, 1, PAGE_R) {
        return Err(INVALID);
    }
    let p = ptr::read_volatile(address as *const PleProgram);
    if !matches!(p.hardware_lanes, 1 | 2 | 4 | 8)
        || !matches!(p.active_lanes, 1 | 2 | 4 | 8)
        || p.active_lanes > p.hardware_lanes
        || p.wide > 1
        || p.seed_words > STATE_WORDS
        || p.input_words > PORTS
        || !(1..=PORTS).contains(&p.output_words)
    {
        return Err(INVALID);
    }
    let width = if p.wide == 1 { p.hardware_lanes } else { 1 };
    let rows = p.code_slots / width;
    let valid_entry = |pc| pc == PLE_NO_ENTRY || pc < rows;
    let state_output = p.output_state_rows != 0;
    if !(1..=MAX_ROWS).contains(&rows)
        || p.code_slots % width != 0
        || !valid_entry(p.eval_pc)
        || !valid_entry(p.async_pc)
        || (state_output && p.eval_pc != PLE_NO_ENTRY)
        || !user_array::<u64>(p.code, p.code_slots, PAGE_R)
        || !user_array::<u32>(p.seeds, p.seed_words, PAGE_R)
        || (state_output && !user_array::<u16>(p.output_state_rows, p.output_words, PAGE_R))
    {
        return Err(INVALID);
    }
    let code = p.code as *const u64;
    // The SDRAM PLE increments its program counter until END, with no jump
    // instruction. The terminal row prevents execution of a previous upload.
    if code.add((p.code_slots - width) as usize).read_volatile() >> 58 != END >> 58 {
        return Err(INVALID);
    }
    let mut session = Session {
        input_words: p.input_words,
        output_words: p.output_words,
        eval_pc: p.eval_pc,
        async_pc: p.async_pc,
        state_output,
        output_rows: [0; PORTS as usize],
    };
    if state_output {
        let source = p.output_state_rows as *const u16;
        for (i, row) in session.output_rows[..p.output_words as usize]
            .iter_mut()
            .enumerate()
        {
            *row = source.add(i).read_volatile();
            if u32::from(*row) >= STATE_WORDS {
                return Err(INVALID);
            }
        }
    }
    if read(0) != MAGIC
        || read(4) != 1
        || read(8) != p.hardware_lanes
        || read(84) != MAX_ROWS
        || read(88) != STATE_WORDS
        || read(132) != 1
        || read(140) != 1
    {
        return Err(ABSENT);
    }
    if read(16) & 1 != 0 {
        return Err(FAULT);
    }
    SESSION = None;
    clear(p.hardware_lanes)?;
    write(136, p.active_lanes);
    write(40, p.wide << 31);
    for i in 0..p.code_slots as usize {
        upload(code.add(i).read_volatile());
    }
    write(48, 0);
    for i in 0..p.seed_words as usize {
        write(80, (p.seeds as *const u32).add(i).read_volatile());
    }
    completed()?;
    SESSION = Some(session);
    Ok(())
}

unsafe fn step(input: u32, output: u32, reset: bool) -> Result<(), i32> {
    let session = SESSION.ok_or(ABSENT)?;
    if !user_array::<u32>(input, session.input_words, PAGE_R)
        || !user_array::<u32>(output, session.output_words, PAGE_W)
        || (reset && session.async_pc == PLE_NO_ENTRY)
    {
        return Err(INVALID);
    }
    write(24, 0);
    for i in 0..session.input_words as usize {
        write(28, (input as *const u32).add(i).read_volatile());
    }
    if reset {
        write(20, session.async_pc);
    }
    write(20, 0);
    if session.eval_pc != PLE_NO_ENTRY {
        write(20, session.eval_pc);
    }
    completed()?;
    for i in 0..session.output_words as usize {
        let value = if session.state_output {
            write(48, u32::from(session.output_rows[i]));
            read(52)
        } else {
            write(32, i as u32);
            read(36)
        };
        (output as *mut u32).add(i).write_volatile(value);
    }
    completed()
}

pub unsafe fn dispatch(command: u32, first: u32, second: u32) -> i32 {
    let result = match command {
        PLE_INSTALL => install(first),
        PLE_STEP | PLE_STEP_WITH_RESET => step(first, second, command == PLE_STEP_WITH_RESET),
        _ => Err(INVALID),
    };
    result.err().unwrap_or(0)
}

pub unsafe fn release() {
    if matches!(SESSION, Some(_)) && read(16) & 1 == 0 {
        write(12, 1);
    }
    SESSION = None;
}
