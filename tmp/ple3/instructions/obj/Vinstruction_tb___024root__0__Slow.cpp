// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vinstruction_tb.h for the primary calling header

#include "Vinstruction_tb__pch.h"

void Vinstruction_tb___024root___timing_ready(Vinstruction_tb___024root* vlSelf);

VL_ATTR_COLD void Vinstruction_tb___024root___eval_static(Vinstruction_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vinstruction_tb___024root___eval_static\n"); );
    Vinstruction_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__Vtrigprevexpr___TOP__instruction_tb__DOT__clk__0 
        = vlSelfRef.instruction_tb__DOT__clk;
    vlSelfRef.__Vtrigprevexpr___TOP__instruction_tb__DOT__rst_n__0 
        = vlSelfRef.instruction_tb__DOT__rst_n;
    Vinstruction_tb___024root___timing_ready(vlSelf);
    do {
        vlSelfRef.__VactTriggeredAcc[vlSelfRef.__Vi] 
            = vlSelfRef.__VactTriggered[vlSelfRef.__Vi];
        vlSelfRef.__Vi = ((IData)(1U) + vlSelfRef.__Vi);
    } while ((0U >= vlSelfRef.__Vi));
}

VL_ATTR_COLD void Vinstruction_tb___024root___eval_final(Vinstruction_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vinstruction_tb___024root___eval_final\n"); );
    Vinstruction_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vinstruction_tb___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vinstruction_tb___024root___eval_phase__stl(Vinstruction_tb___024root* vlSelf);

VL_ATTR_COLD void Vinstruction_tb___024root___eval_settle(Vinstruction_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vinstruction_tb___024root___eval_settle\n"); );
    Vinstruction_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __VstlIterCount;
    // Body
    __VstlIterCount = 0U;
    vlSelfRef.__VstlFirstIteration = 1U;
    do {
        if (VL_UNLIKELY(((0x00002710U < __VstlIterCount)))) {
#ifdef VL_DEBUG
            Vinstruction_tb___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
#endif
            VL_FATAL_MT("/home/haruhiko/Program/PSC_FPGA/hardware/rtl/soc/cpu_v1/instruction_tb.sv", 2, "", "DIDNOTCONVERGE: Settle region did not converge after '--converge-limit' of 10000 tries");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        vlSelfRef.__VstlPhaseResult = Vinstruction_tb___024root___eval_phase__stl(vlSelf);
        vlSelfRef.__VstlFirstIteration = 0U;
    } while (vlSelfRef.__VstlPhaseResult);
}

VL_ATTR_COLD bool Vinstruction_tb___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vinstruction_tb___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vinstruction_tb___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(Vinstruction_tb___024root___trigger_anySet__stl(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD bool Vinstruction_tb___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vinstruction_tb___024root___trigger_anySet__stl\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        if (in[n]) {
            return (1U);
        }
        n = ((IData)(1U) + n);
    } while ((1U > n));
    return (0U);
}

VL_ATTR_COLD void Vinstruction_tb___024root___stl_sequent__TOP__0(Vinstruction_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vinstruction_tb___024root___stl_sequent__TOP__0\n"); );
    Vinstruction_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ instruction_tb__DOT__decoder__DOT__imm_w;
    instruction_tb__DOT__decoder__DOT__imm_w = 0;
    CData/*0:0*/ instruction_tb__DOT__decoder__DOT__op1sel_w;
    instruction_tb__DOT__decoder__DOT__op1sel_w = 0;
    CData/*0:0*/ instruction_tb__DOT__decoder__DOT__is_pulp;
    instruction_tb__DOT__decoder__DOT__is_pulp = 0;
    CData/*0:0*/ instruction_tb__DOT__decoder__DOT__rol16;
    instruction_tb__DOT__decoder__DOT__rol16 = 0;
    CData/*0:0*/ instruction_tb__DOT__decoder__DOT__add16;
    instruction_tb__DOT__decoder__DOT__add16 = 0;
    CData/*0:0*/ instruction_tb__DOT__decoder__DOT__chain16;
    instruction_tb__DOT__decoder__DOT__chain16 = 0;
    CData/*0:0*/ instruction_tb__DOT__decoder__DOT__lut4;
    instruction_tb__DOT__decoder__DOT__lut4 = 0;
    CData/*0:0*/ instruction_tb__DOT__decoder__DOT__accel;
    instruction_tb__DOT__decoder__DOT__accel = 0;
    CData/*0:0*/ instruction_tb__DOT__decoder__DOT__is_sfence_vma_w;
    instruction_tb__DOT__decoder__DOT__is_sfence_vma_w = 0;
    CData/*0:0*/ instruction_tb__DOT__decoder__DOT__is_sret_w;
    instruction_tb__DOT__decoder__DOT__is_sret_w = 0;
    CData/*0:0*/ instruction_tb__DOT__decoder__DOT__is_csrrw;
    instruction_tb__DOT__decoder__DOT__is_csrrw = 0;
    CData/*0:0*/ instruction_tb__DOT__decoder__DOT__is_csrrs;
    instruction_tb__DOT__decoder__DOT__is_csrrs = 0;
    CData/*0:0*/ instruction_tb__DOT__decoder__DOT__is_csrrc;
    instruction_tb__DOT__decoder__DOT__is_csrrc = 0;
    CData/*0:0*/ instruction_tb__DOT__decoder__DOT__is_csrrwi;
    instruction_tb__DOT__decoder__DOT__is_csrrwi = 0;
    CData/*0:0*/ instruction_tb__DOT__decoder__DOT__is_csrrsi;
    instruction_tb__DOT__decoder__DOT__is_csrrsi = 0;
    CData/*0:0*/ instruction_tb__DOT__decoder__DOT__is_csrrci;
    instruction_tb__DOT__decoder__DOT__is_csrrci = 0;
    CData/*0:0*/ instruction_tb__DOT__decoder__DOT__is_csri;
    instruction_tb__DOT__decoder__DOT__is_csri = 0;
    CData/*0:0*/ instruction_tb__DOT__decoder__DOT__is_csr_any;
    instruction_tb__DOT__decoder__DOT__is_csr_any = 0;
    CData/*0:0*/ instruction_tb__DOT__decoder__DOT__is_R_type_w;
    instruction_tb__DOT__decoder__DOT__is_R_type_w = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_0;
    __VdfgRegularize_h6e95ff9d_0_0 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_1;
    __VdfgRegularize_h6e95ff9d_0_1 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_3;
    __VdfgRegularize_h6e95ff9d_0_3 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_4;
    __VdfgRegularize_h6e95ff9d_0_4 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_8;
    __VdfgRegularize_h6e95ff9d_0_8 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_9;
    __VdfgRegularize_h6e95ff9d_0_9 = 0;
    CData/*4:0*/ __VdfgRegularize_h6e95ff9d_0_10;
    __VdfgRegularize_h6e95ff9d_0_10 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_11;
    __VdfgRegularize_h6e95ff9d_0_11 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_12;
    __VdfgRegularize_h6e95ff9d_0_12 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_13;
    __VdfgRegularize_h6e95ff9d_0_13 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_14;
    __VdfgRegularize_h6e95ff9d_0_14 = 0;
    // Body
    vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_sum 
        = (0x0003ffffU & (((0x00020000U & (vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_pair0 
                                           << 1U)) 
                           | vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_pair0) 
                          + ((0x00020000U & (vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_pair1 
                                             << 1U)) 
                             | vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_pair1)));
    vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_a[0U] 
        = (0x000000ffU & (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__data_1_q));
    vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_a[1U] 
        = (0x000000ffU & (IData)((vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__data_1_q 
                                  >> 8U)));
    vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_a[2U] 
        = (0x000000ffU & (IData)((vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__data_1_q 
                                  >> 0x00000010U)));
    vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_a[3U] 
        = (0x000000ffU & (IData)((vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__data_1_q 
                                  >> 0x00000018U)));
    vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_b[0U] 
        = (0x000000ffU & (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__data_2_q));
    vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_b[1U] 
        = (0x000000ffU & (IData)((vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__data_2_q 
                                  >> 8U)));
    vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_b[2U] 
        = (0x000000ffU & (IData)((vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__data_2_q 
                                  >> 0x00000010U)));
    vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_b[3U] 
        = (0x000000ffU & (IData)((vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__data_2_q 
                                  >> 0x00000018U)));
    vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__rem_shift_w 
        = (((QData)((IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__remainder_reg)) 
            << 1U) | (QData)((IData)((vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__dividend_abs 
                                      >> 0x0000001fU))));
    __VdfgRegularize_h6e95ff9d_0_4 = ((0x6fU == (0x0000007fU 
                                                 & vlSelfRef.instruction_tb__DOT__ir)) 
                                      | (0x67U == (0x0000007fU 
                                                   & vlSelfRef.instruction_tb__DOT__ir)));
    __VdfgRegularize_h6e95ff9d_0_12 = ((0U == (7U & 
                                               (vlSelfRef.instruction_tb__DOT__ir 
                                                >> 0x0000000cU))) 
                                       | ((1U == (7U 
                                                  & (vlSelfRef.instruction_tb__DOT__ir 
                                                     >> 0x0000000cU))) 
                                          | (2U == 
                                             (7U & 
                                              (vlSelfRef.instruction_tb__DOT__ir 
                                               >> 0x0000000cU)))));
    __VdfgRegularize_h6e95ff9d_0_13 = (IData)((0U == 
                                               (0xbe000000U 
                                                & vlSelfRef.instruction_tb__DOT__ir)));
    __VdfgRegularize_h6e95ff9d_0_10 = ((0x00000010U 
                                        & (vlSelfRef.instruction_tb__DOT__ir 
                                           >> 0x0000001aU)) 
                                       | ((8U & (vlSelfRef.instruction_tb__DOT__ir 
                                                 >> 0x00000016U)) 
                                          | (7U & (vlSelfRef.instruction_tb__DOT__ir 
                                                   >> 0x0000000cU))));
    instruction_tb__DOT__decoder__DOT__op1sel_w = (
                                                   (0x63U 
                                                    == 
                                                    (0x0000007fU 
                                                     & vlSelfRef.instruction_tb__DOT__ir)) 
                                                   | ((0x6fU 
                                                       == 
                                                       (0x0000007fU 
                                                        & vlSelfRef.instruction_tb__DOT__ir)) 
                                                      | (0x17U 
                                                         == 
                                                         (0x0000007fU 
                                                          & vlSelfRef.instruction_tb__DOT__ir))));
    __VdfgRegularize_h6e95ff9d_0_8 = ((0x13U == (0x0000007fU 
                                                 & vlSelfRef.instruction_tb__DOT__ir)) 
                                      | (3U == (0x0000007fU 
                                                & vlSelfRef.instruction_tb__DOT__ir)));
    __VdfgRegularize_h6e95ff9d_0_9 = ((0x37U == (0x0000007fU 
                                                 & vlSelfRef.instruction_tb__DOT__ir)) 
                                      | (0x17U == (0x0000007fU 
                                                   & vlSelfRef.instruction_tb__DOT__ir)));
    __VdfgRegularize_h6e95ff9d_0_1 = (IData)((0x00000073U 
                                              == (0x0000707fU 
                                                  & vlSelfRef.instruction_tb__DOT__ir)));
    instruction_tb__DOT__decoder__DOT__is_csrrw = (IData)(
                                                          (0x00001073U 
                                                           == 
                                                           (0x0000707fU 
                                                            & vlSelfRef.instruction_tb__DOT__ir)));
    instruction_tb__DOT__decoder__DOT__is_csrrs = (IData)(
                                                          (0x00002073U 
                                                           == 
                                                           (0x0000707fU 
                                                            & vlSelfRef.instruction_tb__DOT__ir)));
    instruction_tb__DOT__decoder__DOT__is_csrrc = (IData)(
                                                          (0x00003073U 
                                                           == 
                                                           (0x0000707fU 
                                                            & vlSelfRef.instruction_tb__DOT__ir)));
    instruction_tb__DOT__decoder__DOT__is_csrrwi = (IData)(
                                                           (0x00005073U 
                                                            == 
                                                            (0x0000707fU 
                                                             & vlSelfRef.instruction_tb__DOT__ir)));
    instruction_tb__DOT__decoder__DOT__is_csrrsi = (IData)(
                                                           (0x00006073U 
                                                            == 
                                                            (0x0000707fU 
                                                             & vlSelfRef.instruction_tb__DOT__ir)));
    instruction_tb__DOT__decoder__DOT__is_csrrci = (IData)(
                                                           (0x00007073U 
                                                            == 
                                                            (0x0000707fU 
                                                             & vlSelfRef.instruction_tb__DOT__ir)));
    __VdfgRegularize_h6e95ff9d_0_0 = (IData)((0x02000033U 
                                              == (0xfe00007fU 
                                                  & vlSelfRef.instruction_tb__DOT__ir)));
    instruction_tb__DOT__decoder__DOT__is_pulp = ((0x8000007bU 
                                                   == 
                                                   (0xfe00707fU 
                                                    & vlSelfRef.instruction_tb__DOT__ir)) 
                                                  | (0x9000107bU 
                                                     == 
                                                     (0xfe00707fU 
                                                      & vlSelfRef.instruction_tb__DOT__ir)));
    instruction_tb__DOT__decoder__DOT__rol16 = (IData)(
                                                       (0x0000000bU 
                                                        == 
                                                        (0xfff0707fU 
                                                         & vlSelfRef.instruction_tb__DOT__ir)));
    __VdfgRegularize_h6e95ff9d_0_3 = (IData)((0x0000000bU 
                                              == (0xfe00007fU 
                                                  & vlSelfRef.instruction_tb__DOT__ir)));
    vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__rem_ge_div_w 
        = (vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__rem_shift_w 
           >= (QData)((IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__divisor_abs)));
    vlSelfRef.instruction_tb__DOT__ex__DOT__operand_1 
        = (vlSelfRef.instruction_tb__DOT__a & (- (IData)(
                                                         (1U 
                                                          & (~ (IData)(instruction_tb__DOT__decoder__DOT__op1sel_w))))));
    instruction_tb__DOT__decoder__DOT__imm_w = ((0x6fU 
                                                 == 
                                                 (0x0000007fU 
                                                  & vlSelfRef.instruction_tb__DOT__ir))
                                                 ? 
                                                ((((0x00000ffeU 
                                                    & ((- (IData)(
                                                                  (vlSelfRef.instruction_tb__DOT__ir 
                                                                   >> 0x0000001fU))) 
                                                       << 1U)) 
                                                   | (vlSelfRef.instruction_tb__DOT__ir 
                                                      >> 0x0000001fU)) 
                                                  << 0x00000014U) 
                                                 | ((((0x000001feU 
                                                       & (vlSelfRef.instruction_tb__DOT__ir 
                                                          >> 0x0000000bU)) 
                                                      | (1U 
                                                         & (vlSelfRef.instruction_tb__DOT__ir 
                                                            >> 0x00000014U))) 
                                                     << 0x0000000bU) 
                                                    | (0x000007feU 
                                                       & (vlSelfRef.instruction_tb__DOT__ir 
                                                          >> 0x00000014U))))
                                                 : 
                                                ((0x63U 
                                                  == 
                                                  (0x0000007fU 
                                                   & vlSelfRef.instruction_tb__DOT__ir))
                                                  ? 
                                                 (((- (IData)(
                                                              (vlSelfRef.instruction_tb__DOT__ir 
                                                               >> 0x0000001fU))) 
                                                   << 0x0000000dU) 
                                                  | ((((2U 
                                                        & (vlSelfRef.instruction_tb__DOT__ir 
                                                           >> 0x0000001eU)) 
                                                       | (1U 
                                                          & (vlSelfRef.instruction_tb__DOT__ir 
                                                             >> 7U))) 
                                                      << 0x0000000bU) 
                                                     | ((0x000007e0U 
                                                         & (vlSelfRef.instruction_tb__DOT__ir 
                                                            >> 0x00000014U)) 
                                                        | (0x0000001eU 
                                                           & (vlSelfRef.instruction_tb__DOT__ir 
                                                              >> 7U)))))
                                                  : 
                                                 ((0x23U 
                                                   == 
                                                   (0x0000007fU 
                                                    & vlSelfRef.instruction_tb__DOT__ir))
                                                   ? 
                                                  (((- (IData)(
                                                               (vlSelfRef.instruction_tb__DOT__ir 
                                                                >> 0x0000001fU))) 
                                                    << 0x0000000cU) 
                                                   | ((0x00000fe0U 
                                                       & (vlSelfRef.instruction_tb__DOT__ir 
                                                          >> 0x00000014U)) 
                                                      | (0x0000001fU 
                                                         & (vlSelfRef.instruction_tb__DOT__ir 
                                                            >> 7U))))
                                                   : 
                                                  (((0x67U 
                                                     == 
                                                     (0x0000007fU 
                                                      & vlSelfRef.instruction_tb__DOT__ir)) 
                                                    | (IData)(__VdfgRegularize_h6e95ff9d_0_8))
                                                    ? 
                                                   (((- (IData)(
                                                                (vlSelfRef.instruction_tb__DOT__ir 
                                                                 >> 0x0000001fU))) 
                                                     << 0x0000000cU) 
                                                    | (vlSelfRef.instruction_tb__DOT__ir 
                                                       >> 0x00000014U))
                                                    : 
                                                   (0xfffff000U 
                                                    & (vlSelfRef.instruction_tb__DOT__ir 
                                                       & (- (IData)((IData)(__VdfgRegularize_h6e95ff9d_0_9)))))))));
    instruction_tb__DOT__decoder__DOT__is_sfence_vma_w 
        = ((IData)(__VdfgRegularize_h6e95ff9d_0_1) 
           & (0x12000000U == (0xfe000f80U & vlSelfRef.instruction_tb__DOT__ir)));
    instruction_tb__DOT__decoder__DOT__is_sret_w = 
        ((0x0102U == (vlSelfRef.instruction_tb__DOT__ir 
                      >> 0x00000014U)) & (IData)(__VdfgRegularize_h6e95ff9d_0_1));
    __VdfgRegularize_h6e95ff9d_0_14 = ((IData)(instruction_tb__DOT__decoder__DOT__is_csrrw) 
                                       | ((IData)(instruction_tb__DOT__decoder__DOT__is_csrrc) 
                                          | (IData)(instruction_tb__DOT__decoder__DOT__is_csrrs)));
    instruction_tb__DOT__decoder__DOT__is_csri = ((IData)(instruction_tb__DOT__decoder__DOT__is_csrrwi) 
                                                  | ((IData)(instruction_tb__DOT__decoder__DOT__is_csrrsi) 
                                                     | (IData)(instruction_tb__DOT__decoder__DOT__is_csrrci)));
    instruction_tb__DOT__decoder__DOT__add16 = (IData)(
                                                       ((0x00001000U 
                                                         == 
                                                         (0x00007000U 
                                                          & vlSelfRef.instruction_tb__DOT__ir)) 
                                                        & (IData)(__VdfgRegularize_h6e95ff9d_0_3)));
    instruction_tb__DOT__decoder__DOT__chain16 = (IData)(
                                                         ((0x00002000U 
                                                           == 
                                                           (0x00007000U 
                                                            & vlSelfRef.instruction_tb__DOT__ir)) 
                                                          & (IData)(__VdfgRegularize_h6e95ff9d_0_3)));
    instruction_tb__DOT__decoder__DOT__lut4 = (IData)(
                                                      ((0x00003000U 
                                                        == 
                                                        (0x00007000U 
                                                         & vlSelfRef.instruction_tb__DOT__ir)) 
                                                       & (IData)(__VdfgRegularize_h6e95ff9d_0_3)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_5 = ((0x0000fffeU 
                                                 & (vlSelfRef.instruction_tb__DOT__ex__DOT__operand_1 
                                                    << 1U)) 
                                                | (1U 
                                                   & (vlSelfRef.instruction_tb__DOT__ex__DOT__operand_1 
                                                      >> 0x0000000fU)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_6 = ((0x0000fffeU 
                                                 & (vlSelfRef.instruction_tb__DOT__ex__DOT__operand_1 
                                                    >> 0x0000000fU)) 
                                                | (vlSelfRef.instruction_tb__DOT__ex__DOT__operand_1 
                                                   >> 0x0000001fU));
    instruction_tb__DOT__decoder__DOT__is_csr_any = 
        ((IData)(__VdfgRegularize_h6e95ff9d_0_14) | (IData)(instruction_tb__DOT__decoder__DOT__is_csri));
    vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w 
        = ((IData)(instruction_tb__DOT__decoder__DOT__rol16)
            ? 0x0000000aU : ((IData)(instruction_tb__DOT__decoder__DOT__add16)
                              ? 0x0000000bU : ((IData)(instruction_tb__DOT__decoder__DOT__chain16)
                                                ? 0x0000000cU
                                                : ((IData)(instruction_tb__DOT__decoder__DOT__lut4)
                                                    ? 0x0000000dU
                                                    : 
                                                   ((0x48005033U 
                                                     == 
                                                     (0xfe00707fU 
                                                      & vlSelfRef.instruction_tb__DOT__ir))
                                                     ? 0x0000000eU
                                                     : 
                                                    ((0x8000007bU 
                                                      == 
                                                      (0xfe00707fU 
                                                       & vlSelfRef.instruction_tb__DOT__ir))
                                                      ? 8U
                                                      : 
                                                     ((0x9000107bU 
                                                       == 
                                                       (0xfe00707fU 
                                                        & vlSelfRef.instruction_tb__DOT__ir))
                                                       ? 9U
                                                       : 
                                                      ((IData)(
                                                               ((0U 
                                                                 == 
                                                                 (0x00007000U 
                                                                  & vlSelfRef.instruction_tb__DOT__ir)) 
                                                                & (IData)(__VdfgRegularize_h6e95ff9d_0_0)))
                                                        ? 0x00000018U
                                                        : 
                                                       ((IData)(
                                                                ((0x00001000U 
                                                                  == 
                                                                  (0x00007000U 
                                                                   & vlSelfRef.instruction_tb__DOT__ir)) 
                                                                 & (IData)(__VdfgRegularize_h6e95ff9d_0_0)))
                                                         ? 0x00000019U
                                                         : 
                                                        ((IData)(
                                                                 ((0x00002000U 
                                                                   == 
                                                                   (0x00007000U 
                                                                    & vlSelfRef.instruction_tb__DOT__ir)) 
                                                                  & (IData)(__VdfgRegularize_h6e95ff9d_0_0)))
                                                          ? 0x0000001aU
                                                          : 
                                                         ((IData)(
                                                                  ((0x00003000U 
                                                                    == 
                                                                    (0x00007000U 
                                                                     & vlSelfRef.instruction_tb__DOT__ir)) 
                                                                   & (IData)(__VdfgRegularize_h6e95ff9d_0_0)))
                                                           ? 0x0000001bU
                                                           : 
                                                          ((IData)(
                                                                   ((0x00004000U 
                                                                     == 
                                                                     (0x00007000U 
                                                                      & vlSelfRef.instruction_tb__DOT__ir)) 
                                                                    & (IData)(__VdfgRegularize_h6e95ff9d_0_0)))
                                                            ? 0x0000001cU
                                                            : 
                                                           ((IData)(
                                                                    ((0x00005000U 
                                                                      == 
                                                                      (0x00007000U 
                                                                       & vlSelfRef.instruction_tb__DOT__ir)) 
                                                                     & (IData)(__VdfgRegularize_h6e95ff9d_0_0)))
                                                             ? 0x0000001dU
                                                             : 
                                                            ((IData)(
                                                                     ((0x00006000U 
                                                                       == 
                                                                       (0x00007000U 
                                                                        & vlSelfRef.instruction_tb__DOT__ir)) 
                                                                      & (IData)(__VdfgRegularize_h6e95ff9d_0_0)))
                                                              ? 0x0000001eU
                                                              : 
                                                             (0x0000001fU 
                                                              & (((0x33U 
                                                                   == 
                                                                   (0x0000007fU 
                                                                    & vlSelfRef.instruction_tb__DOT__ir))
                                                                   ? (IData)(__VdfgRegularize_h6e95ff9d_0_10)
                                                                   : 
                                                                  ((IData)(
                                                                           (0x00005013U 
                                                                            == 
                                                                            (0x0000707fU 
                                                                             & vlSelfRef.instruction_tb__DOT__ir)))
                                                                    ? (IData)(__VdfgRegularize_h6e95ff9d_0_10)
                                                                    : 
                                                                   (7U 
                                                                    & ((- (IData)(
                                                                                (0x13U 
                                                                                == 
                                                                                (0x0000007fU 
                                                                                & vlSelfRef.instruction_tb__DOT__ir)))) 
                                                                       & (vlSelfRef.instruction_tb__DOT__ir 
                                                                          >> 0x0000000cU))))) 
                                                                 | (- (IData)((IData)(
                                                                                ((0x00007000U 
                                                                                == 
                                                                                (0x00007000U 
                                                                                & vlSelfRef.instruction_tb__DOT__ir)) 
                                                                                & (IData)(__VdfgRegularize_h6e95ff9d_0_0)))))))))))))))))))));
    instruction_tb__DOT__decoder__DOT__accel = ((IData)(instruction_tb__DOT__decoder__DOT__rol16) 
                                                | ((IData)(instruction_tb__DOT__decoder__DOT__add16) 
                                                   | ((IData)(instruction_tb__DOT__decoder__DOT__chain16) 
                                                      | ((0x48005033U 
                                                          == 
                                                          (0xfe00707fU 
                                                           & vlSelfRef.instruction_tb__DOT__ir)) 
                                                         | (IData)(instruction_tb__DOT__decoder__DOT__lut4)))));
    vlSelfRef.instruction_tb__DOT__ex__DOT__div_start 
        = (IData)(((0x1cU == (0x1cU & (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w))) 
                   & (0U == (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__state))));
    vlSelfRef.instruction_tb__DOT__ex__DOT__div_signed 
        = ((0x1cU == (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w)) 
           | (0x1eU == (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w)));
    vlSelfRef.instruction_tb__DOT__ex__DOT__is_mul_op 
        = ((8U == (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w)) 
           | ((6U == (7U & ((IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w) 
                            >> 2U))) | (9U == (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w))));
    __VdfgRegularize_h6e95ff9d_0_11 = ((IData)(instruction_tb__DOT__decoder__DOT__accel) 
                                       | (IData)(instruction_tb__DOT__decoder__DOT__is_pulp));
    vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__dividend_is_neg 
        = ((IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__div_signed) 
           & (vlSelfRef.instruction_tb__DOT__ex__DOT__operand_1 
              >> 0x0000001fU));
    vlSelfRef.instruction_tb__DOT__ex__DOT__mul_start 
        = ((0U == (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__state)) 
           & (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__is_mul_op));
    vlSelfRef.instruction_tb__DOT__done = 0U;
    if ((3U == (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__state))) {
        vlSelfRef.instruction_tb__DOT__done = 1U;
    } else if ((((0U == (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__state)) 
                 & (~ (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__is_mul_op))) 
                & (7U != (7U & ((IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w) 
                                >> 2U))))) {
        vlSelfRef.instruction_tb__DOT__done = 1U;
    }
    instruction_tb__DOT__decoder__DOT__is_R_type_w 
        = ((0x33U == (0x0000007fU & vlSelfRef.instruction_tb__DOT__ir)) 
           | (IData)(__VdfgRegularize_h6e95ff9d_0_11));
    vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[0U] 
        = ((((IData)(instruction_tb__DOT__decoder__DOT__is_csr_any) 
             << 0x0000001fU) | ((((((IData)(instruction_tb__DOT__decoder__DOT__is_csrrsi) 
                                    | (IData)(instruction_tb__DOT__decoder__DOT__is_csrrs))
                                    ? 1U : (2U & (- (IData)(
                                                            ((IData)(instruction_tb__DOT__decoder__DOT__is_csrrci) 
                                                             | (IData)(instruction_tb__DOT__decoder__DOT__is_csrrc)))))) 
                                  & (- (IData)((1U 
                                                & (~ 
                                                   ((IData)(instruction_tb__DOT__decoder__DOT__is_csrrwi) 
                                                    | (IData)(instruction_tb__DOT__decoder__DOT__is_csrrw))))))) 
                                 << 0x0000001dU) | 
                                ((IData)(instruction_tb__DOT__decoder__DOT__is_csri) 
                                 << 0x0000001cU))) 
           | ((0x0ffff800U & (vlSelfRef.instruction_tb__DOT__ir 
                              >> 4U)) | ((((((IData)(instruction_tb__DOT__decoder__DOT__is_sret_w) 
                                             << 5U) 
                                            | ((((0x0302U 
                                                  == 
                                                  (vlSelfRef.instruction_tb__DOT__ir 
                                                   >> 0x00000014U)) 
                                                 & (IData)(__VdfgRegularize_h6e95ff9d_0_1)) 
                                                << 4U) 
                                               | (((0U 
                                                    == 
                                                    (vlSelfRef.instruction_tb__DOT__ir 
                                                     >> 0x00000014U)) 
                                                   & (IData)(__VdfgRegularize_h6e95ff9d_0_1)) 
                                                  << 3U))) 
                                           | (((3U 
                                                == 
                                                (0x0000007fU 
                                                 & vlSelfRef.instruction_tb__DOT__ir)) 
                                               << 2U) 
                                              | (((0x23U 
                                                   == 
                                                   (0x0000007fU 
                                                    & vlSelfRef.instruction_tb__DOT__ir)) 
                                                  << 1U) 
                                                 | ((IData)(instruction_tb__DOT__decoder__DOT__is_R_type_w) 
                                                    | ((IData)(__VdfgRegularize_h6e95ff9d_0_8) 
                                                       | ((0x23U 
                                                           == 
                                                           (0x0000007fU 
                                                            & vlSelfRef.instruction_tb__DOT__ir)) 
                                                          | ((0x63U 
                                                              == 
                                                              (0x0000007fU 
                                                               & vlSelfRef.instruction_tb__DOT__ir)) 
                                                             | ((0x67U 
                                                                 == 
                                                                 (0x0000007fU 
                                                                  & vlSelfRef.instruction_tb__DOT__ir)) 
                                                                | ((IData)(instruction_tb__DOT__decoder__DOT__is_sfence_vma_w) 
                                                                   | (IData)(__VdfgRegularize_h6e95ff9d_0_14)))))))))) 
                                          << 5U) | 
                                         (((((IData)(instruction_tb__DOT__decoder__DOT__is_R_type_w) 
                                             | ((0x23U 
                                                 == 
                                                 (0x0000007fU 
                                                  & vlSelfRef.instruction_tb__DOT__ir)) 
                                                | ((0x63U 
                                                    == 
                                                    (0x0000007fU 
                                                     & vlSelfRef.instruction_tb__DOT__ir)) 
                                                   | (IData)(instruction_tb__DOT__decoder__DOT__is_sfence_vma_w)))) 
                                            << 4U) 
                                           | (((IData)(instruction_tb__DOT__decoder__DOT__is_R_type_w) 
                                               << 3U) 
                                              | ((0x13U 
                                                  == 
                                                  (0x0000007fU 
                                                   & vlSelfRef.instruction_tb__DOT__ir)) 
                                                 << 2U))) 
                                          | ((((IData)(instruction_tb__DOT__decoder__DOT__is_R_type_w) 
                                               | ((0x13U 
                                                   == 
                                                   (0x0000007fU 
                                                    & vlSelfRef.instruction_tb__DOT__ir)) 
                                                  | (((3U 
                                                       == 
                                                       (0x0000007fU 
                                                        & vlSelfRef.instruction_tb__DOT__ir)) 
                                                      & ((IData)(__VdfgRegularize_h6e95ff9d_0_12) 
                                                         | ((5U 
                                                             == 
                                                             (7U 
                                                              & (vlSelfRef.instruction_tb__DOT__ir 
                                                                 >> 0x0000000cU))) 
                                                            | (4U 
                                                               == 
                                                               (7U 
                                                                & (vlSelfRef.instruction_tb__DOT__ir 
                                                                   >> 0x0000000cU)))))) 
                                                     | ((0x23U 
                                                         == 
                                                         (0x0000007fU 
                                                          & vlSelfRef.instruction_tb__DOT__ir)) 
                                                        & (IData)(__VdfgRegularize_h6e95ff9d_0_12))))) 
                                              << 1U) 
                                             | ((IData)(instruction_tb__DOT__decoder__DOT__is_sret_w) 
                                                | (((~ (IData)(instruction_tb__DOT__decoder__DOT__accel)) 
                                                    & (0x0bU 
                                                       == 
                                                       (0x0000007fU 
                                                        & vlSelfRef.instruction_tb__DOT__ir))) 
                                                   | ((~ (IData)(instruction_tb__DOT__decoder__DOT__is_pulp)) 
                                                      & (0x7bU 
                                                         == 
                                                         (0x0000007fU 
                                                          & vlSelfRef.instruction_tb__DOT__ir))))))))));
    vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[1U] 
        = ((0xfffffff8U & vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[1U]) 
           | (((IData)((0x0000000fU == (0x0000707fU 
                                        & vlSelfRef.instruction_tb__DOT__ir))) 
               << 2U) | (((IData)((0x0000100fU == (0x000fffffU 
                                                   & vlSelfRef.instruction_tb__DOT__ir))) 
                          << 1U) | (IData)(instruction_tb__DOT__decoder__DOT__is_sfence_vma_w))));
    vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[1U] 
        = (7U & vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[1U]);
    vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[2U] 
        = (0xfffffff8U & vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[2U]);
    vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[2U] 
        = ((0xfff80007U & vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[2U]) 
           | (((((IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w) 
                 << 0x0000000bU) | (0x00000700U & (vlSelfRef.instruction_tb__DOT__ir 
                                                   >> 4U))) 
               | ((((((IData)(instruction_tb__DOT__decoder__DOT__op1sel_w) 
                      << 3U) | (4U & ((~ (IData)(instruction_tb__DOT__decoder__DOT__is_R_type_w)) 
                                      << 2U))) | ((
                                                   (0x23U 
                                                    == 
                                                    (0x0000007fU 
                                                     & vlSelfRef.instruction_tb__DOT__ir)) 
                                                   << 1U) 
                                                  | ((IData)(instruction_tb__DOT__decoder__DOT__is_csr_any)
                                                      ? 
                                                     (0U 
                                                      != 
                                                      (0x0000001fU 
                                                       & (vlSelfRef.instruction_tb__DOT__ir 
                                                          >> 7U)))
                                                      : 
                                                     ((IData)(__VdfgRegularize_h6e95ff9d_0_11) 
                                                      | ((IData)(__VdfgRegularize_h6e95ff9d_0_0) 
                                                         | ((3U 
                                                             == 
                                                             (0x0000007fU 
                                                              & vlSelfRef.instruction_tb__DOT__ir)) 
                                                            | ((IData)(__VdfgRegularize_h6e95ff9d_0_9) 
                                                               | (((0x33U 
                                                                    == 
                                                                    (0x0000007fU 
                                                                     & vlSelfRef.instruction_tb__DOT__ir)) 
                                                                   & (IData)(__VdfgRegularize_h6e95ff9d_0_13)) 
                                                                  | (((0x13U 
                                                                       == 
                                                                       (0x0000007fU 
                                                                        & vlSelfRef.instruction_tb__DOT__ir)) 
                                                                      & ((0U 
                                                                          == 
                                                                          (7U 
                                                                           & (vlSelfRef.instruction_tb__DOT__ir 
                                                                              >> 0x0000000cU))) 
                                                                         | ((2U 
                                                                             == 
                                                                             (7U 
                                                                              & (vlSelfRef.instruction_tb__DOT__ir 
                                                                                >> 0x0000000cU))) 
                                                                            | ((3U 
                                                                                == 
                                                                                (7U 
                                                                                & (vlSelfRef.instruction_tb__DOT__ir 
                                                                                >> 0x0000000cU))) 
                                                                               | ((4U 
                                                                                == 
                                                                                (7U 
                                                                                & (vlSelfRef.instruction_tb__DOT__ir 
                                                                                >> 0x0000000cU))) 
                                                                                | ((6U 
                                                                                == 
                                                                                (7U 
                                                                                & (vlSelfRef.instruction_tb__DOT__ir 
                                                                                >> 0x0000000cU))) 
                                                                                | ((7U 
                                                                                == 
                                                                                (7U 
                                                                                & (vlSelfRef.instruction_tb__DOT__ir 
                                                                                >> 0x0000000cU))) 
                                                                                | ((IData)(
                                                                                ((0x00005000U 
                                                                                == 
                                                                                (0x00007000U 
                                                                                & vlSelfRef.instruction_tb__DOT__ir)) 
                                                                                & (IData)(__VdfgRegularize_h6e95ff9d_0_13))) 
                                                                                | (IData)(
                                                                                (0x00001000U 
                                                                                == 
                                                                                (0xfe007000U 
                                                                                & vlSelfRef.instruction_tb__DOT__ir))))))))))) 
                                                                     | (IData)(__VdfgRegularize_h6e95ff9d_0_4)))))))))) 
                   << 4U) | ((((3U == (0x0000007fU 
                                       & vlSelfRef.instruction_tb__DOT__ir))
                                ? 1U : ((IData)(__VdfgRegularize_h6e95ff9d_0_4)
                                         ? 2U : (3U 
                                                 & (- (IData)((IData)(instruction_tb__DOT__decoder__DOT__is_csr_any)))))) 
                              << 2U) | ((0x63U == (0x0000007fU 
                                                   & vlSelfRef.instruction_tb__DOT__ir))
                                         ? 1U : (2U 
                                                 & (- (IData)(
                                                              (((~ (IData)(instruction_tb__DOT__decoder__DOT__is_sfence_vma_w)) 
                                                                & (IData)(__VdfgRegularize_h6e95ff9d_0_1)) 
                                                               | (IData)(__VdfgRegularize_h6e95ff9d_0_4))))))))) 
              << 3U));
    vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[2U] 
        = ((0x0007ffffU & vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[2U]) 
           | ((IData)((((QData)((IData)((0x0000001fU 
                                         & (vlSelfRef.instruction_tb__DOT__ir 
                                            >> 0x00000014U)))) 
                        << 0x00000025U) | (((QData)((IData)(
                                                            (0x0000001fU 
                                                             & (vlSelfRef.instruction_tb__DOT__ir 
                                                                >> 7U)))) 
                                            << 0x00000020U) 
                                           | (QData)((IData)(instruction_tb__DOT__decoder__DOT__imm_w))))) 
              << 0x00000013U));
    vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[3U] 
        = ((0xe0000000U & vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[3U]) 
           | (((IData)((((QData)((IData)((0x0000001fU 
                                          & (vlSelfRef.instruction_tb__DOT__ir 
                                             >> 0x00000014U)))) 
                         << 0x00000025U) | (((QData)((IData)(
                                                             (0x0000001fU 
                                                              & (vlSelfRef.instruction_tb__DOT__ir 
                                                                 >> 7U)))) 
                                             << 0x00000020U) 
                                            | (QData)((IData)(instruction_tb__DOT__decoder__DOT__imm_w))))) 
               >> 0x0000000dU) | ((IData)(((((QData)((IData)(
                                                             (0x0000001fU 
                                                              & (vlSelfRef.instruction_tb__DOT__ir 
                                                                 >> 0x00000014U)))) 
                                             << 0x00000025U) 
                                            | (((QData)((IData)(
                                                                (0x0000001fU 
                                                                 & (vlSelfRef.instruction_tb__DOT__ir 
                                                                    >> 7U)))) 
                                                << 0x00000020U) 
                                               | (QData)((IData)(instruction_tb__DOT__decoder__DOT__imm_w)))) 
                                           >> 0x00000020U)) 
                                  << 0x00000013U)));
    vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[3U] 
        = ((0x1fffffffU & vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[3U]) 
           | (0xe0000000U & ((vlSelfRef.instruction_tb__DOT__ir 
                              << 0x0000000eU) & (((- (IData)(
                                                             (0x37U 
                                                              != 
                                                              (0x0000007fU 
                                                               & vlSelfRef.instruction_tb__DOT__ir)))) 
                                                  & (- (IData)(
                                                               (1U 
                                                                & (~ (IData)(instruction_tb__DOT__decoder__DOT__is_csri)))))) 
                                                 << 0x0000001dU))));
    vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[4U] 
        = (3U & ((vlSelfRef.instruction_tb__DOT__ir 
                  >> 0x00000012U) & (((- (IData)((0x37U 
                                                  != 
                                                  (0x0000007fU 
                                                   & vlSelfRef.instruction_tb__DOT__ir)))) 
                                      & (- (IData)(
                                                   (1U 
                                                    & (~ (IData)(instruction_tb__DOT__decoder__DOT__is_csri)))))) 
                                     >> 3U)));
    vlSelfRef.instruction_tb__DOT__ex__DOT__operand_2 
        = ((IData)(instruction_tb__DOT__decoder__DOT__is_R_type_w)
            ? vlSelfRef.instruction_tb__DOT__b : instruction_tb__DOT__decoder__DOT__imm_w);
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_17 = (vlSelfRef.instruction_tb__DOT__ex__DOT__operand_2 
                                                 ^ vlSelfRef.instruction_tb__DOT__ex__DOT__operand_1);
    vlSelfRef.instruction_tb__DOT__y = ((3U == (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__state))
                                         ? vlSelfRef.instruction_tb__DOT__ex__DOT__multi_result
                                         : ((0x00000010U 
                                             & (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w))
                                             ? (((4U 
                                                  & (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w))
                                                  ? 
                                                 (VL_SHIFTRS_III(32,32,5, vlSelfRef.instruction_tb__DOT__ex__DOT__operand_1, 
                                                                 (0x0000001fU 
                                                                  & vlSelfRef.instruction_tb__DOT__ex__DOT__operand_2)) 
                                                  & (- (IData)((IData)(
                                                                       (1U 
                                                                        == 
                                                                        (3U 
                                                                         & (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w)))))))
                                                  : 
                                                 ((- (IData)(
                                                             (1U 
                                                              & (~ (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w))))) 
                                                  & ((vlSelfRef.instruction_tb__DOT__ex__DOT__operand_1 
                                                      - vlSelfRef.instruction_tb__DOT__ex__DOT__operand_2) 
                                                     & (- (IData)(
                                                                  (1U 
                                                                   & (~ 
                                                                      ((IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w) 
                                                                       >> 1U)))))))) 
                                                & (- (IData)(
                                                             (1U 
                                                              & (~ 
                                                                 ((IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w) 
                                                                  >> 3U))))))
                                             : ((8U 
                                                 & (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w))
                                                 ? 
                                                ((4U 
                                                  & (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w))
                                                  ? 
                                                 ((2U 
                                                   & (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w))
                                                   ? 
                                                  (1U 
                                                   & ((- (IData)(
                                                                 (1U 
                                                                  & (~ (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w))))) 
                                                      & (vlSelfRef.instruction_tb__DOT__ex__DOT__operand_1 
                                                         >> 
                                                         (0x0000001fU 
                                                          & vlSelfRef.instruction_tb__DOT__ex__DOT__operand_2))))
                                                   : 
                                                  ((1U 
                                                    & (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w))
                                                    ? 
                                                   (1U 
                                                    & (vlSelfRef.instruction_tb__DOT__ex__DOT__operand_1 
                                                       >> 
                                                       (0x0000000fU 
                                                        & vlSelfRef.instruction_tb__DOT__ex__DOT__operand_2)))
                                                    : 
                                                   ((((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_6) 
                                                      + vlSelfRef.instruction_tb__DOT__ex__DOT__operand_1) 
                                                     << 0x00000010U) 
                                                    | (0x0000ffffU 
                                                       & ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_5) 
                                                          + 
                                                          (vlSelfRef.instruction_tb__DOT__ex__DOT__operand_2 
                                                           >> 0x00000010U))))))
                                                  : 
                                                 (((1U 
                                                    & (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w))
                                                    ? 
                                                   ((((vlSelfRef.instruction_tb__DOT__ex__DOT__operand_2 
                                                       >> 0x00000010U) 
                                                      + 
                                                      (vlSelfRef.instruction_tb__DOT__ex__DOT__operand_1 
                                                       >> 0x00000010U)) 
                                                     << 0x00000010U) 
                                                    | (0x0000ffffU 
                                                       & (vlSelfRef.instruction_tb__DOT__ex__DOT__operand_1 
                                                          + vlSelfRef.instruction_tb__DOT__ex__DOT__operand_2)))
                                                    : 
                                                   (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_6) 
                                                     << 0x00000010U) 
                                                    | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_5))) 
                                                  & (- (IData)(
                                                               (1U 
                                                                & ((IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w) 
                                                                   >> 1U))))))
                                                 : 
                                                ((4U 
                                                  & (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w))
                                                  ? 
                                                 ((2U 
                                                   & (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w))
                                                   ? 
                                                  ((1U 
                                                    & (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w))
                                                    ? 
                                                   (vlSelfRef.instruction_tb__DOT__ex__DOT__operand_2 
                                                    & vlSelfRef.instruction_tb__DOT__ex__DOT__operand_1)
                                                    : 
                                                   (vlSelfRef.instruction_tb__DOT__ex__DOT__operand_2 
                                                    | vlSelfRef.instruction_tb__DOT__ex__DOT__operand_1))
                                                   : 
                                                  ((1U 
                                                    & (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w))
                                                    ? 
                                                   (vlSelfRef.instruction_tb__DOT__ex__DOT__operand_1 
                                                    >> 
                                                    (0x0000001fU 
                                                     & vlSelfRef.instruction_tb__DOT__ex__DOT__operand_2))
                                                    : vlSelfRef.__VdfgRegularize_h6e95ff9d_0_17))
                                                  : 
                                                 ((2U 
                                                   & (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w))
                                                   ? 
                                                  ((1U 
                                                    & (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w))
                                                    ? 
                                                   (vlSelfRef.instruction_tb__DOT__ex__DOT__operand_1 
                                                    < vlSelfRef.instruction_tb__DOT__ex__DOT__operand_2)
                                                    : 
                                                   VL_LTS_III(32, vlSelfRef.instruction_tb__DOT__ex__DOT__operand_1, vlSelfRef.instruction_tb__DOT__ex__DOT__operand_2))
                                                   : 
                                                  ((1U 
                                                    & (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w))
                                                    ? 
                                                   (vlSelfRef.instruction_tb__DOT__ex__DOT__operand_1 
                                                    << 
                                                    (0x0000001fU 
                                                     & vlSelfRef.instruction_tb__DOT__ex__DOT__operand_2))
                                                    : 
                                                   (vlSelfRef.instruction_tb__DOT__ex__DOT__operand_2 
                                                    + vlSelfRef.instruction_tb__DOT__ex__DOT__operand_1)))))));
}

VL_ATTR_COLD bool Vinstruction_tb___024root___eval_phase__stl(Vinstruction_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vinstruction_tb___024root___eval_phase__stl\n"); );
    Vinstruction_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VstlExecute;
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__stl
        vlSelfRef.__VstlTriggered[0U] = ((0xfffffffffffffffeULL 
                                          & vlSelfRef.__VstlTriggered[0U]) 
                                         | (IData)((IData)(vlSelfRef.__VstlFirstIteration)));
    }
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vinstruction_tb___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
    }
