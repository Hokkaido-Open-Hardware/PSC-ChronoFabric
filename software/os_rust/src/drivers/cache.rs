//! Cache maintenance for SDRAM shared with DMA or the PLE.

#[cfg(feature = "ae350")]
unsafe fn maintain(_: *const u8, _: usize) {
    // EXTS ordering only. AE350 uses CPU copies and disjoint PLE DDR3.
    // This does not clean or invalidate D-cache lines for a DMA buffer.
    core::arch::asm!("fence iorw, iorw");
}

#[cfg(not(feature = "ae350"))]
unsafe fn maintain(sync_addr: *const u8, command: usize) {
    core::arch::asm!(
        "fence rw, rw",
        "csrw 0x7f0, {command}",
        "csrw 0x7f0, zero",
        // The data port holds this load until the maintenance request completes.
        "lw zero, 0({address})",
        "fence rw, rw",
        command = in(reg) command,
        address = in(reg) sync_addr,
    );
}

/// Publish dirty data to SDRAM. The private PLE cache also participates on CPU_V1.
///
/// `sync_addr` must be an aligned, mapped, readable word. CPU, PLE and DMA
/// writers must own disjoint lines while they are active.
pub unsafe fn write_back(sync_addr: *const u8) {
    maintain(sync_addr, 2);
}

/// Publish dirty data, then discard cached CPU copies before reading PLE or DMA results.
///
/// `sync_addr` has the same requirements as in [write_back].
pub unsafe fn write_back_and_invalidate(sync_addr: *const u8) {
    write_back(sync_addr);
    maintain(sync_addr, 1);
}
