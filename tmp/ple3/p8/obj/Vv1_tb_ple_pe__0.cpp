// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vv1_tb.h for the primary calling header

#include "Vv1_tb__pch.h"

void Vv1_tb_ple_pe___nba_sequent__TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__0(Vv1_tb_ple_pe* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+            Vv1_tb_ple_pe___nba_sequent__TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu__0\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*5:0*/ op;
    op = 0;
    IData/*31:0*/ a;
    a = 0;
    IData/*31:0*/ b;
    b = 0;
    CData/*7:0*/ __PVT__byte_lane;
    __PVT__byte_lane = 0;
    SData/*15:0*/ __PVT__half_lane;
    __PVT__half_lane = 0;
    IData/*31:0*/ __PVT__mask;
    __PVT__mask = 0;
    // Body
    if ((0x27U == (0x0000003fU & (IData)((vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                          >> 0x0000003aU))))) {
        op = (0x0000003fU & (IData)((vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                     >> 0x00000029U)));
        a = vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__feed;
        b = ((0U == vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__cursor)
              ? (vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__inputs[0U] 
                 << 0x00000010U) : vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__previous);
    } else if ((0x28U == (0x0000003fU & (IData)((vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                 >> 0x0000003aU))))) {
        op = (0x0000003fU & (vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__half_insn 
                             >> 0x00000017U));
        a = ((0x30U <= (0x0000003fU & (vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__half_insn 
                                       >> 6U))) ? vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__inputs
             [(0x0000000fU & (vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__half_insn 
                              >> 6U))] : (vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__temps
                                          [(0x0000003fU 
                                            & (vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__half_insn 
                                               >> 6U))] 
                                          & (- (IData)(
                                                       (0x2fU 
                                                        >= 
                                                        (0x0000003fU 
                                                         & (vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__half_insn 
                                                            >> 6U)))))));
        b = ((0x30U <= (0x0000003fU & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__half_insn))
              ? vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__inputs
             [(0x0000000fU & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__half_insn)]
              : (vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__temps
                 [(0x0000003fU & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__half_insn)] 
                 & (- (IData)((0x2fU >= (0x0000003fU 
                                         & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__half_insn))))));
    } else {
        op = (0x0000003fU & (IData)((vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                     >> 0x0000003aU)));
        a = vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__a;
        b = vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__b;
    }
    __PVT__mask = VL_SHIFTR_III(32,32,32, 0xffffffffU, 
                                ((IData)(0x0000001fU) 
                                 - (0x0000001fU & (vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c 
                                                   >> 5U))));
    __PVT__byte_lane = 0U;
    __PVT__half_lane = 0U;
    vlSelfRef.y = 0U;
    if (((((((((0U == (IData)(op)) | (1U == (IData)(op))) 
              | (2U == (IData)(op))) | (3U == (IData)(op))) 
            | (4U == (IData)(op))) | (5U == (IData)(op))) 
          | (6U == (IData)(op))) | (7U == (IData)(op)))) {
        vlSelfRef.y = ((0U == (IData)(op)) ? a : ((1U 
                                                   == (IData)(op))
                                                   ? 
                                                  (a 
                                                   & b)
                                                   : 
                                                  ((2U 
                                                    == (IData)(op))
                                                    ? 
                                                   (a 
                                                    | b)
                                                    : 
                                                   ((3U 
                                                     == (IData)(op))
                                                     ? 
                                                    (a 
                                                     ^ b)
                                                     : 
                                                    ((4U 
                                                      == (IData)(op))
                                                      ? 
                                                     (~ a)
                                                      : 
                                                     ((5U 
                                                       == (IData)(op))
                                                       ? 
                                                      (a 
                                                       & (~ b))
                                                       : 
                                                      ((6U 
                                                        == (IData)(op))
                                                        ? 
                                                       (a 
                                                        | (~ b))
                                                        : 
                                                       (~ 
                                                        (a 
                                                         ^ b)))))))));
    } else if (((((((((8U == (IData)(op)) | (9U == (IData)(op))) 
                     | (0x0aU == (IData)(op))) | (0x0bU 
                                                  == (IData)(op))) 
                   | (0x0cU == (IData)(op))) | (0x0dU 
                                                == (IData)(op))) 
                 | (0x0eU == (IData)(op))) | (0x0fU 
                                              == (IData)(op)))) {
        vlSelfRef.y = ((8U == (IData)(op)) ? (a + b)
                        : ((9U == (IData)(op)) ? (a 
                                                  - b)
                            : ((0x0aU == (IData)(op))
                                ? VL_SHIFTL_III(32,32,32, a, b)
                                : ((0x0bU == (IData)(op))
                                    ? VL_SHIFTR_III(32,32,32, a, b)
                                    : ((0x0cU == (IData)(op))
                                        ? VL_SHIFTRS_III(32,32,32, a, b)
                                        : ((0x0dU == (IData)(op))
                                            ? ((a << 
                                                (0x0000001fU 
                                                 & b)) 
                                               | VL_SHIFTR_III(32,32,32, a, 
                                                               (0x0000001fU 
                                                                & ((IData)(0x00000020U) 
                                                                   - 
                                                                   (0x0000001fU 
                                                                    & b)))))
                                            : ((0x0eU 
                                                == (IData)(op))
                                                ? (
                                                   (a 
                                                    >> 
                                                    (0x0000001fU 
                                                     & b)) 
                                                   | VL_SHIFTL_III(32,32,32, a, 
                                                                   (0x0000001fU 
                                                                    & ((IData)(0x00000020U) 
                                                                       - 
                                                                       (0x0000001fU 
                                                                        & b)))))
                                                : (a 
                                                   == b))))))));
    } else if (((((((((0x10U == (IData)(op)) | (0x11U 
                                                == (IData)(op))) 
                     | (0x12U == (IData)(op))) | (0x13U 
                                                  == (IData)(op))) 
                   | (0x14U == (IData)(op))) | (0x15U 
                                                == (IData)(op))) 
                 | (0x16U == (IData)(op))) | (0x17U 
                                              == (IData)(op)))) {
        vlSelfRef.y = ((0x10U == (IData)(op)) ? (a 
                                                 != b)
                        : ((0x11U == (IData)(op)) ? 
                           VL_LTS_III(32, a, b) : (
                                                   (0x12U 
                                                    == (IData)(op))
                                                    ? 
                                                   (a 
                                                    < b)
                                                    : 
                                                   ((0x13U 
                                                     == (IData)(op))
                                                     ? 
                                                    ((0U 
                                                      != vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)
                                                      ? b
                                                      : a)
                                                     : 
                                                    ((0x14U 
                                                      == (IData)(op))
                                                      ? 
                                                     ((a 
                                                       & (~ vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)) 
                                                      | (b 
                                                         & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c))
                                                      : 
                                                     ((0x15U 
                                                       == (IData)(op))
                                                       ? 
                                                      (1U 
                                                       & (a 
                                                          >> 
                                                          (0x0000000fU 
                                                           & b)))
                                                       : 
                                                      ((0x16U 
                                                        == (IData)(op))
                                                        ? 
                                                       ((a 
                                                         >> 
                                                         (0x0000001fU 
                                                          & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)) 
                                                        & __PVT__mask)
                                                        : 
                                                       ((a 
                                                         & (~ 
                                                            (__PVT__mask 
                                                             << 
                                                             (0x0000001fU 
                                                              & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)))) 
                                                        | ((b 
                                                            & __PVT__mask) 
                                                           << 
                                                           (0x0000001fU 
                                                            & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c))))))))));
    } else if ((((0x18U == (IData)(op)) || (0x19U == (IData)(op))) 
                || (0x1cU == (IData)(op)))) {
        __PVT__byte_lane = (0x000000ffU & a);
        if ((0x18U == (IData)(op))) {
            vlSelfRef.y = ((0xffffff00U & vlSelfRef.y) 
                           | (0x000000ffU & ((IData)(__PVT__byte_lane) 
                                             + b)));
        } else if ((0x19U == (IData)(op))) {
            vlSelfRef.y = ((0xffffff00U & vlSelfRef.y) 
                           | (0x000000ffU & ((IData)(__PVT__byte_lane) 
                                             - b)));
        } else if ((0x1cU == (IData)(op))) {
            vlSelfRef.y = ((0xffffff00U & vlSelfRef.y) 
                           | (0x000000ffU & (((IData)(__PVT__byte_lane) 
                                              << (7U 
                                                  & b)) 
                                             | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                             ((IData)(8U) 
                                                              - 
                                                              (7U 
                                                               & b))))));
        }
        __PVT__byte_lane = (0x000000ffU & (a >> 8U));
        if ((0x18U == (IData)(op))) {
            vlSelfRef.y = ((0xffff00ffU & vlSelfRef.y) 
                           | (0x0000ff00U & (((IData)(__PVT__byte_lane) 
                                              + (b 
                                                 >> 8U)) 
                                             << 8U)));
        } else if ((0x19U == (IData)(op))) {
            vlSelfRef.y = ((0xffff00ffU & vlSelfRef.y) 
                           | (0x0000ff00U & (((IData)(__PVT__byte_lane) 
                                              - (b 
                                                 >> 8U)) 
                                             << 8U)));
        } else if ((0x1cU == (IData)(op))) {
            vlSelfRef.y = ((0xffff00ffU & vlSelfRef.y) 
                           | (0x0000ff00U & ((((IData)(__PVT__byte_lane) 
                                               << (7U 
                                                   & b)) 
                                              | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                              ((IData)(8U) 
                                                               - 
                                                               (7U 
                                                                & b)))) 
                                             << 8U)));
        }
        __PVT__byte_lane = (0x000000ffU & (a >> 0x10U));
        if ((0x18U == (IData)(op))) {
            vlSelfRef.y = ((0xff00ffffU & vlSelfRef.y) 
                           | (0x00ff0000U & (((IData)(__PVT__byte_lane) 
                                              + (b 
                                                 >> 0x10U)) 
                                             << 0x00000010U)));
        } else if ((0x19U == (IData)(op))) {
            vlSelfRef.y = ((0xff00ffffU & vlSelfRef.y) 
                           | (0x00ff0000U & (((IData)(__PVT__byte_lane) 
                                              - (b 
                                                 >> 0x10U)) 
                                             << 0x00000010U)));
        } else if ((0x1cU == (IData)(op))) {
            vlSelfRef.y = ((0xff00ffffU & vlSelfRef.y) 
                           | (0x00ff0000U & ((((IData)(__PVT__byte_lane) 
                                               << (7U 
                                                   & b)) 
                                              | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                              ((IData)(8U) 
                                                               - 
                                                               (7U 
                                                                & b)))) 
                                             << 0x00000010U)));
        }
        __PVT__byte_lane = (a >> 0x18U);
        if ((0x18U == (IData)(op))) {
            vlSelfRef.y = ((0x00ffffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__byte_lane) 
                               + (b >> 0x18U)) << 0x00000018U));
        } else if ((0x19U == (IData)(op))) {
            vlSelfRef.y = ((0x00ffffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__byte_lane) 
                               - (b >> 0x18U)) << 0x00000018U));
        } else if ((0x1cU == (IData)(op))) {
            vlSelfRef.y = ((0x00ffffffU & vlSelfRef.y) 
                           | ((((IData)(__PVT__byte_lane) 
                                << (7U & b)) | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                             ((IData)(8U) 
                                                              - 
                                                              (7U 
                                                               & b)))) 
                              << 0x00000018U));
        }
    } else if ((((0x1aU == (IData)(op)) || (0x1bU == (IData)(op))) 
                || (0x1dU == (IData)(op)))) {
        __PVT__half_lane = (0x0000ffffU & a);
        if ((0x1aU == (IData)(op))) {
            vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                           | (0x0000ffffU & ((IData)(__PVT__half_lane) 
                                             + b)));
        } else if ((0x1bU == (IData)(op))) {
            vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                           | (0x0000ffffU & ((IData)(__PVT__half_lane) 
                                             - b)));
        } else if ((0x1dU == (IData)(op))) {
            vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                           | (0x0000ffffU & (((IData)(__PVT__half_lane) 
                                              << (0x0000000fU 
                                                  & b)) 
                                             | VL_SHIFTR_III(16,16,32, (IData)(__PVT__half_lane), 
                                                             ((IData)(0x00000010U) 
                                                              - 
                                                              (0x0000000fU 
                                                               & b))))));
        }
        __PVT__half_lane = (a >> 0x10U);
        if ((0x1aU == (IData)(op))) {
            vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__half_lane) 
                               + (b >> 0x10U)) << 0x00000010U));
        } else if ((0x1bU == (IData)(op))) {
            vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__half_lane) 
                               - (b >> 0x10U)) << 0x00000010U));
        } else if ((0x1dU == (IData)(op))) {
            vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                           | ((((IData)(__PVT__half_lane) 
                                << (0x0000000fU & b)) 
                               | VL_SHIFTR_III(16,16,32, (IData)(__PVT__half_lane), 
                                               ((IData)(0x00000010U) 
                                                - (0x0000000fU 
                                                   & b)))) 
                              << 0x00000010U));
        }
    } else if ((0x1eU == (IData)(op))) {
        vlSelfRef.y = ((b << 0x00000010U) | (0x0000ffffU 
                                             & a));
    } else if ((0x1fU == (IData)(op))) {
        vlSelfRef.y = ((1U & b) ? (a >> 0x10U) : (0x0000ffffU 
                                                  & a));
    } else if ((0x20U == (IData)(op))) {
        vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                       | (0x0000ffffU & (((0x0000fffeU 
                                           & (a << 1U)) 
                                          | (1U & (a 
                                                   >> 0x0fU))) 
                                         + (b >> 0x10U))));
        vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                       | ((((0x0000fffeU & (a >> 0x0000000fU)) 
                            | (a >> 0x1fU)) + a) << 0x00000010U));
    } else {
        vlSelfRef.y = ((0x21U == (IData)(op)) ? (1U 
                                                 & VL_REDXOR_32(a))
                        : 0U);
    }
}

