// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vv1_tb.h for the primary calling header

#include "Vv1_tb__pch.h"

VlCoroutine Vv1_tb___024root___eval_initial__TOP__Vtiming__0(Vv1_tb___024root* vlSelf);
VlCoroutine Vv1_tb___024root___eval_initial__TOP__Vtiming__1(Vv1_tb___024root* vlSelf);

void Vv1_tb___024root___eval_initial(Vv1_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vv1_tb___024root___eval_initial\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    {
        // Inlined CFunc: _eval_initial__TOP
        IData/*31:0*/ __Vinline_0__eval_initial__TOP_v1_tb__DOT____VlemExpr_1;
        IData/*31:0*/ __Vinline_0__eval_initial__TOP_v1_tb__DOT____VlemExpr_0;
        __Vinline_0__eval_initial__TOP_v1_tb__DOT____VlemExpr_0 
            = VL_VALUEPLUSARGS_INI(32, "TOHOST=%h"s, 
                                   vlSelfRef.v1_tb__DOT__tohost);
        vlSelfRef.v1_tb__DOT__isa_test = (1U & __Vinline_0__eval_initial__TOP_v1_tb__DOT____VlemExpr_0);
        __Vinline_0__eval_initial__TOP_v1_tb__DOT____VlemExpr_1 
            = VL_VALUEPLUSARGS_INI(32, "ALIGN=%h"s, 
                                   vlSelfRef.v1_tb__DOT__fault_address);
        vlSelfRef.v1_tb__DOT__check_alignment = (1U 
                                                 & __Vinline_0__eval_initial__TOP_v1_tb__DOT____VlemExpr_1);
        vlSelfRef.v1_tb__DOT__profile_requested = (1U 
                                                   & VL_TESTPLUSARGS_I("PROFILE"s));
    }
    Vv1_tb___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vv1_tb___024root___eval_initial__TOP__Vtiming__1(vlSelf);
}

void Vv1_tb___024root____VbeforeTrig_h9d43c24b__0(Vv1_tb___024root* vlSelf, const char* __VeventDescription);

VlCoroutine Vv1_tb___024root___eval_initial__TOP__Vtiming__0(Vv1_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vv1_tb___024root___eval_initial__TOP__Vtiming__0\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ v1_tb__DOT____VlemLogOr_4;
    IData/*31:0*/ v1_tb__DOT____VlemExpr_2;
    IData/*31:0*/ v1_tb__DOT__unnamedblk1_1__DOT____Vrepeat0;
    v1_tb__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    // Body
    v1_tb__DOT____VlemExpr_2 = VL_VALUEPLUSARGS_INN(64, "IMAGE=%s"s, 
                                                    vlSelfRef.v1_tb__DOT__image);
    v1_tb__DOT____VlemLogOr_4 = (! v1_tb__DOT____VlemExpr_2);
    if ((1U & (~ (IData)(v1_tb__DOT____VlemLogOr_4)))) {
        vlSelfRef.v1_tb__DOT____VlemExpr_3 = VL_VALUEPLUSARGS_INI(32, "BEGIN=%h"s, 
                                                                  vlSelfRef.v1_tb__DOT__begin_pc);
        v1_tb__DOT____VlemLogOr_4 = (! vlSelfRef.v1_tb__DOT____VlemExpr_3);
    }
    if ((1U & (~ (IData)(v1_tb__DOT____VlemLogOr_4)))) {
        vlSelfRef.v1_tb__DOT____VlemExpr_5 = VL_VALUEPLUSARGS_INI(32, "END=%h"s, 
                                                                  vlSelfRef.v1_tb__DOT__end_pc);
        v1_tb__DOT____VlemLogOr_4 = (! vlSelfRef.v1_tb__DOT____VlemExpr_5);
    }
    if (VL_UNLIKELY((v1_tb__DOT____VlemLogOr_4))) {
        VL_WRITEF_NX("[%0t] %%Fatal: v1_tb.sv:63: Assertion failed in %m\n",3, 'M',vlSymsp->name(),"v1_tb", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("/home/haruhiko/Program/PSC_FPGA/SV2Rust/bench/v1_tb.sv", 63, "", false);
    }
    VL_READMEM_N(true, 32, 262144, 0, vlSelfRef.v1_tb__DOT__image
                 ,  &(vlSelfRef.v1_tb__DOT__ram), 0
                 , ~0ULL);
    v1_tb__DOT__unnamedblk1_1__DOT____Vrepeat0 = 5U;
    while (VL_LTS_III(32, 0U, v1_tb__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vv1_tb___024root____VbeforeTrig_h9d43c24b__0(vlSelf, 
                                                     "@(posedge v1_tb.clock)");
        co_await vlSelfRef.__VtrigSched_h9d43c24b__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge v1_tb.clock)", 
                                                             "/home/haruhiko/Program/PSC_FPGA/SV2Rust/bench/v1_tb.sv", 
                                                             65);
        v1_tb__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (v1_tb__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "/home/haruhiko/Program/PSC_FPGA/SV2Rust/bench/v1_tb.sv", 
                                         66);
    vlSelfRef.v1_tb__DOT__reset_n = 1U;
    co_return;
}

VlCoroutine Vv1_tb___024root___eval_initial__TOP__Vtiming__1(Vv1_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vv1_tb___024root___eval_initial__TOP__Vtiming__1\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__VdlySched.delay(0x0000000000001388ULL, 
                                             nullptr, 
                                             "/home/haruhiko/Program/PSC_FPGA/SV2Rust/bench/v1_tb.sv", 
                                             4);
        vlSelfRef.v1_tb__DOT__clock = (1U & (~ (IData)(vlSelfRef.v1_tb__DOT__clock)));
    }
    co_return;
}

bool Vv1_tb___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vv1_tb___024root___trigger_anySet__act\n"); );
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

extern const VlUnpacked<CData/*1:0*/, 256> Vv1_tb__ConstPool__TABLE_h6096bfb2_0;
extern const VlUnpacked<CData/*3:0*/, 256> Vv1_tb__ConstPool__TABLE_h0b5bc490_0;
extern const VlUnpacked<CData/*0:0*/, 256> Vv1_tb__ConstPool__TABLE_h411ac508_0;

