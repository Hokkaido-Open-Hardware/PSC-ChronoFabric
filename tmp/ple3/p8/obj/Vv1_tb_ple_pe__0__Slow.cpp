// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vv1_tb.h for the primary calling header

#include "Vv1_tb__pch.h"

VL_ATTR_COLD void Vv1_tb_ple_pe___ctor_var_reset(Vv1_tb_ple_pe* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+            Vv1_tb_ple_pe___ctor_var_reset\n"); );
    Vv1_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->op = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 3630531923276091163ull);
    vlSelf->a = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 510903276987443985ull);
    vlSelf->b = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 16900879642891266615ull);
    vlSelf->c = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 15598372446745583797ull);
    vlSelf->y = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 11123243248953317070ull);
}
