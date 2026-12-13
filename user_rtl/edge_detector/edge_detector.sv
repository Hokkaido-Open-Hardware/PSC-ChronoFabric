module edge_detector(input logic clk, rst, sample, output logic rise);
    logic previous;
    always_ff @(posedge clk) begin
        previous <= sample;
        if (rst) begin
            previous <= 0;
            rise <= 0;
        end else rise <= sample && !previous;
    end
endmodule
