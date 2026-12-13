// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vinstruction_tb.h for the primary calling header

#include "Vinstruction_tb__pch.h"

VlCoroutine Vinstruction_tb___024root___eval_initial__TOP__Vtiming__0(Vinstruction_tb___024root* vlSelf);
VlCoroutine Vinstruction_tb___024root___eval_initial__TOP__Vtiming__1(Vinstruction_tb___024root* vlSelf);

void Vinstruction_tb___024root___eval_initial(Vinstruction_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vinstruction_tb___024root___eval_initial\n"); );
    Vinstruction_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vinstruction_tb___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vinstruction_tb___024root___eval_initial__TOP__Vtiming__1(vlSelf);
}

void Vinstruction_tb___024root____VbeforeTrig_h3652f1c5__0(Vinstruction_tb___024root* vlSelf, const char* __VeventDescription);

VlCoroutine Vinstruction_tb___024root___eval_initial__TOP__Vtiming__0(Vinstruction_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vinstruction_tb___024root___eval_initial__TOP__Vtiming__0\n"); );
    Vinstruction_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ instruction_tb__DOT__unnamedblk1_1__DOT____Vrepeat0;
    instruction_tb__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ instruction_tb__DOT__unnamedblk1__DOT__op;
    instruction_tb__DOT__unnamedblk1__DOT__op = 0;
    IData/*31:0*/ instruction_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__i;
    instruction_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__i = 0;
    IData/*31:0*/ instruction_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__j;
    instruction_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__j = 0;
    IData/*31:0*/ instruction_tb__DOT__unnamedblk1__DOT__unnamedblk1_2__DOT____Vrepeat1;
    instruction_tb__DOT__unnamedblk1__DOT__unnamedblk1_2__DOT____Vrepeat1 = 0;
    IData/*31:0*/ instruction_tb__DOT__unnamedblk4__DOT__i;
    instruction_tb__DOT__unnamedblk4__DOT__i = 0;
    IData/*31:0*/ __Vtask_instruction_tb__DOT__check__0__op;
    __Vtask_instruction_tb__DOT__check__0__op = 0;
    IData/*31:0*/ __Vtask_instruction_tb__DOT__check__0__x;
    __Vtask_instruction_tb__DOT__check__0__x = 0;
    IData/*31:0*/ __Vtask_instruction_tb__DOT__check__0__z;
    __Vtask_instruction_tb__DOT__check__0__z = 0;
    SData/*15:0*/ __Vtask_instruction_tb__DOT__check__0____VlefCond_5;
    __Vtask_instruction_tb__DOT__check__0____VlefCond_5 = 0;
    SData/*15:0*/ __Vtask_instruction_tb__DOT__check__0____VlefCall_4__rot;
    __Vtask_instruction_tb__DOT__check__0____VlefCall_4__rot = 0;
    SData/*15:0*/ __Vtask_instruction_tb__DOT__check__0____VlefCond_3;
    __Vtask_instruction_tb__DOT__check__0____VlefCond_3 = 0;
    SData/*15:0*/ __Vtask_instruction_tb__DOT__check__0____VlefCall_2__rot;
    __Vtask_instruction_tb__DOT__check__0____VlefCall_2__rot = 0;
    SData/*15:0*/ __Vtask_instruction_tb__DOT__check__0____VlefCall_1__rot;
    __Vtask_instruction_tb__DOT__check__0____VlefCall_1__rot = 0;
    SData/*15:0*/ __Vtask_instruction_tb__DOT__check__0____VlefCall_0__rot;
    __Vtask_instruction_tb__DOT__check__0____VlefCall_0__rot = 0;
    IData/*31:0*/ __Vtask_instruction_tb__DOT__check__0__expected;
    __Vtask_instruction_tb__DOT__check__0__expected = 0;
    SData/*15:0*/ __Vtask_instruction_tb__DOT__check__0__low;
    __Vtask_instruction_tb__DOT__check__0__low = 0;
    SData/*15:0*/ __Vtask_instruction_tb__DOT__check__0__high_lane;
    __Vtask_instruction_tb__DOT__check__0__high_lane = 0;
    SData/*15:0*/ __Vfunc_instruction_tb__DOT__rot__1__Vfuncout;
    __Vfunc_instruction_tb__DOT__rot__1__Vfuncout = 0;
    SData/*15:0*/ __Vfunc_instruction_tb__DOT__rot__1__x;
    __Vfunc_instruction_tb__DOT__rot__1__x = 0;
    SData/*15:0*/ __Vfunc_instruction_tb__DOT__rot__2__Vfuncout;
    __Vfunc_instruction_tb__DOT__rot__2__Vfuncout = 0;
    SData/*15:0*/ __Vfunc_instruction_tb__DOT__rot__2__x;
    __Vfunc_instruction_tb__DOT__rot__2__x = 0;
    SData/*15:0*/ __Vfunc_instruction_tb__DOT__rot__3__Vfuncout;
    __Vfunc_instruction_tb__DOT__rot__3__Vfuncout = 0;
    SData/*15:0*/ __Vfunc_instruction_tb__DOT__rot__3__x;
    __Vfunc_instruction_tb__DOT__rot__3__x = 0;
    SData/*15:0*/ __Vfunc_instruction_tb__DOT__rot__4__Vfuncout;
    __Vfunc_instruction_tb__DOT__rot__4__Vfuncout = 0;
    SData/*15:0*/ __Vfunc_instruction_tb__DOT__rot__4__x;
    __Vfunc_instruction_tb__DOT__rot__4__x = 0;
    IData/*31:0*/ __Vtask_instruction_tb__DOT__check__5__op;
    __Vtask_instruction_tb__DOT__check__5__op = 0;
    IData/*31:0*/ __Vtask_instruction_tb__DOT__check__5__x;
    __Vtask_instruction_tb__DOT__check__5__x = 0;
    IData/*31:0*/ __Vtask_instruction_tb__DOT__check__5__z;
    __Vtask_instruction_tb__DOT__check__5__z = 0;
    SData/*15:0*/ __Vtask_instruction_tb__DOT__check__5____VlefCond_5;
    __Vtask_instruction_tb__DOT__check__5____VlefCond_5 = 0;
    SData/*15:0*/ __Vtask_instruction_tb__DOT__check__5____VlefCall_4__rot;
    __Vtask_instruction_tb__DOT__check__5____VlefCall_4__rot = 0;
    SData/*15:0*/ __Vtask_instruction_tb__DOT__check__5____VlefCond_3;
    __Vtask_instruction_tb__DOT__check__5____VlefCond_3 = 0;
    SData/*15:0*/ __Vtask_instruction_tb__DOT__check__5____VlefCall_2__rot;
    __Vtask_instruction_tb__DOT__check__5____VlefCall_2__rot = 0;
    SData/*15:0*/ __Vtask_instruction_tb__DOT__check__5____VlefCall_1__rot;
    __Vtask_instruction_tb__DOT__check__5____VlefCall_1__rot = 0;
    SData/*15:0*/ __Vtask_instruction_tb__DOT__check__5____VlefCall_0__rot;
    __Vtask_instruction_tb__DOT__check__5____VlefCall_0__rot = 0;
    IData/*31:0*/ __Vtask_instruction_tb__DOT__check__5__expected;
    __Vtask_instruction_tb__DOT__check__5__expected = 0;
    SData/*15:0*/ __Vtask_instruction_tb__DOT__check__5__low;
    __Vtask_instruction_tb__DOT__check__5__low = 0;
    SData/*15:0*/ __Vtask_instruction_tb__DOT__check__5__high_lane;
    __Vtask_instruction_tb__DOT__check__5__high_lane = 0;
    SData/*15:0*/ __Vfunc_instruction_tb__DOT__rot__6__Vfuncout;
    __Vfunc_instruction_tb__DOT__rot__6__Vfuncout = 0;
    SData/*15:0*/ __Vfunc_instruction_tb__DOT__rot__6__x;
    __Vfunc_instruction_tb__DOT__rot__6__x = 0;
    SData/*15:0*/ __Vfunc_instruction_tb__DOT__rot__7__Vfuncout;
    __Vfunc_instruction_tb__DOT__rot__7__Vfuncout = 0;
    SData/*15:0*/ __Vfunc_instruction_tb__DOT__rot__7__x;
    __Vfunc_instruction_tb__DOT__rot__7__x = 0;
    SData/*15:0*/ __Vfunc_instruction_tb__DOT__rot__8__Vfuncout;
    __Vfunc_instruction_tb__DOT__rot__8__Vfuncout = 0;
    SData/*15:0*/ __Vfunc_instruction_tb__DOT__rot__8__x;
    __Vfunc_instruction_tb__DOT__rot__8__x = 0;
    SData/*15:0*/ __Vfunc_instruction_tb__DOT__rot__9__Vfuncout;
    __Vfunc_instruction_tb__DOT__rot__9__Vfuncout = 0;
    SData/*15:0*/ __Vfunc_instruction_tb__DOT__rot__9__x;
    __Vfunc_instruction_tb__DOT__rot__9__x = 0;
    // Body
    vlSelfRef.instruction_tb__DOT__seeds[0U] = 0U;
    vlSelfRef.instruction_tb__DOT__seeds[1U] = 1U;
    vlSelfRef.instruction_tb__DOT__seeds[2U] = 0xffffffffU;
    vlSelfRef.instruction_tb__DOT__seeds[3U] = 0x80008000U;
    vlSelfRef.instruction_tb__DOT__seeds[4U] = 0x7fff7fffU;
    vlSelfRef.instruction_tb__DOT__seeds[5U] = 0x0000ffffU;
    vlSelfRef.instruction_tb__DOT__seeds[6U] = 0xffff0000U;
    vlSelfRef.instruction_tb__DOT__seeds[7U] = 0x0000001fU;
    instruction_tb__DOT__unnamedblk1_1__DOT____Vrepeat0 = 2U;
    while (VL_LTS_III(32, 0U, instruction_tb__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vinstruction_tb___024root____VbeforeTrig_h3652f1c5__0(vlSelf, 
                                                              "@(negedge instruction_tb.clk)");
        co_await vlSelfRef.__VtrigSched_h3652f1c5__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge instruction_tb.clk)", 
                                                             "/home/haruhiko/Program/PSC_FPGA/hardware/rtl/soc/cpu_v1/instruction_tb.sv", 
                                                             46);
        instruction_tb__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (instruction_tb__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    vlSelfRef.instruction_tb__DOT__rst_n = 1U;
    instruction_tb__DOT__unnamedblk1__DOT__op = 0U;
    while (VL_GTS_III(32, 5U, instruction_tb__DOT__unnamedblk1__DOT__op)) {
        instruction_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__i = 0U;
        while (VL_GTES_III(32, 7U, instruction_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__i)) {
            instruction_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__j = 0U;
            while (VL_GTES_III(32, 7U, instruction_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__j)) {
                __Vtask_instruction_tb__DOT__check__0__z 
                    = vlSelfRef.instruction_tb__DOT__seeds
                    [(7U & instruction_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__j)];
                __Vtask_instruction_tb__DOT__check__0__x 
                    = vlSelfRef.instruction_tb__DOT__seeds
                    [(7U & instruction_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__i)];
                __Vtask_instruction_tb__DOT__check__0__op 
                    = instruction_tb__DOT__unnamedblk1__DOT__op;
                __Vtask_instruction_tb__DOT__check__0__expected = 0;
                __Vtask_instruction_tb__DOT__check__0__low = 0;
                __Vtask_instruction_tb__DOT__check__0__high_lane = 0;
                Vinstruction_tb___024root____VbeforeTrig_h3652f1c5__0(vlSelf, 
                                                                      "@(negedge instruction_tb.clk)");
                co_await vlSelfRef.__VtrigSched_h3652f1c5__0.trigger(0U, 
                                                                     nullptr, 
                                                                     "@(negedge instruction_tb.clk)", 
                                                                     "/home/haruhiko/Program/PSC_FPGA/hardware/rtl/soc/cpu_v1/instruction_tb.sv", 
                                                                     20);
                vlSelfRef.instruction_tb__DOT__a = __Vtask_instruction_tb__DOT__check__0__x;
                vlSelfRef.instruction_tb__DOT__b = __Vtask_instruction_tb__DOT__check__0__z;
                vlSelfRef.instruction_tb__DOT__ir = 
                    (0x0003898bU | ((((0U == __Vtask_instruction_tb__DOT__check__0__op)
                                       ? 0U : 3U) << 0x00000014U) 
                                    | (0x00007000U 
                                       & (__Vtask_instruction_tb__DOT__check__0__op 
                                          << 0x0000000cU))));
                if ((0U == __Vtask_instruction_tb__DOT__check__0__op)) {
                    __Vfunc_instruction_tb__DOT__rot__1__x 
                        = (__Vtask_instruction_tb__DOT__check__0__x 
                           >> 0x10U);
                    __Vfunc_instruction_tb__DOT__rot__1__Vfuncout = 0U;
                    __Vfunc_instruction_tb__DOT__rot__1__Vfuncout 
                        = (0x0000ffffU & (((IData)(__Vfunc_instruction_tb__DOT__rot__1__x) 
                                           << 1U) | 
                                          ((IData)(__Vfunc_instruction_tb__DOT__rot__1__x) 
                                           >> 0x0000000fU)));
                    __Vtask_instruction_tb__DOT__check__0____VlefCall_0__rot 
                        = __Vfunc_instruction_tb__DOT__rot__1__Vfuncout;
                    __Vfunc_instruction_tb__DOT__rot__2__x 
                        = (0x0000ffffU & __Vtask_instruction_tb__DOT__check__0__x);
                    __Vfunc_instruction_tb__DOT__rot__2__Vfuncout = 0U;
                    __Vfunc_instruction_tb__DOT__rot__2__Vfuncout 
                        = (0x0000ffffU & (((IData)(__Vfunc_instruction_tb__DOT__rot__2__x) 
                                           << 1U) | 
                                          ((IData)(__Vfunc_instruction_tb__DOT__rot__2__x) 
                                           >> 0x0000000fU)));
                    __Vtask_instruction_tb__DOT__check__0____VlefCall_1__rot 
                        = __Vfunc_instruction_tb__DOT__rot__2__Vfuncout;
                    __Vtask_instruction_tb__DOT__check__0__expected 
                        = (((IData)(__Vtask_instruction_tb__DOT__check__0____VlefCall_0__rot) 
                            << 0x00000010U) | (IData)(__Vtask_instruction_tb__DOT__check__0____VlefCall_1__rot));
                } else if (((1U == __Vtask_instruction_tb__DOT__check__0__op) 
                            || (2U == __Vtask_instruction_tb__DOT__check__0__op))) {
                    if ((1U == __Vtask_instruction_tb__DOT__check__0__op)) {
                        __Vtask_instruction_tb__DOT__check__0____VlefCond_3 
                            = (0x0000ffffU & (__Vtask_instruction_tb__DOT__check__0__x 
                                              + __Vtask_instruction_tb__DOT__check__0__z));
                        __Vtask_instruction_tb__DOT__check__0____VlefCond_5 
                            = (0x0000ffffU & ((__Vtask_instruction_tb__DOT__check__0__x 
                                               >> 0x10U) 
                                              + (__Vtask_instruction_tb__DOT__check__0__z 
                                                 >> 0x10U)));
                    } else {
                        __Vfunc_instruction_tb__DOT__rot__3__x 
                            = (0x0000ffffU & __Vtask_instruction_tb__DOT__check__0__x);
                        __Vfunc_instruction_tb__DOT__rot__3__Vfuncout = 0U;
                        __Vfunc_instruction_tb__DOT__rot__3__Vfuncout 
                            = (0x0000ffffU & (((IData)(__Vfunc_instruction_tb__DOT__rot__3__x) 
                                               << 1U) 
                                              | ((IData)(__Vfunc_instruction_tb__DOT__rot__3__x) 
                                                 >> 0x0000000fU)));
                        __Vtask_instruction_tb__DOT__check__0____VlefCall_2__rot 
                            = __Vfunc_instruction_tb__DOT__rot__3__Vfuncout;
                        __Vtask_instruction_tb__DOT__check__0____VlefCond_3 
                            = (0x0000ffffU & ((IData)(__Vtask_instruction_tb__DOT__check__0____VlefCall_2__rot) 
                                              + (__Vtask_instruction_tb__DOT__check__0__z 
                                                 >> 0x10U)));
                        __Vfunc_instruction_tb__DOT__rot__4__x 
                            = (__Vtask_instruction_tb__DOT__check__0__x 
                               >> 0x10U);
                        __Vfunc_instruction_tb__DOT__rot__4__Vfuncout = 0U;
                        __Vfunc_instruction_tb__DOT__rot__4__Vfuncout 
                            = (0x0000ffffU & (((IData)(__Vfunc_instruction_tb__DOT__rot__4__x) 
                                               << 1U) 
                                              | ((IData)(__Vfunc_instruction_tb__DOT__rot__4__x) 
                                                 >> 0x0000000fU)));
                        __Vtask_instruction_tb__DOT__check__0____VlefCall_4__rot 
                            = __Vfunc_instruction_tb__DOT__rot__4__Vfuncout;
                        __Vtask_instruction_tb__DOT__check__0____VlefCond_5 
                            = (0x0000ffffU & ((IData)(__Vtask_instruction_tb__DOT__check__0____VlefCall_4__rot) 
                                              + __Vtask_instruction_tb__DOT__check__0__x));
                    }
                    __Vtask_instruction_tb__DOT__check__0__low 
                        = __Vtask_instruction_tb__DOT__check__0____VlefCond_3;
                    __Vtask_instruction_tb__DOT__check__0__high_lane 
                        = __Vtask_instruction_tb__DOT__check__0____VlefCond_5;
                    __Vtask_instruction_tb__DOT__check__0__expected 
                        = (((IData)(__Vtask_instruction_tb__DOT__check__0__high_lane) 
                            << 0x00000010U) | (IData)(__Vtask_instruction_tb__DOT__check__0__low));
                } else if ((3U == __Vtask_instruction_tb__DOT__check__0__op)) {
                    __Vtask_instruction_tb__DOT__check__0__expected 
                        = (1U & VL_SHIFTR_III(32,32,32, __Vtask_instruction_tb__DOT__check__0__x, 
                                              (0x0000000fU 
                                               & __Vtask_instruction_tb__DOT__check__0__z)));
                } else if ((4U == __Vtask_instruction_tb__DOT__check__0__op)) {
                    vlSelfRef.instruction_tb__DOT__ir = 0x4833d9b3U;
                    __Vtask_instruction_tb__DOT__check__0__expected 
                        = (1U & VL_SHIFTR_III(32,32,32, __Vtask_instruction_tb__DOT__check__0__x, 
                                              (0x0000001fU 
                                               & __Vtask_instruction_tb__DOT__check__0__z)));
                }
                co_await vlSelfRef.__VdlySched.delay(1ULL, 
                                                     nullptr, 
                                                     "/home/haruhiko/Program/PSC_FPGA/hardware/rtl/soc/cpu_v1/instruction_tb.sv", 
                                                     37);
                if (VL_UNLIKELY(((1U & ((((((~ (IData)(vlSelfRef.instruction_tb__DOT__done)) 
                                            | (0U != (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__state))) 
                                           | (0x00000030U 
                                              != (0x00000031U 
                                                  & vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[0U]))) 
                                          | (0x00000080U 
                                             != (0x00000280U 
                                                 & vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[2U]))) 
                                         | (0x00980000U 
                                            != (0x00f80000U 
                                                & vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[3U]))) 
                                        | (((vlSelfRef.instruction_tb__DOT__y 
                                             != __Vtask_instruction_tb__DOT__check__0__expected) 
                                            | (7U != 
                                               (0x0000001fU 
                                                & ((vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[4U] 
                                                    << 3U) 
                                                   | (vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[3U] 
                                                      >> 0x0000001dU))))) 
                                           | ((0x0000001fU 
                                               & (vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[3U] 
                                                  >> 0x00000018U)) 
                                              != ((0U 
                                                   == __Vtask_instruction_tb__DOT__check__0__op)
                                                   ? 0U
                                                   : 3U)))))))) {
                    VL_WRITEF_NX("[%0t] %%Fatal: instruction_tb.sv:41: Assertion failed in %m: op=%d a=%x b=%x result=%x expected=%x\n",8, 'M',vlSymsp->name(),"instruction_tb.check", 'T',-12
                                 , '#',64,VL_TIME_UNITED_Q(1)
                                 , '~',32,__Vtask_instruction_tb__DOT__check__0__op
                                 , '#',32,__Vtask_instruction_tb__DOT__check__0__x
                                 , '#',32,__Vtask_instruction_tb__DOT__check__0__z
                                 , '#',32,vlSelfRef.instruction_tb__DOT__y
                                 , '#',32,__Vtask_instruction_tb__DOT__check__0__expected);
                    VL_STOP_MT("/home/haruhiko/Program/PSC_FPGA/hardware/rtl/soc/cpu_v1/instruction_tb.sv", 41, "", false);
                }
                instruction_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__j 
                    = ((IData)(1U) + instruction_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__unnamedblk3__DOT__j);
            }
            instruction_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__i 
                = ((IData)(1U) + instruction_tb__DOT__unnamedblk1__DOT__unnamedblk2__DOT__i);
        }
        instruction_tb__DOT__unnamedblk1__DOT__unnamedblk1_2__DOT____Vrepeat1 = 0x00000100U;
        while (VL_LTS_III(32, 0U, instruction_tb__DOT__unnamedblk1__DOT__unnamedblk1_2__DOT____Vrepeat1)) {
            __Vtask_instruction_tb__DOT__check__5__z 
                = VL_RANDOM_I();
            __Vtask_instruction_tb__DOT__check__5__x 
                = VL_RANDOM_I();
            __Vtask_instruction_tb__DOT__check__5__op 
                = instruction_tb__DOT__unnamedblk1__DOT__op;
            __Vtask_instruction_tb__DOT__check__5__expected = 0;
            __Vtask_instruction_tb__DOT__check__5__low = 0;
            __Vtask_instruction_tb__DOT__check__5__high_lane = 0;
            Vinstruction_tb___024root____VbeforeTrig_h3652f1c5__0(vlSelf, 
                                                                  "@(negedge instruction_tb.clk)");
            co_await vlSelfRef.__VtrigSched_h3652f1c5__0.trigger(0U, 
                                                                 nullptr, 
                                                                 "@(negedge instruction_tb.clk)", 
                                                                 "/home/haruhiko/Program/PSC_FPGA/hardware/rtl/soc/cpu_v1/instruction_tb.sv", 
                                                                 20);
            vlSelfRef.instruction_tb__DOT__a = __Vtask_instruction_tb__DOT__check__5__x;
            vlSelfRef.instruction_tb__DOT__b = __Vtask_instruction_tb__DOT__check__5__z;
            vlSelfRef.instruction_tb__DOT__ir = (0x0003898bU 
                                                 | ((((0U 
                                                       == __Vtask_instruction_tb__DOT__check__5__op)
                                                       ? 0U
                                                       : 3U) 
                                                     << 0x00000014U) 
                                                    | (0x00007000U 
                                                       & (__Vtask_instruction_tb__DOT__check__5__op 
                                                          << 0x0000000cU))));
            if ((0U == __Vtask_instruction_tb__DOT__check__5__op)) {
                __Vfunc_instruction_tb__DOT__rot__6__x 
                    = (__Vtask_instruction_tb__DOT__check__5__x 
                       >> 0x10U);
                __Vfunc_instruction_tb__DOT__rot__6__Vfuncout = 0U;
                __Vfunc_instruction_tb__DOT__rot__6__Vfuncout 
                    = (0x0000ffffU & (((IData)(__Vfunc_instruction_tb__DOT__rot__6__x) 
                                       << 1U) | ((IData)(__Vfunc_instruction_tb__DOT__rot__6__x) 
                                                 >> 0x0000000fU)));
                __Vtask_instruction_tb__DOT__check__5____VlefCall_0__rot 
                    = __Vfunc_instruction_tb__DOT__rot__6__Vfuncout;
                __Vfunc_instruction_tb__DOT__rot__7__x 
                    = (0x0000ffffU & __Vtask_instruction_tb__DOT__check__5__x);
                __Vfunc_instruction_tb__DOT__rot__7__Vfuncout = 0U;
                __Vfunc_instruction_tb__DOT__rot__7__Vfuncout 
                    = (0x0000ffffU & (((IData)(__Vfunc_instruction_tb__DOT__rot__7__x) 
                                       << 1U) | ((IData)(__Vfunc_instruction_tb__DOT__rot__7__x) 
                                                 >> 0x0000000fU)));
                __Vtask_instruction_tb__DOT__check__5____VlefCall_1__rot 
                    = __Vfunc_instruction_tb__DOT__rot__7__Vfuncout;
                __Vtask_instruction_tb__DOT__check__5__expected 
                    = (((IData)(__Vtask_instruction_tb__DOT__check__5____VlefCall_0__rot) 
                        << 0x00000010U) | (IData)(__Vtask_instruction_tb__DOT__check__5____VlefCall_1__rot));
            } else if (((1U == __Vtask_instruction_tb__DOT__check__5__op) 
                        || (2U == __Vtask_instruction_tb__DOT__check__5__op))) {
                if ((1U == __Vtask_instruction_tb__DOT__check__5__op)) {
                    __Vtask_instruction_tb__DOT__check__5____VlefCond_3 
                        = (0x0000ffffU & (__Vtask_instruction_tb__DOT__check__5__x 
                                          + __Vtask_instruction_tb__DOT__check__5__z));
                    __Vtask_instruction_tb__DOT__check__5____VlefCond_5 
                        = (0x0000ffffU & ((__Vtask_instruction_tb__DOT__check__5__x 
                                           >> 0x10U) 
                                          + (__Vtask_instruction_tb__DOT__check__5__z 
                                             >> 0x10U)));
                } else {
                    __Vfunc_instruction_tb__DOT__rot__8__x 
                        = (0x0000ffffU & __Vtask_instruction_tb__DOT__check__5__x);
                    __Vfunc_instruction_tb__DOT__rot__8__Vfuncout = 0U;
                    __Vfunc_instruction_tb__DOT__rot__8__Vfuncout 
                        = (0x0000ffffU & (((IData)(__Vfunc_instruction_tb__DOT__rot__8__x) 
                                           << 1U) | 
                                          ((IData)(__Vfunc_instruction_tb__DOT__rot__8__x) 
                                           >> 0x0000000fU)));
                    __Vtask_instruction_tb__DOT__check__5____VlefCall_2__rot 
                        = __Vfunc_instruction_tb__DOT__rot__8__Vfuncout;
                    __Vtask_instruction_tb__DOT__check__5____VlefCond_3 
                        = (0x0000ffffU & ((IData)(__Vtask_instruction_tb__DOT__check__5____VlefCall_2__rot) 
                                          + (__Vtask_instruction_tb__DOT__check__5__z 
                                             >> 0x10U)));
                    __Vfunc_instruction_tb__DOT__rot__9__x 
                        = (__Vtask_instruction_tb__DOT__check__5__x 
                           >> 0x10U);
                    __Vfunc_instruction_tb__DOT__rot__9__Vfuncout = 0U;
                    __Vfunc_instruction_tb__DOT__rot__9__Vfuncout 
                        = (0x0000ffffU & (((IData)(__Vfunc_instruction_tb__DOT__rot__9__x) 
                                           << 1U) | 
                                          ((IData)(__Vfunc_instruction_tb__DOT__rot__9__x) 
                                           >> 0x0000000fU)));
                    __Vtask_instruction_tb__DOT__check__5____VlefCall_4__rot 
                        = __Vfunc_instruction_tb__DOT__rot__9__Vfuncout;
                    __Vtask_instruction_tb__DOT__check__5____VlefCond_5 
                        = (0x0000ffffU & ((IData)(__Vtask_instruction_tb__DOT__check__5____VlefCall_4__rot) 
                                          + __Vtask_instruction_tb__DOT__check__5__x));
                }
                __Vtask_instruction_tb__DOT__check__5__low 
                    = __Vtask_instruction_tb__DOT__check__5____VlefCond_3;
                __Vtask_instruction_tb__DOT__check__5__high_lane 
                    = __Vtask_instruction_tb__DOT__check__5____VlefCond_5;
                __Vtask_instruction_tb__DOT__check__5__expected 
                    = (((IData)(__Vtask_instruction_tb__DOT__check__5__high_lane) 
                        << 0x00000010U) | (IData)(__Vtask_instruction_tb__DOT__check__5__low));
            } else if ((3U == __Vtask_instruction_tb__DOT__check__5__op)) {
                __Vtask_instruction_tb__DOT__check__5__expected 
                    = (1U & VL_SHIFTR_III(32,32,32, __Vtask_instruction_tb__DOT__check__5__x, 
                                          (0x0000000fU 
                                           & __Vtask_instruction_tb__DOT__check__5__z)));
            } else if ((4U == __Vtask_instruction_tb__DOT__check__5__op)) {
                vlSelfRef.instruction_tb__DOT__ir = 0x4833d9b3U;
                __Vtask_instruction_tb__DOT__check__5__expected 
                    = (1U & VL_SHIFTR_III(32,32,32, __Vtask_instruction_tb__DOT__check__5__x, 
                                          (0x0000001fU 
                                           & __Vtask_instruction_tb__DOT__check__5__z)));
            }
            co_await vlSelfRef.__VdlySched.delay(1ULL, 
                                                 nullptr, 
                                                 "/home/haruhiko/Program/PSC_FPGA/hardware/rtl/soc/cpu_v1/instruction_tb.sv", 
                                                 37);
            if (VL_UNLIKELY(((1U & ((((((~ (IData)(vlSelfRef.instruction_tb__DOT__done)) 
                                        | (0U != (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__state))) 
                                       | (0x00000030U 
                                          != (0x00000031U 
                                              & vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[0U]))) 
                                      | (0x00000080U 
                                         != (0x00000280U 
                                             & vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[2U]))) 
                                     | (0x00980000U 
                                        != (0x00f80000U 
                                            & vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[3U]))) 
                                    | (((vlSelfRef.instruction_tb__DOT__y 
                                         != __Vtask_instruction_tb__DOT__check__5__expected) 
                                        | (7U != (0x0000001fU 
                                                  & ((vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[4U] 
                                                      << 3U) 
                                                     | (vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[3U] 
                                                        >> 0x0000001dU))))) 
                                       | ((0x0000001fU 
                                           & (vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[3U] 
                                              >> 0x00000018U)) 
                                          != ((0U == __Vtask_instruction_tb__DOT__check__5__op)
                                               ? 0U
                                               : 3U)))))))) {
                VL_WRITEF_NX("[%0t] %%Fatal: instruction_tb.sv:41: Assertion failed in %m: op=%d a=%x b=%x result=%x expected=%x\n",8, 'M',vlSymsp->name(),"instruction_tb.check", 'T',-12
                             , '#',64,VL_TIME_UNITED_Q(1)
                             , '~',32,__Vtask_instruction_tb__DOT__check__5__op
                             , '#',32,__Vtask_instruction_tb__DOT__check__5__x
                             , '#',32,__Vtask_instruction_tb__DOT__check__5__z
                             , '#',32,vlSelfRef.instruction_tb__DOT__y
                             , '#',32,__Vtask_instruction_tb__DOT__check__5__expected);
                VL_STOP_MT("/home/haruhiko/Program/PSC_FPGA/hardware/rtl/soc/cpu_v1/instruction_tb.sv", 41, "", false);
            }
            instruction_tb__DOT__unnamedblk1__DOT__unnamedblk1_2__DOT____Vrepeat1 
                = (instruction_tb__DOT__unnamedblk1__DOT__unnamedblk1_2__DOT____Vrepeat1 
                   - (IData)(1U));
        }
        instruction_tb__DOT__unnamedblk1__DOT__op = 
            ((IData)(1U) + instruction_tb__DOT__unnamedblk1__DOT__op);
    }
    instruction_tb__DOT__unnamedblk4__DOT__i = 0U;
    while (VL_GTES_III(32, 7U, instruction_tb__DOT__unnamedblk4__DOT__i)) {
        Vinstruction_tb___024root____VbeforeTrig_h3652f1c5__0(vlSelf, 
                                                              "@(negedge instruction_tb.clk)");
        co_await vlSelfRef.__VtrigSched_h3652f1c5__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge instruction_tb.clk)", 
                                                             "/home/haruhiko/Program/PSC_FPGA/hardware/rtl/soc/cpu_v1/instruction_tb.sv", 
                                                             53);
        vlSelfRef.instruction_tb__DOT__ir = (0x0211018bU 
                                             | (0x00007000U 
                                                & (instruction_tb__DOT__unnamedblk4__DOT__i 
                                                   << 0x0000000cU)));
        co_await vlSelfRef.__VdlySched.delay(1ULL, 
                                             nullptr, 
                                             "/home/haruhiko/Program/PSC_FPGA/hardware/rtl/soc/cpu_v1/instruction_tb.sv", 
                                             55);
        if (VL_UNLIKELY(((1U & ((~ vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[0U]) 
                                | (vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[2U] 
                                   >> 7U)))))) {
            VL_WRITEF_NX("[%0t] %%Fatal: instruction_tb.sv:56: Assertion failed in %m\n",3, 'M',vlSymsp->name(),"instruction_tb.unnamedblk4", 'T',-12
                         , '#',64,VL_TIME_UNITED_Q(1));
            VL_STOP_MT("/home/haruhiko/Program/PSC_FPGA/hardware/rtl/soc/cpu_v1/instruction_tb.sv", 56, "", false);
        }
        instruction_tb__DOT__unnamedblk4__DOT__i = 
            ((IData)(1U) + instruction_tb__DOT__unnamedblk4__DOT__i);
    }
    vlSelfRef.instruction_tb__DOT__ir = 0x0010000bU;
    co_await vlSelfRef.__VdlySched.delay(1ULL, nullptr, 
                                         "/home/haruhiko/Program/PSC_FPGA/hardware/rtl/soc/cpu_v1/instruction_tb.sv", 
                                         58);
    if (VL_UNLIKELY(((1U & ((~ vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[0U]) 
                            | (vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[2U] 
                               >> 7U)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: instruction_tb.sv:59: Assertion failed in %m\n",3, 'M',vlSymsp->name(),"instruction_tb", 'T',-12
                     , '#',64,VL_TIME_UNITED_Q(1));
        VL_STOP_MT("/home/haruhiko/Program/PSC_FPGA/hardware/rtl/soc/cpu_v1/instruction_tb.sv", 59, "", false);
    }
    VL_WRITEF_NX("PASS 1600 arithmetic/bit vectors, 9 reserved encodings\n",0);
    VL_FINISH_MT("/home/haruhiko/Program/PSC_FPGA/hardware/rtl/soc/cpu_v1/instruction_tb.sv", 61, "");
    co_return;
}

VlCoroutine Vinstruction_tb___024root___eval_initial__TOP__Vtiming__1(Vinstruction_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vinstruction_tb___024root___eval_initial__TOP__Vtiming__1\n"); );
    Vinstruction_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__VdlySched.delay(5ULL, 
                                             nullptr, 
                                             "/home/haruhiko/Program/PSC_FPGA/hardware/rtl/soc/cpu_v1/instruction_tb.sv", 
                                             5);
        vlSelfRef.instruction_tb__DOT__clk = (1U & 
                                              (~ (IData)(vlSelfRef.instruction_tb__DOT__clk)));
    }
    co_return;
}

bool Vinstruction_tb___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vinstruction_tb___024root___trigger_anySet__act\n"); );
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

void Vinstruction_tb___024root___act_comb__TOP__0(Vinstruction_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vinstruction_tb___024root___act_comb__TOP__0\n"); );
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

void Vinstruction_tb___024root___nba_sequent__TOP__0(Vinstruction_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vinstruction_tb___024root___nba_sequent__TOP__0\n"); );
    Vinstruction_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*1:0*/ __Vdly__instruction_tb__DOT__ex__DOT__state;
    __Vdly__instruction_tb__DOT__ex__DOT__state = 0;
    CData/*2:0*/ __Vdly__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__state;
    __Vdly__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__state = 0;
    CData/*2:0*/ __Vdly__instruction_tb__DOT__ex__DOT__u_divider__DOT__state;
    __Vdly__instruction_tb__DOT__ex__DOT__u_divider__DOT__state = 0;
    IData/*31:0*/ __Vdly__instruction_tb__DOT__ex__DOT__u_divider__DOT__quotient_reg;
    __Vdly__instruction_tb__DOT__ex__DOT__u_divider__DOT__quotient_reg = 0;
    CData/*5:0*/ __Vdly__instruction_tb__DOT__ex__DOT__u_divider__DOT__count;
    __Vdly__instruction_tb__DOT__ex__DOT__u_divider__DOT__count = 0;
    SData/*15:0*/ __VdlyVal__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v0;
    __VdlyVal__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v0 = 0;
    CData/*0:0*/ __VdlySet__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v0;
    __VdlySet__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v0 = 0;
    SData/*15:0*/ __VdlyVal__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v1;
    __VdlyVal__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v1 = 0;
    CData/*0:0*/ __VdlySet__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v1;
    __VdlySet__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v1 = 0;
    SData/*15:0*/ __VdlyVal__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v2;
    __VdlyVal__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v2 = 0;
    SData/*15:0*/ __VdlyVal__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v3;
    __VdlyVal__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v3 = 0;
    CData/*0:0*/ __VdlySet__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v4;
    __VdlySet__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v4 = 0;
    CData/*0:0*/ __VdlySet__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v5;
    __VdlySet__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v5 = 0;
    VlWide<3>/*95:0*/ __Vtemp_3;
    VlWide<3>/*95:0*/ __Vtemp_4;
    VlWide<3>/*95:0*/ __Vtemp_6;
    VlWide<3>/*95:0*/ __Vtemp_7;
    VlWide<3>/*95:0*/ __Vtemp_8;
    // Body
    __Vdly__instruction_tb__DOT__ex__DOT__u_divider__DOT__state 
        = vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__state;
    __Vdly__instruction_tb__DOT__ex__DOT__u_divider__DOT__quotient_reg 
        = vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__quotient_reg;
    __Vdly__instruction_tb__DOT__ex__DOT__u_divider__DOT__count 
        = vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__count;
    __Vdly__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__state 
        = vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__state;
    __VdlySet__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v0 = 0U;
    __VdlySet__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v1 = 0U;
    __VdlySet__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v4 = 0U;
    __VdlySet__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v5 = 0U;
    __Vdly__instruction_tb__DOT__ex__DOT__state = vlSelfRef.instruction_tb__DOT__ex__DOT__state;
    if (vlSelfRef.instruction_tb__DOT__rst_n) {
        if ((2U & (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__state))) {
            if ((1U & (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__state))) {
                __Vdly__instruction_tb__DOT__ex__DOT__state = 0U;
            } else if (vlSelfRef.instruction_tb__DOT__ex__DOT__mul_done) {
                vlSelfRef.instruction_tb__DOT__ex__DOT__multi_result 
                    = vlSelfRef.instruction_tb__DOT__ex__DOT__mul_out;
                __Vdly__instruction_tb__DOT__ex__DOT__state = 3U;
            }
        } else if ((1U & (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__state))) {
            if ((4U == (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__state))) {
                vlSelfRef.instruction_tb__DOT__ex__DOT__multi_result 
                    = ((0x00008000U & vlSelfRef.instruction_tb__DOT__decoder__DOT__decoder_ctrl_next[2U])
                        ? vlSelfRef.instruction_tb__DOT__ex__DOT__div_remainder
                        : vlSelfRef.instruction_tb__DOT__ex__DOT__div_quotient);
                __Vdly__instruction_tb__DOT__ex__DOT__state = 3U;
            }
        } else if (vlSelfRef.instruction_tb__DOT__ex__DOT__div_start) {
            __Vdly__instruction_tb__DOT__ex__DOT__state = 1U;
        } else if (vlSelfRef.instruction_tb__DOT__ex__DOT__mul_start) {
            __Vdly__instruction_tb__DOT__ex__DOT__state = 2U;
        }
        if ((4U & (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__state))) {
            if ((2U & (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__state))) {
                __Vdly__instruction_tb__DOT__ex__DOT__u_divider__DOT__state = 0U;
            } else if ((1U & (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__state))) {
                __Vdly__instruction_tb__DOT__ex__DOT__u_divider__DOT__state = 0U;
            } else if ((1U & (~ (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__div_start)))) {
                __Vdly__instruction_tb__DOT__ex__DOT__u_divider__DOT__state = 0U;
            }
        } else if ((2U & (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__state))) {
            if ((1U & (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__state))) {
                if ((0U == vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__divisor_abs)) {
                    vlSelfRef.instruction_tb__DOT__ex__DOT__div_quotient = 0xffffffffU;
                    vlSelfRef.instruction_tb__DOT__ex__DOT__div_remainder 
                        = vlSelfRef.instruction_tb__DOT__ex__DOT__operand_1;
                } else {
                    vlSelfRef.instruction_tb__DOT__ex__DOT__div_quotient 
                        = ((IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__quotient_neg)
                            ? ((IData)(1U) + (~ vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__quotient_reg))
                            : vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__quotient_reg);
                    vlSelfRef.instruction_tb__DOT__ex__DOT__div_remainder 
                        = ((IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__remainder_neg)
                            ? ((IData)(1U) + (~ (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__remainder_reg)))
                            : (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__remainder_reg));
                }
                __Vdly__instruction_tb__DOT__ex__DOT__u_divider__DOT__state = 4U;
            } else if ((0U == vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__divisor_abs)) {
                __Vdly__instruction_tb__DOT__ex__DOT__u_divider__DOT__quotient_reg = 0xffffffffU;
                vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__remainder_reg 
                    = (QData)((IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__dividend_abs));
                __Vdly__instruction_tb__DOT__ex__DOT__u_divider__DOT__state = 3U;
            } else {
                __Vdly__instruction_tb__DOT__ex__DOT__u_divider__DOT__quotient_reg 
                    = ((vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__quotient_reg 
                        << 1U) | (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__rem_ge_div_w));
                __Vdly__instruction_tb__DOT__ex__DOT__u_divider__DOT__count 
                    = (0x0000003fU & ((IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__count) 
                                      - (IData)(1U)));
                vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__dividend_abs 
                    = (vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__dividend_abs 
                       << 1U);
                vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__remainder_reg 
                    = (0x00000001ffffffffULL & ((IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__rem_ge_div_w)
                                                 ? 
                                                (vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__rem_shift_w 
                                                 - (QData)((IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__divisor_abs)))
                                                 : vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__rem_shift_w));
                if ((1U == (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__count))) {
                    __Vdly__instruction_tb__DOT__ex__DOT__u_divider__DOT__state = 3U;
                }
            }
        } else if ((1U & (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__state))) {
            vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__dividend_abs 
                = ((IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__dividend_is_neg)
                    ? ((IData)(1U) + (~ vlSelfRef.instruction_tb__DOT__ex__DOT__operand_1))
                    : vlSelfRef.instruction_tb__DOT__ex__DOT__operand_1);
            vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__divisor_abs 
                = (((IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__div_signed) 
                    & (vlSelfRef.instruction_tb__DOT__ex__DOT__operand_2 
                       >> 0x0000001fU)) ? ((IData)(1U) 
                                           + (~ vlSelfRef.instruction_tb__DOT__ex__DOT__operand_2))
                    : vlSelfRef.instruction_tb__DOT__ex__DOT__operand_2);
            __Vdly__instruction_tb__DOT__ex__DOT__u_divider__DOT__quotient_reg = 0U;
            vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__remainder_reg = 0ULL;
            __Vdly__instruction_tb__DOT__ex__DOT__u_divider__DOT__count = 0x20U;
            vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__quotient_neg 
                = ((IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__div_signed) 
                   & (vlSelfRef.__VdfgRegularize_h6e95ff9d_0_17 
                      >> 0x0000001fU));
            vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__remainder_neg 
                = vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__dividend_is_neg;
            vlSelfRef.instruction_tb__DOT__ex__DOT__div_quotient = 0U;
            vlSelfRef.instruction_tb__DOT__ex__DOT__div_remainder = 0U;
            __Vdly__instruction_tb__DOT__ex__DOT__u_divider__DOT__state = 2U;
        } else if (vlSelfRef.instruction_tb__DOT__ex__DOT__div_start) {
            __Vdly__instruction_tb__DOT__ex__DOT__u_divider__DOT__state = 1U;
        }
        vlSelfRef.instruction_tb__DOT__ex__DOT__mul_done = 0U;
        if ((4U & (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__state))) {
            if ((1U & (~ ((IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__state) 
                          >> 1U)))) {
                vlSelfRef.instruction_tb__DOT__ex__DOT__mul_out 
                    = ((1U & (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__state))
                        ? ((0U == (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__alucon_q))
                            ? (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__mul_product_q)
                            : (IData)((vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__mul_product_q 
                                       >> 0x20U))) : 
                       (((- (IData)((1U & (vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_sum 
                                           >> 0x11U)))) 
                         << 0x00000012U) | vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_sum));
                vlSelfRef.instruction_tb__DOT__ex__DOT__mul_done = 1U;
            }
            __Vdly__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__state = 0U;
        } else if ((2U & (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__state))) {
            if ((1U & (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__state))) {
                vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_pair0 
                    = (0x0001ffffU & (((0x00010000U 
                                        & ((vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product[0U] 
                                            >> 0x0fU) 
                                           << 0x00000010U)) 
                                       | vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product[0U]) 
                                      + ((0x00010000U 
                                          & ((vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product[1U] 
                                              >> 0x0fU) 
                                             << 0x00000010U)) 
                                         | vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product[1U])));
                vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_pair1 
                    = (0x0001ffffU & (((0x00010000U 
                                        & ((vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product[2U] 
                                            >> 0x0fU) 
                                           << 0x00000010U)) 
                                       | vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product[2U]) 
                                      + ((0x00010000U 
                                          & ((vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product[3U] 
                                              >> 0x0fU) 
                                             << 0x00000010U)) 
                                         | vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product[3U])));
                __Vdly__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__state = 4U;
            } else {
                vlSelfRef.instruction_tb__DOT__ex__DOT__mul_out 
                    = (vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__dot_hi 
                       + vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__dot_lo);
                vlSelfRef.instruction_tb__DOT__ex__DOT__mul_done = 1U;
                __Vdly__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__state = 0U;
            }
        } else if ((1U & (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__state))) {
            if (vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__dotsp_b_q) {
                __VdlyVal__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v0 
                    = (0x0000ffffU & VL_MULS_III(16, 
                                                 (0x0000ffffU 
                                                  & VL_EXTENDS_II(16,8, vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_a[0U])), 
                                                 (0x0000ffffU 
                                                  & VL_EXTENDS_II(16,8, vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_b[0U]))));
                __VdlySet__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v0 = 1U;
                __Vdly__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__state = 3U;
                __VdlyVal__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v1 
                    = (0x0000ffffU & VL_MULS_III(16, 
                                                 (0x0000ffffU 
                                                  & VL_EXTENDS_II(16,8, vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_a[1U])), 
                                                 (0x0000ffffU 
                                                  & VL_EXTENDS_II(16,8, vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_b[1U]))));
                __VdlySet__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v1 = 1U;
                __VdlyVal__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v2 
                    = (0x0000ffffU & VL_MULS_III(16, 
                                                 (0x0000ffffU 
                                                  & VL_EXTENDS_II(16,8, vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_a[2U])), 
                                                 (0x0000ffffU 
                                                  & VL_EXTENDS_II(16,8, vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_b[2U]))));
                __VdlyVal__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v3 
                    = (0x0000ffffU & VL_MULS_III(16, 
                                                 (0x0000ffffU 
                                                  & VL_EXTENDS_II(16,8, vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_a[3U])), 
                                                 (0x0000ffffU 
                                                  & VL_EXTENDS_II(16,8, vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_b[3U]))));
            } else if (vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__dotup_h_q) {
                vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__dot_lo 
                    = ((0x0000ffffU & (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__data_1_q)) 
                       * (0x0000ffffU & (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__data_2_q)));
                vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__dot_hi 
                    = ((0x0000ffffU & (IData)((vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__data_1_q 
                                               >> 0x00000010U))) 
                       * (0x0000ffffU & (IData)((vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__data_2_q 
                                                 >> 0x00000010U))));
                __Vdly__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__state = 2U;
            } else {
                VL_EXTENDS_WQ(66,33, __Vtemp_3, vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__data_1_q);
                __Vtemp_4[0U] = __Vtemp_3[0U];
                __Vtemp_4[1U] = __Vtemp_3[1U];
                __Vtemp_4[2U] = (3U & __Vtemp_3[2U]);
                VL_EXTENDS_WQ(66,33, __Vtemp_6, vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__data_2_q);
                __Vtemp_7[0U] = __Vtemp_6[0U];
                __Vtemp_7[1U] = __Vtemp_6[1U];
                __Vtemp_7[2U] = (3U & __Vtemp_6[2U]);
                VL_MULS_WWW(66, __Vtemp_8, __Vtemp_4, __Vtemp_7);
                vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__mul_product_q 
                    = (((QData)((IData)(__Vtemp_8[1U])) 
                        << 0x00000020U) | (QData)((IData)(__Vtemp_8[0U])));
                __Vdly__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__state = 5U;
            }
        } else if (vlSelfRef.instruction_tb__DOT__ex__DOT__mul_start) {
            vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__data_1_q 
                = (((QData)((IData)((((1U == (3U & (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w))) 
                                      | (2U == (3U 
                                                & (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w)))) 
                                     & (vlSelfRef.instruction_tb__DOT__ex__DOT__operand_1 
                                        >> 0x1fU)))) 
                    << 0x00000020U) | (QData)((IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__operand_1)));
            vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__data_2_q 
                = (((QData)((IData)(((1U == (3U & (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w))) 
                                     & (vlSelfRef.instruction_tb__DOT__ex__DOT__operand_2 
                                        >> 0x1fU)))) 
                    << 0x00000020U) | (QData)((IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__operand_2)));
            vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__alucon_q 
                = (3U & (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w));
            vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__dotup_h_q 
                = (8U == (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w));
            vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__dotsp_b_q 
                = (9U == (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w));
            __Vdly__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__state = 1U;
        }
    } else {
        __Vdly__instruction_tb__DOT__ex__DOT__state = 0U;
        vlSelfRef.instruction_tb__DOT__ex__DOT__multi_result = 0U;
        vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__dividend_abs = 0U;
        __Vdly__instruction_tb__DOT__ex__DOT__u_divider__DOT__state = 0U;
        vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__divisor_abs = 0U;
        __Vdly__instruction_tb__DOT__ex__DOT__u_divider__DOT__quotient_reg = 0U;
        vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__remainder_reg = 0ULL;
        __Vdly__instruction_tb__DOT__ex__DOT__u_divider__DOT__count = 0U;
        vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__quotient_neg = 0U;
        vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__remainder_neg = 0U;
        vlSelfRef.instruction_tb__DOT__ex__DOT__div_quotient = 0U;
        vlSelfRef.instruction_tb__DOT__ex__DOT__div_remainder = 0U;
        __Vdly__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__state = 0U;
        vlSelfRef.instruction_tb__DOT__ex__DOT__mul_done = 0U;
        vlSelfRef.instruction_tb__DOT__ex__DOT__mul_out = 0U;
        vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__data_1_q = 0ULL;
        vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__data_2_q = 0ULL;
        vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__alucon_q = 0U;
        vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__dotup_h_q = 0U;
        vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__dotsp_b_q = 0U;
        vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__mul_product_q = 0ULL;
        vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__dot_lo = 0U;
        vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__dot_hi = 0U;
        __VdlySet__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v4 = 1U;
        vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_pair0 = 0U;
        vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_pair1 = 0U;
        __VdlySet__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v5 = 1U;
    }
    vlSelfRef.instruction_tb__DOT__ex__DOT__state = __Vdly__instruction_tb__DOT__ex__DOT__state;
    vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__state 
        = __Vdly__instruction_tb__DOT__ex__DOT__u_divider__DOT__state;
    vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__quotient_reg 
        = __Vdly__instruction_tb__DOT__ex__DOT__u_divider__DOT__quotient_reg;
    vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__count 
        = __Vdly__instruction_tb__DOT__ex__DOT__u_divider__DOT__count;
    vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__state 
        = __Vdly__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__state;
    if (__VdlySet__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v0) {
        vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product[0U] 
            = __VdlyVal__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v0;
    }
    if (__VdlySet__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v1) {
        vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product[1U] 
            = __VdlyVal__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v1;
        vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product[2U] 
            = __VdlyVal__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v2;
        vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product[3U] 
            = __VdlyVal__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v3;
    }
    if (__VdlySet__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v4) {
        vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product[0U] = 0U;
    }
    if (__VdlySet__instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product__v5) {
        vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product[1U] = 0U;
        vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product[2U] = 0U;
        vlSelfRef.instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product[3U] = 0U;
    }
    vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__rem_shift_w 
        = (((QData)((IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__remainder_reg)) 
            << 1U) | (QData)((IData)((vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__dividend_abs 
                                      >> 0x0000001fU))));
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
    vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__rem_ge_div_w 
        = (vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__rem_shift_w 
           >= (QData)((IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__divisor_abs)));
}

void Vinstruction_tb___024root___nba_comb__TOP__0(Vinstruction_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vinstruction_tb___024root___nba_comb__TOP__0\n"); );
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
    instruction_tb__DOT__decoder__DOT__accel = ((IData)(instruction_tb__DOT__decoder__DOT__rol16) 
                                                | ((IData)(instruction_tb__DOT__decoder__DOT__add16) 
                                                   | ((IData)(instruction_tb__DOT__decoder__DOT__chain16) 
                                                      | ((0x48005033U 
                                                          == 
                                                          (0xfe00707fU 
                                                           & vlSelfRef.instruction_tb__DOT__ir)) 
                                                         | (IData)(instruction_tb__DOT__decoder__DOT__lut4)))));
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
    __VdfgRegularize_h6e95ff9d_0_11 = ((IData)(instruction_tb__DOT__decoder__DOT__accel) 
                                       | (IData)(instruction_tb__DOT__decoder__DOT__is_pulp));
    vlSelfRef.instruction_tb__DOT__ex__DOT__div_signed 
        = ((0x1cU == (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w)) 
           | (0x1eU == (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w)));
    vlSelfRef.instruction_tb__DOT__ex__DOT__is_mul_op 
        = ((8U == (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w)) 
           | ((6U == (7U & ((IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w) 
                            >> 2U))) | (9U == (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w))));
    instruction_tb__DOT__decoder__DOT__is_R_type_w 
        = ((0x33U == (0x0000007fU & vlSelfRef.instruction_tb__DOT__ir)) 
           | (IData)(__VdfgRegularize_h6e95ff9d_0_11));
    vlSelfRef.instruction_tb__DOT__ex__DOT__u_divider__DOT__dividend_is_neg 
        = ((IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__div_signed) 
           & (vlSelfRef.instruction_tb__DOT__ex__DOT__operand_1 
              >> 0x0000001fU));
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
}

void Vinstruction_tb___024root___nba_comb__TOP__1(Vinstruction_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vinstruction_tb___024root___nba_comb__TOP__1\n"); );
    Vinstruction_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.instruction_tb__DOT__ex__DOT__div_start 
        = (IData)(((0x1cU == (0x1cU & (IData)(vlSelfRef.instruction_tb__DOT__decoder__DOT__alucon_w))) 
                   & (0U == (IData)(vlSelfRef.instruction_tb__DOT__ex__DOT__state))));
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

void Vinstruction_tb___024root___timing_ready(Vinstruction_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vinstruction_tb___024root___timing_ready\n"); );
    Vinstruction_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((4ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_h3652f1c5__0.ready("@(negedge instruction_tb.clk)");
    }
}

void Vinstruction_tb___024root___timing_resume(Vinstruction_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vinstruction_tb___024root___timing_resume\n"); );
    Vinstruction_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VtrigSched_h3652f1c5__0.moveToResumeQueue(
                                                          "@(negedge instruction_tb.clk)");
    vlSelfRef.__VtrigSched_h3652f1c5__0.resume("@(negedge instruction_tb.clk)");
    if ((8ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vinstruction_tb___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vinstruction_tb___024root___trigger_orInto__act_vec_vec\n"); );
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
VL_ATTR_COLD void Vinstruction_tb___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

bool Vinstruction_tb___024root___eval_phase__act(Vinstruction_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vinstruction_tb___024root___eval_phase__act\n"); );
    Vinstruction_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VactExecute;
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__act
        vlSelfRef.__VactTriggered[0U] = (QData)((IData)(
                                                        (((vlSelfRef.__VdlySched.awaitingCurrentTime() 
                                                           << 3U) 
                                                          | (((~ (IData)(vlSelfRef.instruction_tb__DOT__clk)) 
                                                              & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__instruction_tb__DOT__clk__0)) 
                                                             << 2U)) 
                                                         | ((((~ (IData)(vlSelfRef.instruction_tb__DOT__rst_n)) 
                                                              & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__instruction_tb__DOT__rst_n__0)) 
                                                             << 1U) 
                                                            | ((IData)(vlSelfRef.instruction_tb__DOT__clk) 
                                                               & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__instruction_tb__DOT__clk__0)))))));
        vlSelfRef.__Vtrigprevexpr___TOP__instruction_tb__DOT__clk__0 
            = vlSelfRef.instruction_tb__DOT__clk;
        vlSelfRef.__Vtrigprevexpr___TOP__instruction_tb__DOT__rst_n__0 
            = vlSelfRef.instruction_tb__DOT__rst_n;
    }
    Vinstruction_tb___024root___timing_ready(vlSelf);
    Vinstruction_tb___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VactTriggered, vlSelfRef.__VactTriggeredAcc);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vinstruction_tb___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vinstruction_tb___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    __VactExecute = Vinstruction_tb___024root___trigger_anySet__act(vlSelfRef.__VactTriggered);
    if (__VactExecute) {
        vlSelfRef.__VactTriggeredAcc.fill(0ULL);
        Vinstruction_tb___024root___timing_resume(vlSelf);
        {
            // Inlined CFunc: _eval_act
            if ((0x000000000000000cULL & vlSelfRef.__VactTriggered[0U])) {
                Vinstruction_tb___024root___act_comb__TOP__0(vlSelf);
            }
        }
    }
    return (__VactExecute);
}

bool Vinstruction_tb___024root___eval_phase__inact(Vinstruction_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vinstruction_tb___024root___eval_phase__inact\n"); );
    Vinstruction_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VinactExecute;
    // Body
    __VinactExecute = vlSelfRef.__VdlySched.awaitingZeroDelay();
    if (__VinactExecute) {
        VL_FATAL_MT("/home/haruhiko/Program/PSC_FPGA/hardware/rtl/soc/cpu_v1/instruction_tb.sv", 2, "", "ZERODLY: Design Verilated with '--no-sched-zero-delay', but #0 delay executed at runtime");
    }
    return (__VinactExecute);
}

void Vinstruction_tb___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vinstruction_tb___024root___trigger_clear__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((IData)(1U) + n);
    } while ((1U > n));
}

