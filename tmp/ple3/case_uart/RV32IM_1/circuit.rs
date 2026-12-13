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
    r10: u32,
    r11: u32,
    r12: u32,
    r13: u32,
    r14: u32,
    r15: u32,
    r16: u32,
    r17: u32,
    r55: u32,
    r56: u32,
    r57: u32,
    r58: u32,
    r59: u32,
    r60: u32,
}
impl Circuit {
    pub fn reset(&mut self) { *self = Self::default(); }
    pub fn set_inputs(&mut self, inputs: Inputs) {
        self.inputs = Inputs {
            p_reset_n: inputs.p_reset_n & 0x1,
            p_stim: inputs.p_stim & 0xffffffff,
        };
        if self.inputs.p_reset_n == 0 {
            self.r10 = 0;
            self.r11 = 0;
            self.r12 = 0;
            self.r13 = 0;
            self.r14 = 0;
            self.r15 = 0;
            self.r16 = 1;
            self.r17 = 1;
            self.r55 = 0;
            self.r56 = 1;
            self.r57 = 0;
            self.r58 = 0;
            self.r59 = 0;
            self.r60 = 0;
        }
    }
    pub fn tick(&mut self) {
        let v21 = ((((self.r10) == (0x3u32))) as u32 & 0x1);
        let v22 = ((((self.r10) == (0x1u32))) as u32 & 0x1);
        let v23 = ((((self.r10) == 0)) as u32 & 0x1);
        let v78 = ((((self.r57) == (0x3u32))) as u32 & 0x1);
        let v81 = ((((self.r57) == 0)) as u32 & 0x1);
        let v79 = ((((self.r57) == (0x2u32))) as u32 & 0x1);
        let v80 = ((((self.r57) == (0x1u32))) as u32 & 0x1);
        let v3 = (((self.r12).wrapping_add((0x1u32))) as u32 & 0x7);
        let v5 = ((((self.r12) < (0x7u32))) as u32 & 0x1);
        let v6 = ((((self.r11) != 0)) as u32 & 0x1);
        let v7 = ((((((self.r12) << 28) as i32 >> 28) as u32).wrapping_neg()) as u32 & 0xf);
        let v19 = ((((self.r10) == (0x2u32))) as u32 & 0x1);
        let v24 = if (self.r17) != 0 { (0x1u32) } else { 0u32 };
        let v27 = if (self.r17) != 0 { (self.r13) } else { (self.r14) };
        let v33 = if (self.r17) != 0 { (self.r12) } else { 0u32 };
        let v50 = (((self.r11).wrapping_sub((0x1u32))) as u32 & 0x7);
        let v40 = if (self.r17) != 0 { (self.r11) } else { (0x4u32) };
        let v38 = if (self.r17) != 0 { (self.r11) } else { (0x7u32) };
        let v47 = if (self.r17) != 0 { (self.r10) } else { (0x1u32) };
        let v45 = if (self.r17) != 0 { 0u32 } else { (0x2u32) };
        let v51 = (((self.r58).wrapping_add((0x1u32))) as u32 & 0x7);
        let v52 = (((self.r59).wrapping_add((0x1u32))) as u32 & 0x7);
        let v53 = ((((self.r58) < (0x7u32))) as u32 & 0x1);
        let v54 = ((((self.r59) < (0x7u32))) as u32 & 0x1);
        let v68 = if (((self.inputs.p_stim >> 8) & 0x1)) != 0 { 0u32 } else { (self.r58) };
        let v74 = if (((self.inputs.p_stim >> 8) & 0x1)) != 0 { (0x1u32) } else { (self.r57) };
        let v75 = if (((self.inputs.p_stim >> 8) & 0x1)) != 0 { (0x1u32) } else { 0u32 };
        let v84 = (((if (self.r59) >= 32 { 0 } else { (self.r60) >> (self.r59) })) as u32 & 0x1);
        let v82 = if (((self.inputs.p_stim >> 8) & 0x1)) != 0 { ((self.inputs.p_stim & 0xff)) } else { (self.r60) };
        let v0 = ((((v23 | (v22 << 1) | (v21 << 2)) != 0)) as u32 & 0x1);
        let v1 = ((((v81 | (v78 << 1)) != 0)) as u32 & 0x1);
        let v2 = ((((v80 | (v79 << 1)) != 0)) as u32 & 0x1);
        let v30 = if (v5) != 0 { (v3) } else { (self.r12) };
        let v43 = if (v5) != 0 { (self.r10) } else { (0x3u32) };
        let v41 = if (v6) != 0 { (self.r10) } else { 0u32 };
        let v48 = (((if (((((v7) << 28) as i32 >> 28) as u32) as i32) < 0 { if ((((v7) << 28) as i32 >> 28) as u32).wrapping_neg() >= 32 { 0 } else { (0x1u32) << ((((v7) << 28) as i32 >> 28) as u32).wrapping_neg() } } else { (if ((((v7) << 28) as i32 >> 28) as u32) >= 32 { 0 } else { (0x1u32) >> ((((v7) << 28) as i32 >> 28) as u32) }) })) as u32 & 0xff);
        let v49 = (((if (((((v7) << 28) as i32 >> 28) as u32) as i32) < 0 { if ((((v7) << 28) as i32 >> 28) as u32).wrapping_neg() >= 32 { 0 } else { (self.r17) << ((((v7) << 28) as i32 >> 28) as u32).wrapping_neg() } } else { (if ((((v7) << 28) as i32 >> 28) as u32) >= 32 { 0 } else { (self.r17) >> ((((v7) << 28) as i32 >> 28) as u32) }) })) as u32 & 0xff);
        let v25 = if (v6) != 0 { 0u32 } else { (v24) };
        let v28 = if (v6) != 0 { (self.r14) } else { (v27) };
        let v34 = if (v6) != 0 { (self.r12) } else { (v33) };
        let v35 = if (v6) != 0 { (v50) } else { (self.r11) };
        let v37 = if (v6) != 0 { (v50) } else { (0x7u32) };
        let v39 = if (v6) != 0 { (v50) } else { (v38) };
        let v46 = if (v6) != 0 { (self.r10) } else { (v45) };
        let v64 = if (v53) != 0 { (self.r59) } else { 0u32 };
        let v65 = if (v53) != 0 { (v51) } else { (self.r58) };
        let v67 = if (v53) != 0 { (v51) } else { 0u32 };
        let v69 = if (v53) != 0 { (self.r57) } else { 0u32 };
        let v73 = if (v53) != 0 { (self.r57) } else { (0x2u32) };
        let v61 = if (v54) != 0 { (v52) } else { (self.r59) };
        let v71 = if (v54) != 0 { (self.r57) } else { (0x3u32) };
        let v76 = if (v81) != 0 { (v75) } else { (self.r55) };
        let v83 = if (v81) != 0 { (v82) } else { (self.r60) };
        let v77 = if (v80) != 0 { 0u32 } else { if (v79) != 0 { (v84) } else { if (v1) != 0 { (0x1u32) } else { 0u32 } } };
        let v31 = if (v6) != 0 { (self.r12) } else { (v30) };
        let v44 = if (v6) != 0 { (self.r10) } else { (v43) };
        let v8 = ((!(v48)) as u32 & 0xff);
        let v26 = if (v21) != 0 { (v25) } else { 0u32 };
        let v29 = if (v21) != 0 { (v28) } else { (self.r14) };
        let v36 = if (v23) != 0 { (v40) } else { if (v22) != 0 { (v39) } else { if (v19) != 0 { (v37) } else { if (v21) != 0 { (v35) } else { (self.r11) } } } };
        let v66 = if (v81) != 0 { (v68) } else { if (v2) != 0 { (v67) } else { if (v78) != 0 { (v65) } else { (self.r58) } } };
        let v62 = if (v53) != 0 { (self.r59) } else { (v61) };
        let v72 = if (v53) != 0 { (self.r57) } else { (v71) };
        let v32 = if (v22) != 0 { (v34) } else { if (v19) != 0 { (v31) } else { (self.r12) } };
        let v42 = if (v23) != 0 { (v47) } else { if (v22) != 0 { (v46) } else { if (v19) != 0 { (v44) } else { if (v21) != 0 { (v41) } else { (self.r10) } } } };
        let v4 = ((((self.r13) & (v8))) as u32 & 0xff);
        let v63 = if (v80) != 0 { (v64) } else { if (v79) != 0 { (v62) } else { (self.r59) } };
        let v70 = if (v81) != 0 { (v74) } else { if (v80) != 0 { (v73) } else { if (v79) != 0 { (v72) } else { if (v78) != 0 { (v69) } else { (self.r57) } } } };
        let v9 = ((((v4) | (v49))) as u32 & 0xff);
        let v18 = if (v6) != 0 { (self.r13) } else { (v9) };
        let v20 = if (v19) != 0 { (v18) } else { if (v0) != 0 { (self.r13) } else { 0u32 } };
        let next_r10 = (v42);
        let next_r11 = (v36);
        let next_r12 = (v32);
        let next_r13 = (v20);
        let next_r14 = (v29);
        let next_r15 = (v26);
        let next_r16 = (self.r56);
        let next_r17 = (self.r16);
        let next_r55 = (v76);
        let next_r56 = (v77);
        let next_r57 = (v70);
        let next_r58 = (v66);
        let next_r59 = (v63);
        let next_r60 = (v83);
        self.r10 = if self.inputs.p_reset_n == 0 { 0 } else { next_r10 };
        self.r11 = if self.inputs.p_reset_n == 0 { 0 } else { next_r11 };
        self.r12 = if self.inputs.p_reset_n == 0 { 0 } else { next_r12 };
        self.r13 = if self.inputs.p_reset_n == 0 { 0 } else { next_r13 };
        self.r14 = if self.inputs.p_reset_n == 0 { 0 } else { next_r14 };
        self.r15 = if self.inputs.p_reset_n == 0 { 0 } else { next_r15 };
        self.r16 = if self.inputs.p_reset_n == 0 { 1 } else { next_r16 };
        self.r17 = if self.inputs.p_reset_n == 0 { 1 } else { next_r17 };
        self.r55 = if self.inputs.p_reset_n == 0 { 0 } else { next_r55 };
        self.r56 = if self.inputs.p_reset_n == 0 { 1 } else { next_r56 };
        self.r57 = if self.inputs.p_reset_n == 0 { 0 } else { next_r57 };
        self.r58 = if self.inputs.p_reset_n == 0 { 0 } else { next_r58 };
        self.r59 = if self.inputs.p_reset_n == 0 { 0 } else { next_r59 };
        self.r60 = if self.inputs.p_reset_n == 0 { 0 } else { next_r60 };
    }
    pub fn finish(&mut self) {
    }
    pub fn eval_comb(&self) -> Outputs {
        Outputs {
            p_pins: (self.r14 | (self.r15 << 8) | (self.r56 << 9) | (self.r55 << 10) | (self.r10 << 11) | (self.r57 << 13)),
        }
    }
    pub fn get_outputs(&self) -> Outputs { self.eval_comb() }
}