void Vv1_tb___024root___nba_sequent__TOP__0(Vv1_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vv1_tb___024root___nba_sequent__TOP__0\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__36__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__36__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__36__v;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__36__v = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__37__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__37__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__37__v;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__37__v = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__39__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__39__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__39__v;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__39__v = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__40__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__40__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__40__v;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__40__v = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__41__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__41__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__41__v;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__41__v = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__42__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__42__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__42__v;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__42__v = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__43__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__43__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__43__v;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__43__v = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__44__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__44__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__44__v;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__44__v = 0;
    CData/*7:0*/ __Vtableidx1;
    __Vtableidx1 = 0;
    IData/*31:0*/ __Vdly__v1_tb__DOT__dut__DOT__pc;
    __Vdly__v1_tb__DOT__dut__DOT__pc = 0;
    SData/*9:0*/ __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__wakeup;
    __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__wakeup = 0;
    CData/*0:0*/ __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_requested;
    __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_requested = 0;
    CData/*0:0*/ __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_complete;
    __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_complete = 0;
    CData/*0:0*/ __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_active;
    __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_active = 0;
    IData/*31:0*/ __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_next_pc;
    __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_next_pc = 0;
    CData/*0:0*/ __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_killed;
    __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_killed = 0;
    CData/*2:0*/ __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__rd;
    __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__rd = 0;
    CData/*3:0*/ __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_count;
    __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_count = 0;
    IData/*31:0*/ __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_pc;
    __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_pc = 0;
    CData/*3:0*/ __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__rd;
    __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__rd = 0;
    CData/*4:0*/ __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_count;
    __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_count = 0;
    IData/*31:0*/ __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_pc;
    __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_pc = 0;
    IData/*31:0*/ __Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sepc;
    __Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sepc = 0;
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers__v0;
    __VdlyVal__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers__v0 = 0;
    CData/*4:0*/ __VdlyDim0__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers__v0;
    __VdlyDim0__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers__v0 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers__v0;
    __VdlySet__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers__v0 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers__v1;
    __VdlySet__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers__v1 = 0;
    // Body
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__counter 
        = vlSelfRef.v1_tb__DOT__dut__DOT__counter;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__wr 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__wr;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__wr 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__wr;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__state 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__state;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__quotient_reg 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__quotient_reg;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__count 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__count;
    __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_pc 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_pc;
    __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_pc 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_pc;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__state 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__state;
    vlSelfRef.__VdlySet__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v0 = 0U;
    vlSelfRef.__VdlySet__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v1 = 0U;
    vlSelfRef.__VdlySet__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v4 = 0U;
    vlSelfRef.__VdlySet__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v5 = 0U;
    __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_count 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_count;
    __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_count 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_count;
    __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__rd 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__rd;
    __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__rd 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__rd;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__state 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__state;
    __VdlySet__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers__v0 = 0U;
    __VdlySet__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers__v1 = 0U;
    __Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sepc 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sepc;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l0_pte 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l0_pte;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__sfence_vma_req 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__sfence_vma_req;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_pte 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_pte;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_cache_pte 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_cache_pte;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_cache_vpn 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_cache_vpn;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_cache_valid 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_cache_valid;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_cache_pte 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_cache_pte;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__sfence_vma_req 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__sfence_vma_req;
    __Vdly__v1_tb__DOT__dut__DOT__pc = vlSelfRef.v1_tb__DOT__dut__DOT__pc;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_mmu_valid 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_mmu_valid;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_memory__DOT__mmu_started 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_memory__DOT__mmu_started;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_memory__DOT__translated 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_memory__DOT__translated;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_memory__DOT__translated_address 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_memory__DOT__translated_address;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__data_fault_misaligned 
        = vlSelfRef.v1_tb__DOT__dut__DOT__data_fault_misaligned;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_pending 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_pending;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__mmu_valid 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__mmu_valid;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__state 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__state;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__vaddr 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__vaddr;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__burst_count 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__burst_count;
    __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__wakeup 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__wakeup;
    __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_requested 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_requested;
    __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_complete 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_complete;
    __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_next_pc 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_next_pc;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__fetch_pc 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__fetch_pc;
    __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_killed 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_killed;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_target 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_target;
    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state;
    __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_active 
        = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_active;
    if (vlSelfRef.v1_tb__DOT__reset_n) {
        if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_PSC_PC__DOT__exception) {
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__counter 
                = ((IData)(1U) + vlSelfRef.v1_tb__DOT__dut__DOT__counter);
            __Vdly__v1_tb__DOT__dut__DOT__pc = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_PSC_PC__DOT__trap_pc;
        } else if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__pc_update_valid) {
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__counter 
                = ((IData)(1U) + vlSelfRef.v1_tb__DOT__dut__DOT__counter);
            __Vdly__v1_tb__DOT__dut__DOT__pc = ((0x00000200U 
                                                 & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__pc_update_ctrl[0U])
                                                 ? vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mepc
                                                 : 
                                                ((0x00000400U 
                                                  & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__pc_update_ctrl[0U])
                                                  ? vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sepc
                                                  : 
                                                 ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_PSC_PC__DOT__exception)
                                                   ? vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_PSC_PC__DOT__trap_pc
                                                   : 
                                                  ((((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_10) 
                                                     & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_9)) 
                                                    | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__early_branch_valid))
                                                    ? 
                                                   (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__early_branch_valid)
                                                      ? 
                                                     ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[2U] 
                                                       << 0x0000001eU) 
                                                      | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[1U] 
                                                         >> 2U))
                                                      : 
                                                     ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[2U] 
                                                       << 0x0000001eU) 
                                                      | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[1U] 
                                                         >> 2U))) 
                                                    << 1U)
                                                    : 
                                                   ((IData)(4U) 
                                                    + vlSelfRef.v1_tb__DOT__dut__DOT__pc)))));
        }
        if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_flush) {
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__wr = 0U;
            __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_count = 0U;
            __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__rd = 0U;
        } else {
            if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__put) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__wr 
                    = ((0x0fU == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__wr))
                        ? 0U : (0x0000000fU & ((IData)(1U) 
                                               + (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__wr))));
            }
            if ((2U == (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__put) 
                         << 1U) | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__take)))) {
                __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_count 
                    = (0x0000001fU & ((IData)(1U) + (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_count)));
            } else if ((1U == (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__put) 
                                << 1U) | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__take)))) {
                __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_count 
                    = (0x0000001fU & ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_count) 
                                      - (IData)(1U)));
            }
            if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__take) {
                __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__rd 
                    = ((0x0fU == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__rd))
                        ? 0U : (0x0000000fU & ((IData)(1U) 
                                               + (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__rd))));
            }
        }
        if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_flush) {
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__wr = 0U;
            __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_count = 0U;
            __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__rd = 0U;
        } else {
            if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__put) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__wr 
                    = ((7U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__wr))
                        ? 0U : (7U & ((IData)(1U) + (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__wr))));
            }
            if ((2U == (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__put) 
                         << 1U) | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__take)))) {
                __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_count 
                    = (0x0000000fU & ((IData)(1U) + (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_count)));
            } else if ((1U == (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__put) 
                                << 1U) | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__take)))) {
                __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_count 
                    = (0x0000000fU & ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_count) 
                                      - (IData)(1U)));
            }
            if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__take) {
                __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__rd 
                    = ((7U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__rd))
                        ? 0U : (7U & ((IData)(1U) + (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__rd))));
            }
        }
        if ((1U & (~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_flush)))) {
            if (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__put) 
                 & (0U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_count)))) {
                __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_pc 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__opcode_read_pc;
            } else if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__take) {
                __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_pc 
                    = ((IData)(4U) + vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_pc);
            }
        }
        if ((1U & (~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_flush)))) {
            if (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__put) 
                 & (0U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_count)))) {
                __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_pc 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__opcode_read_pc;
            } else if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__take) {
                __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_pc 
                    = ((IData)(4U) + vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_pc);
            }
        }
        if ((((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U] 
               >> 3U) & ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[6U] 
                          >> 8U) & (0U != (0x0000001fU 
                                           & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[7U] 
                                              >> 0x00000014U))))) 
             & (0U != (0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[7U] 
                                      >> 0x00000014U))))) {
            __VdlyVal__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers__v0 
                = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[0U];
            __VdlyDim0__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers__v0 
                = (0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[7U] 
                                  >> 0x00000014U));
            __VdlySet__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers__v0 = 1U;
        }
        if (((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
              >> 0x0000001fU) & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U] 
                                 >> 3U))) {
            if ((1U & (~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                          >> 0x0000001bU)))) {
                if ((1U & (~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                              >> 0x0000001aU)))) {
                    if ((1U & (~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                  >> 0x00000019U)))) {
                        if ((0x01000000U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])) {
                            if ((1U & (~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                          >> 0x00000017U)))) {
                                if ((0x00400000U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])) {
                                    if ((1U & (~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                  >> 0x00000015U)))) {
                                        if ((1U & (~ 
                                                   (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                    >> 0x00000014U)))) {
                                            if ((1U 
                                                 & (~ 
                                                    (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                     >> 0x00000013U)))) {
                                                if (
                                                    (1U 
                                                     & (~ 
                                                        (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                         >> 0x00000012U)))) {
                                                    if (
                                                        (1U 
                                                         & (~ 
                                                            (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                             >> 0x00000011U)))) {
                                                        if (
                                                            (0x00010000U 
                                                             & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])) {
                                                            __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__39__v 
                                                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__newv;
                                                            __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__39__Vfuncout 
                                                                = 
                                                                (0xfffffffcU 
                                                                 & __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__39__v);
                                                            __Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sepc 
                                                                = __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__39__Vfuncout;
                                                        }
                                                        if (
                                                            (1U 
                                                             & (~ 
                                                                (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                                 >> 0x00000010U)))) {
                                                            vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sscratch 
                                                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__newv;
                                                        }
                                                    }
                                                    if (
                                                        (0x00020000U 
                                                         & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])) {
                                                        if (
                                                            (0x00010000U 
                                                             & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])) {
                                                            vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_stval 
                                                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__newv;
                                                        }
                                                        if (
                                                            (1U 
                                                             & (~ 
                                                                (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                                 >> 0x00000010U)))) {
                                                            vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_scause 
                                                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__newv;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                                if ((1U & (~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                              >> 0x00000016U)))) {
                                    if ((1U & (~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                  >> 0x00000015U)))) {
                                        if ((1U & (~ 
                                                   (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                    >> 0x00000014U)))) {
                                            if ((1U 
                                                 & (~ 
                                                    (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                     >> 0x00000013U)))) {
                                                if (
                                                    (0x00040000U 
                                                     & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])) {
                                                    if (
                                                        (1U 
                                                         & (~ 
                                                            (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                             >> 0x00000011U)))) {
                                                        if (
                                                            (1U 
                                                             & (~ 
                                                                (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                                 >> 0x00000010U)))) {
                                                            vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sie 
                                                                = 
                                                                (0x00000222U 
                                                                 & vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__newv);
                                                        }
                                                        if (
                                                            (0x00010000U 
                                                             & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])) {
                                                            __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__40__v 
                                                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__newv;
                                                            __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__40__Vfuncout 
                                                                = 
                                                                (0xfffffffcU 
                                                                 & __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__40__v);
                                                            vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_stvec 
                                                                = __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__40__Vfuncout;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    if ((0x02000000U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])) {
                        if ((0x01000000U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])) {
                            if ((1U & (~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                          >> 0x00000017U)))) {
                                if ((0x00400000U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])) {
                                    if ((1U & (~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                  >> 0x00000015U)))) {
                                        if ((1U & (~ 
                                                   (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                    >> 0x00000014U)))) {
                                            if ((1U 
                                                 & (~ 
                                                    (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                     >> 0x00000013U)))) {
                                                if (
                                                    (1U 
                                                     & (~ 
                                                        (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                         >> 0x00000012U)))) {
                                                    if (
                                                        (1U 
                                                         & (~ 
                                                            (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                             >> 0x00000011U)))) {
                                                        if (
                                                            (1U 
                                                             & (~ 
                                                                (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                                 >> 0x00000010U)))) {
                                                            vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mscratch 
                                                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__newv;
                                                        }
                                                        if (
                                                            (0x00010000U 
                                                             & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])) {
                                                            __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__36__v 
                                                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__newv;
                                                            __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__36__Vfuncout 
                                                                = 
                                                                (0xfffffffcU 
                                                                 & __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__36__v);
                                                            vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mepc 
                                                                = __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__36__Vfuncout;
                                                        }
                                                    }
                                                    if (
                                                        (0x00020000U 
                                                         & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])) {
                                                        if (
                                                            (0x00010000U 
                                                             & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])) {
                                                            vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mtval 
                                                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__newv;
                                                        }
                                                        if (
                                                            (1U 
                                                             & (~ 
                                                                (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                                 >> 0x00000010U)))) {
                                                            vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mcause 
                                                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__newv;
                                                        }
                                                    }
                                                }
                                                if (
                                                    (0x00040000U 
                                                     & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])) {
                                                    if (
                                                        (1U 
                                                         & (~ 
                                                            (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                             >> 0x00000011U)))) {
                                                        if (
                                                            (1U 
                                                             & (~ 
                                                                (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                                 >> 0x00000010U)))) {
                                                            vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mip 
                                                                = 
                                                                (0x00000888U 
                                                                 & vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__newv);
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                                if ((1U & (~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                              >> 0x00000016U)))) {
                                    if ((1U & (~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                  >> 0x00000015U)))) {
                                        if ((1U & (~ 
                                                   (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                    >> 0x00000014U)))) {
                                            if ((1U 
                                                 & (~ 
                                                    (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                     >> 0x00000013U)))) {
                                                if (
                                                    (0x00040000U 
                                                     & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])) {
                                                    if (
                                                        (1U 
                                                         & (~ 
                                                            (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                             >> 0x00000011U)))) {
                                                        if (
                                                            (1U 
                                                             & (~ 
                                                                (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                                 >> 0x00000010U)))) {
                                                            vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mie 
                                                                = 
                                                                (0x00000888U 
                                                                 & vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__newv);
                                                        }
                                                        if (
                                                            (0x00010000U 
                                                             & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])) {
                                                            __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__37__v 
                                                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__newv;
                                                            __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__37__Vfuncout 
                                                                = 
                                                                (0xfffffffcU 
                                                                 & __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__37__v);
                                                            vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mtvec 
                                                                = __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__37__Vfuncout;
                                                        }
                                                    }
                                                }
                                                if (
                                                    (1U 
                                                     & (~ 
                                                        (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                         >> 0x00000012U)))) {
                                                    if (
                                                        (0x00020000U 
                                                         & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])) {
                                                        if (
                                                            (1U 
                                                             & (~ 
                                                                (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                                 >> 0x00000010U)))) {
                                                            vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_medeleg 
                                                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__newv;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    } else if ((0x01000000U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])) {
                        if ((1U & (~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                      >> 0x00000017U)))) {
                            if ((0x00400000U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])) {
                                if ((1U & (~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                              >> 0x00000015U)))) {
                                    if ((1U & (~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                  >> 0x00000014U)))) {
                                        if ((1U & (~ 
                                                   (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                    >> 0x00000013U)))) {
                                            if ((0x00040000U 
                                                 & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])) {
                                                if (
                                                    (1U 
                                                     & (~ 
                                                        (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                         >> 0x00000011U)))) {
                                                    if (
                                                        (1U 
                                                         & (~ 
                                                            (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                             >> 0x00000010U)))) {
                                                        if (
                                                            (1U 
                                                             & (~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__side_effect_none_rs)))) {
                                                            vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mip 
                                                                = 
                                                                ((0xfffffff7U 
                                                                  & vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mip) 
                                                                 | (8U 
                                                                    & (vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__newv 
                                                                       << 2U)));
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        if (vlSelfRef.v1_tb__DOT__dut__DOT__set_trap) {
            if (vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__trap_to_s) {
                __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__41__v 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__trap_sepc;
                __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__41__Vfuncout 
                    = (0xfffffffcU & __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__41__v);
                __Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sepc 
                    = __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__41__Vfuncout;
                vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_stval 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__trap_stval;
                vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_scause 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__trap_scause;
            }
            if ((1U & (~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__trap_to_s)))) {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mtval 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__trap_stval;
                vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mcause 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__trap_scause;
                __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__42__v 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__trap_sepc;
                __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__42__Vfuncout 
                    = (0xfffffffcU & __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__42__v);
                vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mepc 
                    = __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__42__Vfuncout;
            }
        }
        if ((8U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U])) {
            if ((0x00000400U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])) {
                __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__43__v 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sepc;
                __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__43__Vfuncout 
                    = (0xfffffffcU & __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__43__v);
                __Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sepc 
                    = __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__43__Vfuncout;
            }
        }
        if ((0x03ffU != (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__wakeup))) {
            __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__wakeup 
                = (0x000003ffU & ((IData)(1U) + (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__wakeup)));
        }
        if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__predict) {
            __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_requested = 0U;
            __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_complete = 0U;
        }
        if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__resolved) {
            if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__promote) {
                __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_active = 1U;
                __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_next_pc 
                    = ((IData)(0x00000020U) + (0xffffffe0U 
                                               & vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__predicted_pc));
                if ((1U & (~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_target)))) {
                    __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_killed = 1U;
                }
            } else {
                __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_requested = 0U;
                __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_complete = 0U;
                if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_target) {
                    __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_killed = 1U;
                }
            }
        }
        if ((((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_active) 
              & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_complete)) 
             & (0U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_count)))) {
            __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_active = 0U;
            __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_requested = 0U;
            __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_complete = 0U;
        }
        if ((4U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state))) {
            if ((2U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state))) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state = 3U;
            } else if ((1U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state))) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state = 3U;
            } else {
                __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_next_pc 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__pc;
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state = 0U;
            }
        } else if ((2U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state))) {
            if ((1U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state))) {
                if ((1U & ((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__fetch_busy)) 
                           & (~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__execute_task_busy))))) {
                    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state = 4U;
                }
            } else if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__fetch_done) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state = 0U;
                if ((((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_target) 
                      & (~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_killed))) 
                     & (~ ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__resolved) 
                           & (~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__promote)))))) {
                    __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_complete = 1U;
                }
            }
        } else if ((1U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state))) {
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state = 2U;
            if (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__promote) 
                 & (~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_target)))) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state = 0U;
            }
        } else if ((((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__fetch_valid) 
                     & (0x0300U < (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__wakeup))) 
                    & (~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__resolved)))) {
            if (((((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__prediction_pending) 
                   & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__predicted_taken)) 
                  | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_active)) 
                 & (~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_requested)))) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__fetch_pc 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__predicted_pc;
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_target = 1U;
                __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_killed = 0U;
                __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_requested = 1U;
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state = 1U;
            } else if ((8U >= (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_count))) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__fetch_pc 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_next_pc;
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_target = 0U;
                __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_killed = 0U;
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state = 1U;
                __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_next_pc 
                    = ((IData)(0x00000020U) + (0xffffffe0U 
                                               & vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_next_pc));
            }
        }
        if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__predict) {
            vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__prediction_pc 
                = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_pc;
            vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__predicted_pc 
                = (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_pc 
                   + (vlSelfRef.__VdfgRegularize_h6e95ff9d_0_24 
                      << 1U));
            vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__predicted_taken 
                = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_data 
                    >> 0x0000001fU) | (0x6fU == (0x0000007fU 
                                                 & vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_data)));
            vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__prediction_pending = 1U;
        }
        if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__resolved) {
            vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__prediction_pending = 0U;
        }
        if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__redirect) {
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state = 3U;
            __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_active = 0U;
            __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_requested = 0U;
            __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_complete = 0U;
            __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_killed = 1U;
            vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__prediction_pending = 0U;
        }
        if (vlSelfRef.v1_tb__DOT__dut__DOT__csr_valid) {
            vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_DMA_STATUS = 0U;
            vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_SA_STATUS = 0U;
        }
        vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mip 
            = (0xffffff7fU & vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mip);
        if (vlSelfRef.v1_tb__DOT__dut__DOT__ecall_m) {
            vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mcause 
                = (0x0000000bU & (- (IData)((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__ecall_m))));
            __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__44__v 
                = vlSelfRef.v1_tb__DOT__dut__DOT__pc;
            __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__44__Vfuncout 
                = (0xfffffffcU & __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__44__v);
            vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mepc 
                = __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__44__Vfuncout;
        }
    } else {
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__counter = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__wr = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__wr = 0U;
        __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_pc = 0U;
        __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_pc = 0U;
        __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_count = 0U;
        __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_count = 0U;
        __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__rd = 0U;
        __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__rd = 0U;
        __VdlySet__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers__v1 = 1U;
        __Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sepc = 0U;
        __Vdly__v1_tb__DOT__dut__DOT__pc = 0U;
        __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_next_pc = 0U;
        __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_requested = 0U;
        __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_complete = 0U;
        __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_killed = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state = 0U;
        __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__wakeup = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__fetch_pc = 0U;
        __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_active = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_target = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__prediction_pc = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_DMA_STATUS = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_SA_STATUS = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mscratch = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sscratch = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mie = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sie = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mip = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mtvec = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_stvec = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_medeleg = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_stval = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mtval = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_scause = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mcause = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mepc = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__predicted_pc = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__predicted_taken = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__prediction_pending = 0U;
    }
    if ((1U & (~ (IData)(vlSelfRef.v1_tb__DOT__reset_n)))) {
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_cache_root_ppn = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__cache_asid = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_cache_vpn = 0U;
    }
    vlSelfRef.v1_tb__DOT__dut__DOT__fault_seen = ((IData)(vlSelfRef.v1_tb__DOT__reset_n) 
                                                  & (~ 
                                                     ((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__d_pf)) 
                                                      & (~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__i_pf)))));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_pc 
        = __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_pc;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_pc 
        = __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_pc;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__rd 
        = __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__rd;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__rd 
        = __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__rd;
    if (__VdlySet__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers__v0) {
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[__VdlyDim0__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers__v0] 
            = __VdlyVal__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers__v0;
    }
    if (__VdlySet__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers__v1) {
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[0U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[1U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[2U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[3U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[4U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[5U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[6U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[7U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[8U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[9U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[10U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[11U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[12U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[13U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[14U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[15U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[16U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[17U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[18U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[19U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[20U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[21U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[22U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[23U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[24U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[25U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[26U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[27U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[28U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[29U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[30U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__u_regfile__DOT__registers[31U] = 0U;
    }
    vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sepc 
        = __Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sepc;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__wakeup 
        = __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__wakeup;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_requested 
        = __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_requested;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_complete 
        = __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_complete;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_next_pc 
        = __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_next_pc;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_killed 
        = __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_killed;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_count 
        = __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_count;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_count 
        = __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_count;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_active 
        = __Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_active;
    __Vtableidx1 = ((((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__d_pf) 
                      << 7U) | (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__i_pf) 
                                 << 6U) | (0x00000020U 
                                           & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                              << 5U)))) 
                    | (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__cpu_state) 
                        << 1U) | (IData)(vlSelfRef.v1_tb__DOT__reset_n)));
    if ((1U & Vv1_tb__ConstPool__TABLE_h6096bfb2_0[__Vtableidx1])) {
        vlSelfRef.v1_tb__DOT__dut__DOT__cpu_state = Vv1_tb__ConstPool__TABLE_h0b5bc490_0
            [__Vtableidx1];
    }
    if ((2U & Vv1_tb__ConstPool__TABLE_h6096bfb2_0[__Vtableidx1])) {
        vlSelfRef.v1_tb__DOT__dut__DOT__fetch_valid 
            = Vv1_tb__ConstPool__TABLE_h411ac508_0[__Vtableidx1];
    }
    vlSelfRef.v1_tb__DOT__dut__DOT__csr_valid = ((IData)(vlSelfRef.v1_tb__DOT__reset_n) 
                                                 & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U] 
                                                    >> 3U));
    vlSelfRef.v1_tb__DOT__dut__DOT__pc = __Vdly__v1_tb__DOT__dut__DOT__pc;
}

void Vv1_tb___024root___nba_sequent__TOP__1(Vv1_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vv1_tb___024root___nba_sequent__TOP__1\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__words__v0;
    __VdlyVal__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__words__v0 = 0;
    CData/*2:0*/ __VdlyDim0__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__words__v0;
    __VdlyDim0__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__words__v0 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__words__v0;
    __VdlySet__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__words__v0 = 0;
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__words__v0;
    __VdlyVal__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__words__v0 = 0;
    CData/*3:0*/ __VdlyDim0__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__words__v0;
    __VdlyDim0__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__words__v0 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__words__v0;
    __VdlySet__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__words__v0 = 0;
    // Body
    __VdlySet__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__words__v0 = 0U;
    __VdlySet__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__words__v0 = 0U;
    if (vlSelfRef.v1_tb__DOT__reset_n) {
        vlSelfRef.v1_tb__DOT__cycle = ((IData)(1U) 
                                       + vlSelfRef.v1_tb__DOT__cycle);
        if (VL_UNLIKELY((((IData)(vlSelfRef.v1_tb__DOT__check_alignment) 
                          & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__d_pf_event))))) {
            if (VL_UNLIKELY((((vlSelfRef.v1_tb__DOT__dut__DOT__trap_stval 
                               != vlSelfRef.v1_tb__DOT__fault_address) 
                              | (4U != vlSelfRef.v1_tb__DOT__dut__DOT__trap_scause))))) {
                VL_WRITEF_NX("[%0t] %%Fatal: monitor.svh:22: Assertion failed in %m: unexpected alignment trap payload\n",3, 'M',vlSymsp->name(),"v1_tb.observe_cycle", 'T',-9
                             , '#',64,VL_TIME_UNITED_Q(1000));
                VL_STOP_MT("/home/haruhiko/Program/PSC_FPGA/SV2Rust/phase2/monitor.svh", 22, "", false);
            }
            VL_WRITEF_NX("EXPECTED LOAD ALIGNMENT TRAP\n",0);
            VL_FINISH_MT("/home/haruhiko/Program/PSC_FPGA/SV2Rust/phase2/monitor.svh", 24, "");
        }
        if (vlSelfRef.v1_tb__DOT__profile_requested) {
            if ((8U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U])) {
                if ((((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[4U] 
                       << 0x0000001fU) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[3U] 
                                          >> 1U)) == vlSelfRef.v1_tb__DOT__begin_pc)) {
                    vlSelfRef.v1_tb__DOT__window_number 
                        = ((IData)(1U) + vlSelfRef.v1_tb__DOT__window_number);
                    vlSelfRef.v1_tb__DOT__profile_active 
                        = (2U == vlSelfRef.v1_tb__DOT__window_number);
                }
                if ((((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[4U] 
                       << 0x0000001fU) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[3U] 
                                          >> 1U)) == vlSelfRef.v1_tb__DOT__end_pc)) {
                    vlSelfRef.v1_tb__DOT__profile_active = 0U;
                }
            }
            if (VL_UNLIKELY((vlSelfRef.v1_tb__DOT__profile_active))) {
                VL_WRITEF_NX("P %0d %x %b %b %b %b\n",6
                             , '#',32,vlSelfRef.v1_tb__DOT__cycle
                             , '#',32,((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[4U] 
                                        << 0x0000001fU) 
                                       | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[3U] 
                                          >> 1U)), '#',1,
                             (1U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U] 
                                    >> 3U)), '#',1,
                             (1U & ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[5U] 
                                     >> 2U) & (~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_fire))))
                             , '#',1,((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[5U] 
                                       >> 2U) & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__raw_hazard))
                             , '#',1,(1U & ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[8U] 
                                             >> 2U) 
                                            & (~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__memory_complete)))));
            }
        }
        if (VL_UNLIKELY(((1U & (((0x01312d00U < vlSelfRef.v1_tb__DOT__cycle) 
                                 | vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U]) 
                                | ((~ (IData)(vlSelfRef.v1_tb__DOT__check_alignment)) 
                                   & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__d_pf_event))))))) {
            VL_WRITEF_NX("[%0t] %%Fatal: v1_tb.sv:125: Assertion failed in %m\n",3, 'M',vlSymsp->name(),"v1_tb", 'T',-9
                         , '#',64,VL_TIME_UNITED_Q(1000));
            VL_STOP_MT("/home/haruhiko/Program/PSC_FPGA/SV2Rust/bench/v1_tb.sv", 125, "", false);
        }
        if ((8U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U])) {
            if ((((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[4U] 
                   << 0x0000001fU) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[3U] 
                                      >> 1U)) == vlSelfRef.v1_tb__DOT__begin_pc)) {
                if (VL_UNLIKELY((vlSelfRef.v1_tb__DOT__measuring))) {
                    VL_WRITEF_NX("[%0t] %%Fatal: v1_tb.sv:128: Assertion failed in %m\n",3, 'M',vlSymsp->name(),"v1_tb", 'T',-9
                                 , '#',64,VL_TIME_UNITED_Q(1000));
                    VL_STOP_MT("/home/haruhiko/Program/PSC_FPGA/SV2Rust/bench/v1_tb.sv", 128, "", false);
                }
                vlSelfRef.v1_tb__DOT__first_cycle = vlSelfRef.v1_tb__DOT__cycle;
                vlSelfRef.v1_tb__DOT__first_inst = vlSelfRef.v1_tb__DOT__retired;
                vlSelfRef.v1_tb__DOT__measuring = 1U;
            }
            if (VL_UNLIKELY(((((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[4U] 
                                << 0x0000001fU) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[3U] 
                                                   >> 1U)) 
                              == vlSelfRef.v1_tb__DOT__end_pc)))) {
                if (VL_UNLIKELY(((1U & (~ (IData)(vlSelfRef.v1_tb__DOT__measuring)))))) {
                    VL_WRITEF_NX("[%0t] %%Fatal: v1_tb.sv:134: Assertion failed in %m\n",3, 'M',vlSymsp->name(),"v1_tb", 'T',-9
                                 , '#',64,VL_TIME_UNITED_Q(1000));
                    VL_STOP_MT("/home/haruhiko/Program/PSC_FPGA/SV2Rust/bench/v1_tb.sv", 134, "", false);
                }
                vlSelfRef.v1_tb__DOT__measuring = 0U;
                VL_WRITEF_NX("TICK %0d %0d\n",2, '#',32,
                             (vlSelfRef.v1_tb__DOT__cycle 
                              - vlSelfRef.v1_tb__DOT__first_cycle)
                             , '#',32,(vlSelfRef.v1_tb__DOT__retired 
                                       - vlSelfRef.v1_tb__DOT__first_inst));
            }
            vlSelfRef.v1_tb__DOT__retired = ((IData)(1U) 
                                             + vlSelfRef.v1_tb__DOT__retired);
        }
    }
    if (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__put) 
         & (~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_flush)))) {
        __VdlyVal__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__words__v0 
            = vlSelfRef.v1_tb__DOT__pd;
        __VdlyDim0__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__words__v0 
            = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__wr;
        __VdlySet__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__words__v0 = 1U;
    }
    if (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__put) 
         & (~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_flush)))) {
        __VdlyVal__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__words__v0 
            = vlSelfRef.v1_tb__DOT__pd;
        __VdlyDim0__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__words__v0 
            = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__wr;
        __VdlySet__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__words__v0 = 1U;
    }
    if (__VdlySet__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__words__v0) {
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__words[__VdlyDim0__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__words__v0] 
            = __VdlyVal__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__words__v0;
    }
    if (__VdlySet__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__words__v0) {
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__words[__VdlyDim0__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__words__v0] 
            = __VdlyVal__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__words__v0;
    }
}

