`timescale 1ns/1ps
module v1_tb #(
    parameter integer I_TAG = 12,
    parameter integer D_TAG = 10,
    parameter integer PLE_KIB = 4,
    parameter integer PE_COUNT = 2,
    parameter TILE_DMA = 0
);
    bit clock, reset_n;
    always #5 clock = !clock;

    logic arvalid, rready, awvalid, wvalid, wlast, bready;
    logic [31:0] araddr, awaddr, wdata;
    logic [3:0] wstrb;
    logic [7:0] arlen, awlen;
    logic rd_active, wr_active, bvalid;
    logic [31:0] rd_address, wr_address;
    int unsigned rd_beat, wr_beat;
    logic [31:0] ram [0:524287];
    wire [31:0] rdata = rd_active ? ram[rd_address[20:2] + rd_beat] : 0;

    wire mmio_valid, mmio_rw;
    wire [31:0] mmio_addr, mmio_wdata;
    int unsigned max_cycles, cycle, retired, first_cycle, first_inst, begin_pc, end_pc;
    int unsigned i_misses, d_misses, ple_lines;
    string image;

    PSC_ONE_RV32_core #(
        .ICACHE_TAGLSB        (I_TAG),
        .DCACHE_TAGLSB        (D_TAG),
        .PLE_SDRAM_LANES     (PE_COUNT),
        .PLE_CACHE_KIB       (PLE_KIB),
        .PLE_TILE_DMA        (TILE_DMA),
        .MMMIO_BASK_BITS      (32'hffff_ffff),
        .UART_ADDRESS_TX      (32'h0010_0000),
        .UART_ADDRESS_RX      (32'h0010_0004),
        .UART_ADDRESS_ST      (32'h0010_0008)
    ) dut (
        .clock, .reset_n, .cpu_stop(1'b0), .timer_irq_ext(1'b0),
        .mmio_valid, .mmio_rw, .mmio_addr, .mmio_wdata,
        .mmio_rdata(32'd0), .mmio_ready(mmio_valid), .csr_DMA_STATUS(32'd0),
        .p_axi_araddr(araddr), .p_axi_arvalid(arvalid), .p_axi_arlen(arlen), .p_axi_arready(!rd_active),
        .p_axi_rdata(rdata), .p_axi_rid(1'b0), .p_axi_rresp(2'b00),
        .p_axi_rvalid(rd_active), .p_axi_rlast(rd_active && rd_beat == 7), .p_axi_rready(rready),
        .p_axi_awaddr(awaddr), .p_axi_awvalid(awvalid), .p_axi_awlen(awlen), .p_axi_awready(!wr_active && !bvalid),
        .p_axi_wdata(wdata), .p_axi_wstrb(wstrb), .p_axi_wvalid(wvalid), .p_axi_wlast(wlast), .p_axi_wready(wr_active),
        .p_axi_bid(1'b0), .p_axi_bresp(2'b00), .p_axi_bvalid(bvalid), .p_axi_bready(bready)
    );

    initial begin
        if (!$value$plusargs("IMAGE=%s", image) || !$value$plusargs("BEGIN=%h", begin_pc)
            || !$value$plusargs("END=%h", end_pc) || !$value$plusargs("MAX_CYCLES=%d", max_cycles))
            $fatal(1, "missing simulation argument");
        $readmemh(image, ram);
        repeat (5) @(posedge clock);
        #1 reset_n = 1;
    end

    always @(posedge clock) if (reset_n) begin
        cycle++;
        if (cycle > max_cycles || dut.u_core.illegal_instruction || dut.u_core.d_pf_event)
            $fatal(1, "cycle %0d, last commit %08x", cycle, dut.u_core.u_inst_engine.u_inst_unit.commit.pc);
        if (arvalid && !rd_active) begin
            if (araddr >= 32'h0020_0000 || arlen != 7) $fatal(1, "read %08x", araddr);
            rd_active <= 1;
            rd_address <= araddr;
            rd_beat <= 0;
        end else if (rd_active && rready) begin
            rd_beat <= rd_beat + 1;
            if (rd_beat == 7) rd_active <= 0;
        end
        if (awvalid && !wr_active && !bvalid) begin
            if (awaddr >= 32'h0020_0000 || awlen != 7) $fatal(1, "write %08x", awaddr);
            wr_active <= 1;
            wr_address <= awaddr;
            wr_beat <= 0;
        end
        if (wr_active && wvalid) begin
            for (int i = 0; i < 4; i++) begin
                if (wstrb[i]) ram[wr_address[20:2] + wr_beat][i*8 +: 8] <= wdata[i*8 +: 8];
            end
            if (wlast != (wr_beat == 7)) $fatal(1, "write beat %0d", wr_beat);
            wr_beat <= wr_beat + 1;
            if (wlast) begin
                wr_active <= 0;
                bvalid <= 1;
            end
        end else if (bvalid && bready) bvalid <= 0;

        if (dut.program_cache_miss_pulse) i_misses++;
        if (dut.data_cache_miss_pulse) d_misses++;
        if (dut.ple_axi_valid) ple_lines++;
        if (mmio_valid && mmio_rw) begin
            case (mmio_addr)
                'h100000: $display("OUT %08x", mmio_wdata);
                'h100004: begin
                    $display("AXI_COUNTS %0d %0d %0d", i_misses, d_misses, ple_lines);
                    $finish;
                end
                'h100008: $display("META %08x", mmio_wdata);
                default: $fatal(1, "MMIO %08x", mmio_addr);
            endcase
        end
        if (dut.u_core.u_inst_engine.u_inst_unit.commit.valid) begin
            if (dut.u_core.u_inst_engine.u_inst_unit.commit.pc == begin_pc) begin
                first_cycle = cycle;
                first_inst = retired;
            end
            if (dut.u_core.u_inst_engine.u_inst_unit.commit.pc == end_pc) begin
                $display("TICK %0d %0d", cycle-first_cycle, retired-first_inst);
                $display("PLE_CYCLES %0d", dut.sdram_ple.u_ple.cycles);
            end
            retired++;
        end
    end
endmodule
