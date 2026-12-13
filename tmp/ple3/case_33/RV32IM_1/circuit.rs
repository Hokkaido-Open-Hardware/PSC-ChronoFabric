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
    r33: u32,
    r34: u32,
    r35: u32,
    r36: u32,
    r37: u32,
    r38: u32,
    r39: u32,
    r40: u32,
    r41: u32,
    r42: u32,
    r43: u32,
    r44: u32,
    r45: u32,
    r46: u32,
    r47: u32,
    r48: u32,
    r49: u32,
    r50: u32,
    r51: u32,
    r52: u32,
    r53: u32,
    r54: u32,
    r55: u32,
    r56: u32,
    r57: u32,
    r58: u32,
    r59: u32,
    r60: u32,
    r61: u32,
    r62: u32,
    r63: u32,
    r64: u32,
    r65: u32,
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
        let v0 = ((((self.r65 >> 15) | ((self.r65 & 0x7fff) << 1)).wrapping_add((self.r64))) as u32 & 0xffff);
        let v1 = ((((self.r35 >> 15) | ((self.r35 & 0x7fff) << 1)).wrapping_add((self.r34))) as u32 & 0xffff);
        let v2 = ((((self.r36 >> 15) | ((self.r36 & 0x7fff) << 1)).wrapping_add((self.r35))) as u32 & 0xffff);
        let v3 = ((((self.r37 >> 15) | ((self.r37 & 0x7fff) << 1)).wrapping_add((self.r36))) as u32 & 0xffff);
        let v4 = ((((self.r38 >> 15) | ((self.r38 & 0x7fff) << 1)).wrapping_add((self.r37))) as u32 & 0xffff);
        let v5 = ((((self.r39 >> 15) | ((self.r39 & 0x7fff) << 1)).wrapping_add((self.r38))) as u32 & 0xffff);
        let v6 = ((((self.r40 >> 15) | ((self.r40 & 0x7fff) << 1)).wrapping_add((self.r39))) as u32 & 0xffff);
        let v7 = ((((self.r41 >> 15) | ((self.r41 & 0x7fff) << 1)).wrapping_add((self.r40))) as u32 & 0xffff);
        let v8 = ((((self.r42 >> 15) | ((self.r42 & 0x7fff) << 1)).wrapping_add((self.r41))) as u32 & 0xffff);
        let v9 = ((((self.r43 >> 15) | ((self.r43 & 0x7fff) << 1)).wrapping_add((self.r42))) as u32 & 0xffff);
        let v10 = ((((self.r44 >> 15) | ((self.r44 & 0x7fff) << 1)).wrapping_add((self.r43))) as u32 & 0xffff);
        let v11 = ((((self.r45 >> 15) | ((self.r45 & 0x7fff) << 1)).wrapping_add((self.r44))) as u32 & 0xffff);
        let v12 = ((((self.r46 >> 15) | ((self.r46 & 0x7fff) << 1)).wrapping_add((self.r45))) as u32 & 0xffff);
        let v13 = ((((self.r47 >> 15) | ((self.r47 & 0x7fff) << 1)).wrapping_add((self.r46))) as u32 & 0xffff);
        let v14 = ((((self.r33 >> 15) | ((self.r33 & 0x7fff) << 1)).wrapping_add((self.inputs.p_stimulus))) as u32 & 0xffff);
        let v15 = ((((self.r48 >> 15) | ((self.r48 & 0x7fff) << 1)).wrapping_add((self.r47))) as u32 & 0xffff);
        let v16 = ((((self.r49 >> 15) | ((self.r49 & 0x7fff) << 1)).wrapping_add((self.r48))) as u32 & 0xffff);
        let v17 = ((((self.r50 >> 15) | ((self.r50 & 0x7fff) << 1)).wrapping_add((self.r49))) as u32 & 0xffff);
        let v18 = ((((self.r51 >> 15) | ((self.r51 & 0x7fff) << 1)).wrapping_add((self.r50))) as u32 & 0xffff);
        let v19 = ((((self.r52 >> 15) | ((self.r52 & 0x7fff) << 1)).wrapping_add((self.r51))) as u32 & 0xffff);
        let v20 = ((((self.r53 >> 15) | ((self.r53 & 0x7fff) << 1)).wrapping_add((self.r52))) as u32 & 0xffff);
        let v21 = ((((self.r54 >> 15) | ((self.r54 & 0x7fff) << 1)).wrapping_add((self.r53))) as u32 & 0xffff);
        let v22 = ((((self.r55 >> 15) | ((self.r55 & 0x7fff) << 1)).wrapping_add((self.r54))) as u32 & 0xffff);
        let v23 = ((((self.r56 >> 15) | ((self.r56 & 0x7fff) << 1)).wrapping_add((self.r55))) as u32 & 0xffff);
        let v24 = ((((self.r57 >> 15) | ((self.r57 & 0x7fff) << 1)).wrapping_add((self.r56))) as u32 & 0xffff);
        let v25 = ((((self.r34 >> 15) | ((self.r34 & 0x7fff) << 1)).wrapping_add((self.r33))) as u32 & 0xffff);
        let v26 = ((((self.r58 >> 15) | ((self.r58 & 0x7fff) << 1)).wrapping_add((self.r57))) as u32 & 0xffff);
        let v27 = ((((self.r59 >> 15) | ((self.r59 & 0x7fff) << 1)).wrapping_add((self.r58))) as u32 & 0xffff);
        let v28 = ((((self.r60 >> 15) | ((self.r60 & 0x7fff) << 1)).wrapping_add((self.r59))) as u32 & 0xffff);
        let v29 = ((((self.r61 >> 15) | ((self.r61 & 0x7fff) << 1)).wrapping_add((self.r60))) as u32 & 0xffff);
        let v30 = ((((self.r62 >> 15) | ((self.r62 & 0x7fff) << 1)).wrapping_add((self.r61))) as u32 & 0xffff);
        let v31 = ((((self.r63 >> 15) | ((self.r63 & 0x7fff) << 1)).wrapping_add((self.r62))) as u32 & 0xffff);
        let v32 = ((((self.r64 >> 15) | ((self.r64 & 0x7fff) << 1)).wrapping_add((self.r63))) as u32 & 0xffff);
        let v98 = if (self.inputs.p_rst) != 0 { (0x21u32) } else { (v0) };
        let v68 = if (self.inputs.p_rst) != 0 { (0x3u32) } else { (v1) };
        let v69 = if (self.inputs.p_rst) != 0 { (0x4u32) } else { (v2) };
        let v70 = if (self.inputs.p_rst) != 0 { (0x5u32) } else { (v3) };
        let v71 = if (self.inputs.p_rst) != 0 { (0x6u32) } else { (v4) };
        let v72 = if (self.inputs.p_rst) != 0 { (0x7u32) } else { (v5) };
        let v73 = if (self.inputs.p_rst) != 0 { (0x8u32) } else { (v6) };
        let v74 = if (self.inputs.p_rst) != 0 { (0x9u32) } else { (v7) };
        let v75 = if (self.inputs.p_rst) != 0 { (0xau32) } else { (v8) };
        let v76 = if (self.inputs.p_rst) != 0 { (0xbu32) } else { (v9) };
        let v77 = if (self.inputs.p_rst) != 0 { (0xcu32) } else { (v10) };
        let v78 = if (self.inputs.p_rst) != 0 { (0xdu32) } else { (v11) };
        let v79 = if (self.inputs.p_rst) != 0 { (0xeu32) } else { (v12) };
        let v80 = if (self.inputs.p_rst) != 0 { (0xfu32) } else { (v13) };
        let v66 = if (self.inputs.p_rst) != 0 { (0x1u32) } else { (v14) };
        let v81 = if (self.inputs.p_rst) != 0 { (0x10u32) } else { (v15) };
        let v82 = if (self.inputs.p_rst) != 0 { (0x11u32) } else { (v16) };
        let v83 = if (self.inputs.p_rst) != 0 { (0x12u32) } else { (v17) };
        let v84 = if (self.inputs.p_rst) != 0 { (0x13u32) } else { (v18) };
        let v85 = if (self.inputs.p_rst) != 0 { (0x14u32) } else { (v19) };
        let v86 = if (self.inputs.p_rst) != 0 { (0x15u32) } else { (v20) };
        let v87 = if (self.inputs.p_rst) != 0 { (0x16u32) } else { (v21) };
        let v88 = if (self.inputs.p_rst) != 0 { (0x17u32) } else { (v22) };
        let v89 = if (self.inputs.p_rst) != 0 { (0x18u32) } else { (v23) };
        let v90 = if (self.inputs.p_rst) != 0 { (0x19u32) } else { (v24) };
        let v67 = if (self.inputs.p_rst) != 0 { (0x2u32) } else { (v25) };
        let v91 = if (self.inputs.p_rst) != 0 { (0x1au32) } else { (v26) };
        let v92 = if (self.inputs.p_rst) != 0 { (0x1bu32) } else { (v27) };
        let v93 = if (self.inputs.p_rst) != 0 { (0x1cu32) } else { (v28) };
        let v94 = if (self.inputs.p_rst) != 0 { (0x1du32) } else { (v29) };
        let v95 = if (self.inputs.p_rst) != 0 { (0x1eu32) } else { (v30) };
        let v96 = if (self.inputs.p_rst) != 0 { (0x1fu32) } else { (v31) };
        let v97 = if (self.inputs.p_rst) != 0 { (0x20u32) } else { (v32) };
        let next_r33 = (v66);
        let next_r34 = (v67);
        let next_r35 = (v68);
        let next_r36 = (v69);
        let next_r37 = (v70);
        let next_r38 = (v71);
        let next_r39 = (v72);
        let next_r40 = (v73);
        let next_r41 = (v74);
        let next_r42 = (v75);
        let next_r43 = (v76);
        let next_r44 = (v77);
        let next_r45 = (v78);
        let next_r46 = (v79);
        let next_r47 = (v80);
        let next_r48 = (v81);
        let next_r49 = (v82);
        let next_r50 = (v83);
        let next_r51 = (v84);
        let next_r52 = (v85);
        let next_r53 = (v86);
        let next_r54 = (v87);
        let next_r55 = (v88);
        let next_r56 = (v89);
        let next_r57 = (v90);
        let next_r58 = (v91);
        let next_r59 = (v92);
        let next_r60 = (v93);
        let next_r61 = (v94);
        let next_r62 = (v95);
        let next_r63 = (v96);
        let next_r64 = (v97);
        let next_r65 = (v98);
        self.r33 = next_r33;
        self.r34 = next_r34;
        self.r35 = next_r35;
        self.r36 = next_r36;
        self.r37 = next_r37;
        self.r38 = next_r38;
        self.r39 = next_r39;
        self.r40 = next_r40;
        self.r41 = next_r41;
        self.r42 = next_r42;
        self.r43 = next_r43;
        self.r44 = next_r44;
        self.r45 = next_r45;
        self.r46 = next_r46;
        self.r47 = next_r47;
        self.r48 = next_r48;
        self.r49 = next_r49;
        self.r50 = next_r50;
        self.r51 = next_r51;
        self.r52 = next_r52;
        self.r53 = next_r53;
        self.r54 = next_r54;
        self.r55 = next_r55;
        self.r56 = next_r56;
        self.r57 = next_r57;
        self.r58 = next_r58;
        self.r59 = next_r59;
        self.r60 = next_r60;
        self.r61 = next_r61;
        self.r62 = next_r62;
        self.r63 = next_r63;
        self.r64 = next_r64;
        self.r65 = next_r65;
    }
    pub fn finish(&mut self) {
    }
    pub fn eval_comb(&self) -> Outputs {
        let v115 = ((((self.r33) ^ (self.r34))) as u32 & 0xffff);
        let v126 = ((((v115) ^ (self.r35))) as u32 & 0xffff);
        let v99 = ((((v126) ^ (self.r36))) as u32 & 0xffff);
        let v100 = ((((v99) ^ (self.r37))) as u32 & 0xffff);
        let v101 = ((((v100) ^ (self.r38))) as u32 & 0xffff);
        let v102 = ((((v101) ^ (self.r39))) as u32 & 0xffff);
        let v103 = ((((v102) ^ (self.r40))) as u32 & 0xffff);
        let v104 = ((((v103) ^ (self.r41))) as u32 & 0xffff);
        let v105 = ((((v104) ^ (self.r42))) as u32 & 0xffff);
        let v106 = ((((v105) ^ (self.r43))) as u32 & 0xffff);
        let v107 = ((((v106) ^ (self.r44))) as u32 & 0xffff);
        let v108 = ((((v107) ^ (self.r45))) as u32 & 0xffff);
        let v109 = ((((v108) ^ (self.r46))) as u32 & 0xffff);
        let v110 = ((((v109) ^ (self.r47))) as u32 & 0xffff);
        let v111 = ((((v110) ^ (self.r48))) as u32 & 0xffff);
        let v112 = ((((v111) ^ (self.r49))) as u32 & 0xffff);
        let v113 = ((((v112) ^ (self.r50))) as u32 & 0xffff);
        let v114 = ((((v113) ^ (self.r51))) as u32 & 0xffff);
        let v116 = ((((v114) ^ (self.r52))) as u32 & 0xffff);
        let v117 = ((((v116) ^ (self.r53))) as u32 & 0xffff);
        let v118 = ((((v117) ^ (self.r54))) as u32 & 0xffff);
        let v119 = ((((v118) ^ (self.r55))) as u32 & 0xffff);
        let v120 = ((((v119) ^ (self.r56))) as u32 & 0xffff);
        let v121 = ((((v120) ^ (self.r57))) as u32 & 0xffff);
        let v122 = ((((v121) ^ (self.r58))) as u32 & 0xffff);
        let v123 = ((((v122) ^ (self.r59))) as u32 & 0xffff);
        let v124 = ((((v123) ^ (self.r60))) as u32 & 0xffff);
        let v125 = ((((v124) ^ (self.r61))) as u32 & 0xffff);
        let v127 = ((((v125) ^ (self.r62))) as u32 & 0xffff);
        let v128 = ((((v127) ^ (self.r63))) as u32 & 0xffff);
        let v129 = ((((v128) ^ (self.r64))) as u32 & 0xffff);
        let v130 = ((((v129) ^ (self.r65))) as u32 & 0xffff);
        Outputs {
            p_result: (v130),
        }
    }
    pub fn get_outputs(&self) -> Outputs { self.eval_comb() }
}
