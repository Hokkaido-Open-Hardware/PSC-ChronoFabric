// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vv1_tb.h for the primary calling header

#include "Vv1_tb__pch.h"

void Vv1_tb___024root___timing_ready(Vv1_tb___024root* vlSelf);

VL_ATTR_COLD void Vv1_tb___024root___eval_static(Vv1_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vv1_tb___024root___eval_static\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__Vtrigprevexpr___TOP__v1_tb__DOT__clock__0 
        = vlSelfRef.v1_tb__DOT__clock;
    vlSelfRef.__Vtrigprevexpr___TOP__v1_tb__DOT__reset_n__0 
        = vlSelfRef.v1_tb__DOT__reset_n;
    Vv1_tb___024root___timing_ready(vlSelf);
    do {
        vlSelfRef.__VactTriggeredAcc[vlSelfRef.__Vi] 
            = vlSelfRef.__VactTriggered[vlSelfRef.__Vi];
        vlSelfRef.__Vi = ((IData)(1U) + vlSelfRef.__Vi);
    } while ((0U >= vlSelfRef.__Vi));
}

VL_ATTR_COLD void Vv1_tb___024root___eval_final(Vv1_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vv1_tb___024root___eval_final\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vv1_tb___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vv1_tb___024root___eval_phase__stl(Vv1_tb___024root* vlSelf);

VL_ATTR_COLD void Vv1_tb___024root___eval_settle(Vv1_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vv1_tb___024root___eval_settle\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __VstlIterCount;
    // Body
    __VstlIterCount = 0U;
    vlSelfRef.__VstlFirstIteration = 1U;
    do {
        if (VL_UNLIKELY(((0x00002710U < __VstlIterCount)))) {
#ifdef VL_DEBUG
            Vv1_tb___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
#endif
            VL_FATAL_MT("/home/haruhiko/Program/PSC_FPGA/SV2Rust/bench/v1_tb.sv", 2, "", "DIDNOTCONVERGE: Settle region did not converge after '--converge-limit' of 10000 tries");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        vlSelfRef.__VstlPhaseResult = Vv1_tb___024root___eval_phase__stl(vlSelf);
        vlSelfRef.__VstlFirstIteration = 0U;
    } while (vlSelfRef.__VstlPhaseResult);
}

VL_ATTR_COLD bool Vv1_tb___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vv1_tb___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vv1_tb___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(Vv1_tb___024root___trigger_anySet__stl(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD bool Vv1_tb___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vv1_tb___024root___trigger_anySet__stl\n"); );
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

VL_ATTR_COLD void Vv1_tb___024root___stl_sequent__TOP__0(Vv1_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vv1_tb___024root___stl_sequent__TOP__0\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ v1_tb__DOT__dut__DOT__i_pf_event;
    v1_tb__DOT__dut__DOT__i_pf_event = 0;
    CData/*0:0*/ v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_done;
    v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_done = 0;
    CData/*0:0*/ v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__raw_hazard_rs1;
    v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__raw_hazard_rs1 = 0;
    CData/*0:0*/ v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__raw_hazard_rs2;
    v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__raw_hazard_rs2 = 0;
    CData/*0:0*/ v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb_forwardable;
    v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb_forwardable = 0;
    CData/*0:0*/ v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__opcode_read_valid;
    v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__opcode_read_valid = 0;
    CData/*0:0*/ v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT____Vcellinp__u_normal__push;
    v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT____Vcellinp__u_normal__push = 0;
    IData/*31:0*/ v1_tb__DOT__dut__DOT__u_csr__DOT__csr_wr_val;
    v1_tb__DOT__dut__DOT__u_csr__DOT__csr_wr_val = 0;
    IData/*31:0*/ v1_tb__DOT__engine__DOT__core__DOT__b;
    v1_tb__DOT__engine__DOT__core__DOT__b = 0;
    IData/*31:0*/ v1_tb__DOT__engine__DOT__core__DOT__c;
    v1_tb__DOT__engine__DOT__core__DOT__c = 0;
    IData/*28:0*/ v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__half_insn;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__half_insn = 0;
    IData/*31:0*/ v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3;
    v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3 = 0;
    IData/*31:0*/ v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2;
    v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2 = 0;
    CData/*5:0*/ v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1;
    v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1 = 0;
    CData/*0:0*/ v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__enabled;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__enabled = 0;
    IData/*31:0*/ v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__value;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__value = 0;
    IData/*31:0*/ v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__feed;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__feed = 0;
    IData/*31:0*/ v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5;
    v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 = 0;
    IData/*31:0*/ v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3;
    v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3 = 0;
    IData/*31:0*/ v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2;
    v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2 = 0;
    CData/*5:0*/ v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1;
    v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1 = 0;
    CData/*0:0*/ v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__enabled;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__enabled = 0;
    IData/*31:0*/ v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__value;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__value = 0;
    IData/*31:0*/ v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__feed;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__feed = 0;
    IData/*31:0*/ v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5;
    v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 = 0;
    IData/*31:0*/ v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3;
    v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3 = 0;
    IData/*31:0*/ v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2;
    v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2 = 0;
    CData/*0:0*/ v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__enabled;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__enabled = 0;
    IData/*31:0*/ v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__value;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__value = 0;
    IData/*31:0*/ v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__feed;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__feed = 0;
    IData/*31:0*/ v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5;
    v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 = 0;
    IData/*31:0*/ v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3;
    v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3 = 0;
    IData/*31:0*/ v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2;
    v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2 = 0;
    CData/*0:0*/ v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__enabled;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__enabled = 0;
    IData/*31:0*/ v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__value;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__value = 0;
    CData/*7:0*/ v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__byte_lane;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__byte_lane = 0;
    SData/*15:0*/ v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__half_lane;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__half_lane = 0;
    IData/*31:0*/ v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__mask;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__mask = 0;
    CData/*7:0*/ v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__byte_lane;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__byte_lane = 0;
    SData/*15:0*/ v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__half_lane;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__half_lane = 0;
    IData/*31:0*/ v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__mask;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__mask = 0;
    CData/*7:0*/ v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__byte_lane;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__byte_lane = 0;
    SData/*15:0*/ v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__half_lane;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__half_lane = 0;
    IData/*31:0*/ v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__mask;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__mask = 0;
    CData/*7:0*/ v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__byte_lane;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__byte_lane = 0;
    SData/*15:0*/ v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__half_lane;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__half_lane = 0;
    IData/*31:0*/ v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__mask;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__mask = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__Vfuncout = 0;
    SData/*11:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_6;
    __VdfgRegularize_h6e95ff9d_0_6 = 0;
    IData/*31:0*/ __VdfgRegularize_h6e95ff9d_0_8;
    __VdfgRegularize_h6e95ff9d_0_8 = 0;
    IData/*31:0*/ __VdfgRegularize_h6e95ff9d_0_9;
    __VdfgRegularize_h6e95ff9d_0_9 = 0;
    CData/*6:0*/ __VdfgRegularize_h6e95ff9d_0_24;
    __VdfgRegularize_h6e95ff9d_0_24 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_33;
    __VdfgRegularize_h6e95ff9d_0_33 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_34;
    __VdfgRegularize_h6e95ff9d_0_34 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_35;
    __VdfgRegularize_h6e95ff9d_0_35 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_36;
    __VdfgRegularize_h6e95ff9d_0_36 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_39;
    __VdfgRegularize_h6e95ff9d_0_39 = 0;
    IData/*31:0*/ __VdfgRegularize_h6e95ff9d_0_43;
    __VdfgRegularize_h6e95ff9d_0_43 = 0;
    IData/*31:0*/ __VdfgRegularize_h6e95ff9d_0_46;
    __VdfgRegularize_h6e95ff9d_0_46 = 0;
    IData/*31:0*/ __VdfgRegularize_h6e95ff9d_0_47;
    __VdfgRegularize_h6e95ff9d_0_47 = 0;
    IData/*31:0*/ __VdfgRegularize_h6e95ff9d_0_48;
    __VdfgRegularize_h6e95ff9d_0_48 = 0;
    IData/*31:0*/ __VdfgRegularize_h6e95ff9d_0_49;
    __VdfgRegularize_h6e95ff9d_0_49 = 0;
    VlWide<5>/*159:0*/ __Vtemp_2;
    VlWide<5>/*159:0*/ __Vtemp_4;
    VlWide<5>/*159:0*/ __Vtemp_6;
    VlWide<5>/*159:0*/ __Vtemp_8;
    // Body
    vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sstatus 
        = (0x000c0122U & vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus);
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__bad 
        = ((0x28U < (0x0000003fU & (IData)((vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                            >> 0x0000003aU)))) 
           | ((IData)(((0xa000000000000000ULL == (0xfc00000000000000ULL 
                                                  & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)) 
                       & ((0x30U <= (0x0000003fU & (IData)(
                                                           (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                            >> 0x00000029U)))) 
                          | ((0x12U < (0x0000003fU 
                                       & (IData)((vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                  >> 0x00000034U)))) 
                             | ((0x12U < (0x0000003fU 
                                          & (IData)(
                                                    (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                     >> 0x00000017U)))) 
                                | (0x30U <= (0x0000003fU 
                                             & (IData)(
                                                       (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                        >> 0x0000000cU))))))))) 
              | ((((0x23U == (0x0000003fU & (IData)(
                                                    (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                     >> 0x0000003aU)))) 
                   | (0x24U == (0x0000003fU & (IData)(
                                                      (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                       >> 0x0000003aU))))) 
                  & (0x00000200U <= (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn))) 
                 | (((0x23U >= (0x0000003fU & (IData)(
                                                      (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                       >> 0x0000003aU)))) 
                     & (0x30U <= (0x0000003fU & (IData)(
                                                        (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                         >> 0x0000002fU))))) 
                    | ((IData)(((0x9400000000000000ULL 
                                 == (0xfc00000000000000ULL 
                                     & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)) 
                                & (0x10U <= (0x0000003fU 
                                             & (IData)(
                                                       (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                        >> 0x0000002fU)))))) 
                       | (IData)(((0x9c00000000000000ULL 
                                   == (0xfc00000000000000ULL 
                                       & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)) 
                                  & ((0x0000000000010000ULL 
                                      != (0x0000000000ff0000ULL 
                                          & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)) 
                                     | ((((0U == (0x0000ffffU 
                                                  & (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn))) 
                                          | (0U == 
                                             (0x000000ffU 
                                              & (IData)(
                                                        (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                         >> 0x00000010U))))) 
                                         | (0x00000200U 
                                            <= (((0x0000ffffU 
                                                  & (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)) 
                                                 - (IData)(1U)) 
                                                * (0x000000ffU 
                                                   & (IData)(
                                                             (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                              >> 0x00000010U)))))) 
                                        | (0x21U < 
                                           (0x0000003fU 
                                            & (IData)(
                                                      (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                       >> 0x00000029U)))))))))))));
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__store_scalar 
        = (IData)((0x9000000000000000ULL == (0xfc00000000000003ULL 
                                             & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)));
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__store_scalar 
        = (IData)((0x9000000000000001ULL == (0xfc00000000000003ULL 
                                             & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)));
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__store_scalar 
        = (IData)((0x9000000000000002ULL == (0xfc00000000000003ULL 
                                             & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)));
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__store_scalar 
        = (IData)((0x9000000000000003ULL == (0xfc00000000000003ULL 
                                             & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_mmu_fault 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_page_fault) 
           | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_mmu_access_fault));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_sum 
        = (0x0003ffffU & (((0x00020000U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_pair0 
                                           << 1U)) 
                           | vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_pair0) 
                          + ((0x00020000U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_pair1 
                                             << 1U)) 
                             | vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_pair1)));
    if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_active) {
        vlSelfRef.v1_tb__DOT__dut__DOT__fifo_fetch_pc 
            = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_pc;
        vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
            = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__words
            [vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__rd];
    } else {
        vlSelfRef.v1_tb__DOT__dut__DOT__fifo_fetch_pc 
            = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_pc;
        vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
            = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__words
            [vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__rd];
    }
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_a[0U] 
        = (0x000000ffU & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__data_1_q));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_a[1U] 
        = (0x000000ffU & (IData)((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__data_1_q 
                                  >> 8U)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_a[2U] 
        = (0x000000ffU & (IData)((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__data_1_q 
                                  >> 0x00000010U)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_a[3U] 
        = (0x000000ffU & (IData)((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__data_1_q 
                                  >> 0x00000018U)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_b[0U] 
        = (0x000000ffU & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__data_2_q));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_b[1U] 
        = (0x000000ffU & (IData)((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__data_2_q 
                                  >> 8U)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_b[2U] 
        = (0x000000ffU & (IData)((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__data_2_q 
                                  >> 0x00000010U)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_b[3U] 
        = (0x000000ffU & (IData)((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__data_2_q 
                                  >> 0x00000018U)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_reg_data_2 
        = (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers
           [(0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[4U] 
                            >> 0x00000018U))] & (- (IData)(
                                                           (0U 
                                                            != 
                                                            (0x0000001fU 
                                                             & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[4U] 
                                                                >> 0x00000018U))))));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_reg_data_1 
        = (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers
           [(0x0000001fU & ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[5U] 
                             << 3U) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[4U] 
                                       >> 0x0000001dU)))] 
           & (- (IData)((0U != (0x0000001fU & ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[5U] 
                                                << 3U) 
                                               | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[4U] 
                                                  >> 0x0000001dU)))))));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__rem_shift_w 
        = (((QData)((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__remainder_reg)) 
            << 1U) | (QData)((IData)((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__dividend_abs 
                                      >> 0x0000001fU))));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__opcode_read_pc 
        = ((0xffffffe0U & vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__vaddr) 
           + ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__burst_count) 
              << 2U));
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__idx 
        = (0x0000007fU & ((IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__busy)
                           ? ((0x27U == (0x0000003fU 
                                         & (IData)(
                                                   (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                    >> 0x0000003aU))))
                               ? (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__vector_address 
                                  >> 2U) : (IData)(
                                                   (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                    >> 2U)))
                           : (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__state_addr 
                              >> 2U)));
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__enabled 
        = (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__cursor 
           < (0x0000ffffU & (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)));
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__enabled 
        = (((IData)(1U) + vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__cursor) 
           < (0x0000ffffU & (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)));
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__enabled 
        = (((IData)(2U) + vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__cursor) 
           < (0x0000ffffU & (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)));
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__enabled 
        = (((IData)(3U) + vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__cursor) 
           < (0x0000ffffU & (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)));
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a 
        = (0x00000fffU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[4U] 
                          >> 0x00000010U));
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__Vfuncout = 0;
    if ((0x00000800U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))) {
        __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__Vfuncout = 0U;
    } else if ((0x00000400U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))) {
        __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__Vfuncout 
            = ((0x00000200U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                ? ((0x00000100U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                    ? ((0x00000080U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                        ? ((0x00000040U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                            ? ((0x00000020U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                ? ((0x00000010U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                    ? ((8U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                        ? 0U : ((4U 
                                                 & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                                 ? 0U
                                                 : 
                                                ((2U 
                                                  & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                                  ? 0U
                                                  : 
                                                 ((1U 
                                                   & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                                   ? 0U
                                                   : vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_DMA_STATUS))))
                                    : 0U) : ((0x00000010U 
                                              & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                              ? 0U : 
                                             ((8U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                               ? ((4U 
                                                   & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                                   ? 0U
                                                   : 
                                                  ((2U 
                                                    & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                                    ? 0U
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                                     ? 0U
                                                     : vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_SA_STATUS)))
                                               : 0U)))
                            : 0U) : 0U) : 0U) : 0U);
    } else if ((0x00000200U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))) {
        __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__Vfuncout 
            = ((0x00000100U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                ? ((0x00000080U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                    ? 0U : ((0x00000040U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                             ? ((0x00000020U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                 ? 0U : ((0x00000010U 
                                          & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                          ? 0U : ((8U 
                                                   & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                                   ? 0U
                                                   : 
                                                  ((4U 
                                                    & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                                     ? 0U
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                                      ? 0U
                                                      : 
                                                     (0x00000888U 
                                                      & vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mip)))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                                      ? vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mtval
                                                      : vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mcause)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                                      ? vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mepc
                                                      : vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mscratch))))))
                             : ((0x00000020U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                 ? 0U : ((0x00000010U 
                                          & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                          ? 0U : ((8U 
                                                   & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                                   ? 0U
                                                   : 
                                                  ((4U 
                                                    & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                                     ? 0U
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                                      ? vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mtvec
                                                      : 
                                                     (0x00000888U 
                                                      & vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mie)))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                                      ? 0U
                                                      : vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_medeleg)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                                      ? 0x40140100U
                                                      : vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus))))))))
                : 0U);
    } else if ((0x00000100U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))) {
        if ((0x00000080U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))) {
            __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__Vfuncout 
                = ((0x00000040U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                    ? 0U : ((0x00000020U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                             ? 0U : ((0x00000010U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                      ? 0U : ((8U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                               ? 0U
                                               : ((4U 
                                                   & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                                   ? 0U
                                                   : 
                                                  ((2U 
                                                    & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                                    ? 0U
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                                     ? 0U
                                                     : vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_satp)))))));
        } else if ((0x00000040U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))) {
            if ((0x00000020U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))) {
                __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__Vfuncout = 0U;
            } else if ((0x00000010U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))) {
                __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__Vfuncout = 0U;
            } else if ((8U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))) {
                __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__Vfuncout = 0U;
            } else if ((4U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))) {
                if ((2U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))) {
                    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__Vfuncout = 0U;
                } else if ((1U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))) {
                    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__Vfuncout = 0U;
                } else {
                    vlSelfRef.__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__32__mip 
                        = vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mip;
                    vlSelfRef.__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__32__v = 0U;
                    vlSelfRef.__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__32__v 
                        = ((0xfffffffdU & vlSelfRef.__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__32__v) 
                           | (2U & (vlSelfRef.__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__32__mip 
                                    >> 2U)));
                    vlSelfRef.__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__32__v 
                        = ((0xffffffdfU & vlSelfRef.__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__32__v) 
                           | (0x00000020U & (vlSelfRef.__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__32__mip 
                                             >> 2U)));
                    vlSelfRef.__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__32__v 
                        = ((0xfffffdffU & vlSelfRef.__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__32__v) 
                           | (0x00000200U & (vlSelfRef.__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__32__mip 
                                             >> 2U)));
                    vlSelfRef.__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__32__Vfuncout 
                        = vlSelfRef.__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__32__v;
                    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__Vfuncout 
                        = vlSelfRef.__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__32__Vfuncout;
                }
            } else {
                __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__Vfuncout 
                    = ((2U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                        ? ((1U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                            ? vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_stval
                            : vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_scause)
                        : ((1U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                            ? vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sepc
                            : vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sscratch));
            }
        } else {
            __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__Vfuncout 
                = ((0x00000020U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                    ? 0U : ((0x00000010U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                             ? 0U : ((8U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                      ? 0U : ((4U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                               ? ((2U 
                                                   & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                                   ? 0U
                                                   : 
                                                  ((1U 
                                                    & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                                    ? vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_stvec
                                                    : 
                                                   (0x00000222U 
                                                    & vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sie)))
                                               : ((2U 
                                                   & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                                   ? 0U
                                                   : 
                                                  ((1U 
                                                    & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a))
                                                    ? 0U
                                                    : 
                                                   (0x000c0122U 
                                                    & vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus)))))));
        }
    } else {
        __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__Vfuncout = 0U;
    }
    vlSelfRef.v1_tb__DOT__dut__DOT__csr_rdata = __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__Vfuncout;
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_45 = ((IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__busy) 
                                                 | (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__queued));
    v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb_forwardable 
        = (3U != (3U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[6U] 
                        >> 6U)));
    v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__raw_hazard_rs1 = 0U;
    if (((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[1U] 
          >> 5U) & (0U != (0x0000001fU & ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[5U] 
                                           << 3U) | 
                                          (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[4U] 
                                           >> 0x0000001dU)))))) {
        if ((1U & (~ ((((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[7U] 
                         >> 2U) & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[5U] 
                                   >> 7U)) & (0U != 
                                              (0x0000001fU 
                                               & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[6U] 
                                                  >> 0x00000013U)))) 
                      & ((0x0000001fU & ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[5U] 
                                          << 3U) | 
                                         (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[4U] 
                                          >> 0x0000001dU))) 
                         == (0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[6U] 
                                            >> 0x00000013U))))))) {
            if ((1U & (~ ((((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[8U] 
                             >> 2U) & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[6U] 
                                       >> 7U)) & (0U 
                                                  != 
                                                  (0x0000001fU 
                                                   & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[7U] 
                                                      >> 0x00000013U)))) 
                          & ((0x0000001fU & ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[5U] 
                                              << 3U) 
                                             | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[4U] 
                                                >> 0x0000001dU))) 
                             == (0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[7U] 
                                                >> 0x00000013U))))))) {
                if (((((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[8U] 
                        >> 3U) & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[6U] 
                                  >> 8U)) & (0U != 
                                             (0x0000001fU 
                                              & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[7U] 
                                                 >> 0x00000014U)))) 
                     & ((0x0000001fU & ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[5U] 
                                         << 3U) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[4U] 
                                                   >> 0x0000001dU))) 
                        == (0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[7U] 
                                           >> 0x00000014U))))) {
                    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_reg_data_1 
                        = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[0U];
                }
            }
        }
        if (((((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[7U] 
                >> 2U) & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[5U] 
                          >> 7U)) & (0U != (0x0000001fU 
                                            & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[6U] 
                                               >> 0x00000013U)))) 
             & ((0x0000001fU & ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[5U] 
                                 << 3U) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[4U] 
                                           >> 0x0000001dU))) 
                == (0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[6U] 
                                   >> 0x00000013U))))) {
            v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__raw_hazard_rs1 = 1U;
        } else if (((((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[8U] 
                       >> 2U) & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[6U] 
                                 >> 7U)) & (0U != (0x0000001fU 
                                                   & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[7U] 
                                                      >> 0x00000013U)))) 
                    & ((0x0000001fU & ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[5U] 
                                        << 3U) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[4U] 
                                                  >> 0x0000001dU))) 
                       == (0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[7U] 
                                          >> 0x00000013U))))) {
            v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__raw_hazard_rs1 = 1U;
        } else if (((((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[8U] 
                       >> 3U) & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[6U] 
                                 >> 8U)) & (0U != (0x0000001fU 
                                                   & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[7U] 
                                                      >> 0x00000014U)))) 
                    & ((0x0000001fU & ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[5U] 
                                        << 3U) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[4U] 
                                                  >> 0x0000001dU))) 
                       == (0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[7U] 
                                          >> 0x00000014U))))) {
            v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__raw_hazard_rs1 
                = (1U & (~ (IData)(v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb_forwardable)));
        } else if (((((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U] 
                       >> 3U) & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[6U] 
                                 >> 8U)) & (0U != (0x0000001fU 
                                                   & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[7U] 
                                                      >> 0x00000014U)))) 
                    & ((0x0000001fU & ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[5U] 
                                        << 3U) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[4U] 
                                                  >> 0x0000001dU))) 
                       == (0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[7U] 
                                          >> 0x00000014U))))) {
            v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__raw_hazard_rs1 = 1U;
        }
    }
    v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__raw_hazard_rs2 = 0U;
    if (((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[1U] 
          >> 4U) & (0U != (0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[4U] 
                                          >> 0x00000018U))))) {
        if ((1U & (~ ((((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[7U] 
                         >> 2U) & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[5U] 
                                   >> 7U)) & (0U != 
                                              (0x0000001fU 
                                               & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[6U] 
                                                  >> 0x00000013U)))) 
                      & ((0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[4U] 
                                         >> 0x00000018U)) 
                         == (0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[6U] 
                                            >> 0x00000013U))))))) {
            if ((1U & (~ ((((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[8U] 
                             >> 2U) & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[6U] 
                                       >> 7U)) & (0U 
                                                  != 
                                                  (0x0000001fU 
                                                   & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[7U] 
                                                      >> 0x00000013U)))) 
                          & ((0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[4U] 
                                             >> 0x00000018U)) 
                             == (0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[7U] 
                                                >> 0x00000013U))))))) {
                if (((((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[8U] 
                        >> 3U) & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[6U] 
                                  >> 8U)) & (0U != 
                                             (0x0000001fU 
                                              & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[7U] 
                                                 >> 0x00000014U)))) 
                     & ((0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[4U] 
                                        >> 0x00000018U)) 
                        == (0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[7U] 
                                           >> 0x00000014U))))) {
                    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_reg_data_2 
                        = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[0U];
                }
            }
        }
        if (((((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[7U] 
                >> 2U) & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[5U] 
                          >> 7U)) & (0U != (0x0000001fU 
                                            & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[6U] 
                                               >> 0x00000013U)))) 
             & ((0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[4U] 
                                >> 0x00000018U)) == 
                (0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[6U] 
                                >> 0x00000013U))))) {
            v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__raw_hazard_rs2 = 1U;
        } else if (((((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[8U] 
                       >> 2U) & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[6U] 
                                 >> 7U)) & (0U != (0x0000001fU 
                                                   & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[7U] 
                                                      >> 0x00000013U)))) 
                    & ((0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[4U] 
                                       >> 0x00000018U)) 
                       == (0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[7U] 
                                          >> 0x00000013U))))) {
            v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__raw_hazard_rs2 = 1U;
        } else if (((((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[8U] 
                       >> 3U) & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[6U] 
                                 >> 8U)) & (0U != (0x0000001fU 
                                                   & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[7U] 
                                                      >> 0x00000014U)))) 
                    & ((0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[4U] 
                                       >> 0x00000018U)) 
                       == (0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[7U] 
                                          >> 0x00000014U))))) {
            v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__raw_hazard_rs2 
                = (1U & (~ (IData)(v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb_forwardable)));
        } else if (((((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U] 
                       >> 3U) & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[6U] 
                                 >> 8U)) & (0U != (0x0000001fU 
                                                   & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[7U] 
                                                      >> 0x00000014U)))) 
                    & ((0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[4U] 
                                       >> 0x00000018U)) 
                       == (0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[7U] 
                                          >> 0x00000014U))))) {
            v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__raw_hazard_rs2 = 1U;
        }
    }
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__raw_hazard 
        = ((IData)(v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__raw_hazard_rs1) 
           | (IData)(v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__raw_hazard_rs2));
    v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__opcode_read_valid 
        = ((IData)(vlSelfRef.v1_tb__DOT__prdy) & ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__burst_count) 
                                                  >= (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__burst_start_word)));
    vlSelfRef.v1_tb__DOT__rv = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_mmu_mem_valid) 
                                | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_read_valid));
    __VdfgRegularize_h6e95ff9d_0_24 = (0x0000007fU 
                                       & vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__words
                                       [vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__rd]);
    if (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__bank) {
        __VdfgRegularize_h6e95ff9d_0_43 = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__q_b;
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__feed 
            = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__q_b;
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__feed 
            = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__q_b;
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__feed 
            = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__q_b;
    } else {
        __VdfgRegularize_h6e95ff9d_0_43 = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__q_a;
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__feed 
            = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__q_a;
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__feed 
            = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__q_a;
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__feed 
            = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__q_a;
    }
    vlSelfRef.v1_tb__DOT__ra = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_mmu_mem_valid)
                                 ? (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__mem_addr_34bit)
                                 : vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_address);
    if ((8U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U])) {
        __Vtemp_2[0U] = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[5U] 
                          << 0x0000001fU) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[4U] 
                                             >> 1U));
        __Vtemp_2[1U] = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[6U] 
                          << 0x0000001fU) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[5U] 
                                             >> 1U));
        __Vtemp_2[2U] = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[7U] 
                          << 0x0000001fU) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[6U] 
                                             >> 1U));
        __Vtemp_2[3U] = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U] 
                          << 0x0000001fU) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[7U] 
                                             >> 1U));
        __Vtemp_2[4U] = (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U] 
                         >> 1U);
    } else {
        __Vtemp_2[0U] = 0U;
        __Vtemp_2[1U] = 0U;
        __Vtemp_2[2U] = 0U;
        __Vtemp_2[3U] = 0U;
        __Vtemp_2[4U] = 0U;
    }
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
        = __Vtemp_2[0U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[1U] 
        = __Vtemp_2[1U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[2U] 
        = __Vtemp_2[2U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[3U] 
        = __Vtemp_2[3U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[4U] 
        = (3U & __Vtemp_2[4U]);
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__load_valid 
        = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[4U] 
            >> 7U) & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[8U] 
                      >> 2U));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__store_valid 
        = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[4U] 
            >> 6U) & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[8U] 
                      >> 2U));
    __VdfgRegularize_h6e95ff9d_0_33 = (1U & (IData)(
                                                    ((0U 
                                                      != 
                                                      (0x00000802U 
                                                       & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[4U])) 
                                                     | (0U 
                                                        != 
                                                        (3U 
                                                         & (((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[5U] 
                                                              << 0x0000001fU) 
                                                             | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[5U] 
                                                                >> 1U)) 
                                                            | ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[4U] 
                                                                << 0x00000017U) 
                                                               | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[4U] 
                                                                  >> 9U))))))));
    vlSelfRef.v1_tb__DOT__ple_write = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_write_valid) 
                                       & (0x001000b0U 
                                          == (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_address 
                                              >> 8U)));
    if ((4U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[7U])) {
        __Vtemp_4[0U] = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[3U];
        __Vtemp_4[1U] = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[4U];
        __Vtemp_4[2U] = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[5U];
        __Vtemp_4[3U] = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[6U];
        __Vtemp_4[4U] = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[7U];
    } else {
        __Vtemp_4[0U] = 0U;
        __Vtemp_4[1U] = 0U;
        __Vtemp_4[2U] = 0U;
        __Vtemp_4[3U] = 0U;
        __Vtemp_4[4U] = 0U;
    }
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[0U] 
        = __Vtemp_4[0U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[1U] 
        = __Vtemp_4[1U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U] 
        = __Vtemp_4[2U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[3U] 
        = __Vtemp_4[3U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[4U] 
        = (3U & __Vtemp_4[4U]);
    __VdfgRegularize_h6e95ff9d_0_35 = (1U & (IData)(
                                                    ((0U 
                                                      != 
                                                      (0x00000e02U 
                                                       & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[4U])) 
                                                     | (0U 
                                                        == 
                                                        (3U 
                                                         & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[6U] 
                                                            >> 4U))))));
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__half_insn 
        = (0x1fffffffU & ((IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__second_half)
                           ? (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)
                           : (IData)((vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                      >> 0x0000001dU))));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_mmu_fault 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__d_access_fault) 
           | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_page_fault));
    v1_tb__DOT__engine__DOT__core__DOT__c = ((0x30U 
                                              <= (0x0000003fU 
                                                  & (IData)(
                                                            (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                             >> 0x0000001dU))))
                                              ? vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__inputs
                                             [(0x0000000fU 
                                               & (IData)(
                                                         (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                          >> 0x0000001dU)))]
                                              : (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__temps
                                                 [(0x0000003fU 
                                                   & (IData)(
                                                             (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                              >> 0x0000001dU)))] 
                                                 & (- (IData)(
                                                              (0x2fU 
                                                               >= 
                                                               (0x0000003fU 
                                                                & (IData)(
                                                                          (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                                           >> 0x0000001dU))))))));
    vlSelfRef.v1_tb__DOT__dut__DOT__fifo_req_ready 
        = ((3U != (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state)) 
           & (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_active)
                ? (0U != (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_count))
                : (0U != (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_count))) 
              & (4U != (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state))));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_14 = (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[1U] 
                                                 & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U] 
                                                    >> 3U));
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__a 
        = ((0x30U <= (0x0000003fU & (IData)((vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                             >> 0x00000029U))))
            ? vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__inputs
           [(0x0000000fU & (IData)((vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                    >> 0x00000029U)))]
            : (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__temps
               [(0x0000003fU & (IData)((vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                        >> 0x00000029U)))] 
               & (- (IData)((0x2fU >= (0x0000003fU 
                                       & (IData)((vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                  >> 0x00000029U))))))));
    v1_tb__DOT__engine__DOT__core__DOT__b = ((0x30U 
                                              <= (0x0000003fU 
                                                  & (IData)(
                                                            (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                             >> 0x00000023U))))
                                              ? vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__inputs
                                             [(0x0000000fU 
                                               & (IData)(
                                                         (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                          >> 0x00000023U)))]
                                              : (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__temps
                                                 [(0x0000003fU 
                                                   & (IData)(
                                                             (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                              >> 0x00000023U)))] 
                                                 & (- (IData)(
                                                              (0x2fU 
                                                               >= 
                                                               (0x0000003fU 
                                                                & (IData)(
                                                                          (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                                           >> 0x00000023U))))))));
    if ((4U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[8U])) {
        __Vtemp_6[0U] = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[4U];
        __Vtemp_6[1U] = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[5U];
        __Vtemp_6[2U] = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[6U];
        __Vtemp_6[3U] = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[7U];
        __Vtemp_6[4U] = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[8U];
    } else {
        __Vtemp_6[0U] = 0U;
        __Vtemp_6[1U] = 0U;
        __Vtemp_6[2U] = 0U;
        __Vtemp_6[3U] = 0U;
        __Vtemp_6[4U] = 0U;
    }
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl[0U] 
        = __Vtemp_6[0U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl[1U] 
        = __Vtemp_6[1U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl[2U] 
        = __Vtemp_6[2U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl[3U] 
        = __Vtemp_6[3U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl[4U] 
        = (3U & __Vtemp_6[4U]);
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__rem_ge_div_w 
        = (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__rem_shift_w 
           >= (QData)((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__divisor_abs)));
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__read_idx 
        = (0x0000007fU & ((((IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__busy) 
                            & (0x9c00000000000000ULL 
                               == (0xfc00000000000000ULL 
                                   & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn))) 
                           & (2U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__stage)))
                           ? ((vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__vector_address 
                               + (0x000003fcU & ((IData)(
                                                         (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                          >> 0x00000010U)) 
                                                 << 2U))) 
                              >> 2U) : (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__idx)));
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__store_vector 
        = (IData)(((0x9c00000000000000ULL == (0xfc00000000000000ULL 
                                              & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)) 
                   & (IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__enabled)));
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__store_vector 
        = (IData)(((0x9c00000000000000ULL == (0xfc00000000000000ULL 
                                              & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)) 
                   & (IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__enabled)));
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__store_vector 
        = (IData)(((0x9c00000000000000ULL == (0xfc00000000000000ULL 
                                              & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)) 
                   & (IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__enabled)));
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__store_vector 
        = (IData)(((0x9c00000000000000ULL == (0xfc00000000000000ULL 
                                              & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)) 
                   & (IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__enabled)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__put 
        = ((IData)(v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__opcode_read_valid) 
           & ((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_killed)) 
              & ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_target) 
                 & (8U > (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_count)))));
    v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT____Vcellinp__u_normal__push 
        = ((IData)(v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__opcode_read_valid) 
           & ((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_target)) 
              & (~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_killed))));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_head 
        = (((0x63U == (IData)(__VdfgRegularize_h6e95ff9d_0_24)) 
            | (0x6fU == (IData)(__VdfgRegularize_h6e95ff9d_0_24))) 
           & (0U != (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_count)));
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__old[3U] 
        = __VdfgRegularize_h6e95ff9d_0_43;
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__host_word[3U] 
        = __VdfgRegularize_h6e95ff9d_0_43;
    vlSelfRef.v1_tb__DOT__ple_read = ((0x001000b0U 
                                       == (vlSelfRef.v1_tb__DOT__ra 
                                           >> 8U)) 
                                      & (IData)(vlSelfRef.v1_tb__DOT__rv));
    vlSelfRef.v1_tb__DOT__dut__DOT__ecall_m = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                >> 8U) 
                                               & (3U 
                                                  == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode)));
    if ((0x10000000U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])) {
        v1_tb__DOT__dut__DOT__u_csr__DOT__csr_wr_val 
            = (0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                              >> 0x0000000bU));
        vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__side_effect_none_rs 
            = (0U == (0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                     >> 0x0000000bU)));
    } else {
        v1_tb__DOT__dut__DOT__u_csr__DOT__csr_wr_val 
            = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[3U] 
                << 0x0000001fU) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[2U] 
                                   >> 1U));
        vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__side_effect_none_rs 
            = (0U == ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[3U] 
                       << 0x0000001fU) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[2U] 
                                          >> 1U)));
    }
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_access 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__store_valid) 
           | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__load_valid));
    vlSelfRef.v1_tb__DOT____Vcellinp__engine__addr 
        = (0x000000ffU & ((IData)(vlSelfRef.v1_tb__DOT__ple_write)
                           ? vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_address
                           : vlSelfRef.v1_tb__DOT__ra));
    if (vlSelfRef.v1_tb__DOT__engine__DOT__pending) {
        vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__wdata 
            = vlSelfRef.v1_tb__DOT__engine__DOT__saved_data;
        vlSelfRef.v1_tb__DOT__response_write = vlSelfRef.v1_tb__DOT__engine__DOT__saved_wr;
        vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr 
            = vlSelfRef.v1_tb__DOT__engine__DOT__saved_addr;
    } else {
        vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__wdata 
            = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_write_data;
        vlSelfRef.v1_tb__DOT__response_write = vlSelfRef.v1_tb__DOT__ple_write;
        vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr 
            = vlSelfRef.v1_tb__DOT____Vcellinp__engine__addr;
    }
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__div_signed 
        = ((0x1cU == (0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U] 
                                     >> 0x0000000eU))) 
           | (0x1eU == (0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U] 
                                       >> 0x0000000eU))));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_2 
        = ((0x00000200U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U])
            ? ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[3U] 
                << 0x0000000dU) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U] 
                                   >> 0x00000013U))
            : vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[0U]);
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1 
        = ((0x00000400U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U])
            ? ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U] 
                << 0x0000001dU) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[1U] 
                                   >> 3U)) : vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[1U]);
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__is_mul_op 
        = ((8U == (0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U] 
                                  >> 0x0000000eU))) 
           | ((6U == (7U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U] 
                            >> 0x00000010U))) | (9U 
                                                 == 
                                                 (0x0000001fU 
                                                  & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U] 
                                                     >> 0x0000000eU)))));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__early_branch_valid 
        = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[1U] 
            & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[8U] 
               >> 3U)) & (~ (IData)(__VdfgRegularize_h6e95ff9d_0_35)));
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__old[1U] 
        = v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__feed;
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__host_word[1U] 
        = v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__feed;
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__old[2U] 
        = v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__feed;
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__host_word[2U] 
        = v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__feed;
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__old[0U] 
        = v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__feed;
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__host_word[0U] 
        = v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__feed;
    vlSelfRef.v1_tb__DOT__dut__DOT__d_pf = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__data_fault_misaligned) 
                                            | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_mmu_fault));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_15 = (1U 
                                                 & (~ 
                                                    ((~ (IData)(
                                                                ((0U 
                                                                  != 
                                                                  (0x00000e02U 
                                                                   & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[4U])) 
                                                                 | (0U 
                                                                    == 
                                                                    (3U 
                                                                     & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[6U] 
                                                                        >> 4U)))))) 
                                                     & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_14))));
    if ((0x28U == (0x0000003fU & (IData)((vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                          >> 0x0000003aU))))) {
        __VdfgRegularize_h6e95ff9d_0_9 = ((0x30U <= 
                                           (0x0000003fU 
                                            & (IData)(
                                                      (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                       >> 6U))))
                                           ? vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__inputs
                                          [(0x0000000fU 
                                            & (IData)(
                                                      (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                       >> 6U)))]
                                           : (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__temps
                                              [(0x0000003fU 
                                                & (IData)(
                                                          (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                           >> 6U)))] 
                                              & (- (IData)(
                                                           (0x2fU 
                                                            >= 
                                                            (0x0000003fU 
                                                             & (IData)(
                                                                       (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                                        >> 6U))))))));
        __VdfgRegularize_h6e95ff9d_0_8 = ((0x30U <= 
                                           (0x0000003fU 
                                            & (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)))
                                           ? vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__inputs
                                          [(0x0000000fU 
                                            & (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn))]
                                           : (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__temps
                                              [(0x0000003fU 
                                                & (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn))] 
                                              & (- (IData)(
                                                           (0x2fU 
                                                            >= 
                                                            (0x0000003fU 
                                                             & (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)))))));
    } else {
        __VdfgRegularize_h6e95ff9d_0_9 = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__a;
        __VdfgRegularize_h6e95ff9d_0_8 = v1_tb__DOT__engine__DOT__core__DOT__b;
    }
    if ((0x27U == (0x0000003fU & (IData)((vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                          >> 0x0000003aU))))) {
        v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1 
            = (0x0000003fU & (IData)((vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                      >> 0x00000029U)));
        v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1 
            = (0x0000003fU & (IData)((vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                      >> 0x00000029U)));
        v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2 
            = v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__feed;
        v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3 
            = ((0U == vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__cursor)
                ? (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__inputs[0U] 
                   << 0x00000010U) : vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__previous);
        v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2 
            = __VdfgRegularize_h6e95ff9d_0_43;
        v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2 
            = v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__feed;
        v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2 
            = v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__feed;
        v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3 
            = v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__feed;
        v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3 
            = v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__feed;
        v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3 
            = v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__feed;
    } else {
        if ((0x28U == (0x0000003fU & (IData)((vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                              >> 0x0000003aU))))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1 
                = (0x0000003fU & (IData)((vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                          >> 0x00000017U)));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1 
                = (0x0000003fU & (v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__half_insn 
                                  >> 0x00000017U));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2 
                = ((0x30U <= (0x0000003fU & (v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__half_insn 
                                             >> 6U)))
                    ? vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__inputs
                   [(0x0000000fU & (v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__half_insn 
                                    >> 6U))] : (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__temps
                                                [(0x0000003fU 
                                                  & (v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__half_insn 
                                                     >> 6U))] 
                                                & (- (IData)(
                                                             (0x2fU 
                                                              >= 
                                                              (0x0000003fU 
                                                               & (v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__half_insn 
                                                                  >> 6U)))))));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3 
                = ((0x30U <= (0x0000003fU & v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__half_insn))
                    ? vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__inputs
                   [(0x0000000fU & v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__half_insn)]
                    : (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__temps
                       [(0x0000003fU & v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__half_insn)] 
                       & (- (IData)((0x2fU >= (0x0000003fU 
                                               & v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__half_insn))))));
        } else {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1 
                = (0x0000003fU & (IData)((vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                          >> 0x0000003aU)));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1 
                = (0x0000003fU & (IData)((vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                          >> 0x0000003aU)));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2 
                = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__a;
            v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3 
                = v1_tb__DOT__engine__DOT__core__DOT__b;
        }
        v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2 
            = __VdfgRegularize_h6e95ff9d_0_9;
        v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2 
            = __VdfgRegularize_h6e95ff9d_0_9;
        v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2 
            = __VdfgRegularize_h6e95ff9d_0_9;
        v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3 
            = __VdfgRegularize_h6e95ff9d_0_8;
        v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3 
            = __VdfgRegularize_h6e95ff9d_0_8;
        v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3 
            = __VdfgRegularize_h6e95ff9d_0_8;
    }
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_done 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_pending) 
           & ((0x00000040U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl[0U])
               ? (IData)(vlSelfRef.v1_tb__DOT__wrdy)
               : (IData)(vlSelfRef.v1_tb__DOT__drdy)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_0 = (IData)(
                                                       (0x02000033U 
                                                        == 
                                                        (0xfe00007fU 
                                                         & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_7 = ((0x6fU 
                                                 == 
                                                 (0x0000007fU 
                                                  & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                                | (0x67U 
                                                   == 
                                                   (0x0000007fU 
                                                    & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_19 = ((0x13U 
                                                  == 
                                                  (0x0000007fU 
                                                   & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                                 | (3U 
                                                    == 
                                                    (0x0000007fU 
                                                     & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_20 = ((0x37U 
                                                  == 
                                                  (0x0000007fU 
                                                   & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                                 | (0x17U 
                                                    == 
                                                    (0x0000007fU 
                                                     & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_21 = ((0x00000010U 
                                                  & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                     >> 0x0000001aU)) 
                                                 | ((8U 
                                                     & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                        >> 0x00000016U)) 
                                                    | (7U 
                                                       & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                          >> 0x0000000cU))));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_30 = ((0U 
                                                  == 
                                                  (7U 
                                                   & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                      >> 0x0000000cU))) 
                                                 | ((1U 
                                                     == 
                                                     (7U 
                                                      & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                         >> 0x0000000cU))) 
                                                    | (2U 
                                                       == 
                                                       (7U 
                                                        & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                           >> 0x0000000cU)))));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_31 = (IData)(
                                                        (0U 
                                                         == 
                                                         (0xbe000000U 
                                                          & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_pulp 
        = ((0x8000007bU == (0xfe00707fU & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
           | (0x9000107bU == (0xfe00707fU & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__rol16 
        = (IData)((0x0000000bU == (0xfff0707fU & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csrrw 
        = (IData)((0x00001073U == (0x0000707fU & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csrrs 
        = (IData)((0x00002073U == (0x0000707fU & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csrrc 
        = (IData)((0x00003073U == (0x0000707fU & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csrrwi 
        = (IData)((0x00005073U == (0x0000707fU & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csrrsi 
        = (IData)((0x00006073U == (0x0000707fU & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csrrci 
        = (IData)((0x00007073U == (0x0000707fU & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1 = (IData)(
                                                       (0x00000073U 
                                                        == 
                                                        (0x0000707fU 
                                                         & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)));
    __VdfgRegularize_h6e95ff9d_0_6 = (IData)((0x0000000bU 
                                              == (0xfe00007fU 
                                                  & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__put 
        = ((0x10U > (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_count)) 
           & (IData)(v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT____Vcellinp__u_normal__push));
    if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_head) {
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_pc 
            = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_pc;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_data 
            = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__words
            [vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__rd];
    } else {
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_pc 
            = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__opcode_read_pc;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_data 
            = vlSelfRef.v1_tb__DOT__pd;
    }
    vlSelfRef.v1_tb__DOT____Vcellinp__engine__valid 
        = ((IData)(vlSelfRef.v1_tb__DOT__ple_write) 
           | (IData)(vlSelfRef.v1_tb__DOT__ple_read));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__newv 
        = ((0U == (3U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                         >> 0x0000001dU))) ? v1_tb__DOT__dut__DOT__u_csr__DOT__csr_wr_val
            : ((1U == (3U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                             >> 0x0000001dU))) ? ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__side_effect_none_rs)
                                                   ? vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[0U]
                                                   : 
                                                  (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[0U] 
                                                   | v1_tb__DOT__dut__DOT__u_csr__DOT__csr_wr_val))
                : ((2U == (3U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                 >> 0x0000001dU))) ? 
                   ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__side_effect_none_rs)
                     ? vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[0U]
                     : ((~ v1_tb__DOT__dut__DOT__u_csr__DOT__csr_wr_val) 
                        & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[0U]))
                    : vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[0U])));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_11 = ((0x0000fffeU 
                                                  & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1 
                                                     << 1U)) 
                                                 | (1U 
                                                    & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1 
                                                       >> 0x0000000fU)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_12 = ((0x0000fffeU 
                                                  & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1 
                                                     >> 0x0000000fU)) 
                                                 | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1 
                                                    >> 0x0000001fU));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__dividend_is_neg 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__div_signed) 
           & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1 
              >> 0x0000001fU));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_13 = (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1 
                                                 ^ vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_2);
    if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__early_branch_valid) {
        __Vtemp_8[0U] = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[5U] 
                          << 0x0000001fU) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[4U] 
                                             >> 1U));
        __Vtemp_8[1U] = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[6U] 
                          << 0x0000001fU) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[5U] 
                                             >> 1U));
        __Vtemp_8[2U] = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[7U] 
                          << 0x0000001fU) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[6U] 
                                             >> 1U));
        __Vtemp_8[3U] = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[8U] 
                          << 0x0000001fU) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[7U] 
                                             >> 1U));
        __Vtemp_8[4U] = (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[8U] 
                         >> 1U);
    } else {
        __Vtemp_8[0U] = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U];
        __Vtemp_8[1U] = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[1U];
        __Vtemp_8[2U] = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[2U];
        __Vtemp_8[3U] = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[3U];
        __Vtemp_8[4U] = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[4U];
    }
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__pc_update_ctrl[0U] 
        = __Vtemp_8[0U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__pc_update_ctrl[1U] 
        = __Vtemp_8[1U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__pc_update_ctrl[2U] 
        = __Vtemp_8[2U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__pc_update_ctrl[3U] 
        = __Vtemp_8[3U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__pc_update_ctrl[4U] 
        = (3U & __Vtemp_8[4U]);
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__stored 
        = ((1U & ((~ (0U != v1_tb__DOT__engine__DOT__core__DOT__b)) 
                  & (IData)((vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                             >> 0x00000022U)))) ? vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__old
           [(3U & (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn))]
            : vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__a);
    vlSelfRef.v1_tb__DOT__dut__DOT__d_pf_event = ((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__fault_seen)) 
                                                  & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__d_pf));
    __VdfgRegularize_h6e95ff9d_0_36 = ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_15) 
                                       & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U] 
                                          >> 3U));
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__mask 
        = VL_SHIFTR_III(32,32,32, 0xffffffffU, ((IData)(0x0000001fU) 
                                                - (0x0000001fU 
                                                   & (v1_tb__DOT__engine__DOT__core__DOT__c 
                                                      >> 5U))));
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__byte_lane = 0U;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__half_lane = 0U;
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5 = 0U;
    if (((((((((0U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1)) 
               | (1U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) 
              | (2U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) 
             | (3U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) 
            | (4U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) 
           | (5U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) 
          | (6U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) 
         | (7U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1)))) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5 
            = ((0U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))
                ? v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2
                : ((1U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))
                    ? (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2 
                       & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)
                    : ((2U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))
                        ? (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2 
                           | v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)
                        : ((3U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))
                            ? (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2 
                               ^ v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)
                            : ((4U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))
                                ? (~ v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2)
                                : ((5U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))
                                    ? (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2 
                                       & (~ v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3))
                                    : ((6U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))
                                        ? (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2 
                                           | (~ v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3))
                                        : (~ (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2 
                                              ^ v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)))))))));
    } else if (((((((((8U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1)) 
                      | (9U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) 
                     | (0x0aU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) 
                    | (0x0bU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) 
                   | (0x0cU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) 
                  | (0x0dU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) 
                 | (0x0eU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) 
                | (0x0fU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1)))) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5 
            = ((8U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))
                ? (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2 
                   + v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)
                : ((9U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))
                    ? (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2 
                       - v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)
                    : ((0x0aU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))
                        ? VL_SHIFTL_III(32,32,32, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)
                        : ((0x0bU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))
                            ? VL_SHIFTR_III(32,32,32, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)
                            : ((0x0cU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))
                                ? VL_SHIFTRS_III(32,32,32, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)
                                : ((0x0dU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))
                                    ? ((v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2 
                                        << (0x0000001fU 
                                            & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)) 
                                       | VL_SHIFTR_III(32,32,32, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2, 
                                                       (0x0000001fU 
                                                        & ((IData)(0x00000020U) 
                                                           - 
                                                           (0x0000001fU 
                                                            & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)))))
                                    : ((0x0eU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))
                                        ? ((v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2 
                                            >> (0x0000001fU 
                                                & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)) 
                                           | VL_SHIFTL_III(32,32,32, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2, 
                                                           (0x0000001fU 
                                                            & ((IData)(0x00000020U) 
                                                               - 
                                                               (0x0000001fU 
                                                                & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)))))
                                        : (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2 
                                           == v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3))))))));
    } else if (((((((((0x10U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1)) 
                      | (0x11U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) 
                     | (0x12U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) 
                    | (0x13U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) 
                   | (0x14U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) 
                  | (0x15U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) 
                 | (0x16U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) 
                | (0x17U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1)))) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5 
            = ((0x10U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))
                ? (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2 
                   != v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)
                : ((0x11U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))
                    ? VL_LTS_III(32, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)
                    : ((0x12U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))
                        ? (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2 
                           < v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)
                        : ((0x13U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))
                            ? ((0U != v1_tb__DOT__engine__DOT__core__DOT__c)
                                ? v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3
                                : v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2)
                            : ((0x14U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))
                                ? ((v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2 
                                    & (~ v1_tb__DOT__engine__DOT__core__DOT__c)) 
                                   | (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3 
                                      & v1_tb__DOT__engine__DOT__core__DOT__c))
                                : ((0x15U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))
                                    ? (1U & (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2 
                                             >> (0x0000000fU 
                                                 & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)))
                                    : ((0x16U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))
                                        ? ((v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2 
                                            >> (0x0000001fU 
                                                & v1_tb__DOT__engine__DOT__core__DOT__c)) 
                                           & v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__mask)
                                        : ((v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2 
                                            & (~ (v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__mask 
                                                  << 
                                                  (0x0000001fU 
                                                   & v1_tb__DOT__engine__DOT__core__DOT__c)))) 
                                           | ((v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3 
                                               & v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__mask) 
                                              << (0x0000001fU 
                                                  & v1_tb__DOT__engine__DOT__core__DOT__c))))))))));
    } else if ((((0x18U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1)) 
                 || (0x19U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) 
                || (0x1cU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1)))) {
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__byte_lane 
            = (0x000000ffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2);
        if ((0x18U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) {
            vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5 
                = ((0xffffff00U & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5) 
                   | (0x000000ffU & ((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__byte_lane) 
                                     + v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)));
        } else if ((0x19U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) {
            vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5 
                = ((0xffffff00U & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5) 
                   | (0x000000ffU & ((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__byte_lane) 
                                     - v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)));
        } else if ((0x1cU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) {
            vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5 
                = ((0xffffff00U & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5) 
                   | (0x000000ffU & (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__byte_lane) 
                                      << (7U & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)) 
                                     | VL_SHIFTR_III(8,8,32, (IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__byte_lane), 
                                                     ((IData)(8U) 
                                                      - 
                                                      (7U 
                                                       & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3))))));
        }
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__byte_lane 
            = (0x000000ffU & (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2 
                              >> 8U));
        if ((0x18U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) {
            vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5 
                = ((0xffff00ffU & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5) 
                   | (0x0000ff00U & (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__byte_lane) 
                                      + (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3 
                                         >> 8U)) << 8U)));
        } else if ((0x19U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) {
            vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5 
                = ((0xffff00ffU & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5) 
                   | (0x0000ff00U & (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__byte_lane) 
                                      - (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3 
                                         >> 8U)) << 8U)));
        } else if ((0x1cU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) {
            vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5 
                = ((0xffff00ffU & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5) 
                   | (0x0000ff00U & ((((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__byte_lane) 
                                       << (7U & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)) 
                                      | VL_SHIFTR_III(8,8,32, (IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__byte_lane), 
                                                      ((IData)(8U) 
                                                       - 
                                                       (7U 
                                                        & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)))) 
                                     << 8U)));
        }
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__byte_lane 
            = (0x000000ffU & (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2 
                              >> 0x10U));
        if ((0x18U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) {
            vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5 
                = ((0xff00ffffU & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5) 
                   | (0x00ff0000U & (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__byte_lane) 
                                      + (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3 
                                         >> 0x10U)) 
                                     << 0x00000010U)));
        } else if ((0x19U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) {
            vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5 
                = ((0xff00ffffU & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5) 
                   | (0x00ff0000U & (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__byte_lane) 
                                      - (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3 
                                         >> 0x10U)) 
                                     << 0x00000010U)));
        } else if ((0x1cU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) {
            vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5 
                = ((0xff00ffffU & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5) 
                   | (0x00ff0000U & ((((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__byte_lane) 
                                       << (7U & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)) 
                                      | VL_SHIFTR_III(8,8,32, (IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__byte_lane), 
                                                      ((IData)(8U) 
                                                       - 
                                                       (7U 
                                                        & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)))) 
                                     << 0x00000010U)));
        }
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__byte_lane 
            = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2 
               >> 0x18U);
        if ((0x18U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) {
            vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5 
                = ((0x00ffffffU & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5) 
                   | (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__byte_lane) 
                       + (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3 
                          >> 0x18U)) << 0x00000018U));
        } else if ((0x19U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) {
            vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5 
                = ((0x00ffffffU & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5) 
                   | (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__byte_lane) 
                       - (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3 
                          >> 0x18U)) << 0x00000018U));
        } else if ((0x1cU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) {
            vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5 
                = ((0x00ffffffU & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5) 
                   | ((((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__byte_lane) 
                        << (7U & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)) 
                       | VL_SHIFTR_III(8,8,32, (IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__byte_lane), 
                                       ((IData)(8U) 
                                        - (7U & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)))) 
                      << 0x00000018U));
        }
    } else if ((((0x1aU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1)) 
                 || (0x1bU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) 
                || (0x1dU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1)))) {
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__half_lane 
            = (0x0000ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2);
        if ((0x1aU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) {
            vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5 
                = ((0xffff0000U & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5) 
                   | (0x0000ffffU & ((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__half_lane) 
                                     + v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)));
        } else if ((0x1bU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) {
            vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5 
                = ((0xffff0000U & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5) 
                   | (0x0000ffffU & ((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__half_lane) 
                                     - v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)));
        } else if ((0x1dU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) {
            vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5 
                = ((0xffff0000U & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5) 
                   | (0x0000ffffU & (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__half_lane) 
                                      << (0x0000000fU 
                                          & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)) 
                                     | VL_SHIFTR_III(16,16,32, (IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__half_lane), 
                                                     ((IData)(0x00000010U) 
                                                      - 
                                                      (0x0000000fU 
                                                       & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3))))));
        }
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__half_lane 
            = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2 
               >> 0x10U);
        if ((0x1aU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) {
            vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5 
                = ((0x0000ffffU & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5) 
                   | (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__half_lane) 
                       + (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3 
                          >> 0x10U)) << 0x00000010U));
        } else if ((0x1bU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) {
            vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5 
                = ((0x0000ffffU & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5) 
                   | (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__half_lane) 
                       - (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3 
                          >> 0x10U)) << 0x00000010U));
        } else if ((0x1dU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) {
            vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5 
                = ((0x0000ffffU & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5) 
                   | ((((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__half_lane) 
                        << (0x0000000fU & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)) 
                       | VL_SHIFTR_III(16,16,32, (IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__DOT__half_lane), 
                                       ((IData)(0x00000010U) 
                                        - (0x0000000fU 
                                           & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)))) 
                      << 0x00000010U));
        }
    } else if ((0x1eU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5 
            = ((v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3 
                << 0x00000010U) | (0x0000ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2));
    } else if ((0x1fU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5 
            = ((1U & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3)
                ? (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2 
                   >> 0x10U) : (0x0000ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2));
    } else if ((0x20U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5 
            = ((0xffff0000U & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5) 
               | (0x0000ffffU & (((0x0000fffeU & (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2 
                                                  << 1U)) 
                                  | (1U & (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2 
                                           >> 0x0fU))) 
                                 + (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber3 
                                    >> 0x10U))));
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5 
            = ((0x0000ffffU & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5) 
               | ((((0x0000fffeU & (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2 
                                    >> 0x0000000fU)) 
                    | (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2 
                       >> 0x1fU)) + v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2) 
                  << 0x00000010U));
    } else {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5 
            = ((0x21U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber1))
                ? (1U & VL_REDXOR_32(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__0__KET____DOT__alu____pinNumber2))
                : 0U);
    }
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__load_done 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__load_valid) 
           & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_done));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__store_done 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__store_valid) 
           & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_done));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_32 = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csrrw) 
                                                 | ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csrrc) 
                                                    | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csrrs)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csri 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csrrwi) 
           | ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csrrsi) 
              | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csrrci)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_sret_w 
        = ((0x0102U == (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                        >> 0x00000014U)) & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_mret_w 
        = ((0x0302U == (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                        >> 0x00000014U)) & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_sfence_vma_w 
        = ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1) 
           & (0x12000000U == (0xfe000f80U & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__add16 
        = (IData)(((0x00001000U == (0x00007000U & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                   & (IData)(__VdfgRegularize_h6e95ff9d_0_6)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__chain16 
        = (IData)(((0x00002000U == (0x00007000U & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                   & (IData)(__VdfgRegularize_h6e95ff9d_0_6)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__lut4 
        = (IData)(((0x00003000U == (0x00007000U & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                   & (IData)(__VdfgRegularize_h6e95ff9d_0_6)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_29 = ((0x6fU 
                                                  == 
                                                  (0x0000007fU 
                                                   & vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_data))
                                                  ? 
                                                 ((((0x00000ffeU 
                                                     & ((- (IData)(
                                                                   (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_data 
                                                                    >> 0x0000001fU))) 
                                                        << 1U)) 
                                                    | (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_data 
                                                       >> 0x0000001fU)) 
                                                   << 0x00000013U) 
                                                  | ((0x0007f800U 
                                                      & (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_data 
                                                         >> 1U)) 
                                                     | ((0x00000400U 
                                                         & (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_data 
                                                            >> 0x0000000aU)) 
                                                        | (0x000003ffU 
                                                           & (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_data 
                                                              >> 0x00000015U)))))
                                                  : 
                                                 ((0x7ffff000U 
                                                   & ((- (IData)(
                                                                 (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_data 
                                                                  >> 0x0000001fU))) 
                                                      << 0x0000000cU)) 
                                                  | ((((2U 
                                                        & (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_data 
                                                           >> 0x0000001eU)) 
                                                       | (1U 
                                                          & (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_data 
                                                             >> 7U))) 
                                                      << 0x0000000aU) 
                                                     | ((0x000003f0U 
                                                         & (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_data 
                                                            >> 0x00000015U)) 
                                                        | (0x0000000fU 
                                                           & (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_data 
                                                              >> 8U))))));
    vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__valid 
        = ((IData)(vlSelfRef.v1_tb__DOT__engine__DOT__pending) 
           | (IData)(vlSelfRef.v1_tb__DOT____Vcellinp__engine__valid));
    vlSelfRef.v1_tb__DOT__ple_data = ((0U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))
                                       ? 0x504c4531U
                                       : ((4U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))
                                           ? 1U : (
                                                   (8U 
                                                    == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))
                                                    ? 4U
                                                    : 
                                                   ((0x10U 
                                                     == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))
                                                     ? 
                                                    (((0U 
                                                       != vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__error) 
                                                      << 1U) 
                                                     | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_45))
                                                     : 
                                                    ((0x24U 
                                                      == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))
                                                      ? vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__outputs
                                                     [
                                                     (0x0000000fU 
                                                      & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__output_addr)]
                                                      : 
                                                     ((0x34U 
                                                       == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))
                                                       ? vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__host_word
                                                      [
                                                      (3U 
                                                       & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__state_addr)]
                                                       : 
                                                      ((0x38U 
                                                        == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))
                                                        ? vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__ticks
                                                        : 
                                                       ((0x3cU 
                                                         == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))
                                                         ? vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__cycles
                                                         : 
                                                        ((0x40U 
                                                          == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))
                                                          ? vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__active
                                                          : 
                                                         (((0x48U 
                                                            == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))
                                                            ? vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__error
                                                            : 
                                                           (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__accesses 
                                                            & (- (IData)(
                                                                         (0x4cU 
                                                                          == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr)))))) 
                                                          & (- (IData)(
                                                                       (0x44U 
                                                                        != (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))))))))))))));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__pc_update_valid 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__early_branch_valid) 
           | (IData)(__VdfgRegularize_h6e95ff9d_0_36));
    vlSelfRef.v1_tb__DOT__dut__DOT__execute_task_busy 
        = (IData)((((((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[5U] 
                       | vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[7U]) 
                      | vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[8U]) 
                     >> 2U) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[8U] 
                               >> 3U)) | (IData)(__VdfgRegularize_h6e95ff9d_0_36)));
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__results[0U] 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__mask 
        = VL_SHIFTR_III(32,32,32, 0xffffffffU, ((IData)(0x0000001fU) 
                                                - (0x0000001fU 
                                                   & (v1_tb__DOT__engine__DOT__core__DOT__c 
                                                      >> 5U))));
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__byte_lane = 0U;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__half_lane = 0U;
    v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 = 0U;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__mask 
        = VL_SHIFTR_III(32,32,32, 0xffffffffU, ((IData)(0x0000001fU) 
                                                - (0x0000001fU 
                                                   & (v1_tb__DOT__engine__DOT__core__DOT__c 
                                                      >> 5U))));
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__byte_lane = 0U;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__half_lane = 0U;
    v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 = 0U;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__mask 
        = VL_SHIFTR_III(32,32,32, 0xffffffffU, ((IData)(0x0000001fU) 
                                                - (0x0000001fU 
                                                   & (v1_tb__DOT__engine__DOT__core__DOT__c 
                                                      >> 5U))));
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__byte_lane = 0U;
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__half_lane = 0U;
    v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 = 0U;
    if (((((((((0U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1)) 
               | (1U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) 
              | (2U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) 
             | (3U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) 
            | (4U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) 
           | (5U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) 
          | (6U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) 
         | (7U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1)))) {
        if ((0U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2;
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2;
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2;
        } else if ((1U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2 
                   & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3);
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2 
                   & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3);
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2 
                   & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3);
        } else if ((2U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2 
                   | v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3);
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2 
                   | v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3);
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2 
                   | v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3);
        } else if ((3U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2 
                   ^ v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3);
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2 
                   ^ v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3);
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2 
                   ^ v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3);
        } else if ((4U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = (~ v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2);
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = (~ v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2);
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = (~ v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2);
        } else if ((5U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2 
                   & (~ v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2 
                   & (~ v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2 
                   & (~ v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3));
        } else if ((6U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2 
                   | (~ v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2 
                   | (~ v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2 
                   | (~ v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3));
        } else {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = (~ (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2 
                      ^ v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = (~ (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2 
                      ^ v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = (~ (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2 
                      ^ v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3));
        }
    } else if (((((((((8U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1)) 
                      | (9U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) 
                     | (0x0aU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) 
                    | (0x0bU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) 
                   | (0x0cU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) 
                  | (0x0dU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) 
                 | (0x0eU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) 
                | (0x0fU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1)))) {
        if ((8U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2 
                   + v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3);
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2 
                   + v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3);
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2 
                   + v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3);
        } else if ((9U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2 
                   - v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3);
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2 
                   - v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3);
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2 
                   - v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3);
        } else if ((0x0aU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = VL_SHIFTL_III(32,32,32, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3);
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = VL_SHIFTL_III(32,32,32, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3);
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = VL_SHIFTL_III(32,32,32, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3);
        } else if ((0x0bU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = VL_SHIFTR_III(32,32,32, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3);
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = VL_SHIFTR_III(32,32,32, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3);
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = VL_SHIFTR_III(32,32,32, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3);
        } else if ((0x0cU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = VL_SHIFTRS_III(32,32,32, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3);
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = VL_SHIFTRS_III(32,32,32, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3);
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = VL_SHIFTRS_III(32,32,32, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3);
        } else if ((0x0dU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = ((v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2 
                    << (0x0000001fU & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3)) 
                   | VL_SHIFTR_III(32,32,32, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2, 
                                   (0x0000001fU & ((IData)(0x00000020U) 
                                                   - 
                                                   (0x0000001fU 
                                                    & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3)))));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = ((v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2 
                    << (0x0000001fU & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3)) 
                   | VL_SHIFTR_III(32,32,32, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2, 
                                   (0x0000001fU & ((IData)(0x00000020U) 
                                                   - 
                                                   (0x0000001fU 
                                                    & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3)))));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = ((v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2 
                    << (0x0000001fU & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3)) 
                   | VL_SHIFTR_III(32,32,32, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2, 
                                   (0x0000001fU & ((IData)(0x00000020U) 
                                                   - 
                                                   (0x0000001fU 
                                                    & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3)))));
        } else if ((0x0eU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = ((v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2 
                    >> (0x0000001fU & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3)) 
                   | VL_SHIFTL_III(32,32,32, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2, 
                                   (0x0000001fU & ((IData)(0x00000020U) 
                                                   - 
                                                   (0x0000001fU 
                                                    & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3)))));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = ((v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2 
                    >> (0x0000001fU & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3)) 
                   | VL_SHIFTL_III(32,32,32, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2, 
                                   (0x0000001fU & ((IData)(0x00000020U) 
                                                   - 
                                                   (0x0000001fU 
                                                    & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3)))));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = ((v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2 
                    >> (0x0000001fU & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3)) 
                   | VL_SHIFTL_III(32,32,32, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2, 
                                   (0x0000001fU & ((IData)(0x00000020U) 
                                                   - 
                                                   (0x0000001fU 
                                                    & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3)))));
        } else {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2 
                   == v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3);
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2 
                   == v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3);
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2 
                   == v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3);
        }
    } else if (((((((((0x10U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1)) 
                      | (0x11U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) 
                     | (0x12U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) 
                    | (0x13U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) 
                   | (0x14U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) 
                  | (0x15U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) 
                 | (0x16U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) 
                | (0x17U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1)))) {
        if ((0x10U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2 
                   != v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3);
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2 
                   != v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3);
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2 
                   != v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3);
        } else if ((0x11U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = VL_LTS_III(32, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3);
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = VL_LTS_III(32, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3);
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = VL_LTS_III(32, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2, v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3);
        } else if ((0x12U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2 
                   < v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3);
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2 
                   < v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3);
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2 
                   < v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3);
        } else if ((0x13U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            if ((0U != v1_tb__DOT__engine__DOT__core__DOT__c)) {
                v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                    = v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3;
                v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                    = v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3;
                v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                    = v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3;
            } else {
                v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                    = v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2;
                v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                    = v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2;
                v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                    = v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2;
            }
        } else if ((0x14U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = ((v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2 
                    & (~ v1_tb__DOT__engine__DOT__core__DOT__c)) 
                   | (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3 
                      & v1_tb__DOT__engine__DOT__core__DOT__c));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = ((v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2 
                    & (~ v1_tb__DOT__engine__DOT__core__DOT__c)) 
                   | (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3 
                      & v1_tb__DOT__engine__DOT__core__DOT__c));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = ((v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2 
                    & (~ v1_tb__DOT__engine__DOT__core__DOT__c)) 
                   | (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3 
                      & v1_tb__DOT__engine__DOT__core__DOT__c));
        } else if ((0x15U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = (1U & (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2 
                         >> (0x0000000fU & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3)));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = (1U & (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2 
                         >> (0x0000000fU & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3)));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = (1U & (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2 
                         >> (0x0000000fU & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3)));
        } else if ((0x16U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = ((v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2 
                    >> (0x0000001fU & v1_tb__DOT__engine__DOT__core__DOT__c)) 
                   & v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__mask);
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = ((v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2 
                    >> (0x0000001fU & v1_tb__DOT__engine__DOT__core__DOT__c)) 
                   & v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__mask);
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = ((v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2 
                    >> (0x0000001fU & v1_tb__DOT__engine__DOT__core__DOT__c)) 
                   & v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__mask);
        } else {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = ((v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2 
                    & (~ (v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__mask 
                          << (0x0000001fU & v1_tb__DOT__engine__DOT__core__DOT__c)))) 
                   | ((v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3 
                       & v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__mask) 
                      << (0x0000001fU & v1_tb__DOT__engine__DOT__core__DOT__c)));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = ((v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2 
                    & (~ (v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__mask 
                          << (0x0000001fU & v1_tb__DOT__engine__DOT__core__DOT__c)))) 
                   | ((v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3 
                       & v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__mask) 
                      << (0x0000001fU & v1_tb__DOT__engine__DOT__core__DOT__c)));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = ((v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2 
                    & (~ (v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__mask 
                          << (0x0000001fU & v1_tb__DOT__engine__DOT__core__DOT__c)))) 
                   | ((v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3 
                       & v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__mask) 
                      << (0x0000001fU & v1_tb__DOT__engine__DOT__core__DOT__c)));
        }
    } else if ((((0x18U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1)) 
                 || (0x19U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) 
                || (0x1cU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1)))) {
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__byte_lane 
            = (0x000000ffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2);
        if ((0x18U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = ((0xffffff00U & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5) 
                   | (0x000000ffU & ((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__byte_lane) 
                                     + v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3)));
        } else if ((0x19U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = ((0xffffff00U & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5) 
                   | (0x000000ffU & ((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__byte_lane) 
                                     - v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3)));
        } else if ((0x1cU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = ((0xffffff00U & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5) 
                   | (0x000000ffU & (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__byte_lane) 
                                      << (7U & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3)) 
                                     | VL_SHIFTR_III(8,8,32, (IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__byte_lane), 
                                                     ((IData)(8U) 
                                                      - 
                                                      (7U 
                                                       & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3))))));
        }
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__byte_lane 
            = (0x000000ffU & (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2 
                              >> 8U));
        if ((0x18U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = ((0xffff00ffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5) 
                   | (0x0000ff00U & (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__byte_lane) 
                                      + (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3 
                                         >> 8U)) << 8U)));
        } else if ((0x19U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = ((0xffff00ffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5) 
                   | (0x0000ff00U & (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__byte_lane) 
                                      - (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3 
                                         >> 8U)) << 8U)));
        } else if ((0x1cU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = ((0xffff00ffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5) 
                   | (0x0000ff00U & ((((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__byte_lane) 
                                       << (7U & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3)) 
                                      | VL_SHIFTR_III(8,8,32, (IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__byte_lane), 
                                                      ((IData)(8U) 
                                                       - 
                                                       (7U 
                                                        & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3)))) 
                                     << 8U)));
        }
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__byte_lane 
            = (0x000000ffU & (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2 
                              >> 0x10U));
        if ((0x18U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = ((0xff00ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5) 
                   | (0x00ff0000U & (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__byte_lane) 
                                      + (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3 
                                         >> 0x10U)) 
                                     << 0x00000010U)));
        } else if ((0x19U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = ((0xff00ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5) 
                   | (0x00ff0000U & (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__byte_lane) 
                                      - (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3 
                                         >> 0x10U)) 
                                     << 0x00000010U)));
        } else if ((0x1cU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = ((0xff00ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5) 
                   | (0x00ff0000U & ((((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__byte_lane) 
                                       << (7U & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3)) 
                                      | VL_SHIFTR_III(8,8,32, (IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__byte_lane), 
                                                      ((IData)(8U) 
                                                       - 
                                                       (7U 
                                                        & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3)))) 
                                     << 0x00000010U)));
        }
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__byte_lane 
            = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2 
               >> 0x18U);
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__byte_lane 
            = (0x000000ffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2);
        if ((0x18U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = ((0x00ffffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5) 
                   | (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__byte_lane) 
                       + (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3 
                          >> 0x18U)) << 0x00000018U));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = ((0xffffff00U & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5) 
                   | (0x000000ffU & ((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__byte_lane) 
                                     + v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3)));
        } else if ((0x19U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = ((0x00ffffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5) 
                   | (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__byte_lane) 
                       - (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3 
                          >> 0x18U)) << 0x00000018U));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = ((0xffffff00U & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5) 
                   | (0x000000ffU & ((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__byte_lane) 
                                     - v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3)));
        } else if ((0x1cU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = ((0x00ffffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5) 
                   | ((((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__byte_lane) 
                        << (7U & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3)) 
                       | VL_SHIFTR_III(8,8,32, (IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__byte_lane), 
                                       ((IData)(8U) 
                                        - (7U & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3)))) 
                      << 0x00000018U));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = ((0xffffff00U & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5) 
                   | (0x000000ffU & (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__byte_lane) 
                                      << (7U & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3)) 
                                     | VL_SHIFTR_III(8,8,32, (IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__byte_lane), 
                                                     ((IData)(8U) 
                                                      - 
                                                      (7U 
                                                       & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3))))));
        }
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__byte_lane 
            = (0x000000ffU & (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2 
                              >> 8U));
        if ((0x18U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = ((0xffff00ffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5) 
                   | (0x0000ff00U & (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__byte_lane) 
                                      + (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3 
                                         >> 8U)) << 8U)));
        } else if ((0x19U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = ((0xffff00ffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5) 
                   | (0x0000ff00U & (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__byte_lane) 
                                      - (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3 
                                         >> 8U)) << 8U)));
        } else if ((0x1cU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = ((0xffff00ffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5) 
                   | (0x0000ff00U & ((((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__byte_lane) 
                                       << (7U & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3)) 
                                      | VL_SHIFTR_III(8,8,32, (IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__byte_lane), 
                                                      ((IData)(8U) 
                                                       - 
                                                       (7U 
                                                        & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3)))) 
                                     << 8U)));
        }
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__byte_lane 
            = (0x000000ffU & (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2 
                              >> 0x10U));
        if ((0x18U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = ((0xff00ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5) 
                   | (0x00ff0000U & (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__byte_lane) 
                                      + (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3 
                                         >> 0x10U)) 
                                     << 0x00000010U)));
        } else if ((0x19U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = ((0xff00ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5) 
                   | (0x00ff0000U & (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__byte_lane) 
                                      - (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3 
                                         >> 0x10U)) 
                                     << 0x00000010U)));
        } else if ((0x1cU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = ((0xff00ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5) 
                   | (0x00ff0000U & ((((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__byte_lane) 
                                       << (7U & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3)) 
                                      | VL_SHIFTR_III(8,8,32, (IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__byte_lane), 
                                                      ((IData)(8U) 
                                                       - 
                                                       (7U 
                                                        & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3)))) 
                                     << 0x00000010U)));
        }
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__byte_lane 
            = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2 
               >> 0x18U);
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__byte_lane 
            = (0x000000ffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2);
        if ((0x18U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = ((0x00ffffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5) 
                   | (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__byte_lane) 
                       + (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3 
                          >> 0x18U)) << 0x00000018U));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = ((0xffffff00U & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5) 
                   | (0x000000ffU & ((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__byte_lane) 
                                     + v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3)));
        } else if ((0x19U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = ((0x00ffffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5) 
                   | (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__byte_lane) 
                       - (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3 
                          >> 0x18U)) << 0x00000018U));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = ((0xffffff00U & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5) 
                   | (0x000000ffU & ((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__byte_lane) 
                                     - v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3)));
        } else if ((0x1cU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = ((0x00ffffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5) 
                   | ((((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__byte_lane) 
                        << (7U & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3)) 
                       | VL_SHIFTR_III(8,8,32, (IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__byte_lane), 
                                       ((IData)(8U) 
                                        - (7U & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3)))) 
                      << 0x00000018U));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = ((0xffffff00U & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5) 
                   | (0x000000ffU & (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__byte_lane) 
                                      << (7U & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3)) 
                                     | VL_SHIFTR_III(8,8,32, (IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__byte_lane), 
                                                     ((IData)(8U) 
                                                      - 
                                                      (7U 
                                                       & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3))))));
        }
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__byte_lane 
            = (0x000000ffU & (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2 
                              >> 8U));
        if ((0x18U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = ((0xffff00ffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5) 
                   | (0x0000ff00U & (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__byte_lane) 
                                      + (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3 
                                         >> 8U)) << 8U)));
        } else if ((0x19U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = ((0xffff00ffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5) 
                   | (0x0000ff00U & (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__byte_lane) 
                                      - (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3 
                                         >> 8U)) << 8U)));
        } else if ((0x1cU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = ((0xffff00ffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5) 
                   | (0x0000ff00U & ((((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__byte_lane) 
                                       << (7U & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3)) 
                                      | VL_SHIFTR_III(8,8,32, (IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__byte_lane), 
                                                      ((IData)(8U) 
                                                       - 
                                                       (7U 
                                                        & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3)))) 
                                     << 8U)));
        }
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__byte_lane 
            = (0x000000ffU & (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2 
                              >> 0x10U));
        if ((0x18U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = ((0xff00ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5) 
                   | (0x00ff0000U & (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__byte_lane) 
                                      + (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3 
                                         >> 0x10U)) 
                                     << 0x00000010U)));
        } else if ((0x19U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = ((0xff00ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5) 
                   | (0x00ff0000U & (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__byte_lane) 
                                      - (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3 
                                         >> 0x10U)) 
                                     << 0x00000010U)));
        } else if ((0x1cU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = ((0xff00ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5) 
                   | (0x00ff0000U & ((((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__byte_lane) 
                                       << (7U & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3)) 
                                      | VL_SHIFTR_III(8,8,32, (IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__byte_lane), 
                                                      ((IData)(8U) 
                                                       - 
                                                       (7U 
                                                        & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3)))) 
                                     << 0x00000010U)));
        }
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__byte_lane 
            = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2 
               >> 0x18U);
        if ((0x18U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = ((0x00ffffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5) 
                   | (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__byte_lane) 
                       + (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3 
                          >> 0x18U)) << 0x00000018U));
        } else if ((0x19U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = ((0x00ffffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5) 
                   | (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__byte_lane) 
                       - (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3 
                          >> 0x18U)) << 0x00000018U));
        } else if ((0x1cU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = ((0x00ffffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5) 
                   | ((((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__byte_lane) 
                        << (7U & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3)) 
                       | VL_SHIFTR_III(8,8,32, (IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__byte_lane), 
                                       ((IData)(8U) 
                                        - (7U & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3)))) 
                      << 0x00000018U));
        }
    } else if ((((0x1aU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1)) 
                 || (0x1bU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) 
                || (0x1dU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1)))) {
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__half_lane 
            = (0x0000ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2);
        if ((0x1aU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = ((0xffff0000U & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5) 
                   | (0x0000ffffU & ((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__half_lane) 
                                     + v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3)));
        } else if ((0x1bU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = ((0xffff0000U & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5) 
                   | (0x0000ffffU & ((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__half_lane) 
                                     - v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3)));
        } else if ((0x1dU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = ((0xffff0000U & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5) 
                   | (0x0000ffffU & (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__half_lane) 
                                      << (0x0000000fU 
                                          & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3)) 
                                     | VL_SHIFTR_III(16,16,32, (IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__half_lane), 
                                                     ((IData)(0x00000010U) 
                                                      - 
                                                      (0x0000000fU 
                                                       & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3))))));
        }
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__half_lane 
            = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2 
               >> 0x10U);
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__half_lane 
            = (0x0000ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2);
        if ((0x1aU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = ((0x0000ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5) 
                   | (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__half_lane) 
                       + (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3 
                          >> 0x10U)) << 0x00000010U));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = ((0xffff0000U & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5) 
                   | (0x0000ffffU & ((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__half_lane) 
                                     + v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3)));
        } else if ((0x1bU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = ((0x0000ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5) 
                   | (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__half_lane) 
                       - (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3 
                          >> 0x10U)) << 0x00000010U));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = ((0xffff0000U & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5) 
                   | (0x0000ffffU & ((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__half_lane) 
                                     - v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3)));
        } else if ((0x1dU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
                = ((0x0000ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5) 
                   | ((((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__half_lane) 
                        << (0x0000000fU & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3)) 
                       | VL_SHIFTR_III(16,16,32, (IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__DOT__half_lane), 
                                       ((IData)(0x00000010U) 
                                        - (0x0000000fU 
                                           & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3)))) 
                      << 0x00000010U));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = ((0xffff0000U & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5) 
                   | (0x0000ffffU & (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__half_lane) 
                                      << (0x0000000fU 
                                          & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3)) 
                                     | VL_SHIFTR_III(16,16,32, (IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__half_lane), 
                                                     ((IData)(0x00000010U) 
                                                      - 
                                                      (0x0000000fU 
                                                       & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3))))));
        }
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__half_lane 
            = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2 
               >> 0x10U);
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__half_lane 
            = (0x0000ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2);
        if ((0x1aU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = ((0x0000ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5) 
                   | (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__half_lane) 
                       + (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3 
                          >> 0x10U)) << 0x00000010U));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = ((0xffff0000U & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5) 
                   | (0x0000ffffU & ((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__half_lane) 
                                     + v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3)));
        } else if ((0x1bU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = ((0x0000ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5) 
                   | (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__half_lane) 
                       - (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3 
                          >> 0x10U)) << 0x00000010U));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = ((0xffff0000U & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5) 
                   | (0x0000ffffU & ((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__half_lane) 
                                     - v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3)));
        } else if ((0x1dU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
                = ((0x0000ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5) 
                   | ((((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__half_lane) 
                        << (0x0000000fU & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3)) 
                       | VL_SHIFTR_III(16,16,32, (IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__DOT__half_lane), 
                                       ((IData)(0x00000010U) 
                                        - (0x0000000fU 
                                           & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3)))) 
                      << 0x00000010U));
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = ((0xffff0000U & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5) 
                   | (0x0000ffffU & (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__half_lane) 
                                      << (0x0000000fU 
                                          & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3)) 
                                     | VL_SHIFTR_III(16,16,32, (IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__half_lane), 
                                                     ((IData)(0x00000010U) 
                                                      - 
                                                      (0x0000000fU 
                                                       & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3))))));
        }
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__half_lane 
            = (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2 
               >> 0x10U);
        if ((0x1aU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = ((0x0000ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5) 
                   | (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__half_lane) 
                       + (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3 
                          >> 0x10U)) << 0x00000010U));
        } else if ((0x1bU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = ((0x0000ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5) 
                   | (((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__half_lane) 
                       - (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3 
                          >> 0x10U)) << 0x00000010U));
        } else if ((0x1dU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
            v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
                = ((0x0000ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5) 
                   | ((((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__half_lane) 
                        << (0x0000000fU & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3)) 
                       | VL_SHIFTR_III(16,16,32, (IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__DOT__half_lane), 
                                       ((IData)(0x00000010U) 
                                        - (0x0000000fU 
                                           & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3)))) 
                      << 0x00000010U));
        }
    } else if ((0x1eU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
        v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
            = ((v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3 
                << 0x00000010U) | (0x0000ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2));
        v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
            = ((v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3 
                << 0x00000010U) | (0x0000ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2));
        v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
            = ((v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3 
                << 0x00000010U) | (0x0000ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2));
    } else if ((0x1fU == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
        v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
            = ((1U & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3)
                ? (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2 
                   >> 0x10U) : (0x0000ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2));
        v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
            = ((1U & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3)
                ? (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2 
                   >> 0x10U) : (0x0000ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2));
        v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
            = ((1U & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3)
                ? (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2 
                   >> 0x10U) : (0x0000ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2));
    } else if ((0x20U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
        v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
            = ((0xffff0000U & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5) 
               | (0x0000ffffU & (((0x0000fffeU & (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2 
                                                  << 1U)) 
                                  | (1U & (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2 
                                           >> 0x0fU))) 
                                 + (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber3 
                                    >> 0x10U))));
        v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
            = ((0x0000ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5) 
               | ((((0x0000fffeU & (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2 
                                    >> 0x0000000fU)) 
                    | (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2 
                       >> 0x1fU)) + v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2) 
                  << 0x00000010U));
        v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
            = ((0xffff0000U & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5) 
               | (0x0000ffffU & (((0x0000fffeU & (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2 
                                                  << 1U)) 
                                  | (1U & (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2 
                                           >> 0x0fU))) 
                                 + (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber3 
                                    >> 0x10U))));
        v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
            = ((0x0000ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5) 
               | ((((0x0000fffeU & (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2 
                                    >> 0x0000000fU)) 
                    | (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2 
                       >> 0x1fU)) + v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2) 
                  << 0x00000010U));
        v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
            = ((0xffff0000U & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5) 
               | (0x0000ffffU & (((0x0000fffeU & (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2 
                                                  << 1U)) 
                                  | (1U & (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2 
                                           >> 0x0fU))) 
                                 + (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber3 
                                    >> 0x10U))));
        v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
            = ((0x0000ffffU & v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5) 
               | ((((0x0000fffeU & (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2 
                                    >> 0x0000000fU)) 
                    | (v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2 
                       >> 0x1fU)) + v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2) 
                  << 0x00000010U));
    } else if ((0x21U == (IData)(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber1))) {
        v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 
            = (1U & VL_REDXOR_32(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__3__KET____DOT__alu____pinNumber2));
        v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 
            = (1U & VL_REDXOR_32(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__2__KET____DOT__alu____pinNumber2));
        v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 
            = (1U & VL_REDXOR_32(v1_tb__DOT__engine__DOT__core__DOT____Vcellinp__lane__BRA__1__KET____DOT__alu____pinNumber2));
    } else {
        v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5 = 0U;
        v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5 = 0U;
        v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5 = 0U;
    }
    if ((1U & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__inputs[1U])) {
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__value 
            = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__q_seed;
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__value 
            = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__q_seed;
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__value 
            = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__q_seed;
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__value 
            = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__q_seed;
    } else {
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__value 
            = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5;
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__value 
            = v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5;
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__value 
            = v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5;
        v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__value 
            = v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5;
    }
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_fire 
        = (IData)(((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[8U] 
                    >> 2U) & ((0x00000080U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[4U])
                               ? (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__load_done)
                               : ((~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[4U] 
                                      >> 6U)) | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__store_done)))));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csr_any 
        = ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_32) 
           | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csri));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__accel 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__rol16) 
           | ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__add16) 
              | ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__chain16) 
                 | ((0x48005033U == (0xfe00707fU & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                    | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__lut4)))));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__predict 
        = ((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_active)) 
           & ((3U != (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state)) 
              & (((IData)(v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT____Vcellinp__u_normal__push) 
                  | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_head)) 
                 & ((~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_satp 
                        >> 0x0000001fU)) & ((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__prediction_pending)) 
                                            & ((~ ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_target) 
                                                   & (0U 
                                                      != (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state)))) 
                                               & ((~ 
                                                   ((4U 
                                                     == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state)) 
                                                    | vlSelfRef.__VdfgRegularize_h6e95ff9d_0_29)) 
                                                  & ((0x63U 
                                                      == 
                                                      (0x0000007fU 
                                                       & vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_data)) 
                                                     | (0x6fU 
                                                        == 
                                                        (0x0000007fU 
                                                         & vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_data))))))))));
    vlSelfRef.v1_tb__DOT__ple_ready = ((IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__valid) 
                                       & (((~ (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_45)) 
                                           | ((~ ((IData)(vlSelfRef.v1_tb__DOT__response_write) 
                                                  | ((0x34U 
                                                      == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr)) 
                                                     | (0x24U 
                                                        == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))))) 
                                              | ((IData)(vlSelfRef.v1_tb__DOT__response_write) 
                                                 & ((~ (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__queued)) 
                                                    & (0x14U 
                                                       == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr)))))) 
                                          & ((IData)(vlSelfRef.v1_tb__DOT__response_write) 
                                             | ((IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__state_response) 
                                                | (0x34U 
                                                   != (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))))));
    vlSelfRef.v1_tb__DOT__dut__DOT__i_pf = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__i_fetch_fault_pending) 
                                            & ((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__execute_task_busy)) 
                                               & ((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__fifo_req_ready)) 
                                                  & (vlSelfRef.v1_tb__DOT__dut__DOT__pc 
                                                     == vlSelfRef.v1_tb__DOT__dut__DOT__i_fault_vaddr))));
    __VdfgRegularize_h6e95ff9d_0_49 = ((((vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__cursor 
                                          == ((0x0000ffffU 
                                               & (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)) 
                                              - (IData)(1U))) 
                                         & (IData)(
                                                   (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                    >> 0x00000018U)))
                                         ? (0x0000ffffU 
                                            & v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__value)
                                         : v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__value) 
                                       & (- (IData)((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__enabled))));
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__results[3U] 
        = v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__3__KET____DOT__alu____pinNumber5;
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__results[2U] 
        = v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__2__KET____DOT__alu____pinNumber5;
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__results[1U] 
        = v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__1__KET____DOT__alu____pinNumber5;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_valid 
        = (IData)(((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[7U] 
                    >> 2U) & ((~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[8U] 
                                  >> 2U)) | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_fire))));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__illegal_vm 
        = (((0U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode)) 
            | ((1U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode)) 
               & (vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus 
                  >> 0x00000014U))) & (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csr_any) 
                                        & (0x0180U 
                                           == (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                               >> 0x00000014U))) 
                                       | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_sfence_vma_w)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_22 = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__accel) 
                                                 | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_pulp));
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__host_state 
        = ((IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__valid) 
           & ((IData)(vlSelfRef.v1_tb__DOT__ple_ready) 
              & ((IData)(vlSelfRef.v1_tb__DOT__response_write) 
                 & (((0x34U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr)) 
                     | (0x50U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) 
                    & (0x00000200U > vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__state_addr)))));
    v1_tb__DOT__dut__DOT__i_pf_event = ((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__fault_seen)) 
                                        & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__i_pf));
    __VdfgRegularize_h6e95ff9d_0_34 = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__i_pf) 
                                       | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__d_pf));
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane_word[0U] 
        = __VdfgRegularize_h6e95ff9d_0_49;
    __VdfgRegularize_h6e95ff9d_0_46 = ((((((0x0000ffffU 
                                            & (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)) 
                                           - (IData)(1U)) 
                                          == ((IData)(3U) 
                                              + vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__cursor)) 
                                         & (IData)(
                                                   (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                    >> 0x00000018U)))
                                         ? (0x0000ffffU 
                                            & v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__value)
                                         : v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__value) 
                                       & (- (IData)((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__enabled))));
    __VdfgRegularize_h6e95ff9d_0_47 = ((((((0x0000ffffU 
                                            & (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)) 
                                           - (IData)(1U)) 
                                          == ((IData)(2U) 
                                              + vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__cursor)) 
                                         & (IData)(
                                                   (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                    >> 0x00000018U)))
                                         ? (0x0000ffffU 
                                            & v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__value)
                                         : v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__value) 
                                       & (- (IData)((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__enabled))));
    __VdfgRegularize_h6e95ff9d_0_48 = ((((((0x0000ffffU 
                                            & (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)) 
                                           - (IData)(1U)) 
                                          == ((IData)(1U) 
                                              + vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__cursor)) 
                                         & (IData)(
                                                   (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                    >> 0x00000018U)))
                                         ? (0x0000ffffU 
                                            & v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__value)
                                         : v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__value) 
                                       & (- (IData)((IData)(v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__enabled))));
    __VdfgRegularize_h6e95ff9d_0_39 = ((0U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__state)) 
                                       & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_valid));
    v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_done = 0U;
    if ((3U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__state))) {
        v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_done 
            = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_valid;
    } else if (((((0U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__state)) 
                  & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_valid)) 
                 & (~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__is_mul_op))) 
                & (7U != (7U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U] 
                                >> 0x00000010U))))) {
        v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_done = 1U;
    }
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_R_type_w 
        = ((0x33U == (0x0000007fU & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
           | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_22));
    vlSelfRef.v1_tb__DOT__dut__DOT__set_trap = (IData)(
                                                       (((0U 
                                                          != 
                                                          (0x00000101U 
                                                           & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])) 
                                                         | (IData)(v1_tb__DOT__dut__DOT__i_pf_event)) 
                                                        | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__d_pf_event)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_PSC_PC__DOT__exception 
        = (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__d_pf_event) 
            | (IData)(v1_tb__DOT__dut__DOT__i_pf_event)) 
           | (0U != (0x00000101U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__pc_update_ctrl[0U])));
    vlSelfRef.v1_tb__DOT__dut__DOT__trap_stval = ((IData)(v1_tb__DOT__dut__DOT__i_pf_event)
                                                   ? vlSelfRef.v1_tb__DOT__dut__DOT__i_fault_vaddr
                                                   : 
                                                  (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[0U] 
                                                   & (- (IData)((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__d_pf_event)))));
    vlSelfRef.v1_tb__DOT__dut__DOT__trap_sepc = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__d_pf_event)
                                                  ? vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[3U]
                                                  : 
                                                 ((IData)(v1_tb__DOT__dut__DOT__i_pf_event)
                                                   ? vlSelfRef.v1_tb__DOT__dut__DOT__i_fault_vaddr
                                                   : vlSelfRef.v1_tb__DOT__dut__DOT__pc));
    vlSelfRef.v1_tb__DOT__dut__DOT__trap_scause = (
                                                   ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                     >> 8U) 
                                                    & (0U 
                                                       == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode)))
                                                    ? 8U
                                                    : 
                                                   (((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                      >> 8U) 
                                                     & (1U 
                                                        == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode)))
                                                     ? 9U
                                                     : 
                                                    ((1U 
                                                      & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])
                                                      ? 2U
                                                      : 
                                                     ((IData)(v1_tb__DOT__dut__DOT__i_pf_event)
                                                       ? 
                                                      ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__i_access_fault)
                                                        ? 1U
                                                        : 0x0000000cU)
                                                       : 
                                                      (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__data_fault_misaligned)
                                                         ? 
                                                        ((0x00000040U 
                                                          & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl[0U])
                                                          ? 6U
                                                          : 4U)
                                                         : 
                                                        ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__d_access_fault)
                                                          ? 
                                                         ((0x00000040U 
                                                           & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl[0U])
                                                           ? 7U
                                                           : 5U)
                                                          : 
                                                         ((0x00000040U 
                                                           & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl[0U])
                                                           ? 0x0000000fU
                                                           : 0x0000000dU))) 
                                                       & (- (IData)((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__d_pf_event))))))));
    vlSelfRef.v1_tb__DOT__dut__DOT__fifo_flush_sig 
        = ((IData)(__VdfgRegularize_h6e95ff9d_0_34) 
           | (((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U] 
                >> 3U) & ((2U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__cpu_state)) 
                          | (IData)(__VdfgRegularize_h6e95ff9d_0_33))) 
              | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__early_branch_valid)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__resolved 
        = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[8U] 
            >> 3U) & ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__prediction_pending) 
                      & ((~ ((2U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__cpu_state)) 
                             | ((IData)(__VdfgRegularize_h6e95ff9d_0_34) 
                                | (((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U] 
                                     >> 3U) & (IData)(__VdfgRegularize_h6e95ff9d_0_33)) 
                                   | (IData)(__VdfgRegularize_h6e95ff9d_0_35))))) 
                         & (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__prediction_pc 
                            == ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[4U] 
                                 << 0x0000001fU) | 
                                (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[3U] 
                                 >> 1U))))));
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane_word[3U] 
        = __VdfgRegularize_h6e95ff9d_0_46;
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane_word[2U] 
        = __VdfgRegularize_h6e95ff9d_0_47;
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__group_xor 
        = (__VdfgRegularize_h6e95ff9d_0_46 ^ (__VdfgRegularize_h6e95ff9d_0_47 
                                              ^ (__VdfgRegularize_h6e95ff9d_0_48 
                                                 ^ __VdfgRegularize_h6e95ff9d_0_49)));
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane_word[1U] 
        = __VdfgRegularize_h6e95ff9d_0_48;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__mul_start 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__is_mul_op) 
           & (IData)(__VdfgRegularize_h6e95ff9d_0_39));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__div_start 
        = (IData)(((0x00070000U == (0x00070000U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U])) 
                   & (IData)(__VdfgRegularize_h6e95ff9d_0_39)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_fire 
        = ((IData)(v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_done) 
           & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_valid));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__trap_to_s 
        = ((3U != (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode)) 
           & (vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_medeleg 
              >> (0x0000001fU & vlSelfRef.v1_tb__DOT__dut__DOT__trap_scause)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_PSC_PC__DOT__trap_pc 
        = (((3U != (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode)) 
            & (0U != (1U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_medeleg 
                            >> (0x0000001fU & vlSelfRef.v1_tb__DOT__dut__DOT__trap_scause)))))
            ? vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_stvec
            : vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mtvec);
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT____Vcellinp__u_mmu_i__sfence_vma 
        = (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[1U] 
           & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__fifo_flush_sig));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__promote 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__resolved) 
           & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[1U] 
              & ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__predicted_taken) 
                 & (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__predicted_pc 
                    == (0xfffffffeU & ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[2U] 
                                        << 0x0000001fU) 
                                       | (0x7ffffffeU 
                                          & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[1U] 
                                             >> 1U))))))));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_fire 
        = (IData)((((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[5U] 
                     >> 2U) & (~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__raw_hazard))) 
                   & ((((~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[7U] 
                            >> 2U)) | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_fire)) 
                       & (~ (1U & (((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[7U] 
                                     >> 2U) & ((((0U 
                                                  != 
                                                  (0x80000701U 
                                                   & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[3U])) 
                                                 | (0U 
                                                    != 
                                                    (7U 
                                                     & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[4U]))) 
                                                | (0U 
                                                   != 
                                                   (0x00000018U 
                                                    & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[5U]))) 
                                               | ((~ 
                                                   (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[3U] 
                                                    >> 1U)) 
                                                  & (0U 
                                                     != 
                                                     (3U 
                                                      & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[3U] 
                                                         >> 6U)))))) 
                                   | (((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[8U] 
                                        >> 2U) & ((
                                                   ((0U 
                                                     != 
                                                     (0x80000701U 
                                                      & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[4U])) 
                                                    | (0U 
                                                       != 
                                                       (7U 
                                                        & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[5U]))) 
                                                   | (0U 
                                                      != 
                                                      (0x00000018U 
                                                       & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[6U]))) 
                                                  | ((~ 
                                                      (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[4U] 
                                                       >> 1U)) 
                                                     & (0U 
                                                        != 
                                                        (3U 
                                                         & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[4U] 
                                                            >> 6U)))))) 
                                      | (((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[8U] 
                                           >> 3U) & 
                                          ((((0U != 
                                              (0x00000e02U 
                                               & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[4U])) 
                                             | (0U 
                                                != 
                                                (0x0000000fU 
                                                 & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[5U]))) 
                                            | (0U != 
                                               (0x00000030U 
                                                & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[6U]))) 
                                           | ((~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[4U] 
                                                  >> 2U)) 
                                              & (0U 
                                                 != 
                                                 (3U 
                                                  & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[4U] 
                                                     >> 7U)))))) 
                                         | ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U] 
                                             >> 3U) 
                                            & ((((0U 
                                                  != 
                                                  (0x00000e02U 
                                                   & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[4U])) 
                                                 | (0U 
                                                    != 
                                                    (0x0000000fU 
                                                     & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[5U]))) 
                                                | (0U 
                                                   != 
                                                   (0x00000030U 
                                                    & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[6U]))) 
                                               | ((~ 
                                                   (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[4U] 
                                                    >> 2U)) 
                                                  & (0U 
                                                     != 
                                                     (3U 
                                                      & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[4U] 
                                                         >> 7U)))))))))))) 
                      & ((~ ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[7U] 
                              >> 2U) | ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[8U] 
                                         >> 2U) | (
                                                   (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U] 
                                                    | vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[8U]) 
                                                   >> 3U)))) 
                         | ((~ (1U & ((((0U != (0x80000701U 
                                                & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[1U])) 
                                        | (0U != (7U 
                                                  & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[2U]))) 
                                       | (0U != (0x00000018U 
                                                 & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[3U]))) 
                                      | ((~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[1U] 
                                             >> 1U)) 
                                         & (0U != (3U 
                                                   & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[1U] 
                                                      >> 6U))))))) 
                            | ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[1U] 
                                >> 6U) | (0U != (3U 
                                                 & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[3U] 
                                                    >> 3U)))))))));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_cache_hit 
        = ((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT____Vcellinp__u_mmu_i__sfence_vma)) 
           & ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_cache_valid) 
              & ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_cache_root_ppn 
                  == (0x003fffffU & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_satp)) 
                 & (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__cache_asid) 
                     == (0x000001ffU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_satp 
                                        >> 0x00000016U))) 
                    & ((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__sfence_vma_req)) 
                       & ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_cache_vpn) 
                          == (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_vaddr 
                              >> 0x00000016U)))))));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_cache_hit 
        = ((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT____Vcellinp__u_mmu_i__sfence_vma)) 
           & ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_cache_valid) 
              & ((vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_cache_root_ppn 
                  == (0x003fffffU & vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_satp)) 
                 & (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__cache_asid) 
                     == (0x000001ffU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_satp 
                                        >> 0x00000016U))) 
                    & ((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__sfence_vma_req)) 
                       & ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_cache_vpn) 
                          == (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_vaddr 
                              >> 0x00000016U)))))));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__redirect 
        = ((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__promote)) 
           & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__fifo_flush_sig));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__pop 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__fifo_req_ready) 
           & ((2U != (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__cpu_state)) 
              & ((~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[5U] 
                     >> 2U)) | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_fire))));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_flush 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__redirect) 
           | ((3U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state)) 
              | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__promote)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_flush 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__redirect) 
           | ((3U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state)) 
              | (((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__promote)) 
                  & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__resolved)) 
                 | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__predict))));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__take 
        = ((0U != (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_count)) 
           & ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_active) 
              & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__pop)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__take 
        = ((0U != (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_count)) 
           & ((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_active)) 
              & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__pop)));
}

