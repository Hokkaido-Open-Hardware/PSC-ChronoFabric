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

#[derive(Default)]
pub struct Circuit {
    inputs: Inputs,
    r9: u32,
    r10: u32,
    r11: u32,
    r12: u32,
    r13: u32,
    r14: u32,
    r15: u32,
    r16: u32,
    r17: u32,
}
impl Circuit {
    pub fn reset(&mut self) { *self = Self::default(); }
    pub fn set_inputs(&mut self, inputs: Inputs) {
        self.inputs = Inputs {
            p_rst: inputs.p_rst & 0x1,
            p_stimulus: inputs.p_stimulus & 0xffff,
        };
    }
    pub fn tick(&mut self) {
        let v0 = ((((self.r11 >> 15) | ((self.r11 & 0x7fff) << 1)).wrapping_add((self.r10))) as u32 & 0xffff);
        let v1 = ((((self.r12 >> 15) | ((self.r12 & 0x7fff) << 1)).wrapping_add((self.r11))) as u32 & 0xffff);
        let v2 = ((((self.r13 >> 15) | ((self.r13 & 0x7fff) << 1)).wrapping_add((self.r12))) as u32 & 0xffff);
        let v3 = ((((self.r14 >> 15) | ((self.r14 & 0x7fff) << 1)).wrapping_add((self.r13))) as u32 & 0xffff);
        let v4 = ((((self.r15 >> 15) | ((self.r15 & 0x7fff) << 1)).wrapping_add((self.r14))) as u32 & 0xffff);
        let v5 = ((((self.r16 >> 15) | ((self.r16 & 0x7fff) << 1)).wrapping_add((self.r15))) as u32 & 0xffff);
        let v6 = ((((self.r17 >> 15) | ((self.r17 & 0x7fff) << 1)).wrapping_add((self.r16))) as u32 & 0xffff);
        let v7 = ((((self.r9 >> 15) | ((self.r9 & 0x7fff) << 1)).wrapping_add((self.inputs.p_stimulus))) as u32 & 0xffff);
        let v8 = ((((self.r10 >> 15) | ((self.r10 & 0x7fff) << 1)).wrapping_add((self.r9))) as u32 & 0xffff);
        let v20 = if (self.inputs.p_rst) != 0 { (0x3u32) } else { (v0) };
        let v21 = if (self.inputs.p_rst) != 0 { (0x4u32) } else { (v1) };
        let v22 = if (self.inputs.p_rst) != 0 { (0x5u32) } else { (v2) };
        let v23 = if (self.inputs.p_rst) != 0 { (0x6u32) } else { (v3) };
        let v24 = if (self.inputs.p_rst) != 0 { (0x7u32) } else { (v4) };
        let v25 = if (self.inputs.p_rst) != 0 { (0x8u32) } else { (v5) };
        let v26 = if (self.inputs.p_rst) != 0 { (0x9u32) } else { (v6) };
        let v18 = if (self.inputs.p_rst) != 0 { (0x1u32) } else { (v7) };
        let v19 = if (self.inputs.p_rst) != 0 { (0x2u32) } else { (v8) };
        let next_r9 = (v18);
        let next_r10 = (v19);
        let next_r11 = (v20);
        let next_r12 = (v21);
        let next_r13 = (v22);
        let next_r14 = (v23);
        let next_r15 = (v24);
        let next_r16 = (v25);
        let next_r17 = (v26);
        self.r9 = next_r9;
        self.r10 = next_r10;
        self.r11 = next_r11;
        self.r12 = next_r12;
        self.r13 = next_r13;
        self.r14 = next_r14;
        self.r15 = next_r15;
        self.r16 = next_r16;
        self.r17 = next_r17;
    }
    pub fn finish(&mut self) {
    }
    pub fn eval_comb(&self) -> Outputs {
        let v33 = ((((self.r9) ^ (self.r10))) as u32 & 0xffff);
        let v34 = ((((v33) ^ (self.r11))) as u32 & 0xffff);
        let v27 = ((((v34) ^ (self.r12))) as u32 & 0xffff);
        let v28 = ((((v27) ^ (self.r13))) as u32 & 0xffff);
        let v29 = ((((v28) ^ (self.r14))) as u32 & 0xffff);
        let v30 = ((((v29) ^ (self.r15))) as u32 & 0xffff);
        let v31 = ((((v30) ^ (self.r16))) as u32 & 0xffff);
        let v32 = ((((v31) ^ (self.r17))) as u32 & 0xffff);
        Outputs {
            p_result: (v32),
        }
    }
    pub fn get_outputs(&self) -> Outputs { self.eval_comb() }
}
