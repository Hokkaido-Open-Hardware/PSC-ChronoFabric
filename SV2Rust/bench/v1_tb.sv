// CPU-only memory model. Fetch and data ports share 1 MiB little-endian RAM.
module v1_tb;
    bit clock, reset_n;
    always #5 clock = !clock;
    logic preq, burst, rv, wv;
    bit prdy, drdy, wrdy;
    logic [31:0] pa, pd, ra, rd, wa, wd;
    logic [2:0] sel;
    logic [31:0] ram [0:262143];
    int unsigned remaining, word_index, cycle, retired, begin_pc, end_pc;
    int unsigned first_cycle, first_inst;
    bit measuring;
    int unsigned max_cycles;
`ifdef PSC_CAPTURE_WAVE
    string dump_file;
    initial begin
        if ($value$plusargs("DUMP_FILE=%s", dump_file)) begin
            $dumpfile(dump_file);
            $dumpvars(0);
        end
    end
`endif
    initial if (!$value$plusargs("MAX_CYCLES=%d",max_cycles)) max_cycles=20000000;
    string image;
    PSC_RV32_core dut (
        .clock, .reset_n, .cpu_stop(1'b0), .timer_irq_ext(1'b0),
        .program_mem_burst_mode(burst), .program_mem_read_valid(preq),
        .program_mem_read_ready(prdy), .program_mem_read_address(pa),
        .program_mem_read_data(pd), .program_mem_req_ready(remaining == 0),
        .data_mem_read_valid(rv), .data_mem_read_ready(drdy), .data_mem_read_address(ra),
        .data_mem_read_data(rd), .data_mem_req_ready(1'b1),
        .data_mem_write_valid(wv), .data_mem_write_ready(wrdy),
        .mem_write_address(wa), .mem_write_data(wd), .mem_write_sel(sel),
        .mmu_data_mem_read_ready(1'b0), .mmu_data_mem_read_data('0), .mmu_data_req_ready(1'b1),
        .csr_DMA_STATUS('0), .csr_SA_STATUS('0), .csr_CPU_MON_CYCLE('0)
    );
`ifdef PSC_PHASE2_OBSERVE
    `include "monitor.svh"
`else
    wire unexpected_data_fault = dut.d_pf_event;
`endif
`ifdef PSC_PLE_BENCH
    wire ple_write=wv && wa[31:8]==24'h1000b0;
    wire ple_read=rv && ra[31:8]==24'h1000b0;
    wire ple_ready, response_write;
    wire [31:0] ple_data;
    ple_bus #(.PE_COUNT(`PSC_PLE_BENCH)
`ifdef PSC_PLE_CODE_DEPTH
        ,.CODE_DEPTH(`PSC_PLE_CODE_DEPTH)
`endif
    ) engine(
        .clock,.reset_n,.valid(ple_write||ple_read),.wr(ple_write),
        .addr(ple_write ? wa[7:0] : ra[7:0]),.wdata(wd),.ready(ple_ready),.rdata(ple_data),.response_write);
`ifdef PSC_PLE_PROFILE
    `include "profile.svh"
`endif
    int unsigned command_count, blocked_cycles, group_count, max_interval, last_group;
    bit in_group, saw_command;
    int unsigned first_command, window_start;
    always @(posedge clock) if(reset_n) begin
        if(dut.u_inst_engine.u_inst_unit.commit.valid && dut.u_inst_engine.u_inst_unit.commit.pc==begin_pc) begin
            window_start=cycle;command_count=0;blocked_cycles=0;group_count=0;max_interval=0;
            saw_command=0;first_command=0;in_group=0;
        end
        if(engine.core.valid && !ple_ready) blocked_cycles++;
        if(engine.core.valid && ple_ready && engine.core.wr && engine.core.addr==20) begin
            if(!saw_command) first_command=cycle-window_start;
            saw_command=1;command_count++;
        end
        if(engine.core.busy && engine.core.stage==engine.core.EXEC && engine.core.vector_op) begin
            if(in_group && cycle-last_group>max_interval) max_interval=cycle-last_group;
            group_count++;in_group=1;last_group=cycle;
        end else in_group=0;
        if(dut.u_inst_engine.u_inst_unit.commit.valid && dut.u_inst_engine.u_inst_unit.commit.pc==end_pc)
            $display("PLE %0d %0d %0d %0d %0d %0d %0d %0d %0d",cycle,engine.core.cycles,
                engine.core.active,engine.core.accesses,command_count,blocked_cycles,first_command,group_count,max_interval);
    end
`endif
    initial begin
        if (!$value$plusargs("IMAGE=%s", image) || !$value$plusargs("BEGIN=%h", begin_pc)
            || !$value$plusargs("END=%h", end_pc)) $fatal;
        $readmemh(image, ram);
        repeat (5) @(posedge clock);
        #1 reset_n = 1;
    end
    always @(negedge clock) if (reset_n) begin
        prdy = 0;
        if (preq && remaining == 0) begin
            remaining = burst ? 8 : 1;
            word_index = pa >> 2;
        end
        if (remaining != 0) begin
            if (word_index >= $size(ram)) $fatal;
            pd = ram[word_index++];
            remaining--;
            prdy = 1;
        end
        drdy = rv;
        if (rv) begin
            `ifdef PSC_PLE_BENCH
            if(ple_read) begin drdy=ple_ready;rd=ple_data;end else
            `endif
            begin
            if (ra >= 'h100000) $fatal;
            rd = ram[ra >> 2];
            end
        end
        `ifdef PSC_PLE_BENCH
        if(ple_ready && !response_write) begin drdy=1; rd=ple_data;end
        `endif
        wrdy = wv;
        `ifdef PSC_PLE_BENCH
        if(ple_ready && response_write) wrdy=1;
        `endif
        if (wv) begin
`ifdef PSC_PHASE2_OBSERVE
            observe_write();
`endif
            `ifdef PSC_PLE_BENCH
            if(ple_write) wrdy=ple_ready; else
            `endif
            case (wa)
                'h100000: $display("OUT %08x", wd);
                'h100004: $finish;
                'h100008: $display("SIZE %0d", wd);
                default: begin
                    if (wa >= 'h100000) $fatal;
                    case (sel)
                        0: ram[wa >> 2][wa[1:0]*8+:8] = wd[7:0];
                        1: ram[wa >> 2][wa[1]*16+:16] = wd[15:0];
                        2: ram[wa >> 2] = wd;
                        default: $fatal;
                    endcase
                end
            endcase
        end
    end
    always @(posedge clock) if (reset_n) begin
        cycle++;
`ifdef PSC_PHASE2_OBSERVE
        observe_cycle();
`endif
        if (cycle > max_cycles || dut.illegal_instruction || unexpected_data_fault) $fatal;
        if (dut.u_inst_engine.u_inst_unit.commit.valid) begin
            if (dut.u_inst_engine.u_inst_unit.commit.pc == begin_pc) begin
                if (measuring) $fatal;
                measuring = 1;
                first_cycle = cycle;
                first_inst = retired;
            end
            if (dut.u_inst_engine.u_inst_unit.commit.pc == end_pc) begin
                if (!measuring) $fatal;
                measuring = 0;
                $display("TICK %0d %0d", cycle-first_cycle, retired-first_inst);
            end
            retired++;
        end
    end
endmodule
