//! Disk fixtures for the firmware loader, using the real payload build.
use crate::{boot_fat32::BootFat32, fs::fat32::BlockDevice};

struct Disk(Vec<[u8; 512]>);

impl BlockDevice for Disk {
    fn read(&mut self, lba: u32, dst: &mut [u8; 512]) -> Result<(), i32> {
        *dst = *self.0.get(lba as usize).ok_or(-1)?;
        Ok(())
    }

    fn write(&mut self, _: u32, _: &[u8; 512]) -> Result<(), i32> {
        panic!("boot must be read-only")
    }
}

fn disk(data: &[u8]) -> Disk {
    // A partitionless FAT32 image with one sector per cluster.
    let n = data.len().div_ceil(512);
    let mut blocks = vec![[0; 512]; 3 + n];
    let bpb = &mut blocks[0];
    bpb[11..17].copy_from_slice(&[0, 2, 1, 1, 0, 1]);
    bpb[36] = 1;
    bpb[44] = 2;
    bpb[510..].copy_from_slice(&[0x55, 0xaa]);
    blocks[2][..11].copy_from_slice(b"KERNEL  MEM");
    blocks[2][26] = 3;
    blocks[2][28..32].copy_from_slice(&(data.len() as u32).to_le_bytes());
    for (i, chunk) in data.chunks(512).enumerate() {
        let c = 3 + i;
        let next = if i + 1 == n {
            0x0fff_ffff
        } else {
            c as u32 + 1
        };
        blocks[1][4 * c..4 * c + 4].copy_from_slice(&next.to_le_bytes());
        blocks[c][..chunk.len()].copy_from_slice(chunk);
    }
    Disk(blocks)
}

fn load(dev: &mut Disk, dst: &mut [u32]) -> Result<u32, i32> {
    BootFat32::mount(dev)?.load_mem_file_bounded(dev, "KERNEL.MEM", dst)
}

#[test]
fn payload_round_trip() {
    let bin = include_bytes!("../payload/build/payload.bin");
    let mut dev = disk(include_bytes!("../payload/build/KERNEL.MEM"));
    let mut dst = vec![0; bin.len().div_ceil(4)];
    assert_eq!(load(&mut dev, &mut dst), Ok(dst.len() as u32));
    let out: Vec<_> = dst.into_iter().flat_map(u32::to_le_bytes).collect();
    assert_eq!(&out[..bin.len()], bin);
    assert!(out[bin.len()..].iter().all(|&byte| byte == 0));
}

#[test]
fn reject_malformed_or_oversized_image() {
    for data in ["", "1234", "ffffffff!", "00000001 00000002"] {
        let mut dst = [0xfeed_beef; 2];
        assert!(load(&mut disk(data.as_bytes()), &mut dst[..1]).is_err());
        assert_eq!(dst[1], 0xfeed_beef);
    }
}

#[test]
fn reject_truncated_chain() {
    let mut dev = disk(&[b'a'; 520]);
    dev.0[1][12..16].fill(0xff);
    assert!(load(&mut dev, &mut [0; 65]).is_err());
}