void Vv1_tb_ple_pe___nba_sequent__TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__0(Vv1_tb_ple_pe* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+            Vv1_tb_ple_pe___nba_sequent__TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu__0\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ a;
    a = 0;
    IData/*31:0*/ b;
    b = 0;
    CData/*7:0*/ __PVT__byte_lane;
    __PVT__byte_lane = 0;
    SData/*15:0*/ __PVT__half_lane;
    __PVT__half_lane = 0;
    IData/*31:0*/ __PVT__mask;
    __PVT__mask = 0;
    // Body
    if ((0x27U == (0x0000003fU & (IData)((vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                          >> 0x0000003aU))))) {
        vlSelfRef.op = (0x0000003fU & (IData)((vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                               >> 0x00000029U)));
        a = vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__feed;
        b = vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__feed;
    } else {
        vlSelfRef.op = (0x0000003fU & ((0x28U == (0x0000003fU 
                                                  & (IData)(
                                                            (vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                             >> 0x0000003aU))))
                                        ? (IData)((vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                   >> 0x00000017U))
                                        : (IData)((vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                                   >> 0x0000003aU))));
        a = vlSymsp->TOP.__VdfgRegularize_h6e95ff9d_0_5;
        b = vlSymsp->TOP.__VdfgRegularize_h6e95ff9d_0_4;
    }
    __PVT__mask = VL_SHIFTR_III(32,32,32, 0xffffffffU, 
                                ((IData)(0x0000001fU) 
                                 - (0x0000001fU & (vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c 
                                                   >> 5U))));
    __PVT__byte_lane = 0U;
    __PVT__half_lane = 0U;
    vlSelfRef.y = 0U;
    if (((((((((0U == (IData)(vlSelfRef.op)) | (1U 
                                                == (IData)(vlSelfRef.op))) 
              | (2U == (IData)(vlSelfRef.op))) | (3U 
                                                  == (IData)(vlSelfRef.op))) 
            | (4U == (IData)(vlSelfRef.op))) | (5U 
                                                == (IData)(vlSelfRef.op))) 
          | (6U == (IData)(vlSelfRef.op))) | (7U == (IData)(vlSelfRef.op)))) {
        vlSelfRef.y = ((0U == (IData)(vlSelfRef.op))
                        ? a : ((1U == (IData)(vlSelfRef.op))
                                ? (a & b) : ((2U == (IData)(vlSelfRef.op))
                                              ? (a 
                                                 | b)
                                              : ((3U 
                                                  == (IData)(vlSelfRef.op))
                                                  ? 
                                                 (a 
                                                  ^ b)
                                                  : 
                                                 ((4U 
                                                   == (IData)(vlSelfRef.op))
                                                   ? 
                                                  (~ a)
                                                   : 
                                                  ((5U 
                                                    == (IData)(vlSelfRef.op))
                                                    ? 
                                                   (a 
                                                    & (~ b))
                                                    : 
                                                   ((6U 
                                                     == (IData)(vlSelfRef.op))
                                                     ? 
                                                    (a 
                                                     | (~ b))
                                                     : 
                                                    (~ 
                                                     (a 
                                                      ^ b)))))))));
    } else if (((((((((8U == (IData)(vlSelfRef.op)) 
                      | (9U == (IData)(vlSelfRef.op))) 
                     | (0x0aU == (IData)(vlSelfRef.op))) 
                    | (0x0bU == (IData)(vlSelfRef.op))) 
                   | (0x0cU == (IData)(vlSelfRef.op))) 
                  | (0x0dU == (IData)(vlSelfRef.op))) 
                 | (0x0eU == (IData)(vlSelfRef.op))) 
                | (0x0fU == (IData)(vlSelfRef.op)))) {
        vlSelfRef.y = ((8U == (IData)(vlSelfRef.op))
                        ? (a + b) : ((9U == (IData)(vlSelfRef.op))
                                      ? (a - b) : (
                                                   (0x0aU 
                                                    == (IData)(vlSelfRef.op))
                                                    ? 
                                                   VL_SHIFTL_III(32,32,32, a, b)
                                                    : 
                                                   ((0x0bU 
                                                     == (IData)(vlSelfRef.op))
                                                     ? 
                                                    VL_SHIFTR_III(32,32,32, a, b)
                                                     : 
                                                    ((0x0cU 
                                                      == (IData)(vlSelfRef.op))
                                                      ? 
                                                     VL_SHIFTRS_III(32,32,32, a, b)
                                                      : 
                                                     ((0x0dU 
                                                       == (IData)(vlSelfRef.op))
                                                       ? 
                                                      ((a 
                                                        << 
                                                        (0x0000001fU 
                                                         & b)) 
                                                       | VL_SHIFTR_III(32,32,32, a, 
                                                                       (0x0000001fU 
                                                                        & ((IData)(0x00000020U) 
                                                                           - 
                                                                           (0x0000001fU 
                                                                            & b)))))
                                                       : 
                                                      ((0x0eU 
                                                        == (IData)(vlSelfRef.op))
                                                        ? 
                                                       ((a 
                                                         >> 
                                                         (0x0000001fU 
                                                          & b)) 
                                                        | VL_SHIFTL_III(32,32,32, a, 
                                                                        (0x0000001fU 
                                                                         & ((IData)(0x00000020U) 
                                                                            - 
                                                                            (0x0000001fU 
                                                                             & b)))))
                                                        : 
                                                       (a 
                                                        == b))))))));
    } else if (((((((((0x10U == (IData)(vlSelfRef.op)) 
                      | (0x11U == (IData)(vlSelfRef.op))) 
                     | (0x12U == (IData)(vlSelfRef.op))) 
                    | (0x13U == (IData)(vlSelfRef.op))) 
                   | (0x14U == (IData)(vlSelfRef.op))) 
                  | (0x15U == (IData)(vlSelfRef.op))) 
                 | (0x16U == (IData)(vlSelfRef.op))) 
                | (0x17U == (IData)(vlSelfRef.op)))) {
        vlSelfRef.y = ((0x10U == (IData)(vlSelfRef.op))
                        ? (a != b) : ((0x11U == (IData)(vlSelfRef.op))
                                       ? VL_LTS_III(32, a, b)
                                       : ((0x12U == (IData)(vlSelfRef.op))
                                           ? (a < b)
                                           : ((0x13U 
                                               == (IData)(vlSelfRef.op))
                                               ? ((0U 
                                                   != vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)
                                                   ? b
                                                   : a)
                                               : ((0x14U 
                                                   == (IData)(vlSelfRef.op))
                                                   ? 
                                                  ((a 
                                                    & (~ vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)) 
                                                   | (b 
                                                      & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c))
                                                   : 
                                                  ((0x15U 
                                                    == (IData)(vlSelfRef.op))
                                                    ? 
                                                   (1U 
                                                    & (a 
                                                       >> 
                                                       (0x0000000fU 
                                                        & b)))
                                                    : 
                                                   ((0x16U 
                                                     == (IData)(vlSelfRef.op))
                                                     ? 
                                                    ((a 
                                                      >> 
                                                      (0x0000001fU 
                                                       & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)) 
                                                     & __PVT__mask)
                                                     : 
                                                    ((a 
                                                      & (~ 
                                                         (__PVT__mask 
                                                          << 
                                                          (0x0000001fU 
                                                           & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)))) 
                                                     | ((b 
                                                         & __PVT__mask) 
                                                        << 
                                                        (0x0000001fU 
                                                         & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c))))))))));
    } else if ((((0x18U == (IData)(vlSelfRef.op)) || 
                 (0x19U == (IData)(vlSelfRef.op))) 
                || (0x1cU == (IData)(vlSelfRef.op)))) {
        __PVT__byte_lane = (0x000000ffU & a);
        if ((0x18U == (IData)(vlSelfRef.op))) {
            vlSelfRef.y = ((0xffffff00U & vlSelfRef.y) 
                           | (0x000000ffU & ((IData)(__PVT__byte_lane) 
                                             + b)));
        } else if ((0x19U == (IData)(vlSelfRef.op))) {
            vlSelfRef.y = ((0xffffff00U & vlSelfRef.y) 
                           | (0x000000ffU & ((IData)(__PVT__byte_lane) 
                                             - b)));
        } else if ((0x1cU == (IData)(vlSelfRef.op))) {
            vlSelfRef.y = ((0xffffff00U & vlSelfRef.y) 
                           | (0x000000ffU & (((IData)(__PVT__byte_lane) 
                                              << (7U 
                                                  & b)) 
                                             | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                             ((IData)(8U) 
                                                              - 
                                                              (7U 
                                                               & b))))));
        }
        __PVT__byte_lane = (0x000000ffU & (a >> 8U));
        if ((0x18U == (IData)(vlSelfRef.op))) {
            vlSelfRef.y = ((0xffff00ffU & vlSelfRef.y) 
                           | (0x0000ff00U & (((IData)(__PVT__byte_lane) 
                                              + (b 
                                                 >> 8U)) 
                                             << 8U)));
        } else if ((0x19U == (IData)(vlSelfRef.op))) {
            vlSelfRef.y = ((0xffff00ffU & vlSelfRef.y) 
                           | (0x0000ff00U & (((IData)(__PVT__byte_lane) 
                                              - (b 
                                                 >> 8U)) 
                                             << 8U)));
        } else if ((0x1cU == (IData)(vlSelfRef.op))) {
            vlSelfRef.y = ((0xffff00ffU & vlSelfRef.y) 
                           | (0x0000ff00U & ((((IData)(__PVT__byte_lane) 
                                               << (7U 
                                                   & b)) 
                                              | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                              ((IData)(8U) 
                                                               - 
                                                               (7U 
                                                                & b)))) 
                                             << 8U)));
        }
        __PVT__byte_lane = (0x000000ffU & (a >> 0x10U));
        if ((0x18U == (IData)(vlSelfRef.op))) {
            vlSelfRef.y = ((0xff00ffffU & vlSelfRef.y) 
                           | (0x00ff0000U & (((IData)(__PVT__byte_lane) 
                                              + (b 
                                                 >> 0x10U)) 
                                             << 0x00000010U)));
        } else if ((0x19U == (IData)(vlSelfRef.op))) {
            vlSelfRef.y = ((0xff00ffffU & vlSelfRef.y) 
                           | (0x00ff0000U & (((IData)(__PVT__byte_lane) 
                                              - (b 
                                                 >> 0x10U)) 
                                             << 0x00000010U)));
        } else if ((0x1cU == (IData)(vlSelfRef.op))) {
            vlSelfRef.y = ((0xff00ffffU & vlSelfRef.y) 
                           | (0x00ff0000U & ((((IData)(__PVT__byte_lane) 
                                               << (7U 
                                                   & b)) 
                                              | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                              ((IData)(8U) 
                                                               - 
                                                               (7U 
                                                                & b)))) 
                                             << 0x00000010U)));
        }
        __PVT__byte_lane = (a >> 0x18U);
        if ((0x18U == (IData)(vlSelfRef.op))) {
            vlSelfRef.y = ((0x00ffffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__byte_lane) 
                               + (b >> 0x18U)) << 0x00000018U));
        } else if ((0x19U == (IData)(vlSelfRef.op))) {
            vlSelfRef.y = ((0x00ffffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__byte_lane) 
                               - (b >> 0x18U)) << 0x00000018U));
        } else if ((0x1cU == (IData)(vlSelfRef.op))) {
            vlSelfRef.y = ((0x00ffffffU & vlSelfRef.y) 
                           | ((((IData)(__PVT__byte_lane) 
                                << (7U & b)) | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                             ((IData)(8U) 
                                                              - 
                                                              (7U 
                                                               & b)))) 
                              << 0x00000018U));
        }
    } else if ((((0x1aU == (IData)(vlSelfRef.op)) || 
                 (0x1bU == (IData)(vlSelfRef.op))) 
                || (0x1dU == (IData)(vlSelfRef.op)))) {
        __PVT__half_lane = (0x0000ffffU & a);
        if ((0x1aU == (IData)(vlSelfRef.op))) {
            vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                           | (0x0000ffffU & ((IData)(__PVT__half_lane) 
                                             + b)));
        } else if ((0x1bU == (IData)(vlSelfRef.op))) {
            vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                           | (0x0000ffffU & ((IData)(__PVT__half_lane) 
                                             - b)));
        } else if ((0x1dU == (IData)(vlSelfRef.op))) {
            vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                           | (0x0000ffffU & (((IData)(__PVT__half_lane) 
                                              << (0x0000000fU 
                                                  & b)) 
                                             | VL_SHIFTR_III(16,16,32, (IData)(__PVT__half_lane), 
                                                             ((IData)(0x00000010U) 
                                                              - 
                                                              (0x0000000fU 
                                                               & b))))));
        }
        __PVT__half_lane = (a >> 0x10U);
        if ((0x1aU == (IData)(vlSelfRef.op))) {
            vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__half_lane) 
                               + (b >> 0x10U)) << 0x00000010U));
        } else if ((0x1bU == (IData)(vlSelfRef.op))) {
            vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__half_lane) 
                               - (b >> 0x10U)) << 0x00000010U));
        } else if ((0x1dU == (IData)(vlSelfRef.op))) {
            vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                           | ((((IData)(__PVT__half_lane) 
                                << (0x0000000fU & b)) 
                               | VL_SHIFTR_III(16,16,32, (IData)(__PVT__half_lane), 
                                               ((IData)(0x00000010U) 
                                                - (0x0000000fU 
                                                   & b)))) 
                              << 0x00000010U));
        }
    } else if ((0x1eU == (IData)(vlSelfRef.op))) {
        vlSelfRef.y = ((b << 0x00000010U) | (0x0000ffffU 
                                             & a));
    } else if ((0x1fU == (IData)(vlSelfRef.op))) {
        vlSelfRef.y = ((1U & b) ? (a >> 0x10U) : (0x0000ffffU 
                                                  & a));
    } else if ((0x20U == (IData)(vlSelfRef.op))) {
        vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                       | (0x0000ffffU & (((0x0000fffeU 
                                           & (a << 1U)) 
                                          | (1U & (a 
                                                   >> 0x0fU))) 
                                         + (b >> 0x10U))));
        vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                       | ((((0x0000fffeU & (a >> 0x0000000fU)) 
                            | (a >> 0x1fU)) + a) << 0x00000010U));
    } else {
        vlSelfRef.y = ((0x21U == (IData)(vlSelfRef.op))
                        ? (1U & VL_REDXOR_32(a)) : 0U);
    }
}

