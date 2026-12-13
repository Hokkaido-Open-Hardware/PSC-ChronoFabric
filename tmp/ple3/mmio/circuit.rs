#![no_std]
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
fn install(code: &[u64], state_words: usize, seeds: &[u32]) {
    write(12, 1);
    write(40, 0);
    for &op in code { write(44, op as u32); write(44, (op >> 32) as u32); }
    write(48, 0);
    for _ in 0..state_words { write(52, 0); }
    write(48, 0);
    for &seed in seeds { write(80, seed); }
}

pub struct Inputs { pub p_rst:u32, pub p_stimulus:u32 }
pub struct Circuit;
pub struct Outputs { pub p_result:u32 }
impl Circuit {
    pub fn default()->Self { install(&CODE,0,&[]); Self }
    pub fn set_inputs(&mut self,i:Inputs) {write(24,0);write(28,i.p_stimulus);write(28,i.p_rst);}
    pub fn tick(&mut self){write(20,0);}
    pub fn get_outputs(&self)->Outputs{Outputs{p_result:read(36)}}
}
const CODE:[u64;3]=[2585173422854111232, 10664523917613334528, 10952754293765046272];