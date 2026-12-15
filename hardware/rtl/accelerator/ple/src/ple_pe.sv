// 演算結果のビット幅は命令発行側で制限する。
module ple_pe (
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
    wire [35:0] sum = {1'b0, add_a} + {1'b0, add_b} + 36'(subtract);
    wire [31:0] arithmetic = {sum[34:27], sum[25:18], sum[16:9], sum[7:0]};

    // Reverse the bit order for left shifts. Rotates draw from a second copy.
    wire left = op == 10 || op == 13 || op == 23;
    wire rotate = op == 13 || op == 14;
    wire [31:0] source = op == 23 ? b : a;
    wire [31:0] ordered, shifted;
    wire [4:0] distance = op == 22 || op == 23 ? c[4:0] : b[4:0];
    wire [31:0] fill = rotate ? ordered : {32{op == 12 && a[31]}};
    wire [31:0] right = 32'({fill, ordered} >> distance);
    for (genvar j = 0; j < 32; j++) begin : shift_bit
        assign ordered[j] = left ? source[31-j] : source[j];
        assign shifted[j] = left ? right[31-j] : right[j];
    end
    wire [31:0] mask = 32'hffff_ffff >> (5'd31 - c[9:5]);
    wire [31:0] field_mask = mask << c[4:0];

    integer i;
    always @* begin
        y = 0;
        case (op)
            41:  y = a[15:0] * b[15:0];
            0:   y = a;
            1:   y = a & b;
            2:   y = a | b;
            3:   y = a ^ b;
            4:   y = ~a;
            5:   y = a & ~b;
            6:   y = a | ~b;
            7:   y = ~(a ^ b);
            8, 9, 24, 25, 26, 27, 32: y = arithmetic;
            10, 11, 12: y = |b[31:5] ? fill : shifted;
            13, 14: y = shifted;
            15:  y[0] = a == b;
            16:  y[0] = a != b;
            17:  y[0] = a[31] != b[31] ? a[31] : !sum[35];
            18:  y[0] = !sum[35];
            19:  y = c != 0 ? b : a;
            20:  y = (a & ~c) | (b & c);
            21:  y[0] = a[{1'b0, b[3:0]}];
            22:  y = shifted & mask;
            23:  y = (a & ~field_mask) | (shifted & field_mask);
            28: for (i = 0; i < 4; i = i + 1)
                y[i*8 +: 8] = 8'({2{a[i*8 +: 8]}} >> (3'd0 - b[2:0]));
            29: for (i = 0; i < 2; i = i + 1)
                y[i*16 +: 16] = 16'({2{a[i*16 +: 16]}} >> (4'd0 - b[3:0]));
            30:  y = {b[15:0], a[15:0]};
            31:  y = b[0] ? {16'd0, a[31:16]} : {16'd0, a[15:0]};

            33:  y[0] = ^a;

            default: y = 0;
        endcase
    end

endmodule
