// 8-bit grayscale image processing with four pipeline stages.
// Each lane accepts and produces one 8-bit pixel per enabled clock.
// Packed buses place lane 0 in the least significant byte.
module image_processor #(
    parameter integer LANES = 4
)(
    input  wire clk,
    input  wire rst,
    input  wire en,
    input  wire [LANES-1:0] in_valid,
    input  wire [LANES*8-1:0] rgb_in,
    input  wire [7:0] threshold,
    input  wire [7:0] gain,       // unsigned Q4.4, with 16 as unity
    input  wire [1:0] mode,       // pass-through, brightness, edge, threshold
    output wire [LANES-1:0] out_valid,
    output wire [LANES*8-1:0] rgb_out
);
    genvar i;
    generate for (i = 0; i < LANES; i = i + 1) begin : lane
        wire [7:0] pixel_in = rgb_in[i*8 +: 8];

        reg [7:0] pixel1, pixel2, pixel3, pixel4;
        reg [7:0] gain1, th1, th2, th3;
        reg [1:0] mode1, mode2, mode3;
        reg v1, v2, v3, v4;
        reg [15:0] scaled2;
        reg [7:0] gray3, edge3, prev_gray;

        wire [7:0] gray2 = (scaled2[15:12] != 0) ? 8'hff : scaled2[11:4];
        wire [7:0] edge2 = (gray2 >= prev_gray) ? gray2 - prev_gray : prev_gray - gray2;
        wire [7:0] binary3 = (gray3 >= th3) ? 8'hff : 8'h00;

        always @(posedge clk) begin
            if (rst) begin
                pixel1 <= 0;
                pixel2 <= 0;
                pixel3 <= 0;
                pixel4 <= 0;
                gain1 <= 0;
                th1 <= 0;
                th2 <= 0;
                th3 <= 0;
                mode1 <= 0;
                mode2 <= 0;
                mode3 <= 0;
                v1 <= 0;
                v2 <= 0;
                v3 <= 0;
                v4 <= 0;
                scaled2 <= 0;
                gray3 <= 0;
                edge3 <= 0;
                prev_gray <= 0;
            end else if (en) begin
                // Stage 1 captures the input pixel and its controls.
                pixel1 <= pixel_in;
                gain1 <= gain;
                th1 <= threshold;
                mode1 <= mode;
                v1 <= in_valid[i];

                // Stage 2 applies unsigned Q4.4 brightness gain.
                scaled2 <= {8'b0, pixel1} * {8'b0, gain1};
                pixel2 <= pixel1;
                th2 <= th1;
                mode2 <= mode1;
                v2 <= v1;

                // Stage 3 computes temporal difference and threshold input.
                gray3 <= gray2;
                edge3 <= edge2;
                if (v2)
                    prev_gray <= gray2;
                pixel3 <= pixel2;
                th3 <= th2;
                mode3 <= mode2;
                v3 <= v2;

                // Stage 4 selects the requested 8-bit result.
                case (mode3)
                    2'd0: pixel4 <= pixel3;
                    2'd1: pixel4 <= gray3;
                    2'd2: pixel4 <= edge3;
                    2'd3: pixel4 <= binary3;
                endcase
                v4 <= v3;
            end
        end

        assign rgb_out[i*8 +: 8] = pixel4;
        assign out_valid[i] = v4;
    end endgenerate
endmodule
