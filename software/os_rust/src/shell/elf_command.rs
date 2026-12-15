//! shell/elf_command.c. Read the complete image before the synchronous ELF call.
use crate::{
    api::user::*,
    fs::fat32_stream::File,
    kernel::{elf_loader::FILE_MAX, syscall::SYS_ELF_RUN},
};
/// Keep the image on the shell stack until the synchronous ELF syscall has returned.
pub fn cmd_run_elf(name: &str) -> Result<i32, i32> {
    run_image(name, 0, 0)
}

pub fn run_image(name: &str, flags: u32, hz: u32) -> Result<i32, i32> {
    #[repr(C, align(16))]
    struct Guarded {
        head: u32,
        bytes: [u8; FILE_MAX],
        tail: u32,
    }
    let mut storage = Guarded {
        head: 0x12345678,
        bytes: [0xa5; FILE_MAX],
        tail: 0x89abcdef,
    };
    let image = &mut storage.bytes;
    let sp: usize;
    unsafe {
        core::arch::asm!("mv {}, sp",out(reg) sp,options(nostack,nomem));
    }
    let base = image.as_ptr() as usize;
    let bottom = (crate::board::USER_STACK_TOP - crate::board::USER_STACK_SIZE) as usize;
    if sp < bottom || base < sp || base + FILE_MAX > crate::board::USER_STACK_TOP as usize {
        return Err(-7);
    }
    let mut file = File::default();
    file.open(&mut UserSd, name)?;
    if file.file_size as usize > image.len() {
        file.close();
        return Err(-7);
    }
    let size = file.file_size as usize;
    let mut actual = 0;
    let result = file.read(&mut UserSd, &mut image[..size], &mut actual);
    file.close();
    result?;
    let guards = unsafe {
        core::ptr::read_volatile(&storage.head) == 0x12345678
            && core::ptr::read_volatile(&storage.tail) == 0x89abcdef
    };
    let padding = image[size..]
        .iter()
        .all(|v| unsafe { core::ptr::read_volatile(v) } == 0xa5);
    if !guards || !padding {
        return Err(-7);
    }
    if actual as usize != size {
        return Err(-4);
    }
    // Reject options on legacy images before executing any application code.
    if (flags != 0 || hz != 0) && image[..size].get(9..16) != Some(b"PSCTIM1") {
        print(format_args!(
            "Timing options require a rebuilt SV2Rust ELF\n"
        ));
        return Err(-7);
    }
    let (status, exit) = unsafe {
        syscall(
            SYS_ELF_RUN,
            [image.as_ptr() as u32, actual, flags, hz, 0, 0],
        )
    };
    if status == 0 {
        Ok(exit as i32)
    } else {
        Err(status as i32)
    }
}

/// Resolve a case-insensitive circuit name to a root-directory FAT short name.
pub fn fpga_filename<'a>(arg: &str, buf: &'a mut [u8; 12]) -> Result<&'a str, i32> {
    use crate::fs::fat32_stream::{short_name, NAME};
    let base = match arg.split_once('.') {
        Some((base, ext)) if ext.eq_ignore_ascii_case("elf") => base,
        Some(_) => return Err(NAME),
        None => arg,
    };
    let n = base.len();
    if !(1..=8).contains(&n) || !base.is_ascii() {
        return Err(NAME);
    }
    buf[..n].copy_from_slice(base.as_bytes());
    buf[..n].make_ascii_uppercase();
    buf[n..n + 4].copy_from_slice(b".ELF");
    let name = core::str::from_utf8(&buf[..n + 4]).map_err(|_| NAME)?;
    short_name(name)?;
    Ok(name)
}
