use crate::kernel::syscall::{FPGA_AUTO, FPGA_BENCH, FPGA_MONITOR};

pub fn parse<'a>(mut args: &[&'a str]) -> Option<(&'a str, u32, u32)> {
    let mut name = None;
    let mut flags = 0;
    let mut hz = 0;
    while let Some((&arg, rest)) = args.split_first() {
        args = rest;
        match arg {
            "--bench" if flags == 0 && hz == 0 => flags = FPGA_BENCH,
            "--auto" if flags & !FPGA_MONITOR == 0 && hz == 0 => flags |= FPGA_AUTO,
            "--monitor" if flags & !FPGA_AUTO == 0 => flags |= FPGA_MONITOR,
            "--freq" if flags & !FPGA_MONITOR == 0 && hz == 0 => {
                let (value, rest) = args.split_first()?;
                hz = value.parse::<u32>().ok().filter(|&n| n > 0)?;
                args = rest;
            }
            s if !s.starts_with("--") && name.is_none() => name = Some(s),
            _ => return None,
        }
    }
    if flags == FPGA_MONITOR && hz == 0 {
        flags |= FPGA_AUTO;
    }
    Some((name?, flags, hz))
}

#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn arguments() {
        assert_eq!(parse(&["a.elf"]), Some(("a.elf", 0, 0)));
        assert_eq!(
            parse(&["--freq", "123", "a", "--monitor"]),
            Some(("a", FPGA_MONITOR, 123))
        );
        assert_eq!(parse(&["a", "--bench"]), Some(("a", FPGA_BENCH, 0)));
        assert_eq!(
            parse(&["a", "--monitor"]),
            Some(("a", FPGA_AUTO | FPGA_MONITOR, 0))
        );
        for args in [
            &["a", "--freq", "0"][..],
            &["a", "--auto", "--bench"],
            &["a", "--freq"],
            &["a", "--freq", "4294967296"],
        ] {
            assert!(parse(args).is_none());
        }
    }
}
