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
    r1: u32,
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
        let v0 = ((((self.r1 >> 15) | ((self.r1 & 0x7fff) << 1)).wrapping_add((self.inputs.p_stimulus))) as u32 & 0xffff);
        let v2 = if (self.inputs.p_rst) != 0 { (0x1u32) } else { (v0) };
        let next_r1 = (v2);
        self.r1 = next_r1;
    }
    pub fn finish(&mut self) {
    }
    pub fn eval_comb(&self) -> Outputs {
        Outputs {
            p_result: (self.r1),
        }
    }
    pub fn get_outputs(&self) -> Outputs { self.eval_comb() }
}
