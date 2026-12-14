//! Check a generated SD image with the same FAT32 reader and ELF validator as PSC-OS.
use psc_os::{
    fs::{fat32::BlockDevice, fat32_stream::File},
    kernel::elf_loader::{psc_elf_validate, FILE_MAX},
};
use std::io::{Read, Seek, SeekFrom};

struct Card(std::fs::File);

impl BlockDevice for Card {
    fn read(&mut self, lba: u32, sector: &mut [u8; 512]) -> Result<(), i32> {
        self.0
            .seek(SeekFrom::Start(u64::from(lba) * 512))
            .and_then(|_| self.0.read_exact(sector))
            .map_err(|_| -4)
    }

    fn write(&mut self, _: u32, _: &[u8; 512]) -> Result<(), i32> {
        Err(-4)
    }
}

fn main() {
    let mut args = std::env::args().skip(1);
    let mut card = Card(std::fs::File::open(args.next().expect("SD image")).unwrap());
    let name = args.next().expect("FAT filename");
    let mut file = File::default();
    file.open(&mut card, &name).expect("SD file open");
    let len = file.file_size as usize;
    assert!(len <= FILE_MAX);
    let mut data = vec![0; len];
    let mut actual = 0;
    file.read(&mut card, &mut data, &mut actual)
        .expect("SD read");
    file.close();
    assert_eq!(actual as usize, len);
    let plan = psc_elf_validate(&data).expect("PSC-OS ELF validation");
    println!("PASS {name} entry={:#x} pages={}", plan.entry, plan.pages);
}
