module parallel_counter(input clk,rst, input [3:0] en, output [31:0] y);
    for (genvar i=0;i<4;i=i+1) begin: lane
        reg [7:0] q;
        always @(posedge clk)
            if (rst) q <= 8'hfa+i;
            else if (en[i]) q <= q+1'b1;
        assign y[i*8+:8]=q;
    end
endmodule
