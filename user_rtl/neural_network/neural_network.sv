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
    // The 10-bit signed range accommodates both -256 and +256.
    wire signed [9:0] x0_wide = {{2{x0[7]}}, x0};
    wire signed [9:0] x1_wide = {{2{x1[7]}}, x1};
    wire signed [9:0] sum = x0_wide + x1_wide;
    wire signed [9:0] diff = x0_wide - x1_wide;

    logic hidden_valid;
    logic [8:0] hidden_sum_pos, hidden_sum_neg;
    logic [8:0] hidden_diff_pos, hidden_diff_neg;

    function automatic [8:0] relu(input [9:0] value);
        relu = value[9] ? 9'd0 : value[8:0];
    endfunction

    // Ties (including zero inputs) select class 0. Invalid slots have zero scores.
    assign class_same_sign = score_same > score_opposite;

    always_ff @(posedge clk) begin
        if (rst) begin
            hidden_valid    <= 1'b0;
            hidden_sum_pos  <= 9'd0;
            hidden_sum_neg  <= 9'd0;
            hidden_diff_pos <= 9'd0;
            hidden_diff_neg <= 9'd0;
            out_valid       <= 1'b0;
            score_same      <= 9'd0;
            score_opposite  <= 9'd0;
        end else begin
            hidden_valid    <= in_valid;
            hidden_sum_pos  <= relu(sum);
            hidden_sum_neg  <= relu(-sum);
            hidden_diff_pos <= relu(diff);
            hidden_diff_neg <= relu(-diff);

            out_valid      <= hidden_valid;
            score_same     <= hidden_valid ? hidden_sum_pos + hidden_sum_neg : 9'd0;
            score_opposite <= hidden_valid ? hidden_diff_pos + hidden_diff_neg : 9'd0;
        end
    end
endmodule
