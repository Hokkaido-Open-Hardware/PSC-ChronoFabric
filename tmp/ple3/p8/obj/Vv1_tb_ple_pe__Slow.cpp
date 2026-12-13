// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vv1_tb.h for the primary calling header

#include "Vv1_tb__pch.h"

void Vv1_tb_ple_pe___ctor_var_reset(Vv1_tb_ple_pe* vlSelf);

Vv1_tb_ple_pe::Vv1_tb_ple_pe() = default;
Vv1_tb_ple_pe::~Vv1_tb_ple_pe() = default;

void Vv1_tb_ple_pe::ctor(Vv1_tb__Syms* symsp, const char* namep) {
    vlSymsp = symsp;
    vlNamep = strdup(Verilated::catName(vlSymsp->name(), namep));
    // Reset structure values
    Vv1_tb_ple_pe___ctor_var_reset(this);
}

void Vv1_tb_ple_pe::__Vconfigure(bool first) {
    (void)first;  // Prevent unused variable warning
}

void Vv1_tb_ple_pe::dtor() {
    VL_DO_DANGLING(std::free(const_cast<char*>(vlNamep)), vlNamep);
}