void Vv1_tb___024root___nba_sequent__TOP__2(Vv1_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vv1_tb___024root___nba_sequent__TOP__2\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ v1_tb__DOT____Vincrement1;
    v1_tb__DOT____Vincrement1 = 0;
    // Body
    if (vlSelfRef.v1_tb__DOT__reset_n) {
        vlSelfRef.v1_tb__DOT__prdy = 0U;
        vlSelfRef.v1_tb__DOT__drdy = vlSelfRef.v1_tb__DOT__rv;
        vlSelfRef.v1_tb__DOT__wrdy = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_write_valid;
        if (((IData)(vlSelfRef.v1_tb__DOT__preq) & 
             (0U == vlSelfRef.v1_tb__DOT__remaining))) {
            vlSelfRef.v1_tb__DOT__remaining = 8U;
            vlSelfRef.v1_tb__DOT__word_index = (vlSelfRef.v1_tb__DOT__pa 
                                                >> 2U);
        }
        if ((0U != vlSelfRef.v1_tb__DOT__remaining)) {
            vlSelfRef.v1_tb__DOT__remaining = (vlSelfRef.v1_tb__DOT__remaining 
                                               - (IData)(1U));
            if (VL_UNLIKELY(((0x00040000U <= vlSelfRef.v1_tb__DOT__word_index)))) {
                VL_WRITEF_NX("[%0t] %%Fatal: v1_tb.sv:75: Assertion failed in %m\n",3, 'M',vlSymsp->name(),"v1_tb", 'T',-9
                             , '#',64,VL_TIME_UNITED_Q(1000));
                VL_STOP_MT("/home/haruhiko/Program/PSC_FPGA/SV2Rust/bench/v1_tb.sv", 75, "", false);
            }
            vlSelfRef.v1_tb__DOT__prdy = 1U;
            v1_tb__DOT____Vincrement1 = vlSelfRef.v1_tb__DOT__word_index;
            vlSelfRef.v1_tb__DOT__word_index = ((IData)(1U) 
                                                + vlSelfRef.v1_tb__DOT__word_index);
            vlSelfRef.v1_tb__DOT__pd = vlSelfRef.v1_tb__DOT__ram
                [(0x0003ffffU & v1_tb__DOT____Vincrement1)];
        }
        if (vlSelfRef.v1_tb__DOT__rv) {
            if (VL_UNLIKELY(((0x00100000U <= vlSelfRef.v1_tb__DOT__ra)))) {
                VL_WRITEF_NX("[%0t] %%Fatal: v1_tb.sv:86: Assertion failed in %m\n",3, 'M',vlSymsp->name(),"v1_tb", 'T',-9
                             , '#',64,VL_TIME_UNITED_Q(1000));
                VL_STOP_MT("/home/haruhiko/Program/PSC_FPGA/SV2Rust/bench/v1_tb.sv", 86, "", false);
            }
            vlSelfRef.v1_tb__DOT__rd = vlSelfRef.v1_tb__DOT__ram
                [(0x0003ffffU & (vlSelfRef.v1_tb__DOT__ra 
                                 >> 2U))];
        }
        if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_write_valid) {
            if (VL_UNLIKELY((((IData)(vlSelfRef.v1_tb__DOT__isa_test) 
                              & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_address 
                                 == vlSelfRef.v1_tb__DOT__tohost))))) {
                if (VL_UNLIKELY(((1U != vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_write_data)))) {
                    VL_WRITEF_NX("[%0t] %%Fatal: monitor.svh:13: Assertion failed in %m: ISA failure %x\n",4, 'M',vlSymsp->name(),"v1_tb.observe_write", 'T',-9
                                 , '#',64,VL_TIME_UNITED_Q(1000)
                                 , '#',32,vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_write_data);
                    VL_STOP_MT("/home/haruhiko/Program/PSC_FPGA/SV2Rust/phase2/monitor.svh", 13, "", false);
                }
                VL_WRITEF_NX("ISA PASS\n",0);
                VL_FINISH_MT("/home/haruhiko/Program/PSC_FPGA/SV2Rust/phase2/monitor.svh", 15, "");
            }
            if (VL_UNLIKELY(((0x00100000U == vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_address)))) {
                VL_WRITEF_NX("OUT %08x\n",1, '#',32,vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_write_data);
            } else if (VL_UNLIKELY(((0x00100004U == vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_address)))) {
                VL_FINISH_MT("/home/haruhiko/Program/PSC_FPGA/SV2Rust/bench/v1_tb.sv", 106, "");
            } else if (VL_UNLIKELY(((0x00100008U == vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_address)))) {
                VL_WRITEF_NX("SIZE %0d\n",1, '#',32,vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_write_data);
            } else {
                if (VL_UNLIKELY(((0x00100000U <= vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_address)))) {
                    VL_WRITEF_NX("[%0t] %%Fatal: v1_tb.sv:109: Assertion failed in %m\n",3, 'M',vlSymsp->name(),"v1_tb", 'T',-9
                                 , '#',64,VL_TIME_UNITED_Q(1000));
                    VL_STOP_MT("/home/haruhiko/Program/PSC_FPGA/SV2Rust/bench/v1_tb.sv", 109, "", false);
                }
                if ((0U == (7U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl[2U] 
                                  >> 0x0000000bU)))) {
                    vlSelfRef.v1_tb__DOT__ram[(0x0003ffffU 
                                               & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_address 
                                                  >> 2U))] 
                        = (((~ ((IData)(0x000000ffU) 
                                << (0x00000018U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_address 
                                                   << 3U)))) 
                            & vlSelfRef.v1_tb__DOT__ram
                            [(0x0003ffffU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_address 
                                             >> 2U))]) 
                           | (0x00000000ffffffffULL 
                              & ((0x000000ffU & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_write_data) 
                                 << (0x00000018U & 
                                     (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_address 
                                      << 3U)))));
                } else if ((1U == (7U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl[2U] 
                                         >> 0x0000000bU)))) {
                    vlSelfRef.v1_tb__DOT__ram[(0x0003ffffU 
                                               & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_address 
                                                  >> 2U))] 
                        = (((~ ((IData)(0x0000ffffU) 
                                << (0x00000010U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_address 
                                                   << 3U)))) 
                            & vlSelfRef.v1_tb__DOT__ram
                            [(0x0003ffffU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_address 
                                             >> 2U))]) 
                           | (0x00000000ffffffffULL 
                              & ((0x0000ffffU & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_write_data) 
                                 << (0x00000010U & 
                                     (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_address 
                                      << 3U)))));
                } else if (VL_LIKELY(((2U == (7U & 
                                              (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl[2U] 
                                               >> 0x0000000bU)))))) {
                    vlSelfRef.v1_tb__DOT__ram[(0x0003ffffU 
                                               & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_address 
                                                  >> 2U))] 
                        = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_write_data;
                } else {
                    VL_WRITEF_NX("[%0t] %%Fatal: v1_tb.sv:114: Assertion failed in %m\n",3, 'M',vlSymsp->name(),"v1_tb", 'T',-9
                                 , '#',64,VL_TIME_UNITED_Q(1000));
                    VL_STOP_MT("/home/haruhiko/Program/PSC_FPGA/SV2Rust/bench/v1_tb.sv", 114, "", false);
                }
            }
        }
    }
}

extern const VlWide<9>/*287:0*/ Vv1_tb__ConstPool__CONST_h478702bb_0;
extern const VlWide<9>/*287:0*/ Vv1_tb__ConstPool__CONST_h09420029_0;
extern const VlWide<8>/*255:0*/ Vv1_tb__ConstPool__CONST_hd5724acc_0;

