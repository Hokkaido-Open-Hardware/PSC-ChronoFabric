"""Exercise SelfWrite, the row registers and the column strobes in the 4x4 fabric."""
import re
import subprocess
import sys
from pathlib import Path

work = Path(__file__).resolve().parents[2] / "tmp/fab"
project = work / "n4"
gates = sys.argv[1:] == ["--gates"]
physical = work / "results/asap7"
if gates:
    netlists = [physical / tag / "base/6_final.v" for tag in ("n4", "tile")]
    edge, tile = [re.findall(r"^ DHL\w+ (\S+)", p.read_text(), re.M) for p in netlists]


def config_bus(inst, bits):
    if not gates:
        return f"dut.eFPGA_inst.{inst}.ConfigBits"
    if inst.endswith("LUT4AB"):
        pins = [f"dut.\\eFPGA_inst.{inst} .{cell} .Q" for cell in tile]
    else:
        pins = [f"dut.{cell} .Q" for cell in edge if f".{inst}." in cell]
    if len(pins) != bits:
        raise ValueError(inst)
    return "{" + ",\n".join(pins) + "}"


bench = """
`timescale 1ns/1ps
module tb;
reg clk=0, resetn=0, wr=0;
reg [31:0] word=0;
always #5 clk=~clk;
eFPGA_top dut(.CLK(clk),.resetn(resetn),.Rx(1'b1),.s_clk(1'b0),.s_data(1'b0),
  .O_top(8'b0),.RAM2FAB_D_I(64'b0),.SelfWriteStrobe(wr),.SelfWriteData(word));
task send(input [31:0] data);
  begin @(negedge clk); wr=1; word=data; end
endtask
integer x,y,pass,frame,first,parallel;
initial begin
  parallel = !$value$plusargs("pattern=%d",first);
  if (parallel) first=0;
  repeat (5) @(negedge clk);
  resetn=1;
  repeat (5) @(negedge clk);
  send(32'hFAB0_FAB1);
  for(pass=first;pass<=first+parallel;pass=pass+1) begin
    for(x=0;x<6;x=x+1) begin
      for(frame=0;frame<(parallel ? 1 : 20);frame=frame+1) begin
        send((x<<27) | (parallel ? 20'hfffff : (1<<frame)));
        for(y=4;y>=1;y=y-1) send({32{x[0]^y[0]^pass[0]}});
        @(negedge clk); wr=0;
        repeat (6) @(negedge clk);
      end
    end
"""
for x in range(6):
    name, bits = {0: ("W_IO", 114), 5: ("RAM_IO", 328)}.get(x, ("LUT4AB", 616))
    for y in range(1, 5):
        inst = f"Tile_X{x}Y{y}_{name}"
        bench += (f"if ({config_bus(inst, bits)} !== "
                  f"{{{bits}{{1'b{(x+y)%2}^pass[0]}}}}) $fatal(1,\"{inst}\");\n")
bench += """
  end
  $display("PASS SelfWrite 11624 bits, parallel=%0d first=%0d",parallel,first);
  $finish;
end
endmodule
"""
(work / "check.sv").write_text(bench)
sources = sorted((project / "Fabric").glob("*.v"))
for tile in "W_IO RAM_IO LUT4AB N_term_single S_term_single N_term_RAM_IO S_term_RAM_IO".split():
    sources += sorted((project / "Tile" / tile).glob("*.v"))
sources = [p for p in sources if p.name != "BlockRAM_1KB.v"
           and p.parts[-2:] != ("RAM_IO", "Config_access.v")]
if gates:
    sources = [work / "cells.v", *netlists]
print("Checking", "routed netlist" if gates else "generated RTL", flush=True)
subprocess.run(["iverilog", "-g2012", "-s", "tb", "-o", work / "check",
                work / "check.sv", *sources], check=True)
# Start each single-frame pattern from power-up. Partially overwriting an
# arbitrary live configuration can form oscillatory combinational feedback.
# Also check back-to-back complementary writes using the full strobe mask.
for args in (["+pattern=0"], ["+pattern=1"], []):
    subprocess.run(["vvp", work / "check", *args], timeout=60, check=True)
