`timescale 1ns/1ps
// Use the board top directly. PSC_ONE_Chip_sim overrides CLK_FREQ to 100.
module nano_tb;
    bit clock, reset = 1;
    // Six half periods in 50 ns, with no accumulated rounding error.
    always begin
        #8333ps clock = !clock;
        #8333ps clock = !clock;
        #8334ps clock = !clock;
    end
    wire [31:0] dq, gpio;
    wire [10:0] addr;
    wire [1:0] bank;
    wire [3:0] mask;
    wire clk, cke, cs, ras, cas, we;
    PSC_ONE_Chip #(.CLK_FREQ(60), .PLE_GPIO_WIDTH(32)) chip (
        .sys_clk(clock), .sys_reset(reset), .UART_RXD(1'b1),
        .PSCONE_SW1(1'b1), .PSCONE_SW2(1'b1), .SD_D0(1'b1),
        .PSCONE_TP_PEN(1'b1), .PSCONE_TP_TDO(1'b1), .I2S_SD(1'b0),
        .PLE_CLK(1'b0), .PLE_GPIO(gpio),
        .O_sdram_clk(clk), .O_sdram_cke(cke), .O_sdram_cs_n(cs),
        .O_sdram_ras_n(ras), .O_sdram_cas_n(cas), .O_sdram_wen_n(we),
        .IO_sdram_dq(dq), .O_sdram_addr(addr), .O_sdram_ba(bank), .O_sdram_dqm(mask)
    );
    GW2AR_sdram ram(.Clk(clk), .Cke(cke), .Cs_n(cs), .Ras_n(ras),
        .Cas_n(cas), .We_n(we), .Dq(dq), .Addr(addr), .Ba(bank), .Dqm(mask));

    `define SOC chip.u_soc
    `define CPU chip.u_soc.u_rv_core_axi
    `define AXI chip.u_soc.u_rv_core_axi.shared_axi_bridge
    `define PLE chip.u_soc.u_rv_core_axi.sdram_ple.u_ple
    string work;
    initial begin
        if (!$value$plusargs("WORK=%s", work)) $fatal(1,"missing WORK");
        if (chip.CLK_FREQ != 60 || chip.PLE_PE_COUNT != 8 || chip.PLE_CACHE_KIB != 64 ||
            !`SOC.PLE_SDRAM || `PLE.PE_COUNT != 8) $fatal(1,"wrong board configuration");
        repeat (2) @(negedge clock);
        $readmemh({work,"/fw.mem"}, `SOC.u_bt_rom.u_test_rom.Test_rom);
        $readmemh({work,"/model.hex"}, ram.mem, 'h100000, 'h100000+27531);
        $readmemh({work,"/image.hex"}, ram.mem, 'h140000, 'h140000+195);
        repeat (28) @(negedge clock);
        reset = 0;
    end

    int cycles, mmio, mmio_wait, launches, wait_done, reads, writes, refresh;
    int axi_reads, axi_writes, axi_wait, line_wait, ple_lines, image_reads, model_reads;
    int outstanding, image_words, model_words;
    wire [31:0] load_addr = `CPU.data_mem_read_address;
    bit in_burst;
    wire last = (`AXI.r_fire && chip.p_axi_rlast) || `AXI.b_fire;
    wire req = chip.p_axi_arvalid || chip.p_axi_awvalid;
    wire [31:0] pc = `CPU.u_core.u_inst_engine.u_inst_unit.commit.pc;
    always @(posedge clock) if (!reset) begin
        cycles++;
        if (cycles > 12000000 || `CPU.u_core.illegal_instruction || `CPU.u_core.d_pf_event)
            $fatal(1, "fault or timeout cycle %d pc %h", cycles, pc);

        if (`CPU.data_mem_read_valid) begin
            if (load_addr >= 'h500000 && load_addr < 'h500310) begin
                if (load_addr != 'h500000 + image_words * 4) $fatal(1,"image order");
                image_words++;
            end
            if (load_addr >= 'h400000 && load_addr < 'h400000+110128) begin
                if (image_words != 196 || load_addr[1:0] != 0) $fatal(1,"model order");
                model_words++;
            end
        end
        // Count valid but unacknowledged clocks, excluding the completion edge.
        if (`CPU.ple_valid) begin
            if (`CPU.ple_ready) begin
                mmio++;
                if (`CPU.ple_rw && `CPU.ple_addr[7:0] == 164) launches++;
            end else begin
                mmio_wait++;
                if (!`CPU.ple_rw && `CPU.ple_addr[7:0] == 180) wait_done++;
            end
        end
        if (!cs && cke) case ({ras,cas,we})
            3'b101: reads++;
            3'b100: writes++;
            3'b001: refresh++;
            default: ;
        endcase
        if (`AXI.ar_fire) begin
            axi_reads++;
            if (chip.p_axi_arlen != 7) $fatal(1,"read length");
            if (chip.p_axi_araddr >= 'h500000 && chip.p_axi_araddr < 'h500310) image_reads++;
            if (chip.p_axi_araddr >= 'h400000 && chip.p_axi_araddr < 'h400000+110128) model_reads++;
        end
        if (`AXI.aw_fire) begin
            axi_writes++;
            if (chip.p_axi_awlen != 7) $fatal(1,"write length");
        end
        // The cache bridge serializes bursts. Measure address VALID up to
        // (excluding) the last data/response handshake, including backpressure.
        if (req) in_burst = 1;
        if (last) in_burst = 0;
        if (in_burst) axi_wait++;
        // Include queueing before AXI, without double counting concurrent lines.
        outstanding += int'(`AXI.i_new) + int'(`AXI.d_new) + int'(`AXI.ple_new) - int'(last);
        if (outstanding < 0) $fatal(1,"unmatched response");
        if (outstanding > 0) line_wait++;
        if (`AXI.ple_new) ple_lines++;

        // SoC PIO requests pulse once. Their ready response is a later cycle.
        if (`SOC.mmio_valid && `SOC.mmio_rw) begin
            case (`SOC.mmio_addr)
                'h10001000: begin
                    $display("STAT %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d",
                        `SOC.mmio_wdata, cycles, `PLE.cycles, `PLE.active, `PLE.stalls,
                        mmio, mmio_wait, launches, wait_done, reads, writes, refresh,
                        axi_reads, axi_writes, axi_wait, line_wait, ple_lines, image_reads, model_reads, outstanding,
                        image_words, model_words);
                    $fflush();
                    if (`SOC.mmio_wdata == 3) $finish;
                end
                'h1000c000: $display("OUT %08x", `SOC.mmio_wdata);
                default: $fatal(1,"MMIO %x", `SOC.mmio_addr);
            endcase
        end
    end
endmodule
