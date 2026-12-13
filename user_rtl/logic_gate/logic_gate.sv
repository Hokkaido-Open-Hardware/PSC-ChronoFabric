module logic_gate(input [7:0] a, b, output wire [23:0] y);
    assign y = {a & b, a | b, a ^ b};
endmodule
