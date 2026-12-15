#![no_std]
#![allow(unused_parens, non_snake_case)]

#[derive(Clone, Copy, Default, Debug, PartialEq, Eq)]
pub struct Inputs {
    pub p_a: u32,
    pub p_b: u32,
}

#[derive(Clone, Copy, Default, Debug, PartialEq, Eq)]
pub struct Outputs {
    pub p_y: u32,
}

#[derive(Default)]
pub struct Circuit {
    inputs: Inputs,
}
impl Circuit {
    pub fn reset(&mut self) { *self = Self::default(); }
    pub fn set_inputs(&mut self, inputs: Inputs) {
        self.inputs = Inputs {
            p_a: inputs.p_a & 0xff,
            p_b: inputs.p_b & 0xff,
        };
    }
    pub fn tick(&mut self) {
    }
    pub fn finish(&mut self) {
    }
    pub fn eval_comb(&self) -> Outputs {
        let v0 = ((((self.inputs.p_a) & (self.inputs.p_b))) as u32 & 0xff);
        let v1 = ((((self.inputs.p_a) | (self.inputs.p_b))) as u32 & 0xff);
        let v2 = ((((self.inputs.p_a) ^ (self.inputs.p_b))) as u32 & 0xff);
        Outputs {
            p_y: (v2 | (v1 << 8) | (v0 << 16)),
        }
    }
    pub fn get_outputs(&self) -> Outputs { self.eval_comb() }
}
