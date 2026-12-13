// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vinstruction_tb.h for the primary calling header

#include "Vinstruction_tb__pch.h"


Vinstruction_tb___024unit::Vinstruction_tb___024unit() = default;
Vinstruction_tb___024unit::~Vinstruction_tb___024unit() = default;

void Vinstruction_tb___024unit::ctor(Vinstruction_tb__Syms* symsp, const char* namep) {
    vlSymsp = symsp;
    vlNamep = strdup(Verilated::catName(vlSymsp->name(), namep));
    // Reset structure values
}

void Vinstruction_tb___024unit::__Vconfigure(bool first) {
    (void)first;  // Prevent unused variable warning
}

void Vinstruction_tb___024unit::dtor() {
    VL_DO_DANGLING(std::free(const_cast<char*>(vlNamep)), vlNamep);
}
