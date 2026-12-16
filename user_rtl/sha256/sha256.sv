// SHA-256 compression with big-endian word streaming (FIPS 180-4, section 6.2).
// The caller pads each message and sends 16 words per block, most significant
// byte first. Assert new_message with the first accepted word of a message.
// A word is accepted on a rising edge when word_valid and word_ready are high.
// After 64 round clocks, eight digest words follow, one per clock, H0 first.
// Intermediate block digests can be ignored. There is no output backpressure.
module sha256(
    input  logic clk,
    input  logic rst,
    input  logic new_message,
    input  logic word_valid,
    input  logic [31:0] word_in,
    output wire word_ready,
    output wire digest_valid,
    output logic [31:0] digest_word
);
    localparam logic [1:0] LOAD = 2'd0, ROUND = 2'd1, EMIT = 2'd2;
    localparam logic [31:0] IV0 = 32'h6a09e667, IV1 = 32'hbb67ae85,
                            IV2 = 32'h3c6ef372, IV3 = 32'ha54ff53a,
                            IV4 = 32'h510e527f, IV5 = 32'h9b05688c,
                            IV6 = 32'h1f83d9ab, IV7 = 32'h5be0cd19;

    logic [1:0] phase;
    logic [5:0] index;
    logic [31:0] hash0, hash1, hash2, hash3, hash4, hash5, hash6, hash7;
    logic [31:0] a, b, c, d, e, f, g, h;
    wire [31:0] schedule [0:15];

    function automatic [31:0] round_constant(input [5:0] round_index);
        case (round_index)
            6'd0:  round_constant = 32'h428a2f98;
            6'd1:  round_constant = 32'h71374491;
            6'd2:  round_constant = 32'hb5c0fbcf;
            6'd3:  round_constant = 32'he9b5dba5;
            6'd4:  round_constant = 32'h3956c25b;
            6'd5:  round_constant = 32'h59f111f1;
            6'd6:  round_constant = 32'h923f82a4;
            6'd7:  round_constant = 32'hab1c5ed5;
            6'd8:  round_constant = 32'hd807aa98;
            6'd9:  round_constant = 32'h12835b01;
            6'd10: round_constant = 32'h243185be;
            6'd11: round_constant = 32'h550c7dc3;
            6'd12: round_constant = 32'h72be5d74;
            6'd13: round_constant = 32'h80deb1fe;
            6'd14: round_constant = 32'h9bdc06a7;
            6'd15: round_constant = 32'hc19bf174;
            6'd16: round_constant = 32'he49b69c1;
            6'd17: round_constant = 32'hefbe4786;
            6'd18: round_constant = 32'h0fc19dc6;
            6'd19: round_constant = 32'h240ca1cc;
            6'd20: round_constant = 32'h2de92c6f;
            6'd21: round_constant = 32'h4a7484aa;
            6'd22: round_constant = 32'h5cb0a9dc;
            6'd23: round_constant = 32'h76f988da;
            6'd24: round_constant = 32'h983e5152;
            6'd25: round_constant = 32'ha831c66d;
            6'd26: round_constant = 32'hb00327c8;
            6'd27: round_constant = 32'hbf597fc7;
            6'd28: round_constant = 32'hc6e00bf3;
            6'd29: round_constant = 32'hd5a79147;
            6'd30: round_constant = 32'h06ca6351;
            6'd31: round_constant = 32'h14292967;
            6'd32: round_constant = 32'h27b70a85;
            6'd33: round_constant = 32'h2e1b2138;
            6'd34: round_constant = 32'h4d2c6dfc;
            6'd35: round_constant = 32'h53380d13;
            6'd36: round_constant = 32'h650a7354;
            6'd37: round_constant = 32'h766a0abb;
            6'd38: round_constant = 32'h81c2c92e;
            6'd39: round_constant = 32'h92722c85;
            6'd40: round_constant = 32'ha2bfe8a1;
            6'd41: round_constant = 32'ha81a664b;
            6'd42: round_constant = 32'hc24b8b70;
            6'd43: round_constant = 32'hc76c51a3;
            6'd44: round_constant = 32'hd192e819;
            6'd45: round_constant = 32'hd6990624;
            6'd46: round_constant = 32'hf40e3585;
            6'd47: round_constant = 32'h106aa070;
            6'd48: round_constant = 32'h19a4c116;
            6'd49: round_constant = 32'h1e376c08;
            6'd50: round_constant = 32'h2748774c;
            6'd51: round_constant = 32'h34b0bcb5;
            6'd52: round_constant = 32'h391c0cb3;
            6'd53: round_constant = 32'h4ed8aa4a;
            6'd54: round_constant = 32'h5b9cca4f;
            6'd55: round_constant = 32'h682e6ff3;
            6'd56: round_constant = 32'h748f82ee;
            6'd57: round_constant = 32'h78a5636f;
            6'd58: round_constant = 32'h84c87814;
            6'd59: round_constant = 32'h8cc70208;
            6'd60: round_constant = 32'h90befffa;
            6'd61: round_constant = 32'ha4506ceb;
            6'd62: round_constant = 32'hbef9a3f7;
            6'd63: round_constant = 32'hc67178f2;
            default: round_constant = 32'd0;
        endcase
    endfunction

    // The schedule holds a window W[t] through W[t+15] during round t.
    wire [31:0] w1 = schedule[1], w14 = schedule[14];
    wire [31:0] small0 = {w1[6:0], w1[31:7]} ^ {w1[17:0], w1[31:18]} ^ (w1 >> 3);
    wire [31:0] small1 = {w14[16:0], w14[31:17]} ^ {w14[18:0], w14[31:19]} ^ (w14 >> 10);
    wire [31:0] schedule_next = small1 + schedule[9] + small0 + schedule[0];
    wire accept_word = word_valid && word_ready;

    for (genvar i = 0; i < 16; i = i + 1) begin : schedule_stage
        logic [31:0] word_q;
        wire [31:0] feed;
        if (i == 15) begin : tail
            assign feed = accept_word ? word_in : schedule_next;
        end else begin : shift
            assign feed = schedule[i+1];
        end
        always_ff @(posedge clk) begin
            if (rst)
                word_q <= 32'd0;
            else if (accept_word || phase == ROUND)
                word_q <= feed;
        end
        assign schedule[i] = word_q;
    end

    wire [31:0] big0 = {a[1:0], a[31:2]} ^ {a[12:0], a[31:13]} ^ {a[21:0], a[31:22]};
    wire [31:0] big1 = {e[5:0], e[31:6]} ^ {e[10:0], e[31:11]} ^ {e[24:0], e[31:25]};
    wire [31:0] choose = (e & f) ^ (~e & g);
    wire [31:0] majority = (a & b) ^ (a & c) ^ (b & c);
    wire [31:0] t1 = h + big1 + choose + round_constant(index) + schedule[0];
    wire [31:0] t2 = big0 + majority;
    wire [31:0] next_a = t1 + t2;
    wire [31:0] next_e = d + t1;
    wire [2:0] digest_index = index[2:0];

    assign word_ready = phase == LOAD;
    assign digest_valid = phase == EMIT;
    always_comb begin
        digest_word = 32'd0;
        if (digest_valid) begin
            case (digest_index)
                3'd0: digest_word = hash0;
                3'd1: digest_word = hash1;
                3'd2: digest_word = hash2;
                3'd3: digest_word = hash3;
                3'd4: digest_word = hash4;
                3'd5: digest_word = hash5;
                3'd6: digest_word = hash6;
                3'd7: digest_word = hash7;
            endcase
        end
    end

    always_ff @(posedge clk) begin
        if (rst) begin
            phase <= LOAD;
            index <= 6'd0;
            {hash0, hash1, hash2, hash3, hash4, hash5, hash6, hash7}
                <= {IV0, IV1, IV2, IV3, IV4, IV5, IV6, IV7};
            {a, b, c, d, e, f, g, h} <= 256'd0;
        end else begin
            case (phase)
                LOAD: if (accept_word) begin
                    if (index == 6'd0 && new_message)
                        {hash0, hash1, hash2, hash3, hash4, hash5, hash6, hash7}
                            <= {IV0, IV1, IV2, IV3, IV4, IV5, IV6, IV7};
                    if (index == 6'd15) begin
                        {a, b, c, d, e, f, g, h}
                            <= {hash0, hash1, hash2, hash3, hash4, hash5, hash6, hash7};
                        index <= 6'd0;
                        phase <= ROUND;
                    end else begin
                        index <= index + 6'd1;
                    end
                end
                ROUND: begin
                    {a, b, c, d, e, f, g, h} <= {next_a, a, b, c, next_e, e, f, g};
                    // Feed forward the state after the last round.
                    if (index == 6'd63) begin
                        hash0 <= hash0 + next_a;
                        hash1 <= hash1 + a;
                        hash2 <= hash2 + b;
                        hash3 <= hash3 + c;
                        hash4 <= hash4 + next_e;
                        hash5 <= hash5 + e;
                        hash6 <= hash6 + f;
                        hash7 <= hash7 + g;
                        index <= 6'd0;
                        phase <= EMIT;
                    end else begin
                        index <= index + 6'd1;
                    end
                end
                EMIT: begin
                    if (index == 6'd7) begin
                        index <= 6'd0;
                        phase <= LOAD;
                    end else begin
                        index <= index + 6'd1;
                    end
                end
                default: begin
                    index <= 6'd0;
                    phase <= LOAD;
                end
            endcase
        end
    end
endmodule
