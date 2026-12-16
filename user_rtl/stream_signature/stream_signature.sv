// Streaming diagnostic signature. Compare signatures from two instances driven
// by the same samples and reset to spot differences in their input histories.
// Supported depths for the PLE VECTOR path are 1 through 1024 stages.
module stream_signature #(parameter integer STAGES = 512)(
    input  logic clk,
    input  logic rst,
    input  logic [15:0] sample,
    output wire  [15:0] signature
);
    wire [15:0] state_words [0:STAGES-1];
    wire [15:0] xor_tree [1:2*STAGES-1];

    for (genvar i = 0; i < STAGES; i = i + 1) begin : stage
        logic [15:0] state;
        wire  [15:0] feed;

        if (i == 0) begin : first
            assign feed = sample;
        end else begin : downstream
            assign feed = state_words[i-1];
        end

        // Use the previous tick's state to mix the incoming word into this stage.
        always_ff @(posedge clk) begin
            if (rst)
                state <= 16'd0;
            else
                state <= {state[14:0], state[15]} + feed;
        end

        assign state_words[i] = state;
        assign xor_tree[STAGES+i] = state;
    end

    // Reduce all stages with a balanced XOR tree, including non-power-of-two depths.
    for (genvar i = 1; i < STAGES; i = i + 1) begin : reduction
        assign xor_tree[i] = xor_tree[2*i] ^ xor_tree[2*i+1];
    end

    assign signature = xor_tree[1];
endmodule
