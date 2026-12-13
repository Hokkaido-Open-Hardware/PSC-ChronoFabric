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
    pub p_data: u32,
    pub p_pc: u32,
}

#[derive(Default)]
pub struct Circuit {
    inputs: Inputs,
    r14: u32,
    r15: u32,
    r16: u32,
    r17: u32,
    r18: u32,
    r19: u32,
    r20: u32,
    r21: u32,
    r22: u32,
    r23: u32,
    r24: u32,
    r25: u32,
    r26: u32,
    r27: u32,
    r28: u32,
    r29: u32,
    r30: u32,
    r31: u32,
    r32: u32,
}
impl Circuit {
    pub fn reset(&mut self) { *self = Self::default(); }
    pub fn set_inputs(&mut self, inputs: Inputs) {
        self.inputs = Inputs {
            p_reset_n: inputs.p_reset_n & 0x1,
            p_stim: inputs.p_stim & 0xffffffff,
        };
        if self.inputs.p_reset_n == 0 {
            self.r14 = 0;
            self.r15 = 0;
            self.r16 = 0;
            self.r17 = 0;
            self.r18 = 0;
            self.r19 = 0;
            self.r20 = 0;
            self.r21 = 0;
            self.r22 = 0;
            self.r23 = 0;
            self.r24 = 0;
            self.r25 = 0;
            self.r26 = 0;
            self.r27 = 0;
            self.r28 = 0;
            self.r29 = 0;
            self.r30 = 0;
            self.r31 = 0;
            self.r32 = 0;
        }
    }
    pub fn tick(&mut self) {
        let v2 = ((((((self.inputs.p_stim >> 10) & 0x3f)) == 0)) as u32 & 0x1);
        let v3 = (((self.r15).wrapping_add((0x1u32))) as u32 & 0x7);
        let v4 = (((self.r14).wrapping_add((0x1u32))) as u32 & 0xf);
        let v5 = (((self.r16).wrapping_add((0x1u32))) as u32 & 0x7);
        let v6 = ((((self.r14) == (0x8u32))) as u32 & 0x1);
        let v7 = ((((self.r14) == 0)) as u32 & 0x1);
        let v8 = ((((self.r15) == (0x7u32))) as u32 & 0x1);
        let v9 = ((((self.r16) == (0x7u32))) as u32 & 0x1);
        let v109 = ((!(self.inputs.p_stim)) as u32 & 0xffffffff);
        let v38 = ((((self.r15) == (0x6u32))) as u32 & 0x1);
        let v42 = ((((self.r15) == (0x5u32))) as u32 & 0x1);
        let v46 = ((((self.r15) == (0x4u32))) as u32 & 0x1);
        let v50 = ((((self.r15) == (0x3u32))) as u32 & 0x1);
        let v54 = ((((self.r15) == (0x2u32))) as u32 & 0x1);
        let v58 = ((((self.r15) == (0x1u32))) as u32 & 0x1);
        let v61 = ((((self.r15) == 0)) as u32 & 0x1);
        let v106 = (((self.r14).wrapping_sub((0x1u32))) as u32 & 0xf);
        let v12 = ((((v6) == 0)) as u32 & 0x1);
        let v13 = ((((v7) == 0)) as u32 & 0x1);
        let v66 = if (v8) != 0 { (self.inputs.p_stim) } else { (self.r24) };
        let v108 = if (v8) != 0 { 0u32 } else { (v3) };
        let v107 = if (v9) != 0 { 0u32 } else { (v5) };
        let v34 = if (v8) != 0 { (v109) } else { (self.r32) };
        let v37 = if (v38) != 0 { (v109) } else { (self.r31) };
        let v68 = if (v38) != 0 { (self.inputs.p_stim) } else { (self.r23) };
        let v41 = if (v42) != 0 { (v109) } else { (self.r30) };
        let v72 = if (v42) != 0 { (self.inputs.p_stim) } else { (self.r22) };
        let v45 = if (v46) != 0 { (v109) } else { (self.r29) };
        let v74 = if (v46) != 0 { (self.inputs.p_stim) } else { (self.r21) };
        let v49 = if (v50) != 0 { (v109) } else { (self.r28) };
        let v77 = if (v50) != 0 { (self.inputs.p_stim) } else { (self.r20) };
        let v53 = if (v54) != 0 { (v109) } else { (self.r27) };
        let v80 = if (v54) != 0 { (self.inputs.p_stim) } else { (self.r19) };
        let v57 = if (v58) != 0 { (v109) } else { (self.r26) };
        let v83 = if (v58) != 0 { (self.inputs.p_stim) } else { (self.r18) };
        let v63 = if (v61) != 0 { (v109) } else { (self.r25) };
        let v86 = if (v61) != 0 { (self.inputs.p_stim) } else { (self.r17) };
        let v10 = ((((((self.inputs.p_stim >> 8) & 0x1)) != 0 && (v12) != 0)) as u32 & 0x1);
        let v11 = ((((((self.inputs.p_stim >> 9) & 0x1)) != 0 && (v13) != 0)) as u32 & 0x1);
        let v33 = ((((v11 | (v10 << 1)) == (0x3u32))) as u32 & 0x1);
        let v90 = ((((v11 | (v10 << 1)) == (0x1u32))) as u32 & 0x1);
        let v105 = ((((v11 | (v10 << 1)) == (0x2u32))) as u32 & 0x1);
        let v0 = ((((v90 | (v33 << 1)) != 0)) as u32 & 0x1);
        let v1 = ((((v33 | (v105 << 1)) != 0)) as u32 & 0x1);
        let v94 = if (v105) != 0 { (v4) } else { if (v90) != 0 { (v106) } else { (self.r14) } };
        let v89 = if (v0) != 0 { (v107) } else { (self.r16) };
        let v35 = if (v1) != 0 { (v34) } else { (self.r32) };
        let v39 = if (v1) != 0 { (v37) } else { (self.r31) };
        let v43 = if (v1) != 0 { (v41) } else { (self.r30) };
        let v47 = if (v1) != 0 { (v45) } else { (self.r29) };
        let v51 = if (v1) != 0 { (v49) } else { (self.r28) };
        let v55 = if (v1) != 0 { (v53) } else { (self.r27) };
        let v59 = if (v1) != 0 { (v57) } else { (self.r26) };
        let v62 = if (v1) != 0 { (v63) } else { (self.r25) };
        let v65 = if (v1) != 0 { (v66) } else { (self.r24) };
        let v69 = if (v1) != 0 { (v68) } else { (self.r23) };
        let v71 = if (v1) != 0 { (v72) } else { (self.r22) };
        let v75 = if (v1) != 0 { (v74) } else { (self.r21) };
        let v78 = if (v1) != 0 { (v77) } else { (self.r20) };
        let v81 = if (v1) != 0 { (v80) } else { (self.r19) };
        let v84 = if (v1) != 0 { (v83) } else { (self.r18) };
        let v87 = if (v1) != 0 { (v86) } else { (self.r17) };
        let v92 = if (v1) != 0 { (v108) } else { (self.r15) };
        let v95 = if (v2) != 0 { 0u32 } else { (v94) };
        let v91 = if (v2) != 0 { 0u32 } else { (v89) };
        let v36 = if (v2) != 0 { 0u32 } else { (v35) };
        let v40 = if (v2) != 0 { 0u32 } else { (v39) };
        let v44 = if (v2) != 0 { 0u32 } else { (v43) };
        let v48 = if (v2) != 0 { 0u32 } else { (v47) };
        let v52 = if (v2) != 0 { 0u32 } else { (v51) };
        let v56 = if (v2) != 0 { 0u32 } else { (v55) };
        let v60 = if (v2) != 0 { 0u32 } else { (v59) };
        let v64 = if (v2) != 0 { 0u32 } else { (v62) };
        let v67 = if (v2) != 0 { 0u32 } else { (v65) };
        let v70 = if (v2) != 0 { 0u32 } else { (v69) };
        let v73 = if (v2) != 0 { 0u32 } else { (v71) };
        let v76 = if (v2) != 0 { 0u32 } else { (v75) };
        let v79 = if (v2) != 0 { 0u32 } else { (v78) };
        let v82 = if (v2) != 0 { 0u32 } else { (v81) };
        let v85 = if (v2) != 0 { 0u32 } else { (v84) };
        let v88 = if (v2) != 0 { 0u32 } else { (v87) };
        let v93 = if (v2) != 0 { 0u32 } else { (v92) };
        let next_r14 = (v95);
        let next_r15 = (v93);
        let next_r16 = (v91);
        let next_r17 = (v88);
        let next_r18 = (v85);
        let next_r19 = (v82);
        let next_r20 = (v79);
        let next_r21 = (v76);
        let next_r22 = (v73);
        let next_r23 = (v70);
        let next_r24 = (v67);
        let next_r25 = (v64);
        let next_r26 = (v60);
        let next_r27 = (v56);
        let next_r28 = (v52);
        let next_r29 = (v48);
        let next_r30 = (v44);
        let next_r31 = (v40);
        let next_r32 = (v36);
        self.r14 = if self.inputs.p_reset_n == 0 { 0 } else { next_r14 };
        self.r15 = if self.inputs.p_reset_n == 0 { 0 } else { next_r15 };
        self.r16 = if self.inputs.p_reset_n == 0 { 0 } else { next_r16 };
        self.r17 = if self.inputs.p_reset_n == 0 { 0 } else { next_r17 };
        self.r18 = if self.inputs.p_reset_n == 0 { 0 } else { next_r18 };
        self.r19 = if self.inputs.p_reset_n == 0 { 0 } else { next_r19 };
        self.r20 = if self.inputs.p_reset_n == 0 { 0 } else { next_r20 };
        self.r21 = if self.inputs.p_reset_n == 0 { 0 } else { next_r21 };
        self.r22 = if self.inputs.p_reset_n == 0 { 0 } else { next_r22 };
        self.r23 = if self.inputs.p_reset_n == 0 { 0 } else { next_r23 };
        self.r24 = if self.inputs.p_reset_n == 0 { 0 } else { next_r24 };
        self.r25 = if self.inputs.p_reset_n == 0 { 0 } else { next_r25 };
        self.r26 = if self.inputs.p_reset_n == 0 { 0 } else { next_r26 };
        self.r27 = if self.inputs.p_reset_n == 0 { 0 } else { next_r27 };
        self.r28 = if self.inputs.p_reset_n == 0 { 0 } else { next_r28 };
        self.r29 = if self.inputs.p_reset_n == 0 { 0 } else { next_r29 };
        self.r30 = if self.inputs.p_reset_n == 0 { 0 } else { next_r30 };
        self.r31 = if self.inputs.p_reset_n == 0 { 0 } else { next_r31 };
        self.r32 = if self.inputs.p_reset_n == 0 { 0 } else { next_r32 };
    }
    pub fn finish(&mut self) {
    }
    pub fn eval_comb(&self) -> Outputs {
        let v6 = ((((self.r14) == (0x8u32))) as u32 & 0x1);
        let v7 = ((((self.r14) == 0)) as u32 & 0x1);
        let v9 = ((((self.r16) == (0x7u32))) as u32 & 0x1);
        let v100 = ((((self.r16) == (0x3u32))) as u32 & 0x1);
        let v101 = ((((self.r16) == (0x2u32))) as u32 & 0x1);
        let v102 = ((((self.r16) == (0x1u32))) as u32 & 0x1);
        let v103 = ((((self.r16) == 0)) as u32 & 0x1);
        let v97 = ((((self.r16) == (0x6u32))) as u32 & 0x1);
        let v98 = ((((self.r16) == (0x5u32))) as u32 & 0x1);
        let v99 = ((((self.r16) == (0x4u32))) as u32 & 0x1);
        let v12 = ((((v6) == 0)) as u32 & 0x1);
        let v13 = ((((v7) == 0)) as u32 & 0x1);
        let v96 = if (v103) != 0 { (self.r25) } else { if (v102) != 0 { (self.r26) } else { if (v101) != 0 { (self.r27) } else { if (v100) != 0 { (self.r28) } else { if (v99) != 0 { (self.r29) } else { if (v98) != 0 { (self.r30) } else { if (v97) != 0 { (self.r31) } else { if (v9) != 0 { (self.r32) } else { 0u32 } } } } } } } };
        let v104 = if (v103) != 0 { (self.r17) } else { if (v102) != 0 { (self.r18) } else { if (v101) != 0 { (self.r19) } else { if (v100) != 0 { (self.r20) } else { if (v99) != 0 { (self.r21) } else { if (v98) != 0 { (self.r22) } else { if (v97) != 0 { (self.r23) } else { if (v9) != 0 { (self.r24) } else { 0u32 } } } } } } } };
        let v11 = ((((((self.inputs.p_stim >> 9) & 0x1)) != 0 && (v13) != 0)) as u32 & 0x1);
        Outputs {
            p_pins: (self.r14 | (v11 << 4) | (v13 << 5) | (v12 << 6) | (v7 << 7) | (v6 << 8)),
            p_data: (v104),
            p_pc: (v96),
        }
    }
    pub fn get_outputs(&self) -> Outputs { self.eval_comb() }
}
