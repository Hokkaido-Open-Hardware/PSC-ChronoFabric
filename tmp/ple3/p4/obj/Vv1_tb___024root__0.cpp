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
    Vv1_tb___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vv1_tb___024root___eval_initial__TOP__Vtiming__1(vlSelf);
}

void Vv1_tb___024root____VbeforeTrig_h9d43c24b__0(Vv1_tb___024root* vlSelf, const char* __VeventDescription);

VlCoroutine Vv1_tb___024root___eval_initial__TOP__Vtiming__0(Vv1_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vv1_tb___024root___eval_initial__TOP__Vtiming__0\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ v1_tb__DOT____VlemLogOr_2;
    IData/*31:0*/ v1_tb__DOT____VlemExpr_0;
    IData/*31:0*/ v1_tb__DOT__unnamedblk1_1__DOT____Vrepeat0;
    v1_tb__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    // Body
    v1_tb__DOT____VlemExpr_0 = VL_VALUEPLUSARGS_INN(64, "IMAGE=%s"s, 
                                                    vlSelfRef.v1_tb__DOT__image);
    v1_tb__DOT____VlemLogOr_2 = (! v1_tb__DOT____VlemExpr_0);
    if ((1U & (~ (IData)(v1_tb__DOT____VlemLogOr_2)))) {
        vlSelfRef.v1_tb__DOT____VlemExpr_1 = VL_VALUEPLUSARGS_INI(32, "BEGIN=%h"s, 
                                                                  vlSelfRef.v1_tb__DOT__begin_pc);
        v1_tb__DOT____VlemLogOr_2 = (! vlSelfRef.v1_tb__DOT____VlemExpr_1);
    }
    if ((1U & (~ (IData)(v1_tb__DOT____VlemLogOr_2)))) {
        vlSelfRef.v1_tb__DOT____VlemExpr_3 = VL_VALUEPLUSARGS_INI(32, "END=%h"s, 
                                                                  vlSelfRef.v1_tb__DOT__end_pc);
        v1_tb__DOT____VlemLogOr_2 = (! vlSelfRef.v1_tb__DOT____VlemExpr_3);
    }
    if (VL_UNLIKELY((v1_tb__DOT____VlemLogOr_2))) {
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
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__34__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__34__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__34__v;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__34__v = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__35__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__35__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__35__v;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__35__v = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__37__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__37__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__37__v;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__37__v = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__38__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__38__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__38__v;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__38__v = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__39__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__39__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__39__v;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__39__v = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__40__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__40__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__40__v;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__40__v = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__41__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__41__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__41__v;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__41__v = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__42__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__42__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__42__v;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__42__v = 0;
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
                                                  ((((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_15) 
                                                     & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_14)) 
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
                                                            __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__37__v 
                                                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__newv;
                                                            __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__37__Vfuncout 
                                                                = 
                                                                (0xfffffffcU 
                                                                 & __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__37__v);
                                                            __Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sepc 
                                                                = __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__37__Vfuncout;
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
                                                            __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__38__v 
                                                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__newv;
                                                            __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__38__Vfuncout 
                                                                = 
                                                                (0xfffffffcU 
                                                                 & __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__38__v);
                                                            vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_stvec 
                                                                = __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__38__Vfuncout;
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
                                                            __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__34__v 
                                                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__newv;
                                                            __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__34__Vfuncout 
                                                                = 
                                                                (0xfffffffcU 
                                                                 & __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__34__v);
                                                            vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mepc 
                                                                = __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__34__Vfuncout;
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
                                                            __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__35__v 
                                                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__newv;
                                                            __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__35__Vfuncout 
                                                                = 
                                                                (0xfffffffcU 
                                                                 & __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__35__v);
                                                            vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mtvec 
                                                                = __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_tvec_direct__35__Vfuncout;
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
                __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__39__v 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__trap_sepc;
                __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__39__Vfuncout 
                    = (0xfffffffcU & __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__39__v);
                __Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sepc 
                    = __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__39__Vfuncout;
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
                __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__40__v 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__trap_sepc;
                __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__40__Vfuncout 
                    = (0xfffffffcU & __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__40__v);
                vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mepc 
                    = __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__40__Vfuncout;
            }
        }
        if ((8U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U])) {
            if ((0x00000400U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U])) {
                __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__41__v 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sepc;
                __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__41__Vfuncout 
                    = (0xfffffffcU & __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__41__v);
                __Vdly__v1_tb__DOT__dut__DOT__u_csr__DOT__csr_sepc 
                    = __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__41__Vfuncout;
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
                   + (vlSelfRef.__VdfgRegularize_h6e95ff9d_0_29 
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
            __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__42__v 
                = vlSelfRef.v1_tb__DOT__dut__DOT__pc;
            __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__42__Vfuncout 
                = (0xfffffffcU & __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__42__v);
            vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_mepc 
                = __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_epc__42__Vfuncout;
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
    IData/*31:0*/ __VdfgRegularize_h6e95ff9d_0_8;
    __VdfgRegularize_h6e95ff9d_0_8 = 0;
    IData/*31:0*/ __VdfgRegularize_h6e95ff9d_0_9;
    __VdfgRegularize_h6e95ff9d_0_9 = 0;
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
    CData/*0:0*/ __Vdly__v1_tb__DOT__engine__DOT__pending;
    __Vdly__v1_tb__DOT__engine__DOT__pending = 0;
    CData/*1:0*/ __Vdly__v1_tb__DOT__engine__DOT__core__DOT__stage;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__stage = 0;
    CData/*0:0*/ __Vdly__v1_tb__DOT__engine__DOT__core__DOT__second_half;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__second_half = 0;
    IData/*31:0*/ __Vdly__v1_tb__DOT__engine__DOT__core__DOT__vector_address;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__vector_address = 0;
    CData/*0:0*/ __Vdly__v1_tb__DOT__engine__DOT__core__DOT__busy;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__busy = 0;
    CData/*0:0*/ __Vdly__v1_tb__DOT__engine__DOT__core__DOT__queued;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__queued = 0;
    CData/*0:0*/ __Vdly__v1_tb__DOT__engine__DOT__core__DOT__bank;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__bank = 0;
    IData/*31:0*/ __Vdly__v1_tb__DOT__engine__DOT__core__DOT__ticks;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__ticks = 0;
    IData/*31:0*/ __Vdly__v1_tb__DOT__engine__DOT__core__DOT__cycles;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__cycles = 0;
    IData/*31:0*/ __Vdly__v1_tb__DOT__engine__DOT__core__DOT__active;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__active = 0;
    IData/*31:0*/ __Vdly__v1_tb__DOT__engine__DOT__core__DOT__accesses;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__accesses = 0;
    IData/*31:0*/ __Vdly__v1_tb__DOT__engine__DOT__core__DOT__pc;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__pc = 0;
    IData/*31:0*/ __Vdly__v1_tb__DOT__engine__DOT__core__DOT__cursor;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__cursor = 0;
    IData/*31:0*/ __Vdly__v1_tb__DOT__engine__DOT__core__DOT__reduction;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__reduction = 0;
    IData/*31:0*/ __Vdly__v1_tb__DOT__engine__DOT__core__DOT__input_addr;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__input_addr = 0;
    IData/*31:0*/ __Vdly__v1_tb__DOT__engine__DOT__core__DOT__state_addr;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__state_addr = 0;
    IData/*31:0*/ __Vdly__v1_tb__DOT__engine__DOT__core__DOT__code_addr;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__code_addr = 0;
    IData/*31:0*/ __Vdly__v1_tb__DOT__engine__DOT__core__DOT__code_low;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__code_low = 0;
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
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_b__v0;
    __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_b__v0 = 0;
    CData/*6:0*/ __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_b__v0;
    __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_b__v0 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_b__v0;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_b__v0 = 0;
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_b__v1;
    __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_b__v1 = 0;
    CData/*6:0*/ __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_b__v1;
    __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_b__v1 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_b__v1;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_b__v1 = 0;
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_a__v0;
    __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_a__v0 = 0;
    CData/*6:0*/ __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_a__v0;
    __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_a__v0 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_a__v0;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_a__v0 = 0;
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_a__v1;
    __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_a__v1 = 0;
    CData/*6:0*/ __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_a__v1;
    __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_a__v1 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_a__v1;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_a__v1 = 0;
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__seeds__v0;
    __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__seeds__v0 = 0;
    CData/*6:0*/ __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__seeds__v0;
    __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__seeds__v0 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__seeds__v0;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__seeds__v0 = 0;
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_b__v0;
    __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_b__v0 = 0;
    CData/*6:0*/ __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_b__v0;
    __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_b__v0 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_b__v0;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_b__v0 = 0;
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_b__v1;
    __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_b__v1 = 0;
    CData/*6:0*/ __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_b__v1;
    __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_b__v1 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_b__v1;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_b__v1 = 0;
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_a__v0;
    __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_a__v0 = 0;
    CData/*6:0*/ __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_a__v0;
    __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_a__v0 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_a__v0;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_a__v0 = 0;
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_a__v1;
    __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_a__v1 = 0;
    CData/*6:0*/ __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_a__v1;
    __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_a__v1 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_a__v1;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_a__v1 = 0;
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__seeds__v0;
    __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__seeds__v0 = 0;
    CData/*6:0*/ __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__seeds__v0;
    __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__seeds__v0 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__seeds__v0;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__seeds__v0 = 0;
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_b__v0;
    __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_b__v0 = 0;
    CData/*6:0*/ __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_b__v0;
    __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_b__v0 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_b__v0;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_b__v0 = 0;
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_b__v1;
    __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_b__v1 = 0;
    CData/*6:0*/ __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_b__v1;
    __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_b__v1 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_b__v1;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_b__v1 = 0;
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_a__v0;
    __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_a__v0 = 0;
    CData/*6:0*/ __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_a__v0;
    __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_a__v0 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_a__v0;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_a__v0 = 0;
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_a__v1;
    __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_a__v1 = 0;
    CData/*6:0*/ __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_a__v1;
    __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_a__v1 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_a__v1;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_a__v1 = 0;
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__seeds__v0;
    __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__seeds__v0 = 0;
    CData/*6:0*/ __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__seeds__v0;
    __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__seeds__v0 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__seeds__v0;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__seeds__v0 = 0;
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_b__v0;
    __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_b__v0 = 0;
    CData/*6:0*/ __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_b__v0;
    __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_b__v0 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_b__v0;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_b__v0 = 0;
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_b__v1;
    __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_b__v1 = 0;
    CData/*6:0*/ __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_b__v1;
    __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_b__v1 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_b__v1;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_b__v1 = 0;
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_a__v0;
    __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_a__v0 = 0;
    CData/*6:0*/ __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_a__v0;
    __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_a__v0 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_a__v0;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_a__v0 = 0;
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_a__v1;
    __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_a__v1 = 0;
    CData/*6:0*/ __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_a__v1;
    __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_a__v1 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_a__v1;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_a__v1 = 0;
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__seeds__v0;
    __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__seeds__v0 = 0;
    CData/*6:0*/ __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__seeds__v0;
    __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__seeds__v0 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__seeds__v0;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__seeds__v0 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__outputs__v0;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__outputs__v0 = 0;
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__inputs__v0;
    __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__inputs__v0 = 0;
    CData/*3:0*/ __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__inputs__v0;
    __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__inputs__v0 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__inputs__v0;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__inputs__v0 = 0;
    QData/*63:0*/ __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__code__v0;
    __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__code__v0 = 0;
    SData/*8:0*/ __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__code__v0;
    __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__code__v0 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__code__v0;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__code__v0 = 0;
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__temps__v0;
    __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__temps__v0 = 0;
    CData/*5:0*/ __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__temps__v0;
    __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__temps__v0 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__temps__v0;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__temps__v0 = 0;
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__temps__v1;
    __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__temps__v1 = 0;
    CData/*5:0*/ __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__temps__v1;
    __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__temps__v1 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__temps__v1;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__temps__v1 = 0;
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__outputs__v1;
    __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__outputs__v1 = 0;
    CData/*3:0*/ __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__outputs__v1;
    __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__outputs__v1 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__outputs__v1;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__outputs__v1 = 0;
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__temps__v2;
    __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__temps__v2 = 0;
    CData/*5:0*/ __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__temps__v2;
    __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__temps__v2 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__temps__v2;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__temps__v2 = 0;
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__temps__v3;
    __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__temps__v3 = 0;
    CData/*5:0*/ __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__temps__v3;
    __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__temps__v3 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__temps__v3;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__temps__v3 = 0;
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__outputs__v2;
    __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__outputs__v2 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__outputs__v2;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__outputs__v2 = 0;
    IData/*31:0*/ __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__temps__v4;
    __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__temps__v4 = 0;
    CData/*5:0*/ __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__temps__v4;
    __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__temps__v4 = 0;
    CData/*0:0*/ __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__temps__v4;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__temps__v4 = 0;
    // Body
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__seeds__v0 = 0U;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__seeds__v0 = 0U;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__seeds__v0 = 0U;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__seeds__v0 = 0U;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_b__v0 = 0U;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_b__v1 = 0U;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_a__v0 = 0U;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_a__v1 = 0U;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_b__v0 = 0U;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_b__v1 = 0U;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_a__v0 = 0U;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_a__v1 = 0U;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_b__v0 = 0U;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_b__v1 = 0U;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_a__v0 = 0U;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_a__v1 = 0U;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_b__v0 = 0U;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_b__v1 = 0U;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_a__v0 = 0U;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_a__v1 = 0U;
    __VdlySet__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__words__v0 = 0U;
    __VdlySet__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__words__v0 = 0U;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__pc 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__pc;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__reduction 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__reduction;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__input_addr 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__input_addr;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__code_addr 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__code_addr;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__code_low 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__code_low;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__code__v0 = 0U;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__stage 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__stage;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__ticks 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__ticks;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__cycles 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__cycles;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__active 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__active;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__accesses 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__accesses;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__outputs__v0 = 0U;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__outputs__v1 = 0U;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__outputs__v2 = 0U;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__vector_address 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__vector_address;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__state_addr 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__state_addr;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__queued 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__queued;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__busy 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__busy;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__second_half 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__second_half;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__cursor 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__cursor;
    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__bank 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__bank;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__temps__v0 = 0U;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__temps__v1 = 0U;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__temps__v2 = 0U;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__temps__v3 = 0U;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__temps__v4 = 0U;
    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__inputs__v0 = 0U;
    __Vdly__v1_tb__DOT__engine__DOT__pending = vlSelfRef.v1_tb__DOT__engine__DOT__pending;
    if (vlSelfRef.v1_tb__DOT__reset_n) {
        vlSelfRef.v1_tb__DOT__cycle = ((IData)(1U) 
                                       + vlSelfRef.v1_tb__DOT__cycle);
        if (VL_UNLIKELY(((1U & (((0x01312d00U < vlSelfRef.v1_tb__DOT__cycle) 
                                 | vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__commit_ctrl[0U]) 
                                | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__d_pf_event)))))) {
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
        if (((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U] 
              >> 3U) & (((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[4U] 
                          << 0x0000001fU) | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[3U] 
                                             >> 1U)) 
                        == vlSelfRef.v1_tb__DOT__begin_pc))) {
            vlSelfRef.v1_tb__DOT__window_start = vlSelfRef.v1_tb__DOT__cycle;
            vlSelfRef.v1_tb__DOT__command_count = 0U;
            vlSelfRef.v1_tb__DOT__blocked_cycles = 0U;
            vlSelfRef.v1_tb__DOT__group_count = 0U;
            vlSelfRef.v1_tb__DOT__max_interval = 0U;
            vlSelfRef.v1_tb__DOT__saw_command = 0U;
            vlSelfRef.v1_tb__DOT__first_command = 0U;
            vlSelfRef.v1_tb__DOT__in_group = 0U;
        }
        if (((IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__valid) 
             & (~ (IData)(vlSelfRef.v1_tb__DOT__ple_ready)))) {
            vlSelfRef.v1_tb__DOT__blocked_cycles = 
                ((IData)(1U) + vlSelfRef.v1_tb__DOT__blocked_cycles);
        }
        if (((((IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__valid) 
               & (IData)(vlSelfRef.v1_tb__DOT__ple_ready)) 
              & (IData)(vlSelfRef.v1_tb__DOT__response_write)) 
             & (0x14U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr)))) {
            vlSelfRef.v1_tb__DOT__command_count = ((IData)(1U) 
                                                   + vlSelfRef.v1_tb__DOT__command_count);
            if ((1U & (~ (IData)(vlSelfRef.v1_tb__DOT__saw_command)))) {
                vlSelfRef.v1_tb__DOT__first_command 
                    = (vlSelfRef.v1_tb__DOT__cycle 
                       - vlSelfRef.v1_tb__DOT__window_start);
            }
            vlSelfRef.v1_tb__DOT__saw_command = 1U;
        }
        if ((((IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__busy) 
              & (2U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__stage))) 
             & (0x9c00000000000000ULL == (0xfc00000000000000ULL 
                                          & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)))) {
            if (((IData)(vlSelfRef.v1_tb__DOT__in_group) 
                 & ((vlSelfRef.v1_tb__DOT__cycle - vlSelfRef.v1_tb__DOT__last_group) 
                    > vlSelfRef.v1_tb__DOT__max_interval))) {
                vlSelfRef.v1_tb__DOT__max_interval 
                    = (vlSelfRef.v1_tb__DOT__cycle 
                       - vlSelfRef.v1_tb__DOT__last_group);
            }
            vlSelfRef.v1_tb__DOT__group_count = ((IData)(1U) 
                                                 + vlSelfRef.v1_tb__DOT__group_count);
            vlSelfRef.v1_tb__DOT__in_group = 1U;
            vlSelfRef.v1_tb__DOT__last_group = vlSelfRef.v1_tb__DOT__cycle;
        } else {
            vlSelfRef.v1_tb__DOT__in_group = 0U;
        }
        if (VL_UNLIKELY((((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U] 
                           >> 3U) & (((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[4U] 
                                       << 0x0000001fU) 
                                      | (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[3U] 
                                         >> 1U)) == vlSelfRef.v1_tb__DOT__end_pc))))) {
            VL_WRITEF_NX("PLE %0d %0d %0d %0d %0d %0d %0d %0d %0d\n",9
                         , '#',32,vlSelfRef.v1_tb__DOT__cycle
                         , '#',32,vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__cycles
                         , '#',32,vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__active
                         , '#',32,vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__accesses
                         , '#',32,vlSelfRef.v1_tb__DOT__command_count
                         , '#',32,vlSelfRef.v1_tb__DOT__blocked_cycles
                         , '#',32,vlSelfRef.v1_tb__DOT__first_command
                         , '#',32,vlSelfRef.v1_tb__DOT__group_count
                         , '#',32,vlSelfRef.v1_tb__DOT__max_interval);
        }
    }
    if (((IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__host_state) 
         & (0U == (3U & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__state_addr)))) {
        __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__seeds__v0 
            = vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__wdata;
        __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__seeds__v0 
            = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__idx;
        __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__seeds__v0 = 1U;
        if ((0x34U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) {
            if (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__bank) {
                __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_b__v0 
                    = vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__wdata;
                __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_b__v0 
                    = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__idx;
                __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_b__v0 = 1U;
            }
            if ((1U & (~ (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__bank)))) {
                __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_a__v0 
                    = vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__wdata;
                __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_a__v0 
                    = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__idx;
                __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_a__v0 = 1U;
            }
        }
    } else if ((((((IData)(vlSelfRef.v1_tb__DOT__reset_n) 
                   & (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__busy)) 
                  & (2U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__stage))) 
                 & (~ (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__bad))) 
                & ((IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__store_scalar) 
                   | (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__store_vector)))) {
        if ((1U & (~ (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__bank)))) {
            __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_b__v1 
                = ((IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__store_vector)
                    ? vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane_word[0U]
                    : vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__stored);
            __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_b__v1 
                = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__idx;
            __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_b__v1 = 1U;
        }
        if (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__bank) {
            __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_a__v1 
                = ((IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__store_vector)
                    ? vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane_word[0U]
                    : vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__stored);
            __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_a__v1 
                = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__idx;
            __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_a__v1 = 1U;
        }
    }
    if (((IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__host_state) 
         & (1U == (3U & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__state_addr)))) {
        __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__seeds__v0 
            = vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__wdata;
        __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__seeds__v0 
            = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__idx;
        __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__seeds__v0 = 1U;
        if ((0x34U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) {
            if (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__bank) {
                __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_b__v0 
                    = vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__wdata;
                __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_b__v0 
                    = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__idx;
                __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_b__v0 = 1U;
            }
            if ((1U & (~ (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__bank)))) {
                __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_a__v0 
                    = vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__wdata;
                __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_a__v0 
                    = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__idx;
                __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_a__v0 = 1U;
            }
        }
    } else if ((((((IData)(vlSelfRef.v1_tb__DOT__reset_n) 
                   & (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__busy)) 
                  & (2U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__stage))) 
                 & (~ (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__bad))) 
                & ((IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__store_scalar) 
                   | (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__store_vector)))) {
        if ((1U & (~ (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__bank)))) {
            __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_b__v1 
                = ((IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__store_vector)
                    ? vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane_word[1U]
                    : vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__stored);
            __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_b__v1 
                = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__idx;
            __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_b__v1 = 1U;
        }
        if (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__bank) {
            __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_a__v1 
                = ((IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__store_vector)
                    ? vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane_word[1U]
                    : vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__stored);
            __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_a__v1 
                = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__idx;
            __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_a__v1 = 1U;
        }
    }
    if (((IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__host_state) 
         & (2U == (3U & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__state_addr)))) {
        __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__seeds__v0 
            = vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__wdata;
        __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__seeds__v0 
            = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__idx;
        __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__seeds__v0 = 1U;
        if ((0x34U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) {
            if (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__bank) {
                __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_b__v0 
                    = vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__wdata;
                __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_b__v0 
                    = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__idx;
                __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_b__v0 = 1U;
            }
            if ((1U & (~ (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__bank)))) {
                __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_a__v0 
                    = vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__wdata;
                __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_a__v0 
                    = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__idx;
                __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_a__v0 = 1U;
            }
        }
    } else if ((((((IData)(vlSelfRef.v1_tb__DOT__reset_n) 
                   & (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__busy)) 
                  & (2U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__stage))) 
                 & (~ (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__bad))) 
                & ((IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__store_scalar) 
                   | (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__store_vector)))) {
        if ((1U & (~ (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__bank)))) {
            __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_b__v1 
                = ((IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__store_vector)
                    ? vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane_word[2U]
                    : vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__stored);
            __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_b__v1 
                = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__idx;
            __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_b__v1 = 1U;
        }
        if (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__bank) {
            __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_a__v1 
                = ((IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__store_vector)
                    ? vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane_word[2U]
                    : vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__stored);
            __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_a__v1 
                = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__idx;
            __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_a__v1 = 1U;
        }
    }
    if (((IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__host_state) 
         & (3U == (3U & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__state_addr)))) {
        __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__seeds__v0 
            = vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__wdata;
        __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__seeds__v0 
            = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__idx;
        __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__seeds__v0 = 1U;
        if ((0x34U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) {
            if (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__bank) {
                __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_b__v0 
                    = vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__wdata;
                __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_b__v0 
                    = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__idx;
                __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_b__v0 = 1U;
            }
            if ((1U & (~ (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__bank)))) {
                __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_a__v0 
                    = vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__wdata;
                __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_a__v0 
                    = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__idx;
                __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_a__v0 = 1U;
            }
        }
    } else if ((((((IData)(vlSelfRef.v1_tb__DOT__reset_n) 
                   & (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__busy)) 
                  & (2U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__stage))) 
                 & (~ (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__bad))) 
                & ((IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__store_scalar) 
                   | (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__store_vector)))) {
        if ((1U & (~ (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__bank)))) {
            __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_b__v1 
                = ((IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__store_vector)
                    ? vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane_word[3U]
                    : vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__stored);
            __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_b__v1 
                = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__idx;
            __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_b__v1 = 1U;
        }
        if (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__bank) {
            __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_a__v1 
                = ((IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__store_vector)
                    ? vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane_word[3U]
                    : vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__stored);
            __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_a__v1 
                = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__idx;
            __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_a__v1 = 1U;
        }
    }
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__state_response 
        = (((((((IData)(vlSelfRef.v1_tb__DOT__reset_n) 
                & (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__valid)) 
               & (~ (IData)(vlSelfRef.v1_tb__DOT__response_write))) 
              & (0x34U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) 
             & (~ (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__busy))) 
            & (~ (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__queued))) 
           & (~ (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__state_response)));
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
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__q_seed 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__seeds
        [vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__read_idx];
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__q_seed 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__seeds
        [vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__read_idx];
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__q_seed 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__seeds
        [vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__read_idx];
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__q_seed 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__seeds
        [vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__read_idx];
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__q_a 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_a
        [vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__read_idx];
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__q_b 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_b
        [vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__read_idx];
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__q_a 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_a
        [vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__read_idx];
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__q_b 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_b
        [vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__read_idx];
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__q_a 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_a
        [vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__read_idx];
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__q_b 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_b
        [vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__read_idx];
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__q_a 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_a
        [vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__read_idx];
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__q_b 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_b
        [vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__read_idx];
    if ((1U & ((~ (IData)(vlSelfRef.v1_tb__DOT__reset_n)) 
               | ((((IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__valid) 
                    & (IData)(vlSelfRef.v1_tb__DOT__ple_ready)) 
                   & (IData)(vlSelfRef.v1_tb__DOT__response_write)) 
                  & (0x0cU == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr)))))) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__output_addr = 0U;
        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__stage = 0U;
        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__second_half = 0U;
        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__vector_address = 0U;
        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__busy = 0U;
        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__queued = 0U;
        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__bank = 0U;
        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__ticks = 0U;
        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__cycles = 0U;
        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__active = 0U;
        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__accesses = 0U;
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__error = 0U;
        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__pc = 0U;
        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__cursor = 0U;
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__previous = 0U;
        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__reduction = 0U;
        __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__outputs__v0 = 1U;
        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__input_addr = 0U;
        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__state_addr = 0U;
        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__code_addr = 0U;
        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__code_low = 0U;
    } else {
        if ((((IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__valid) 
              & (IData)(vlSelfRef.v1_tb__DOT__ple_ready)) 
             & (IData)(vlSelfRef.v1_tb__DOT__response_write))) {
            if (((((((((0x14U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr)) 
                       | (0x18U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) 
                      | (0x1cU == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) 
                     | (0x20U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) 
                    | (0x28U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) 
                   | (0x2cU == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) 
                  | (0x30U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) 
                 | ((0x34U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr)) 
                    || (0x50U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))))) {
                if ((0x14U != (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) {
                    if ((0x18U != (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) {
                        if ((0x1cU != (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) {
                            if ((0x20U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) {
                                vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__output_addr 
                                    = vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__wdata;
                            }
                        }
                    }
                }
                if ((0x14U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) {
                    if ((0x00000200U > vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__wdata)) {
                        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__queued = 1U;
                    } else {
                        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__error = 1U;
                    }
                } else if ((0x18U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) {
                    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__input_addr 
                        = vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__wdata;
                } else if ((0x1cU == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) {
                    if ((0x00000010U > vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__input_addr)) {
                        __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__inputs__v0 
                            = vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__wdata;
                        __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__inputs__v0 
                            = (0x0000000fU & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__input_addr);
                        __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__inputs__v0 = 1U;
                        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__input_addr 
                            = ((IData)(1U) + vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__input_addr);
                    } else {
                        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__error = 2U;
                    }
                } else if ((0x20U != (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) {
                    if ((0x28U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) {
                        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__code_addr 
                            = vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__wdata;
                    } else if ((0x2cU == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) {
                        if ((0x00000200U <= (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__code_addr 
                                             >> 1U))) {
                            vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__error = 3U;
                        } else {
                            if ((1U & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__code_addr)) {
                                __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__code__v0 
                                    = (((QData)((IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__wdata)) 
                                        << 0x00000020U) 
                                       | (QData)((IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__code_low)));
                                __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__code__v0 
                                    = (0x000001ffU 
                                       & (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__code_addr 
                                          >> 1U));
                                __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__code__v0 = 1U;
                            } else {
                                __Vdly__v1_tb__DOT__engine__DOT__core__DOT__code_low 
                                    = vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__wdata;
                            }
                            __Vdly__v1_tb__DOT__engine__DOT__core__DOT__code_addr 
                                = ((IData)(1U) + vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__code_addr);
                        }
                    } else if ((0x30U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) {
                        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__state_addr 
                            = vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__wdata;
                    } else if ((0x00000200U > vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__state_addr)) {
                        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__state_addr 
                            = ((IData)(1U) + vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__state_addr);
                    } else {
                        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__error = 4U;
                    }
                }
            } else {
                vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__error = 5U;
            }
        }
        if (((IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__queued) 
             & (~ (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__busy)))) {
            __Vdly__v1_tb__DOT__engine__DOT__core__DOT__pc 
                = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__queued_pc;
            __Vdly__v1_tb__DOT__engine__DOT__core__DOT__stage = 0U;
            __Vdly__v1_tb__DOT__engine__DOT__core__DOT__vector_address = 0U;
            __Vdly__v1_tb__DOT__engine__DOT__core__DOT__busy = 1U;
            __Vdly__v1_tb__DOT__engine__DOT__core__DOT__queued = 0U;
            __Vdly__v1_tb__DOT__engine__DOT__core__DOT__cursor = 0U;
            __Vdly__v1_tb__DOT__engine__DOT__core__DOT__reduction = 0U;
            vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__previous = 0U;
        }
        if (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__busy) {
            __Vdly__v1_tb__DOT__engine__DOT__core__DOT__cycles 
                = ((IData)(1U) + vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__cycles);
            if ((0U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__stage))) {
                __Vdly__v1_tb__DOT__engine__DOT__core__DOT__stage = 1U;
            } else if ((1U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__stage))) {
                __Vdly__v1_tb__DOT__engine__DOT__core__DOT__stage = 2U;
            } else if (((IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__bad) 
                        | ((0x000001ffU == vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__pc) 
                           & (0x26U != (0x0000003fU 
                                        & (IData)((vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                   >> 0x0000003aU))))))) {
                __Vdly__v1_tb__DOT__engine__DOT__core__DOT__busy = 0U;
                vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__error = 6U;
            } else {
                __Vdly__v1_tb__DOT__engine__DOT__core__DOT__stage = 0U;
                __Vdly__v1_tb__DOT__engine__DOT__core__DOT__pc 
                    = ((IData)(1U) + vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__pc);
                if ((0x22U == (0x0000003fU & (IData)(
                                                     (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                      >> 0x0000003aU))))) {
                    if ((0x2fU >= (0x0000003fU & (IData)(
                                                         (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                          >> 0x0000002fU))))) {
                        __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__temps__v0 
                            = (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn);
                        __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__temps__v0 
                            = (0x0000003fU & (IData)(
                                                     (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                      >> 0x0000002fU)));
                        __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__temps__v0 = 1U;
                    }
                } else if ((0x23U == (0x0000003fU & (IData)(
                                                            (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                             >> 0x0000003aU))))) {
                    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__accesses 
                        = ((IData)(1U) + vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__accesses);
                    if ((0x2fU >= (0x0000003fU & (IData)(
                                                         (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                          >> 0x0000002fU))))) {
                        __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__temps__v1 
                            = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__old
                            [(3U & (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn))];
                        __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__temps__v1 
                            = (0x0000003fU & (IData)(
                                                     (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                      >> 0x0000002fU)));
                        __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__temps__v1 = 1U;
                    }
                } else if ((0x24U == (0x0000003fU & (IData)(
                                                            (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                             >> 0x0000003aU))))) {
                    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__accesses 
                        = ((IData)(1U) + vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__accesses);
                } else if ((0x25U == (0x0000003fU & (IData)(
                                                            (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                             >> 0x0000003aU))))) {
                    __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__outputs__v1 
                        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__a;
                    __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__outputs__v1 
                        = (0x0000000fU & (IData)((vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                  >> 0x0000002fU)));
                    __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__outputs__v1 = 1U;
                } else if ((0x26U == (0x0000003fU & (IData)(
                                                            (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                             >> 0x0000003aU))))) {
                    if ((0U != (3U & (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)))) {
                        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__bank 
                            = (1U & (~ (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__bank)));
                    }
                    if ((1U & (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn))) {
                        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__ticks 
                            = ((IData)(1U) + vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__ticks);
                    }
                    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__busy = 0U;
                } else if ((0x28U == (0x0000003fU & (IData)(
                                                            (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                             >> 0x0000003aU))))) {
                    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__active 
                        = ((IData)(2U) + vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__active);
                    if ((1U & (~ (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__second_half)))) {
                        if ((0x2fU >= (0x0000003fU 
                                       & (IData)((vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                  >> 0x29U))))) {
                            __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__temps__v2 
                                = (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__results[0U] 
                                   & VL_SHIFTR_III(32,32,32, 0xffffffffU, 
                                                   ((IData)(0x0000001fU) 
                                                    - 
                                                    (0x0000001fU 
                                                     & (IData)(
                                                               (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                                >> 0x2fU))))));
                            __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__temps__v2 
                                = (0x0000003fU & (IData)(
                                                         (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                          >> 0x29U)));
                            __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__temps__v2 = 1U;
                        }
                    }
                    if ((0x2fU >= (0x0000003fU & (IData)(
                                                         (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                          >> 0x0cU))))) {
                        __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__temps__v3 
                            = (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__results[1U] 
                               & VL_SHIFTR_III(32,32,32, 0xffffffffU, 
                                               ((IData)(0x0000001fU) 
                                                - (0x0000001fU 
                                                   & (IData)(
                                                             (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                              >> 0x12U))))));
                        __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__temps__v3 
                            = (0x0000003fU & (IData)(
                                                     (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                      >> 0x0cU)));
                        __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__temps__v3 = 1U;
                    }
                    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__second_half = 0U;
                } else if ((0x27U == (0x0000003fU & (IData)(
                                                            (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                             >> 0x0000003aU))))) {
                    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__active 
                        = (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__active 
                           + ((4U > ((0x0000ffffU & (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)) 
                                     - vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__cursor))
                               ? ((0x0000ffffU & (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)) 
                                  - vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__cursor)
                               : 4U));
                    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__accesses 
                        = (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__accesses 
                           + (((4U > ((0x0000ffffU 
                                       & (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)) 
                                      - vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__cursor))
                                ? ((0x0000ffffU & (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)) 
                                   - vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__cursor)
                                : 4U) << 1U));
                    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__previous 
                        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__old[3U];
                    if ((((IData)(4U) + vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__cursor) 
                         >= (0x0000ffffU & (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)))) {
                        __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__outputs__v2 
                            = (0x0000ffffU & ((vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__reduction 
                                               ^ vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__group_xor) 
                                              ^ ((vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__reduction 
                                                  ^ vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__group_xor) 
                                                 >> 0x00000010U)));
                        __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__outputs__v2 = 1U;
                        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__cursor = 0U;
                        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__vector_address = 0U;
                        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__reduction = 0U;
                    } else {
                        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__vector_address 
                            = (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__vector_address 
                               + (0x000003fcU & ((IData)(
                                                         (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                          >> 0x00000010U)) 
                                                 << 2U)));
                        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__cursor 
                            = ((IData)(4U) + vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__cursor);
                        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__pc 
                            = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__pc;
                        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__reduction 
                            = (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__reduction 
                               ^ vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__group_xor);
                        __Vdly__v1_tb__DOT__engine__DOT__core__DOT__stage = 2U;
                    }
                } else {
                    __Vdly__v1_tb__DOT__engine__DOT__core__DOT__active 
                        = ((IData)(1U) + vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__active);
                    if ((0x2fU >= (0x0000003fU & (IData)(
                                                         (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                          >> 0x0000002fU))))) {
                        __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__temps__v4 
                            = (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT____Vcellout__lane__BRA__0__KET____DOT__alu____pinNumber5 
                               & VL_SHIFTR_III(32,32,32, 0xffffffffU, 
                                               ((IData)(0x0000001fU) 
                                                - (0x0000001fU 
                                                   & (IData)(
                                                             (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                              >> 0x00000035U))))));
                        __VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__temps__v4 
                            = (0x0000003fU & (IData)(
                                                     (vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                      >> 0x0000002fU)));
                        __VdlySet__v1_tb__DOT__engine__DOT__core__DOT__temps__v4 = 1U;
                    }
                }
            }
        }
    }
    if ((1U & ((~ (IData)(vlSelfRef.v1_tb__DOT__reset_n)) 
               | (IData)(vlSelfRef.v1_tb__DOT__ple_ready)))) {
        __Vdly__v1_tb__DOT__engine__DOT__pending = 0U;
    } else if (((IData)(vlSelfRef.v1_tb__DOT____Vcellinp__engine__valid) 
                & (~ (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__pending)))) {
        __Vdly__v1_tb__DOT__engine__DOT__pending = 1U;
        vlSelfRef.v1_tb__DOT__engine__DOT__saved_wr 
            = vlSelfRef.v1_tb__DOT__ple_write;
        vlSelfRef.v1_tb__DOT__engine__DOT__saved_addr 
            = vlSelfRef.v1_tb__DOT____Vcellinp__engine__addr;
        vlSelfRef.v1_tb__DOT__engine__DOT__saved_data 
            = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_write_data;
    }
    if (__VdlySet__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__words__v0) {
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__words[__VdlyDim0__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__words__v0] 
            = __VdlyVal__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__words__v0;
    }
    if (__VdlySet__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__words__v0) {
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__words[__VdlyDim0__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__words__v0] 
            = __VdlyVal__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__words__v0;
    }
    if (__VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__seeds__v0) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__seeds[__VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__seeds__v0] 
            = __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__seeds__v0;
    }
    if (__VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__seeds__v0) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__seeds[__VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__seeds__v0] 
            = __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__seeds__v0;
    }
    if (__VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__seeds__v0) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__seeds[__VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__seeds__v0] 
            = __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__seeds__v0;
    }
    if (__VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__seeds__v0) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__seeds[__VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__seeds__v0] 
            = __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__seeds__v0;
    }
    if (__VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_a__v0) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_a[__VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_a__v0] 
            = __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_a__v0;
    }
    if (__VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_a__v1) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_a[__VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_a__v1] 
            = __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_a__v1;
    }
    if (__VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_b__v0) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_b[__VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_b__v0] 
            = __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_b__v0;
    }
    if (__VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_b__v1) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_b[__VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_b__v1] 
            = __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__ram_b__v1;
    }
    if (__VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_a__v0) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_a[__VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_a__v0] 
            = __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_a__v0;
    }
    if (__VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_a__v1) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_a[__VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_a__v1] 
            = __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_a__v1;
    }
    if (__VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_b__v0) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_b[__VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_b__v0] 
            = __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_b__v0;
    }
    if (__VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_b__v1) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_b[__VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_b__v1] 
            = __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__ram_b__v1;
    }
    if (__VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_a__v0) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_a[__VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_a__v0] 
            = __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_a__v0;
    }
    if (__VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_a__v1) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_a[__VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_a__v1] 
            = __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_a__v1;
    }
    if (__VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_b__v0) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_b[__VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_b__v0] 
            = __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_b__v0;
    }
    if (__VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_b__v1) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_b[__VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_b__v1] 
            = __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__ram_b__v1;
    }
    if (__VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_a__v0) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_a[__VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_a__v0] 
            = __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_a__v0;
    }
    if (__VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_a__v1) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_a[__VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_a__v1] 
            = __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_a__v1;
    }
    if (__VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_b__v0) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_b[__VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_b__v0] 
            = __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_b__v0;
    }
    if (__VdlySet__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_b__v1) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_b[__VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_b__v1] 
            = __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__ram_b__v1;
    }
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__reduction 
        = __Vdly__v1_tb__DOT__engine__DOT__core__DOT__reduction;
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__input_addr 
        = __Vdly__v1_tb__DOT__engine__DOT__core__DOT__input_addr;
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__code_addr 
        = __Vdly__v1_tb__DOT__engine__DOT__core__DOT__code_addr;
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__code_low 
        = __Vdly__v1_tb__DOT__engine__DOT__core__DOT__code_low;
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__ticks 
        = __Vdly__v1_tb__DOT__engine__DOT__core__DOT__ticks;
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__cycles 
        = __Vdly__v1_tb__DOT__engine__DOT__core__DOT__cycles;
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__accesses 
        = __Vdly__v1_tb__DOT__engine__DOT__core__DOT__accesses;
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__active 
        = __Vdly__v1_tb__DOT__engine__DOT__core__DOT__active;
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__stage 
        = __Vdly__v1_tb__DOT__engine__DOT__core__DOT__stage;
    if (__VdlySet__v1_tb__DOT__engine__DOT__core__DOT__outputs__v0) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__outputs[0U] = 0U;
    }
    if (__VdlySet__v1_tb__DOT__engine__DOT__core__DOT__outputs__v1) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__outputs[__VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__outputs__v1] 
            = __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__outputs__v1;
    }
    if (__VdlySet__v1_tb__DOT__engine__DOT__core__DOT__outputs__v2) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__outputs[0U] 
            = __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__outputs__v2;
    }
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__vector_address 
        = __Vdly__v1_tb__DOT__engine__DOT__core__DOT__vector_address;
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__state_addr 
        = __Vdly__v1_tb__DOT__engine__DOT__core__DOT__state_addr;
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__queued 
        = __Vdly__v1_tb__DOT__engine__DOT__core__DOT__queued;
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__busy 
        = __Vdly__v1_tb__DOT__engine__DOT__core__DOT__busy;
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__second_half 
        = __Vdly__v1_tb__DOT__engine__DOT__core__DOT__second_half;
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__cursor 
        = __Vdly__v1_tb__DOT__engine__DOT__core__DOT__cursor;
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__bank 
        = __Vdly__v1_tb__DOT__engine__DOT__core__DOT__bank;
    if (__VdlySet__v1_tb__DOT__engine__DOT__core__DOT__temps__v0) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__temps[__VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__temps__v0] 
            = __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__temps__v0;
    }
    if (__VdlySet__v1_tb__DOT__engine__DOT__core__DOT__temps__v1) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__temps[__VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__temps__v1] 
            = __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__temps__v1;
    }
    if (__VdlySet__v1_tb__DOT__engine__DOT__core__DOT__temps__v2) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__temps[__VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__temps__v2] 
            = __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__temps__v2;
    }
    if (__VdlySet__v1_tb__DOT__engine__DOT__core__DOT__temps__v3) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__temps[__VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__temps__v3] 
            = __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__temps__v3;
    }
    if (__VdlySet__v1_tb__DOT__engine__DOT__core__DOT__temps__v4) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__temps[__VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__temps__v4] 
            = __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__temps__v4;
    }
    if (__VdlySet__v1_tb__DOT__engine__DOT__core__DOT__inputs__v0) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__inputs[__VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__inputs__v0] 
            = __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__inputs__v0;
    }
    vlSelfRef.v1_tb__DOT__engine__DOT__pending = __Vdly__v1_tb__DOT__engine__DOT__pending;
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_45 = ((IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__busy) 
                                                 | (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__queued));
    if ((1U & (~ ((~ (IData)(vlSelfRef.v1_tb__DOT__reset_n)) 
                  | ((((IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__valid) 
                       & (IData)(vlSelfRef.v1_tb__DOT__ple_ready)) 
                      & (IData)(vlSelfRef.v1_tb__DOT__response_write)) 
                     & (0x0cU == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))))))) {
        if ((((IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__valid) 
              & (IData)(vlSelfRef.v1_tb__DOT__ple_ready)) 
             & (IData)(vlSelfRef.v1_tb__DOT__response_write))) {
            if (((((((((0x14U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr)) 
                       | (0x18U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) 
                      | (0x1cU == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) 
                     | (0x20U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) 
                    | (0x28U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) 
                   | (0x2cU == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) 
                  | (0x30U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) 
                 | ((0x34U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr)) 
                    || (0x50U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))))) {
                if ((0x14U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) {
                    if ((0x00000200U > vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__wdata)) {
                        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__queued_pc 
                            = vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__wdata;
                    }
                }
            }
        }
    }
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
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
        = vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__code
        [(0x000001ffU & vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__pc)];
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__old[3U] 
        = __VdfgRegularize_h6e95ff9d_0_43;
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__host_word[3U] 
        = __VdfgRegularize_h6e95ff9d_0_43;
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
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__pc 
        = __Vdly__v1_tb__DOT__engine__DOT__core__DOT__pc;
    if (__VdlySet__v1_tb__DOT__engine__DOT__core__DOT__code__v0) {
        vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__code[__VdlyDim0__v1_tb__DOT__engine__DOT__core__DOT__code__v0] 
            = __VdlyVal__v1_tb__DOT__engine__DOT__core__DOT__code__v0;
    }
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
    v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__half_insn 
        = (0x1fffffffU & ((IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__second_half)
                           ? (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn)
                           : (IData)((vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                      >> 0x0000001dU))));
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
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__stored 
        = ((1U & ((~ (0U != v1_tb__DOT__engine__DOT__core__DOT__b)) 
                  & (IData)((vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn 
                             >> 0x00000022U)))) ? vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__old
           [(3U & (IData)(vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__insn))]
            : vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__a);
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
            vlSelfRef.v1_tb__DOT__drdy = 1U;
            if (vlSelfRef.v1_tb__DOT__ple_read) {
                vlSelfRef.v1_tb__DOT__drdy = vlSelfRef.v1_tb__DOT__ple_ready;
                vlSelfRef.v1_tb__DOT__rd = vlSelfRef.v1_tb__DOT__ple_data;
            } else {
                if (VL_UNLIKELY(((0x00100000U <= vlSelfRef.v1_tb__DOT__ra)))) {
                    VL_WRITEF_NX("[%0t] %%Fatal: v1_tb.sv:86: Assertion failed in %m\n",3, 'M',vlSymsp->name(),"v1_tb", 'T',-9
                                 , '#',64,VL_TIME_UNITED_Q(1000));
                    VL_STOP_MT("/home/haruhiko/Program/PSC_FPGA/SV2Rust/bench/v1_tb.sv", 86, "", false);
                }
                vlSelfRef.v1_tb__DOT__rd = vlSelfRef.v1_tb__DOT__ram
                    [(0x0003ffffU & (vlSelfRef.v1_tb__DOT__ra 
                                     >> 2U))];
            }
        } else {
            vlSelfRef.v1_tb__DOT__drdy = 0U;
        }
        if (((IData)(vlSelfRef.v1_tb__DOT__ple_ready) 
             & (~ (IData)(vlSelfRef.v1_tb__DOT__response_write)))) {
            vlSelfRef.v1_tb__DOT__drdy = 1U;
            vlSelfRef.v1_tb__DOT__rd = vlSelfRef.v1_tb__DOT__ple_data;
        }
        vlSelfRef.v1_tb__DOT__wrdy = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_write_valid;
        if (((IData)(vlSelfRef.v1_tb__DOT__ple_ready) 
             & (IData)(vlSelfRef.v1_tb__DOT__response_write))) {
            vlSelfRef.v1_tb__DOT__wrdy = 1U;
        }
        if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_write_valid) {
            if (vlSelfRef.v1_tb__DOT__ple_write) {
                vlSelfRef.v1_tb__DOT__wrdy = vlSelfRef.v1_tb__DOT__ple_ready;
            } else if (VL_UNLIKELY(((0x00100000U == vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_address)))) {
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
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__raw_data;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__raw_data = 0;
    CData/*1:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__low2;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__low2 = 0;
    CData/*2:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__funct3;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__funct3 = 0;
    CData/*7:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__byte_data;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__byte_data = 0;
    SData/*15:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__half_data;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__half_data = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__11__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__11__pte = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__11____VlefCall_1__is_leaf;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__11____VlefCall_1__is_leaf = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__11____VlefCall_0__illegal_rw;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__11____VlefCall_0__illegal_rw = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__12__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__12__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__12__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__12__pte = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__13__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__13__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__13__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__13__pte = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__14__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__14__pte = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__15__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__15__pte = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__15__r;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__15__r = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__15__w;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__15__w = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__15__x;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__15__x = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__16__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__16__pte = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__16____VlefCall_1__is_leaf;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__16____VlefCall_1__is_leaf = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__16____VlefCall_0__illegal_rw;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__16____VlefCall_0__illegal_rw = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__17__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__17__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__17__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__17__pte = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__18__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__18__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__18__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__18__pte = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__19__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__19__pte = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__20__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__20__pte = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__20__r;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__20__r = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__20__w;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__20__w = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__20__x;
    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__20__x = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__21__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__21__pte = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__21____VlefCall_1__is_leaf;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__21____VlefCall_1__is_leaf = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__21____VlefCall_0__illegal_rw;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__21____VlefCall_0__illegal_rw = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__22__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__22__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__22__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__22__pte = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__23__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__23__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__23__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__23__pte = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__24__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__24__pte = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__25__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__25__pte = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__25__r;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__25__r = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__25__w;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__25__w = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__25__x;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__25__x = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__26__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__26__pte = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__26____VlefCall_1__is_leaf;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__26____VlefCall_1__is_leaf = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__26____VlefCall_0__illegal_rw;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__26____VlefCall_0__illegal_rw = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__27__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__27__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__27__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__27__pte = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__28__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__28__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__28__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__28__pte = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__29__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__29__pte = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__30__pte;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__30__pte = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__30__r;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__30__r = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__30__w;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__30__w = 0;
    CData/*0:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__30__x;
    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__30__x = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__Vfuncout = 0;
    SData/*11:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__csr_read_mux__31__a = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_satp_sv32__36__Vfuncout;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_satp_sv32__36__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_satp_sv32__36__v;
    __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_satp_sv32__36__v = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_33;
    __VdfgRegularize_h6e95ff9d_0_33 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_34;
    __VdfgRegularize_h6e95ff9d_0_34 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_35;
    __VdfgRegularize_h6e95ff9d_0_35 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_36;
    __VdfgRegularize_h6e95ff9d_0_36 = 0;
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
                        __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__11__pte 
                            = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_pte;
                        __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__12__pte 
                            = __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__11__pte;
                        __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__12__Vfuncout 
                            = (IData)((4U == (6U & __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__12__pte)));
                        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__state = 8U;
                        __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__11____VlefCall_0__illegal_rw 
                            = __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__12__Vfuncout;
                        __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__13__pte 
                            = __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__11__pte;
                        __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__13__Vfuncout 
                            = (IData)((0U != (0x0000000aU 
                                              & __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__13__pte)));
                        __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__11____VlefCall_1__is_leaf 
                            = __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__13__Vfuncout;
                        vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT____VlemCall_3__pte_valid 
                            = (1U & ((__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__11__pte 
                                      & (~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__11____VlefCall_0__illegal_rw))) 
                                     & ((IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__11____VlefCall_1__is_leaf) 
                                        | (~ (IData)(
                                                     (0U 
                                                      != 
                                                      (0x000000d0U 
                                                       & __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__11__pte)))))));
                        if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT____VlemCall_3__pte_valid) {
                            __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__14__pte 
                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_pte;
                            vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT____VlemCall_4__is_leaf 
                                = (IData)((0U != (0x0000000aU 
                                                  & __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__14__pte)));
                            if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT____VlemCall_4__is_leaf) {
                                __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__15__x 
                                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_x;
                                __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__15__w 
                                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_w;
                                __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__15__r 
                                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_r;
                                __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__15__pte 
                                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l0_pte;
                                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT____VlemCall_5__perm_ok 
                                    = (1U & (((((((
                                                   (~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__15__r)) 
                                                   | (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__15__pte 
                                                      >> 1U)) 
                                                  | ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_mstatus 
                                                      >> 0x13U) 
                                                     & (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__15__pte 
                                                        >> 3U))) 
                                                 & ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__15__w)) 
                                                    | (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__15__pte 
                                                       >> 2U))) 
                                                & ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__15__x)) 
                                                   | (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__15__pte 
                                                      >> 3U))) 
                                               & ((0U 
                                                   == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_priv))
                                                   ? 
                                                  (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__15__pte 
                                                   >> 4U)
                                                   : 
                                                  ((~ 
                                                    (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__15__pte 
                                                     >> 4U)) 
                                                   | ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__15__x)) 
                                                      & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_mstatus 
                                                         >> 0x12U))))) 
                                              & (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__15__pte 
                                                 >> 6U)) 
                                             & ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__15__w)) 
                                                | (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__15__pte 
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
                __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__16__pte 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_pte;
                __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__17__pte 
                    = __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__16__pte;
                __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__17__Vfuncout 
                    = (IData)((4U == (6U & __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__17__pte)));
                __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__16____VlefCall_0__illegal_rw 
                    = __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__illegal_rw__17__Vfuncout;
                __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__18__pte 
                    = __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__16__pte;
                __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__18__Vfuncout 
                    = (IData)((0U != (0x0000000aU & __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__18__pte)));
                __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__16____VlefCall_1__is_leaf 
                    = __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__18__Vfuncout;
                vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT____VlemCall_0__pte_valid 
                    = (1U & ((__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__16__pte 
                              & (~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__16____VlefCall_0__illegal_rw))) 
                             & ((IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__16____VlefCall_1__is_leaf) 
                                | (~ (IData)((0U != 
                                              (0x000000d0U 
                                               & __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__pte_valid__16__pte)))))));
                if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT____VlemCall_0__pte_valid) {
                    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__19__pte 
                        = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_pte;
                    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT____VlemCall_1__is_leaf 
                        = (IData)((0U != (0x0000000aU 
                                          & __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__is_leaf__19__pte)));
                    if (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT____VlemCall_1__is_leaf) {
                        if ((0U != (0x000003ffU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_pte 
                                                   >> 0x0aU)))) {
                            vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__d_page_fault = 1U;
                        } else {
                            __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__20__x 
                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_x;
                            __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__20__w 
                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_w;
                            __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__20__r 
                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_r;
                            __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__20__pte 
                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__l1_pte;
                            vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT____VlemCall_2__perm_ok 
                                = (1U & ((((((((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__20__r)) 
                                               | (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__20__pte 
                                                  >> 1U)) 
                                              | ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_mstatus 
                                                  >> 0x13U) 
                                                 & (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__20__pte 
                                                    >> 3U))) 
                                             & ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__20__w)) 
                                                | (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__20__pte 
                                                   >> 2U))) 
                                            & ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__20__x)) 
                                               | (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__20__pte 
                                                  >> 3U))) 
                                           & ((0U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_priv))
                                               ? (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__20__pte 
                                                  >> 4U)
                                               : ((~ 
                                                   (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__20__pte 
                                                    >> 4U)) 
                                                  | ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__20__x)) 
                                                     & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__req_mstatus 
                                                        >> 0x12U))))) 
                                          & (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__20__pte 
                                             >> 6U)) 
                                         & ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__20__w)) 
                                            | (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_mmu_d__DOT__perm_ok__20__pte 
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
                        __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__21__pte 
                            = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l0_pte;
                        __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__22__pte 
                            = __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__21__pte;
                        __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__22__Vfuncout 
                            = (IData)((4U == (6U & __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__22__pte)));
                        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__state = 8U;
                        __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__21____VlefCall_0__illegal_rw 
                            = __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__22__Vfuncout;
                        __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__23__pte 
                            = __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__21__pte;
                        __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__23__Vfuncout 
                            = (IData)((0U != (0x0000000aU 
                                              & __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__23__pte)));
                        __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__21____VlefCall_1__is_leaf 
                            = __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__23__Vfuncout;
                        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT____VlemCall_3__pte_valid 
                            = (1U & ((__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__21__pte 
                                      & (~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__21____VlefCall_0__illegal_rw))) 
                                     & ((IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__21____VlefCall_1__is_leaf) 
                                        | (~ (IData)(
                                                     (0U 
                                                      != 
                                                      (0x000000d0U 
                                                       & __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__21__pte)))))));
                        if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT____VlemCall_3__pte_valid) {
                            __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__24__pte 
                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l0_pte;
                            vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT____VlemCall_4__is_leaf 
                                = (IData)((0U != (0x0000000aU 
                                                  & __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__24__pte)));
                            if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT____VlemCall_4__is_leaf) {
                                __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__25__x 
                                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_x;
                                __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__25__w 
                                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_w;
                                __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__25__r 
                                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_r;
                                __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__25__pte 
                                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l0_pte;
                                vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT____VlemCall_5__perm_ok 
                                    = (1U & (((((((
                                                   (~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__25__r)) 
                                                   | (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__25__pte 
                                                      >> 1U)) 
                                                  | ((vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_mstatus 
                                                      >> 0x13U) 
                                                     & (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__25__pte 
                                                        >> 3U))) 
                                                 & ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__25__w)) 
                                                    | (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__25__pte 
                                                       >> 2U))) 
                                                & ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__25__x)) 
                                                   | (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__25__pte 
                                                      >> 3U))) 
                                               & ((0U 
                                                   == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_priv))
                                                   ? 
                                                  (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__25__pte 
                                                   >> 4U)
                                                   : 
                                                  ((~ 
                                                    (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__25__pte 
                                                     >> 4U)) 
                                                   | ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__25__x)) 
                                                      & (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_mstatus 
                                                         >> 0x12U))))) 
                                              & (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__25__pte 
                                                 >> 6U)) 
                                             & ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__25__w)) 
                                                | (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__25__pte 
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
                __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__26__pte 
                    = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_pte;
                __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__27__pte 
                    = __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__26__pte;
                __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__27__Vfuncout 
                    = (IData)((4U == (6U & __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__27__pte)));
                __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__26____VlefCall_0__illegal_rw 
                    = __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__illegal_rw__27__Vfuncout;
                __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__28__pte 
                    = __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__26__pte;
                __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__28__Vfuncout 
                    = (IData)((0U != (0x0000000aU & __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__28__pte)));
                __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__26____VlefCall_1__is_leaf 
                    = __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__28__Vfuncout;
                vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT____VlemCall_0__pte_valid 
                    = (1U & ((__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__26__pte 
                              & (~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__26____VlefCall_0__illegal_rw))) 
                             & ((IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__26____VlefCall_1__is_leaf) 
                                | (~ (IData)((0U != 
                                              (0x000000d0U 
                                               & __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__pte_valid__26__pte)))))));
                if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT____VlemCall_0__pte_valid) {
                    __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__29__pte 
                        = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_pte;
                    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT____VlemCall_1__is_leaf 
                        = (IData)((0U != (0x0000000aU 
                                          & __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__is_leaf__29__pte)));
                    if (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT____VlemCall_1__is_leaf) {
                        if ((0U != (0x000003ffU & (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_pte 
                                                   >> 0x0aU)))) {
                            vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__i_page_fault = 1U;
                        } else {
                            __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__30__x 
                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_x;
                            __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__30__w 
                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_w;
                            __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__30__r 
                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_r;
                            __Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__30__pte 
                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__l1_pte;
                            vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT____VlemCall_2__perm_ok 
                                = (1U & ((((((((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__30__r)) 
                                               | (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__30__pte 
                                                  >> 1U)) 
                                              | ((vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_mstatus 
                                                  >> 0x13U) 
                                                 & (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__30__pte 
                                                    >> 3U))) 
                                             & ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__30__w)) 
                                                | (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__30__pte 
                                                   >> 2U))) 
                                            & ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__30__x)) 
                                               | (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__30__pte 
                                                  >> 3U))) 
                                           & ((0U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_priv))
                                               ? (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__30__pte 
                                                  >> 4U)
                                               : ((~ 
                                                   (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__30__pte 
                                                    >> 4U)) 
                                                  | ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__30__x)) 
                                                     & (vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__req_mstatus 
                                                        >> 0x12U))))) 
                                          & (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__30__pte 
                                             >> 6U)) 
                                         & ((~ (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__30__w)) 
                                            | (__Vfunc_v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_mmu_i__DOT__perm_ok__30__pte 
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
                                                            __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_satp_sv32__36__v 
                                                                = vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__newv;
                                                            __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_satp_sv32__36__Vfuncout 
                                                                = __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_satp_sv32__36__v;
                                                            vlSelfRef.v1_tb__DOT__dut__DOT__u_csr__DOT__csr_satp 
                                                                = __Vfunc_v1_tb__DOT__dut__DOT__u_csr__DOT__pack_satp_sv32__36__Vfuncout;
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
                    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__funct3 
                        = (7U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[6U] 
                                 >> 0x0000000bU));
                    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__low2 
                        = (3U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[0U]);
                    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__raw_data 
                        = ((IData)(((0x00001000U == 
                                     (0x00003800U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl[2U])) 
                                    & (0xf004fff0U 
                                       == vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[0U])))
                            ? vlSelfRef.v1_tb__DOT__dut__DOT__counter
                            : (((~ (0U != (3U & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__memory_ctrl[2U] 
                                                 >> 0x0000000bU)))) 
                                & (0xf00400f4U == vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[0U]))
                                ? 1U : vlSelfRef.v1_tb__DOT__rd));
                    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__byte_data 
                        = (0x000000ffU & ((0U == (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__low2))
                                           ? __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__raw_data
                                           : ((1U == (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__low2))
                                               ? (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__raw_data 
                                                  >> 8U)
                                               : ((2U 
                                                   == (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__low2))
                                                   ? 
                                                  (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__raw_data 
                                                   >> 0x10U)
                                                   : 
                                                  (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__raw_data 
                                                   >> 0x18U)))));
                    __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__half_data 
                        = (0x0000ffffU & ((2U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__low2))
                                           ? (__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__raw_data 
                                              >> 0x10U)
                                           : __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__raw_data));
                    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT____VlemCall_7__load_result 
                        = ((4U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__funct3))
                            ? ((2U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__funct3))
                                ? __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__raw_data
                                : ((1U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__funct3))
                                    ? (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__half_data)
                                    : (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__byte_data)))
                            : ((2U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__funct3))
                                ? __Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__raw_data
                                : ((1U & (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__funct3))
                                    ? (((- (IData)(
                                                   (1U 
                                                    & ((IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__half_data) 
                                                       >> 0x0fU)))) 
                                        << 0x00000010U) 
                                       | (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__half_data))
                                    : (((- (IData)(
                                                   (1U 
                                                    & ((IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__byte_data) 
                                                       >> 7U)))) 
                                        << 8U) | (IData)(__Vfunc_v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__load_result__10__byte_data)))));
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
                                            : ((((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_12) 
                                                 + vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__operand_1) 
                                                << 0x00000010U) 
                                               | (0x0000ffffU 
                                                  & ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_11) 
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
                                         : (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_12) 
                                             << 0x00000010U) 
                                            | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_11))) 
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
                                            : vlSelfRef.__VdfgRegularize_h6e95ff9d_0_13))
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
                                              | ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_19) 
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
                                                             | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_32)))))))))) 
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
                                                  & ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_30) 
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
                                                    & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_30))))) 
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
                                                                  ? (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_21)
                                                                  : 
                                                                 ((IData)(
                                                                          (0x00005013U 
                                                                           == 
                                                                           (0x0000707fU 
                                                                            & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)))
                                                                   ? (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_21)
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
                                               : ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_22) 
                                                  | ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_0) 
                                                     | ((3U 
                                                         == 
                                                         (0x0000007fU 
                                                          & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                                        | ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_20) 
                                                           | (((0x33U 
                                                                == 
                                                                (0x0000007fU 
                                                                 & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
                                                               & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_31)) 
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
                                                                                & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_31))) 
                                                                                | (IData)(
                                                                                (0x00001000U 
                                                                                == 
                                                                                (0xfe007000U 
                                                                                & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data))))))))))) 
                                                                 | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_7)))))))))) 
                               << 4U) | ((((3U == (0x0000007fU 
                                                   & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data))
                                            ? 1U : 
                                           ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_7)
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
                                                                 | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_7))))))))) 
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
                                        | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_19))
                                        ? (((- (IData)(
                                                       (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                        >> 0x0000001fU))) 
                                            << 0x0000000cU) 
                                           | (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                              >> 0x00000014U))
                                        : (0xfffff000U 
                                           & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                              & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_20))))))))) 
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
                                        | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_19))
                                        ? (((- (IData)(
                                                       (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                                        >> 0x0000001fU))) 
                                            << 0x0000000cU) 
                                           | (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                              >> 0x00000014U))
                                        : (0xfffff000U 
                                           & (vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
                                              & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_20))))))))) 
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
                   & (vlSelfRef.__VdfgRegularize_h6e95ff9d_0_13 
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
        vlSelfRef.v1_tb__DOT__pa = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__state = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__vaddr = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__mmu_valid = 0U;
        vlSelfRef.v1_tb__DOT__preq = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__fetch_done = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__fetch_busy = 0U;
        vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__burst_count = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__burst_start_word = 0U;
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
        vlSelfRef.v1_tb__DOT__dut__DOT__i_fetch_fault_pending = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__i_access_fault = 0U;
        vlSelfRef.v1_tb__DOT__dut__DOT__i_fault_vaddr = 0U;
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
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__fetch_pc 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__fetch_pc;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__state 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__state;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__burst_count 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_fetch__DOT__burst_count;
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_target 
        = vlSelfRef.__Vdly__v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__request_target;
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
    vlSelfRef.v1_tb__DOT__ple_write = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_write_valid) 
                                       & (0x001000b0U 
                                          == (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_address 
                                              >> 8U)));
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
    vlSelfRef.v1_tb__DOT__ple_read = ((0x001000b0U 
                                       == (vlSelfRef.v1_tb__DOT__ra 
                                           >> 8U)) 
                                      & (IData)(vlSelfRef.v1_tb__DOT__rv));
    vlSelfRef.v1_tb__DOT____Vcellinp__engine__addr 
        = (0x000000ffU & ((IData)(vlSelfRef.v1_tb__DOT__ple_write)
                           ? vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__mem_address
                           : vlSelfRef.v1_tb__DOT__ra));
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
    vlSelfRef.v1_tb__DOT____Vcellinp__engine__valid 
        = ((IData)(vlSelfRef.v1_tb__DOT__ple_write) 
           | (IData)(vlSelfRef.v1_tb__DOT__ple_read));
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
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_14 = (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[1U] 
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
    __VdfgRegularize_h6e95ff9d_0_36 = ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_15) 
                                       & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__commit[8U] 
                                          >> 3U));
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
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__early_branch_valid 
        = ((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[1U] 
            & (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_wb[8U] 
               >> 3U)) & (~ (IData)(__VdfgRegularize_h6e95ff9d_0_35)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__pc_update_valid 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__early_branch_valid) 
           | (IData)(__VdfgRegularize_h6e95ff9d_0_36));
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
                               >> 3U)) | (IData)(__VdfgRegularize_h6e95ff9d_0_36)));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__rem_ge_div_w 
        = (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__rem_shift_w 
           >= (QData)((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__u_divider__DOT__divisor_abs)));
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
    vlSelfRef.v1_tb__DOT__dut__DOT__i_pf = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__i_fetch_fault_pending) 
                                            & ((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__execute_task_busy)) 
                                               & ((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__fifo_req_ready)) 
                                                  & (vlSelfRef.v1_tb__DOT__dut__DOT__pc 
                                                     == vlSelfRef.v1_tb__DOT__dut__DOT__i_fault_vaddr))));
    v1_tb__DOT__dut__DOT__i_pf_event = ((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__fault_seen)) 
                                        & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__i_pf));
    __VdfgRegularize_h6e95ff9d_0_34 = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__i_pf) 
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
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_6;
    __VdfgRegularize_h6e95ff9d_0_6 = 0;
    CData/*6:0*/ __VdfgRegularize_h6e95ff9d_0_24;
    __VdfgRegularize_h6e95ff9d_0_24 = 0;
    // Body
    __VdfgRegularize_h6e95ff9d_0_24 = (0x0000007fU 
                                       & vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__words
                                       [vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__rd]);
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
    vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__valid 
        = ((IData)(vlSelfRef.v1_tb__DOT__engine__DOT__pending) 
           | (IData)(vlSelfRef.v1_tb__DOT____Vcellinp__engine__valid));
    vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_active)
            ? vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__words
           [vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_target__DOT__rd]
            : vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__words
           [vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__rd]);
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_head 
        = (((0x63U == (IData)(__VdfgRegularize_h6e95ff9d_0_24)) 
            | (0x6fU == (IData)(__VdfgRegularize_h6e95ff9d_0_24))) 
           & (0U != (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_count)));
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
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_pc 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__candidate_head)
            ? vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_pc
            : vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__opcode_read_pc);
    vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__host_state 
        = ((IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__valid) 
           & ((IData)(vlSelfRef.v1_tb__DOT__ple_ready) 
              & ((IData)(vlSelfRef.v1_tb__DOT__response_write) 
                 & (((0x34U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr)) 
                     | (0x50U == (IData)(vlSelfRef.v1_tb__DOT__engine__DOT____Vcellinp__core__addr))) 
                    & (0x00000200U > vlSelfRef.v1_tb__DOT__engine__DOT__core__DOT__state_addr)))));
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
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_csr_any 
        = ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_32) 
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
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_22 = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__accel) 
                                                 | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_pulp));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_Decorder__DOT__is_R_type_w 
        = ((0x33U == (0x0000007fU & vlSelfRef.v1_tb__DOT__dut__DOT__fifo_opcode_data)) 
           | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_22));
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
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_39;
    __VdfgRegularize_h6e95ff9d_0_39 = 0;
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
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__u_normal__DOT__put 
        = ((0x10U > (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__normal_count)) 
           & (IData)(v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT____Vcellinp__u_normal__push));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_fire 
        = (IData)(((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[8U] 
                    >> 2U) & ((0x00000080U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[4U])
                               ? (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__load_done)
                               : ((~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[4U] 
                                      >> 6U)) | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__store_done)))));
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
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_valid 
        = (IData)(((vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__issue_ex[7U] 
                    >> 2U) & ((~ (vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__ex_mem[8U] 
                                  >> 2U)) | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_inst_unit__DOT__mem_fire))));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__target_flush 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__redirect) 
           | ((3U == (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__state)) 
              | (((~ (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__promote)) 
                  & (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__resolved)) 
                 | (IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_fetch_unit__DOT__u_predict__DOT__predict))));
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
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__mul_start 
        = ((IData)(vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__is_mul_op) 
           & (IData)(__VdfgRegularize_h6e95ff9d_0_39));
    vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__u_execute__DOT__div_start 
        = (IData)(((0x00070000U == (0x00070000U & vlSelfRef.v1_tb__DOT__dut__DOT__u_inst_engine__DOT__execute_ctrl[2U])) 
                   & (IData)(__VdfgRegularize_h6e95ff9d_0_39)));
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
    if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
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
                                                         | ((((~ (IData)(vlSelfRef.v1_tb__DOT__clock)) 
                                                              & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__v1_tb__DOT__clock__0)) 
                                                             << 1U) 
                                                            | ((IData)(vlSelfRef.v1_tb__DOT__clock) 
                                                               & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__v1_tb__DOT__clock__0)))))));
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
            if ((5ULL & vlSelfRef.__VnbaTriggered[0U])) {
                Vv1_tb___024root___nba_sequent__TOP__0(vlSelf);
            }
            if ((1ULL & vlSelfRef.__VnbaTriggered[0U])) {
                Vv1_tb___024root___nba_sequent__TOP__1(vlSelf);
            }
            if ((2ULL & vlSelfRef.__VnbaTriggered[0U])) {
                Vv1_tb___024root___nba_sequent__TOP__2(vlSelf);
            }
            if ((5ULL & vlSelfRef.__VnbaTriggered[0U])) {
                Vv1_tb___024root___nba_sequent__TOP__3(vlSelf);
            }
            if ((5ULL & vlSelfRef.__VnbaTriggered[0U])) {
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