#endif
    __VstlExecute = Vinstruction_tb___024root___trigger_anySet__stl(vlSelfRef.__VstlTriggered);
    if (__VstlExecute) {
        {
            // Inlined CFunc: _eval_stl
            if ((1ULL & vlSelfRef.__VstlTriggered[0U])) {
                Vinstruction_tb___024root___stl_sequent__TOP__0(vlSelf);
            }
        }
    }
    return (__VstlExecute);
}

bool Vinstruction_tb___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vinstruction_tb___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vinstruction_tb___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(Vinstruction_tb___024root___trigger_anySet__act(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @(posedge instruction_tb.clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 1 is active: @(negedge instruction_tb.rst_n)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 2U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 2 is active: @(negedge instruction_tb.clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 3U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 3 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vinstruction_tb___024root___ctor_var_reset(Vinstruction_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vinstruction_tb___024root___ctor_var_reset\n"); );
    Vinstruction_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelf->instruction_tb__DOT__clk = 0;
    vlSelf->instruction_tb__DOT__rst_n = 0;
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->instruction_tb__DOT__a = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4423513452586669573ull);
    vlSelf->instruction_tb__DOT__b = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 6375226645562352865ull);
    vlSelf->instruction_tb__DOT__ir = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 14028520200707214463ull);
    vlSelf->instruction_tb__DOT__y = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 11449167570745011969ull);
    vlSelf->instruction_tb__DOT__done = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16807079867981026586ull);
    for (int __Vi0 = 0; __Vi0 < 8; ++__Vi0) {
        vlSelf->instruction_tb__DOT__seeds[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 1331487826720065002ull);
    }
    vlSelf->instruction_tb__DOT__ex__DOT__state = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 11308353196937833226ull);
    vlSelf->instruction_tb__DOT__ex__DOT__operand_1 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 10438891880332912797ull);
    vlSelf->instruction_tb__DOT__ex__DOT__operand_2 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 2819969871136510384ull);
    vlSelf->instruction_tb__DOT__ex__DOT__multi_result = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 9440613771235420241ull);
    vlSelf->instruction_tb__DOT__ex__DOT__is_mul_op = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16274891620367516365ull);
    vlSelf->instruction_tb__DOT__ex__DOT__div_start = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10888460744587850503ull);
    vlSelf->instruction_tb__DOT__ex__DOT__div_signed = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16244991654398798598ull);
    vlSelf->instruction_tb__DOT__ex__DOT__mul_start = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17959487340198268815ull);
    vlSelf->instruction_tb__DOT__ex__DOT__mul_done = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 486315667654446692ull);
    vlSelf->instruction_tb__DOT__ex__DOT__div_quotient = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 5532134294757929931ull);
    vlSelf->instruction_tb__DOT__ex__DOT__div_remainder = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 238980529085225719ull);
    vlSelf->instruction_tb__DOT__ex__DOT__mul_out = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 18220094020578345375ull);
    vlSelf->instruction_tb__DOT__ex__DOT__u_multiplier__DOT__state = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 9183004439079804854ull);
    vlSelf->instruction_tb__DOT__ex__DOT__u_multiplier__DOT__data_1_q = VL_SCOPED_RAND_RESET_Q(33, __VscopeHash, 11945469835267994902ull);
    vlSelf->instruction_tb__DOT__ex__DOT__u_multiplier__DOT__data_2_q = VL_SCOPED_RAND_RESET_Q(33, __VscopeHash, 17874840380589205391ull);
    vlSelf->instruction_tb__DOT__ex__DOT__u_multiplier__DOT__alucon_q = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 17591040127876996306ull);
    vlSelf->instruction_tb__DOT__ex__DOT__u_multiplier__DOT__dotup_h_q = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11313784838928188570ull);
    vlSelf->instruction_tb__DOT__ex__DOT__u_multiplier__DOT__dotsp_b_q = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1777293075224207602ull);
    vlSelf->instruction_tb__DOT__ex__DOT__u_multiplier__DOT__mul_product_q = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 11757697793130918462ull);
    vlSelf->instruction_tb__DOT__ex__DOT__u_multiplier__DOT__dot_lo = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 10695225623391794442ull);
    vlSelf->instruction_tb__DOT__ex__DOT__u_multiplier__DOT__dot_hi = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 8233198892012757866ull);
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_a[__Vi0] = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 5418787839377114244ull);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_b[__Vi0] = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 6774939305979807004ull);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product[__Vi0] = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 426119268202859296ull);
    }
    vlSelf->instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_pair0 = VL_SCOPED_RAND_RESET_I(17, __VscopeHash, 1246309639942745245ull);
    vlSelf->instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_pair1 = VL_SCOPED_RAND_RESET_I(17, __VscopeHash, 5579469398567914090ull);
    vlSelf->instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_sum = VL_SCOPED_RAND_RESET_I(18, __VscopeHash, 3532117321462746021ull);
    vlSelf->instruction_tb__DOT__ex__DOT__u_divider__DOT__state = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 4023857056473874344ull);
    vlSelf->instruction_tb__DOT__ex__DOT__u_divider__DOT__dividend_abs = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 8864953432476928452ull);
    vlSelf->instruction_tb__DOT__ex__DOT__u_divider__DOT__divisor_abs = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 8657462014003521701ull);
    vlSelf->instruction_tb__DOT__ex__DOT__u_divider__DOT__quotient_reg = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 11355337169529365169ull);
    vlSelf->instruction_tb__DOT__ex__DOT__u_divider__DOT__remainder_reg = VL_SCOPED_RAND_RESET_Q(33, __VscopeHash, 14606865405781918309ull);
    vlSelf->instruction_tb__DOT__ex__DOT__u_divider__DOT__count = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 1210744724464327319ull);
    vlSelf->instruction_tb__DOT__ex__DOT__u_divider__DOT__quotient_neg = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5650030459870850540ull);
    vlSelf->instruction_tb__DOT__ex__DOT__u_divider__DOT__remainder_neg = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15646888687440946506ull);
    vlSelf->instruction_tb__DOT__ex__DOT__u_divider__DOT__dividend_is_neg = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5043869611223114675ull);
    vlSelf->instruction_tb__DOT__ex__DOT__u_divider__DOT__rem_shift_w = VL_SCOPED_RAND_RESET_Q(33, __VscopeHash, 17827845115407058816ull);
    vlSelf->instruction_tb__DOT__ex__DOT__u_divider__DOT__rem_ge_div_w = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4354533168061808852ull);
    vlSelf->instruction_tb__DOT__decoder__DOT__alucon_w = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 17580595734473964978ull);
    VL_SCOPED_RAND_RESET_W(130, vlSelf->instruction_tb__DOT__decoder__DOT__decoder_ctrl_next, __VscopeHash, 5229466094221162468ull);
    vlSelf->__VdfgRegularize_h6e95ff9d_0_5 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_6 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_17 = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VstlTriggered[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VactTriggered[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VactTriggeredAcc[__Vi0] = 0;
    }
    vlSelf->__Vtrigprevexpr___TOP__instruction_tb__DOT__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__instruction_tb__DOT__rst_n__0 = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VnbaTriggered[__Vi0] = 0;
    }
    vlSelf->__Vi = 0;
}
