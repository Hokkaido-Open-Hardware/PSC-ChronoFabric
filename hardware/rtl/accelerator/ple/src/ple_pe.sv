// 演算結果のビット幅は命令発行側で制限する。
module ple_pe #(
    parameter PIPELINE_SHIFT = 0,
    parameter SHORT_ISSUE = 0
)(
    input  wire        clock,
    input  wire        latch_shift,
    input  wire [5:0]  op,
    input  wire [31:0] a,
    input  wire [31:0] b,
    input  wire [31:0] c,
    output reg  [31:0] y
);

    // Chain byte carries for wide operations or restart at each lane boundary.
    wire subtract = op == 9 || op == 25 || op == 27 || op == 17 || op == 18;
    wire bytes = op == 24 || op == 25;
    wire halves = op == 26 || op == 27 || op == 32;
    wire [31:0] lhs = op == 32 ? {a[30:16], a[31], a[14:0], a[15]} : a;
    wire [31:0] rhs = (op == 32 ? {a[15:0], b[31:16]} : b) ^ {32{subtract}};
    // A separator adds 1+0 to pass carry, 0+0 to clear it, or 1+1
    // to supply the carry-in for a new subtraction lane.
    wire byte_pass = !bytes || subtract;
    wire byte_start = bytes && subtract;
    wire half_pass = !(bytes || halves) || subtract;
    wire half_start = (bytes || halves) && subtract;
    wire [34:0] add_a = {lhs[31:24], byte_pass, lhs[23:16], half_pass,
                         lhs[15:8], byte_pass, lhs[7:0]};
    wire [34:0] add_b = {rhs[31:24], byte_start, rhs[23:16], half_start,
                         rhs[15:8], byte_start, rhs[7:0]};
    // The low separator injects the subtraction carry in the same carry chain.
    wire [35:0] lhs_carry, rhs_carry;
    if (PIPELINE_SHIFT) begin : g_add_stage
        reg [35:0] x, z;
        always @(posedge clock) begin
            x <= {add_a, 1'b1};
            z <= {add_b, subtract};
        end
        assign lhs_carry = x;
        assign rhs_carry = z;
    end else begin
        assign lhs_carry = {add_a, 1'b1};
        assign rhs_carry = {add_b, subtract};
    end
    wire [36:0] sum_with_carry = {1'b0, lhs_carry} + {1'b0, rhs_carry};
    wire [35:0] sum = sum_with_carry[36:1];
    wire [31:0] arithmetic = {sum[34:27], sum[25:18], sum[16:9], sum[7:0]};

    // Reverse the bit order for left shifts. Rotates draw from a second copy.
    wire left = op == 10 || op == 13 || op == 23;
    wire rotate = op == 13 || op == 14;
    wire [31:0] source = op == 23 ? b : a;
    wire [31:0] ordered, shifted;
    wire [4:0] distance = op == 22 || op == 23 ? c[4:0] : b[4:0];
    wire [31:0] fill = rotate ? ordered : {32{op == 12 && a[31]}};
    wire [31:0] mask = 32'hffff_ffff >> (5'd31 - c[9:5]);
    wire [31:0] field_mask = mask << c[4:0];
    wire [63:0] shift_data;
    wire [4:0] shift_distance;
    wire [31:0] shift_mask, shift_field_mask;
    if (PIPELINE_SHIFT) begin : g_shift_stage
        // Separate input ordering/extension from the barrel shifter.
        reg [63:0] data_q;
        reg [4:0] distance_q;
        reg [31:0] mask_q;
        always @(posedge clock) begin
            if (latch_shift) begin
                data_q <= {fill, ordered};
                distance_q <= distance;
                mask_q <= mask;
            end
        end
        assign shift_data = data_q;
        assign shift_distance = distance_q;
        assign shift_mask = mask_q;
        assign shift_field_mask = mask_q << distance_q;
    end else begin : g_shift_direct
        assign shift_data = {fill, ordered};
        assign shift_distance = distance;
        assign shift_mask = mask;
        assign shift_field_mask = field_mask;
    end
    wire [31:0] right;
    wire [31:0] insert_mask;
    if (PIPELINE_SHIFT) begin : g_barrel_stage
        reg [31:0] right_q, insert_q;
        always @(posedge clock) begin
            right_q <= 32'(shift_data >> shift_distance);
            insert_q <= shift_field_mask;
        end
        assign right = right_q;
        assign insert_mask = insert_q;
    end else begin
        assign right = 32'(shift_data >> shift_distance);
        assign insert_mask = shift_field_mask;
    end
    reg delayed_left;
    always @(posedge clock) delayed_left <= left;
    wire last_left = SHORT_ISSUE ? delayed_left : left;
    wire [31:0] logic_result;
    reg  [3:0]  truth;
    always @* begin
        case (op[2:0])
            0: truth = 4'b1100;
            1: truth = 4'b1000;
            2: truth = 4'b1110;
            3: truth = 4'b0110;
            4: truth = 4'b0011;
            5: truth = 4'b0100;
            6: truth = 4'b1101;
            default: truth = 4'b1001;
        endcase
    end
    for (genvar j = 0; j < 32; j++) begin : shift_bit
        assign ordered[j] = left ? source[31-j] : source[j];
        assign shifted[j] = last_left ? right[31-j] : right[j];
        assign logic_result[j] = truth[{a[j], b[j]}];
    end

    // Finish wide comparisons and reductions before the result mux.
    wire [4:0] flags = {a == b, ^a, a[{1'b0, b[3:0]}], |c, |b[31:5]};
    wire [4:0] flags_y;
    if (PIPELINE_SHIFT) begin : g_flags
        reg [4:0] flags_q;
        always @(posedge clock) flags_q <= flags;
        assign flags_y = flags_q;
    end else begin
        assign flags_y = flags;
    end
    // A new slot may arrive after two cycles. Keep the final select
    // aligned with the two registered stages of the barrel and multiplier.
    reg [5:0] delayed_op;
    reg [31:0] delayed_a, delayed_b, delayed_c;
    always @(posedge clock) begin
        delayed_op <= op;
        delayed_a <= a;
        delayed_b <= b;
        delayed_c <= c;
    end
    wire [5:0] last_op = SHORT_ISSUE ? delayed_op : op;
    wire [31:0] last_a = SHORT_ISSUE ? delayed_a : a;
    wire [31:0] last_b = SHORT_ISSUE ? delayed_b : b;
    wire [31:0] last_c = SHORT_ISSUE ? delayed_c : c;
    wire [31:0] select_mask = last_op == 23 ? insert_mask : last_op == 20 ? last_c : {32{flags_y[1]}};
    wire [31:0] select_value = last_op == 23 ? shifted : last_b;
    wire [31:0] selected = (last_a & ~select_mask) | (select_value & select_mask);

    // The issuer holds op/a/b/c until EXEC. Align the independent
    // arithmetic, multiply, rotate and logic paths with the barrel stage.
    wire [31:0] rot8, rot16;
    for (genvar j=0; j<4; j++)
        assign rot8[j*8 +: 8] = 8'({2{a[j*8 +: 8]}} >> (3'd0 - b[2:0]));
    for (genvar j=0; j<2; j++)
        assign rot16[j*16 +: 16] = 16'({2{a[j*16 +: 16]}} >> (4'd0 - b[3:0]));
    wire [31:0] product = a[15:0] * b[15:0];
    wire [31:0] add_y, mul_y, logic_y, byte_y, half_y;
    wire carry_y;
    if (PIPELINE_SHIFT) begin : g_results
        reg [31:0] add_q, mul_q, logic_q, byte_q, half_q;
        // Two independent 16x8 products, then a single 24-bit addition.
        // The low eight bits cannot receive a carry from the high product.
        reg [23:0] mul_lo, mul_hi;
        reg carry_q;
        always @(posedge clock) begin
            add_q <= arithmetic;
            carry_q <= sum[35];
            mul_lo <= a[15:0] * b[7:0];
            mul_hi <= a[15:0] * b[15:8];
            mul_q <= {mul_hi + {8'd0, mul_lo[23:8]}, mul_lo[7:0]};
            logic_q <= logic_result;
            byte_q <= rot8;
            half_q <= rot16;
        end
        assign {add_y, carry_y, mul_y, logic_y, byte_y, half_y} =
               {add_q, carry_q, mul_q, logic_q, byte_q, half_q};
    end else begin
        assign {add_y, carry_y, mul_y, logic_y, byte_y, half_y} =
               {arithmetic, sum[35], product, logic_result, rot8, rot16};
    end
    always @* begin
        y = 0;
        case (last_op)
            41:  y = mul_y;
            0, 1, 2, 3, 4, 5, 6, 7: y = logic_y;
            8, 9, 24, 25, 26, 27, 32: y = add_y;
            10, 11, 12: y = flags_y[0] ? shift_data[63:32] : shifted;
            13, 14: y = shifted;
            15:  y[0] = flags_y[4];
            16:  y[0] = !flags_y[4];
            17:  y[0] = last_a[31] != last_b[31] ? last_a[31] : !carry_y;
            18:  y[0] = !carry_y;
            19, 20, 23: y = selected;
            21:  y[0] = flags_y[2];
            22:  y = shifted & shift_mask;
            28:  y = byte_y;
            29:  y = half_y;
            30:  y = {last_b[15:0], last_a[15:0]};
            31:  y = last_b[0] ? {16'd0, last_a[31:16]} : {16'd0, last_a[15:0]};

            33:  y[0] = flags_y[3];

            default: y = 0;
        endcase
    end

endmodule
