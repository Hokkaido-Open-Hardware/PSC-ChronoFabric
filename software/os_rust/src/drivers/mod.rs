#[cfg(any(target_arch = "riscv32", target_arch = "riscv64"))]
pub mod cache;
pub mod dma;
pub mod font;
pub mod lcd_api;
pub mod led_api;
pub mod mem_test;
pub mod mic_api;
#[cfg(target_arch = "riscv32")]
pub mod ple;
pub mod sdcard_api;
pub mod timer_api;
#[cfg(any(target_arch = "riscv32", target_arch = "riscv64"))]
#[cfg_attr(feature = "ae350", path = "../board/tang138k/timer_measure.rs")]
pub mod timer_measure;
