// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vv1_tb__pch.h"

//============================================================
// Constructors

Vv1_tb::Vv1_tb(VerilatedContext* _vcontextp__, const char* _vcname__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vv1_tb__Syms(contextp(), _vcname__, this)}
    , __PVT__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu{vlSymsp->TOP.__PVT__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__0__KET____DOT__alu}
    , __PVT__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu{vlSymsp->TOP.__PVT__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__1__KET____DOT__alu}
    , __PVT__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu{vlSymsp->TOP.__PVT__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__2__KET____DOT__alu}
    , __PVT__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu{vlSymsp->TOP.__PVT__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__3__KET____DOT__alu}
    , __PVT__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__4__KET____DOT__alu{vlSymsp->TOP.__PVT__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__4__KET____DOT__alu}
    , __PVT__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__5__KET____DOT__alu{vlSymsp->TOP.__PVT__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__5__KET____DOT__alu}
    , __PVT__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__6__KET____DOT__alu{vlSymsp->TOP.__PVT__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__6__KET____DOT__alu}
    , __PVT__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__7__KET____DOT__alu{vlSymsp->TOP.__PVT__v1_tb__DOT__engine__DOT__core__DOT__lane__BRA__7__KET____DOT__alu}
    , rootp{&(vlSymsp->TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vv1_tb::Vv1_tb(const char* _vcname__)
    : Vv1_tb(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vv1_tb::~Vv1_tb() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vv1_tb___024root___eval_debug_assertions(Vv1_tb___024root* vlSelf);
#endif  // VL_DEBUG
void Vv1_tb___024root___eval_static(Vv1_tb___024root* vlSelf);
void Vv1_tb___024root___eval_initial(Vv1_tb___024root* vlSelf);
void Vv1_tb___024root___eval_settle(Vv1_tb___024root* vlSelf);
void Vv1_tb___024root___eval(Vv1_tb___024root* vlSelf);

void Vv1_tb::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vv1_tb::eval_step\n"); );
#ifdef VL_DEBUG
    // Debug assertions
    Vv1_tb___024root___eval_debug_assertions(&(vlSymsp->TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_deleter.deleteAll();
    if (VL_UNLIKELY(!vlSymsp->__Vm_didInit)) {
        VL_DEBUG_IF(VL_DBG_MSGF("+ Initial\n"););
        Vv1_tb___024root___eval_static(&(vlSymsp->TOP));
        Vv1_tb___024root___eval_initial(&(vlSymsp->TOP));
        Vv1_tb___024root___eval_settle(&(vlSymsp->TOP));
        vlSymsp->__Vm_didInit = true;
    }
    VL_DEBUG_IF(VL_DBG_MSGF("+ Eval\n"););
    Vv1_tb___024root___eval(&(vlSymsp->TOP));
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

//============================================================
// Events and timing
bool Vv1_tb::eventsPending() { return !vlSymsp->TOP.__VdlySched.empty() && !contextp()->gotFinish(); }

uint64_t Vv1_tb::nextTimeSlot() { return vlSymsp->TOP.__VdlySched.nextTimeSlot(); }

//============================================================
// Utilities

const char* Vv1_tb::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

void Vv1_tb___024root___eval_final(Vv1_tb___024root* vlSelf);

VL_ATTR_COLD void Vv1_tb::final() {
    contextp()->executingFinal(true);
    Vv1_tb___024root___eval_final(&(vlSymsp->TOP));
    contextp()->executingFinal(false);
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vv1_tb::hierName() const { return vlSymsp->name(); }
const char* Vv1_tb::modelName() const { return "Vv1_tb"; }
unsigned Vv1_tb::threads() const { return 1; }
void Vv1_tb::prepareClone() const { contextp()->prepareClone(); }
void Vv1_tb::atClone() const {
    contextp()->threadPoolpOnClone();
}
