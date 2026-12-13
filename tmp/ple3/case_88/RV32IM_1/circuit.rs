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
    r88: u32,
    r89: u32,
    r90: u32,
    r91: u32,
    r92: u32,
    r93: u32,
    r94: u32,
    r95: u32,
    r96: u32,
    r97: u32,
    r98: u32,
    r99: u32,
    r100: u32,
    r101: u32,
    r102: u32,
    r103: u32,
    r104: u32,
    r105: u32,
    r106: u32,
    r107: u32,
    r108: u32,
    r109: u32,
    r110: u32,
    r111: u32,
    r112: u32,
    r113: u32,
    r114: u32,
    r115: u32,
    r116: u32,
    r117: u32,
    r118: u32,
    r119: u32,
    r120: u32,
    r121: u32,
    r122: u32,
    r123: u32,
    r124: u32,
    r125: u32,
    r126: u32,
    r127: u32,
    r128: u32,
    r129: u32,
    r130: u32,
    r131: u32,
    r132: u32,
    r133: u32,
    r134: u32,
    r135: u32,
    r136: u32,
    r137: u32,
    r138: u32,
    r139: u32,
    r140: u32,
    r141: u32,
    r142: u32,
    r143: u32,
    r144: u32,
    r145: u32,
    r146: u32,
    r147: u32,
    r148: u32,
    r149: u32,
    r150: u32,
    r151: u32,
    r152: u32,
    r153: u32,
    r154: u32,
    r155: u32,
    r156: u32,
    r157: u32,
    r158: u32,
    r159: u32,
    r160: u32,
    r161: u32,
    r162: u32,
    r163: u32,
    r164: u32,
    r165: u32,
    r166: u32,
    r167: u32,
    r168: u32,
    r169: u32,
    r170: u32,
    r171: u32,
    r172: u32,
    r173: u32,
    r174: u32,
    r175: u32,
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
        let v0 = ((((self.r120 >> 15) | ((self.r120 & 0x7fff) << 1)).wrapping_add((self.r119))) as u32 & 0xffff);
        let v1 = ((((self.r121 >> 15) | ((self.r121 & 0x7fff) << 1)).wrapping_add((self.r120))) as u32 & 0xffff);
        let v2 = ((((self.r122 >> 15) | ((self.r122 & 0x7fff) << 1)).wrapping_add((self.r121))) as u32 & 0xffff);
        let v3 = ((((self.r90 >> 15) | ((self.r90 & 0x7fff) << 1)).wrapping_add((self.r89))) as u32 & 0xffff);
        let v4 = ((((self.r123 >> 15) | ((self.r123 & 0x7fff) << 1)).wrapping_add((self.r122))) as u32 & 0xffff);
        let v5 = ((((self.r124 >> 15) | ((self.r124 & 0x7fff) << 1)).wrapping_add((self.r123))) as u32 & 0xffff);
        let v6 = ((((self.r125 >> 15) | ((self.r125 & 0x7fff) << 1)).wrapping_add((self.r124))) as u32 & 0xffff);
        let v7 = ((((self.r126 >> 15) | ((self.r126 & 0x7fff) << 1)).wrapping_add((self.r125))) as u32 & 0xffff);
        let v8 = ((((self.r127 >> 15) | ((self.r127 & 0x7fff) << 1)).wrapping_add((self.r126))) as u32 & 0xffff);
        let v9 = ((((self.r128 >> 15) | ((self.r128 & 0x7fff) << 1)).wrapping_add((self.r127))) as u32 & 0xffff);
        let v10 = ((((self.r129 >> 15) | ((self.r129 & 0x7fff) << 1)).wrapping_add((self.r128))) as u32 & 0xffff);
        let v11 = ((((self.r130 >> 15) | ((self.r130 & 0x7fff) << 1)).wrapping_add((self.r129))) as u32 & 0xffff);
        let v12 = ((((self.r131 >> 15) | ((self.r131 & 0x7fff) << 1)).wrapping_add((self.r130))) as u32 & 0xffff);
        let v13 = ((((self.r132 >> 15) | ((self.r132 & 0x7fff) << 1)).wrapping_add((self.r131))) as u32 & 0xffff);
        let v14 = ((((self.r91 >> 15) | ((self.r91 & 0x7fff) << 1)).wrapping_add((self.r90))) as u32 & 0xffff);
        let v15 = ((((self.r133 >> 15) | ((self.r133 & 0x7fff) << 1)).wrapping_add((self.r132))) as u32 & 0xffff);
        let v16 = ((((self.r134 >> 15) | ((self.r134 & 0x7fff) << 1)).wrapping_add((self.r133))) as u32 & 0xffff);
        let v17 = ((((self.r135 >> 15) | ((self.r135 & 0x7fff) << 1)).wrapping_add((self.r134))) as u32 & 0xffff);
        let v18 = ((((self.r136 >> 15) | ((self.r136 & 0x7fff) << 1)).wrapping_add((self.r135))) as u32 & 0xffff);
        let v19 = ((((self.r137 >> 15) | ((self.r137 & 0x7fff) << 1)).wrapping_add((self.r136))) as u32 & 0xffff);
        let v20 = ((((self.r138 >> 15) | ((self.r138 & 0x7fff) << 1)).wrapping_add((self.r137))) as u32 & 0xffff);
        let v21 = ((((self.r139 >> 15) | ((self.r139 & 0x7fff) << 1)).wrapping_add((self.r138))) as u32 & 0xffff);
        let v22 = ((((self.r140 >> 15) | ((self.r140 & 0x7fff) << 1)).wrapping_add((self.r139))) as u32 & 0xffff);
        let v23 = ((((self.r141 >> 15) | ((self.r141 & 0x7fff) << 1)).wrapping_add((self.r140))) as u32 & 0xffff);
        let v24 = ((((self.r142 >> 15) | ((self.r142 & 0x7fff) << 1)).wrapping_add((self.r141))) as u32 & 0xffff);
        let v25 = ((((self.r92 >> 15) | ((self.r92 & 0x7fff) << 1)).wrapping_add((self.r91))) as u32 & 0xffff);
        let v26 = ((((self.r143 >> 15) | ((self.r143 & 0x7fff) << 1)).wrapping_add((self.r142))) as u32 & 0xffff);
        let v27 = ((((self.r144 >> 15) | ((self.r144 & 0x7fff) << 1)).wrapping_add((self.r143))) as u32 & 0xffff);
        let v28 = ((((self.r145 >> 15) | ((self.r145 & 0x7fff) << 1)).wrapping_add((self.r144))) as u32 & 0xffff);
        let v29 = ((((self.r146 >> 15) | ((self.r146 & 0x7fff) << 1)).wrapping_add((self.r145))) as u32 & 0xffff);
        let v30 = ((((self.r147 >> 15) | ((self.r147 & 0x7fff) << 1)).wrapping_add((self.r146))) as u32 & 0xffff);
        let v31 = ((((self.r148 >> 15) | ((self.r148 & 0x7fff) << 1)).wrapping_add((self.r147))) as u32 & 0xffff);
        let v32 = ((((self.r149 >> 15) | ((self.r149 & 0x7fff) << 1)).wrapping_add((self.r148))) as u32 & 0xffff);
        let v33 = ((((self.r150 >> 15) | ((self.r150 & 0x7fff) << 1)).wrapping_add((self.r149))) as u32 & 0xffff);
        let v34 = ((((self.r151 >> 15) | ((self.r151 & 0x7fff) << 1)).wrapping_add((self.r150))) as u32 & 0xffff);
        let v35 = ((((self.r152 >> 15) | ((self.r152 & 0x7fff) << 1)).wrapping_add((self.r151))) as u32 & 0xffff);
        let v36 = ((((self.r93 >> 15) | ((self.r93 & 0x7fff) << 1)).wrapping_add((self.r92))) as u32 & 0xffff);
        let v37 = ((((self.r153 >> 15) | ((self.r153 & 0x7fff) << 1)).wrapping_add((self.r152))) as u32 & 0xffff);
        let v38 = ((((self.r154 >> 15) | ((self.r154 & 0x7fff) << 1)).wrapping_add((self.r153))) as u32 & 0xffff);
        let v39 = ((((self.r155 >> 15) | ((self.r155 & 0x7fff) << 1)).wrapping_add((self.r154))) as u32 & 0xffff);
        let v40 = ((((self.r156 >> 15) | ((self.r156 & 0x7fff) << 1)).wrapping_add((self.r155))) as u32 & 0xffff);
        let v41 = ((((self.r157 >> 15) | ((self.r157 & 0x7fff) << 1)).wrapping_add((self.r156))) as u32 & 0xffff);
        let v42 = ((((self.r158 >> 15) | ((self.r158 & 0x7fff) << 1)).wrapping_add((self.r157))) as u32 & 0xffff);
        let v43 = ((((self.r159 >> 15) | ((self.r159 & 0x7fff) << 1)).wrapping_add((self.r158))) as u32 & 0xffff);
        let v44 = ((((self.r160 >> 15) | ((self.r160 & 0x7fff) << 1)).wrapping_add((self.r159))) as u32 & 0xffff);
        let v45 = ((((self.r161 >> 15) | ((self.r161 & 0x7fff) << 1)).wrapping_add((self.r160))) as u32 & 0xffff);
        let v46 = ((((self.r162 >> 15) | ((self.r162 & 0x7fff) << 1)).wrapping_add((self.r161))) as u32 & 0xffff);
        let v47 = ((((self.r94 >> 15) | ((self.r94 & 0x7fff) << 1)).wrapping_add((self.r93))) as u32 & 0xffff);
        let v48 = ((((self.r163 >> 15) | ((self.r163 & 0x7fff) << 1)).wrapping_add((self.r162))) as u32 & 0xffff);
        let v49 = ((((self.r164 >> 15) | ((self.r164 & 0x7fff) << 1)).wrapping_add((self.r163))) as u32 & 0xffff);
        let v50 = ((((self.r165 >> 15) | ((self.r165 & 0x7fff) << 1)).wrapping_add((self.r164))) as u32 & 0xffff);
        let v51 = ((((self.r166 >> 15) | ((self.r166 & 0x7fff) << 1)).wrapping_add((self.r165))) as u32 & 0xffff);
        let v52 = ((((self.r167 >> 15) | ((self.r167 & 0x7fff) << 1)).wrapping_add((self.r166))) as u32 & 0xffff);
        let v53 = ((((self.r168 >> 15) | ((self.r168 & 0x7fff) << 1)).wrapping_add((self.r167))) as u32 & 0xffff);
        let v54 = ((((self.r169 >> 15) | ((self.r169 & 0x7fff) << 1)).wrapping_add((self.r168))) as u32 & 0xffff);
        let v55 = ((((self.r170 >> 15) | ((self.r170 & 0x7fff) << 1)).wrapping_add((self.r169))) as u32 & 0xffff);
        let v56 = ((((self.r171 >> 15) | ((self.r171 & 0x7fff) << 1)).wrapping_add((self.r170))) as u32 & 0xffff);
        let v57 = ((((self.r172 >> 15) | ((self.r172 & 0x7fff) << 1)).wrapping_add((self.r171))) as u32 & 0xffff);
        let v58 = ((((self.r95 >> 15) | ((self.r95 & 0x7fff) << 1)).wrapping_add((self.r94))) as u32 & 0xffff);
        let v59 = ((((self.r173 >> 15) | ((self.r173 & 0x7fff) << 1)).wrapping_add((self.r172))) as u32 & 0xffff);
        let v60 = ((((self.r174 >> 15) | ((self.r174 & 0x7fff) << 1)).wrapping_add((self.r173))) as u32 & 0xffff);
        let v61 = ((((self.r175 >> 15) | ((self.r175 & 0x7fff) << 1)).wrapping_add((self.r174))) as u32 & 0xffff);
        let v62 = ((((self.r96 >> 15) | ((self.r96 & 0x7fff) << 1)).wrapping_add((self.r95))) as u32 & 0xffff);
        let v63 = ((((self.r97 >> 15) | ((self.r97 & 0x7fff) << 1)).wrapping_add((self.r96))) as u32 & 0xffff);
        let v64 = ((((self.r98 >> 15) | ((self.r98 & 0x7fff) << 1)).wrapping_add((self.r97))) as u32 & 0xffff);
        let v65 = ((((self.r99 >> 15) | ((self.r99 & 0x7fff) << 1)).wrapping_add((self.r98))) as u32 & 0xffff);
        let v66 = ((((self.r100 >> 15) | ((self.r100 & 0x7fff) << 1)).wrapping_add((self.r99))) as u32 & 0xffff);
        let v67 = ((((self.r101 >> 15) | ((self.r101 & 0x7fff) << 1)).wrapping_add((self.r100))) as u32 & 0xffff);
        let v68 = ((((self.r102 >> 15) | ((self.r102 & 0x7fff) << 1)).wrapping_add((self.r101))) as u32 & 0xffff);
        let v69 = ((((self.r88 >> 15) | ((self.r88 & 0x7fff) << 1)).wrapping_add((self.inputs.p_stimulus))) as u32 & 0xffff);
        let v70 = ((((self.r103 >> 15) | ((self.r103 & 0x7fff) << 1)).wrapping_add((self.r102))) as u32 & 0xffff);
        let v71 = ((((self.r104 >> 15) | ((self.r104 & 0x7fff) << 1)).wrapping_add((self.r103))) as u32 & 0xffff);
        let v72 = ((((self.r105 >> 15) | ((self.r105 & 0x7fff) << 1)).wrapping_add((self.r104))) as u32 & 0xffff);
        let v73 = ((((self.r106 >> 15) | ((self.r106 & 0x7fff) << 1)).wrapping_add((self.r105))) as u32 & 0xffff);
        let v74 = ((((self.r107 >> 15) | ((self.r107 & 0x7fff) << 1)).wrapping_add((self.r106))) as u32 & 0xffff);
        let v75 = ((((self.r108 >> 15) | ((self.r108 & 0x7fff) << 1)).wrapping_add((self.r107))) as u32 & 0xffff);
        let v76 = ((((self.r109 >> 15) | ((self.r109 & 0x7fff) << 1)).wrapping_add((self.r108))) as u32 & 0xffff);
        let v77 = ((((self.r110 >> 15) | ((self.r110 & 0x7fff) << 1)).wrapping_add((self.r109))) as u32 & 0xffff);
        let v78 = ((((self.r111 >> 15) | ((self.r111 & 0x7fff) << 1)).wrapping_add((self.r110))) as u32 & 0xffff);
        let v79 = ((((self.r112 >> 15) | ((self.r112 & 0x7fff) << 1)).wrapping_add((self.r111))) as u32 & 0xffff);
        let v80 = ((((self.r89 >> 15) | ((self.r89 & 0x7fff) << 1)).wrapping_add((self.r88))) as u32 & 0xffff);
        let v81 = ((((self.r113 >> 15) | ((self.r113 & 0x7fff) << 1)).wrapping_add((self.r112))) as u32 & 0xffff);
        let v82 = ((((self.r114 >> 15) | ((self.r114 & 0x7fff) << 1)).wrapping_add((self.r113))) as u32 & 0xffff);
        let v83 = ((((self.r115 >> 15) | ((self.r115 & 0x7fff) << 1)).wrapping_add((self.r114))) as u32 & 0xffff);
        let v84 = ((((self.r116 >> 15) | ((self.r116 & 0x7fff) << 1)).wrapping_add((self.r115))) as u32 & 0xffff);
        let v85 = ((((self.r117 >> 15) | ((self.r117 & 0x7fff) << 1)).wrapping_add((self.r116))) as u32 & 0xffff);
        let v86 = ((((self.r118 >> 15) | ((self.r118 & 0x7fff) << 1)).wrapping_add((self.r117))) as u32 & 0xffff);
        let v87 = ((((self.r119 >> 15) | ((self.r119 & 0x7fff) << 1)).wrapping_add((self.r118))) as u32 & 0xffff);
        let v208 = if (self.inputs.p_rst) != 0 { (0x21u32) } else { (v0) };
        let v209 = if (self.inputs.p_rst) != 0 { (0x22u32) } else { (v1) };
        let v210 = if (self.inputs.p_rst) != 0 { (0x23u32) } else { (v2) };
        let v178 = if (self.inputs.p_rst) != 0 { (0x3u32) } else { (v3) };
        let v211 = if (self.inputs.p_rst) != 0 { (0x24u32) } else { (v4) };
        let v212 = if (self.inputs.p_rst) != 0 { (0x25u32) } else { (v5) };
        let v213 = if (self.inputs.p_rst) != 0 { (0x26u32) } else { (v6) };
        let v214 = if (self.inputs.p_rst) != 0 { (0x27u32) } else { (v7) };
        let v215 = if (self.inputs.p_rst) != 0 { (0x28u32) } else { (v8) };
        let v216 = if (self.inputs.p_rst) != 0 { (0x29u32) } else { (v9) };
        let v217 = if (self.inputs.p_rst) != 0 { (0x2au32) } else { (v10) };
        let v218 = if (self.inputs.p_rst) != 0 { (0x2bu32) } else { (v11) };
        let v219 = if (self.inputs.p_rst) != 0 { (0x2cu32) } else { (v12) };
        let v220 = if (self.inputs.p_rst) != 0 { (0x2du32) } else { (v13) };
        let v179 = if (self.inputs.p_rst) != 0 { (0x4u32) } else { (v14) };
        let v221 = if (self.inputs.p_rst) != 0 { (0x2eu32) } else { (v15) };
        let v222 = if (self.inputs.p_rst) != 0 { (0x2fu32) } else { (v16) };
        let v223 = if (self.inputs.p_rst) != 0 { (0x30u32) } else { (v17) };
        let v224 = if (self.inputs.p_rst) != 0 { (0x31u32) } else { (v18) };
        let v225 = if (self.inputs.p_rst) != 0 { (0x32u32) } else { (v19) };
        let v226 = if (self.inputs.p_rst) != 0 { (0x33u32) } else { (v20) };
        let v227 = if (self.inputs.p_rst) != 0 { (0x34u32) } else { (v21) };
        let v228 = if (self.inputs.p_rst) != 0 { (0x35u32) } else { (v22) };
        let v229 = if (self.inputs.p_rst) != 0 { (0x36u32) } else { (v23) };
        let v230 = if (self.inputs.p_rst) != 0 { (0x37u32) } else { (v24) };
        let v180 = if (self.inputs.p_rst) != 0 { (0x5u32) } else { (v25) };
        let v231 = if (self.inputs.p_rst) != 0 { (0x38u32) } else { (v26) };
        let v232 = if (self.inputs.p_rst) != 0 { (0x39u32) } else { (v27) };
        let v233 = if (self.inputs.p_rst) != 0 { (0x3au32) } else { (v28) };
        let v234 = if (self.inputs.p_rst) != 0 { (0x3bu32) } else { (v29) };
        let v235 = if (self.inputs.p_rst) != 0 { (0x3cu32) } else { (v30) };
        let v236 = if (self.inputs.p_rst) != 0 { (0x3du32) } else { (v31) };
        let v237 = if (self.inputs.p_rst) != 0 { (0x3eu32) } else { (v32) };
        let v238 = if (self.inputs.p_rst) != 0 { (0x3fu32) } else { (v33) };
        let v239 = if (self.inputs.p_rst) != 0 { (0x40u32) } else { (v34) };
        let v240 = if (self.inputs.p_rst) != 0 { (0x41u32) } else { (v35) };
        let v181 = if (self.inputs.p_rst) != 0 { (0x6u32) } else { (v36) };
        let v241 = if (self.inputs.p_rst) != 0 { (0x42u32) } else { (v37) };
        let v242 = if (self.inputs.p_rst) != 0 { (0x43u32) } else { (v38) };
        let v243 = if (self.inputs.p_rst) != 0 { (0x44u32) } else { (v39) };
        let v244 = if (self.inputs.p_rst) != 0 { (0x45u32) } else { (v40) };
        let v245 = if (self.inputs.p_rst) != 0 { (0x46u32) } else { (v41) };
        let v246 = if (self.inputs.p_rst) != 0 { (0x47u32) } else { (v42) };
        let v247 = if (self.inputs.p_rst) != 0 { (0x48u32) } else { (v43) };
        let v248 = if (self.inputs.p_rst) != 0 { (0x49u32) } else { (v44) };
        let v249 = if (self.inputs.p_rst) != 0 { (0x4au32) } else { (v45) };
        let v250 = if (self.inputs.p_rst) != 0 { (0x4bu32) } else { (v46) };
        let v182 = if (self.inputs.p_rst) != 0 { (0x7u32) } else { (v47) };
        let v251 = if (self.inputs.p_rst) != 0 { (0x4cu32) } else { (v48) };
        let v252 = if (self.inputs.p_rst) != 0 { (0x4du32) } else { (v49) };
        let v253 = if (self.inputs.p_rst) != 0 { (0x4eu32) } else { (v50) };
        let v254 = if (self.inputs.p_rst) != 0 { (0x4fu32) } else { (v51) };
        let v255 = if (self.inputs.p_rst) != 0 { (0x50u32) } else { (v52) };
        let v256 = if (self.inputs.p_rst) != 0 { (0x51u32) } else { (v53) };
        let v257 = if (self.inputs.p_rst) != 0 { (0x52u32) } else { (v54) };
        let v258 = if (self.inputs.p_rst) != 0 { (0x53u32) } else { (v55) };
        let v259 = if (self.inputs.p_rst) != 0 { (0x54u32) } else { (v56) };
        let v260 = if (self.inputs.p_rst) != 0 { (0x55u32) } else { (v57) };
        let v183 = if (self.inputs.p_rst) != 0 { (0x8u32) } else { (v58) };
        let v261 = if (self.inputs.p_rst) != 0 { (0x56u32) } else { (v59) };
        let v262 = if (self.inputs.p_rst) != 0 { (0x57u32) } else { (v60) };
        let v263 = if (self.inputs.p_rst) != 0 { (0x58u32) } else { (v61) };
        let v184 = if (self.inputs.p_rst) != 0 { (0x9u32) } else { (v62) };
        let v185 = if (self.inputs.p_rst) != 0 { (0xau32) } else { (v63) };
        let v186 = if (self.inputs.p_rst) != 0 { (0xbu32) } else { (v64) };
        let v187 = if (self.inputs.p_rst) != 0 { (0xcu32) } else { (v65) };
        let v188 = if (self.inputs.p_rst) != 0 { (0xdu32) } else { (v66) };
        let v189 = if (self.inputs.p_rst) != 0 { (0xeu32) } else { (v67) };
        let v190 = if (self.inputs.p_rst) != 0 { (0xfu32) } else { (v68) };
        let v176 = if (self.inputs.p_rst) != 0 { (0x1u32) } else { (v69) };
        let v191 = if (self.inputs.p_rst) != 0 { (0x10u32) } else { (v70) };
        let v192 = if (self.inputs.p_rst) != 0 { (0x11u32) } else { (v71) };
        let v193 = if (self.inputs.p_rst) != 0 { (0x12u32) } else { (v72) };
        let v194 = if (self.inputs.p_rst) != 0 { (0x13u32) } else { (v73) };
        let v195 = if (self.inputs.p_rst) != 0 { (0x14u32) } else { (v74) };
        let v196 = if (self.inputs.p_rst) != 0 { (0x15u32) } else { (v75) };
        let v197 = if (self.inputs.p_rst) != 0 { (0x16u32) } else { (v76) };
        let v198 = if (self.inputs.p_rst) != 0 { (0x17u32) } else { (v77) };
        let v199 = if (self.inputs.p_rst) != 0 { (0x18u32) } else { (v78) };
        let v200 = if (self.inputs.p_rst) != 0 { (0x19u32) } else { (v79) };
        let v177 = if (self.inputs.p_rst) != 0 { (0x2u32) } else { (v80) };
        let v201 = if (self.inputs.p_rst) != 0 { (0x1au32) } else { (v81) };
        let v202 = if (self.inputs.p_rst) != 0 { (0x1bu32) } else { (v82) };
        let v203 = if (self.inputs.p_rst) != 0 { (0x1cu32) } else { (v83) };
        let v204 = if (self.inputs.p_rst) != 0 { (0x1du32) } else { (v84) };
        let v205 = if (self.inputs.p_rst) != 0 { (0x1eu32) } else { (v85) };
        let v206 = if (self.inputs.p_rst) != 0 { (0x1fu32) } else { (v86) };
        let v207 = if (self.inputs.p_rst) != 0 { (0x20u32) } else { (v87) };
        let next_r88 = (v176);
        let next_r89 = (v177);
        let next_r90 = (v178);
        let next_r91 = (v179);
        let next_r92 = (v180);
        let next_r93 = (v181);
        let next_r94 = (v182);
        let next_r95 = (v183);
        let next_r96 = (v184);
        let next_r97 = (v185);
        let next_r98 = (v186);
        let next_r99 = (v187);
        let next_r100 = (v188);
        let next_r101 = (v189);
        let next_r102 = (v190);
        let next_r103 = (v191);
        let next_r104 = (v192);
        let next_r105 = (v193);
        let next_r106 = (v194);
        let next_r107 = (v195);
        let next_r108 = (v196);
        let next_r109 = (v197);
        let next_r110 = (v198);
        let next_r111 = (v199);
        let next_r112 = (v200);
        let next_r113 = (v201);
        let next_r114 = (v202);
        let next_r115 = (v203);
        let next_r116 = (v204);
        let next_r117 = (v205);
        let next_r118 = (v206);
        let next_r119 = (v207);
        let next_r120 = (v208);
        let next_r121 = (v209);
        let next_r122 = (v210);
        let next_r123 = (v211);
        let next_r124 = (v212);
        let next_r125 = (v213);
        let next_r126 = (v214);
        let next_r127 = (v215);
        let next_r128 = (v216);
        let next_r129 = (v217);
        let next_r130 = (v218);
        let next_r131 = (v219);
        let next_r132 = (v220);
        let next_r133 = (v221);
        let next_r134 = (v222);
        let next_r135 = (v223);
        let next_r136 = (v224);
        let next_r137 = (v225);
        let next_r138 = (v226);
        let next_r139 = (v227);
        let next_r140 = (v228);
        let next_r141 = (v229);
        let next_r142 = (v230);
        let next_r143 = (v231);
        let next_r144 = (v232);
        let next_r145 = (v233);
        let next_r146 = (v234);
        let next_r147 = (v235);
        let next_r148 = (v236);
        let next_r149 = (v237);
        let next_r150 = (v238);
        let next_r151 = (v239);
        let next_r152 = (v240);
        let next_r153 = (v241);
        let next_r154 = (v242);
        let next_r155 = (v243);
        let next_r156 = (v244);
        let next_r157 = (v245);
        let next_r158 = (v246);
        let next_r159 = (v247);
        let next_r160 = (v248);
        let next_r161 = (v249);
        let next_r162 = (v250);
        let next_r163 = (v251);
        let next_r164 = (v252);
        let next_r165 = (v253);
        let next_r166 = (v254);
        let next_r167 = (v255);
        let next_r168 = (v256);
        let next_r169 = (v257);
        let next_r170 = (v258);
        let next_r171 = (v259);
        let next_r172 = (v260);
        let next_r173 = (v261);
        let next_r174 = (v262);
        let next_r175 = (v263);
        self.r88 = next_r88;
        self.r89 = next_r89;
        self.r90 = next_r90;
        self.r91 = next_r91;
        self.r92 = next_r92;
        self.r93 = next_r93;
        self.r94 = next_r94;
        self.r95 = next_r95;
        self.r96 = next_r96;
        self.r97 = next_r97;
        self.r98 = next_r98;
        self.r99 = next_r99;
        self.r100 = next_r100;
        self.r101 = next_r101;
        self.r102 = next_r102;
        self.r103 = next_r103;
        self.r104 = next_r104;
        self.r105 = next_r105;
        self.r106 = next_r106;
        self.r107 = next_r107;
        self.r108 = next_r108;
        self.r109 = next_r109;
        self.r110 = next_r110;
        self.r111 = next_r111;
        self.r112 = next_r112;
        self.r113 = next_r113;
        self.r114 = next_r114;
        self.r115 = next_r115;
        self.r116 = next_r116;
        self.r117 = next_r117;
        self.r118 = next_r118;
        self.r119 = next_r119;
        self.r120 = next_r120;
        self.r121 = next_r121;
        self.r122 = next_r122;
        self.r123 = next_r123;
        self.r124 = next_r124;
        self.r125 = next_r125;
        self.r126 = next_r126;
        self.r127 = next_r127;
        self.r128 = next_r128;
        self.r129 = next_r129;
        self.r130 = next_r130;
        self.r131 = next_r131;
        self.r132 = next_r132;
        self.r133 = next_r133;
        self.r134 = next_r134;
        self.r135 = next_r135;
        self.r136 = next_r136;
        self.r137 = next_r137;
        self.r138 = next_r138;
        self.r139 = next_r139;
        self.r140 = next_r140;
        self.r141 = next_r141;
        self.r142 = next_r142;
        self.r143 = next_r143;
        self.r144 = next_r144;
        self.r145 = next_r145;
        self.r146 = next_r146;
        self.r147 = next_r147;
        self.r148 = next_r148;
        self.r149 = next_r149;
        self.r150 = next_r150;
        self.r151 = next_r151;
        self.r152 = next_r152;
        self.r153 = next_r153;
        self.r154 = next_r154;
        self.r155 = next_r155;
        self.r156 = next_r156;
        self.r157 = next_r157;
        self.r158 = next_r158;
        self.r159 = next_r159;
        self.r160 = next_r160;
        self.r161 = next_r161;
        self.r162 = next_r162;
        self.r163 = next_r163;
        self.r164 = next_r164;
        self.r165 = next_r165;
        self.r166 = next_r166;
        self.r167 = next_r167;
        self.r168 = next_r168;
        self.r169 = next_r169;
        self.r170 = next_r170;
        self.r171 = next_r171;
        self.r172 = next_r172;
        self.r173 = next_r173;
        self.r174 = next_r174;
        self.r175 = next_r175;
    }
    pub fn finish(&mut self) {
    }
    pub fn eval_comb(&self) -> Outputs {
        let v335 = ((((self.r88) ^ (self.r89))) as u32 & 0xffff);
        let v346 = ((((v335) ^ (self.r90))) as u32 & 0xffff);
        let v270 = ((((v346) ^ (self.r91))) as u32 & 0xffff);
        let v281 = ((((v270) ^ (self.r92))) as u32 & 0xffff);
        let v292 = ((((v281) ^ (self.r93))) as u32 & 0xffff);
        let v303 = ((((v292) ^ (self.r94))) as u32 & 0xffff);
        let v314 = ((((v303) ^ (self.r95))) as u32 & 0xffff);
        let v324 = ((((v314) ^ (self.r96))) as u32 & 0xffff);
        let v325 = ((((v324) ^ (self.r97))) as u32 & 0xffff);
        let v326 = ((((v325) ^ (self.r98))) as u32 & 0xffff);
        let v327 = ((((v326) ^ (self.r99))) as u32 & 0xffff);
        let v328 = ((((v327) ^ (self.r100))) as u32 & 0xffff);
        let v329 = ((((v328) ^ (self.r101))) as u32 & 0xffff);
        let v330 = ((((v329) ^ (self.r102))) as u32 & 0xffff);
        let v331 = ((((v330) ^ (self.r103))) as u32 & 0xffff);
        let v332 = ((((v331) ^ (self.r104))) as u32 & 0xffff);
        let v333 = ((((v332) ^ (self.r105))) as u32 & 0xffff);
        let v334 = ((((v333) ^ (self.r106))) as u32 & 0xffff);
        let v336 = ((((v334) ^ (self.r107))) as u32 & 0xffff);
        let v337 = ((((v336) ^ (self.r108))) as u32 & 0xffff);
        let v338 = ((((v337) ^ (self.r109))) as u32 & 0xffff);
        let v339 = ((((v338) ^ (self.r110))) as u32 & 0xffff);
        let v340 = ((((v339) ^ (self.r111))) as u32 & 0xffff);
        let v341 = ((((v340) ^ (self.r112))) as u32 & 0xffff);
        let v342 = ((((v341) ^ (self.r113))) as u32 & 0xffff);
        let v343 = ((((v342) ^ (self.r114))) as u32 & 0xffff);
        let v344 = ((((v343) ^ (self.r115))) as u32 & 0xffff);
        let v345 = ((((v344) ^ (self.r116))) as u32 & 0xffff);
        let v347 = ((((v345) ^ (self.r117))) as u32 & 0xffff);
        let v348 = ((((v347) ^ (self.r118))) as u32 & 0xffff);
        let v349 = ((((v348) ^ (self.r119))) as u32 & 0xffff);
        let v350 = ((((v349) ^ (self.r120))) as u32 & 0xffff);
        let v264 = ((((v350) ^ (self.r121))) as u32 & 0xffff);
        let v265 = ((((v264) ^ (self.r122))) as u32 & 0xffff);
        let v266 = ((((v265) ^ (self.r123))) as u32 & 0xffff);
        let v267 = ((((v266) ^ (self.r124))) as u32 & 0xffff);
        let v268 = ((((v267) ^ (self.r125))) as u32 & 0xffff);
        let v269 = ((((v268) ^ (self.r126))) as u32 & 0xffff);
        let v271 = ((((v269) ^ (self.r127))) as u32 & 0xffff);
        let v272 = ((((v271) ^ (self.r128))) as u32 & 0xffff);
        let v273 = ((((v272) ^ (self.r129))) as u32 & 0xffff);
        let v274 = ((((v273) ^ (self.r130))) as u32 & 0xffff);
        let v275 = ((((v274) ^ (self.r131))) as u32 & 0xffff);
        let v276 = ((((v275) ^ (self.r132))) as u32 & 0xffff);
        let v277 = ((((v276) ^ (self.r133))) as u32 & 0xffff);
        let v278 = ((((v277) ^ (self.r134))) as u32 & 0xffff);
        let v279 = ((((v278) ^ (self.r135))) as u32 & 0xffff);
        let v280 = ((((v279) ^ (self.r136))) as u32 & 0xffff);
        let v282 = ((((v280) ^ (self.r137))) as u32 & 0xffff);
        let v283 = ((((v282) ^ (self.r138))) as u32 & 0xffff);
        let v284 = ((((v283) ^ (self.r139))) as u32 & 0xffff);
        let v285 = ((((v284) ^ (self.r140))) as u32 & 0xffff);
        let v286 = ((((v285) ^ (self.r141))) as u32 & 0xffff);
        let v287 = ((((v286) ^ (self.r142))) as u32 & 0xffff);
        let v288 = ((((v287) ^ (self.r143))) as u32 & 0xffff);
        let v289 = ((((v288) ^ (self.r144))) as u32 & 0xffff);
        let v290 = ((((v289) ^ (self.r145))) as u32 & 0xffff);
        let v291 = ((((v290) ^ (self.r146))) as u32 & 0xffff);
        let v293 = ((((v291) ^ (self.r147))) as u32 & 0xffff);
        let v294 = ((((v293) ^ (self.r148))) as u32 & 0xffff);
        let v295 = ((((v294) ^ (self.r149))) as u32 & 0xffff);
        let v296 = ((((v295) ^ (self.r150))) as u32 & 0xffff);
        let v297 = ((((v296) ^ (self.r151))) as u32 & 0xffff);
        let v298 = ((((v297) ^ (self.r152))) as u32 & 0xffff);
        let v299 = ((((v298) ^ (self.r153))) as u32 & 0xffff);
        let v300 = ((((v299) ^ (self.r154))) as u32 & 0xffff);
        let v301 = ((((v300) ^ (self.r155))) as u32 & 0xffff);
        let v302 = ((((v301) ^ (self.r156))) as u32 & 0xffff);
        let v304 = ((((v302) ^ (self.r157))) as u32 & 0xffff);
        let v305 = ((((v304) ^ (self.r158))) as u32 & 0xffff);
        let v306 = ((((v305) ^ (self.r159))) as u32 & 0xffff);
        let v307 = ((((v306) ^ (self.r160))) as u32 & 0xffff);
        let v308 = ((((v307) ^ (self.r161))) as u32 & 0xffff);
        let v309 = ((((v308) ^ (self.r162))) as u32 & 0xffff);
        let v310 = ((((v309) ^ (self.r163))) as u32 & 0xffff);
        let v311 = ((((v310) ^ (self.r164))) as u32 & 0xffff);
        let v312 = ((((v311) ^ (self.r165))) as u32 & 0xffff);
        let v313 = ((((v312) ^ (self.r166))) as u32 & 0xffff);
        let v315 = ((((v313) ^ (self.r167))) as u32 & 0xffff);
        let v316 = ((((v315) ^ (self.r168))) as u32 & 0xffff);
        let v317 = ((((v316) ^ (self.r169))) as u32 & 0xffff);
        let v318 = ((((v317) ^ (self.r170))) as u32 & 0xffff);
        let v319 = ((((v318) ^ (self.r171))) as u32 & 0xffff);
        let v320 = ((((v319) ^ (self.r172))) as u32 & 0xffff);
        let v321 = ((((v320) ^ (self.r173))) as u32 & 0xffff);
        let v322 = ((((v321) ^ (self.r174))) as u32 & 0xffff);
        let v323 = ((((v322) ^ (self.r175))) as u32 & 0xffff);
        Outputs {
            p_result: (v323),
        }
    }
    pub fn get_outputs(&self) -> Outputs { self.eval_comb() }
}
