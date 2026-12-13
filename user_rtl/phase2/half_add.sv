module half_add(input [31:0] a,b, output [31:0] y);
    assign y[15:0] = a[15:0] + b[15:0];
    assign y[31:16] = a[31:16] + b[31:16];
endmodule