void Vv1_tb___024root___nba_sequent__TOP__3(Vv1_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vv1_tb___024root___nba_sequent__TOP__3\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ v1_tb__DOT__dut__DOT__i_pf_event;
    v1_tb__DOT__dut__DOT__i_pf_event = 0;
    CData/*0:0*/ v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__raw_hazard_rs1;
    v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__raw_hazard_rs1 = 0;
    CData/*0:0*/ v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__raw_hazard_rs2;
    v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__raw_hazard_rs2 = 0;
    CData/*0:0*/ v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb_forwardable;
    v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb_forwardable = 0;
    IData/*31:0*/ v1_tb__DOT__dut__DOT__u_csr__DOT__csr_wr_val;
    v1_tb__DOT__dut__DOT__u_csr__DOT__csr_wr_val = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__raw_data;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__raw_data = 0;
    CData/*1:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__low2;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__low2 = 0;
    CData/*2:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__funct3;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__funct3 = 0;
    CData/*7:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__byte_data;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__byte_data = 0;
    SData/*15:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__half_data;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__half_data = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__13__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__13__pte = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__13____VlefCall_1__is_leaf;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__13____VlefCall_1__is_leaf = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__13____VlefCall_0__illegal_rw;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__13____VlefCall_0__illegal_rw = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__14__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__14__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__14__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__14__pte = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__15__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__15__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__15__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__15__pte = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__16__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__16__pte = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__17__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__17__pte = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__17__r;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__17__r = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__17__w;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__17__w = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__17__x;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__17__x = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__18__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__18__pte = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__18____VlefCall_1__is_leaf;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__18____VlefCall_1__is_leaf = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__18____VlefCall_0__illegal_rw;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__18____VlefCall_0__illegal_rw = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__19__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__19__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__19__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__19__pte = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__20__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__20__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__20__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__20__pte = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__21__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__21__pte = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__22__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__22__pte = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__22__r;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__22__r = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__22__w;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__22__w = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__22__x;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__22__x = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__23__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__23__pte = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__23____VlefCall_1__is_leaf;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__23____VlefCall_1__is_leaf = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__23____VlefCall_0__illegal_rw;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__23____VlefCall_0__illegal_rw = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__24__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__24__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__24__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__24__pte = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__25__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__25__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__25__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__25__pte = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__26__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__26__pte = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__27__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__27__pte = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__27__r;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__27__r = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__27__w;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__27__w = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__27__x;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__27__x = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__28__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__28__pte = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__28____VlefCall_1__is_leaf;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__28____VlefCall_1__is_leaf = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__28____VlefCall_0__illegal_rw;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__28____VlefCall_0__illegal_rw = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__29__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__29__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__29__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__29__pte = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__30__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__30__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__30__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__30__pte = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__31__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__31__pte = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__32__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__32__pte = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__32__r;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__32__r = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__32__w;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__32__w = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__32__x;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__32__x = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__Vfuncout = 0;
    SData/*11:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_satp_sv32__38__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_satp_sv32__38__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_satp_sv32__38__v;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_satp_sv32__38__v = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_28;
    __VdfgRegularize_h6e95ff9d_0_28 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_29;
    __VdfgRegularize_h6e95ff9d_0_29 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_30;
    __VdfgRegularize_h6e95ff9d_0_30 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_31;
    __VdfgRegularize_h6e95ff9d_0_31 = 0;
    SData/*15:0*/ __VdlyVal__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v0;
    __VdlyVal__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v0 = 0;
    SData/*15:0*/ __VdlyVal__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v1;
    __VdlyVal__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v1 = 0;
    SData/*15:0*/ __VdlyVal__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v2;
    __VdlyVal__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v2 = 0;
    SData/*15:0*/ __VdlyVal__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v3;
    __VdlyVal__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v3 = 0;
    VlWide<5>/*159:0*/ __Vtemp_4;
    VlWide<5>/*159:0*/ __Vtemp_13;
    VlWide<5>/*159:0*/ __Vtemp_15;
    VlWide<3>/*95:0*/ __Vtemp_22;
    VlWide<3>/*95:0*/ __Vtemp_23;
    VlWide<3>/*95:0*/ __Vtemp_25;
    VlWide<3>/*95:0*/ __Vtemp_26;
    VlWide<3>/*95:0*/ __Vtemp_27;
    VlWide<5>/*159:0*/ __Vtemp_30;
    // Body
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__wr 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__wr;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__wr 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__wr;
    if (vlSelfRef.v1_tb__DOT__reset_n) {
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_mmu_valid = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_read_valid = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_write_valid = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__data_fault_misaligned = 0U;
        if ((((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_mmu_fault) 
              | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__data_fault_misaligned)) 
             | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_done))) {
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_pending = 0U;
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_memory__DOT__mmu_started = 0U;
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_memory__DOT__translated = 0U;
        } else if (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_access) 
                    & (~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_pending)))) {
            if (((((1U == (7U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl[2U] 
                                 >> 0x0000000bU))) 
                   | ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl[0U] 
                       >> 7U) & (0x00002800U == (0x00003800U 
                                                 & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl[2U])))) 
                  & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[0U]) 
                 | (IData)(((0x00001000U == (0x00003800U 
                                             & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl[2U])) 
                            & (0U != (3U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[0U])))))) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__data_fault_misaligned = 1U;
            } else if (((vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_satp 
                         >> 0x0000001fU) & (~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_memory__DOT__translated)))) {
                if ((1U & (~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_memory__DOT__mmu_started)))) {
                    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_mmu_valid = 1U;
                    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_memory__DOT__mmu_started = 1U;
                }
                if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_mmu_done) {
                    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_memory__DOT__translated_address 
                        = (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__paddr_34bit);
                    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_memory__DOT__translated = 1U;
                }
            } else {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_pending = 1U;
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_read_valid 
                    = (1U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl[0U] 
                             >> 7U));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_write_valid 
                    = (1U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl[0U] 
                             >> 6U));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_address 
                    = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_satp 
                        >> 0x0000001fU) ? vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_memory__DOT__translated_address
                        : vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[0U]);
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_write_data 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[1U];
            }
        }
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__mmu_valid = 0U;
        vlSelfRef.v1_tb__DOT__preq = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__fetch_done = 0U;
        if ((8U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__state))) {
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__state = 0U;
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__mmu_valid = 0U;
            vlSelfRef.v1_tb__DOT__preq = 0U;
            vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__fetch_done = 0U;
            vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__fetch_busy = 0U;
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__burst_count = 0U;
        } else if ((4U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__state))) {
            if ((2U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__state))) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__state = 0U;
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__mmu_valid = 0U;
                vlSelfRef.v1_tb__DOT__preq = 0U;
                vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__fetch_done = 0U;
                vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__fetch_busy = 0U;
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__burst_count = 0U;
            } else if ((1U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__state))) {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__fetch_busy = 0U;
                vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__fetch_done = 1U;
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__state = 0U;
            } else if ((0U == vlSelfRef.v1_tb__DOT__remaining)) {
                vlSelfRef.v1_tb__DOT__pa = (0xffffffe0U 
                                            & vlSelfRef.v1_tb__DOT__pa);
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__burst_count = 0U;
                vlSelfRef.v1_tb__DOT__preq = 1U;
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__state = 3U;
            }
        } else if ((2U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__state))) {
            if ((1U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__state))) {
                if (vlSelfRef.v1_tb__DOT__prdy) {
                    if ((7U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__burst_count))) {
                        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__burst_count = 0U;
                        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__state = 5U;
                    } else {
                        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__burst_count 
                            = (7U & ((IData)(1U) + (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__burst_count)));
                    }
                }
            } else if (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_mmu_done) 
                        & ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__i_fetch_fault_pending) 
                           | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_mmu_fault)))) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__state = 5U;
            } else if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_mmu_done) {
                vlSelfRef.v1_tb__DOT__pa = (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__paddr_34bit);
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__burst_count = 0U;
                vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__burst_start_word 
                    = (7U & (IData)((vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__paddr_34bit 
                                     >> 2U)));
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__state = 4U;
            }
        } else if ((1U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__state))) {
            if ((0U == vlSelfRef.v1_tb__DOT__remaining)) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__mmu_valid = 1U;
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__state = 2U;
            }
        } else if (((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__i_fetch_fault_pending)) 
                    & ((~ (((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_target)) 
                            & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__promote)) 
                           | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__redirect))) 
                       & (1U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state))))) {
            vlSelfRef.v1_tb__DOT__pa = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__fetch_pc;
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__vaddr 
                = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__fetch_pc;
            vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__fetch_busy = 1U;
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__burst_count = 0U;
            vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__burst_start_word 
                = (7U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__fetch_pc 
                         >> 2U));
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__state 
                = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_satp 
                    >> 0x0000001fU) ? 1U : 4U);
        }
        if (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__load_done) 
             | ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__store_done) 
                | ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_mmu_done) 
                   & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__d_pf))))) {
            vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_page_fault = 0U;
            vlSelfRef.v1_tb__DOT__dut__DOT__d_access_fault = 0U;
        }
        if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT____Vcellinp__u_mmu_i__sfence_vma) {
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__sfence_vma_req = 1U;
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__sfence_vma_req = 1U;
        }
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_mmu_mem_valid = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_mmu_done = 0U;
        if ((8U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state))) {
            if ((4U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state))) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state = 0U;
            } else if ((2U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state))) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state = 0U;
            } else if ((1U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state))) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_pte = 0U;
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state = 7U;
            } else {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_mmu_done = 1U;
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state = 0U;
            }
        } else if ((4U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state))) {
            if ((2U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state))) {
                if ((1U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state))) {
                    if (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__sfence_vma_req) 
                         | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT____Vcellinp__u_mmu_i__sfence_vma))) {
                        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__sfence_vma_req = 0U;
                        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state = 1U;
                    } else {
                        __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__13__pte 
                            = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_pte;
                        __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__14__pte 
                            = __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__13__pte;
                        __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__14__Vfuncout 
                            = (IData)((4U == (6U & __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__14__pte)));
                        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state = 8U;
                        __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__13____VlefCall_0__illegal_rw 
                            = __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__14__Vfuncout;
                        __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__15__pte 
                            = __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__13__pte;
                        __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__15__Vfuncout 
                            = (IData)((0U != (0x0000000aU 
                                              & __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__15__pte)));
                        __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__13____VlefCall_1__is_leaf 
                            = __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__15__Vfuncout;
                        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT____VlemCall_3__pte_valid 
                            = (1U & ((__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__13__pte 
                                      & (~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__13____VlefCall_0__illegal_rw))) 
                                     & ((IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__13____VlefCall_1__is_leaf) 
                                        | (~ (IData)(
                                                     (0U 
                                                      != 
                                                      (0x000000d0U 
                                                       & __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__13__pte)))))));
                        if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT____VlemCall_3__pte_valid) {
                            __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__16__pte 
                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_pte;
                            vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT____VlemCall_4__is_leaf 
                                = (IData)((0U != (0x0000000aU 
                                                  & __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__16__pte)));
                            if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT____VlemCall_4__is_leaf) {
                                __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__17__x 
                                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_x;
                                __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__17__w 
                                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_w;
                                __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__17__r 
                                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_r;
                                __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__17__pte 
                                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_pte;
                                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT____VlemCall_5__perm_ok 
                                    = (1U & (((((((
                                                   (~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__17__r)) 
                                                   | (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__17__pte 
                                                      >> 1U)) 
                                                  | ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_mstatus 
                                                      >> 0x13U) 
                                                     & (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__17__pte 
                                                        >> 3U))) 
                                                 & ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__17__w)) 
                                                    | (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__17__pte 
                                                       >> 2U))) 
                                                & ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__17__x)) 
                                                   | (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__17__pte 
                                                      >> 3U))) 
                                               & ((0U 
                                                   == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_priv))
                                                   ? 
                                                  (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__17__pte 
                                                   >> 4U)
                                                   : 
                                                  ((~ 
                                                    (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__17__pte 
                                                     >> 4U)) 
                                                   | ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__17__x)) 
                                                      & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_mstatus 
                                                         >> 0x12U))))) 
                                              & (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__17__pte 
                                                 >> 6U)) 
                                             & ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__17__w)) 
                                                | (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__17__pte 
                                                   >> 7U))));
                                if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT____VlemCall_5__perm_ok) {
                                    if ((0U != (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_pte 
                                                >> 0x1eU))) {
                                        vlSelfRef.v1_tb__DOT__dut__DOT__d_access_fault = 1U;
                                    } else {
                                        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__paddr_34bit 
                                            = (((QData)((IData)(
                                                                (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_pte 
                                                                 >> 0x0aU))) 
                                                << 0x0000000cU) 
                                               | (QData)((IData)(
                                                                 (0x00000fffU 
                                                                  & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_vaddr))));
                                    }
                                } else {
                                    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_page_fault = 1U;
                                }
                            } else {
                                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_page_fault = 1U;
                            }
                        } else {
                            vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_page_fault = 1U;
                        }
                    }
                } else if (vlSelfRef.v1_tb__DOT__drdy) {
                    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_pte 
                        = vlSelfRef.v1_tb__DOT__rd;
                    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_cache_pte 
                        = vlSelfRef.v1_tb__DOT__rd;
                    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_cache_vpn 
                        = (0x000003ffU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_vaddr 
                                          >> 0x0000000cU));
                    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_cache_valid = 1U;
                    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state = 7U;
                }
            } else if ((1U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state))) {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_mmu_mem_valid = 1U;
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state = 6U;
            } else if (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__sfence_vma_req) 
                        | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT____Vcellinp__u_mmu_i__sfence_vma))) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__sfence_vma_req = 0U;
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state = 1U;
            } else {
                __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__18__pte 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_pte;
                __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__19__pte 
                    = __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__18__pte;
                __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__19__Vfuncout 
                    = (IData)((4U == (6U & __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__19__pte)));
                __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__18____VlefCall_0__illegal_rw 
                    = __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__19__Vfuncout;
                __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__20__pte 
                    = __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__18__pte;
                __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__20__Vfuncout 
                    = (IData)((0U != (0x0000000aU & __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__20__pte)));
                __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__18____VlefCall_1__is_leaf 
                    = __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__20__Vfuncout;
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT____VlemCall_0__pte_valid 
                    = (1U & ((__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__18__pte 
                              & (~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__18____VlefCall_0__illegal_rw))) 
                             & ((IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__18____VlefCall_1__is_leaf) 
                                | (~ (IData)((0U != 
                                              (0x000000d0U 
                                               & __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__18__pte)))))));
                if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT____VlemCall_0__pte_valid) {
                    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__21__pte 
                        = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_pte;
                    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT____VlemCall_1__is_leaf 
                        = (IData)((0U != (0x0000000aU 
                                          & __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__21__pte)));
                    if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT____VlemCall_1__is_leaf) {
                        if ((0U != (0x000003ffU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_pte 
                                                   >> 0x0aU)))) {
                            vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_page_fault = 1U;
                        } else {
                            __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__22__x 
                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_x;
                            __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__22__w 
                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_w;
                            __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__22__r 
                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_r;
                            __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__22__pte 
                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_pte;
                            vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT____VlemCall_2__perm_ok 
                                = (1U & ((((((((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__22__r)) 
                                               | (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__22__pte 
                                                  >> 1U)) 
                                              | ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_mstatus 
                                                  >> 0x13U) 
                                                 & (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__22__pte 
                                                    >> 3U))) 
                                             & ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__22__w)) 
                                                | (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__22__pte 
                                                   >> 2U))) 
                                            & ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__22__x)) 
                                               | (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__22__pte 
                                                  >> 3U))) 
                                           & ((0U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_priv))
                                               ? (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__22__pte 
                                                  >> 4U)
                                               : ((~ 
                                                   (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__22__pte 
                                                    >> 4U)) 
                                                  | ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__22__x)) 
                                                     & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_mstatus 
                                                        >> 0x12U))))) 
                                          & (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__22__pte 
                                             >> 6U)) 
                                         & ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__22__w)) 
                                            | (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__22__pte 
                                               >> 7U))));
                            if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT____VlemCall_2__perm_ok) {
                                if ((0U != (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_pte 
                                            >> 0x1eU))) {
                                    vlSelfRef.v1_tb__DOT__dut__DOT__d_access_fault = 1U;
                                } else {
                                    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__paddr_34bit 
                                        = (((QData)((IData)(
                                                            (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_pte 
                                                             >> 0x14U))) 
                                            << 0x00000016U) 
                                           | (QData)((IData)(
                                                             (0x003fffffU 
                                                              & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_vaddr))));
                                }
                            } else {
                                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_page_fault = 1U;
                            }
                        }
                        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state = 8U;
                    } else if ((0U != (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_pte 
                                       >> 0x1eU))) {
                        vlSelfRef.v1_tb__DOT__dut__DOT__d_access_fault = 1U;
                        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state = 8U;
                    } else if (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_cache_hit) 
                                & ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_cache_valid) 
                                   & ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_cache_vpn) 
                                      == (0x000003ffU 
                                          & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_vaddr 
                                             >> 0x0000000cU)))))) {
                        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_pte 
                            = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_cache_pte;
                        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state = 7U;
                    } else {
                        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__mem_addr_34bit 
                            = (0x00000003ffffffffULL 
                               & (((QData)((IData)(
                                                   (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_pte 
                                                    >> 0x0aU))) 
                                   << 0x0000000cU) 
                                  + ((QData)((IData)(
                                                     (0x000003ffU 
                                                      & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_vaddr 
                                                         >> 0x0000000cU)))) 
                                     << 2U)));
                        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state = 5U;
                    }
                } else {
                    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_page_fault = 1U;
                    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state = 8U;
                }
            }
        } else if ((2U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state))) {
            if ((1U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state))) {
                if (vlSelfRef.v1_tb__DOT__drdy) {
                    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__cache_asid 
                        = (0x000001ffU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_satp 
                                          >> 0x16U));
                    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_pte 
                        = vlSelfRef.v1_tb__DOT__rd;
                    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_cache_pte 
                        = vlSelfRef.v1_tb__DOT__rd;
                    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_cache_vpn 
                        = (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_vaddr 
                           >> 0x00000016U);
                    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_cache_root_ppn 
                        = (0x003fffffU & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_satp);
                    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_cache_valid = 1U;
                    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_cache_valid = 0U;
                    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state = 4U;
                }
            } else {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_mmu_mem_valid = 1U;
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state = 3U;
            }
        } else if ((1U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state))) {
            vlSelfRef.v1_tb__DOT__dut__DOT__d_access_fault = 0U;
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__sfence_vma_req = 0U;
            vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_page_fault = 0U;
            if ((1U & ((~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_satp 
                           >> 0x1fU)) | (3U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_priv))))) {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__paddr_34bit 
                    = (QData)((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_vaddr));
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state = 8U;
            } else if ((0U != (3U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_satp 
                                     >> 0x00000014U)))) {
                vlSelfRef.v1_tb__DOT__dut__DOT__d_access_fault = 1U;
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state = 8U;
            } else if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_cache_hit) {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_pte 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_cache_pte;
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state = 4U;
            } else {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__mem_addr_34bit 
                    = (0x00000003ffffffffULL & (((QData)((IData)(
                                                                 (0x003fffffU 
                                                                  & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_satp))) 
                                                 << 0x0000000cU) 
                                                + ((QData)((IData)(
                                                                   (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_vaddr 
                                                                    >> 0x00000016U))) 
                                                   << 2U)));
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state = 2U;
            }
        } else {
            if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__sfence_vma_req) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__sfence_vma_req = 0U;
            }
            if (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_mmu_valid) 
                 & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_access))) {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_vaddr 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[0U];
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_satp 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_satp;
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_mstatus 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus;
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_priv 
                    = (3U & ((0x00020000U & vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus)
                              ? (vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus 
                                 >> 0x0000000bU) : (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode)));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_r 
                    = (1U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl[0U] 
                             >> 7U));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_w 
                    = (1U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl[0U] 
                             >> 6U));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_x = 0U;
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state = 1U;
            }
        }
        if (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT____Vcellinp__u_mmu_i__sfence_vma) 
             | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__sfence_vma_req))) {
            vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_cache_valid = 0U;
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_cache_valid = 0U;
        }
        if (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_flush_sig) {
            vlSelfRef.v1_tb__DOT__dut__DOT__i_fetch_fault_pending = 0U;
            vlSelfRef.v1_tb__DOT__dut__DOT__i_access_fault = 0U;
        } else if (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_mmu_fault) 
                    & (~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__discard_walk)))) {
            vlSelfRef.v1_tb__DOT__dut__DOT__i_fetch_fault_pending = 1U;
            vlSelfRef.v1_tb__DOT__dut__DOT__i_access_fault 
                = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_mmu_access_fault;
            vlSelfRef.v1_tb__DOT__dut__DOT__i_fault_vaddr 
                = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__vaddr;
        }
        if ((2U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state))) {
            vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_page_fault = 0U;
            vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_mmu_access_fault = 0U;
        }
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_mmu_done = 0U;
        if ((8U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state))) {
            if ((4U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state))) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state = 0U;
            } else if ((2U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state))) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state = 0U;
            } else if ((1U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state))) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l0_pte = 0U;
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state = 7U;
            } else {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_mmu_done = 1U;
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state = 0U;
            }
        } else if ((4U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state))) {
            if ((2U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state))) {
                if ((1U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state))) {
                    if (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__sfence_vma_req) 
                         | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT____Vcellinp__u_mmu_i__sfence_vma))) {
                        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__sfence_vma_req = 0U;
                        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state = 1U;
                    } else {
                        __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__23__pte 
                            = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l0_pte;
                        __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__24__pte 
                            = __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__23__pte;
                        __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__24__Vfuncout 
                            = (IData)((4U == (6U & __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__24__pte)));
                        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state = 8U;
                        __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__23____VlefCall_0__illegal_rw 
                            = __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__24__Vfuncout;
                        __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__25__pte 
                            = __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__23__pte;
                        __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__25__Vfuncout 
                            = (IData)((0U != (0x0000000aU 
                                              & __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__25__pte)));
                        __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__23____VlefCall_1__is_leaf 
                            = __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__25__Vfuncout;
                        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT____VlemCall_3__pte_valid 
                            = (1U & ((__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__23__pte 
                                      & (~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__23____VlefCall_0__illegal_rw))) 
                                     & ((IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__23____VlefCall_1__is_leaf) 
                                        | (~ (IData)(
                                                     (0U 
                                                      != 
                                                      (0x000000d0U 
                                                       & __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__23__pte)))))));
                        if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT____VlemCall_3__pte_valid) {
                            __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__26__pte 
                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l0_pte;
                            vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT____VlemCall_4__is_leaf 
                                = (IData)((0U != (0x0000000aU 
                                                  & __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__26__pte)));
                            if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT____VlemCall_4__is_leaf) {
                                __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__27__x 
                                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_x;
                                __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__27__w 
                                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_w;
                                __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__27__r 
                                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_r;
                                __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__27__pte 
                                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l0_pte;
                                vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT____VlemCall_5__perm_ok 
                                    = (1U & (((((((
                                                   (~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__27__r)) 
                                                   | (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__27__pte 
                                                      >> 1U)) 
                                                  | ((vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_mstatus 
                                                      >> 0x13U) 
                                                     & (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__27__pte 
                                                        >> 3U))) 
                                                 & ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__27__w)) 
                                                    | (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__27__pte 
                                                       >> 2U))) 
                                                & ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__27__x)) 
                                                   | (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__27__pte 
                                                      >> 3U))) 
                                               & ((0U 
                                                   == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_priv))
                                                   ? 
                                                  (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__27__pte 
                                                   >> 4U)
                                                   : 
                                                  ((~ 
                                                    (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__27__pte 
                                                     >> 4U)) 
                                                   | ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__27__x)) 
                                                      & (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_mstatus 
                                                         >> 0x12U))))) 
                                              & (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__27__pte 
                                                 >> 6U)) 
                                             & ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__27__w)) 
                                                | (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__27__pte 
                                                   >> 7U))));
                                if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT____VlemCall_5__perm_ok) {
                                    if ((0U != (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l0_pte 
                                                >> 0x1eU))) {
                                        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_mmu_access_fault = 1U;
                                    } else {
                                        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__paddr_34bit 
                                            = (((QData)((IData)(
                                                                (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l0_pte 
                                                                 >> 0x0aU))) 
                                                << 0x0000000cU) 
                                               | (QData)((IData)(
                                                                 (0x00000fffU 
                                                                  & vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_vaddr))));
                                    }
                                } else {
                                    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_page_fault = 1U;
                                }
                            } else {
                                vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_page_fault = 1U;
                            }
                        } else {
                            vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_page_fault = 1U;
                        }
                    }
                }
            } else if ((1U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state))) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state = 6U;
            } else if (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__sfence_vma_req) 
                        | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT____Vcellinp__u_mmu_i__sfence_vma))) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__sfence_vma_req = 0U;
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state = 1U;
            } else {
                __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__28__pte 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_pte;
                __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__29__pte 
                    = __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__28__pte;
                __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__29__Vfuncout 
                    = (IData)((4U == (6U & __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__29__pte)));
                __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__28____VlefCall_0__illegal_rw 
                    = __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__29__Vfuncout;
                __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__30__pte 
                    = __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__28__pte;
                __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__30__Vfuncout 
                    = (IData)((0U != (0x0000000aU & __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__30__pte)));
                __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__28____VlefCall_1__is_leaf 
                    = __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__30__Vfuncout;
                vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT____VlemCall_0__pte_valid 
                    = (1U & ((__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__28__pte 
                              & (~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__28____VlefCall_0__illegal_rw))) 
                             & ((IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__28____VlefCall_1__is_leaf) 
                                | (~ (IData)((0U != 
                                              (0x000000d0U 
                                               & __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__28__pte)))))));
                if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT____VlemCall_0__pte_valid) {
                    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__31__pte 
                        = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_pte;
                    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT____VlemCall_1__is_leaf 
                        = (IData)((0U != (0x0000000aU 
                                          & __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__31__pte)));
                    if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT____VlemCall_1__is_leaf) {
                        if ((0U != (0x000003ffU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_pte 
                                                   >> 0x0aU)))) {
                            vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_page_fault = 1U;
                        } else {
                            __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__32__x 
                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_x;
                            __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__32__w 
                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_w;
                            __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__32__r 
                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_r;
                            __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__32__pte 
                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_pte;
                            vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT____VlemCall_2__perm_ok 
                                = (1U & ((((((((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__32__r)) 
                                               | (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__32__pte 
                                                  >> 1U)) 
                                              | ((vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_mstatus 
                                                  >> 0x13U) 
                                                 & (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__32__pte 
                                                    >> 3U))) 
                                             & ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__32__w)) 
                                                | (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__32__pte 
                                                   >> 2U))) 
                                            & ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__32__x)) 
                                               | (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__32__pte 
                                                  >> 3U))) 
                                           & ((0U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_priv))
                                               ? (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__32__pte 
                                                  >> 4U)
                                               : ((~ 
                                                   (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__32__pte 
                                                    >> 4U)) 
                                                  | ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__32__x)) 
                                                     & (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_mstatus 
                                                        >> 0x12U))))) 
                                          & (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__32__pte 
                                             >> 6U)) 
                                         & ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__32__w)) 
                                            | (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__32__pte 
                                               >> 7U))));
                            if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT____VlemCall_2__perm_ok) {
                                if ((0U != (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_pte 
                                            >> 0x1eU))) {
                                    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_mmu_access_fault = 1U;
                                } else {
                                    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__paddr_34bit 
                                        = (((QData)((IData)(
                                                            (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_pte 
                                                             >> 0x14U))) 
                                            << 0x00000016U) 
                                           | (QData)((IData)(
                                                             (0x003fffffU 
                                                              & vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_vaddr))));
                                }
                            } else {
                                vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_page_fault = 1U;
                            }
                        }
                        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state = 8U;
                    } else if ((0U != (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_pte 
                                       >> 0x1eU))) {
                        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_mmu_access_fault = 1U;
                        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state = 8U;
                    } else if (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_cache_hit) 
                                & ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l0_cache_valid) 
                                   & ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l0_cache_vpn) 
                                      == (0x000003ffU 
                                          & (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_vaddr 
                                             >> 0x0000000cU)))))) {
                        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l0_pte 
                            = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l0_cache_pte;
                        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state = 7U;
                    } else {
                        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state = 5U;
                    }
                } else {
                    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_page_fault = 1U;
                    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state = 8U;
                }
            }
        } else if ((2U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state))) {
            if ((1U & (~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state)))) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state = 3U;
            }
        } else if ((1U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state))) {
            vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_mmu_access_fault = 0U;
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__sfence_vma_req = 0U;
            vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_page_fault = 0U;
            if ((1U & ((~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_satp 
                           >> 0x1fU)) | (3U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_priv))))) {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__paddr_34bit 
                    = (QData)((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_vaddr));
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state = 8U;
            } else if ((0U != (3U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_satp 
                                     >> 0x00000014U)))) {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_mmu_access_fault = 1U;
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state = 8U;
            } else if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_cache_hit) {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_pte 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_cache_pte;
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state = 4U;
            } else {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state = 2U;
            }
        } else {
            if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__sfence_vma_req) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__sfence_vma_req = 0U;
            }
            if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__mmu_valid) {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_vaddr 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__vaddr;
                vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_satp 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_satp;
                vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_mstatus 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus;
                vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_priv 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode;
                vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_r = 0U;
                vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_w = 0U;
                vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_x = 1U;
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state = 1U;
            }
        }
        if (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT____Vcellinp__u_mmu_i__sfence_vma) 
             | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__sfence_vma_req))) {
            vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_cache_valid = 0U;
            vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l0_cache_valid = 0U;
        }
        if (((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
              >> 0x0000001fU) & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U] 
                                 >> 3U))) {
            if ((1U & (~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                          >> 0x0000001bU)))) {
                if ((1U & (~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                              >> 0x0000001aU)))) {
                    if ((0x02000000U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])) {
                        if ((0x01000000U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])) {
                            if ((1U & (~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                          >> 0x00000017U)))) {
                                if ((1U & (~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                              >> 0x00000016U)))) {
                                    if ((1U & (~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                  >> 0x00000015U)))) {
                                        if ((1U & (~ 
                                                   (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                    >> 0x00000014U)))) {
                                            if ((1U 
                                                 & (~ 
                                                    (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                     >> 0x00000013U)))) {
                                                if (
                                                    (1U 
                                                     & (~ 
                                                        (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                         >> 0x00000012U)))) {
                                                    if (
                                                        (1U 
                                                         & (~ 
                                                            (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                             >> 0x00000011U)))) {
                                                        if (
                                                            (1U 
                                                             & (~ 
                                                                (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                                 >> 0x00000010U)))) {
                                                            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus 
                                                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__newv;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    } else if ((0x01000000U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])) {
                        if ((0x00800000U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])) {
                            if ((1U & (~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                          >> 0x00000016U)))) {
                                if ((1U & (~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                              >> 0x00000015U)))) {
                                    if ((1U & (~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                  >> 0x00000014U)))) {
                                        if ((1U & (~ 
                                                   (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                    >> 0x00000013U)))) {
                                            if ((1U 
                                                 & (~ 
                                                    (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                     >> 0x00000012U)))) {
                                                if (
                                                    (1U 
                                                     & (~ 
                                                        (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                         >> 0x00000011U)))) {
                                                    if (
                                                        (1U 
                                                         & (~ 
                                                            (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                             >> 0x00000010U)))) {
                                                        if (
                                                            ((3U 
                                                              == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode)) 
                                                             | ((1U 
                                                                 == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode)) 
                                                                & (~ 
                                                                   (vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus 
                                                                    >> 0x14U))))) {
                                                            __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_satp_sv32__38__v 
                                                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__newv;
                                                            __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_satp_sv32__38__Vfuncout 
                                                                = __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_satp_sv32__38__v;
                                                            vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_satp 
                                                                = __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_satp_sv32__38__Vfuncout;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        } else if ((1U & (~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                             >> 0x00000016U)))) {
                            if ((1U & (~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                          >> 0x00000015U)))) {
                                if ((1U & (~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                              >> 0x00000014U)))) {
                                    if ((1U & (~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                  >> 0x00000013U)))) {
                                        if ((1U & (~ 
                                                   (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                    >> 0x00000012U)))) {
                                            if ((1U 
                                                 & (~ 
                                                    (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                     >> 0x00000011U)))) {
                                                if (
                                                    (1U 
                                                     & (~ 
                                                        (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                         >> 0x00000010U)))) {
                                                    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus 
                                                        = 
                                                        ((0xfff3feddU 
                                                          & vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus) 
                                                         | (0x000c0122U 
                                                            & vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__newv));
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        if (vlSelfRef.v1_tb__DOT__dut__DOT__set_trap) {
            if (vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__trap_to_s) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus 
                    = ((0xffffffdfU & vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus) 
                       | (0x00000020U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sstatus 
                                         << 4U)));
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus 
                    = (0xfffffffdU & vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus);
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus 
                    = ((0xfffffeffU & vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus) 
                       | (0x00000100U & ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode) 
                                         << 8U)));
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode = 1U;
            } else {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus 
                    = ((0xffffff7fU & vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus) 
                       | (0x00000080U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus 
                                         << 4U)));
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus 
                    = (0xfffffff7U & vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus);
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus 
                    = ((0xffffe7ffU & vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus) 
                       | ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode) 
                          << 0x0000000bU));
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode = 3U;
            }
        }
        if ((8U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U])) {
            if ((0x00000400U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode 
                    = (1U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sstatus 
                             >> 8U));
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus 
                    = (0xfffdffffU & vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus);
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus 
                    = ((0xfffffffdU & vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus) 
                       | (2U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sstatus 
                                >> 4U)));
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus 
                    = (0x00000020U | vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus);
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus 
                    = (0xfffffeffU & vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus);
            }
            if ((0x00000200U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode 
                    = (3U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus 
                             >> 0x0bU));
                if ((3U != (3U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus 
                                  >> 0x0bU)))) {
                    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus 
                        = (0xfffdffffU & vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus);
                }
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus 
                    = ((0xfffffff7U & vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus) 
                       | (8U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus 
                                >> 4U)));
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus 
                    = (0x00000080U | vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus);
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus 
                    = (0xffffe7ffU & vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus);
            }
        }
        if (vlSelfRef.v1_tb__DOT__dut__DOT__ecall_m) {
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus 
                = ((0xffffff7fU & vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus) 
                   | (0x00000080U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus 
                                     << 4U)));
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus 
                = (0xfffffff7U & vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus);
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus 
                = ((0xffffe7ffU & vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus) 
                   | ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode) 
                      << 0x0000000bU));
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode = 3U;
        }
        if (vlSelfRef.v1_tb__DOT__dut__DOT__d_pf) {
            VL_ASSIGN_W(260, vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit, Vv1_tb__ConstPool__CONST_h478702bb_0);
            VL_ASSIGN_W(260, vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb, Vv1_tb__ConstPool__CONST_h478702bb_0);
            VL_ASSIGN_W(259, vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem, Vv1_tb__ConstPool__CONST_h09420029_0);
            VL_ASSIGN_W(227, vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex, Vv1_tb__ConstPool__CONST_hd5724acc_0);
        } else {
            if ((8U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[8U])) {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[0U] 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[0U];
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[1U] 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[1U];
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[2U] 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[2U];
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[3U] 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[3U];
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[4U] 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[4U];
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[5U] 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[5U];
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[6U] 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[6U];
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[7U] 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[7U];
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U] 
                    = (8U | (7U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[8U]));
            } else {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U] 
                    = (7U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U]);
            }
            if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_fire) {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[3U] 
                    = ((1U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[3U]) 
                       | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[3U] 
                          << 1U));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[4U] 
                    = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[3U] 
                        >> 0x0000001fU) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[4U] 
                                           << 1U));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[5U] 
                    = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[4U] 
                        >> 0x0000001fU) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[5U] 
                                           << 1U));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[6U] 
                    = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[5U] 
                        >> 0x0000001fU) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[6U] 
                                           << 1U));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[7U] 
                    = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[6U] 
                        >> 0x0000001fU) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[7U] 
                                           << 1U));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[8U] 
                    = (0x0000000fU & (8U | ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[7U] 
                                             >> 0x0000001fU) 
                                            | (6U & 
                                               (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[8U] 
                                                << 1U)))));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[1U] 
                    = ((0xfffffffeU & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[1U]) 
                       | ((1U == (3U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[6U] 
                                        >> 3U))) ? 
                          ((0x00002000U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[6U])
                            ? ((0x00001000U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[6U])
                                ? ((0x00000800U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[6U])
                                    ? (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[2U] 
                                       >= vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[1U])
                                    : (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[2U] 
                                       < vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[1U]))
                                : ((0x00000800U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[6U])
                                    ? VL_GTES_III(32, vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[2U], vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[1U])
                                    : VL_LTS_III(32, vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[2U], vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[1U])))
                            : ((~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[6U] 
                                   >> 0x0000000cU)) 
                               & ((0x00000800U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[6U])
                                   ? (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[1U] 
                                      != vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[2U])
                                   : (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[1U] 
                                      == vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[2U]))))
                           : (2U == (3U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[6U] 
                                           >> 3U)))));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[1U] 
                    = ((1U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[1U]) 
                       | ((IData)((((QData)((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[2U])) 
                                    << 0x00000020U) 
                                   | (QData)((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[0U])))) 
                          << 1U));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[2U] 
                    = (((IData)((((QData)((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[2U])) 
                                  << 0x00000020U) | (QData)((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[0U])))) 
                        >> 0x0000001fU) | ((IData)(
                                                   ((((QData)((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[2U])) 
                                                      << 0x00000020U) 
                                                     | (QData)((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[0U]))) 
                                                    >> 0x00000020U)) 
                                           << 1U));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[3U] 
                    = ((0xfffffffeU & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[3U]) 
                       | ((IData)(((((QData)((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[2U])) 
                                     << 0x00000020U) 
                                    | (QData)((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[0U]))) 
                                   >> 0x00000020U)) 
                          >> 0x0000001fU));
                if ((0U == (3U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[6U] 
                                  >> 5U)))) {
                    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[0U] 
                        = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[0U];
                } else if ((1U == (3U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[6U] 
                                         >> 5U)))) {
                    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__funct3 
                        = (7U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[6U] 
                                 >> 0x0000000bU));
                    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__low2 
                        = (3U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[0U]);
                    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__raw_data 
                        = ((IData)(((0x00001000U == 
                                     (0x00003800U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl[2U])) 
                                    & (0xf004fff0U 
                                       == vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[0U])))
                            ? vlSelfRef.v1_tb__DOT__dut__DOT__counter
                            : (((~ (0U != (3U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl[2U] 
                                                 >> 0x0000000bU)))) 
                                & (0xf00400f4U == vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[0U]))
                                ? 1U : vlSelfRef.v1_tb__DOT__rd));
                    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__byte_data 
                        = (0x000000ffU & ((0U == (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__low2))
                                           ? __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__raw_data
                                           : ((1U == (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__low2))
                                               ? (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__raw_data 
                                                  >> 8U)
                                               : ((2U 
                                                   == (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__low2))
                                                   ? 
                                                  (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__raw_data 
                                                   >> 0x10U)
                                                   : 
                                                  (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__raw_data 
                                                   >> 0x18U)))));
                    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__half_data 
                        = (0x0000ffffU & ((2U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__low2))
                                           ? (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__raw_data 
                                              >> 0x10U)
                                           : __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__raw_data));
                    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT____VlemCall_7__load_result 
                        = ((4U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__funct3))
                            ? ((2U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__funct3))
                                ? __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__raw_data
                                : ((1U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__funct3))
                                    ? (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__half_data)
                                    : (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__byte_data)))
                            : ((2U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__funct3))
                                ? __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__raw_data
                                : ((1U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__funct3))
                                    ? (((- (IData)(
                                                   (1U 
                                                    & ((IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__half_data) 
                                                       >> 0x0fU)))) 
                                        << 0x00000010U) 
                                       | (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__half_data))
                                    : (((- (IData)(
                                                   (1U 
                                                    & ((IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__byte_data) 
                                                       >> 7U)))) 
                                        << 8U) | (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__12__byte_data)))));
                    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[0U] 
                        = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT____VlemCall_7__load_result;
                } else {
                    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[0U] 
                        = ((2U == (3U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[6U] 
                                         >> 5U))) ? 
                           ((IData)(4U) + vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[3U])
                            : vlSelfRef.v1_tb__DOT__dut__DOT__csr_rdata);
                }
            } else {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[8U] 
                    = (7U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[8U]);
            }
            if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_fire) {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[0U] 
                    = ((3U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__state))
                        ? vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__multi_result
                        : ((0x00040000U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U])
                            ? (((0x00010000U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U])
                                 ? (VL_SHIFTRS_III(32,32,5, vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1, 
                                                   (0x0000001fU 
                                                    & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_2)) 
                                    & (- (IData)((IData)(
                                                         (0x00004000U 
                                                          == 
                                                          (0x0000c000U 
                                                           & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U]))))))
                                 : ((- (IData)((1U 
                                                & (~ 
                                                   (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U] 
                                                    >> 0x0000000eU))))) 
                                    & ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1 
                                        - vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_2) 
                                       & (- (IData)(
                                                    (1U 
                                                     & (~ 
                                                        (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U] 
                                                         >> 0x0000000fU)))))))) 
                               & (- (IData)((1U & (~ 
                                                   (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U] 
                                                    >> 0x00000011U))))))
                            : ((0x00020000U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U])
                                ? ((0x00010000U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U])
                                    ? ((0x00008000U 
                                        & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U])
                                        ? (1U & ((- (IData)(
                                                            (1U 
                                                             & (~ 
                                                                (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U] 
                                                                 >> 0x0000000eU))))) 
                                                 & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1 
                                                    >> 
                                                    (0x0000001fU 
                                                     & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_2))))
                                        : ((0x00004000U 
                                            & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U])
                                            ? (1U & 
                                               (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1 
                                                >> 
                                                (0x0000000fU 
                                                 & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_2)))
                                            : ((((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_7) 
                                                 + vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1) 
                                                << 0x00000010U) 
                                               | (0x0000ffffU 
                                                  & ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_6) 
                                                     + 
                                                     (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_2 
                                                      >> 0x00000010U))))))
                                    : (((0x00004000U 
                                         & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U])
                                         ? ((((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_2 
                                               >> 0x00000010U) 
                                              + (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1 
                                                 >> 0x00000010U)) 
                                             << 0x00000010U) 
                                            | (0x0000ffffU 
                                               & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1 
                                                  + vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_2)))
                                         : (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_7) 
                                             << 0x00000010U) 
                                            | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_6))) 
                                       & (- (IData)(
                                                    (1U 
                                                     & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U] 
                                                        >> 0x0000000fU))))))
                                : ((0x00010000U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U])
                                    ? ((0x00008000U 
                                        & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U])
                                        ? ((0x00004000U 
                                            & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U])
                                            ? (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1 
                                               & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_2)
                                            : (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1 
                                               | vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_2))
                                        : ((0x00004000U 
                                            & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U])
                                            ? (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1 
                                               >> (0x0000001fU 
                                                   & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_2))
                                            : vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8))
                                    : ((0x00008000U 
                                        & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U])
                                        ? ((0x00004000U 
                                            & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U])
                                            ? (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1 
                                               < vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_2)
                                            : VL_LTS_III(32, vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1, vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_2))
                                        : ((0x00004000U 
                                            & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U])
                                            ? (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1 
                                               << (0x0000001fU 
                                                   & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_2))
                                            : (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1 
                                               + vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_2)))))));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[1U] 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[0U];
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[2U] 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[1U];
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[3U] 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[2U];
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[4U] 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[3U];
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[5U] 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[4U];
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[6U] 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[5U];
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[7U] 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[6U];
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[8U] 
                    = (7U & (4U | (3U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[7U])));
            } else if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_fire) {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[8U] 
                    = (3U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[8U]);
            }
            if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_fire) {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[0U] 
                    = (IData)((((QData)((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_reg_data_1)) 
                                << 0x00000020U) | (QData)((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_reg_data_2))));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[1U] 
                    = (IData)(((((QData)((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_reg_data_1)) 
                                 << 0x00000020U) | (QData)((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_reg_data_2))) 
                               >> 0x00000020U));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[2U] 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[0U];
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[3U] 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[1U];
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[4U] 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[2U];
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[5U] 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[3U];
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[6U] 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[4U];
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[7U] 
                    = (4U | (3U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[5U]));
            } else if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_fire) {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[7U] 
                    = (3U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[7U]);
            }
        }
        if (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_flush_sig) {
            vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__discard_walk = 1U;
            vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[0U] = 0U;
            vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[1U] = 0U;
            vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[2U] = 0U;
            vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[3U] = 0U;
            vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[4U] = 0U;
            vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[5U] = 0U;
        } else {
            if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__mmu_valid) {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__discard_walk = 0U;
            }
            if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__pop) {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[0U] 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__fifo_fetch_pc;
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[1U] 
                    = (((((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__illegal_vm)) 
                          & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csr_any)) 
                         << 0x0000001fU) | ((((((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csrrsi) 
                                                | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csrrs))
                                                ? 1U
                                                : (2U 
                                                   & (- (IData)(
                                                                ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csrrci) 
                                                                 | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csrrc)))))) 
                                              & (- (IData)(
                                                           (1U 
                                                            & (~ 
                                                               ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csrrwi) 
                                                                | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csrrw))))))) 
                                             << 0x0000001dU) 
                                            | ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csri) 
                                               << 0x0000001cU))) 
                       | ((0x0ffff800U & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                          >> 4U)) | 
                          ((((((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_sret_w) 
                               << 5U) | (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_mret_w) 
                                          << 4U) | 
                                         (((0U == (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                   >> 0x00000014U)) 
                                           & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1)) 
                                          << 3U))) 
                             | (((3U == (0x0000007fU 
                                         & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                 << 2U) | (((0x23U 
                                             == (0x0000007fU 
                                                 & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                            << 1U) 
                                           | ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_R_type_w) 
                                              | ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_14) 
                                                 | ((0x23U 
                                                     == 
                                                     (0x0000007fU 
                                                      & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                                    | ((0x63U 
                                                        == 
                                                        (0x0000007fU 
                                                         & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                                       | ((0x67U 
                                                           == 
                                                           (0x0000007fU 
                                                            & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                                          | ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_sfence_vma_w) 
                                                             | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_27)))))))))) 
                            << 5U) | (((((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_R_type_w) 
                                         | ((0x23U 
                                             == (0x0000007fU 
                                                 & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                            | ((0x63U 
                                                == 
                                                (0x0000007fU 
                                                 & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                               | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_sfence_vma_w)))) 
                                        << 4U) | (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_R_type_w) 
                                                   << 3U) 
                                                  | ((0x13U 
                                                      == 
                                                      (0x0000007fU 
                                                       & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                                     << 2U))) 
                                      | ((((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_R_type_w) 
                                           | ((0x13U 
                                               == (0x0000007fU 
                                                   & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                              | (((3U 
                                                   == 
                                                   (0x0000007fU 
                                                    & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                                  & ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_25) 
                                                     | ((5U 
                                                         == 
                                                         (7U 
                                                          & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                             >> 0x0000000cU))) 
                                                        | (4U 
                                                           == 
                                                           (7U 
                                                            & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                               >> 0x0000000cU)))))) 
                                                 | ((0x23U 
                                                     == 
                                                     (0x0000007fU 
                                                      & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                                    & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_25))))) 
                                          << 1U) | 
                                         (((1U != (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode)) 
                                           & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_sret_w)) 
                                          | (((3U != (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode)) 
                                              & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_mret_w)) 
                                             | (((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_pulp)) 
                                                 & (0x7bU 
                                                    == 
                                                    (0x0000007fU 
                                                     & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data))) 
                                                | (((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__accel)) 
                                                    & (0x0bU 
                                                       == 
                                                       (0x0000007fU 
                                                        & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data))) 
                                                   | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__illegal_vm))))))))));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[2U] 
                    = ((0xfffffff8U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[2U]) 
                       | (((IData)((0x0000000fU == 
                                    (0x0000707fU & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data))) 
                           << 2U) | (((IData)((0x0000100fU 
                                               == (0x000fffffU 
                                                   & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data))) 
                                      << 1U) | ((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__illegal_vm)) 
                                                & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_sfence_vma_w)))));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[2U] 
                    = ((7U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[2U]) 
                       | (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_fetch_pc 
                          << 3U));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[3U] 
                    = ((0xfffffff8U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[3U]) 
                       | (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_fetch_pc 
                          >> 0x0000001dU));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[3U] 
                    = ((0xfff80007U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[3U]) 
                       | ((((((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__rol16)
                               ? 0x0000000aU : ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__add16)
                                                 ? 0x0000000bU
                                                 : 
                                                ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__chain16)
                                                  ? 0x0000000cU
                                                  : 
                                                 ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__lut4)
                                                   ? 0x0000000dU
                                                   : 
                                                  ((0x48005033U 
                                                    == 
                                                    (0xfe00707fU 
                                                     & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data))
                                                    ? 0x0000000eU
                                                    : 
                                                   ((0x8000007bU 
                                                     == 
                                                     (0xfe00707fU 
                                                      & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data))
                                                     ? 8U
                                                     : 
                                                    ((0x9000107bU 
                                                      == 
                                                      (0xfe00707fU 
                                                       & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data))
                                                      ? 9U
                                                      : 
                                                     ((IData)(
                                                              ((0U 
                                                                == 
                                                                (0x00007000U 
                                                                 & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                                               & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_0)))
                                                       ? 0x00000018U
                                                       : 
                                                      ((IData)(
                                                               ((0x00001000U 
                                                                 == 
                                                                 (0x00007000U 
                                                                  & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                                                & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_0)))
                                                        ? 0x00000019U
                                                        : 
                                                       ((IData)(
                                                                ((0x00002000U 
                                                                  == 
                                                                  (0x00007000U 
                                                                   & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                                                 & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_0)))
                                                         ? 0x0000001aU
                                                         : 
                                                        ((IData)(
                                                                 ((0x00003000U 
                                                                   == 
                                                                   (0x00007000U 
                                                                    & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                                                  & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_0)))
                                                          ? 0x0000001bU
                                                          : 
                                                         ((IData)(
                                                                  ((0x00004000U 
                                                                    == 
                                                                    (0x00007000U 
                                                                     & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                                                   & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_0)))
                                                           ? 0x0000001cU
                                                           : 
                                                          ((IData)(
                                                                   ((0x00005000U 
                                                                     == 
                                                                     (0x00007000U 
                                                                      & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                                                    & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_0)))
                                                            ? 0x0000001dU
                                                            : 
                                                           ((IData)(
                                                                    ((0x00006000U 
                                                                      == 
                                                                      (0x00007000U 
                                                                       & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                                                     & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_0)))
                                                             ? 0x0000001eU
                                                             : 
                                                            (0x0000001fU 
                                                             & (((0x33U 
                                                                  == 
                                                                  (0x0000007fU 
                                                                   & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data))
                                                                  ? (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_16)
                                                                  : 
                                                                 ((IData)(
                                                                          (0x00005013U 
                                                                           == 
                                                                           (0x0000707fU 
                                                                            & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)))
                                                                   ? (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_16)
                                                                   : 
                                                                  (7U 
                                                                   & ((- (IData)(
                                                                                (0x13U 
                                                                                == 
                                                                                (0x0000007fU 
                                                                                & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)))) 
                                                                      & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                                         >> 0x0000000cU))))) 
                                                                | (- (IData)((IData)(
                                                                                ((0x00007000U 
                                                                                == 
                                                                                (0x00007000U 
                                                                                & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                                                                & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_0))))))))))))))))))))) 
                             << 0x0000000bU) | (0x00000700U 
                                                & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                   >> 4U))) 
                           | (((((((0x63U == (0x0000007fU 
                                              & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                   | ((0x6fU == (0x0000007fU 
                                                 & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                      | (0x17U == (0x0000007fU 
                                                   & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)))) 
                                  << 3U) | (4U & ((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_R_type_w)) 
                                                  << 2U))) 
                                | (((0x23U == (0x0000007fU 
                                               & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                    << 1U) | ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csr_any)
                                               ? (0U 
                                                  != 
                                                  (0x0000001fU 
                                                   & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                      >> 7U)))
                                               : ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_17) 
                                                  | ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_0) 
                                                     | ((3U 
                                                         == 
                                                         (0x0000007fU 
                                                          & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                                        | ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_15) 
                                                           | (((0x33U 
                                                                == 
                                                                (0x0000007fU 
                                                                 & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                                               & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_26)) 
                                                              | (((0x13U 
                                                                   == 
                                                                   (0x0000007fU 
                                                                    & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                                                  & ((0U 
                                                                      == 
                                                                      (7U 
                                                                       & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                                          >> 0x0000000cU))) 
                                                                     | ((2U 
                                                                         == 
                                                                         (7U 
                                                                          & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                                             >> 0x0000000cU))) 
                                                                        | ((3U 
                                                                            == 
                                                                            (7U 
                                                                             & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                                                >> 0x0000000cU))) 
                                                                           | ((4U 
                                                                               == 
                                                                               (7U 
                                                                                & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                                                >> 0x0000000cU))) 
                                                                              | ((6U 
                                                                                == 
                                                                                (7U 
                                                                                & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                                                >> 0x0000000cU))) 
                                                                                | ((7U 
                                                                                == 
                                                                                (7U 
                                                                                & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                                                >> 0x0000000cU))) 
                                                                                | ((IData)(
                                                                                ((0x00005000U 
                                                                                == 
                                                                                (0x00007000U 
                                                                                & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                                                                & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_26))) 
                                                                                | (IData)(
                                                                                (0x00001000U 
                                                                                == 
                                                                                (0xfe007000U 
                                                                                & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data))))))))))) 
                                                                 | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_4)))))))))) 
                               << 4U) | ((((3U == (0x0000007fU 
                                                   & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data))
                                            ? 1U : 
                                           ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_4)
                                             ? 2U : 
                                            (3U & (- (IData)((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csr_any)))))) 
                                          << 2U) | 
                                         ((0x63U == 
                                           (0x0000007fU 
                                            & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data))
                                           ? 1U : (2U 
                                                   & (- (IData)(
                                                                (((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_sfence_vma_w)) 
                                                                  & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1)) 
                                                                 | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_4))))))))) 
                          << 3U));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[3U] 
                    = ((0x0007ffffU & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[3U]) 
                       | (((0x6fU == (0x0000007fU & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data))
                            ? ((((0x00000ffeU & ((- (IData)(
                                                            (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                             >> 0x0000001fU))) 
                                                 << 1U)) 
                                 | (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                    >> 0x0000001fU)) 
                                << 0x00000014U) | (
                                                   (((0x000001feU 
                                                      & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                         >> 0x0000000bU)) 
                                                     | (1U 
                                                        & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                           >> 0x00000014U))) 
                                                    << 0x0000000bU) 
                                                   | (0x000007feU 
                                                      & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                         >> 0x00000014U))))
                            : ((0x63U == (0x0000007fU 
                                          & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data))
                                ? (((- (IData)((vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                >> 0x0000001fU))) 
                                    << 0x0000000dU) 
                                   | ((((2U & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                               >> 0x0000001eU)) 
                                        | (1U & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                 >> 7U))) 
                                       << 0x0000000bU) 
                                      | ((0x000007e0U 
                                          & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                             >> 0x00000014U)) 
                                         | (0x0000001eU 
                                            & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                               >> 7U)))))
                                : ((0x23U == (0x0000007fU 
                                              & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data))
                                    ? (((- (IData)(
                                                   (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                    >> 0x0000001fU))) 
                                        << 0x0000000cU) 
                                       | ((0x00000fe0U 
                                           & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                              >> 0x00000014U)) 
                                          | (0x0000001fU 
                                             & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                >> 7U))))
                                    : (((0x67U == (0x0000007fU 
                                                   & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                        | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_14))
                                        ? (((- (IData)(
                                                       (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                        >> 0x0000001fU))) 
                                            << 0x0000000cU) 
                                           | (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                              >> 0x00000014U))
                                        : (0xfffff000U 
                                           & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                              & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_15))))))))) 
                          << 0x00000013U));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[4U] 
                    = ((0xfff80000U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[4U]) 
                       | (((0x6fU == (0x0000007fU & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data))
                            ? ((((0x00000ffeU & ((- (IData)(
                                                            (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                             >> 0x0000001fU))) 
                                                 << 1U)) 
                                 | (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                    >> 0x0000001fU)) 
                                << 0x00000014U) | (
                                                   (((0x000001feU 
                                                      & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                         >> 0x0000000bU)) 
                                                     | (1U 
                                                        & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                           >> 0x00000014U))) 
                                                    << 0x0000000bU) 
                                                   | (0x000007feU 
                                                      & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                         >> 0x00000014U))))
                            : ((0x63U == (0x0000007fU 
                                          & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data))
                                ? (((- (IData)((vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                >> 0x0000001fU))) 
                                    << 0x0000000dU) 
                                   | ((((2U & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                               >> 0x0000001eU)) 
                                        | (1U & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                 >> 7U))) 
                                       << 0x0000000bU) 
                                      | ((0x000007e0U 
                                          & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                             >> 0x00000014U)) 
                                         | (0x0000001eU 
                                            & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                               >> 7U)))))
                                : ((0x23U == (0x0000007fU 
                                              & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data))
                                    ? (((- (IData)(
                                                   (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                    >> 0x0000001fU))) 
                                        << 0x0000000cU) 
                                       | ((0x00000fe0U 
                                           & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                              >> 0x00000014U)) 
                                          | (0x0000001fU 
                                             & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                >> 7U))))
                                    : (((0x67U == (0x0000007fU 
                                                   & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                        | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_14))
                                        ? (((- (IData)(
                                                       (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                        >> 0x0000001fU))) 
                                            << 0x0000000cU) 
                                           | (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                              >> 0x00000014U))
                                        : (0xfffff000U 
                                           & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                              & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_15))))))))) 
                          >> 0x0000000dU));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[4U] 
                    = ((0xe007ffffU & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[4U]) 
                       | (((0x000003e0U & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                           >> 0x0000000fU)) 
                           | (0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                             >> 7U))) 
                          << 0x00000013U));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[4U] 
                    = ((0x1fffffffU & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[4U]) 
                       | (0xe0000000U & ((vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                          << 0x0000000eU) 
                                         & (((- (IData)(
                                                        (0x37U 
                                                         != 
                                                         (0x0000007fU 
                                                          & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)))) 
                                             & (- (IData)(
                                                          (1U 
                                                           & (~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csri)))))) 
                                            << 0x0000001dU))));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[5U] 
                    = ((4U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[5U]) 
                       | (3U & ((vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                 >> 0x00000012U) & 
                                (((- (IData)((0x37U 
                                              != (0x0000007fU 
                                                  & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)))) 
                                  & (- (IData)((1U 
                                                & (~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csri)))))) 
                                 >> 3U))));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[5U] 
                    = (4U | vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[5U]);
            } else if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_fire) {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[5U] 
                    = (3U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[5U]);
            }
        }
        if ((2U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__state))) {
            if ((1U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__state))) {
                if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_valid) {
                    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__state = 0U;
                }
            } else if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__mul_done) {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__multi_result 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__mul_out;
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__state = 3U;
            }
        } else if ((1U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__state))) {
            if ((4U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__state))) {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__multi_result 
                    = ((0x00008000U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U])
                        ? vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__div_remainder
                        : vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__div_quotient);
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__state = 3U;
            }
        } else if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__div_start) {
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__state = 1U;
        } else if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__mul_start) {
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__state = 2U;
        }
        if ((4U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__state))) {
            if ((2U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__state))) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__state = 0U;
            } else if ((1U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__state))) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__state = 0U;
            } else if ((1U & (~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__div_start)))) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__state = 0U;
            }
        } else if ((2U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__state))) {
            if ((1U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__state))) {
                if ((0U == vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__divisor_abs)) {
                    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__div_quotient = 0xffffffffU;
                    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__div_remainder 
                        = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1;
                } else {
                    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__div_quotient 
                        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__quotient_neg)
                            ? ((IData)(1U) + (~ vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__quotient_reg))
                            : vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__quotient_reg);
                    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__div_remainder 
                        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__remainder_neg)
                            ? ((IData)(1U) + (~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__remainder_reg)))
                            : (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__remainder_reg));
                }
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__state = 4U;
            } else if ((0U == vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__divisor_abs)) {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__quotient_reg = 0xffffffffU;
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__remainder_reg 
                    = (QData)((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__dividend_abs));
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__state = 3U;
            } else {
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__quotient_reg 
                    = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__quotient_reg 
                        << 1U) | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__rem_ge_div_w));
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__count 
                    = (0x0000003fU & ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__count) 
                                      - (IData)(1U)));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__dividend_abs 
                    = (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__dividend_abs 
                       << 1U);
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__remainder_reg 
                    = (0x00000001ffffffffULL & ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__rem_ge_div_w)
                                                 ? 
                                                (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__rem_shift_w 
                                                 - (QData)((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__divisor_abs)))
                                                 : vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__rem_shift_w));
                if ((1U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__count))) {
                    vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__state = 3U;
                }
            }
        } else if ((1U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__state))) {
            vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__dividend_abs 
                = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__dividend_is_neg)
                    ? ((IData)(1U) + (~ vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1))
                    : vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1);
            vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__divisor_abs 
                = (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__div_signed) 
                    & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_2 
                       >> 0x0000001fU)) ? ((IData)(1U) 
                                           + (~ vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_2))
                    : vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_2);
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__quotient_reg = 0U;
            vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__remainder_reg = 0ULL;
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__count = 0x20U;
            vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__quotient_neg 
                = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__div_signed) 
                   & (vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8 
                      >> 0x0000001fU));
            vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__remainder_neg 
                = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__dividend_is_neg;
            vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__div_quotient = 0U;
            vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__div_remainder = 0U;
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__state = 2U;
        } else if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__div_start) {
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__state = 1U;
        }
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__mul_done = 0U;
        if ((4U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__state))) {
            if ((1U & (~ ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__state) 
                          >> 1U)))) {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__mul_out 
                    = ((1U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__state))
                        ? ((0U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__alucon_q))
                            ? (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__mul_product_q)
                            : (IData)((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__mul_product_q 
                                       >> 0x20U))) : 
                       (((- (IData)((1U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_sum 
                                           >> 0x11U)))) 
                         << 0x00000012U) | vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_sum));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__mul_done = 1U;
            }
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__state = 0U;
        } else if ((2U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__state))) {
            if ((1U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__state))) {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_pair0 
                    = (0x0001ffffU & (((0x00010000U 
                                        & ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product[0U] 
                                            >> 0x0fU) 
                                           << 0x00000010U)) 
                                       | vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product[0U]) 
                                      + ((0x00010000U 
                                          & ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product[1U] 
                                              >> 0x0fU) 
                                             << 0x00000010U)) 
                                         | vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product[1U])));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_pair1 
                    = (0x0001ffffU & (((0x00010000U 
                                        & ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product[2U] 
                                            >> 0x0fU) 
                                           << 0x00000010U)) 
                                       | vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product[2U]) 
                                      + ((0x00010000U 
                                          & ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product[3U] 
                                              >> 0x0fU) 
                                             << 0x00000010U)) 
                                         | vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product[3U])));
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__state = 4U;
            } else {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__mul_out 
                    = (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__dot_hi 
                       + vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__dot_lo);
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__mul_done = 1U;
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__state = 0U;
            }
        } else if ((1U & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__state))) {
            if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__dotsp_b_q) {
                __VdlyVal__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v0 
                    = (0x0000ffffU & VL_MULS_III(16, 
                                                 (0x0000ffffU 
                                                  & VL_EXTENDS_II(16,8, vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_a[0U])), 
                                                 (0x0000ffffU 
                                                  & VL_EXTENDS_II(16,8, vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_b[0U]))));
                vlSelfRef.__VdlySet__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v0 = 1U;
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__state = 3U;
                __VdlyVal__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v1 
                    = (0x0000ffffU & VL_MULS_III(16, 
                                                 (0x0000ffffU 
                                                  & VL_EXTENDS_II(16,8, vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_a[1U])), 
                                                 (0x0000ffffU 
                                                  & VL_EXTENDS_II(16,8, vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_b[1U]))));
                vlSelfRef.__VdlySet__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v1 = 1U;
                __VdlyVal__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v2 
                    = (0x0000ffffU & VL_MULS_III(16, 
                                                 (0x0000ffffU 
                                                  & VL_EXTENDS_II(16,8, vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_a[2U])), 
                                                 (0x0000ffffU 
                                                  & VL_EXTENDS_II(16,8, vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_b[2U]))));
                __VdlyVal__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v3 
                    = (0x0000ffffU & VL_MULS_III(16, 
                                                 (0x0000ffffU 
                                                  & VL_EXTENDS_II(16,8, vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_a[3U])), 
                                                 (0x0000ffffU 
                                                  & VL_EXTENDS_II(16,8, vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_b[3U]))));
            } else if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__dotup_h_q) {
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__dot_lo 
                    = ((0x0000ffffU & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__data_1_q)) 
                       * (0x0000ffffU & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__data_2_q)));
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__dot_hi 
                    = ((0x0000ffffU & (IData)((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__data_1_q 
                                               >> 0x00000010U))) 
                       * (0x0000ffffU & (IData)((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__data_2_q 
                                                 >> 0x00000010U))));
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__state = 2U;
            } else {
                VL_EXTENDS_WQ(66,33, __Vtemp_22, vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__data_1_q);
                __Vtemp_23[0U] = __Vtemp_22[0U];
                __Vtemp_23[1U] = __Vtemp_22[1U];
                __Vtemp_23[2U] = (3U & __Vtemp_22[2U]);
                VL_EXTENDS_WQ(66,33, __Vtemp_25, vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__data_2_q);
                __Vtemp_26[0U] = __Vtemp_25[0U];
                __Vtemp_26[1U] = __Vtemp_25[1U];
                __Vtemp_26[2U] = (3U & __Vtemp_25[2U]);
                VL_MULS_WWW(66, __Vtemp_27, __Vtemp_23, __Vtemp_26);
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__mul_product_q 
                    = (((QData)((IData)(__Vtemp_27[1U])) 
                        << 0x00000020U) | (QData)((IData)(__Vtemp_27[0U])));
                vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__state = 5U;
            }
        } else if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__mul_start) {
            vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__data_1_q 
                = (((QData)((IData)((((1U == (3U & 
                                              (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U] 
                                               >> 0x0000000eU))) 
                                      | (2U == (3U 
                                                & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U] 
                                                   >> 0x0000000eU)))) 
                                     & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1 
                                        >> 0x1fU)))) 
                    << 0x00000020U) | (QData)((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1)));
            vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__data_2_q 
                = (((QData)((IData)(((0x00004000U == 
                                      (0x0000c000U 
                                       & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U])) 
                                     & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_2 
                                        >> 0x0000001fU)))) 
                    << 0x00000020U) | (QData)((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_2)));
            vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__alucon_q 
                = (3U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U] 
                         >> 0x0000000eU));
            vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__dotup_h_q 
                = (8U == (0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U] 
                                         >> 0x0000000eU)));
            vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__dotsp_b_q 
                = (9U == (0x0000001fU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U] 
                                         >> 0x0000000eU)));
            vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__state = 1U;
        }
    } else {
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__data_fault_misaligned = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_pending = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_memory__DOT__mmu_started = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_memory__DOT__translated = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_memory__DOT__translated_address = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_mmu_valid = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_read_valid = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_write_valid = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_address = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_write_data = 0U;
        vlSelfRef.v1_tb__DOT__pa = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__state = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__vaddr = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__mmu_valid = 0U;
        vlSelfRef.v1_tb__DOT__preq = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__fetch_done = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__fetch_busy = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__burst_count = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__burst_start_word = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_vaddr = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_satp = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_mstatus = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_priv = 3U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_r = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_w = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_x = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__cache_asid = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__d_access_fault = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_mmu_mem_valid = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__mem_addr_34bit = 0ULL;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__paddr_34bit = 0ULL;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_page_fault = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_pte = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_pte = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_cache_valid = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_cache_root_ppn = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_cache_vpn = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_cache_pte = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_cache_valid = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_cache_vpn = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_cache_pte = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__sfence_vma_req = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_mmu_done = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__i_fetch_fault_pending = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__i_access_fault = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__i_fault_vaddr = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__discard_walk = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__sfence_vma_req = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_vaddr = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_satp = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_mstatus = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_priv = 3U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_r = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_w = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_x = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_mmu_access_fault = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__paddr_34bit = 0ULL;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_page_fault = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_pte = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l0_pte = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_cache_valid = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l0_cache_valid = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_mmu_done = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus = 0x00001800U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode = 3U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_satp = 0U;
        VL_ASSIGN_W(260, vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit, Vv1_tb__ConstPool__CONST_h478702bb_0);
        VL_ASSIGN_W(260, vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb, Vv1_tb__ConstPool__CONST_h478702bb_0);
        VL_ASSIGN_W(259, vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem, Vv1_tb__ConstPool__CONST_h09420029_0);
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__state = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__multi_result = 0U;
        VL_ASSIGN_W(227, vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex, Vv1_tb__ConstPool__CONST_hd5724acc_0);
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__dividend_abs = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__state = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__divisor_abs = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__quotient_reg = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__remainder_reg = 0ULL;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__count = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__quotient_neg = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__remainder_neg = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__div_quotient = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__div_remainder = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__state = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__mul_done = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__mul_out = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__data_1_q = 0ULL;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__data_2_q = 0ULL;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__alucon_q = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__dotup_h_q = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__dotsp_b_q = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__mul_product_q = 0ULL;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__dot_lo = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__dot_hi = 0U;
        vlSelfRef.__VdlySet__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v4 = 1U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_pair0 = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_pair1 = 0U;
        vlSelfRef.__VdlySet__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v5 = 1U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[0U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[1U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[2U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[3U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[4U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[5U] = 0U;
    }
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_memory__DOT__mmu_started 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_memory__DOT__mmu_started;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_memory__DOT__translated 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_memory__DOT__translated;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_memory__DOT__translated_address 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_memory__DOT__translated_address;
    vlSelfRef.v1_tb__DOT__dut__DOT__data_fault_misaligned 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__data_fault_misaligned;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_pending 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_pending;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__fetch_pc 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__fetch_pc;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__state 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__state;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__burst_count 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__burst_count;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_target 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_target;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_mmu_valid 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_mmu_valid;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_pte 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_pte;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_cache_pte 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_cache_pte;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_cache_vpn 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_cache_vpn;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_cache_valid 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_cache_valid;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_cache_pte 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_cache_pte;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__sfence_vma_req 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__sfence_vma_req;
    vlSelfRef.v1_tb__DOT__rv = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_mmu_mem_valid) 
                                | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_read_valid));
    vlSelfRef.v1_tb__DOT__ra = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_mmu_mem_valid)
                                 ? (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__mem_addr_34bit)
                                 : vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_address);
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_mmu_fault 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__d_access_fault) 
           | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_page_fault));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l0_pte 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l0_pte;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__mmu_valid 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__mmu_valid;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__vaddr 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__vaddr;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__sfence_vma_req 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__sfence_vma_req;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_mmu_fault 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_page_fault) 
           | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_mmu_access_fault));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__opcode_read_pc 
        = ((0xffffffe0U & vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__vaddr) 
           + ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__burst_count) 
              << 2U));
    if ((1U & (~ (IData)(vlSelfRef.v1_tb__DOT__reset_n)))) {
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l0_cache_vpn = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l0_cache_pte = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_cache_pte = 0U;
    }
    vlSelfRef.v1_tb__DOT__dut__DOT__fifo_req_ready 
        = ((3U != (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state)) 
           & (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_active)
                ? (0U != (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_count))
                : (0U != (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_count))) 
              & (4U != (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state))));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sstatus 
        = (0x000c0122U & vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus);
    if ((8U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U])) {
        __Vtemp_4[0U] = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[5U] 
                          << 0x0000001fU) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[4U] 
                                             >> 1U));
        __Vtemp_4[1U] = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[6U] 
                          << 0x0000001fU) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[5U] 
                                             >> 1U));
        __Vtemp_4[2U] = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[7U] 
                          << 0x0000001fU) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[6U] 
                                             >> 1U));
        __Vtemp_4[3U] = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U] 
                          << 0x0000001fU) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[7U] 
                                             >> 1U));
        __Vtemp_4[4U] = (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U] 
                         >> 1U);
    } else {
        __Vtemp_4[0U] = 0U;
        __Vtemp_4[1U] = 0U;
        __Vtemp_4[2U] = 0U;
        __Vtemp_4[3U] = 0U;
        __Vtemp_4[4U] = 0U;
    }
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
        = __Vtemp_4[0U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[1U] 
        = __Vtemp_4[1U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[2U] 
        = __Vtemp_4[2U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[3U] 
        = __Vtemp_4[3U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[4U] 
        = (3U & __Vtemp_4[4U]);
    __VdfgRegularize_h6e95ff9d_0_28 = (1U & (IData)(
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
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_9 = (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[1U] 
                                                & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U] 
                                                   >> 3U));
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
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_10 = (1U 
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
                                                     & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_9))));
    vlSelfRef.v1_tb__DOT__dut__DOT__counter = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__counter;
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
    __VdfgRegularize_h6e95ff9d_0_31 = ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_10) 
                                       & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U] 
                                          >> 3U));
    __VdfgRegularize_h6e95ff9d_0_30 = (1U & (IData)(
                                                    ((0U 
                                                      != 
                                                      (0x00000e02U 
                                                       & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[4U])) 
                                                     | (0U 
                                                        == 
                                                        (3U 
                                                         & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[6U] 
                                                            >> 4U))))));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__early_branch_valid 
        = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[1U] 
            & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[8U] 
               >> 3U)) & (~ (IData)(__VdfgRegularize_h6e95ff9d_0_30)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__pc_update_valid 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__early_branch_valid) 
           | (IData)(__VdfgRegularize_h6e95ff9d_0_31));
    if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__early_branch_valid) {
        __Vtemp_13[0U] = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[5U] 
                           << 0x0000001fU) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[4U] 
                                              >> 1U));
        __Vtemp_13[1U] = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[6U] 
                           << 0x0000001fU) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[5U] 
                                              >> 1U));
        __Vtemp_13[2U] = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[7U] 
                           << 0x0000001fU) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[6U] 
                                              >> 1U));
        __Vtemp_13[3U] = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[8U] 
                           << 0x0000001fU) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[7U] 
                                              >> 1U));
        __Vtemp_13[4U] = (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[8U] 
                          >> 1U);
    } else {
        __Vtemp_13[0U] = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U];
        __Vtemp_13[1U] = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[1U];
        __Vtemp_13[2U] = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[2U];
        __Vtemp_13[3U] = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[3U];
        __Vtemp_13[4U] = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[4U];
    }
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__pc_update_ctrl[0U] 
        = __Vtemp_13[0U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__pc_update_ctrl[1U] 
        = __Vtemp_13[1U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__pc_update_ctrl[2U] 
        = __Vtemp_13[2U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__pc_update_ctrl[3U] 
        = __Vtemp_13[3U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__pc_update_ctrl[4U] 
        = (3U & __Vtemp_13[4U]);
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a 
        = (0x00000fffU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[4U] 
                          >> 0x00000010U));
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__Vfuncout = 0;
    if ((0x00000800U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))) {
        __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__Vfuncout = 0U;
    } else if ((0x00000400U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))) {
        __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__Vfuncout 
            = ((0x00000200U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                ? ((0x00000100U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                    ? ((0x00000080U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                        ? ((0x00000040U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                            ? ((0x00000020U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                ? ((0x00000010U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                    ? ((8U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                        ? 0U : ((4U 
                                                 & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                                 ? 0U
                                                 : 
                                                ((2U 
                                                  & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                                  ? 0U
                                                  : 
                                                 ((1U 
                                                   & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                                   ? 0U
                                                   : vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_DMA_STATUS))))
                                    : 0U) : ((0x00000010U 
                                              & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                              ? 0U : 
                                             ((8U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                               ? ((4U 
                                                   & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                                   ? 0U
                                                   : 
                                                  ((2U 
                                                    & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                                    ? 0U
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                                     ? 0U
                                                     : vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_SA_STATUS)))
                                               : 0U)))
                            : 0U) : 0U) : 0U) : 0U);
    } else if ((0x00000200U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))) {
        __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__Vfuncout 
            = ((0x00000100U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                ? ((0x00000080U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                    ? 0U : ((0x00000040U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                             ? ((0x00000020U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                 ? 0U : ((0x00000010U 
                                          & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                          ? 0U : ((8U 
                                                   & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                                   ? 0U
                                                   : 
                                                  ((4U 
                                                    & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                                     ? 0U
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                                      ? 0U
                                                      : 
                                                     (0x00000888U 
                                                      & vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mip)))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                                      ? vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mtval
                                                      : vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mcause)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                                      ? vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mepc
                                                      : vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mscratch))))))
                             : ((0x00000020U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                 ? 0U : ((0x00000010U 
                                          & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                          ? 0U : ((8U 
                                                   & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                                   ? 0U
                                                   : 
                                                  ((4U 
                                                    & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                                     ? 0U
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                                      ? vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mtvec
                                                      : 
                                                     (0x00000888U 
                                                      & vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mie)))
                                                    : 
                                                   ((2U 
                                                     & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                                      ? 0U
                                                      : vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_medeleg)
                                                     : 
                                                    ((1U 
                                                      & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                                      ? 0x40140100U
                                                      : vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus))))))))
                : 0U);
    } else if ((0x00000100U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))) {
        if ((0x00000080U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))) {
            __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__Vfuncout 
                = ((0x00000040U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                    ? 0U : ((0x00000020U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                             ? 0U : ((0x00000010U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                      ? 0U : ((8U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                               ? 0U
                                               : ((4U 
                                                   & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                                   ? 0U
                                                   : 
                                                  ((2U 
                                                    & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                                    ? 0U
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                                     ? 0U
                                                     : vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_satp)))))));
        } else if ((0x00000040U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))) {
            if ((0x00000020U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))) {
                __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__Vfuncout = 0U;
            } else if ((0x00000010U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))) {
                __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__Vfuncout = 0U;
            } else if ((8U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))) {
                __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__Vfuncout = 0U;
            } else if ((4U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))) {
                if ((2U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))) {
                    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__Vfuncout = 0U;
                } else if ((1U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))) {
                    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__Vfuncout = 0U;
                } else {
                    vlSelfRef.__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__34__mip 
                        = vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mip;
                    vlSelfRef.__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__34__v = 0U;
                    vlSelfRef.__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__34__v 
                        = ((0xfffffffdU & vlSelfRef.__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__34__v) 
                           | (2U & (vlSelfRef.__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__34__mip 
                                    >> 2U)));
                    vlSelfRef.__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__34__v 
                        = ((0xffffffdfU & vlSelfRef.__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__34__v) 
                           | (0x00000020U & (vlSelfRef.__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__34__mip 
                                             >> 2U)));
                    vlSelfRef.__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__34__v 
                        = ((0xfffffdffU & vlSelfRef.__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__34__v) 
                           | (0x00000200U & (vlSelfRef.__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__34__mip 
                                             >> 2U)));
                    vlSelfRef.__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__34__Vfuncout 
                        = vlSelfRef.__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__34__v;
                    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__Vfuncout 
                        = vlSelfRef.__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__sip_view__34__Vfuncout;
                }
            } else {
                __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__Vfuncout 
                    = ((2U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                        ? ((1U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                            ? vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_stval
                            : vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_scause)
                        : ((1U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                            ? vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sepc
                            : vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sscratch));
            }
        } else {
            __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__Vfuncout 
                = ((0x00000020U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                    ? 0U : ((0x00000010U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                             ? 0U : ((8U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                      ? 0U : ((4U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                               ? ((2U 
                                                   & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                                   ? 0U
                                                   : 
                                                  ((1U 
                                                    & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                                    ? vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_stvec
                                                    : 
                                                   (0x00000222U 
                                                    & vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sie)))
                                               : ((2U 
                                                   & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                                   ? 0U
                                                   : 
                                                  ((1U 
                                                    & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__a))
                                                    ? 0U
                                                    : 
                                                   (0x000c0122U 
                                                    & vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus)))))));
        }
    } else {
        __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__Vfuncout = 0U;
    }
    vlSelfRef.v1_tb__DOT__dut__DOT__csr_rdata = __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__33__Vfuncout;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__load_valid 
        = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[4U] 
            >> 7U) & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[8U] 
                      >> 2U));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__store_valid 
        = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[4U] 
            >> 6U) & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[8U] 
                      >> 2U));
    if ((4U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[8U])) {
        __Vtemp_15[0U] = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[4U];
        __Vtemp_15[1U] = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[5U];
        __Vtemp_15[2U] = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[6U];
        __Vtemp_15[3U] = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[7U];
        __Vtemp_15[4U] = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[8U];
    } else {
        __Vtemp_15[0U] = 0U;
        __Vtemp_15[1U] = 0U;
        __Vtemp_15[2U] = 0U;
        __Vtemp_15[3U] = 0U;
        __Vtemp_15[4U] = 0U;
    }
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl[0U] 
        = __Vtemp_15[0U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl[1U] 
        = __Vtemp_15[1U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl[2U] 
        = __Vtemp_15[2U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl[3U] 
        = __Vtemp_15[3U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl[4U] 
        = (3U & __Vtemp_15[4U]);
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_access 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__store_valid) 
           | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__load_valid));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__state 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__state;
    vlSelfRef.v1_tb__DOT__dut__DOT__d_pf = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__data_fault_misaligned) 
                                            | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_mmu_fault));
    vlSelfRef.v1_tb__DOT__dut__DOT__d_pf_event = ((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__fault_seen)) 
                                                  & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__d_pf));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__state 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__state;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__quotient_reg 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__quotient_reg;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__count 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__count;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__state 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__state;
    if (vlSelfRef.__VdlySet__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v0) {
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product[0U] 
            = __VdlyVal__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v0;
    }
    if (vlSelfRef.__VdlySet__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v1) {
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product[1U] 
            = __VdlyVal__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v1;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product[2U] 
            = __VdlyVal__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v2;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product[3U] 
            = __VdlyVal__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v3;
    }
    if (vlSelfRef.__VdlySet__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v4) {
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product[0U] = 0U;
    }
    if (vlSelfRef.__VdlySet__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product__v5) {
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product[1U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product[2U] = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_product[3U] = 0U;
    }
    if ((4U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[7U])) {
        __Vtemp_30[0U] = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[3U];
        __Vtemp_30[1U] = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[4U];
        __Vtemp_30[2U] = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[5U];
        __Vtemp_30[3U] = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[6U];
        __Vtemp_30[4U] = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[7U];
    } else {
        __Vtemp_30[0U] = 0U;
        __Vtemp_30[1U] = 0U;
        __Vtemp_30[2U] = 0U;
        __Vtemp_30[3U] = 0U;
        __Vtemp_30[4U] = 0U;
    }
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[0U] 
        = __Vtemp_30[0U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[1U] 
        = __Vtemp_30[1U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U] 
        = __Vtemp_30[2U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[3U] 
        = __Vtemp_30[3U];
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[4U] 
        = (3U & __Vtemp_30[4U]);
    vlSelfRef.v1_tb__DOT__dut__DOT__fifo_fetch_pc = 
        ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_active)
          ? vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_pc
          : vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_pc);
    vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__rem_shift_w 
        = (((QData)((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__remainder_reg)) 
            << 1U) | (QData)((IData)((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__dividend_abs 
                                      >> 0x0000001fU))));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_sum 
        = (0x0003ffffU & (((0x00020000U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_pair0 
                                           << 1U)) 
                           | vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_pair0) 
                          + ((0x00020000U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_pair1 
                                             << 1U)) 
                             | vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_multiplier__DOT__byte_pair1)));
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
    vlSelfRef.v1_tb__DOT__dut__DOT__ecall_m = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U] 
                                                >> 8U) 
                                               & (3U 
                                                  == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode)));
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
    vlSelfRef.v1_tb__DOT__dut__DOT__execute_task_busy 
        = (IData)((((((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[5U] 
                       | vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[7U]) 
                      | vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[8U]) 
                     >> 2U) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[8U] 
                               >> 3U)) | (IData)(__VdfgRegularize_h6e95ff9d_0_31)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__rem_ge_div_w 
        = (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__rem_shift_w 
           >= (QData)((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__divisor_abs)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_6 = ((0x0000fffeU 
                                                 & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1 
                                                    << 1U)) 
                                                | (1U 
                                                   & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1 
                                                      >> 0x0000000fU)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_7 = ((0x0000fffeU 
                                                 & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1 
                                                    >> 0x0000000fU)) 
                                                | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1 
                                                   >> 0x0000001fU));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__dividend_is_neg 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__div_signed) 
           & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1 
              >> 0x0000001fU));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8 = (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1 
                                                ^ vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_2);
    vlSelfRef.v1_tb__DOT__dut__DOT__i_pf = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__i_fetch_fault_pending) 
                                            & ((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__execute_task_busy)) 
                                               & ((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__fifo_req_ready)) 
                                                  & (vlSelfRef.v1_tb__DOT__dut__DOT__pc 
                                                     == vlSelfRef.v1_tb__DOT__dut__DOT__i_fault_vaddr))));
    v1_tb__DOT__dut__DOT__i_pf_event = ((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__fault_seen)) 
                                        & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__i_pf));
    __VdfgRegularize_h6e95ff9d_0_29 = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__i_pf) 
                                       | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__d_pf));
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
        = ((IData)(__VdfgRegularize_h6e95ff9d_0_29) 
           | (((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U] 
                >> 3U) & ((2U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__cpu_state)) 
                          | (IData)(__VdfgRegularize_h6e95ff9d_0_28))) 
              | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__early_branch_valid)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__resolved 
        = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[8U] 
            >> 3U) & ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__prediction_pending) 
                      & ((~ ((2U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__cpu_state)) 
                             | ((IData)(__VdfgRegularize_h6e95ff9d_0_29) 
                                | (((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U] 
                                     >> 3U) & (IData)(__VdfgRegularize_h6e95ff9d_0_28)) 
                                   | (IData)(__VdfgRegularize_h6e95ff9d_0_30))))) 
                         & (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__prediction_pc 
                            == ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[4U] 
                                 << 0x0000001fU) | 
                                (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[3U] 
                                 >> 1U))))));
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
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_flush 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__redirect) 
           | ((3U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state)) 
              | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__promote)));
}

