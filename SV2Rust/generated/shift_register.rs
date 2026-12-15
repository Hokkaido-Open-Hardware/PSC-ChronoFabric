#![no_std]
#![allow(unused_parens, non_snake_case)]

#[derive(Clone, Copy, Default, Debug, PartialEq, Eq)]
pub struct Inputs {
    pub p_rst: u32,
    pub p_serial: u32,
}

#[derive(Clone, Copy, Default, Debug, PartialEq, Eq)]
pub struct Outputs {
    pub p_q: u32,
}

#[derive(Default)]
pub struct Circuit {
    inputs: Inputs,
    r0: u32,
}
impl Circuit {
    pub fn reset(&mut self) { *self = Self::default(); }
    pub fn set_inputs(&mut self, inputs: Inputs) {
        self.inputs = Inputs {
            p_rst: inputs.p_rst & 0x1,
            p_serial: inputs.p_serial & 0x1,
        };
    }
    pub fn tick(&mut self) {
        let v1 = if (self.inputs.p_rst) != 0 { 0u32 } else { (self.inputs.p_serial | ((self.r0 & 0x7fff) << 1)) };
        let next_r0 = (v1);
        self.r0 = next_r0;
    }
    pub fn finish(&mut self) {
    }
    pub fn eval_comb(&self) -> Outputs {
        Outputs {
            p_q: (self.r0),
        }
    }
    pub fn get_outputs(&self) -> Outputs { self.eval_comb() }
}
