module mux(input [31:0] data, input [2:0] sel, output [3:0] y);
    assign y = data[sel * 4 +: 4];
endmodule
