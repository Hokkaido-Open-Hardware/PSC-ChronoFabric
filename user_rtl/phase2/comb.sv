module comb(input [31:0] a,b, output [31:0] y);
    wire [31:0] m = (a ^ (b >> 5)) + {a[24:0],a[31:25]};
    assign y = ((m & b) | (~m & a)) ^ (m >> 3);
endmodule