void Vv1_tb___024root___nba_comb__TOP__0(Vv1_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vv1_tb___024root___nba_comb__TOP__0\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_3;
    __VdfgRegularize_h6e95ff9d_0_3 = 0;
    CData/*6:0*/ __VdfgRegularize_h6e95ff9d_0_19;
    __VdfgRegularize_h6e95ff9d_0_19 = 0;
    // Body
    __VdfgRegularize_h6e95ff9d_0_19 = (0x0000007fU 
                                       & vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__words
                                       [vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__rd]);
    vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_active)
            ? vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__words
           [vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__rd]
            : vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__words
           [vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__rd]);
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_head 
        = (((0x63U == (IData)(__VdfgRegularize_h6e95ff9d_0_19)) 
            | (0x6fU == (IData)(__VdfgRegularize_h6e95ff9d_0_19))) 
           & (0U != (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_count)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_0 = (IData)(
                                                       (0x02000033U 
                                                        == 
                                                        (0xfe00007fU 
                                                         & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_4 = ((0x6fU 
                                                 == 
                                                 (0x0000007fU 
                                                  & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                                | (0x67U 
                                                   == 
                                                   (0x0000007fU 
                                                    & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_14 = ((0x13U 
                                                  == 
                                                  (0x0000007fU 
                                                   & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                                 | (3U 
                                                    == 
                                                    (0x0000007fU 
                                                     & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_15 = ((0x37U 
                                                  == 
                                                  (0x0000007fU 
                                                   & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                                 | (0x17U 
                                                    == 
                                                    (0x0000007fU 
                                                     & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_16 = ((0x00000010U 
                                                  & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                     >> 0x0000001aU)) 
                                                 | ((8U 
                                                     & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                        >> 0x00000016U)) 
                                                    | (7U 
                                                       & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                          >> 0x0000000cU))));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_25 = ((0U 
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
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_26 = (IData)(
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
    __VdfgRegularize_h6e95ff9d_0_3 = (IData)((0x0000000bU 
                                              == (0xfe00007fU 
                                                  & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_pc 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_head)
            ? vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_pc
            : vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__opcode_read_pc);
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_27 = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csrrw) 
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
                   & (IData)(__VdfgRegularize_h6e95ff9d_0_3)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__chain16 
        = (IData)(((0x00002000U == (0x00007000U & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                   & (IData)(__VdfgRegularize_h6e95ff9d_0_3)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__lut4 
        = (IData)(((0x00003000U == (0x00007000U & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                   & (IData)(__VdfgRegularize_h6e95ff9d_0_3)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csr_any 
        = ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_27) 
           | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csri));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__accel 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__rol16) 
           | ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__add16) 
              | ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__chain16) 
                 | ((0x48005033U == (0xfe00707fU & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                    | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__lut4)))));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__illegal_vm 
        = (((0U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode)) 
            | ((1U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_priv_mode)) 
               & (vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mstatus 
                  >> 0x00000014U))) & (((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csr_any) 
                                        & (0x0180U 
                                           == (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                               >> 0x00000014U))) 
                                       | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_sfence_vma_w)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_17 = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__accel) 
                                                 | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_pulp));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_R_type_w 
        = ((0x33U == (0x0000007fU & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
           | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_17));
}

void Vv1_tb___024root___nba_comb__TOP__1(Vv1_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vv1_tb___024root___nba_comb__TOP__1\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_done;
    v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_done = 0;
    CData/*0:0*/ v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__opcode_read_valid;
    v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__opcode_read_valid = 0;
    CData/*0:0*/ v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT____Vcellinp__u_normal__push;
    v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT____Vcellinp__u_normal__push = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_34;
    __VdfgRegularize_h6e95ff9d_0_34 = 0;
    // Body
    v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__opcode_read_valid 
        = ((IData)(vlSelfRef.v1_tb__DOT__prdy) & ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__burst_count) 
                                                  >= (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__burst_start_word)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_done 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_pending) 
           & ((0x00000040U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl[0U])
               ? (IData)(vlSelfRef.v1_tb__DOT__wrdy)
               : (IData)(vlSelfRef.v1_tb__DOT__drdy)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_data 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_head)
            ? vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__words
           [vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__rd]
            : vlSelfRef.v1_tb__DOT__pd);
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__put 
        = ((IData)(v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__opcode_read_valid) 
           & ((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_killed)) 
              & ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_target) 
                 & (8U > (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_count)))));
    v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT____Vcellinp__u_normal__push 
        = ((IData)(v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__opcode_read_valid) 
           & ((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_target)) 
              & (~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_killed))));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__load_done 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__load_valid) 
           & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_done));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__store_done 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__store_valid) 
           & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_done));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_24 = ((0x6fU 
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
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__put 
        = ((0x10U > (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_count)) 
           & (IData)(v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT____Vcellinp__u_normal__push));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__memory_complete 
        = (1U & ((0x00000080U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[4U])
                  ? (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__load_done)
                  : ((~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[4U] 
                         >> 6U)) | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__store_done))));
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
                                                    | vlSelfRef.__VdfgRegularize_h6e95ff9d_0_24)) 
                                                  & ((0x63U 
                                                      == 
                                                      (0x0000007fU 
                                                       & vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_data)) 
                                                     | (0x6fU 
                                                        == 
                                                        (0x0000007fU 
                                                         & vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_data))))))))));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_fire 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__memory_complete) 
           & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[8U] 
              >> 2U));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_flush 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__redirect) 
           | ((3U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state)) 
              | (((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__promote)) 
                  & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__resolved)) 
                 | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__predict))));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_valid 
        = (IData)(((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[7U] 
                    >> 2U) & ((~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[8U] 
                                  >> 2U)) | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_fire))));
    __VdfgRegularize_h6e95ff9d_0_34 = ((0U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__state)) 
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
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__mul_start 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__is_mul_op) 
           & (IData)(__VdfgRegularize_h6e95ff9d_0_34));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__div_start 
        = (IData)(((0x00070000U == (0x00070000U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U])) 
                   & (IData)(__VdfgRegularize_h6e95ff9d_0_34)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_fire 
        = ((IData)(v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_done) 
           & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_valid));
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
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__pop 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__fifo_req_ready) 
           & ((2U != (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__cpu_state)) 
              & ((~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__id_issue[5U] 
                     >> 2U)) | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_fire))));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__take 
        = ((0U != (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_count)) 
           & ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_active) 
              & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__pop)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__take 
        = ((0U != (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_count)) 
           & ((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_active)) 
              & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__pop)));
}

