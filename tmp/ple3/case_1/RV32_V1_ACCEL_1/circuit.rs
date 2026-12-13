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


pub struct Circuit { inputs: Inputs, q: [u32; 1], result: u32 }
impl Default for Circuit { fn default() -> Self { Self { inputs: Inputs::default(),
    q: [0; 1], result: 0 } } }
impl Circuit {
    pub fn reset(&mut self) { *self = Self::default(); }
    pub fn set_inputs(&mut self, v: Inputs) { self.inputs = Inputs { p_rst: v.p_rst & 1, p_stimulus: v.p_stimulus & 65535 }; }
    pub fn eval_comb(&self) -> Outputs { Outputs { p_result: self.result } }
    pub fn get_outputs(&self) -> Outputs { self.eval_comb() }
    pub fn tick(&mut self) {
        if self.inputs.p_rst != 0 {
            self.q = [1];
            self.result = 1; return;
        }
        let prev = self.inputs.p_stimulus << 16;
        let mut reduction = 0u32;
        let old = self.q[0];
        let next = chain16(old, prev);
        let next = next & 65535;
        self.q[0] = next;
        reduction ^= next;
        self.result = (reduction ^ (reduction >> 16)) & 65535;
    }
}
#[inline(always)]
fn chain16(a: u32, b: u32) -> u32 {
    let result;
    unsafe { core::arch::asm!(".insn r 11, 2, 0, {d}, {a}, {b}",
        d = lateout(reg) result, a = in(reg) a, b = in(reg) b, options(pure, nomem, nostack)); }
    result
}
