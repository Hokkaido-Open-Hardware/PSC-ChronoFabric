`timescale 1ns/1ps

// PSC-side endpoint of the AE350 EXTS bridge. All ports use the DDR user clock.
module PSC_AE350_PLE #(
    parameter integer PE_COUNT = 8,
    parameter integer CACHE_KIB = 64,
    parameter [31:0] BASE = 32'h0012_0000,
    parameter TILE_DMA = 0
) (
    input wire clock, reset_n,
    input wire valid, wr,
    input wire [8:0] addr,
    input wire [31:0] wdata,
    output wire ready, irq,
    output wire [31:0] rdata,
    output wire axi_valid, axi_write,
    output wire [31:0] axi_addr,
    output wire [255:0] axi_wdata,
    input wire axi_ready,
    input wire [255:0] axi_rdata
);
    wire reg_ready, quiescent, flush_done;
    wire [31:0] reg_data;
    wire control = valid && addr == 9'h100;
    wire flush = valid && wr && addr == 9'h104;
    reg armed, pending, irq_enable;
    assign irq = pending && irq_enable;
    assign ready = reg_ready || control || flush_done || (valid && !wr && addr == 9'h104);
    assign rdata = control ? {29'd0, armed, irq_enable, pending} :
                   addr[8] ? 32'd0 : reg_data;

    // Latch completion once the entire queue drains. Host uploads and
    // cache flushes alone must never raise an execution interrupt.
    always @(posedge clock) begin
        if (!reset_n || (reg_ready && wr && addr == 12)) begin
            armed <= 0;
            pending <= 0;
            irq_enable <= 0;
        end else begin
            if (control && wr) begin
                irq_enable <= wdata[1];
                if (wdata[0]) pending <= 0;
            end
            if (reg_ready && wr && (addr == 20 || addr == 164)) armed <= 1;
            if (armed && quiescent) begin
                armed <= 0;
                pending <= 1;
            end
        end
    end

    wire mem_valid, mem_write, mem_done, line_write;
    wire [31:0] mem_addr, mem_wdata, mem_rdata;
    wire [255:0] rline, wline;
    wire [PE_COUNT-1:0] lane_valid, lane_done;
    wire lane_write;
    wire [PE_COUNT*32-1:0] lane_addr, lane_wdata, lane_rdata;

    ple_sdram #(
        .PE_COUNT(PE_COUNT), .BASE(BASE), .PARALLEL_MEM(1'b1),
        .STREAMING(PE_COUNT == 8), .TILE_DMA(TILE_DMA)
    ) u_engine (
        .clock(clock), .reset_n(reset_n),
        .valid(valid && !addr[8]), .wr(wr), .addr(addr[7:0]), .wdata(wdata),
        .ready(reg_ready), .rdata(reg_data), .quiescent(quiescent),
        .mem_valid(mem_valid), .mem_write(mem_write), .mem_addr(mem_addr),
        .mem_wdata(mem_wdata), .mem_done(mem_done), .mem_rdata(mem_rdata),
        .mem_line_read(), .mem_line_write(line_write), .mem_line_allocate(),
        .mem_wline(wline), .mem_rline(rline),
        .lane_valid(lane_valid), .lane_write(lane_write), .lane_addr(lane_addr),
        .lane_wdata(lane_wdata), .lane_done(lane_done), .lane_rdata(lane_rdata)
    );

    PSC_AE350_PLE_cache #(.CACHE_KIB(CACHE_KIB), .PE_COUNT(PE_COUNT)) u_cache (
        .clock(clock), .reset_n(reset_n),
        .valid(mem_valid), .write(mem_write), .addr(mem_addr), .wdata(mem_wdata),
        .line_write(line_write), .wline(wline), .ready(mem_done),
        .rdata(mem_rdata), .rline(rline),
        .lane_valid(lane_valid), .lane_write(lane_write), .lane_addr(lane_addr),
        .lane_wdata(lane_wdata), .lane_ready(lane_done), .lane_rdata(lane_rdata),
        .flush(flush && quiescent), .flush_done(flush_done),
        .axi_valid(axi_valid), .axi_write(axi_write), .axi_addr(axi_addr),
        .axi_wdata(axi_wdata), .axi_ready(axi_ready), .axi_rdata(axi_rdata)
    );
endmodule
