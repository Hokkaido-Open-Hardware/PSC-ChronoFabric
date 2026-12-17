`timescale 1ns/1ps

module chip_tb;
    bit clock;
    bit rst = 1;
    always #5 clock = !clock;

    PSC_ONE_Chip_sim dut (.clock, .rst, .uart_rx(1'b1), .uart_tx(),
                          .PSCONE_SCL(), .PSCONE_SDA(), .PSCONE_SW1(1'b0),
                          .PSCONE_SW2(1'b0), .led_out(), .PLE_CLK(1'b0), .PLE_GPIO());

    `define SOC dut.u_chip.u_soc
    `define CORE `SOC.u_rv_core_axi.u_core
`ifdef PSC_ENABLE_PLE
    `define HOST `SOC.u_rv_core_axi
    `define PLE `SOC.u_rv_core_axi.sdram_ple.u_ple
    `define CACHE `SOC.u_rv_core_axi.sdram_ple.private_cache.banked.u_cache
    // ple_sdram states. Keep these in the simulation monitor only.
    localparam [4:0] FETCH_TAG = 8, FETCH_CODE = 9, EXEC = 17,
                     BUNDLE_A = 24, BUNDLE_B = 25, BUNDLE_C = 26,
                     BUNDLE_STATE = 27, BUNDLE_STORE = 28;
    int unsigned first_ple_cycles, first_ple_retired;
    int unsigned host_input, host_output, between_tiles;
    int unsigned fetch_cycles, operand_cycles, store_cycles, exec_cycles, control_cycles;
    int unsigned cache_read_lines, cache_write_lines, cache_service, bank_retry;
    int unsigned mmio_in_words, mmio_out_words, mmio_starts;
    typedef enum logic [1:0] {TILE_GAP, TILE_INPUT, TILE_OUTPUT} tile_phase_t;
    tile_phase_t tile_phase;
    wire ple_mmio = `HOST.ple_valid && `HOST.ple_ready;
    wire input_start = `HOST.ple_valid && `HOST.ple_rw && `HOST.ple_addr[7:0] == 24;
`endif
    wire committed = `CORE.u_inst_engine.u_inst_unit.commit.valid;
    wire [31:0] pc = `CORE.u_inst_engine.u_inst_unit.commit.pc;
    int unsigned cycles, retired, first_cycle, first_inst, begin_pc, end_pc, max_cycles;
    int unsigned report_words, seen_words;
    bit measuring;
    string image;

    initial begin
        if (!$value$plusargs("IMAGE=%s", image) || !$value$plusargs("BEGIN=%h", begin_pc)
            || !$value$plusargs("END=%h", end_pc) || !$value$plusargs("MAX_CYCLES=%d", max_cycles)
            || !$value$plusargs("REPORT_WORDS=%d", report_words))
            $fatal(1, "missing benchmark plusarg");
        #1;
        $readmemh(image, `SOC.u_bt_rom.u_test_rom.Test_rom);
        repeat (50) @(negedge clock);
        rst = 0;
    end

    always @(posedge clock) if (`SOC.reset_n) begin
        cycles++;
        if (cycles > max_cycles || `CORE.illegal_instruction || `CORE.d_pf_event)
            $fatal(1, "CPU fault or timeout at cycle %0d pc %08x", cycles, pc);
`ifdef PSC_ENABLE_PLE
        // Classify the clock at the start of each interval. Time when the
        // host waits for a result while PLE is running is counted once.
        if (measuring) begin
            if (`PLE.busy) begin
                case (`PLE.phase)
                    FETCH_TAG, FETCH_CODE: fetch_cycles++;
                    BUNDLE_A, BUNDLE_B, BUNDLE_C, BUNDLE_STATE: operand_cycles++;
                    BUNDLE_STORE: store_cycles++;
                    EXEC: exec_cycles++;
                    default: control_cycles++;
                endcase
                if (!`CACHE.idle) cache_service++;
                if (`CACHE.idle && !`CACHE.valid && |(`CACHE.request_hit & ~`CACHE.lane_ready)) bank_retry++;
                if (`CACHE.fill) cache_read_lines++;
                if (`CACHE.axi_write && `CACHE.axi_ready) cache_write_lines++;
            end else if (input_start || tile_phase == TILE_INPUT) host_input++;
            else if (tile_phase == TILE_OUTPUT) host_output++;
            else between_tiles++;

            if (ple_mmio) begin
                case ({`HOST.ple_rw, `HOST.ple_addr[7:0]})
                    {1'b1, 8'd24}: tile_phase = TILE_INPUT;
                    {1'b1, 8'd28}: mmio_in_words++;
                    {1'b1, 8'd20}: begin tile_phase = TILE_OUTPUT; mmio_starts++; end
                    {1'b0, 8'd36}: mmio_out_words++;
                    {1'b0, 8'd16}: if (!`PLE.busy && !`PLE.queued) tile_phase = TILE_GAP;
                    default: ;
                endcase
            end
        end
`endif
        if (committed) begin
            if (pc == begin_pc) begin
                if (measuring) $fatal(1, "nested measurement window");
                measuring = 1;
                first_cycle = cycles;
                first_inst = retired;
`ifdef PSC_ENABLE_PLE
                first_ple_cycles = `PLE.cycles;
                first_ple_retired = `PLE.retired;
                tile_phase = TILE_GAP;
                host_input = 0;
                host_output = 0;
                between_tiles = 0;
                fetch_cycles = 0;
                operand_cycles = 0;
                store_cycles = 0;
                exec_cycles = 0;
                control_cycles = 0;
                cache_read_lines = 0;
                cache_write_lines = 0;
                cache_service = 0;
                bank_retry = 0;
                mmio_in_words = 0;
                mmio_out_words = 0;
                mmio_starts = 0;
`endif
            end
            if (pc == end_pc) begin
                if (!measuring) $fatal(1, "end marker without start");
                measuring = 0;
                $display("TICK %0d %0d", cycles - first_cycle, retired - first_inst);
`ifdef PSC_ENABLE_PLE
                $display("PLE %0d %0d %0d", `PLE.active_pe,
                         `PLE.cycles - first_ple_cycles, `PLE.retired - first_ple_retired);
                if (host_input + host_output + between_tiles + fetch_cycles + operand_cycles +
                    store_cycles + exec_cycles + control_cycles != cycles - first_cycle)
                    $fatal(1, "profile does not cover the measurement window");
                $display("PROFILE %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d",
                         host_input, host_output, between_tiles, fetch_cycles, operand_cycles,
                         store_cycles, exec_cycles, control_cycles, cache_read_lines, cache_write_lines,
                         cache_service, bank_retry, mmio_in_words, mmio_out_words, mmio_starts);
`endif
            end
            retired++;
        end
        if (`SOC.mmio_wready_pio && `SOC.mmio_addr == 32'h1000_1000) begin
            if (seen_words == report_words) begin
                if (`SOC.mmio_wdata != 32'hee01) $fatal(1, "missing completion word");
                $finish;
            end else begin
                if (seen_words % 3 == 0 && `SOC.mmio_wdata == 32'hfefe_dead)
                    $fatal(1, "benchmark firmware panic");
                $display("OUT %08x", `SOC.mmio_wdata);
                seen_words++;
            end
        end
    end

    `undef CORE
    `undef SOC
`ifdef PSC_ENABLE_PLE
    `undef PLE
    `undef HOST
    `undef CACHE
`endif
endmodule
