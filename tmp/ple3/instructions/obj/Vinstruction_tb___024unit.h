// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vinstruction_tb.h for the primary calling header

#ifndef VERILATED_VINSTRUCTION_TB___024UNIT_H_
#define VERILATED_VINSTRUCTION_TB___024UNIT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vinstruction_tb__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vinstruction_tb___024unit final {
  public:

    // INTERNAL VARIABLES
    Vinstruction_tb__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vinstruction_tb___024unit();
    ~Vinstruction_tb___024unit();
    void ctor(Vinstruction_tb__Syms* symsp, const char* namep);
    void dtor();
    VL_UNCOPYABLE(Vinstruction_tb___024unit);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
