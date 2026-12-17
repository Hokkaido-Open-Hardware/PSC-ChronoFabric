// Fixed-weight 2 -> 4 -> 2 neural network for two signed 8-bit inputs.
// Hidden layer: ReLU(x0 + x1), ReLU(-x0 - x1), ReLU(x0 - x1), ReLU(x1 - x0).
// Output layer sums each pair, giving scores |x0 + x1| and |x0 - x1|.
// The first score wins when both inputs are nonzero and have the same sign.
// An input accepted at edge n produces an output at edge n+1. Reset flushes the pipeline.
module neural_network(
    input  logic clk,
    input  logic rst,
    input  logic in_valid,
    input  logic signed [7:0] x0,
    input  logic signed [7:0] x1,
    output logic out_valid,
    output logic [8:0] score_same,
    output logic [8:0] score_opposite,
    output wire  class_same_sign
);
    // ReLU(a) + ReLU(-a) is |a|. The signed sum fits nine bits,
    // including -256, whose magnitude is the unsigned value 9'h100.
    wire [8:0] x0_ext = {x0[7], x0};
    wire [8:0] x1_ext = {x1[7], x1};
    wire [8:0] sum = x0_ext + x1_ext;
    wire [8:0] diff = x0_ext - x1_ext;
    wire [8:0] sum_magnitude = sum[8] ? -sum : sum;
    wire [8:0] diff_magnitude = diff[8] ? -diff : diff;

    logic [18:0] pending, published;
    assign {out_valid, score_same, score_opposite} = published;
    assign class_same_sign = score_same > score_opposite;

    always_ff @(posedge clk) begin
        if (rst) begin
            pending   <= 19'd0;
            published <= 19'd0;
        end else begin
            pending   <= in_valid ? {1'b1, sum_magnitude, diff_magnitude} : 19'd0;
            published <= pending;
        end
    end
endmodule
