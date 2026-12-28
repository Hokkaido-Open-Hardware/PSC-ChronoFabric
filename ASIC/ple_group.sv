// Shared-cache interface used by the existing SDRAM testbench.
// A group has one CPU-facing MMIO port and one external memory port.
module ple_group #(parameter integer LANES = 8) (
    input wire clock, reset_n,
    input wire valid, wr,
    input wire [7:0] addr,
    input wire [31:0] wdata,
    output wire ready,
    output wire [31:0] rdata,
    output wire mem_valid, mem_write, mem_line_read,
    output wire [31:0] mem_addr, mem_wdata,
    input wire mem_done,
    input wire [31:0] mem_rdata,
    input wire [255:0] mem_rline
);
    ple_sdram #(.PE_COUNT(LANES)) engine (
        .clock, .reset_n, .valid, .wr, .addr, .wdata, .ready, .rdata,
        .mem_valid, .mem_write, .mem_addr, .mem_wdata, .mem_done,
        .mem_rdata, .mem_rline, .mem_line_read,
        .lane_done('0), .lane_rdata('0), .invalidate_l1(1'b0),
        .mem_line_write(), .mem_line_allocate(), .mem_wline(), .quiescent(),
        .lane_valid(), .lane_write(), .lane_addr(), .lane_wdata()
    );
endmodule
