`timescale 1ns/1ps
// Replay the exact MMIO and memory responses of the existing SDRAM bench.
module ple_check #(parameter LANES = 1, parameter WAYS = 0);
    sdram_test #(.PE_COUNT(LANES), .WAYS(WAYS)) bench();
    wire ready, mem_valid, mem_write, mem_line_read;
    wire [31:0] rdata, mem_addr, mem_wdata;

    ple_group #(.LANES(LANES)) dut (
        .clock(bench.clock), .reset_n(bench.reset_n),
        .valid(bench.ple_valid), .wr(bench.ple_rw),
        .addr(bench.ple_addr[7:0]), .wdata(bench.ple_wdata),
        .mem_done(bench.ple_mem_ready), .mem_rdata(bench.ple_mem_rdata),
        .mem_rline(bench.ple_mem_rline),
        .ready, .rdata, .mem_valid, .mem_write, .mem_line_read, .mem_addr, .mem_wdata
    );
    always @(posedge bench.clock) begin
        if (bench.reset_n &&
            {ready, rdata, mem_valid, mem_write, mem_line_read, mem_addr, mem_wdata} !==
            {bench.ple_ready, bench.ple_rdata, bench.ple_mem_valid, bench.ple_mem_rw,
             bench.u_ple.mem_line_read, bench.ple_mem_addr, bench.ple_mem_wdata})
            $fatal(1, "PLE wrapper interface mismatch at %t", $time);
    end
endmodule
