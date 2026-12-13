// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vv1_tb.h for the primary calling header

#ifndef VERILATED_VV1_TB_PLE_PE_H_
#define VERILATED_VV1_TB_PLE_PE_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vv1_tb__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vv1_tb_ple_pe final {
  public:

    // DESIGN SPECIFIC STATE
    CData/*5:0*/ op;
    IData/*31:0*/ a;
    IData/*31:0*/ b;
    IData/*31:0*/ c;
    IData/*31:0*/ y;

    // INTERNAL VARIABLES
    Vv1_tb__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vv1_tb_ple_pe();
    ~Vv1_tb_ple_pe();
    void ctor(Vv1_tb__Syms* symsp, const char* namep);
    void dtor();
    VL_UNCOPYABLE(Vv1_tb_ple_pe);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
