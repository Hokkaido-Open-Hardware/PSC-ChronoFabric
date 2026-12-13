#![no_std]
#![allow(unused_parens, non_snake_case)]

#[derive(Clone, Copy, Default, Debug, PartialEq, Eq)]
pub struct Inputs {
    pub p_rst: u32,
    pub p_stimulus: u32,
}

#[derive(Clone, Copy, Default, Debug, PartialEq, Eq)]
pub struct Outputs {
    pub p_result: u32,
}

// The generated Circuit owns exclusive access to this peripheral.
#[inline(always)]
fn write(reg: usize, value: u32) {
    unsafe { core::ptr::write_volatile((0x1000_b000 + reg) as *mut u32, value) }
}
#[inline(always)]
fn read(reg: usize) -> u32 {
    unsafe { core::ptr::read_volatile((0x1000_b000 + reg) as *const u32) }
}
pub fn counters() -> [u32; 4] { [read(56), read(60), read(64), read(68)] }
pub fn error_code() -> u32 { read(72) }
pub fn processing_elements() -> u32 { read(8) }
fn install(code: &[u64], state_words: usize, seeds: &[u32]) {
    assert!(read(0) == 0x504c4531 && read(4) == 1);
    write(12, 1);
    write(40, 0);
    for &op in code { write(44, op as u32); write(44, (op >> 32) as u32); }
    write(48, 0);
    for _ in 0..state_words { write(52, 0); }
    write(48, 0);
    for &seed in seeds { write(80, seed); }
    assert!(error_code() == 0);
}

const CODE:[u64;2]=[11520278215557972012, 11231977470662017025];
const SEEDS:[u32;44]=[131073, 262147, 393221, 524295, 655369, 786443, 917517, 1048591, 1179665, 1310739, 1441813, 1572887, 1703961, 1835035, 1966109, 2097183, 2228257, 2359331, 2490405, 2621479, 2752553, 2883627, 3014701, 3145775, 3276849, 3407923, 3538997, 3670071, 3801145, 3932219, 4063293, 4194367, 4325441, 4456515, 4587589, 4718663, 4849737, 4980811, 5111885, 5242959, 5374033, 5505107, 5636181, 5767255];
pub struct Circuit { _private: core::marker::PhantomData<*mut ()> }
impl Circuit {
/// Caller must exclusively own the PLE MMIO device until this handle is dropped.
pub unsafe fn attach() -> Self { let mut s=Self{_private:core::marker::PhantomData}; s.reset(); s }
pub fn reset(&mut self) { install(&CODE,44,&SEEDS); self.set_inputs(Inputs::default()); }
pub fn set_inputs(&mut self, v:Inputs) {write(24,0);
write(28,v.p_stimulus & 65535);
write(28,v.p_rst & 1);
}
pub fn tick(&mut self) { write(20,0); }
pub fn eval_comb(&self)->Outputs {
let p_result=read(36);
Outputs { p_result } }
pub fn get_outputs(&self)->Outputs {self.eval_comb()}
pub fn finish(&mut self) {while read(16)&1!=0 {core::hint::spin_loop();}}
}
