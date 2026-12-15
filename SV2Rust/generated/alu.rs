#![no_std]
#![allow(unused_parens, non_snake_case)]

#[derive(Clone, Copy, Default, Debug, PartialEq, Eq)]
pub struct Inputs {
    pub p_a: u32,
    pub p_b: u32,
    pub p_op: u32,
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
            p_a: inputs.p_a & 0xffffffff,
            p_b: inputs.p_b & 0xffffffff,
            p_op: inputs.p_op & 0xf,
        };
    }
    pub fn tick(&mut self) {
    }
    pub fn finish(&mut self) {
    }
    pub fn eval_comb(&self) -> Outputs {
        let v0 = (((self.inputs.p_a).wrapping_add((self.inputs.p_b))) as u32 & 0xffffffff);
        let v1 = ((((self.inputs.p_a) == (self.inputs.p_b))) as u32 & 0xffffffff);
        let v2 = (((((self.inputs.p_a) as i32) < ((self.inputs.p_b) as i32))) as u32 & 0xffffffff);
        let v3 = (((self.inputs.p_a).wrapping_mul((self.inputs.p_b))) as u32 & 0xffffffff);
        let v10 = ((((self.inputs.p_op) == (0x3u32))) as u32 & 0x1);
        let v11 = ((((self.inputs.p_op) == (0x2u32))) as u32 & 0x1);
        let v12 = ((((self.inputs.p_op) == (0x1u32))) as u32 & 0x1);
        let v13 = ((((self.inputs.p_op) == 0)) as u32 & 0x1);
        let v14 = (((if ((self.inputs.p_b & 0x1f)) >= 32 { 0 } else { (self.inputs.p_a) >> ((self.inputs.p_b & 0x1f)) })) as u32 & 0x1);
        let v15 = (((if (self.inputs.p_b) >= 32 { 0 } else { (self.inputs.p_a) << (self.inputs.p_b) })) as u32 & 0xffffffff);
        let v16 = (((if (self.inputs.p_b) >= 32 { ((self.inputs.p_a) as i32) >> 31 } else { ((self.inputs.p_a) as i32) >> (self.inputs.p_b) })) as u32 & 0xffffffff);
        let v17 = (((self.inputs.p_a).wrapping_sub((self.inputs.p_b))) as u32 & 0xffffffff);
        let v18 = ((((self.inputs.p_a) ^ (self.inputs.p_b))) as u32 & 0xffffffff);
        let v5 = ((((self.inputs.p_op) == (0x8u32))) as u32 & 0x1);
        let v6 = ((((self.inputs.p_op) == (0x7u32))) as u32 & 0x1);
        let v7 = ((((self.inputs.p_op) == (0x6u32))) as u32 & 0x1);
        let v8 = ((((self.inputs.p_op) == (0x5u32))) as u32 & 0x1);
        let v9 = ((((self.inputs.p_op) == (0x4u32))) as u32 & 0x1);
        let v4 = if (v13) != 0 { (v0) } else { if (v12) != 0 { (v17) } else { if (v11) != 0 { (v3) } else { if (v10) != 0 { (v16) } else { if (v9) != 0 { (v15) } else { if (v8) != 0 { (v2) } else { if (v7) != 0 { (v1) } else { if (v6) != 0 { (v18) } else { if (v5) != 0 { (v14) } else { 0u32 } } } } } } } } };
        Outputs {
            p_y: (v4),
        }
    }
    pub fn get_outputs(&self) -> Outputs { self.eval_comb() }
}
