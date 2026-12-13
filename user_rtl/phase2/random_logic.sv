module random_logic(input clk,rst, input [31:0] a,b, output reg [31:0] y);
    // Fixed irregular wiring and nonlinear feedback; all 32 state bits observable.
    for(genvar i=0;i<32;i=i+1) begin: bitcell
        always @(posedge clk)
            if (rst) y[i] <= i%2;
            else y[i] <= (y[(13*i+3)%32] & a[(7*i+9)%32])
                         ^ (b[(19*i+1)%32] | y[(5*i+2)%32]);
    end
endmodule
