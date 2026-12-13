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


pub struct Circuit { inputs: Inputs, q: [u32; 44], result: u32 }
impl Default for Circuit { fn default() -> Self { Self { inputs: Inputs::default(),
    q: [0; 44], result: 0 } } }
impl Circuit {
    pub fn reset(&mut self) { *self = Self::default(); }
    pub fn set_inputs(&mut self, v: Inputs) { self.inputs = Inputs { p_rst: v.p_rst & 1, p_stimulus: v.p_stimulus & 65535 }; }
    pub fn eval_comb(&self) -> Outputs { Outputs { p_result: self.result } }
    pub fn get_outputs(&self) -> Outputs { self.eval_comb() }
    pub fn tick(&mut self) {
        if self.inputs.p_rst != 0 {
            self.q = [131073, 262147, 393221, 524295, 655369, 786443, 917517, 1048591, 1179665, 1310739, 1441813, 1572887, 1703961, 1835035, 1966109, 2097183, 2228257, 2359331, 2490405, 2621479, 2752553, 2883627, 3014701, 3145775, 3276849, 3407923, 3538997, 3670071, 3801145, 3932219, 4063293, 4194367, 4325441, 4456515, 4587589, 4718663, 4849737, 4980811, 5111885, 5242959, 5374033, 5505107, 5636181, 5767255];
            self.result = 88; return;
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
        self.q[16] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[17];
        let next = chain16(old, prev);
        self.q[17] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[18];
        let next = chain16(old, prev);
        self.q[18] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[19];
        let next = chain16(old, prev);
        self.q[19] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[20];
        let next = chain16(old, prev);
        self.q[20] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[21];
        let next = chain16(old, prev);
        self.q[21] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[22];
        let next = chain16(old, prev);
        self.q[22] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[23];
        let next = chain16(old, prev);
        self.q[23] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[24];
        let next = chain16(old, prev);
        self.q[24] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[25];
        let next = chain16(old, prev);
        self.q[25] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[26];
        let next = chain16(old, prev);
        self.q[26] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[27];
        let next = chain16(old, prev);
        self.q[27] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[28];
        let next = chain16(old, prev);
        self.q[28] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[29];
        let next = chain16(old, prev);
        self.q[29] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[30];
        let next = chain16(old, prev);
        self.q[30] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[31];
        let next = chain16(old, prev);
        self.q[31] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[32];
        let next = chain16(old, prev);
        self.q[32] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[33];
        let next = chain16(old, prev);
        self.q[33] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[34];
        let next = chain16(old, prev);
        self.q[34] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[35];
        let next = chain16(old, prev);
        self.q[35] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[36];
        let next = chain16(old, prev);
        self.q[36] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[37];
        let next = chain16(old, prev);
        self.q[37] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[38];
        let next = chain16(old, prev);
        self.q[38] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[39];
        let next = chain16(old, prev);
        self.q[39] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[40];
        let next = chain16(old, prev);
        self.q[40] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[41];
        let next = chain16(old, prev);
        self.q[41] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[42];
        let next = chain16(old, prev);
        self.q[42] = next;
        reduction ^= next;
        prev = old;
        let old = self.q[43];
        let next = chain16(old, prev);
        self.q[43] = next;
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
