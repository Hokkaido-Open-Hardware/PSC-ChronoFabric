#![no_std]
#![allow(unused_parens, non_snake_case)]

#[derive(Clone, Copy, Default, Debug, PartialEq, Eq)]
pub struct Inputs {
    pub p_rst: u32,
    pub p_sample: u32,
}

#[derive(Clone, Copy, Default, Debug, PartialEq, Eq)]
pub struct Outputs {
    pub p_rise: u32,
}

#[derive(Default)]
pub struct Circuit {
    inputs: Inputs,
    r2: u32,
    r3: u32,
}
impl Circuit {
    pub fn reset(&mut self) { *self = Self::default(); }
    pub fn set_inputs(&mut self, inputs: Inputs) {
        self.inputs = Inputs {
            p_rst: inputs.p_rst & 0x1,
            p_sample: inputs.p_sample & 0x1,
        };
    }
    pub fn tick(&mut self) {
        let v1 = ((((self.r3) == 0)) as u32 & 0x1);
        let v5 = if (self.inputs.p_rst) != 0 { 0u32 } else { (self.inputs.p_sample) };
        let v0 = ((((self.inputs.p_sample) != 0 && (v1) != 0)) as u32 & 0x1);
        let v4 = if (self.inputs.p_rst) != 0 { 0u32 } else { (v0) };
        let next_r2 = (v4);
        let next_r3 = (v5);
        self.r2 = next_r2;
        self.r3 = next_r3;
    }
    pub fn finish(&mut self) {
    }
    pub fn eval_comb(&self) -> Outputs {
        Outputs {
            p_rise: (self.r2),
        }
    }
    pub fn get_outputs(&self) -> Outputs { self.eval_comb() }
}
