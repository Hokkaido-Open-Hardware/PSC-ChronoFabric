// MNIST 784 -> 128 -> 64 -> 10. Single clock, synchronous active-high reset.
// LOAD: accept 196 word_valid && word_ready transfers, row-major, pixel 0
// in word_in[7:0]. No inference or model reads until the last word arrives.
//
// The host/ROM supplies one 32-bit word when model_req && model_valid.
// model_addr is a WORD index, held through stalls. Each group of four
// consecutive output neurons has four signed INT32 biases, then one word
// per input feature. Byte j (LSB first) is the INT8 weight of neuron 4*g+j.
// Layer    Base     Groups   Words/group
//   1         0       32        4+784
//   2     25216       16        4+128
//   3     27328        3        4+64   (last two lanes padded with zero)
// Total 27532 words. The model stays in data memory outside the PLE program.
//
// Integer reference: real = integer / scale. Zero points are all zero.
// Input scale 255. Weight scales 105.470932, 109.157639, 123.878479.
// Bias scale = input scale * weight scale for each layer. ReLU, round
// half up and saturate to UINT8 after shifts 10 and 8 (activation scales
// 26.264734 and 11.199204). Keep final logits as INT32 (scale 1387.340416).
// Sample all ten score_valid cycles. done pulses after the last score,
// with digit = argmax (first maximum wins). No output backpressure.
module mnist #(
    parameter integer SHIFT1 = 10,
    parameter integer SHIFT2 = 8
) (
    input  logic clk,
    input  logic rst,
    input  logic word_valid,
    input  logic [31:0] word_in,
    output wire word_ready,
    output wire model_req,
    output logic [14:0] model_addr,
    input  logic model_valid,
    input  logic [31:0] model_data,
    output wire score_valid,
    output wire [3:0] score_index,
    output wire signed [31:0] score,
    output logic done,
    output logic [3:0] digit
);
    localparam logic [2:0] LOAD = 0, BIAS = 1, MAC = 2, STORE = 3, EMIT = 4;
    localparam logic [1:0] FC1 = 0, FC2 = 1, FC3 = 2;
    logic [2:0] phase;
    logic [1:0] layer;
    logic [4:0] group_id;
    logic [9:0] index;
    logic signed [31:0] best;

    assign word_ready = !rst && phase == LOAD;
    assign model_req = !rst && (phase == BIAS || phase == MAC);
    assign score_valid = !rst && phase == EMIT;
    assign score_index = {group_id[1:0], index[1:0]};
    wire load_word = word_valid && word_ready;
    wire take = model_req && model_valid;
    wire mac_step = phase == MAC && take;
    wire [9:0] last_input = layer == FC1 ? 10'd783 :
                            layer == FC2 ? 10'd127 : 10'd63;

    // One write per accepted word or completed hidden group. No reset
    // sweep is needed: each layer fully writes its destination before use.
    logic [31:0] pixels [0:195];
    logic [31:0] hidden1 [0:31];
    logic [31:0] hidden2 [0:15];
    wire [31:0] activated;
    always_ff @(posedge clk) begin
        if (load_word)
            pixels[index[7:0]] <= word_in;
        if (!rst && phase == STORE && layer == FC1)
            hidden1[group_id] <= activated;
        if (!rst && phase == STORE && layer == FC2)
            hidden2[group_id[3:0]] <= activated;
    end

    wire [31:0] features = layer == FC1 ? pixels[index[9:2]] :
                           layer == FC2 ? hidden1[index[6:2]] : hidden2[index[5:2]];
    wire [7:0] feature = features[{index[1:0], 3'b000} +: 8];

    // Shifts are in 1..30. Round the positive magnitude as unsigned.
    wire [4:0] shift = layer == FC1 ? 5'(SHIFT1) : 5'(SHIFT2);
    wire [31:0] rounding = layer == FC1 ? (32'd1 << (SHIFT1-1)) : (32'd1 << (SHIFT2-1));
    function automatic [7:0] requant(input [31:0] acc, input [4:0] bits, input [31:0] half);
        reg [31:0] scaled;
        begin
            scaled = (acc + half) >> bits;
            requant = acc[31] ? 8'd0 : (scaled > 255 ? 8'd255 : scaled[7:0]);
        end
    endfunction

    logic [127:0] sums;
    wire [127:0] next_sums;
    mnist_mac4 step_mac(feature, model_data, sums, next_sums);
    for (genvar j = 0; j < 4; j++) begin : neuron
        wire signed [31:0] acc = sums[32*j +: 32];
        always_ff @(posedge clk) begin
            if (phase == BIAS && take && index[1:0] == j)
                sums[32*j +: 32] <= model_data;
            else if (mac_step)
                sums[32*j +: 32] <= next_sums[32*j +: 32];
        end
        assign activated[8*j +: 8] = requant(acc, shift, rounding);
    end
    assign score = !score_valid ? 32'd0 :
                   index[1:0] == 0 ? sums[31:0] :
                   index[1:0] == 1 ? sums[63:32] :
                   index[1:0] == 2 ? sums[95:64] : sums[127:96];

    always_ff @(posedge clk) begin
        if (rst) begin
            phase <= LOAD;
            layer <= FC1;
            group_id <= 0;
            index <= 0;
            model_addr <= 0;
            best <= 0;
            digit <= 0;
            done <= 0;
        end else begin
            done <= 0;
            if (take)
                model_addr <= model_addr + 1'b1;
            case (phase)
                LOAD: if (load_word) begin
                    index <= index + 1'b1;
                    if (index == 195) begin
                        index <= 0;
                        phase <= BIAS;
                    end
                end
                BIAS: if (take) begin
                    index <= index + 1'b1;
                    if (index == 3) begin
                        index <= 0;
                        phase <= MAC;
                    end
                end
                MAC: if (take) begin
                    index <= index + 1'b1;
                    if (index == last_input) begin
                        index <= 0;
                        phase <= layer == FC3 ? EMIT : STORE;
                    end
                end
                STORE: begin
                    phase <= BIAS;
                    if ((layer == FC1 && group_id == 31) ||
                        (layer == FC2 && group_id == 15)) begin
                        layer <= layer + 1'b1;
                        group_id <= 0;
                    end else
                        group_id <= group_id + 1'b1;
                end
                EMIT: begin
                    if (score_index == 0 || score > best) begin
                        best <= score;
                        digit <= score_index;
                    end
                    if (score_index == 9) begin
                        done <= 1;
                        phase <= LOAD;
                        layer <= FC1;
                        group_id <= 0;
                        model_addr <= 0;
                        index <= 0;
                    end else if (index == 3) begin
                        phase <= BIAS;
                        group_id <= group_id + 1'b1;
                        index <= 0;
                    end else
                        index <= index + 1'b1;
                end
                default: phase <= LOAD;
            endcase
        end
    end
endmodule

// One feature feeds four independent signed accumulators. Also used
// in the combinational PLE tile. 255 * -128 still fits in 16 bits.
module mnist_mac4 (
    input wire [7:0] feature,
    input wire [31:0] weights,
    input wire [127:0] sums,
    output wire [127:0] result
);
    for (genvar j = 0; j < 4; j++) begin : mac
        wire signed [7:0] weight = weights[8*j +: 8];
        wire signed [15:0] product = $signed({1'b0, feature}) * weight;
        assign result[32*j +: 32] = sums[32*j +: 32] + {{16{product[15]}}, product};
    end
endmodule
