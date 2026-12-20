//! CRC-checked SD boot. The entry point inherits the caller's privilege mode.
use crate::{common::*, drivers::sdcard_api::sd_crc16, fs::fat32::BlockDevice};
// A full sector at the initial SPI clock can require more than 50,000
// consecutive EXTS status reads. Match the PSC SD driver polling budget.
const READ_POLL_LIMIT: u32 = 100_000;

pub struct BootSd;
impl BootSd {
    /// Flush the FIFO, trigger card initialization, and bound the busy wait.
    pub unsafe fn init() -> Result<Self, i32> {
        mmio_w32(crate::board::SD_BASE + 0x8, 4);
        delay(100);
        mmio_w32(crate::board::SD_BASE + 0x8, 1);
        delay(100);
        let mut timeout = 50_000;
        while mmio_r32(crate::board::SD_BASE + 0x8) & 2 != 0 {
            delay(100);
            timeout -= 1;
            if timeout == 0 {
                crate::s_print!("SD INIT TIMEOUT\n");
                return Err(-1);
            }
        }
        delay(100);
        Ok(Self)
    }

    /// Wait for a boot-controller status transition with a finite polling limit.
    unsafe fn wait(mask: u32, set: bool) -> Result<(), i32> {
        let mut timeout = READ_POLL_LIMIT;
        while (mmio_r32(crate::board::SD_BASE + 0x8) & mask != 0) == set {
            timeout -= 1;
            if timeout == 0 {
                return Err(-1);
            }
            delay(1);
        }
        Ok(())
    }
}
impl BlockDevice for BootSd {
    fn read(&mut self, lba: u32, b: &mut [u8; 512]) -> Result<(), i32> {
        unsafe {
            for _ in 0..3 {
                mmio_w32(crate::board::SD_BASE + 0x8, 4);
                delay(50);
                mmio_w32(crate::board::SD_BASE + 0x4, lba);
                mmio_w32(crate::board::SD_BASE + 0x8, 2);
                Self::wait(4, true).map_err(|e| {
                    crate::s_print!("SD READ START TIMEOUT\n");
                    e
                })?;
                Self::wait(4, false).map_err(|e| {
                    crate::s_print!("SD READ TIMEOUT lba={:08X}\n", lba);
                    e
                })?;
                delay(20);
                for chunk in b.chunks_exact_mut(4) {
                    Self::wait(8, true).map_err(|e| {
                        crate::s_print!("FIFO EMPTY TIMEOUT lba={:08X}\n", lba);
                        e
                    })?;
                    chunk.copy_from_slice(&mmio_r32(crate::board::SD_BASE).to_le_bytes());
                }
                let crc_sw = sd_crc16(b);
                let crc_hw = (mmio_r32(crate::board::SD_BASE + 0x8) >> 16) as u16;
                if crc_sw == crc_hw {
                    return Ok(());
                }
                crate::s_print!(
                    "CRC NG lba={:08X} sw={:08X} hw={:08X}\n",
                    lba,
                    crc_sw,
                    crc_hw
                );
                delay(100);
            }
            crate::s_print!("CRC FAILED lba={:08X}\n", lba);
            Err(-1)
        }
    }

    fn write(&mut self, _lba: u32, _b: &[u8; 512]) -> Result<(), i32> {
        Err(-1)
    } // Boot media is read-only.
}

#[cfg(any(target_arch = "riscv32", target_arch = "riscv64"))]
/// Load KERNEL.MEM in the current mode (AE350 machine or PSC supervisor).
pub unsafe extern "C" fn bootloader_main() -> ! {
    crate::s_print!("bootloader FAT32 start\n");
    let mut dev = BootSd::init().expect("SD init failed");
    let fs = super::boot_fat32::BootFat32::mount(&mut dev).expect("FAT32 mount failed");
    // Bound every store to the board kernel region.
    let dst = core::slice::from_raw_parts_mut(
        crate::board::KERNEL_BASE as *mut u32,
        ((crate::board::KERNEL_LIMIT - crate::board::KERNEL_BASE) / 4) as usize,
    );
    let words = fs
        .load_mem_file_bounded(&mut dev, "KERNEL.MEM", dst)
        .expect("KERNEL.MEM load failed");
    assert!(words != 0, "empty KERNEL.MEM");
    crate::s_print!("kernel words={:08x}\n", words);
    crate::s_print!("USER.MEM deferred to kernel\n");
    crate::s_print!("JUMP TO {:08x}\n", crate::board::KERNEL_BASE);
    core::arch::asm!(
        "fence iorw, iorw", "fence.i", "jr {entry}",
        entry = in(reg) crate::board::KERNEL_BASE,
        in("a0") 0, in("a1") 0, options(noreturn)
    );
}
