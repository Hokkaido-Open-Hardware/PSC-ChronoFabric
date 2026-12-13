// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vv1_tb.h for the primary calling header

#include "Vv1_tb__pch.h"

void Vv1_tb___024root___ctor_var_reset(Vv1_tb___024root* vlSelf);

Vv1_tb___024root::Vv1_tb___024root(Vv1_tb__Syms* symsp, const char* namep)
    : __VdlySched{*symsp->_vm_contextp__}
 {
    vlSymsp = symsp;
    vlNamep = strdup(namep);
    // Reset structure values
    Vv1_tb___024root___ctor_var_reset(this);
}

void Vv1_tb___024root::__Vconfigure(bool first) {
    (void)first;  // Prevent unused variable warning
}

Vv1_tb___024root::~Vv1_tb___024root() {
    VL_DO_DANGLING(std::free(const_cast<char*>(vlNamep)), vlNamep);
}
