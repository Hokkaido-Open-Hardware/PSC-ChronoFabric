// PSC-FPGA practical benchmark: streaming RGB888 image processing.
// Single clock, synchronous active-high reset, no external memory.
// Each lane accepts one pixel per enabled clock. Four pipeline stages.
// Packed buses: lane 0 occupies the least significant bits.
module image_processor #(
    parameter integer LANES = 4
)(
    input  wire clk,
    input  wire rst,
    input  wire en,
    input  wire [LANES-1:0] in_valid,
    input  wire [LANES*24-1:0] rgb_in,
    input  wire [7:0] threshold,
    input  wire [7:0] gain,       // unsigned Q4.4; 16 = unity
    input  wire [1:0] mode,       // RGB, grayscale, edge, threshold
    output wire [LANES-1:0] out_valid,
    output wire [LANES*24-1:0] rgb_out
);
    genvar i;
    generate for (i=0; i<LANES; i=i+1) begin : lane
        wire [7:0] r = rgb_in[i*24+16 +: 8];
        wire [7:0] g = rgb_in[i*24+8 +: 8];
        wire [7:0] b = rgb_in[i*24 +: 8];
        reg [15:0] lum1;
        reg [23:0] rgb1, rgb2, rgb3, rgb4;
        reg [7:0] gain1, th1, th2, th3;
        reg [1:0] mode1, mode2, mode3;
        reg v1, v2, v3, v4;
        reg [15:0] scaled2;
        reg [7:0] gray3, edge3, prev_gray;
        wire [7:0] gray2 = (scaled2[15:12] != 0) ? 8'hff : scaled2[11:4];
        wire [7:0] edge2 = (gray2 >= prev_gray) ? gray2-prev_gray : prev_gray-gray2;
        wire [7:0] binary3 = (gray3 >= th3) ? 8'hff : 8'h00;
        always @(posedge clk) begin
            if (rst) begin
                lum1 <= 0; rgb1 <= 0; rgb2 <= 0; rgb3 <= 0; rgb4 <= 0;
                gain1 <= 0; th1 <= 0; th2 <= 0; th3 <= 0;
                mode1 <= 0; mode2 <= 0; mode3 <= 0;
                v1 <= 0; v2 <= 0; v3 <= 0; v4 <= 0;
                scaled2 <= 0; gray3 <= 0; edge3 <= 0; prev_gray <= 0;
            end else if (en) begin
                // Stage 1: fixed-point luminance (weights sum to 256).
                lum1 <= 16'd77 * {8'b0,r} + 16'd150 * {8'b0,g} + 16'd29 * {8'b0,b};
                rgb1 <= {r,g,b}; gain1 <= gain; th1 <= threshold; mode1 <= mode; v1 <= in_valid[i];
                // Stage 2: programmable brightness gain.
                scaled2 <= {8'b0,lum1[15:8]} * {8'b0,gain1};
                rgb2 <= rgb1; th2 <= th1; mode2 <= mode1; v2 <= v1;
                // Stage 3: saturation and temporal difference per lane.
                gray3 <= gray2; edge3 <= edge2;
                if (v2) prev_gray <= gray2;
                rgb3 <= rgb2; th3 <= th2; mode3 <= mode2; v3 <= v2;
                // Stage 4: select output representation.
                case (mode3)
                    2'd0: rgb4 <= rgb3;
                    2'd1: rgb4 <= {gray3,gray3,gray3};
                    2'd2: rgb4 <= {edge3,edge3,edge3};
                    2'd3: rgb4 <= {binary3,binary3,binary3};
                endcase
                v4 <= v3;
            end
        end
        assign rgb_out[i*24 +: 24] = rgb4;
        assign out_valid[i] = v4;
    end endgenerate
endmodule
