//! Bare-metal driver for the optional line-streaming extension to SDRAM PLE.
//! An ordinary VLIW entry reads eight consecutive input ports and writes OUT 0..7.

use core::ptr::{read_volatile, write_volatile};

const MMIO: usize = 0x1000_b000;
pub const REPLAY: u32 = 1;
pub const ZERO_INPUT: u32 = 2;
pub const SKIP_OPERAND_PHASES: u32 = 4;
pub const FORWARD_INPUT_LINE: u32 = 8;
pub const ALLOCATE_FULL_LINES: u32 = 16;
pub const CHECK_ZERO_DESTINATION: u32 = 32;
pub const PREFETCH_NEXT_ROW: u32 = 64;

fn write(offset: usize, value: u32) {
    unsafe { write_volatile((MMIO + offset) as *mut u32, value) }
}

fn read(offset: usize) -> u32 {
    unsafe { read_volatile((MMIO + offset) as *const u32) }
}

pub struct Stream {
    base: usize,
}

impl Stream {
    /// The caller owns the installed PLE program and the two 128 KiB buffers.
    /// Configure the carry port and the unpadded last word/bit of the ring.
    pub unsafe fn attach(last_tile: usize, last_word: usize, last_bit: usize, carry_bit: usize,
                         first_port: u32, carry_port: u32) -> Self {
        assert!(read(144) == 0x5354_5231);
        assert!(last_tile < 4096 && last_word < 8 && last_bit < 32 && carry_bit < 32);
        assert!(first_port <= 56 && carry_port <= 63 && !(first_port..first_port+8).contains(&carry_port));
        write(152, (last_tile | last_word << 12 | last_bit << 15 | carry_bit << 20) as u32);
        write(156, first_port | carry_port << 6);
        Self { base: read(176) as usize }
    }

    pub fn buffer(&self, bank: bool) -> *mut u32 {
        (self.base + if bank { 0x40000 } else { 0x20000 }) as *mut u32
    }

    /// ZERO_INPUT requires a caller-proved all-zero result when both the
    /// mapped input line and carry are zero, for the currently installed ports.
    pub unsafe fn configure(&self, bank: bool, features: u32) {
        write(168, u32::from(bank));
        write(148, features);
    }

    pub fn execute(&self, entry: u32, offset: usize, tiles: usize) {
        self.start(entry, offset, tiles);
        self.wait();
    }

    pub fn start(&self, entry: u32, offset: usize, tiles: usize) {
        assert!(offset < 4096 && tiles >= 1 && tiles <= 4096 - offset);
        write(160, (offset | (tiles - 1) << 12) as u32);
        write(164, entry);
    }

    pub fn is_idle(&self) -> bool {
        let status = read(16);
        assert!(status & 2 == 0);
        status & 1 == 0
    }

    pub fn wait(&self) {
        assert!(read(180) == 0);
    }
}