VL_ATTR_COLD bool Vv1_tb___024root___eval_phase__stl(Vv1_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vv1_tb___024root___eval_phase__stl\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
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
        Vv1_tb___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
    }
#endif
    __VstlExecute = Vv1_tb___024root___trigger_anySet__stl(vlSelfRef.__VstlTriggered);
    if (__VstlExecute) {
        {
            // Inlined CFunc: _eval_stl
            if ((1ULL & vlSelfRef.__VstlTriggered[0U])) {
                Vv1_tb___024root___stl_sequent__TOP__0(vlSelf);
            }
        }
    }
    return (__VstlExecute);
}

bool Vv1_tb___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vv1_tb___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vv1_tb___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(Vv1_tb___024root___trigger_anySet__act(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @(posedge v1_tb.clock)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 1 is active: @(negedge v1_tb.clock)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 2U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 2 is active: @(negedge v1_tb.reset_n)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 3U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 3 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vv1_tb___024root___ctor_var_reset(Vv1_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vv1_tb___024root___ctor_var_reset\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelf->v1_tb__DOT__clock = 0;
    vlSelf->v1_tb__DOT__reset_n = 0;
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->v1_tb__DOT__preq = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8388241945414471531ull);
    vlSelf->v1_tb__DOT__rv = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13295197725573801451ull);
    vlSelf->v1_tb__DOT__prdy = 0;
    vlSelf->v1_tb__DOT__drdy = 0;
    vlSelf->v1_tb__DOT__wrdy = 0;
    vlSelf->v1_tb__DOT__pa = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 8155838093152466167ull);
    vlSelf->v1_tb__DOT__pd = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 1134163525236035178ull);
    vlSelf->v1_tb__DOT__ra = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 11507741722084546985ull);
    vlSelf->v1_tb__DOT__rd = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 9188132306393505629ull);
    for (int __Vi0 = 0; __Vi0 < 262144; ++__Vi0) {
        vlSelf->v1_tb__DOT__ram[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 9031399956341734078ull);
    }
    vlSelf->v1_tb__DOT__remaining = 0;
    vlSelf->v1_tb__DOT__word_index = 0;
    vlSelf->v1_tb__DOT__cycle = 0;
    vlSelf->v1_tb__DOT__retired = 0;
    vlSelf->v1_tb__DOT__begin_pc = 0;
    vlSelf->v1_tb__DOT__end_pc = 0;
    vlSelf->v1_tb__DOT__first_cycle = 0;
    vlSelf->v1_tb__DOT__first_inst = 0;
    vlSelf->v1_tb__DOT__measuring = 0;
    vlSelf->v1_tb__DOT__ple_write = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6907935485185762053ull);
    vlSelf->v1_tb__DOT__ple_read = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4582945427090642862ull);
    vlSelf->v1_tb__DOT__ple_ready = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1337988461541483316ull);
    vlSelf->v1_tb__DOT__response_write = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16815431519047197605ull);
    vlSelf->v1_tb__DOT__ple_data = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 8690934546568658167ull);
    vlSelf->v1_tb__DOT____Vcellinp__engine__addr = 0;
    vlSelf->v1_tb__DOT____Vcellinp__engine__valid = 0;
    vlSelf->v1_tb__DOT__command_count = 0;
    vlSelf->v1_tb__DOT__blocked_cycles = 0;
    vlSelf->v1_tb__DOT__group_count = 0;
    vlSelf->v1_tb__DOT__max_interval = 0;
    vlSelf->v1_tb__DOT__last_group = 0;
    vlSelf->v1_tb__DOT__in_group = 0;
    vlSelf->v1_tb__DOT__saw_command = 0;
    vlSelf->v1_tb__DOT__first_command = 0;
    vlSelf->v1_tb__DOT__window_start = 0;
    vlSelf->v1_tb__DOT__dut__DOT__pc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 8799928818812601235ull);
    vlSelf->v1_tb__DOT__dut__DOT__counter = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 7762850952796814622ull);
    vlSelf->v1_tb__DOT__dut__DOT__cpu_state = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 6330665042951344914ull);
    vlSelf->v1_tb__DOT__dut__DOT__fetch_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14288792905034223003ull);
    vlSelf->v1_tb__DOT__dut__DOT__ecall_m = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9283332279697367760ull);
    vlSelf->v1_tb__DOT__dut__DOT__set_trap = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10669239136770141064ull);
    vlSelf->v1_tb__DOT__dut__DOT__trap_sepc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 6610963462734621863ull);
    vlSelf->v1_tb__DOT__dut__DOT__fault_seen = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15239255918744687750ull);
    vlSelf->v1_tb__DOT__dut__DOT__d_pf_event = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5479929414252145777ull);
    vlSelf->v1_tb__DOT__dut__DOT__data_fault_misaligned = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5510821219278926512ull);
    vlSelf->v1_tb__DOT__dut__DOT__trap_stval = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 7380345213171974767ull);
    vlSelf->v1_tb__DOT__dut__DOT__trap_scause = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 11057674184516849500ull);
    vlSelf->v1_tb__DOT__dut__DOT__csr_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16218202245845884653ull);
    vlSelf->v1_tb__DOT__dut__DOT__csr_rdata = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 3485608794517974060ull);
    vlSelf->v1_tb__DOT__dut__DOT__i_access_fault = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17325964885256960057ull);
    vlSelf->v1_tb__DOT__dut__DOT__d_access_fault = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10024482109642974674ull);
    vlSelf->v1_tb__DOT__dut__DOT__i_fault_vaddr = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4007813936588242636ull);
    vlSelf->v1_tb__DOT__dut__DOT__fifo_opcode_data = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 12491580621366199085ull);
    vlSelf->v1_tb__DOT__dut__DOT__fifo_fetch_pc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 17210045234380408246ull);
    vlSelf->v1_tb__DOT__dut__DOT__fifo_req_ready = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7553551836958536412ull);
    vlSelf->v1_tb__DOT__dut__DOT__fifo_flush_sig = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2309751316517427736ull);
    vlSelf->v1_tb__DOT__dut__DOT__execute_task_busy = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5609270361417609568ull);
    vlSelf->v1_tb__DOT__dut__DOT__i_pf = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5952586404157371790ull);
    vlSelf->v1_tb__DOT__dut__DOT__i_fetch_fault_pending = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13537377989302197509ull);
    vlSelf->v1_tb__DOT__dut__DOT__d_pf = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6634921848818133418ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4709560977691050634ull);
    VL_SCOPED_RAND_RESET_W(130, vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl, __VscopeHash, 1305091076109717771ull);
    VL_SCOPED_RAND_RESET_W(130, vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl, __VscopeHash, 9037414276960477195ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__load_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9694456955545778740ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__store_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13438734041540011000ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__load_done = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5726089661124979566ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__store_done = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14664859267147915656ull);
    VL_SCOPED_RAND_RESET_W(130, vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl, __VscopeHash, 14721471987041025854ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_mmu_mem_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17960916230484200274ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_mmu_done = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1641244373788654451ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_mmu_fault = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2745708856278868615ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_page_fault = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10443482401476240205ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_access = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4709229760986766844ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_pending = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6829963388247933272ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_mmu_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11169493510225559400ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_read_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5505148827321706739ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_write_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6671929954623622044ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_address = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 3287451602073236168ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_write_data = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 14513346390860204384ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_done = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 155220689002161615ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__state = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 5946607419539345996ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 10428120873354630684ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_2 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 6406623024069035929ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__multi_result = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 8121188512141163645ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__is_mul_op = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7364095480206464840ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__div_start = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5217377042440702725ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__div_signed = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7363006361791404188ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__mul_start = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14026627018966785034ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__mul_done = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1588923447543603809ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__div_quotient = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 149680453303331756ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__div_remainder = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 10864523810805546338ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__mul_out = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 2367663880162591502ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__state = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 4882746996458892253ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__data_1_q = VL_SCOPED_RAND_RESET_Q(33, __VscopeHash, 15262588516231884542ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__data_2_q = VL_SCOPED_RAND_RESET_Q(33, __VscopeHash, 12223278923244649262ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__alucon_q = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 2430426605988156244ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__dotup_h_q = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1460484807526420927ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__dotsp_b_q = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3493241013804655735ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__mul_product_q = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 12905074931373550070ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__dot_lo = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 2533905347655480296ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__dot_hi = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 5652746860328673142ull);
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_a[__Vi0] = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 13930907715301678381ull);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_b[__Vi0] = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 3180857905003264961ull);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product[__Vi0] = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 12974284367581837995ull);
    }
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_pair0 = VL_SCOPED_RAND_RESET_I(17, __VscopeHash, 1043501514477859534ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_pair1 = VL_SCOPED_RAND_RESET_I(17, __VscopeHash, 8265310527342914180ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_sum = VL_SCOPED_RAND_RESET_I(18, __VscopeHash, 2970641786251566848ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__state = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 10393462632394948185ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__dividend_abs = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 2489630050918946286ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__divisor_abs = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 12156206701276947346ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__quotient_reg = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 7361307162140306142ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__remainder_reg = VL_SCOPED_RAND_RESET_Q(33, __VscopeHash, 11017774580551258687ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__count = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 17448984310856901813ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__quotient_neg = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14510622811065564289ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__remainder_neg = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16665406987916871404ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__dividend_is_neg = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12149561345025208803ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__rem_shift_w = VL_SCOPED_RAND_RESET_Q(33, __VscopeHash, 2069584199216159957ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__rem_ge_div_w = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5831578572077428833ull);
    VL_SCOPED_RAND_RESET_W(163, vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue, __VscopeHash, 13630056466205447240ull);
    VL_SCOPED_RAND_RESET_W(227, vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex, __VscopeHash, 15136407712025850703ull);
    VL_SCOPED_RAND_RESET_W(259, vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem, __VscopeHash, 364459912119941032ull);
    VL_SCOPED_RAND_RESET_W(260, vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb, __VscopeHash, 9495396945494141548ull);
    VL_SCOPED_RAND_RESET_W(260, vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit, __VscopeHash, 6132502642664797665ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_fire = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2137821449184557247ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_fire = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9603997450675430785ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_fire = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1331769398277921629ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__raw_hazard = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 18361225170277109502ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_reg_data_1 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 2269216982223025331ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_reg_data_2 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 2289768175680289064ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__early_branch_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17339887160091178655ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__pc_update_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 493997585060939691ull);
    VL_SCOPED_RAND_RESET_W(130, vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__pc_update_ctrl, __VscopeHash, 7300072860110192457ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_PSC_PC__DOT__exception = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15539397899827955058ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_PSC_PC__DOT__trap_pc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 11593857768584156144ull);
    for (int __Vi0 = 0; __Vi0 < 32; ++__Vi0) {
        vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 7699485729135349166ull);
    }
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_vaddr = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4464464158880714753ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_satp = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 12309344981057473426ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_mstatus = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 7370317303859431334ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_priv = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 16506522377828799953ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_r = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16230958910827287761ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_w = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10087832610950408313ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_x = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17310597670616651094ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__sfence_vma_req = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13311879021687992670ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__paddr_34bit = VL_SCOPED_RAND_RESET_Q(34, __VscopeHash, 17312481800063011771ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__mem_addr_34bit = VL_SCOPED_RAND_RESET_Q(34, __VscopeHash, 2160665432372871091ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 1111049147432740659ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_pte = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 13636376591152271250ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_pte = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 3885749325874791114ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_cache_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 357992022909820859ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_cache_root_ppn = VL_SCOPED_RAND_RESET_I(22, __VscopeHash, 7563099441647470544ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_cache_vpn = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 3498657778192148604ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_cache_pte = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 15855477643503349204ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_cache_hit = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1167800313623947050ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__cache_asid = VL_SCOPED_RAND_RESET_I(9, __VscopeHash, 5215747031450756304ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_cache_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5636951428572648347ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_cache_vpn = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 11180535184747312741ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_cache_pte = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 17474148514183025906ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_pulp = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13225753597301277471ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__rol16 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12515349927798874093ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__add16 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1350450720765745151ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__chain16 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2452505555966362060ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__lut4 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 709152278368030443ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__accel = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13454663283475612090ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_sfence_vma_w = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3441888866460666630ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_sret_w = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3200671752950494317ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_mret_w = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16648747399284131823ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csrrw = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4897918124403747802ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csrrs = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4090703732119422130ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csrrc = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4458810237351465320ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csrrwi = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5346854469249053793ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csrrsi = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14101224093743916044ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csrrci = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9740951382278840681ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csri = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11855185968042135414ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csr_any = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12521005938624203103ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__illegal_vm = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17348605422610564251ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_R_type_w = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1377501023358080223ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_memory__DOT__mmu_started = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11057585191841951882ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_memory__DOT__translated = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9370841910684787806ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_memory__DOT__translated_address = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 16716721493166655362ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__fetch_pc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 17577788928958854280ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__fetch_done = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14294621643449223055ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__fetch_busy = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15759387206396941392ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__mmu_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17253699974178577426ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_mmu_done = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15799195097683493494ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__vaddr = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 13397273404029567306ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__opcode_read_pc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 6942731003905998012ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_page_fault = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5589441202014807365ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_mmu_access_fault = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17835985755860661759ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_mmu_fault = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4774018963189248526ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__discard_walk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9480191058053450474ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT____Vcellinp__u_mmu_i__sfence_vma = 0;
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 3699915964340120698ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__wakeup = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 9741497399501466008ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_next_pc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 5445378689229337606ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__predicted_pc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 15501685224869004647ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__prediction_pc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 5069317412278064222ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__prediction_pending = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2640776321555975754ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__predicted_taken = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17272490127233193550ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_requested = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4789609055905040953ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_complete = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8940437471676497027ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_active = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8419836795575678088ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_target = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8571072229968367450ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_killed = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7280036765067412459ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_count = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 17612320570990681994ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_count = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 13945132155129671144ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_pc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 638461432744411224ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_pc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 5277431340029522101ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_flush = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 674268390663224753ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_flush = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7987075378280833989ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__redirect = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 792806823058329934ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__resolved = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10526364812154686015ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__promote = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 787702590901517599ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__pop = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6394629641867165718ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__predict = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15867526875225232424ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_data = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4756519838804981783ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_pc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 5492503036210653201ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_head = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14075319376423171833ull);
    for (int __Vi0 = 0; __Vi0 < 8; ++__Vi0) {
        vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__words[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 1296842303307546282ull);
    }
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__rd = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 8723391399009576602ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__wr = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 5884665975259422467ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__put = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7708481796704637470ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__take = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12255387544818611440ull);
    for (int __Vi0 = 0; __Vi0 < 16; ++__Vi0) {
        vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__words[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 15295739936207536312ull);
    }
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__rd = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 8816944833860688504ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__wr = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 18219449021504242573ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__put = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8751068573692556621ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__take = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13051566081505971816ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_vaddr = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4259367467279146845ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_satp = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 6069983163122769501ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_mstatus = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 16797796357446763175ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_priv = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 15177088861172902957ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_r = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9686446070699170981ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_w = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8164317894383513454ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_x = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 660410416105652ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__sfence_vma_req = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7465961113417302744ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__paddr_34bit = VL_SCOPED_RAND_RESET_Q(34, __VscopeHash, 12763420388183014809ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 11037311585911228343ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_pte = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 251777507627566989ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l0_pte = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 11937964238436085219ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_cache_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1024823923377916563ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_cache_root_ppn = VL_SCOPED_RAND_RESET_I(22, __VscopeHash, 17647659320442884966ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_cache_vpn = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 11794867888453759987ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_cache_pte = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 13205104709368946243ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_cache_hit = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14458202955439440545ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__cache_asid = VL_SCOPED_RAND_RESET_I(9, __VscopeHash, 15250554667956765593ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l0_cache_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2653370021276585599ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l0_cache_vpn = VL_SCOPED_RAND_RESET_I(10, __VscopeHash, 17654893090084923871ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l0_cache_pte = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 17316416098973118105ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__state = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 10974317879061434305ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__burst_count = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 10959457487125586262ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__burst_start_word = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 6600926010672753142ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 10579119387859878982ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_csr__DOT__csr_medeleg = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 2088660277305413524ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mie = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 668482169834276417ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mip = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 8692777954066144919ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mtvec = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 17631282025321140381ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mscratch = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4932945881729870825ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mepc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 2777145809196721640ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mcause = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 5269017654827546892ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mtval = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 3433088740070619743ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sstatus = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 15119959968625080047ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sie = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4565411264929876377ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_csr__DOT__csr_stvec = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4601877668910602647ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sscratch = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4642105896842507936ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sepc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 3023575590589049669ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_csr__DOT__csr_scause = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4220855329301588466ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_csr__DOT__csr_stval = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 2130849734233923611ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_csr__DOT__csr_satp = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 13038340383760011160ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 10553508168780785332ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_csr__DOT__csr_DMA_STATUS = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 10440500411957237985ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_csr__DOT__csr_SA_STATUS = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 14535808170970311586ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_csr__DOT__side_effect_none_rs = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 922761422215620668ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_csr__DOT__trap_to_s = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4759636531217464613ull);
    vlSelf->v1_tb__DOT__dut__DOT__u_csr__DOT__newv = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 18374232459912826417ull);
    vlSelf->v1_tb__DOT__engine__DOT__pending = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10049138210853745153ull);
    vlSelf->v1_tb__DOT__engine__DOT__saved_wr = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6821126131574822633ull);
    vlSelf->v1_tb__DOT__engine__DOT__saved_addr = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 5171012635013801128ull);
    vlSelf->v1_tb__DOT__engine__DOT__saved_data = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 17245834758555470235ull);
    vlSelf->v1_tb__DOT__engine__DOT____Vcellinp__core__wdata = 0;
    vlSelf->v1_tb__DOT__engine__DOT____Vcellinp__core__addr = 0;
    vlSelf->v1_tb__DOT__engine__DOT____Vcellinp__core__valid = 0;
    for (int __Vi0 = 0; __Vi0 < 512; ++__Vi0) {
        vlSelf->v1_tb__DOT__engine__DOT__core__DOT__code[__Vi0] = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 5614403483668669485ull);
    }
    for (int __Vi0 = 0; __Vi0 < 48; ++__Vi0) {
        vlSelf->v1_tb__DOT__engine__DOT__core__DOT__temps[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 14585258327094952971ull);
    }
    for (int __Vi0 = 0; __Vi0 < 16; ++__Vi0) {
        vlSelf->v1_tb__DOT__engine__DOT__core__DOT__inputs[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 15436151522203850150ull);
    }
    for (int __Vi0 = 0; __Vi0 < 16; ++__Vi0) {
        vlSelf->v1_tb__DOT__engine__DOT__core__DOT__outputs[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 2522033205118834519ull);
    }
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__pc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 8196322631171895461ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__queued_pc = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 7588089872395417557ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__code_addr = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 6530565570067342047ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__code_low = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 5154061911150564690ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__state_addr = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 6634601218500817764ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__input_addr = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4235441874563404686ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__output_addr = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 12052022707191976693ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__cycles = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 7172571279441925316ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__ticks = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 1012174297055761588ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__active = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 6257085018839343494ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__accesses = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 17094790117356053670ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__error = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 2125273611463680031ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__busy = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15565073746412700966ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__queued = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16137735763258610108ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__bank = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 18923198690848826ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__cursor = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 3368143767325067187ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__previous = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 10853148466627604110ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__reduction = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4806912098959151472ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__vector_address = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 6555784854039294345ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__stage = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 2035338962180990091ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__insn = VL_SCOPED_RAND_RESET_Q(64, __VscopeHash, 1095474537236197733ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__second_half = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14447631901551812910ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__a = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 13361266133645786944ull);
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->v1_tb__DOT__engine__DOT__core__DOT__results[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 11099523995069246908ull);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->v1_tb__DOT__engine__DOT__core__DOT__old[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 6368254472944618556ull);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->v1_tb__DOT__engine__DOT__core__DOT__host_word[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4677155650374613460ull);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane_word[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 5769561899504938557ull);
    }
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__bad = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13959318740024161006ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__host_state = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4025475653171365776ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__group_xor = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 3788591757225219258ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__stored = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 7448914249286935575ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__state_response = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10952644728064764429ull);
    for (int __Vi0 = 0; __Vi0 < 128; ++__Vi0) {
        vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_a[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 14473376288174035676ull);
    }
    for (int __Vi0 = 0; __Vi0 < 128; ++__Vi0) {
        vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_b[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 9208849527359028061ull);
    }
    for (int __Vi0 = 0; __Vi0 < 128; ++__Vi0) {
        vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__seeds[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 11662800112881585125ull);
    }
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__idx = VL_SCOPED_RAND_RESET_I(7, __VscopeHash, 7690617931242013987ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__read_idx = VL_SCOPED_RAND_RESET_I(7, __VscopeHash, 14744462707791402911ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__q_a = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 10646988120846279245ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__q_b = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 3550134246928836371ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__q_seed = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 11212846793706035666ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5 = 0;
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__store_scalar = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14954155794640549891ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__store_vector = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10622283465667027903ull);
    for (int __Vi0 = 0; __Vi0 < 128; ++__Vi0) {
        vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_a[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 9671224670996652545ull);
    }
    for (int __Vi0 = 0; __Vi0 < 128; ++__Vi0) {
        vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_b[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 6910124418805327430ull);
    }
    for (int __Vi0 = 0; __Vi0 < 128; ++__Vi0) {
        vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__seeds[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 5140751333545724652ull);
    }
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__q_a = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 14023164056619847845ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__q_b = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4624186663759380234ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__q_seed = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 13965797578632118786ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__store_scalar = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1195627470392394836ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__store_vector = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4809762252022296529ull);
    for (int __Vi0 = 0; __Vi0 < 128; ++__Vi0) {
        vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_a[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 13954613847249735915ull);
    }
    for (int __Vi0 = 0; __Vi0 < 128; ++__Vi0) {
        vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_b[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 5899059005437903143ull);
    }
    for (int __Vi0 = 0; __Vi0 < 128; ++__Vi0) {
        vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__seeds[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 2687264111200603875ull);
    }
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__q_a = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 1862213762477841869ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__q_b = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 10048232268971004530ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__q_seed = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 10392323202591148349ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__store_scalar = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15954414218907293058ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__store_vector = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14812357397398467731ull);
    for (int __Vi0 = 0; __Vi0 < 128; ++__Vi0) {
        vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_a[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 15876735127232754506ull);
    }
    for (int __Vi0 = 0; __Vi0 < 128; ++__Vi0) {
        vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_b[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 1281740076209384785ull);
    }
    for (int __Vi0 = 0; __Vi0 < 128; ++__Vi0) {
        vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__seeds[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 16879089916221309931ull);
    }
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__q_a = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 7060024501546575469ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__q_b = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 10816572255160562597ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__q_seed = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 13342175716205233512ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__store_scalar = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6006926695139805703ull);
    vlSelf->v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__store_vector = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17582546099704174327ull);
    vlSelf->__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__32__Vfuncout = 0;
    vlSelf->__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__32__mip = 0;
    vlSelf->__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__32__v = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_0 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_1 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_7 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_11 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_12 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_13 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_14 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_15 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_19 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_20 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_21 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_22 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_29 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_30 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_31 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_32 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_45 = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__state = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__state = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__state = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__quotient_reg = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__count = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__counter = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__sfence_vma_req = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_pte = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_cache_pte = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_cache_vpn = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_cache_valid = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_cache_pte = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_mmu_valid = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__data_fault_misaligned = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_pending = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_memory__DOT__mmu_started = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_memory__DOT__translated = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_memory__DOT__translated_address = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__fetch_pc = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_target = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__wr = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__wr = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__sfence_vma_req = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l0_pte = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__mmu_valid = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__state = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__burst_count = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__vaddr = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus = 0;
    vlSelf->__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode = 0;
    vlSelf->__VdlySet__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v0 = 0;
    vlSelf->__VdlySet__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v1 = 0;
    vlSelf->__VdlySet__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v4 = 0;
    vlSelf->__VdlySet__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v5 = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VstlTriggered[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VactTriggered[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VactTriggeredAcc[__Vi0] = 0;
    }
    vlSelf->__Vtrigprevexpr___TOP__v1_tb__DOT__clock__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__v1_tb__DOT__reset_n__0 = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VnbaTriggered[__Vi0] = 0;
    }
    vlSelf->__Vi = 0;
}
