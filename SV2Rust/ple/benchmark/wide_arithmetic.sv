// Exercise carry, borrow, signed comparisons and nonzero high product words.
module wide_arithmetic(input clock, reset_n, input [31:0] stim,
    output [31:0] lo, hi, flags);
    reg signed [32:0] a, b;
    reg signed [63:0] product;
    wire signed [33:0] sum=$signed(a)+$signed(b), difference=$signed(a)-$signed(b);
    always @(posedge clock or negedge reset_n)
        if (!reset_n) begin
            a<=-33'sd1; b<=33'sd3; product<=0;
        end else begin
            a<={stim[0],stim}; b<=a; product<=a*b;
        end
    assign lo=product[31:0]^sum[31:0];
    assign hi=product[63:32]^difference[31:0];
    assign flags={25'b0,sum[33:32],difference[33:32],a<b,a>=b,a==b};
endmodule