void Vv1_tb___024root___timing_ready(Vv1_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vv1_tb___024root___timing_ready\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((2ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_h9d43c24b__0.ready("@(posedge v1_tb.clock)");
    }
}

void Vv1_tb___024root___timing_resume(Vv1_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vv1_tb___024root___timing_resume\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VtrigSched_h9d43c24b__0.moveToResumeQueue(
                                                          "@(posedge v1_tb.clock)");
    vlSelfRef.__VtrigSched_h9d43c24b__0.resume("@(posedge v1_tb.clock)");
    if ((8ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vv1_tb___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vv1_tb___024root___trigger_orInto__act_vec_vec\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((IData)(1U) + n);
    } while ((0U >= n));
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vv1_tb___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

bool Vv1_tb___024root___eval_phase__act(Vv1_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vv1_tb___024root___eval_phase__act\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VactExecute;
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__act
        vlSelfRef.__VactTriggered[0U] = (QData)((IData)(
                                                        (((vlSelfRef.__VdlySched.awaitingCurrentTime() 
                                                           << 3U) 
                                                          | (((~ (IData)(vlSelfRef.v1_tb__DOT__reset_n)) 
                                                              & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__v1_tb__DOT__reset_n__0)) 
                                                             << 2U)) 
                                                         | ((((IData)(vlSelfRef.v1_tb__DOT__clock) 
                                                              & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__v1_tb__DOT__clock__0))) 
                                                             << 1U) 
                                                            | ((~ (IData)(vlSelfRef.v1_tb__DOT__clock)) 
                                                               & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__v1_tb__DOT__clock__0))))));
        vlSelfRef.__Vtrigprevexpr___TOP__v1_tb__DOT__clock__0 
            = vlSelfRef.v1_tb__DOT__clock;
        vlSelfRef.__Vtrigprevexpr___TOP__v1_tb__DOT__reset_n__0 
            = vlSelfRef.v1_tb__DOT__reset_n;
    }
    Vv1_tb___024root___timing_ready(vlSelf);
    Vv1_tb___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VactTriggered, vlSelfRef.__VactTriggeredAcc);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vv1_tb___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vv1_tb___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    __VactExecute = Vv1_tb___024root___trigger_anySet__act(vlSelfRef.__VactTriggered);
    if (__VactExecute) {
        vlSelfRef.__VactTriggeredAcc.fill(0ULL);
        Vv1_tb___024root___timing_resume(vlSelf);
    }
    return (__VactExecute);
}

