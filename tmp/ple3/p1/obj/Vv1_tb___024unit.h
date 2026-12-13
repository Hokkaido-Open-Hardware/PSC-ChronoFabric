// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vv1_tb.h for the primary calling header

#ifndef VERILATED_VV1_TB___024UNIT_H_
#define VERILATED_VV1_TB___024UNIT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vv1_tb__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vv1_tb___024unit final {
  public:

    // INTERNAL VARIABLES
    Vv1_tb__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vv1_tb___024unit();
    ~Vv1_tb___024unit();
    void ctor(Vv1_tb__Syms* symsp, const char* namep);
    void dtor();
    VL_UNCOPYABLE(Vv1_tb___024unit);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
