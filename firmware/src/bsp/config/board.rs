//! PSC_ONE_138K_Chip, hardware branch (AE350 EXTS -> PSC MMIO).
pub const UART2_BASE: u32 = 0xf030_0000;
pub const APB_HZ: u32 = 50_000_000;
pub const UART_BASE: u32 = 0xe800_0000; // PSC GPIO UART, separate from UART2.
pub const LED_BASE: u32 = 0xe800_4000;
pub const SD_BASE: u32 = 0xe800_6000;
pub const KERNEL_BASE: u32 = 0x0020_0000;
pub const KERNEL_LIMIT: u32 = 0x0040_0000;
