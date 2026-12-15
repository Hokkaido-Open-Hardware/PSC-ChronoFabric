//! drivers/sdcard_api.c/.h; 128 word reads but 512 byte-valued word writes.
use crate::common::{delay, mmio_r32, mmio_w32};
const DATA: u32 = crate::board::SD_BASE;
const SECTOR: u32 = crate::board::SD_BASE + 0x4;
const CTRL: u32 = crate::board::SD_BASE + 0x8;
const POLL_LIMIT: u32 = 100_000;
fn poll(mut read: impl FnMut() -> u32, mask: u32, set: bool) -> Result<(), u32> {
    let mut last = 0;
    for _ in 0..POLL_LIMIT {
        last = read();
        if (last & mask != 0) != set {
            return Ok(());
        }
    }
    Err(last)
}
unsafe fn wait(mask: u32, set: bool, error: i32) -> Result<(), i32> {
    poll(|| mmio_r32(CTRL), mask, set).map_err(|last| {
        crate::s_print!(
            "SD timeout mask={mask:x} stuck={} ctrl={last:x} polls={POLL_LIMIT}\n",
            set as u32
        );
        error
    })
}

#[cfg(test)]
mod poll_tests {
    use super::*;
    #[test]
    fn stalled_and_transitioning_status() {
        for (mask, set) in [(2, true), (4, true), (4, false), (8, true)] {
            let stuck = if set { mask } else { 0 };
            let mut n = 0;
            assert_eq!(
                poll(
                    || {
                        n += 1;
                        stuck
                    },
                    mask,
                    set
                ),
                Err(stuck)
            );
            assert_eq!(n, POLL_LIMIT);
            let mut n = 0;
            assert_eq!(
                poll(
                    || {
                        n += 1;
                        if n == POLL_LIMIT {
                            stuck ^ mask
                        } else {
                            stuck
                        }
                    },
                    mask,
                    set
                ),
                Ok(())
            );
            assert_eq!(n, POLL_LIMIT);
        }
    }
}

/// Read a complete 512-byte sector. Completion must precede draining the word FIFO.
pub unsafe fn sd_read_sector(sector: u32, buf: &mut [u8; 512]) -> Result<(), i32> {
    // Flush stale FIFO contents before deciding whether card initialization is needed.
    mmio_w32(CTRL, 4);
    delay(100);
    let ctrl = mmio_r32(CTRL);
    if ctrl & 4 == 0 {
        mmio_w32(CTRL, 1);
    }
    wait(2, true, -1)?;
    delay(100);
    mmio_w32(SECTOR, sector);
    mmio_w32(CTRL, 2);
    // READY must first fall (command accepted) and then rise (full sector received).
    // FIFO nonempty alone does not guarantee that a four-byte DATA read is valid.
    wait(4, true, -2)?;
    wait(4, false, -2)?;
    delay(50);
    for chunk in buf.chunks_exact_mut(4) {
        wait(8, true, -3)?;
        // One MMIO read pops four bytes, with the oldest byte in bits 7:0.
        chunk.copy_from_slice(&mmio_r32(DATA).to_le_bytes());
    }
    Ok(())
}

/// Fill the byte-wide transmit FIFO through word MMIO, then wait for the write command.
unsafe fn sd_write_once(sector: u32, buf: &[u8; 512]) -> Result<(), i32> {
    mmio_w32(CTRL, 4);
    delay(100);
    // The write FIFO differs from the read FIFO: each word store pushes one byte.
    for &b in buf {
        mmio_w32(DATA, b as u32);
    }
    if mmio_r32(CTRL) & 4 == 0 {
        mmio_w32(CTRL, 1);
    }
    wait(2, true, -1)?;
    delay(100);
    mmio_w32(SECTOR, sector);
    mmio_w32(CTRL, 16);
    delay(100);
    wait(4, false, -2)?;
    delay(50);
    Ok(())
}

/// Calculate the SD data CRC with polynomial 0x1021 and an initial value of zero.
pub fn sd_crc16(buf: &[u8]) -> u16 {
    let mut crc = 0u16;
    for &b in buf {
        crc ^= (b as u16) << 8;
        for _ in 0..8 {
            crc = if crc & 0x8000 != 0 {
                (crc << 1) ^ 0x1021
            } else {
                crc << 1
            };
        }
    }
    crc
}

/// Retry up to three times and accept data only when software and hardware CRCs agree.
pub unsafe fn sd_read_sector_checked(sector: u32, buf: &mut [u8; 512]) -> Result<(), i32> {
    for _ in 0..3 {
        if sd_read_sector(sector, buf).is_ok() && sd_crc16(buf) == (mmio_r32(CTRL) >> 16) as u16 {
            return Ok(());
        }
    }
    Err(-4)
}

/// Read back the whole sector after writing; command acceptance alone is not success.
unsafe fn sd_write_verified(sector: u32, buf: &[u8; 512], quiet: bool) -> Result<(), i32> {
    for retry in 0..3 {
        if sd_write_once(sector, buf).is_err() {
            if !quiet {
                crate::s_print!("WRITE FAIL retry={}\n", retry);
            }
            continue;
        }
        let mut verify = [0; 512];
        if sd_read_sector(sector, &mut verify).is_err() {
            if !quiet {
                crate::s_print!("VERIFY READ ERROR\n");
            }
            continue;
        }
        if verify == *buf {
            return Ok(());
        }
        if !quiet {
            crate::s_print!("VERIFY ERROR sector={:x}\n", sector);
        }
    }
    Err(-1)
}

/// Write with readback verification and diagnostic UART messages.
pub unsafe fn sd_write_sector(sector: u32, buf: &[u8; 512]) -> Result<(), i32> {
    sd_write_verified(sector, buf, false)
}

/// Use the same verification without injecting text into a binary console protocol.
pub unsafe fn sd_write_sector_quiet(sector: u32, buf: &[u8; 512]) -> Result<(), i32> {
    sd_write_verified(sector, buf, true)
}

/// Expose a diagnostic read: report CRC status and dump the final buffer.
pub unsafe fn s_call_sdcard_read_api(sector: u32) {
    let mut buf = [0; 512];
    let result = sd_read_sector_checked(sector, &mut buf);
    crate::s_print!(
        "CRC {}\n",
        if result.is_ok() {
            "OK"
        } else {
            "FAILED (final)"
        }
    );
    if result.is_ok() {
        crate::common::hexdump(&buf, 0);
    } else {
        crate::s_print!("SD read failed after retries\n");
    }
}

/// Run the shell write diagnostic with up to three command attempts.
pub unsafe fn s_call_sdcard_write_api(sector: u32, buf: &[u8; 512]) -> Result<(), i32> {
    crate::s_print!("WRITE START\n");
    for retry in 0..3 {
        if sd_write_once(sector, buf).is_ok() {
            crate::s_print!("WRITE END\n");
            return Ok(());
        }
        crate::s_print!("WRITE FAIL retry={}\n", retry);
    }
    crate::s_print!("WRITE ERROR\n");
    Err(-1)
}
