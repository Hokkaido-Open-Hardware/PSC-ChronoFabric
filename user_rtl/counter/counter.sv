module counter #(parameter WIDTH = 8)(
    input clk, rst, en, output reg [WIDTH-1:0] count
);
    always @(posedge clk)
        if (rst) count <= 0;
        else if (en) count <= count + 1'b1;
endmodule
