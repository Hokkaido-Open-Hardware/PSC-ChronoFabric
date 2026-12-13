module shift_register(input clk, rst, serial, output reg [15:0] q);
    always @(posedge clk)
        if (rst) q <= 0;
        else q <= {q[14:0], serial};
endmodule
