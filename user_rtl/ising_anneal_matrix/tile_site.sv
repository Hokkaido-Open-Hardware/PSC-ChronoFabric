// SV2Rust work item for one active checkerboard site.
// old = {field[1:0], south_sign, east_sign, prng[15:0], spin}.
// neighbors = {present[N:S:W:E], signed_neighbor_spin[N:S:W:E]}.
// The four neighbor spins already include the sign of the shared bond.
module tile_site (
    input wire [20:0] old,
    input wire [7:0] neighbors,
    input wire [31:0] threshold_1_to_4,
    input wire [7:0] threshold_5,
    output wire [20:0] next_state
);
    wire q = old[0];
    wire [15:0] prng = old[16:1];
    wire [3:0] matches = neighbors[3:0] ^ {4{~q}};
    wire [3:0] present = neighbors[7:4];
    wire signed [4:0] east  = present[0] ? (matches[0] ? 5'sd1 : -5'sd1) : 5'sd0;
    wire signed [4:0] west  = present[1] ? (matches[1] ? 5'sd1 : -5'sd1) : 5'sd0;
    wire signed [4:0] south = present[2] ? (matches[2] ? 5'sd1 : -5'sd1) : 5'sd0;
    wire signed [4:0] north = present[3] ? (matches[3] ? 5'sd1 : -5'sd1) : 5'sd0;
    wire signed [4:0] field = (old[20:19] == 2'b01) ? (q ? 5'sd1 : -5'sd1) :
                              (old[20:19] == 2'b10) ? (q ? -5'sd1 : 5'sd1) : 5'sd0;
    wire signed [4:0] margin = east + west + south + north + field;
    reg [7:0] threshold;
    always_comb begin
        case (margin)
            5'sd1: threshold = threshold_1_to_4[7:0];
            5'sd2: threshold = threshold_1_to_4[15:8];
            5'sd3: threshold = threshold_1_to_4[23:16];
            5'sd4: threshold = threshold_1_to_4[31:24];
            default: threshold = threshold_5;
        endcase
    end
    wire flip = (margin <= 5'sd0) || (prng[15:8] < threshold);
    wire [15:0] random_next = {prng[14:0], prng[15] ^ prng[13] ^ prng[12] ^ prng[10]};
    assign next_state = {old[20:17], random_next, q ^ flip};
endmodule
