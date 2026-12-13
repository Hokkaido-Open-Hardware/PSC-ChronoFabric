// Each word feeds the next word on the following clock. The reduction
// makes every word observable without exposing a large parallel port.
module benchmark #(parameter LANES = 1, WIDTH = 16)(
    input clk, rst, input [WIDTH-1:0] stimulus, output [WIDTH-1:0] result
);
    for (genvar i = 0; i < LANES; i = i + 1) begin : lane
        reg [WIDTH-1:0] q;
        wire [WIDTH-1:0] feed, partial;
        if (i == 0) begin
            assign feed = stimulus;
            assign partial = q;
        end else begin
            assign feed = lane[i-1].q;
            assign partial = lane[i-1].partial ^ q;
        end
        always @(posedge clk)
            if (rst) q <= i + 1;
            else q <= {q[WIDTH-2:0], q[WIDTH-1]} + feed;
    end
    assign result = lane[LANES-1].partial;
endmodule
