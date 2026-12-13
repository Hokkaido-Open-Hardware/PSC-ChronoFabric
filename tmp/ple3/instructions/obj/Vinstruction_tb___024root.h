// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vinstruction_tb.h for the primary calling header

#ifndef VERILATED_VINSTRUCTION_TB___024ROOT_H_
#define VERILATED_VINSTRUCTION_TB___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vinstruction_tb__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vinstruction_tb___024root final {
  public:

    // DESIGN SPECIFIC STATE
    // Anonymous structures to workaround compiler member-count bugs
    struct {
        CData/*0:0*/ instruction_tb__DOT__clk;
        CData/*0:0*/ instruction_tb__DOT__rst_n;
        CData/*0:0*/ instruction_tb__DOT__done;
        CData/*1:0*/ instruction_tb__DOT__ex__DOT__state;
        CData/*0:0*/ instruction_tb__DOT__ex__DOT__is_mul_op;
        CData/*0:0*/ instruction_tb__DOT__ex__DOT__div_start;
        CData/*0:0*/ instruction_tb__DOT__ex__DOT__div_signed;
        CData/*0:0*/ instruction_tb__DOT__ex__DOT__mul_start;
        CData/*0:0*/ instruction_tb__DOT__ex__DOT__mul_done;
        CData/*2:0*/ instruction_tb__DOT__ex__DOT__u_multiplier__DOT__state;
        CData/*1:0*/ instruction_tb__DOT__ex__DOT__u_multiplier__DOT__alucon_q;
        CData/*0:0*/ instruction_tb__DOT__ex__DOT__u_multiplier__DOT__dotup_h_q;
        CData/*0:0*/ instruction_tb__DOT__ex__DOT__u_multiplier__DOT__dotsp_b_q;
        CData/*2:0*/ instruction_tb__DOT__ex__DOT__u_divider__DOT__state;
        CData/*5:0*/ instruction_tb__DOT__ex__DOT__u_divider__DOT__count;
        CData/*0:0*/ instruction_tb__DOT__ex__DOT__u_divider__DOT__quotient_neg;
        CData/*0:0*/ instruction_tb__DOT__ex__DOT__u_divider__DOT__remainder_neg;
        CData/*0:0*/ instruction_tb__DOT__ex__DOT__u_divider__DOT__dividend_is_neg;
        CData/*0:0*/ instruction_tb__DOT__ex__DOT__u_divider__DOT__rem_ge_div_w;
        CData/*4:0*/ instruction_tb__DOT__decoder__DOT__alucon_w;
        CData/*0:0*/ __VstlFirstIteration;
        CData/*0:0*/ __VstlPhaseResult;
        CData/*0:0*/ __Vtrigprevexpr___TOP__instruction_tb__DOT__clk__0;
        CData/*0:0*/ __Vtrigprevexpr___TOP__instruction_tb__DOT__rst_n__0;
        CData/*0:0*/ __VactPhaseResult;
        CData/*0:0*/ __VinactPhaseResult;
        CData/*0:0*/ __VnbaPhaseResult;
        SData/*15:0*/ __VdfgRegularize_h6e95ff9d_0_5;
        SData/*15:0*/ __VdfgRegularize_h6e95ff9d_0_6;
        IData/*31:0*/ instruction_tb__DOT__a;
        IData/*31:0*/ instruction_tb__DOT__b;
        IData/*31:0*/ instruction_tb__DOT__ir;
        IData/*31:0*/ instruction_tb__DOT__y;
        IData/*31:0*/ instruction_tb__DOT__ex__DOT__operand_1;
        IData/*31:0*/ instruction_tb__DOT__ex__DOT__operand_2;
        IData/*31:0*/ instruction_tb__DOT__ex__DOT__multi_result;
        IData/*31:0*/ instruction_tb__DOT__ex__DOT__div_quotient;
        IData/*31:0*/ instruction_tb__DOT__ex__DOT__div_remainder;
        IData/*31:0*/ instruction_tb__DOT__ex__DOT__mul_out;
        IData/*31:0*/ instruction_tb__DOT__ex__DOT__u_multiplier__DOT__dot_lo;
        IData/*31:0*/ instruction_tb__DOT__ex__DOT__u_multiplier__DOT__dot_hi;
        IData/*16:0*/ instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_pair0;
        IData/*16:0*/ instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_pair1;
        IData/*17:0*/ instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_sum;
        IData/*31:0*/ instruction_tb__DOT__ex__DOT__u_divider__DOT__dividend_abs;
        IData/*31:0*/ instruction_tb__DOT__ex__DOT__u_divider__DOT__divisor_abs;
        IData/*31:0*/ instruction_tb__DOT__ex__DOT__u_divider__DOT__quotient_reg;
        IData/*31:0*/ __VdfgRegularize_h6e95ff9d_0_17;
        IData/*31:0*/ __VactIterCount;
        IData/*31:0*/ __VinactIterCount;
        IData/*31:0*/ __Vi;
        QData/*32:0*/ instruction_tb__DOT__ex__DOT__u_multiplier__DOT__data_1_q;
        QData/*32:0*/ instruction_tb__DOT__ex__DOT__u_multiplier__DOT__data_2_q;
        QData/*63:0*/ instruction_tb__DOT__ex__DOT__u_multiplier__DOT__mul_product_q;
        QData/*32:0*/ instruction_tb__DOT__ex__DOT__u_divider__DOT__remainder_reg;
        QData/*32:0*/ instruction_tb__DOT__ex__DOT__u_divider__DOT__rem_shift_w;
        VlWide<5>/*129:0*/ instruction_tb__DOT__decoder__DOT__decoder_ctrl_next;
        VlUnpacked<IData/*31:0*/, 8> instruction_tb__DOT__seeds;
        VlUnpacked<CData/*7:0*/, 4> instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_a;
        VlUnpacked<CData/*7:0*/, 4> instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_b;
        VlUnpacked<SData/*15:0*/, 4> instruction_tb__DOT__ex__DOT__u_multiplier__DOT__byte_product;
        VlUnpacked<QData/*63:0*/, 1> __VstlTriggered;
        VlUnpacked<QData/*63:0*/, 1> __VactTriggered;
        VlUnpacked<QData/*63:0*/, 1> __VactTriggeredAcc;
    };
    struct {
        VlUnpacked<QData/*63:0*/, 1> __VnbaTriggered;
    };
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_h3652f1c5__0;

    // INTERNAL VARIABLES
    Vinstruction_tb__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vinstruction_tb___024root(Vinstruction_tb__Syms* symsp, const char* namep);
    ~Vinstruction_tb___024root();
    VL_UNCOPYABLE(Vinstruction_tb___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
