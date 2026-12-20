//! PSC_ONE_138K_Chip, hardware branch (AE350 EXTS -> PSC MMIO).
pub const UART_BASE: u32 = 0xe800_0000; // PSC GPIO UART via EXTS: TX A13, RX B15.
pub const LED_BASE: u32 = 0xe800_4000;
pub const SD_BASE: u32 = 0xe800_6000;
pub const KERNEL_BASE: u32 = 0x0020_0000;
pub const KERNEL_LIMIT: u32 = 0x0040_0000;
