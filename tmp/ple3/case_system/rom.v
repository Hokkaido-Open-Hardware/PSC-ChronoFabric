module program_rom(input [31:0] addr, output reg [31:0] insn);always @* case(addr)
0: insn = 32'h04000293;
1: insn = 32'h00000313;
2: insn = 32'h00128293;
3: insn = 32'h07f2f293;
4: insn = 32'h00532023;
5: insn = 32'h00032383;
6: insn = 32'h10702023;
7: insn = 32'h00430313;
8: insn = 32'h03f37313;
9: insn = 32'h00800e13;
10: insn = 32'hfffe0e13;
11: insn = 32'hfe0e1ee3;
12: insn = 32'hfd9ff06f;
default: insn=32'h13; endcase endmodule