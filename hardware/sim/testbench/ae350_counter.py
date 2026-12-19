"""Emit the counter VLIW program consumed by the AE350 AHB testbench."""

from pathlib import Path

from sv2rust import compile_model


source = Path(__file__).resolve().parents[3] / "user_rtl/counter/counter.sv"
model = compile_model(source, "counter", {}, mode="PLE", ple_lanes=8, ple_code_depth=1024)
# The bus driver initializes one state word, then writes rst and en in order.
if (model.active_lanes != 8 or model.words != 1 or model.seeds
        or model.input_order != ["rst", "en"]):
    raise ValueError("Counter layout differs from ae350_bus_tb.sv")
for instruction in model.code:
    print(f"{instruction:016x}")
