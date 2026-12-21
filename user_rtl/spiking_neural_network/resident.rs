// Optional 8-lane resident execution. No physical address is passed by U mode.
fn stream_call(command: u32, first: u32, second: u32) -> Result<(), i32> {
    let status: i32;
    unsafe {
        asm!("ecall", inout("a0") command => status,
             in("a1") first, in("a2") second, in("a3") syscall::SYS_PLE,
             options(nostack));
    }
    if status == 0 {
        Ok(())
    } else {
        Err(status)
    }
}

fn profile() -> Result<[u32; syscall::PLE_STATS], i32> {
    let mut data = [0; syscall::PLE_STATS];
    stream_call(syscall::PLE_PROFILE, data.as_mut_ptr() as u32, 0)?;
    Ok(data)
}

fn run() -> Result<(), i32> {
    let _owner = Circuit::open()?;
    let _ = writeln!(
        Console,
        "SNN {NAME} resident neurons={} sweeps={STEPS}",
        TILES * 32
    );
    // Ports: predecessor 0, external drive 1..2, 32 packed states 3..10.
    stream_call(syscall::PLE_STREAM_INIT, TILES as u32, 3)?;
    let mut before = profile()?;
    let mut compute = [0; STEPS];
    let mut update_time = [0; STEPS];
    let mut e2e = [0; STEPS];
    let mut counts = [[0u32; syscall::PLE_STATS]; STEPS];
    let mut spikes = [0u32; STEPS];
    let mut chunk = [[0u32; 8]; 32];
    let mut errors = 0;
    for t in 0..STEPS {
        let start = cycles();
        let mut ports = [0u32; 11];
        ports[1..3].copy_from_slice(&DRIVES[t]);
        stream_call(syscall::PLE_STREAM_RUN, ports.as_ptr() as u32, 0)?;
        update_time[t] = cycles().wrapping_sub(start);
        e2e[t] = update_time[t];
        let after = profile()?;
        for i in 0..counts[t].len() {
            counts[t][i] = after[i].wrapping_sub(before[i]);
        }
        compute[t] = u64::from(counts[t][0]);
        // Check every word, including the partial final chunk. Validation and
        // diagnostics are deliberately outside both timing windows.
        for base in (0..TILES).step_by(chunk.len()) {
            let n = chunk.len().min(TILES - base);
            let start = cycles();
            stream_call(
                syscall::PLE_STREAM_READ,
                chunk.as_mut_ptr() as u32,
                (n * 8) as u32,
            )?;
            e2e[t] += cycles().wrapping_sub(start);
            for (j, tile) in chunk[..n].iter().enumerate() {
                for (i, &value) in tile.iter().enumerate() {
                    spikes[t] += (value & 0x80808080).count_ones();
                    if value != EXPECTED[t][i] {
                        if errors < 3 {
                            let _ = writeln!(
                                Console,
                                "sweep={t} tile={} word={i} ref={:08x} got={value:08x}",
                                base + j,
                                EXPECTED[t][i]
                            );
                        }
                        errors += 1;
                    }
                }
            }
        }
        before = profile()?;
    }
    let _ = writeln!(
        Console,
        "L1 rows={} L2 KiB={}",
        before[15] >> 16,
        before[15] & 65535
    );
    for (t, c) in counts.iter().enumerate() {
        let _ = writeln!(Console,"sweep {t} spikes={} busy={} active={} fetch={} retired={} stalls={} L1_hit={} L1_miss={} alu_clk={} L2_hit={} L2_miss={} DDR_rd={} DDR_wr={} defer={} mmio_clk={} mmio_ops={}",
            spikes[t],c[0],c[1],c[2],c[3],c[4],c[5],c[6],c[7],c[8],c[9],c[10],c[11],c[12],c[13],c[14]);
    }
    let _ = writeln!(
        Console,
        "SNN {NAME} word errors={errors}/{}",
        TILES * STEPS * 8
    );
    if errors != 0 || compute.contains(&0) {
        return Err(1);
    }
    report("PLE compute (busy)", PLE_HZ, &compute);
    report("Resident update (I/O)", CPU_HZ, &update_time);
    report("E2E (full readback)", CPU_HZ, &e2e);
    Ok(())
}
