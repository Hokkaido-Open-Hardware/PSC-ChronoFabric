//! PSC GPIO UART. The FPGA fixes the baud rate at 115200, 8N1.
use crate::board::UART_BASE;
use core::fmt::{self, Write};

const TX: *mut u32 = UART_BASE as *mut _;
const STATUS: *const u32 = (UART_BASE + 8) as *const _;
const TX_BUSY: u32 = 1 << 0;
const TX_BUFFERED: u32 = 1 << 4;

pub unsafe fn putchar(byte: u8) {
    // A stalled console must not prevent SD boot.
    for _ in 0..100_000 {
        if STATUS.read_volatile() & (TX_BUSY | TX_BUFFERED) == 0 {
            TX.write_volatile(byte.into());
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