void Vv1_tb_ple_pe___nba_sequent__TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__0(Vv1_tb_ple_pe* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+            Vv1_tb_ple_pe___nba_sequent__TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu__0\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ a;
    a = 0;
    IData/*31:0*/ b;
    b = 0;
    CData/*7:0*/ __PVT__byte_lane;
    __PVT__byte_lane = 0;
    SData/*15:0*/ __PVT__half_lane;
    __PVT__half_lane = 0;
    IData/*31:0*/ __PVT__mask;
    __PVT__mask = 0;
    // Body
    if ((0x27U == (0x0000003fU & (IData)((vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                          >> 0x0000003aU))))) {
        a = vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__feed;
        b = vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__feed;
    } else {
        a = vlSymsp->TOP.__VdfgRegularize_h6e95ff9d_0_5;
        b = vlSymsp->TOP.__VdfgRegularize_h6e95ff9d_0_4;
    }
    __PVT__mask = VL_SHIFTR_III(32,32,32, 0xffffffffU, 
                                ((IData)(0x0000001fU) 
                                 - (0x0000001fU & (vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c 
                                                   >> 5U))));
    __PVT__byte_lane = 0U;
    __PVT__half_lane = 0U;
    vlSelfRef.y = 0U;
    if (((((((((0U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)) 
               | (1U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
              | (2U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
             | (3U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
            | (4U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
           | (5U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
          | (6U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
         | (7U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)))) {
        vlSelfRef.y = ((0U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                        ? a : ((1U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                ? (a & b) : ((2U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                              ? (a 
                                                 | b)
                                              : ((3U 
                                                  == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                  ? 
                                                 (a 
                                                  ^ b)
                                                  : 
                                                 ((4U 
                                                   == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                   ? 
                                                  (~ a)
                                                   : 
                                                  ((5U 
                                                    == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                    ? 
                                                   (a 
                                                    & (~ b))
                                                    : 
                                                   ((6U 
                                                     == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                     ? 
                                                    (a 
                                                     | (~ b))
                                                     : 
                                                    (~ 
                                                     (a 
                                                      ^ b)))))))));
    } else if (((((((((8U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)) 
                      | (9U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                     | (0x0aU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                    | (0x0bU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                   | (0x0cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                  | (0x0dU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                 | (0x0eU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                | (0x0fU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)))) {
        vlSelfRef.y = ((8U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                        ? (a + b) : ((9U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                      ? (a - b) : (
                                                   (0x0aU 
                                                    == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                    ? 
                                                   VL_SHIFTL_III(32,32,32, a, b)
                                                    : 
                                                   ((0x0bU 
                                                     == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                     ? 
                                                    VL_SHIFTR_III(32,32,32, a, b)
                                                     : 
                                                    ((0x0cU 
                                                      == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                      ? 
                                                     VL_SHIFTRS_III(32,32,32, a, b)
                                                      : 
                                                     ((0x0dU 
                                                       == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                       ? 
                                                      ((a 
                                                        << 
                                                        (0x0000001fU 
                                                         & b)) 
                                                       | VL_SHIFTR_III(32,32,32, a, 
                                                                       (0x0000001fU 
                                                                        & ((IData)(0x00000020U) 
                                                                           - 
                                                                           (0x0000001fU 
                                                                            & b)))))
                                                       : 
                                                      ((0x0eU 
                                                        == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                        ? 
                                                       ((a 
                                                         >> 
                                                         (0x0000001fU 
                                                          & b)) 
                                                        | VL_SHIFTL_III(32,32,32, a, 
                                                                        (0x0000001fU 
                                                                         & ((IData)(0x00000020U) 
                                                                            - 
                                                                            (0x0000001fU 
                                                                             & b)))))
                                                        : 
                                                       (a 
                                                        == b))))))));
    } else if (((((((((0x10U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)) 
                      | (0x11U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                     | (0x12U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                    | (0x13U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                   | (0x14U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                  | (0x15U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                 | (0x16U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                | (0x17U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)))) {
        vlSelfRef.y = ((0x10U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                        ? (a != b) : ((0x11U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                       ? VL_LTS_III(32, a, b)
                                       : ((0x12U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                           ? (a < b)
                                           : ((0x13U 
                                               == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                               ? ((0U 
                                                   != vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)
                                                   ? b
                                                   : a)
                                               : ((0x14U 
                                                   == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                   ? 
                                                  ((a 
                                                    & (~ vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)) 
                                                   | (b 
                                                      & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c))
                                                   : 
                                                  ((0x15U 
                                                    == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                    ? 
                                                   (1U 
                                                    & (a 
                                                       >> 
                                                       (0x0000000fU 
                                                        & b)))
                                                    : 
                                                   ((0x16U 
                                                     == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                     ? 
                                                    ((a 
                                                      >> 
                                                      (0x0000001fU 
                                                       & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)) 
                                                     & __PVT__mask)
                                                     : 
                                                    ((a 
                                                      & (~ 
                                                         (__PVT__mask 
                                                          << 
                                                          (0x0000001fU 
                                                           & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)))) 
                                                     | ((b 
                                                         & __PVT__mask) 
                                                        << 
                                                        (0x0000001fU 
                                                         & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c))))))))));
    } else if ((((0x18U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)) 
                 || (0x19U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                || (0x1cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)))) {
        __PVT__byte_lane = (0x000000ffU & a);
        if ((0x18U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffffff00U & vlSelfRef.y) 
                           | (0x000000ffU & ((IData)(__PVT__byte_lane) 
                                             + b)));
        } else if ((0x19U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffffff00U & vlSelfRef.y) 
                           | (0x000000ffU & ((IData)(__PVT__byte_lane) 
                                             - b)));
        } else if ((0x1cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffffff00U & vlSelfRef.y) 
                           | (0x000000ffU & (((IData)(__PVT__byte_lane) 
                                              << (7U 
                                                  & b)) 
                                             | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                             ((IData)(8U) 
                                                              - 
                                                              (7U 
                                                               & b))))));
        }
        __PVT__byte_lane = (0x000000ffU & (a >> 8U));
        if ((0x18U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff00ffU & vlSelfRef.y) 
                           | (0x0000ff00U & (((IData)(__PVT__byte_lane) 
                                              + (b 
                                                 >> 8U)) 
                                             << 8U)));
        } else if ((0x19U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff00ffU & vlSelfRef.y) 
                           | (0x0000ff00U & (((IData)(__PVT__byte_lane) 
                                              - (b 
                                                 >> 8U)) 
                                             << 8U)));
        } else if ((0x1cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff00ffU & vlSelfRef.y) 
                           | (0x0000ff00U & ((((IData)(__PVT__byte_lane) 
                                               << (7U 
                                                   & b)) 
                                              | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                              ((IData)(8U) 
                                                               - 
                                                               (7U 
                                                                & b)))) 
                                             << 8U)));
        }
        __PVT__byte_lane = (0x000000ffU & (a >> 0x10U));
        if ((0x18U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xff00ffffU & vlSelfRef.y) 
                           | (0x00ff0000U & (((IData)(__PVT__byte_lane) 
                                              + (b 
                                                 >> 0x10U)) 
                                             << 0x00000010U)));
        } else if ((0x19U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xff00ffffU & vlSelfRef.y) 
                           | (0x00ff0000U & (((IData)(__PVT__byte_lane) 
                                              - (b 
                                                 >> 0x10U)) 
                                             << 0x00000010U)));
        } else if ((0x1cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xff00ffffU & vlSelfRef.y) 
                           | (0x00ff0000U & ((((IData)(__PVT__byte_lane) 
                                               << (7U 
                                                   & b)) 
                                              | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                              ((IData)(8U) 
                                                               - 
                                                               (7U 
                                                                & b)))) 
                                             << 0x00000010U)));
        }
        __PVT__byte_lane = (a >> 0x18U);
        if ((0x18U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x00ffffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__byte_lane) 
                               + (b >> 0x18U)) << 0x00000018U));
        } else if ((0x19U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x00ffffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__byte_lane) 
                               - (b >> 0x18U)) << 0x00000018U));
        } else if ((0x1cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x00ffffffU & vlSelfRef.y) 
                           | ((((IData)(__PVT__byte_lane) 
                                << (7U & b)) | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                             ((IData)(8U) 
                                                              - 
                                                              (7U 
                                                               & b)))) 
                              << 0x00000018U));
        }
    } else if ((((0x1aU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)) 
                 || (0x1bU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                || (0x1dU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)))) {
        __PVT__half_lane = (0x0000ffffU & a);
        if ((0x1aU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                           | (0x0000ffffU & ((IData)(__PVT__half_lane) 
                                             + b)));
        } else if ((0x1bU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                           | (0x0000ffffU & ((IData)(__PVT__half_lane) 
                                             - b)));
        } else if ((0x1dU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                           | (0x0000ffffU & (((IData)(__PVT__half_lane) 
                                              << (0x0000000fU 
                                                  & b)) 
                                             | VL_SHIFTR_III(16,16,32, (IData)(__PVT__half_lane), 
                                                             ((IData)(0x00000010U) 
                                                              - 
                                                              (0x0000000fU 
                                                               & b))))));
        }
        __PVT__half_lane = (a >> 0x10U);
        if ((0x1aU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__half_lane) 
                               + (b >> 0x10U)) << 0x00000010U));
        } else if ((0x1bU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__half_lane) 
                               - (b >> 0x10U)) << 0x00000010U));
        } else if ((0x1dU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                           | ((((IData)(__PVT__half_lane) 
                                << (0x0000000fU & b)) 
                               | VL_SHIFTR_III(16,16,32, (IData)(__PVT__half_lane), 
                                               ((IData)(0x00000010U) 
                                                - (0x0000000fU 
                                                   & b)))) 
                              << 0x00000010U));
        }
    } else if ((0x1eU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
        vlSelfRef.y = ((b << 0x00000010U) | (0x0000ffffU 
                                             & a));
    } else if ((0x1fU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
        vlSelfRef.y = ((1U & b) ? (a >> 0x10U) : (0x0000ffffU 
                                                  & a));
    } else if ((0x20U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
        vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                       | (0x0000ffffU & (((0x0000fffeU 
                                           & (a << 1U)) 
                                          | (1U & (a 
                                                   >> 0x0fU))) 
                                         + (b >> 0x10U))));
        vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                       | ((((0x0000fffeU & (a >> 0x0000000fU)) 
                            | (a >> 0x1fU)) + a) << 0x00000010U));
    } else {
        vlSelfRef.y = ((0x21U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                        ? (1U & VL_REDXOR_32(a)) : 0U);
    }
}

void Vv1_tb_ple_pe___nba_sequent__TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__0(Vv1_tb_ple_pe* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+            Vv1_tb_ple_pe___nba_sequent__TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu__0\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ a;
    a = 0;
    IData/*31:0*/ b;
    b = 0;
    CData/*7:0*/ __PVT__byte_lane;
    __PVT__byte_lane = 0;
    SData/*15:0*/ __PVT__half_lane;
    __PVT__half_lane = 0;
    IData/*31:0*/ __PVT__mask;
    __PVT__mask = 0;
    // Body
    if ((0x27U == (0x0000003fU & (IData)((vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                          >> 0x0000003aU))))) {
        a = vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__4__KET____DOT__feed;
        b = vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__feed;
    } else {
        a = vlSymsp->TOP.__VdfgRegularize_h6e95ff9d_0_5;
        b = vlSymsp->TOP.__VdfgRegularize_h6e95ff9d_0_4;
    }
    __PVT__mask = VL_SHIFTR_III(32,32,32, 0xffffffffU, 
                                ((IData)(0x0000001fU) 
                                 - (0x0000001fU & (vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c 
                                                   >> 5U))));
    __PVT__byte_lane = 0U;
    __PVT__half_lane = 0U;
    vlSelfRef.y = 0U;
    if (((((((((0U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)) 
               | (1U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
              | (2U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
             | (3U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
            | (4U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
           | (5U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
          | (6U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
         | (7U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)))) {
        vlSelfRef.y = ((0U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                        ? a : ((1U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                ? (a & b) : ((2U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                              ? (a 
                                                 | b)
                                              : ((3U 
                                                  == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                  ? 
                                                 (a 
                                                  ^ b)
                                                  : 
                                                 ((4U 
                                                   == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                   ? 
                                                  (~ a)
                                                   : 
                                                  ((5U 
                                                    == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                    ? 
                                                   (a 
                                                    & (~ b))
                                                    : 
                                                   ((6U 
                                                     == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                     ? 
                                                    (a 
                                                     | (~ b))
                                                     : 
                                                    (~ 
                                                     (a 
                                                      ^ b)))))))));
    } else if (((((((((8U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)) 
                      | (9U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                     | (0x0aU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                    | (0x0bU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                   | (0x0cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                  | (0x0dU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                 | (0x0eU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                | (0x0fU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)))) {
        vlSelfRef.y = ((8U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                        ? (a + b) : ((9U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                      ? (a - b) : (
                                                   (0x0aU 
                                                    == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                    ? 
                                                   VL_SHIFTL_III(32,32,32, a, b)
                                                    : 
                                                   ((0x0bU 
                                                     == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                     ? 
                                                    VL_SHIFTR_III(32,32,32, a, b)
                                                     : 
                                                    ((0x0cU 
                                                      == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                      ? 
                                                     VL_SHIFTRS_III(32,32,32, a, b)
                                                      : 
                                                     ((0x0dU 
                                                       == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                       ? 
                                                      ((a 
                                                        << 
                                                        (0x0000001fU 
                                                         & b)) 
                                                       | VL_SHIFTR_III(32,32,32, a, 
                                                                       (0x0000001fU 
                                                                        & ((IData)(0x00000020U) 
                                                                           - 
                                                                           (0x0000001fU 
                                                                            & b)))))
                                                       : 
                                                      ((0x0eU 
                                                        == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                        ? 
                                                       ((a 
                                                         >> 
                                                         (0x0000001fU 
                                                          & b)) 
                                                        | VL_SHIFTL_III(32,32,32, a, 
                                                                        (0x0000001fU 
                                                                         & ((IData)(0x00000020U) 
                                                                            - 
                                                                            (0x0000001fU 
                                                                             & b)))))
                                                        : 
                                                       (a 
                                                        == b))))))));
    } else if (((((((((0x10U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)) 
                      | (0x11U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                     | (0x12U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                    | (0x13U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                   | (0x14U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                  | (0x15U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                 | (0x16U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                | (0x17U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)))) {
        vlSelfRef.y = ((0x10U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                        ? (a != b) : ((0x11U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                       ? VL_LTS_III(32, a, b)
                                       : ((0x12U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                           ? (a < b)
                                           : ((0x13U 
                                               == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                               ? ((0U 
                                                   != vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)
                                                   ? b
                                                   : a)
                                               : ((0x14U 
                                                   == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                   ? 
                                                  ((a 
                                                    & (~ vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)) 
                                                   | (b 
                                                      & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c))
                                                   : 
                                                  ((0x15U 
                                                    == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                    ? 
                                                   (1U 
                                                    & (a 
                                                       >> 
                                                       (0x0000000fU 
                                                        & b)))
                                                    : 
                                                   ((0x16U 
                                                     == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                     ? 
                                                    ((a 
                                                      >> 
                                                      (0x0000001fU 
                                                       & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)) 
                                                     & __PVT__mask)
                                                     : 
                                                    ((a 
                                                      & (~ 
                                                         (__PVT__mask 
                                                          << 
                                                          (0x0000001fU 
                                                           & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)))) 
                                                     | ((b 
                                                         & __PVT__mask) 
                                                        << 
                                                        (0x0000001fU 
                                                         & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c))))))))));
    } else if ((((0x18U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)) 
                 || (0x19U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                || (0x1cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)))) {
        __PVT__byte_lane = (0x000000ffU & a);
        if ((0x18U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffffff00U & vlSelfRef.y) 
                           | (0x000000ffU & ((IData)(__PVT__byte_lane) 
                                             + b)));
        } else if ((0x19U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffffff00U & vlSelfRef.y) 
                           | (0x000000ffU & ((IData)(__PVT__byte_lane) 
                                             - b)));
        } else if ((0x1cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffffff00U & vlSelfRef.y) 
                           | (0x000000ffU & (((IData)(__PVT__byte_lane) 
                                              << (7U 
                                                  & b)) 
                                             | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                             ((IData)(8U) 
                                                              - 
                                                              (7U 
                                                               & b))))));
        }
        __PVT__byte_lane = (0x000000ffU & (a >> 8U));
        if ((0x18U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff00ffU & vlSelfRef.y) 
                           | (0x0000ff00U & (((IData)(__PVT__byte_lane) 
                                              + (b 
                                                 >> 8U)) 
                                             << 8U)));
        } else if ((0x19U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff00ffU & vlSelfRef.y) 
                           | (0x0000ff00U & (((IData)(__PVT__byte_lane) 
                                              - (b 
                                                 >> 8U)) 
                                             << 8U)));
        } else if ((0x1cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff00ffU & vlSelfRef.y) 
                           | (0x0000ff00U & ((((IData)(__PVT__byte_lane) 
                                               << (7U 
                                                   & b)) 
                                              | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                              ((IData)(8U) 
                                                               - 
                                                               (7U 
                                                                & b)))) 
                                             << 8U)));
        }
        __PVT__byte_lane = (0x000000ffU & (a >> 0x10U));
        if ((0x18U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xff00ffffU & vlSelfRef.y) 
                           | (0x00ff0000U & (((IData)(__PVT__byte_lane) 
                                              + (b 
                                                 >> 0x10U)) 
                                             << 0x00000010U)));
        } else if ((0x19U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xff00ffffU & vlSelfRef.y) 
                           | (0x00ff0000U & (((IData)(__PVT__byte_lane) 
                                              - (b 
                                                 >> 0x10U)) 
                                             << 0x00000010U)));
        } else if ((0x1cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xff00ffffU & vlSelfRef.y) 
                           | (0x00ff0000U & ((((IData)(__PVT__byte_lane) 
                                               << (7U 
                                                   & b)) 
                                              | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                              ((IData)(8U) 
                                                               - 
                                                               (7U 
                                                                & b)))) 
                                             << 0x00000010U)));
        }
        __PVT__byte_lane = (a >> 0x18U);
        if ((0x18U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x00ffffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__byte_lane) 
                               + (b >> 0x18U)) << 0x00000018U));
        } else if ((0x19U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x00ffffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__byte_lane) 
                               - (b >> 0x18U)) << 0x00000018U));
        } else if ((0x1cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x00ffffffU & vlSelfRef.y) 
                           | ((((IData)(__PVT__byte_lane) 
                                << (7U & b)) | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                             ((IData)(8U) 
                                                              - 
                                                              (7U 
                                                               & b)))) 
                              << 0x00000018U));
        }
    } else if ((((0x1aU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)) 
                 || (0x1bU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                || (0x1dU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)))) {
        __PVT__half_lane = (0x0000ffffU & a);
        if ((0x1aU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                           | (0x0000ffffU & ((IData)(__PVT__half_lane) 
                                             + b)));
        } else if ((0x1bU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                           | (0x0000ffffU & ((IData)(__PVT__half_lane) 
                                             - b)));
        } else if ((0x1dU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                           | (0x0000ffffU & (((IData)(__PVT__half_lane) 
                                              << (0x0000000fU 
                                                  & b)) 
                                             | VL_SHIFTR_III(16,16,32, (IData)(__PVT__half_lane), 
                                                             ((IData)(0x00000010U) 
                                                              - 
                                                              (0x0000000fU 
                                                               & b))))));
        }
        __PVT__half_lane = (a >> 0x10U);
        if ((0x1aU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__half_lane) 
                               + (b >> 0x10U)) << 0x00000010U));
        } else if ((0x1bU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__half_lane) 
                               - (b >> 0x10U)) << 0x00000010U));
        } else if ((0x1dU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                           | ((((IData)(__PVT__half_lane) 
                                << (0x0000000fU & b)) 
                               | VL_SHIFTR_III(16,16,32, (IData)(__PVT__half_lane), 
                                               ((IData)(0x00000010U) 
                                                - (0x0000000fU 
                                                   & b)))) 
                              << 0x00000010U));
        }
    } else if ((0x1eU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
        vlSelfRef.y = ((b << 0x00000010U) | (0x0000ffffU 
                                             & a));
    } else if ((0x1fU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
        vlSelfRef.y = ((1U & b) ? (a >> 0x10U) : (0x0000ffffU 
                                                  & a));
    } else if ((0x20U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
        vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                       | (0x0000ffffU & (((0x0000fffeU 
                                           & (a << 1U)) 
                                          | (1U & (a 
                                                   >> 0x0fU))) 
                                         + (b >> 0x10U))));
        vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                       | ((((0x0000fffeU & (a >> 0x0000000fU)) 
                            | (a >> 0x1fU)) + a) << 0x00000010U));
    } else {
        vlSelfRef.y = ((0x21U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                        ? (1U & VL_REDXOR_32(a)) : 0U);
    }
}

void Vv1_tb_ple_pe___nba_sequent__TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__4__KET____DOT__alu__0(Vv1_tb_ple_pe* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+            Vv1_tb_ple_pe___nba_sequent__TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__4__KET____DOT__alu__0\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ a;
    a = 0;
    IData/*31:0*/ b;
    b = 0;
    CData/*7:0*/ __PVT__byte_lane;
    __PVT__byte_lane = 0;
    SData/*15:0*/ __PVT__half_lane;
    __PVT__half_lane = 0;
    IData/*31:0*/ __PVT__mask;
    __PVT__mask = 0;
    // Body
    if ((0x27U == (0x0000003fU & (IData)((vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                          >> 0x0000003aU))))) {
        a = vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__5__KET____DOT__feed;
        b = vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__4__KET____DOT__feed;
    } else {
        a = vlSymsp->TOP.__VdfgRegularize_h6e95ff9d_0_5;
        b = vlSymsp->TOP.__VdfgRegularize_h6e95ff9d_0_4;
    }
    __PVT__mask = VL_SHIFTR_III(32,32,32, 0xffffffffU, 
                                ((IData)(0x0000001fU) 
                                 - (0x0000001fU & (vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c 
                                                   >> 5U))));
    __PVT__byte_lane = 0U;
    __PVT__half_lane = 0U;
    vlSelfRef.y = 0U;
    if (((((((((0U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)) 
               | (1U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
              | (2U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
             | (3U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
            | (4U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
           | (5U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
          | (6U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
         | (7U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)))) {
        vlSelfRef.y = ((0U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                        ? a : ((1U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                ? (a & b) : ((2U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                              ? (a 
                                                 | b)
                                              : ((3U 
                                                  == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                  ? 
                                                 (a 
                                                  ^ b)
                                                  : 
                                                 ((4U 
                                                   == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                   ? 
                                                  (~ a)
                                                   : 
                                                  ((5U 
                                                    == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                    ? 
                                                   (a 
                                                    & (~ b))
                                                    : 
                                                   ((6U 
                                                     == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                     ? 
                                                    (a 
                                                     | (~ b))
                                                     : 
                                                    (~ 
                                                     (a 
                                                      ^ b)))))))));
    } else if (((((((((8U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)) 
                      | (9U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                     | (0x0aU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                    | (0x0bU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                   | (0x0cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                  | (0x0dU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                 | (0x0eU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                | (0x0fU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)))) {
        vlSelfRef.y = ((8U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                        ? (a + b) : ((9U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                      ? (a - b) : (
                                                   (0x0aU 
                                                    == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                    ? 
                                                   VL_SHIFTL_III(32,32,32, a, b)
                                                    : 
                                                   ((0x0bU 
                                                     == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                     ? 
                                                    VL_SHIFTR_III(32,32,32, a, b)
                                                     : 
                                                    ((0x0cU 
                                                      == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                      ? 
                                                     VL_SHIFTRS_III(32,32,32, a, b)
                                                      : 
                                                     ((0x0dU 
                                                       == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                       ? 
                                                      ((a 
                                                        << 
                                                        (0x0000001fU 
                                                         & b)) 
                                                       | VL_SHIFTR_III(32,32,32, a, 
                                                                       (0x0000001fU 
                                                                        & ((IData)(0x00000020U) 
                                                                           - 
                                                                           (0x0000001fU 
                                                                            & b)))))
                                                       : 
                                                      ((0x0eU 
                                                        == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                        ? 
                                                       ((a 
                                                         >> 
                                                         (0x0000001fU 
                                                          & b)) 
                                                        | VL_SHIFTL_III(32,32,32, a, 
                                                                        (0x0000001fU 
                                                                         & ((IData)(0x00000020U) 
                                                                            - 
                                                                            (0x0000001fU 
                                                                             & b)))))
                                                        : 
                                                       (a 
                                                        == b))))))));
    } else if (((((((((0x10U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)) 
                      | (0x11U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                     | (0x12U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                    | (0x13U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                   | (0x14U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                  | (0x15U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                 | (0x16U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                | (0x17U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)))) {
        vlSelfRef.y = ((0x10U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                        ? (a != b) : ((0x11U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                       ? VL_LTS_III(32, a, b)
                                       : ((0x12U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                           ? (a < b)
                                           : ((0x13U 
                                               == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                               ? ((0U 
                                                   != vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)
                                                   ? b
                                                   : a)
                                               : ((0x14U 
                                                   == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                   ? 
                                                  ((a 
                                                    & (~ vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)) 
                                                   | (b 
                                                      & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c))
                                                   : 
                                                  ((0x15U 
                                                    == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                    ? 
                                                   (1U 
                                                    & (a 
                                                       >> 
                                                       (0x0000000fU 
                                                        & b)))
                                                    : 
                                                   ((0x16U 
                                                     == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                     ? 
                                                    ((a 
                                                      >> 
                                                      (0x0000001fU 
                                                       & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)) 
                                                     & __PVT__mask)
                                                     : 
                                                    ((a 
                                                      & (~ 
                                                         (__PVT__mask 
                                                          << 
                                                          (0x0000001fU 
                                                           & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)))) 
                                                     | ((b 
                                                         & __PVT__mask) 
                                                        << 
                                                        (0x0000001fU 
                                                         & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c))))))))));
    } else if ((((0x18U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)) 
                 || (0x19U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                || (0x1cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)))) {
        __PVT__byte_lane = (0x000000ffU & a);
        if ((0x18U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffffff00U & vlSelfRef.y) 
                           | (0x000000ffU & ((IData)(__PVT__byte_lane) 
                                             + b)));
        } else if ((0x19U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffffff00U & vlSelfRef.y) 
                           | (0x000000ffU & ((IData)(__PVT__byte_lane) 
                                             - b)));
        } else if ((0x1cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffffff00U & vlSelfRef.y) 
                           | (0x000000ffU & (((IData)(__PVT__byte_lane) 
                                              << (7U 
                                                  & b)) 
                                             | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                             ((IData)(8U) 
                                                              - 
                                                              (7U 
                                                               & b))))));
        }
        __PVT__byte_lane = (0x000000ffU & (a >> 8U));
        if ((0x18U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff00ffU & vlSelfRef.y) 
                           | (0x0000ff00U & (((IData)(__PVT__byte_lane) 
                                              + (b 
                                                 >> 8U)) 
                                             << 8U)));
        } else if ((0x19U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff00ffU & vlSelfRef.y) 
                           | (0x0000ff00U & (((IData)(__PVT__byte_lane) 
                                              - (b 
                                                 >> 8U)) 
                                             << 8U)));
        } else if ((0x1cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff00ffU & vlSelfRef.y) 
                           | (0x0000ff00U & ((((IData)(__PVT__byte_lane) 
                                               << (7U 
                                                   & b)) 
                                              | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                              ((IData)(8U) 
                                                               - 
                                                               (7U 
                                                                & b)))) 
                                             << 8U)));
        }
        __PVT__byte_lane = (0x000000ffU & (a >> 0x10U));
        if ((0x18U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xff00ffffU & vlSelfRef.y) 
                           | (0x00ff0000U & (((IData)(__PVT__byte_lane) 
                                              + (b 
                                                 >> 0x10U)) 
                                             << 0x00000010U)));
        } else if ((0x19U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xff00ffffU & vlSelfRef.y) 
                           | (0x00ff0000U & (((IData)(__PVT__byte_lane) 
                                              - (b 
                                                 >> 0x10U)) 
                                             << 0x00000010U)));
        } else if ((0x1cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xff00ffffU & vlSelfRef.y) 
                           | (0x00ff0000U & ((((IData)(__PVT__byte_lane) 
                                               << (7U 
                                                   & b)) 
                                              | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                              ((IData)(8U) 
                                                               - 
                                                               (7U 
                                                                & b)))) 
                                             << 0x00000010U)));
        }
        __PVT__byte_lane = (a >> 0x18U);
        if ((0x18U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x00ffffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__byte_lane) 
                               + (b >> 0x18U)) << 0x00000018U));
        } else if ((0x19U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x00ffffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__byte_lane) 
                               - (b >> 0x18U)) << 0x00000018U));
        } else if ((0x1cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x00ffffffU & vlSelfRef.y) 
                           | ((((IData)(__PVT__byte_lane) 
                                << (7U & b)) | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                             ((IData)(8U) 
                                                              - 
                                                              (7U 
                                                               & b)))) 
                              << 0x00000018U));
        }
    } else if ((((0x1aU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)) 
                 || (0x1bU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                || (0x1dU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)))) {
        __PVT__half_lane = (0x0000ffffU & a);
        if ((0x1aU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                           | (0x0000ffffU & ((IData)(__PVT__half_lane) 
                                             + b)));
        } else if ((0x1bU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                           | (0x0000ffffU & ((IData)(__PVT__half_lane) 
                                             - b)));
        } else if ((0x1dU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                           | (0x0000ffffU & (((IData)(__PVT__half_lane) 
                                              << (0x0000000fU 
                                                  & b)) 
                                             | VL_SHIFTR_III(16,16,32, (IData)(__PVT__half_lane), 
                                                             ((IData)(0x00000010U) 
                                                              - 
                                                              (0x0000000fU 
                                                               & b))))));
        }
        __PVT__half_lane = (a >> 0x10U);
        if ((0x1aU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__half_lane) 
                               + (b >> 0x10U)) << 0x00000010U));
        } else if ((0x1bU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__half_lane) 
                               - (b >> 0x10U)) << 0x00000010U));
        } else if ((0x1dU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                           | ((((IData)(__PVT__half_lane) 
                                << (0x0000000fU & b)) 
                               | VL_SHIFTR_III(16,16,32, (IData)(__PVT__half_lane), 
                                               ((IData)(0x00000010U) 
                                                - (0x0000000fU 
                                                   & b)))) 
                              << 0x00000010U));
        }
    } else if ((0x1eU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
        vlSelfRef.y = ((b << 0x00000010U) | (0x0000ffffU 
                                             & a));
    } else if ((0x1fU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
        vlSelfRef.y = ((1U & b) ? (a >> 0x10U) : (0x0000ffffU 
                                                  & a));
    } else if ((0x20U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
        vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                       | (0x0000ffffU & (((0x0000fffeU 
                                           & (a << 1U)) 
                                          | (1U & (a 
                                                   >> 0x0fU))) 
                                         + (b >> 0x10U))));
        vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                       | ((((0x0000fffeU & (a >> 0x0000000fU)) 
                            | (a >> 0x1fU)) + a) << 0x00000010U));
    } else {
        vlSelfRef.y = ((0x21U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                        ? (1U & VL_REDXOR_32(a)) : 0U);
    }
}

void Vv1_tb_ple_pe___nba_sequent__TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__5__KET____DOT__alu__0(Vv1_tb_ple_pe* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+            Vv1_tb_ple_pe___nba_sequent__TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__5__KET____DOT__alu__0\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ a;
    a = 0;
    IData/*31:0*/ b;
    b = 0;
    CData/*7:0*/ __PVT__byte_lane;
    __PVT__byte_lane = 0;
    SData/*15:0*/ __PVT__half_lane;
    __PVT__half_lane = 0;
    IData/*31:0*/ __PVT__mask;
    __PVT__mask = 0;
    // Body
    if ((0x27U == (0x0000003fU & (IData)((vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                          >> 0x0000003aU))))) {
        a = vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__6__KET____DOT__feed;
        b = vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__5__KET____DOT__feed;
    } else {
        a = vlSymsp->TOP.__VdfgRegularize_h6e95ff9d_0_5;
        b = vlSymsp->TOP.__VdfgRegularize_h6e95ff9d_0_4;
    }
    __PVT__mask = VL_SHIFTR_III(32,32,32, 0xffffffffU, 
                                ((IData)(0x0000001fU) 
                                 - (0x0000001fU & (vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c 
                                                   >> 5U))));
    __PVT__byte_lane = 0U;
    __PVT__half_lane = 0U;
    vlSelfRef.y = 0U;
    if (((((((((0U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)) 
               | (1U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
              | (2U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
             | (3U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
            | (4U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
           | (5U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
          | (6U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
         | (7U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)))) {
        vlSelfRef.y = ((0U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                        ? a : ((1U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                ? (a & b) : ((2U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                              ? (a 
                                                 | b)
                                              : ((3U 
                                                  == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                  ? 
                                                 (a 
                                                  ^ b)
                                                  : 
                                                 ((4U 
                                                   == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                   ? 
                                                  (~ a)
                                                   : 
                                                  ((5U 
                                                    == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                    ? 
                                                   (a 
                                                    & (~ b))
                                                    : 
                                                   ((6U 
                                                     == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                     ? 
                                                    (a 
                                                     | (~ b))
                                                     : 
                                                    (~ 
                                                     (a 
                                                      ^ b)))))))));
    } else if (((((((((8U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)) 
                      | (9U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                     | (0x0aU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                    | (0x0bU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                   | (0x0cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                  | (0x0dU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                 | (0x0eU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                | (0x0fU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)))) {
        vlSelfRef.y = ((8U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                        ? (a + b) : ((9U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                      ? (a - b) : (
                                                   (0x0aU 
                                                    == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                    ? 
                                                   VL_SHIFTL_III(32,32,32, a, b)
                                                    : 
                                                   ((0x0bU 
                                                     == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                     ? 
                                                    VL_SHIFTR_III(32,32,32, a, b)
                                                     : 
                                                    ((0x0cU 
                                                      == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                      ? 
                                                     VL_SHIFTRS_III(32,32,32, a, b)
                                                      : 
                                                     ((0x0dU 
                                                       == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                       ? 
                                                      ((a 
                                                        << 
                                                        (0x0000001fU 
                                                         & b)) 
                                                       | VL_SHIFTR_III(32,32,32, a, 
                                                                       (0x0000001fU 
                                                                        & ((IData)(0x00000020U) 
                                                                           - 
                                                                           (0x0000001fU 
                                                                            & b)))))
                                                       : 
                                                      ((0x0eU 
                                                        == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                        ? 
                                                       ((a 
                                                         >> 
                                                         (0x0000001fU 
                                                          & b)) 
                                                        | VL_SHIFTL_III(32,32,32, a, 
                                                                        (0x0000001fU 
                                                                         & ((IData)(0x00000020U) 
                                                                            - 
                                                                            (0x0000001fU 
                                                                             & b)))))
                                                        : 
                                                       (a 
                                                        == b))))))));
    } else if (((((((((0x10U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)) 
                      | (0x11U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                     | (0x12U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                    | (0x13U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                   | (0x14U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                  | (0x15U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                 | (0x16U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                | (0x17U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)))) {
        vlSelfRef.y = ((0x10U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                        ? (a != b) : ((0x11U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                       ? VL_LTS_III(32, a, b)
                                       : ((0x12U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                           ? (a < b)
                                           : ((0x13U 
                                               == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                               ? ((0U 
                                                   != vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)
                                                   ? b
                                                   : a)
                                               : ((0x14U 
                                                   == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                   ? 
                                                  ((a 
                                                    & (~ vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)) 
                                                   | (b 
                                                      & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c))
                                                   : 
                                                  ((0x15U 
                                                    == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                    ? 
                                                   (1U 
                                                    & (a 
                                                       >> 
                                                       (0x0000000fU 
                                                        & b)))
                                                    : 
                                                   ((0x16U 
                                                     == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                     ? 
                                                    ((a 
                                                      >> 
                                                      (0x0000001fU 
                                                       & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)) 
                                                     & __PVT__mask)
                                                     : 
                                                    ((a 
                                                      & (~ 
                                                         (__PVT__mask 
                                                          << 
                                                          (0x0000001fU 
                                                           & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)))) 
                                                     | ((b 
                                                         & __PVT__mask) 
                                                        << 
                                                        (0x0000001fU 
                                                         & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c))))))))));
    } else if ((((0x18U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)) 
                 || (0x19U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                || (0x1cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)))) {
        __PVT__byte_lane = (0x000000ffU & a);
        if ((0x18U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffffff00U & vlSelfRef.y) 
                           | (0x000000ffU & ((IData)(__PVT__byte_lane) 
                                             + b)));
        } else if ((0x19U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffffff00U & vlSelfRef.y) 
                           | (0x000000ffU & ((IData)(__PVT__byte_lane) 
                                             - b)));
        } else if ((0x1cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffffff00U & vlSelfRef.y) 
                           | (0x000000ffU & (((IData)(__PVT__byte_lane) 
                                              << (7U 
                                                  & b)) 
                                             | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                             ((IData)(8U) 
                                                              - 
                                                              (7U 
                                                               & b))))));
        }
        __PVT__byte_lane = (0x000000ffU & (a >> 8U));
        if ((0x18U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff00ffU & vlSelfRef.y) 
                           | (0x0000ff00U & (((IData)(__PVT__byte_lane) 
                                              + (b 
                                                 >> 8U)) 
                                             << 8U)));
        } else if ((0x19U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff00ffU & vlSelfRef.y) 
                           | (0x0000ff00U & (((IData)(__PVT__byte_lane) 
                                              - (b 
                                                 >> 8U)) 
                                             << 8U)));
        } else if ((0x1cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff00ffU & vlSelfRef.y) 
                           | (0x0000ff00U & ((((IData)(__PVT__byte_lane) 
                                               << (7U 
                                                   & b)) 
                                              | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                              ((IData)(8U) 
                                                               - 
                                                               (7U 
                                                                & b)))) 
                                             << 8U)));
        }
        __PVT__byte_lane = (0x000000ffU & (a >> 0x10U));
        if ((0x18U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xff00ffffU & vlSelfRef.y) 
                           | (0x00ff0000U & (((IData)(__PVT__byte_lane) 
                                              + (b 
                                                 >> 0x10U)) 
                                             << 0x00000010U)));
        } else if ((0x19U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xff00ffffU & vlSelfRef.y) 
                           | (0x00ff0000U & (((IData)(__PVT__byte_lane) 
                                              - (b 
                                                 >> 0x10U)) 
                                             << 0x00000010U)));
        } else if ((0x1cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xff00ffffU & vlSelfRef.y) 
                           | (0x00ff0000U & ((((IData)(__PVT__byte_lane) 
                                               << (7U 
                                                   & b)) 
                                              | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                              ((IData)(8U) 
                                                               - 
                                                               (7U 
                                                                & b)))) 
                                             << 0x00000010U)));
        }
        __PVT__byte_lane = (a >> 0x18U);
        if ((0x18U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x00ffffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__byte_lane) 
                               + (b >> 0x18U)) << 0x00000018U));
        } else if ((0x19U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x00ffffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__byte_lane) 
                               - (b >> 0x18U)) << 0x00000018U));
        } else if ((0x1cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x00ffffffU & vlSelfRef.y) 
                           | ((((IData)(__PVT__byte_lane) 
                                << (7U & b)) | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                             ((IData)(8U) 
                                                              - 
                                                              (7U 
                                                               & b)))) 
                              << 0x00000018U));
        }
    } else if ((((0x1aU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)) 
                 || (0x1bU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                || (0x1dU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)))) {
        __PVT__half_lane = (0x0000ffffU & a);
        if ((0x1aU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                           | (0x0000ffffU & ((IData)(__PVT__half_lane) 
                                             + b)));
        } else if ((0x1bU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                           | (0x0000ffffU & ((IData)(__PVT__half_lane) 
                                             - b)));
        } else if ((0x1dU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                           | (0x0000ffffU & (((IData)(__PVT__half_lane) 
                                              << (0x0000000fU 
                                                  & b)) 
                                             | VL_SHIFTR_III(16,16,32, (IData)(__PVT__half_lane), 
                                                             ((IData)(0x00000010U) 
                                                              - 
                                                              (0x0000000fU 
                                                               & b))))));
        }
        __PVT__half_lane = (a >> 0x10U);
        if ((0x1aU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__half_lane) 
                               + (b >> 0x10U)) << 0x00000010U));
        } else if ((0x1bU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__half_lane) 
                               - (b >> 0x10U)) << 0x00000010U));
        } else if ((0x1dU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                           | ((((IData)(__PVT__half_lane) 
                                << (0x0000000fU & b)) 
                               | VL_SHIFTR_III(16,16,32, (IData)(__PVT__half_lane), 
                                               ((IData)(0x00000010U) 
                                                - (0x0000000fU 
                                                   & b)))) 
                              << 0x00000010U));
        }
    } else if ((0x1eU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
        vlSelfRef.y = ((b << 0x00000010U) | (0x0000ffffU 
                                             & a));
    } else if ((0x1fU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
        vlSelfRef.y = ((1U & b) ? (a >> 0x10U) : (0x0000ffffU 
                                                  & a));
    } else if ((0x20U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
        vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                       | (0x0000ffffU & (((0x0000fffeU 
                                           & (a << 1U)) 
                                          | (1U & (a 
                                                   >> 0x0fU))) 
                                         + (b >> 0x10U))));
        vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                       | ((((0x0000fffeU & (a >> 0x0000000fU)) 
                            | (a >> 0x1fU)) + a) << 0x00000010U));
    } else {
        vlSelfRef.y = ((0x21U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                        ? (1U & VL_REDXOR_32(a)) : 0U);
    }
}

void Vv1_tb_ple_pe___nba_sequent__TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__6__KET____DOT__alu__0(Vv1_tb_ple_pe* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+            Vv1_tb_ple_pe___nba_sequent__TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__6__KET____DOT__alu__0\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ a;
    a = 0;
    IData/*31:0*/ b;
    b = 0;
    CData/*7:0*/ __PVT__byte_lane;
    __PVT__byte_lane = 0;
    SData/*15:0*/ __PVT__half_lane;
    __PVT__half_lane = 0;
    IData/*31:0*/ __PVT__mask;
    __PVT__mask = 0;
    // Body
    if ((0x27U == (0x0000003fU & (IData)((vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                          >> 0x0000003aU))))) {
        a = vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__7__KET____DOT__feed;
        b = vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__6__KET____DOT__feed;
    } else {
        a = vlSymsp->TOP.__VdfgRegularize_h6e95ff9d_0_5;
        b = vlSymsp->TOP.__VdfgRegularize_h6e95ff9d_0_4;
    }
    __PVT__mask = VL_SHIFTR_III(32,32,32, 0xffffffffU, 
                                ((IData)(0x0000001fU) 
                                 - (0x0000001fU & (vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c 
                                                   >> 5U))));
    __PVT__byte_lane = 0U;
    __PVT__half_lane = 0U;
    vlSelfRef.y = 0U;
    if (((((((((0U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)) 
               | (1U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
              | (2U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
             | (3U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
            | (4U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
           | (5U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
          | (6U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
         | (7U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)))) {
        vlSelfRef.y = ((0U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                        ? a : ((1U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                ? (a & b) : ((2U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                              ? (a 
                                                 | b)
                                              : ((3U 
                                                  == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                  ? 
                                                 (a 
                                                  ^ b)
                                                  : 
                                                 ((4U 
                                                   == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                   ? 
                                                  (~ a)
                                                   : 
                                                  ((5U 
                                                    == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                    ? 
                                                   (a 
                                                    & (~ b))
                                                    : 
                                                   ((6U 
                                                     == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                     ? 
                                                    (a 
                                                     | (~ b))
                                                     : 
                                                    (~ 
                                                     (a 
                                                      ^ b)))))))));
    } else if (((((((((8U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)) 
                      | (9U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                     | (0x0aU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                    | (0x0bU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                   | (0x0cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                  | (0x0dU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                 | (0x0eU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                | (0x0fU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)))) {
        vlSelfRef.y = ((8U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                        ? (a + b) : ((9U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                      ? (a - b) : (
                                                   (0x0aU 
                                                    == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                    ? 
                                                   VL_SHIFTL_III(32,32,32, a, b)
                                                    : 
                                                   ((0x0bU 
                                                     == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                     ? 
                                                    VL_SHIFTR_III(32,32,32, a, b)
                                                     : 
                                                    ((0x0cU 
                                                      == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                      ? 
                                                     VL_SHIFTRS_III(32,32,32, a, b)
                                                      : 
                                                     ((0x0dU 
                                                       == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                       ? 
                                                      ((a 
                                                        << 
                                                        (0x0000001fU 
                                                         & b)) 
                                                       | VL_SHIFTR_III(32,32,32, a, 
                                                                       (0x0000001fU 
                                                                        & ((IData)(0x00000020U) 
                                                                           - 
                                                                           (0x0000001fU 
                                                                            & b)))))
                                                       : 
                                                      ((0x0eU 
                                                        == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                        ? 
                                                       ((a 
                                                         >> 
                                                         (0x0000001fU 
                                                          & b)) 
                                                        | VL_SHIFTL_III(32,32,32, a, 
                                                                        (0x0000001fU 
                                                                         & ((IData)(0x00000020U) 
                                                                            - 
                                                                            (0x0000001fU 
                                                                             & b)))))
                                                        : 
                                                       (a 
                                                        == b))))))));
    } else if (((((((((0x10U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)) 
                      | (0x11U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                     | (0x12U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                    | (0x13U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                   | (0x14U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                  | (0x15U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                 | (0x16U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                | (0x17U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)))) {
        vlSelfRef.y = ((0x10U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                        ? (a != b) : ((0x11U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                       ? VL_LTS_III(32, a, b)
                                       : ((0x12U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                           ? (a < b)
                                           : ((0x13U 
                                               == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                               ? ((0U 
                                                   != vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)
                                                   ? b
                                                   : a)
                                               : ((0x14U 
                                                   == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                   ? 
                                                  ((a 
                                                    & (~ vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)) 
                                                   | (b 
                                                      & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c))
                                                   : 
                                                  ((0x15U 
                                                    == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                    ? 
                                                   (1U 
                                                    & (a 
                                                       >> 
                                                       (0x0000000fU 
                                                        & b)))
                                                    : 
                                                   ((0x16U 
                                                     == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                     ? 
                                                    ((a 
                                                      >> 
                                                      (0x0000001fU 
                                                       & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)) 
                                                     & __PVT__mask)
                                                     : 
                                                    ((a 
                                                      & (~ 
                                                         (__PVT__mask 
                                                          << 
                                                          (0x0000001fU 
                                                           & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)))) 
                                                     | ((b 
                                                         & __PVT__mask) 
                                                        << 
                                                        (0x0000001fU 
                                                         & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c))))))))));
    } else if ((((0x18U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)) 
                 || (0x19U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                || (0x1cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)))) {
        __PVT__byte_lane = (0x000000ffU & a);
        if ((0x18U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffffff00U & vlSelfRef.y) 
                           | (0x000000ffU & ((IData)(__PVT__byte_lane) 
                                             + b)));
        } else if ((0x19U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffffff00U & vlSelfRef.y) 
                           | (0x000000ffU & ((IData)(__PVT__byte_lane) 
                                             - b)));
        } else if ((0x1cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffffff00U & vlSelfRef.y) 
                           | (0x000000ffU & (((IData)(__PVT__byte_lane) 
                                              << (7U 
                                                  & b)) 
                                             | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                             ((IData)(8U) 
                                                              - 
                                                              (7U 
                                                               & b))))));
        }
        __PVT__byte_lane = (0x000000ffU & (a >> 8U));
        if ((0x18U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff00ffU & vlSelfRef.y) 
                           | (0x0000ff00U & (((IData)(__PVT__byte_lane) 
                                              + (b 
                                                 >> 8U)) 
                                             << 8U)));
        } else if ((0x19U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff00ffU & vlSelfRef.y) 
                           | (0x0000ff00U & (((IData)(__PVT__byte_lane) 
                                              - (b 
                                                 >> 8U)) 
                                             << 8U)));
        } else if ((0x1cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff00ffU & vlSelfRef.y) 
                           | (0x0000ff00U & ((((IData)(__PVT__byte_lane) 
                                               << (7U 
                                                   & b)) 
                                              | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                              ((IData)(8U) 
                                                               - 
                                                               (7U 
                                                                & b)))) 
                                             << 8U)));
        }
        __PVT__byte_lane = (0x000000ffU & (a >> 0x10U));
        if ((0x18U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xff00ffffU & vlSelfRef.y) 
                           | (0x00ff0000U & (((IData)(__PVT__byte_lane) 
                                              + (b 
                                                 >> 0x10U)) 
                                             << 0x00000010U)));
        } else if ((0x19U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xff00ffffU & vlSelfRef.y) 
                           | (0x00ff0000U & (((IData)(__PVT__byte_lane) 
                                              - (b 
                                                 >> 0x10U)) 
                                             << 0x00000010U)));
        } else if ((0x1cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xff00ffffU & vlSelfRef.y) 
                           | (0x00ff0000U & ((((IData)(__PVT__byte_lane) 
                                               << (7U 
                                                   & b)) 
                                              | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                              ((IData)(8U) 
                                                               - 
                                                               (7U 
                                                                & b)))) 
                                             << 0x00000010U)));
        }
        __PVT__byte_lane = (a >> 0x18U);
        if ((0x18U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x00ffffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__byte_lane) 
                               + (b >> 0x18U)) << 0x00000018U));
        } else if ((0x19U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x00ffffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__byte_lane) 
                               - (b >> 0x18U)) << 0x00000018U));
        } else if ((0x1cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x00ffffffU & vlSelfRef.y) 
                           | ((((IData)(__PVT__byte_lane) 
                                << (7U & b)) | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                             ((IData)(8U) 
                                                              - 
                                                              (7U 
                                                               & b)))) 
                              << 0x00000018U));
        }
    } else if ((((0x1aU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)) 
                 || (0x1bU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                || (0x1dU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)))) {
        __PVT__half_lane = (0x0000ffffU & a);
        if ((0x1aU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                           | (0x0000ffffU & ((IData)(__PVT__half_lane) 
                                             + b)));
        } else if ((0x1bU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                           | (0x0000ffffU & ((IData)(__PVT__half_lane) 
                                             - b)));
        } else if ((0x1dU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                           | (0x0000ffffU & (((IData)(__PVT__half_lane) 
                                              << (0x0000000fU 
                                                  & b)) 
                                             | VL_SHIFTR_III(16,16,32, (IData)(__PVT__half_lane), 
                                                             ((IData)(0x00000010U) 
                                                              - 
                                                              (0x0000000fU 
                                                               & b))))));
        }
        __PVT__half_lane = (a >> 0x10U);
        if ((0x1aU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__half_lane) 
                               + (b >> 0x10U)) << 0x00000010U));
        } else if ((0x1bU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__half_lane) 
                               - (b >> 0x10U)) << 0x00000010U));
        } else if ((0x1dU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                           | ((((IData)(__PVT__half_lane) 
                                << (0x0000000fU & b)) 
                               | VL_SHIFTR_III(16,16,32, (IData)(__PVT__half_lane), 
                                               ((IData)(0x00000010U) 
                                                - (0x0000000fU 
                                                   & b)))) 
                              << 0x00000010U));
        }
    } else if ((0x1eU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
        vlSelfRef.y = ((b << 0x00000010U) | (0x0000ffffU 
                                             & a));
    } else if ((0x1fU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
        vlSelfRef.y = ((1U & b) ? (a >> 0x10U) : (0x0000ffffU 
                                                  & a));
    } else if ((0x20U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
        vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                       | (0x0000ffffU & (((0x0000fffeU 
                                           & (a << 1U)) 
                                          | (1U & (a 
                                                   >> 0x0fU))) 
                                         + (b >> 0x10U))));
        vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                       | ((((0x0000fffeU & (a >> 0x0000000fU)) 
                            | (a >> 0x1fU)) + a) << 0x00000010U));
    } else {
        vlSelfRef.y = ((0x21U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                        ? (1U & VL_REDXOR_32(a)) : 0U);
    }
}

void Vv1_tb_ple_pe___nba_sequent__TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__7__KET____DOT__alu__0(Vv1_tb_ple_pe* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+            Vv1_tb_ple_pe___nba_sequent__TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__7__KET____DOT__alu__0\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ a;
    a = 0;
    IData/*31:0*/ b;
    b = 0;
    CData/*7:0*/ __PVT__byte_lane;
    __PVT__byte_lane = 0;
    SData/*15:0*/ __PVT__half_lane;
    __PVT__half_lane = 0;
    IData/*31:0*/ __PVT__mask;
    __PVT__mask = 0;
    // Body
    if ((0x27U == (0x0000003fU & (IData)((vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__insn 
                                          >> 0x0000003aU))))) {
        a = vlSymsp->TOP.__VdfgRegularize_h6e95ff9d_0_16;
        b = vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__7__KET____DOT__feed;
    } else {
        a = vlSymsp->TOP.__VdfgRegularize_h6e95ff9d_0_5;
        b = vlSymsp->TOP.__VdfgRegularize_h6e95ff9d_0_4;
    }
    __PVT__mask = VL_SHIFTR_III(32,32,32, 0xffffffffU, 
                                ((IData)(0x0000001fU) 
                                 - (0x0000001fU & (vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c 
                                                   >> 5U))));
    __PVT__byte_lane = 0U;
    __PVT__half_lane = 0U;
    vlSelfRef.y = 0U;
    if (((((((((0U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)) 
               | (1U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
              | (2U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
             | (3U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
            | (4U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
           | (5U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
          | (6U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
         | (7U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)))) {
        vlSelfRef.y = ((0U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                        ? a : ((1U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                ? (a & b) : ((2U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                              ? (a 
                                                 | b)
                                              : ((3U 
                                                  == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                  ? 
                                                 (a 
                                                  ^ b)
                                                  : 
                                                 ((4U 
                                                   == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                   ? 
                                                  (~ a)
                                                   : 
                                                  ((5U 
                                                    == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                    ? 
                                                   (a 
                                                    & (~ b))
                                                    : 
                                                   ((6U 
                                                     == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                     ? 
                                                    (a 
                                                     | (~ b))
                                                     : 
                                                    (~ 
                                                     (a 
                                                      ^ b)))))))));
    } else if (((((((((8U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)) 
                      | (9U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                     | (0x0aU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                    | (0x0bU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                   | (0x0cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                  | (0x0dU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                 | (0x0eU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                | (0x0fU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)))) {
        vlSelfRef.y = ((8U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                        ? (a + b) : ((9U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                      ? (a - b) : (
                                                   (0x0aU 
                                                    == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                    ? 
                                                   VL_SHIFTL_III(32,32,32, a, b)
                                                    : 
                                                   ((0x0bU 
                                                     == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                     ? 
                                                    VL_SHIFTR_III(32,32,32, a, b)
                                                     : 
                                                    ((0x0cU 
                                                      == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                      ? 
                                                     VL_SHIFTRS_III(32,32,32, a, b)
                                                      : 
                                                     ((0x0dU 
                                                       == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                       ? 
                                                      ((a 
                                                        << 
                                                        (0x0000001fU 
                                                         & b)) 
                                                       | VL_SHIFTR_III(32,32,32, a, 
                                                                       (0x0000001fU 
                                                                        & ((IData)(0x00000020U) 
                                                                           - 
                                                                           (0x0000001fU 
                                                                            & b)))))
                                                       : 
                                                      ((0x0eU 
                                                        == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                        ? 
                                                       ((a 
                                                         >> 
                                                         (0x0000001fU 
                                                          & b)) 
                                                        | VL_SHIFTL_III(32,32,32, a, 
                                                                        (0x0000001fU 
                                                                         & ((IData)(0x00000020U) 
                                                                            - 
                                                                            (0x0000001fU 
                                                                             & b)))))
                                                        : 
                                                       (a 
                                                        == b))))))));
    } else if (((((((((0x10U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)) 
                      | (0x11U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                     | (0x12U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                    | (0x13U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                   | (0x14U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                  | (0x15U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                 | (0x16U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                | (0x17U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)))) {
        vlSelfRef.y = ((0x10U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                        ? (a != b) : ((0x11U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                       ? VL_LTS_III(32, a, b)
                                       : ((0x12U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                           ? (a < b)
                                           : ((0x13U 
                                               == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                               ? ((0U 
                                                   != vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)
                                                   ? b
                                                   : a)
                                               : ((0x14U 
                                                   == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                   ? 
                                                  ((a 
                                                    & (~ vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)) 
                                                   | (b 
                                                      & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c))
                                                   : 
                                                  ((0x15U 
                                                    == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                    ? 
                                                   (1U 
                                                    & (a 
                                                       >> 
                                                       (0x0000000fU 
                                                        & b)))
                                                    : 
                                                   ((0x16U 
                                                     == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                                                     ? 
                                                    ((a 
                                                      >> 
                                                      (0x0000001fU 
                                                       & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)) 
                                                     & __PVT__mask)
                                                     : 
                                                    ((a 
                                                      & (~ 
                                                         (__PVT__mask 
                                                          << 
                                                          (0x0000001fU 
                                                           & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c)))) 
                                                     | ((b 
                                                         & __PVT__mask) 
                                                        << 
                                                        (0x0000001fU 
                                                         & vlSymsp->TOP.v1_tb__DOT__engine__DOT__core__DOT__c))))))))));
    } else if ((((0x18U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)) 
                 || (0x19U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                || (0x1cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)))) {
        __PVT__byte_lane = (0x000000ffU & a);
        if ((0x18U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffffff00U & vlSelfRef.y) 
                           | (0x000000ffU & ((IData)(__PVT__byte_lane) 
                                             + b)));
        } else if ((0x19U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffffff00U & vlSelfRef.y) 
                           | (0x000000ffU & ((IData)(__PVT__byte_lane) 
                                             - b)));
        } else if ((0x1cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffffff00U & vlSelfRef.y) 
                           | (0x000000ffU & (((IData)(__PVT__byte_lane) 
                                              << (7U 
                                                  & b)) 
                                             | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                             ((IData)(8U) 
                                                              - 
                                                              (7U 
                                                               & b))))));
        }
        __PVT__byte_lane = (0x000000ffU & (a >> 8U));
        if ((0x18U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff00ffU & vlSelfRef.y) 
                           | (0x0000ff00U & (((IData)(__PVT__byte_lane) 
                                              + (b 
                                                 >> 8U)) 
                                             << 8U)));
        } else if ((0x19U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff00ffU & vlSelfRef.y) 
                           | (0x0000ff00U & (((IData)(__PVT__byte_lane) 
                                              - (b 
                                                 >> 8U)) 
                                             << 8U)));
        } else if ((0x1cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff00ffU & vlSelfRef.y) 
                           | (0x0000ff00U & ((((IData)(__PVT__byte_lane) 
                                               << (7U 
                                                   & b)) 
                                              | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                              ((IData)(8U) 
                                                               - 
                                                               (7U 
                                                                & b)))) 
                                             << 8U)));
        }
        __PVT__byte_lane = (0x000000ffU & (a >> 0x10U));
        if ((0x18U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xff00ffffU & vlSelfRef.y) 
                           | (0x00ff0000U & (((IData)(__PVT__byte_lane) 
                                              + (b 
                                                 >> 0x10U)) 
                                             << 0x00000010U)));
        } else if ((0x19U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xff00ffffU & vlSelfRef.y) 
                           | (0x00ff0000U & (((IData)(__PVT__byte_lane) 
                                              - (b 
                                                 >> 0x10U)) 
                                             << 0x00000010U)));
        } else if ((0x1cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xff00ffffU & vlSelfRef.y) 
                           | (0x00ff0000U & ((((IData)(__PVT__byte_lane) 
                                               << (7U 
                                                   & b)) 
                                              | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                              ((IData)(8U) 
                                                               - 
                                                               (7U 
                                                                & b)))) 
                                             << 0x00000010U)));
        }
        __PVT__byte_lane = (a >> 0x18U);
        if ((0x18U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x00ffffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__byte_lane) 
                               + (b >> 0x18U)) << 0x00000018U));
        } else if ((0x19U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x00ffffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__byte_lane) 
                               - (b >> 0x18U)) << 0x00000018U));
        } else if ((0x1cU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x00ffffffU & vlSelfRef.y) 
                           | ((((IData)(__PVT__byte_lane) 
                                << (7U & b)) | VL_SHIFTR_III(8,8,32, (IData)(__PVT__byte_lane), 
                                                             ((IData)(8U) 
                                                              - 
                                                              (7U 
                                                               & b)))) 
                              << 0x00000018U));
        }
    } else if ((((0x1aU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)) 
                 || (0x1bU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) 
                || (0x1dU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op)))) {
        __PVT__half_lane = (0x0000ffffU & a);
        if ((0x1aU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                           | (0x0000ffffU & ((IData)(__PVT__half_lane) 
                                             + b)));
        } else if ((0x1bU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                           | (0x0000ffffU & ((IData)(__PVT__half_lane) 
                                             - b)));
        } else if ((0x1dU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                           | (0x0000ffffU & (((IData)(__PVT__half_lane) 
                                              << (0x0000000fU 
                                                  & b)) 
                                             | VL_SHIFTR_III(16,16,32, (IData)(__PVT__half_lane), 
                                                             ((IData)(0x00000010U) 
                                                              - 
                                                              (0x0000000fU 
                                                               & b))))));
        }
        __PVT__half_lane = (a >> 0x10U);
        if ((0x1aU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__half_lane) 
                               + (b >> 0x10U)) << 0x00000010U));
        } else if ((0x1bU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                           | (((IData)(__PVT__half_lane) 
                               - (b >> 0x10U)) << 0x00000010U));
        } else if ((0x1dU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
            vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                           | ((((IData)(__PVT__half_lane) 
                                << (0x0000000fU & b)) 
                               | VL_SHIFTR_III(16,16,32, (IData)(__PVT__half_lane), 
                                               ((IData)(0x00000010U) 
                                                - (0x0000000fU 
                                                   & b)))) 
                              << 0x00000010U));
        }
    } else if ((0x1eU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
        vlSelfRef.y = ((b << 0x00000010U) | (0x0000ffffU 
                                             & a));
    } else if ((0x1fU == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
        vlSelfRef.y = ((1U & b) ? (a >> 0x10U) : (0x0000ffffU 
                                                  & a));
    } else if ((0x20U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))) {
        vlSelfRef.y = ((0xffff0000U & vlSelfRef.y) 
                       | (0x0000ffffU & (((0x0000fffeU 
                                           & (a << 1U)) 
                                          | (1U & (a 
                                                   >> 0x0fU))) 
                                         + (b >> 0x10U))));
        vlSelfRef.y = ((0x0000ffffU & vlSelfRef.y) 
                       | ((((0x0000fffeU & (a >> 0x0000000fU)) 
                            | (a >> 0x1fU)) + a) << 0x00000010U));
    } else {
        vlSelfRef.y = ((0x21U == (IData)(vlSymsp->TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu.op))
                        ? (1U & VL_REDXOR_32(a)) : 0U);
    }
}
