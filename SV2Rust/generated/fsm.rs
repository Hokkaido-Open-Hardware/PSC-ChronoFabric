#![no_std]
#![allow(unused_parens, non_snake_case)]

#[derive(Clone, Copy, Default, Debug, PartialEq, Eq)]
pub struct Inputs {
    pub p_rst: u32,
    pub p_go: u32,
}

#[derive(Clone, Copy, Default, Debug, PartialEq, Eq)]
pub struct Outputs {
    pub p_state: u32,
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
            p_go: inputs.p_go & 0x1,
        };
    }
    pub fn tick(&mut self) {
        let v2 = ((((self.r0) == (0x1u32))) as u32 & 0x1);
        let v3 = if (self.inputs.p_go) != 0 { (0x1u32) } else { (self.r0) };
        let v4 = ((((self.r0) == 0)) as u32 & 0x1);
        let v1 = if (v4) != 0 { (v3) } else { if (v2) != 0 { (0x2u32) } else { 0u32 } };
        let v5 = if (self.inputs.p_rst) != 0 { 0u32 } else { (v1) };
        let next_r0 = (v5);
        self.r0 = next_r0;
    }
    pub fn finish(&mut self) {
    }
    pub fn eval_comb(&self) -> Outputs {
        Outputs {
            p_state: (self.r0),
        }
    }
    pub fn get_outputs(&self) -> Outputs { self.eval_comb() }
}
