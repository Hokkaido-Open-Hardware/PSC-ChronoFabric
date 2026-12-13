module lut5(input [31:0] truth, input [4:0] idx, output y);
    assign y = truth[idx];
endmodule
