//! AE350 UART2 on UART_TXD. The PSC GPIO UART uses a different register map.
use crate::board::{APB_HZ, UART2_BASE};
use core::fmt::{self, Write};

const BAUD: u32 = 115_200;
const DIVISOR: u32 = (APB_HZ + 8 * BAUD) / (16 * BAUD);
const THR_DLL: *mut u32 = (UART2_BASE + 0x20) as *mut _;
const DLM: *mut u32 = (UART2_BASE + 0x24) as *mut _;
const FCR: *mut u32 = (UART2_BASE + 0x28) as *mut _;
const LCR: *mut u32 = (UART2_BASE + 0x2c) as *mut _;
const LSR: *const u32 = (UART2_BASE + 0x34) as *const _;

pub unsafe fn init() {
    LCR.write_volatile(0x80);
    THR_DLL.write_volatile(DIVISOR & 0xff);
    DLM.write_volatile(DIVISOR >> 8);
    LCR.write_volatile(3); // 8N1, clear DLAB
    FCR.write_volatile(7);
}

pub unsafe fn putchar(byte: u8) {
    // A stalled console must not prevent SD boot.
    for _ in 0..100_000 {
        if LSR.read_volatile() & 0x20 != 0 {
            THR_DLL.write_volatile(byte.into());
            return;
        }
    }
}

struct Console;
impl Write for Console {
    fn write_str(&mut self, s: &str) -> fmt::Result {
        for byte in s.bytes() {
            unsafe {
                if byte == b'\n' {
                    putchar(b'\r');
                }
                putchar(byte);
            }
        }
        Ok(())
    }
}

pub fn print(args: fmt::Arguments<'_>) {
    let _ = Console.write_fmt(args);
}
