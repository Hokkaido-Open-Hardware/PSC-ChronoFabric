// 演算結果のビット幅は命令発行側で制限する。
module ple_pe (
    input  wire [5:0]  op,
    input  wire [31:0] a,
    input  wire [31:0] b,
    input  wire [31:0] c,
    output reg  [31:0] y
);

    integer i;
    reg [7:0]  byte_lane;
    reg [15:0] half_lane;
    reg [31:0] mask;

    always @* begin
        mask      = 32'hffff_ffff >> (31 - c[9:5]);
        byte_lane = 0;
        half_lane = 0;
        y         = 0;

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
            8:   y = a + b;
            9:   y = a - b;
            10:  y = a << b;
            11:  y = a >> b;
            12:  y = $signed(a) >>> b;
            13:  y = (a << b[4:0]) | (a >> ((32 - b[4:0]) % 32));
            14:  y = (a >> b[4:0]) | (a << ((32 - b[4:0]) % 32));
            15:  y = a == b;
            16:  y = a != b;
            17:  y = $signed(a) < $signed(b);
            18:  y = a < b;
            19:  y = c != 0 ? b : a;
            20:  y = (a & ~c) | (b & c);
            21:  y = a[b[3:0]];
            22:  y = (a >> c[4:0]) & mask;
            23:  y = (a & ~(mask << c[4:0])) | ((b & mask) << c[4:0]);

            24, 25, 28: for (i = 0; i < 4; i = i + 1) begin
                byte_lane = a[i * 8 +: 8];
                case (op)
                    24:  y[i * 8 +: 8] = byte_lane + b[i * 8 +: 8];
                    25:  y[i * 8 +: 8] = byte_lane - b[i * 8 +: 8];
                    28:  y[i * 8 +: 8] = (byte_lane << b[2:0]) | (byte_lane >> (8 - b[2:0]));
                endcase
            end

            26, 27, 29: for (i = 0; i < 2; i = i + 1) begin
                half_lane = a[i * 16 +: 16];
                case (op)
                    26:  y[i * 16 +: 16] = half_lane + b[i * 16 +: 16];
                    27:  y[i * 16 +: 16] = half_lane - b[i * 16 +: 16];
                    29:  y[i * 16 +: 16] = (half_lane << b[3:0]) | (half_lane >> (16 - b[3:0]));
                endcase
            end

            30:  y = {b[15:0], a[15:0]};
            31:  y = b[0] ? {16'd0, a[31:16]} : {16'd0, a[15:0]};

            32:  begin
                y[15:0] = {a[14:0], a[15]} + b[31:16];
                y[31:16] = {a[30:16], a[31]} + a[15:0];
            end

            33:  y = ^a;

            default: y = 0;
        endcase
    end

endmodule
