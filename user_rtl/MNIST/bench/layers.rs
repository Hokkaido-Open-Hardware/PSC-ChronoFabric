#[cfg(not(native))]
fn dense(a: &[u8], base: usize, b: &mut [u8], shift: u32, scores: &mut [i32; 12]) {
    // Zero point is 0. Keep the original index for each nonzero feature.
    // A final incomplete line has zero multipliers in the unused slots.
    let mut indices = [0u16; 786];
    let mut packed = [[0u32; 2]; 131];
    let mut count = 0;
    for (i, &x) in a.iter().enumerate() {
        if cfg!(include_zeros) || x != 0 {
            indices[count] = i as u16;
            let j = count % 6;
            packed[count / 6][j / 4] |= (x as u32) << (8 * (j % 4));
            count += 1;
        }
    }
    let tiles = count.div_ceil(6);
    let groups = if shift == 0 { 3 } else { b.len() / 4 };
    let mut start = 0;
    while start < groups {
        // 32 * ceil(784/6) can exceed the 4096-line bank on dense images.
        let end = groups.min(start + 4096 / tiles.max(1));
        let lines = (end - start) * tiles;
        let mut sums = [[0i32; 4]; 32];
        if cfg!(stream) && !cfg!(nano) && lines > 0 {
            write(184, 0);
        }
        for g in start..end {
            let row = base + g * (4 + a.len());
            for j in 0..4 {
                sums[g][j] = model(row + j) as i32;
            }
            for t in 0..tiles {
                let mut line = [0; 8];
                line[..2].copy_from_slice(&packed[t]);
                for k in 0..6 {
                    let i = t * 6 + k;
                    if i < count {
                        line[k + 2] = model(row + 4 + indices[i] as usize);
                    }
                }
                if cfg!(stream) {
                    #[cfg(nano)]
                    sdram::put((g - start) * tiles + t, line);
                    #[cfg(not(nano))]
                    for v in line {
                        write(188, v);
                    }
                } else {
                    write(24, 0);
                    for v in line {
                        write(28, v);
                    }
                    write(20, 0);
                    for j in 0..4 {
                        write(32, j as u32);
                        sums[g][j] += read(36) as i32;
                    }
                    assert_eq!(read(16), 0);
                }
            }
        }
        if cfg!(stream) && lines > 0 {
            #[cfg(nano)]
            sdram::publish();
            let last = lines as u32 - 1;
            write(152, last | (7 << 12) | (31 << 15) | (31 << 20));
            write(160, last << 12);
            write(164, 0);
            assert_eq!(read(180), 0);
            #[cfg(nano)]
            sdram::acquire();
            for g in start..end {
                for t in 0..tiles {
                    #[cfg(nano)]
                    sdram::accumulate((g - start) * tiles + t, &mut sums[g]);
                    #[cfg(not(nano))]
                    write(184, 32768 + (8 * ((g - start) * tiles + t)) as u32);
                    #[cfg(not(nano))]
                    for j in 0..4 {
                        sums[g][j] += read(188) as i32;
                    }
                }
            }
        }
        for g in start..end {
            finish_group(g, sums[g], b, shift, scores);
        }
        start = end;
    }
}
#[cfg(not(native))]
fn finish_group(g: usize, sums: [i32; 4], b: &mut [u8], shift: u32, scores: &mut [i32; 12]) {
    for j in 0..4 {
        if shift == 0 {
            scores[4 * g + j] = sums[j]
        } else {
            b[4 * g + j] = ((sums[j].max(0) + (1 << (shift - 1))) >> shift).min(255) as u8
        }
    }
}