bool Vv1_tb___024root___eval_phase__inact(Vv1_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vv1_tb___024root___eval_phase__inact\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VinactExecute;
    // Body
    __VinactExecute = vlSelfRef.__VdlySched.awaitingZeroDelay();
    if (__VinactExecute) {
        VL_FATAL_MT("/home/haruhiko/Program/PSC_FPGA/SV2Rust/bench/v1_tb.sv", 2, "", "ZERODLY: Design Verilated with '--no-sched-zero-delay', but #0 delay executed at runtime");
    }
    return (__VinactExecute);
}

void Vv1_tb___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vv1_tb___024root___trigger_clear__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((IData)(1U) + n);
    } while ((1U > n));
}

bool Vv1_tb___024root___eval_phase__nba(Vv1_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vv1_tb___024root___eval_phase__nba\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vv1_tb___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        {
            // Inlined CFunc: _eval_nba
            if ((6ULL & vlSelfRef.__VnbaTriggered[0U])) {
                Vv1_tb___024root___nba_sequent__TOP__0(vlSelf);
            }
            if ((2ULL & vlSelfRef.__VnbaTriggered[0U])) {
                Vv1_tb___024root___nba_sequent__TOP__1(vlSelf);
            }
            if ((1ULL & vlSelfRef.__VnbaTriggered[0U])) {
                Vv1_tb___024root___nba_sequent__TOP__2(vlSelf);
            }
            if ((6ULL & vlSelfRef.__VnbaTriggered[0U])) {
                Vv1_tb___024root___nba_sequent__TOP__3(vlSelf);
            }
            if ((6ULL & vlSelfRef.__VnbaTriggered[0U])) {
                Vv1_tb___024root___nba_comb__TOP__0(vlSelf);
            }
            if ((7ULL & vlSelfRef.__VnbaTriggered[0U])) {
                Vv1_tb___024root___nba_comb__TOP__1(vlSelf);
            }
        }
        Vv1_tb___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

void Vv1_tb___024root___eval(Vv1_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vv1_tb___024root___eval\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __VnbaIterCount;
    // Body
    __VnbaIterCount = 0U;
    do {
        if (VL_UNLIKELY(((0x00002710U < __VnbaIterCount)))) {
#ifdef VL_DEBUG
            Vv1_tb___024root___dump_triggers__act(vlSelfRef.__VnbaTriggered, "nba"s);
#endif
            VL_FATAL_MT("/home/haruhiko/Program/PSC_FPGA/SV2Rust/bench/v1_tb.sv", 2, "", "DIDNOTCONVERGE: NBA region did not converge after '--converge-limit' of 10000 tries");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        vlSelfRef.__VinactIterCount = 0U;
        do {
            if (VL_UNLIKELY(((0x00002710U < vlSelfRef.__VinactIterCount)))) {
                VL_FATAL_MT("/home/haruhiko/Program/PSC_FPGA/SV2Rust/bench/v1_tb.sv", 2, "", "DIDNOTCONVERGE: Inactive region did not converge after '--converge-limit' of 10000 tries");
            }
            vlSelfRef.__VinactIterCount = ((IData)(1U) 
                                           + vlSelfRef.__VinactIterCount);
            vlSelfRef.__VactIterCount = 0U;
            do {
                if (VL_UNLIKELY(((0x00002710U < vlSelfRef.__VactIterCount)))) {
#ifdef VL_DEBUG
                    Vv1_tb___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
#endif
                    VL_FATAL_MT("/home/haruhiko/Program/PSC_FPGA/SV2Rust/bench/v1_tb.sv", 2, "", "DIDNOTCONVERGE: Active region did not converge after '--converge-limit' of 10000 tries");
                }
                vlSelfRef.__VactIterCount = ((IData)(1U) 
                                             + vlSelfRef.__VactIterCount);
                vlSelfRef.__VactPhaseResult = Vv1_tb___024root___eval_phase__act(vlSelf);
            } while (vlSelfRef.__VactPhaseResult);
            vlSelfRef.__VinactPhaseResult = Vv1_tb___024root___eval_phase__inact(vlSelf);
        } while (vlSelfRef.__VinactPhaseResult);
        vlSelfRef.__VnbaPhaseResult = Vv1_tb___024root___eval_phase__nba(vlSelf);
    } while (vlSelfRef.__VnbaPhaseResult);
}

void Vv1_tb___024root____VbeforeTrig_h9d43c24b__0(Vv1_tb___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vv1_tb___024root____VbeforeTrig_h9d43c24b__0\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)((((IData)(vlSelfRef.v1_tb__DOT__clock) 
                                   & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__v1_tb__DOT__clock__0))) 
                                  << 1U)));
    vlSelfRef.__Vtrigprevexpr___TOP__v1_tb__DOT__clock__0 
        = vlSelfRef.v1_tb__DOT__clock;
    if ((2ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h9d43c24b__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

#ifdef VL_DEBUG
void Vv1_tb___024root___eval_debug_assertions(Vv1_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vv1_tb___024root___eval_debug_assertions\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
