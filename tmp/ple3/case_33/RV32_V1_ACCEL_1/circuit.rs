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


pub struct Circuit { inputs: Inputs, q: [u32; 17], result: u32 }
impl Default for Circuit { fn default() -> Self { Self { inputs: Inputs::default(),
    q: [0; 17], result: 0 } } }
impl Circuit {
    pub fn reset(&mut self) { *self = Self::default(); }
    pub fn set_inputs(&mut self, v: Inputs) { self.inputs = Inputs { p_rst: v.p_rst & 1, p_stimulus: v.p_stimulus & 65535 }; }
    pub fn eval_comb(&self) -> Outputs { Outputs { p_result: self.result } }
    pub fn get_outputs(&self) -> Outputs { self.eval_comb() }
    pub fn tick(&mut self) {
        if self.inputs.p_rst != 0 {
            self.q = [131073, 262147, 393221, 524295, 655369, 786443, 917517, 1048591, 1179665, 1310739, 1441813, 1572887, 1703961, 1835035, 1966109, 2097183, 33];
            self.result = 1; return;
        }
        let mut prev = self.inputs.p_stimulus << 16;
        let mut reduction = 0u32;
        let old = self.q[0];
        let next = chain16(old, prev);
        self.q[0] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[1];
        let next = chain16(old, prev);
        self.q[1] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[2];
        let next = chain16(old, prev);
        self.q[2] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[3];
        let next = chain16(old, prev);
        self.q[3] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[4];
        let next = chain16(old, prev);
        self.q[4] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[5];
        let next = chain16(old, prev);
        self.q[5] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[6];
        let next = chain16(old, prev);
        self.q[6] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[7];
        let next = chain16(old, prev);
        self.q[7] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[8];
        let next = chain16(old, prev);
        self.q[8] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[9];
        let next = chain16(old, prev);
        self.q[9] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[10];
        let next = chain16(old, prev);
        self.q[10] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[11];
        let next = chain16(old, prev);
        self.q[11] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[12];
        let next = chain16(old, prev);
        self.q[12] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[13];
        let next = chain16(old, prev);
        self.q[13] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[14];
        let next = chain16(old, prev);
        self.q[14] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[15];
        let next = chain16(old, prev);
        self.q[15] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[16];
        let next = chain16(old, prev);
        let next = next & 65535;
        self.q[16] = next;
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
