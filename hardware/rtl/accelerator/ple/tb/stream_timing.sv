// Pin-limited timing wrapper. Register and vary the memory responses so the
// usual PLE inputs and outputs remain observable during standalone mapping.
module stream_timing #(
    parameter integer PE_COUNT = 8,
    parameter STREAMING = 0,
    parameter [6:0] FEATURES = 7'h7f,
    parameter integer CACHE_KIB = 0,
    parameter TILE_DMA = 0,
    parameter TILE_REDUCE = 1
) (
    input wire clock, reset_n,
    output reg timing_keep
);
    reg [63:0] serial;
    wire ready, req, write, done, line_read, line_write, allocate_line, quiescent;
    wire [31:0] data, addr, wdata, rdata;
    wire [255:0] rline, wline, dram_data;
    wire [PE_COUNT-1:0] lane_valid, lane_done;
    wire lane_write;
    wire [PE_COUNT*32-1:0] lane_addr, lane_wdata, lane_rdata;
    reg response;
    for (genvar i = 0; i < 8; i++) begin : rotations
        assign dram_data[32*i +: 32] = serial[(3*i) +: 32];
    end
    always @(posedge clock) begin
        if (!reset_n) serial <= 64'h1;
        else serial <= {serial[62:0], serial[63] ^ serial[62] ^ serial[60] ^ serial[59]};
    end
    ple_sdram #(.PE_COUNT(PE_COUNT), .PARALLEL_MEM(PE_COUNT > 1), .STREAMING(STREAMING),
                .STREAM_FEATURES(FEATURES), .TILE_DMA(TILE_DMA),
                .TILE_REDUCE(TILE_REDUCE)) engine (
        .invalidate_l1(1'b0),
        .clock, .reset_n, .valid(serial[63]), .wr(serial[62]), .addr(serial[47:40]),
        .wdata(serial[31:0]), .ready, .rdata(data),
        .mem_valid(req), .mem_write(write), .mem_addr(addr), .mem_wdata(wdata),
        .mem_done(done), .mem_rdata(rdata), .mem_rline(rline), .mem_line_read(line_read),
        .mem_line_write(line_write), .mem_line_allocate(allocate_line), .mem_wline(wline),
        .quiescent, .lane_valid, .lane_write, .lane_addr, .lane_wdata, .lane_done, .lane_rdata
    );
    if (CACHE_KIB == 0) begin : engine_only
        assign done = serial[42] && req;
        assign rdata = serial[36:5];
        assign rline = dram_data;
        assign lane_done = lane_valid & serial[16 +: PE_COUNT];
        assign lane_rdata = dram_data[PE_COUNT*32-1:0];
        always @(posedge clock)
            response <= ^addr ^ ^wdata ^ ^wline ^ ^lane_addr ^ ^lane_wdata ^ ^lane_valid ^
                        lane_write ^ line_read ^ line_write ^ allocate_line ^ req ^ write;
    end else if (PE_COUNT > 1) begin : banked
        wire dram_valid, dram_write, flush_done;
        wire [31:0] dram_addr;
        wire [255:0] dram_wdata;
        ple_banked_cache #(.CACHE_KIB(CACHE_KIB), .PE_COUNT(PE_COUNT), .STREAMING(STREAMING),
                           .TILE_DMA(TILE_DMA)) cache (
            .clock, .reset_n, .valid(req), .write, .addr, .wdata, .ready(done), .rdata, .rline,
            .line_write, .allocate_line, .wline,
            .lane_valid, .lane_write, .lane_addr, .lane_wdata, .lane_ready(lane_done), .lane_rdata,
            .flush(serial[40] && quiescent), .flush_done, .axi_valid(dram_valid), .axi_write(dram_write),
            .axi_addr(dram_addr), .axi_wdata(dram_wdata), .axi_ready(serial[42]), .axi_rdata(dram_data)
        );
        always @(posedge clock)
            response <= ^dram_addr ^ ^dram_wdata ^ dram_valid ^ dram_write ^ flush_done;
    end else begin : narrow
        wire dram_valid, dram_write, flush_done;
        wire [31:0] dram_addr;
        wire [255:0] dram_wdata;
        assign lane_done = '0;
        assign lane_rdata = '0;
        ple_cache #(.CACHE_KIB(CACHE_KIB), .TILE_DMA(TILE_DMA)) cache (
            .clock, .reset_n, .valid(req), .write, .addr, .wdata, .ready(done), .rdata, .rline, .line_read,
            .flush(serial[40] && quiescent), .flush_done, .axi_valid(dram_valid), .axi_write(dram_write),
            .axi_addr(dram_addr), .axi_wdata(dram_wdata), .axi_ready(serial[42]), .axi_rdata(dram_data)
        );
        always @(posedge clock)
            response <= ^dram_addr ^ ^dram_wdata ^ dram_valid ^ dram_write ^ flush_done;
    end
    always @(posedge clock) timing_keep <= ^data ^ ready ^ quiescent ^ response;
endmodule
