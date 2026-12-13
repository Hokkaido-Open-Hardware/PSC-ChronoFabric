#![no_std]
#![allow(unused_parens, non_snake_case)]

#[derive(Clone, Copy, Default, Debug, PartialEq, Eq)]
pub struct Inputs {
    pub p_reset_n: u32,
    pub p_stim: u32,
}

#[derive(Clone, Copy, Default, Debug, PartialEq, Eq)]
pub struct Outputs {
    pub p_pins: u32,
}

#[derive(Default)]
pub struct Circuit {
    inputs: Inputs,
    r13: u32,
    r14: u32,
    r15: u32,
    r16: u32,
    r17: u32,
    r18: u32,
    r19: u32,
    r20: u32,
    r21: u32,
    r22: u32,
}
impl Circuit {
    pub fn reset(&mut self) { *self = Self::default(); }
    pub fn set_inputs(&mut self, inputs: Inputs) {
        self.inputs = Inputs {
            p_reset_n: inputs.p_reset_n & 0x1,
            p_stim: inputs.p_stim & 0xffffffff,
        };
        if self.inputs.p_reset_n == 0 {
            self.r13 = 0;
            self.r14 = 1;
            self.r15 = 0;
            self.r16 = 1;
            self.r17 = 0;
            self.r18 = 0;
            self.r19 = 0;
            self.r20 = 255;
            self.r21 = 0;
            self.r22 = 0;
        }
    }
    pub fn tick(&mut self) {
        let v0 = (((self.r17).wrapping_add((0x1u32))) as u32 & 0xffff);
        let v10 = ((!(self.r22)) as u32 & 0x1);
        let v11 = ((!(self.r15)) as u32 & 0x1);
        let v5 = ((((self.r18) == 0)) as u32 & 0x1);
        let v7 = ((((self.r19) == 0)) as u32 & 0x1);
        let v8 = ((((((self.r18) << 28) as i32 >> 28) as u32).wrapping_neg()) as u32 & 0xf);
        let v52 = (((self.r18).wrapping_sub((0x1u32))) as u32 & 0x7);
        let v50 = (((if (self.r18) >= 32 { 0 } else { (self.r20) >> (self.r18) })) as u32 & 0x1);
        let v36 = if (((self.inputs.p_stim >> 11) & 0x1)) != 0 { (0x1u32) } else { 0u32 };
        let v41 = if (((self.inputs.p_stim >> 10) & 0x1)) != 0 { (0x2u32) } else { (0x4u32) };
        let v2 = ((((v10) & (self.r15))) as u32 & 0x1);
        let v3 = ((((self.r22) & (v11))) as u32 & 0x1);
        let v38 = if (v5) != 0 { (self.r21) } else { (self.r13) };
        let v6 = ((((((self.inputs.p_stim >> 8) & 0x1)) != 0 && (v7) != 0)) as u32 & 0x1);
        let v48 = (((if (((((v8) << 28) as i32 >> 28) as u32) as i32) < 0 { if ((((v8) << 28) as i32 >> 28) as u32).wrapping_neg() >= 32 { 0 } else { (0x1u32) << ((((v8) << 28) as i32 >> 28) as u32).wrapping_neg() } } else { (if ((((v8) << 28) as i32 >> 28) as u32) >= 32 { 0 } else { (0x1u32) >> ((((v8) << 28) as i32 >> 28) as u32) }) })) as u32 & 0xff);
        let v49 = (((if (((((v8) << 28) as i32 >> 28) as u32) as i32) < 0 { if ((((v8) << 28) as i32 >> 28) as u32).wrapping_neg() >= 32 { 0 } else { (((self.inputs.p_stim >> 9) & 0x1)) << ((((v8) << 28) as i32 >> 28) as u32).wrapping_neg() } } else { (if ((((v8) << 28) as i32 >> 28) as u32) >= 32 { 0 } else { (((self.inputs.p_stim >> 9) & 0x1)) >> ((((v8) << 28) as i32 >> 28) as u32) }) })) as u32 & 0xff);
        let v32 = if (self.r15) != 0 { (self.r16) } else { (v50) };
        let v37 = if (((self.inputs.p_stim >> 8) & 0x1)) != 0 { (v36) } else { (self.r14) };
        let v51 = (((v41).wrapping_sub((0x1u32))) as u32 & 0xffff);
        let v39 = if (v3) != 0 { (v38) } else { (self.r13) };
        let v24 = if (v6) != 0 { (0x1u32) } else { (self.r19) };
        let v28 = if (v6) != 0 { (0x7u32) } else { (self.r18) };
        let v46 = if (v6) != 0 { 0u32 } else { (self.r21) };
        let v47 = if (v6) != 0 { ((self.inputs.p_stim & 0xff)) } else { (self.r20) };
        let v9 = ((!(v48)) as u32 & 0xff);
        let v33 = if (self.r19) != 0 { (v32) } else { (self.r16) };
        let v4 = ((((self.r17) == (v51))) as u32 & 0x1);
        let v40 = if (self.r19) != 0 { (v39) } else { (self.r13) };
        let v25 = if (v5) != 0 { 0u32 } else { (v24) };
        let v29 = if (v5) != 0 { (v28) } else { (v52) };
        let v23 = if (((self.inputs.p_stim >> 8) & 0x1)) != 0 { ((self.inputs.p_stim & 0xff)) } else { (v47) };
        let v1 = ((((v46) & (v9))) as u32 & 0xff);
        let v34 = if (v4) != 0 { (v11) } else { (self.r15) };
        let v44 = if (v4) != 0 { 0u32 } else { (v0) };
        let v26 = if (v3) != 0 { (v25) } else { (v24) };
        let v30 = if (v3) != 0 { (v29) } else { (v28) };
        let v12 = ((((v1) | (v49))) as u32 & 0xff);
        let v35 = if (self.r19) != 0 { (v34) } else { 0u32 };
        let v45 = if (self.r19) != 0 { (v44) } else { 0u32 };
        let v27 = if (self.r19) != 0 { (v26) } else { (v24) };
        let v31 = if (self.r19) != 0 { (v30) } else { (v28) };
        let v42 = if (v2) != 0 { (v12) } else { (v46) };
        let v43 = if (self.r19) != 0 { (v42) } else { (v46) };
        let next_r13 = (v40);
        let next_r14 = (v37);
        let next_r15 = (v35);
        let next_r16 = (v33);
        let next_r17 = (v45);
        let next_r18 = (v31);
        let next_r19 = (v27);
        let next_r20 = (v23);
        let next_r21 = (v43);
        let next_r22 = (self.r15);
        self.r13 = if self.inputs.p_reset_n == 0 { 0 } else { next_r13 };
        self.r14 = if self.inputs.p_reset_n == 0 { 1 } else { next_r14 };
        self.r15 = if self.inputs.p_reset_n == 0 { 0 } else { next_r15 };
        self.r16 = if self.inputs.p_reset_n == 0 { 1 } else { next_r16 };
        self.r17 = if self.inputs.p_reset_n == 0 { 0 } else { next_r17 };
        self.r18 = if self.inputs.p_reset_n == 0 { 0 } else { next_r18 };
        self.r19 = if self.inputs.p_reset_n == 0 { 0 } else { next_r19 };
        self.r20 = if self.inputs.p_reset_n == 0 { 255 } else { next_r20 };
        self.r21 = if self.inputs.p_reset_n == 0 { 0 } else { next_r21 };
        self.r22 = if self.inputs.p_reset_n == 0 { 0 } else { next_r22 };
    }
    pub fn finish(&mut self) {
    }
    pub fn eval_comb(&self) -> Outputs {
        Outputs {
            p_pins: (self.r13 | (self.r19 << 8) | (self.r16 << 9) | (self.r15 << 10) | (self.r14 << 11) | (self.r18 << 12) | (self.r19 << 15)),
        }
    }
    pub fn get_outputs(&self) -> Outputs { self.eval_comb() }
}
