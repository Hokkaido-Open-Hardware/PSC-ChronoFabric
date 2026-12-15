// Host harness for the OS parser and the no_std app's timing calculations.
#[allow(dead_code)]
#[path = "../../software/os_rust/src/kernel/syscall.rs"]
pub mod syscall;
mod kernel {
    pub use crate::syscall;
}
#[path = "../../software/os_rust/src/shell/fpga_args.rs"]
mod fpga_args;
mod timing;
