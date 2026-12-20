//! Tang Mega 138K XIP startup. The shared FAT32 loader owns the boot sequence.
#![cfg_attr(not(test), no_std)]
#![cfg_attr(not(test), no_main)]

pub mod boot_fat32;
pub mod bootloader_fat32;
#[cfg(test)]
mod check;

#[path = "bsp/config/board.rs"]
pub mod board;
#[cfg(not(test))]
#[path = "bsp/ae350/start.rs"]
mod start;
#[path = "bsp/lib/uart.rs"]
pub mod uart;

// Use the same sector format, CRC and MMIO primitives as PSC-OS. The EXTS
// addresses come from this crate's board module. No OS binary is linked.
#[path = "../../software/os_rust/src/fs/mod.rs"]
pub mod fs;
#[path = "../../software/os_rust/src/lib/common.rs"]
pub mod psc_common;
#[path = "../../software/os_rust/src/drivers/sdcard_api.rs"]
pub mod sdcard_api;
pub mod drivers {
    pub use crate::sdcard_api;
}
pub mod common {
    pub use crate::psc_common::{delay, hexdump, mmio_r32, mmio_w32};
    pub use crate::uart::{print, putchar};
}

#[cfg(not(test))]
unsafe extern "C" fn main() -> ! {
    common::mmio_w32(board::LED_BASE, 1);
    uart::init();
    s_print!("PSC-ChronoFabric / Tang Mega 138K / AE350\n");
    bootloader_fat32::bootloader_main()
}

#[cfg(not(test))]
#[panic_handler]
fn panic(info: &core::panic::PanicInfo<'_>) -> ! {
    unsafe { common::mmio_w32(board::LED_BASE, 0x3f) };
    s_print!("bootloader panic: {info}\n");
    loop {
        core::hint::spin_loop();
    }
}