bool Vinstruction_tb___024root___eval_phase__nba(Vinstruction_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vinstruction_tb___024root___eval_phase__nba\n"); );
    Vinstruction_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vinstruction_tb___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        {
            // Inlined CFunc: _eval_nba
            if ((3ULL & vlSelfRef.__VnbaTriggered[0U])) {
                Vinstruction_tb___024root___nba_sequent__TOP__0(vlSelf);
            }
            if ((0x000000000000000cULL & vlSelfRef.__VnbaTriggered[0U])) {
                Vinstruction_tb___024root___nba_comb__TOP__0(vlSelf);
            }
            if ((0x000000000000000fULL & vlSelfRef.__VnbaTriggered[0U])) {
                Vinstruction_tb___024root___nba_comb__TOP__1(vlSelf);
            }
        }
        Vinstruction_tb___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

void Vinstruction_tb___024root___eval(Vinstruction_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vinstruction_tb___024root___eval\n"); );
    Vinstruction_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __VnbaIterCount;
    // Body
    __VnbaIterCount = 0U;
    do {
        if (VL_UNLIKELY(((0x00002710U < __VnbaIterCount)))) {
#ifdef VL_DEBUG
            Vinstruction_tb___024root___dump_triggers__act(vlSelfRef.__VnbaTriggered, "nba"s);
#endif
            VL_FATAL_MT("/home/haruhiko/Program/PSC_FPGA/hardware/rtl/soc/cpu_v1/instruction_tb.sv", 2, "", "DIDNOTCONVERGE: NBA region did not converge after '--converge-limit' of 10000 tries");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        vlSelfRef.__VinactIterCount = 0U;
        do {
            if (VL_UNLIKELY(((0x00002710U < vlSelfRef.__VinactIterCount)))) {
                VL_FATAL_MT("/home/haruhiko/Program/PSC_FPGA/hardware/rtl/soc/cpu_v1/instruction_tb.sv", 2, "", "DIDNOTCONVERGE: Inactive region did not converge after '--converge-limit' of 10000 tries");
            }
            vlSelfRef.__VinactIterCount = ((IData)(1U) 
                                           + vlSelfRef.__VinactIterCount);
            vlSelfRef.__VactIterCount = 0U;
            do {
                if (VL_UNLIKELY(((0x00002710U < vlSelfRef.__VactIterCount)))) {
#ifdef VL_DEBUG
                    Vinstruction_tb___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
#endif
                    VL_FATAL_MT("/home/haruhiko/Program/PSC_FPGA/hardware/rtl/soc/cpu_v1/instruction_tb.sv", 2, "", "DIDNOTCONVERGE: Active region did not converge after '--converge-limit' of 10000 tries");
                }
                vlSelfRef.__VactIterCount = ((IData)(1U) 
                                             + vlSelfRef.__VactIterCount);
                vlSelfRef.__VactPhaseResult = Vinstruction_tb___024root___eval_phase__act(vlSelf);
            } while (vlSelfRef.__VactPhaseResult);
            vlSelfRef.__VinactPhaseResult = Vinstruction_tb___024root___eval_phase__inact(vlSelf);
        } while (vlSelfRef.__VinactPhaseResult);
        vlSelfRef.__VnbaPhaseResult = Vinstruction_tb___024root___eval_phase__nba(vlSelf);
    } while (vlSelfRef.__VnbaPhaseResult);
}

void Vinstruction_tb___024root____VbeforeTrig_h3652f1c5__0(Vinstruction_tb___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vinstruction_tb___024root____VbeforeTrig_h3652f1c5__0\n"); );
    Vinstruction_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)((((~ (IData)(vlSelfRef.instruction_tb__DOT__clk)) 
                                   & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__instruction_tb__DOT__clk__0)) 
                                  << 2U)));
    vlSelfRef.__Vtrigprevexpr___TOP__instruction_tb__DOT__clk__0 
        = vlSelfRef.instruction_tb__DOT__clk;
    if ((4ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h3652f1c5__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h3652f1c5__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h3652f1c5__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h3652f1c5__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

#ifdef VL_DEBUG
void Vinstruction_tb___024root___eval_debug_assertions(Vinstruction_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vinstruction_tb___024root___eval_debug_assertions\n"); );
    Vinstruction_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
