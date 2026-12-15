#![no_std]
#![allow(unused_parens, non_snake_case)]

#[derive(Clone, Copy, Default, Debug, PartialEq, Eq)]
pub struct Inputs {
    pub p_rst: u32,
    pub p_en: u32,
}

#[derive(Clone, Copy, Default, Debug, PartialEq, Eq)]
pub struct Outputs {
    pub p_count: u32,
}

#[derive(Default)]
pub struct Circuit {
    inputs: Inputs,
    r1: u32,
}
impl Circuit {
    pub fn reset(&mut self) { *self = Self::default(); }
    pub fn set_inputs(&mut self, inputs: Inputs) {
        self.inputs = Inputs {
            p_rst: inputs.p_rst & 0x1,
            p_en: inputs.p_en & 0x1,
        };
    }
    pub fn tick(&mut self) {
        let v0 = (((self.r1).wrapping_add((0x1u32))) as u32 & 0xffffffff);
        let v2 = if (self.inputs.p_en) != 0 { (v0) } else { (self.r1) };
        let v3 = if (self.inputs.p_rst) != 0 { 0u32 } else { (v2) };
        let next_r1 = (v3);
        self.r1 = next_r1;
    }
    pub fn finish(&mut self) {
    }
    pub fn eval_comb(&self) -> Outputs {
        Outputs {
            p_count: (self.r1),
        }
    }
    pub fn get_outputs(&self) -> Outputs { self.eval_comb() }
}
