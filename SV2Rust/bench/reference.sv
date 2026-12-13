module reference #(parameter LANES = 1);
    reg clk = 0, rst;
    reg [31:0] stimulus = 1;
    wire [15:0] result;
    benchmark #(.LANES(LANES)) dut(.clk, .rst, .stimulus(stimulus[15:0]), .result);
    initial begin
        for (int i = 0; i < 33; i++) begin
            rst = (i == 0);
            stimulus = stimulus * 1664525 + 1013904223;
            #1 clk = 1;
            #1 $display("%h", result);
            clk = 0;
        end
    end
endmodule
