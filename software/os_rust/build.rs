// Link the unmodified EEMBC sources only into the RV32 user shell. Keep Cargo's
// dependency tracking for native objects even when the Rust sources are unchanged.
use std::{env, path::PathBuf, process::Command};

fn setting(key: &str) -> String {
    println!("cargo:rerun-if-env-changed={key}");
    env::var(key).expect("build the CoreMark shell through the PSC-OS Makefile")
}

fn main() {
    println!("cargo:rerun-if-changed=build.rs");
    if env::var_os("CARGO_FEATURE_COREMARK").is_none() {
        return;
    }
    let upstream = PathBuf::from("../../hardware/sim/coremark");
    let out = PathBuf::from(env::var_os("OUT_DIR").unwrap());
    let cc = setting("COREMARK_CC");
    let arch = setting("COREMARK_ARCH");
    let hz: u32 = setting("COREMARK_CPU_HZ").parse().expect("CPU Hz");
    assert!(hz > 0);
    let flags = format!("{arch} -O3 -ffreestanding -fno-stack-protector -fno-strict-aliasing -fwrapv -ffunction-sections -fdata-sections");
    println!("cargo:rustc-env=COREMARK_FLAGS={flags}");
    println!("cargo:rustc-env=COREMARK_CPU_HZ={hz}");
    println!("cargo:rerun-if-changed=coremark/core_portme.h");
    println!("cargo:rerun-if-changed={}/coremark.h", upstream.display());
    println!("cargo:rerun-if-changed={}/coremark.md5", upstream.display());
    assert!(
        Command::new("md5sum")
            .current_dir(&upstream)
            .args(["--quiet", "-c", "coremark.md5"])
            .status()
            .unwrap()
            .success(),
        "EEMBC CoreMark source check failed"
    );
    for file in [
        "core_main",
        "core_list_join",
        "core_matrix",
        "core_state",
        "core_util",
        "core_portme",
    ] {
        let dir = if file == "core_portme" {
            std::path::Path::new("coremark")
        } else {
            &upstream
        };
        let source = dir.join(format!("{file}.c"));
        let obj = out.join(format!("{file}.o"));
        println!("cargo:rerun-if-changed={}", source.display());
        assert!(
            Command::new(&cc)
                .args(flags.split_whitespace())
                .args(["-Icoremark", "-I"])
                .arg(&upstream)
                .arg("-c")
                .arg(source)
                .arg("-o")
                .arg(&obj)
                .status()
                .unwrap()
                .success(),
            "failed to compile {file}"
        );
        println!("cargo:rustc-link-arg-bin=user={}", obj.display());
    }
}
