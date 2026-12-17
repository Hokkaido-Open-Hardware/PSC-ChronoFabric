// Four-stage fixed-weight inference pipeline, 2 -> 16 -> 64 -> 16 -> 2.
// Input at edge n is reported at edge n+3. Each layer accepts a new sample
// every clock. Weights are deterministic signed unit weights for evaluation.
module neural_network_large #(
    parameter integer SUM_GROUP = 4
) (
    input  logic clk,
    input  logic rst,
    input  logic in_valid,
    input  logic signed [7:0] x0,
    input  logic signed [7:0] x1,
    output logic out_valid,
    output logic signed [15:0] score0,
    output logic signed [15:0] score1,
    output wire class1
);
    logic [16*8-1:0] hidden1;
    logic [64*8-1:0] hidden2;
    logic [16*8-1:0] hidden3;
    logic [2:0] valid;
    assign class1 = score1 > score0;

    function automatic weight_negative(input integer layer, neuron, tap);
        reg [31:0] pattern;
        begin
            pattern = (32'h9e3779b9 * (layer + 1)) ^
                      (32'h85ebca6b * (neuron + 1)) ^
                      (32'hc2b2ae35 * (tap + 1));
            pattern = (pattern ^ (pattern >> 16)) * 32'h7feb352d;
            pattern = (pattern ^ (pattern >> 15)) * 32'h846ca68b;
            weight_negative = pattern[31];
        end
    endfunction

    function automatic [7:0] relu_quantize(input [15:0] value, input integer shift);
        reg [15:0] scaled;
        begin
            scaled = value >> shift;
            relu_quantize = value[15] ? 8'd0 : (|scaled[15:8] ? 8'd255 : scaled[7:0]);
        end
    endfunction

    always_ff @(posedge clk) begin
        if (rst)
            {out_valid, valid} <= 4'd0;
        else
            {out_valid, valid} <= {valid, in_valid};
    end

    for (genvar layer = 0; layer < 4; layer++) begin : layers
        localparam integer INPUTS = layer == 0 ? 2 : layer == 2 ? 64 : 16;
        localparam integer OUTPUTS = layer == 1 ? 64 : layer == 3 ? 2 : 16;
        localparam integer SHIFT = layer == 0 ? 0 : layer == 1 ? 2 : 3;
        localparam integer GROUP = SUM_GROUP == 4 && INPUTS >= 4 ? 4 :
                                   SUM_GROUP >= 2 ? 2 : 1;
        localparam integer TERMS = INPUTS / GROUP;

        // All sums fit signed 16 bits, including the bias. Fixed-width
        // unsigned arithmetic preserves their two's-complement bits.
        wire [15:0] samples [0:INPUTS-1];
        for (genvar i = 0; i < INPUTS; i++) begin : input_value
            if (layer == 0) begin : external_input
                wire [7:0] value = i == 0 ? x0 : x1;
                assign samples[i] = {{8{value[7]}}, value};
            end else if (layer == 1) begin : from_hidden1
                assign samples[i] = {8'd0, hidden1[8*i +: 8]};
            end else if (layer == 2) begin : from_hidden2
                assign samples[i] = {8'd0, hidden2[8*i +: 8]};
            end else begin : from_hidden3
                assign samples[i] = {8'd0, hidden3[8*i +: 8]};
            end
        end

        // An adjacent pair has only four signed combinations. Share them
        // across all output neurons of this layer.
        wire [15:0] pair_sum [0:INPUTS/2-1], pair_diff [0:INPUTS/2-1];
        for (genvar p = 0; p < INPUTS/2; p++) begin : shared_pair
            assign pair_sum[p] = samples[2*p] + samples[2*p+1];
            assign pair_diff[p] = samples[2*p] - samples[2*p+1];
        end

        // Normalize each quartet to a positive first coefficient. Restore
        // the original sign pattern by negating the entire partial sum.
        wire [15:0] quartet [0:(INPUTS+3)/4-1][0:7];
        if (GROUP == 4) begin : shared_quartet
            for (genvar p = 0; p < INPUTS/4; p++) begin : group
                for (genvar s = 0; s < 8; s++) begin : signs
                    wire [15:0] left = (s & 1) ? pair_diff[2*p] : pair_sum[2*p];
                    wire [15:0] right = ((s >> 1) ^ (s >> 2)) & 1
                                      ? pair_diff[2*p+1] : pair_sum[2*p+1];
                    assign quartet[p][s] = (s & 2) ? left - right : left + right;
                end
            end
        end

        for (genvar n = 0; n < OUTPUTS; n++) begin : neuron
            localparam [15:0] BIAS = 16'((17*n + 11*layer) % 61 - 30);
            wire [15:0] tree [1:2*TERMS-1];
            for (genvar t = 0; t < TERMS; t++) begin : tap
                if (GROUP == 4) begin : grouped
                    localparam A_NEG = weight_negative(layer, n, 4*t);
                    localparam [2:0] SELECT = {A_NEG ^ weight_negative(layer, n, 4*t+3),
                                               A_NEG ^ weight_negative(layer, n, 4*t+2),
                                               A_NEG ^ weight_negative(layer, n, 4*t+1)};
                    wire [15:0] partial_sum = quartet[t][SELECT];
                    assign tree[TERMS+t] = A_NEG ? -partial_sum : partial_sum;
                end else if (GROUP == 2) begin : paired
                    localparam A_NEG = weight_negative(layer, n, 2*t);
                    localparam B_NEG = weight_negative(layer, n, 2*t+1);
                    wire [15:0] partial_sum = A_NEG == B_NEG ? pair_sum[t] : pair_diff[t];
                    assign tree[TERMS+t] = A_NEG ? -partial_sum : partial_sum;
                end else begin : independent
                    assign tree[TERMS+t] = weight_negative(layer, n, t) ? -samples[t] : samples[t];
                end
            end
            for (genvar t = 1; t < TERMS; t++) begin : add
                assign tree[t] = tree[2*t] + tree[2*t+1];
            end
            wire [15:0] result = tree[1] + BIAS;
            if (layer == 0) begin : stage1
                always_ff @(posedge clk)
                    hidden1[8*n +: 8] <= rst ? 8'd0 : relu_quantize(result, SHIFT);
            end else if (layer == 1) begin : stage2
                always_ff @(posedge clk)
                    hidden2[8*n +: 8] <= rst ? 8'd0 : relu_quantize(result, SHIFT);
            end else if (layer == 2) begin : stage3
                always_ff @(posedge clk)
                    hidden3[8*n +: 8] <= rst ? 8'd0 : relu_quantize(result, SHIFT);
            end else if (n == 0) begin : output0
                always_ff @(posedge clk)
                    score0 <= rst || !valid[2] ? 16'd0 : result;
            end else begin : output1
                always_ff @(posedge clk)
                    score1 <= rst || !valid[2] ? 16'd0 : result;
            end
        end
    end
endmodule
