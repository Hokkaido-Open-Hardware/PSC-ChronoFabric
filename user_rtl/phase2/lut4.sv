module lut4(input [15:0] truth, input [3:0] idx, output y);
    assign y = truth[idx];
endmodule
