//! Minimal M-mode handoff test. Run from DDR3 after FAT32 boot.
#![no_std]
#![no_main]

#[path = "../src/bsp/config/board.rs"]
pub mod board;
#[path = "../src/bsp/lib/uart.rs"]
pub mod uart;

#[unsafe(naked)]
#[no_mangle]
#[link_section = ".text.entry"]
unsafe extern "C" fn _start() -> ! {
    core::arch::naked_asm!("la sp, _stack_top", "tail {main}", main = sym main);
}

unsafe extern "C" fn main() -> ! {
    // UART2 was initialized by the loader.
    uart::print(format_args!(
        "PSC-ChronoFabric: SD payload running in DDR3\n"
    ));
    let mut led = 1u32;
    loop {
        (board::LED_BASE as *mut u32).write_volatile(led);
        for _ in 0..20_000_000 {
            core::hint::spin_loop();
        }
        led = if led == 32 { 1 } else { led << 1 };
    }
}

#[panic_handler]
fn panic(_: &core::panic::PanicInfo<'_>) -> ! {
    loop {
        core::hint::spin_loop();
    }
}
