// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table internal header
//
// Internal details; most calling programs do not need this header,
// unless using verilator public meta comments.

#ifndef VERILATED_VV1_TB__SYMS_H_
#define VERILATED_VV1_TB__SYMS_H_  // guard

#include "verilated.h"

// INCLUDE MODEL CLASS

#include "Vv1_tb.h"

// INCLUDE MODULE CLASSES
#include "Vv1_tb___024root.h"
#include "Vv1_tb___024unit.h"
#include "Vv1_tb_ple_pe.h"

// SYMS CLASS (contains all model state)
class alignas(VL_CACHE_LINE_BYTES) Vv1_tb__Syms final : public VerilatedSyms {
  public:
    // INTERNAL STATE
    Vv1_tb* const __Vm_modelp;
    VlDeleter __Vm_deleter;
    bool __Vm_didInit = false;

    // MODULE INSTANCE STATE
    Vv1_tb___024root               TOP;
    Vv1_tb_ple_pe                  TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu;
    Vv1_tb_ple_pe                  TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu;
    Vv1_tb_ple_pe                  TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu;
    Vv1_tb_ple_pe                  TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu;
    Vv1_tb_ple_pe                  TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__4__KET____DOT__alu;
    Vv1_tb_ple_pe                  TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__5__KET____DOT__alu;
    Vv1_tb_ple_pe                  TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__6__KET____DOT__alu;
    Vv1_tb_ple_pe                  TOP__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__7__KET____DOT__alu;

    // CONSTRUCTORS
    Vv1_tb__Syms(VerilatedContext* contextp, const char* namep, Vv1_tb* modelp);
    ~Vv1_tb__Syms();

    // METHODS
    const char* name() const { return TOP.vlNamep; }
};

#endif  // guard
