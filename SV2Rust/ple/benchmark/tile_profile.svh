// Passive tile benchmark counters for the existing CPU_V1/PLE testbench.
int unsigned starts, code_writes, ihit, imiss, dhit, dmiss, phit, pmiss;
int unsigned mmio, dram, ple_dram, alu_begin, tile_runs;
wire [PE_COUNT-1:0] conflicting_lanes;
int unsigned conflicts;
int unsigned ple_clocks, ple_begin, cpu_kernel_begin, cpu_kernel_end, kernel_stamp, kernel_clocks;
bit measuring, track_cpu, scalar_pending;
bit [PE_COUNT-1:0] lane_pending;
initial track_cpu = $value$plusargs("KERNEL_BEGIN=%h", cpu_kernel_begin) &&
                    $value$plusargs("KERNEL_END=%h", cpu_kernel_end);

always @(posedge clock) if (reset_n) begin
    if (dut.ple_valid && dut.ple_ready && dut.ple_rw && dut.ple_addr[7:0] == 44)
        code_writes++;
    if (dut.u_core.u_inst_engine.u_inst_unit.commit.valid &&
        dut.u_core.u_inst_engine.u_inst_unit.commit.pc == begin_pc) begin
        measuring = 1;
        starts = 0;
        ihit = 0;
        imiss = 0;
        dhit = 0;
        dmiss = 0;
        phit = 0;
        pmiss = 0;
        mmio = 0;
        dram = 0;
        ple_dram = 0;
        conflicts = 0;
        tile_runs = 0;
        alu_begin = dut.sdram_ple.u_ple.active;
        kernel_clocks = 0;
        ple_begin = dut.sdram_ple.u_ple.cycles;
    end
    if (dut.u_core.u_inst_engine.u_inst_unit.commit.valid &&
        dut.u_core.u_inst_engine.u_inst_unit.commit.pc == end_pc) begin
        measuring = 0;
        ple_clocks = dut.sdram_ple.u_ple.cycles - ple_begin;
        $display("TILE %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d",
            starts, code_writes, ple_clocks, kernel_clocks, ihit, imiss, dhit, dmiss, phit, pmiss,
            mmio, dram, ple_dram, conflicts, dut.sdram_ple.u_ple.active - alu_begin, tile_runs);
    end
    if (measuring) begin
        if (dut.ple_valid && dut.ple_ready) begin
            mmio++;
            if (dut.ple_rw && (dut.ple_addr[7:0] == 20 || dut.ple_addr[7:0] == 248)) starts++;
        end
        dram += int'(rd_active && rready) + int'(wvalid && !bvalid && wr_active);
        if (dut.ple_axi_ready) ple_dram++;
        if (|conflicting_lanes) conflicts++;
        if (dut.sdram_ple.u_ple.dma_launch) tile_runs++;
        if (dut.program_cache_hit_pulse) ihit++;
        if (dut.program_cache_miss_pulse) imiss++;
        if (dut.data_cache_hit_pulse) dhit++;
        if (dut.data_cache_miss_pulse) dmiss++;
        if (track_cpu && dut.u_core.u_inst_engine.u_inst_unit.commit.valid) begin
            if (dut.u_core.u_inst_engine.u_inst_unit.commit.pc == cpu_kernel_begin) kernel_stamp = cycle;
            if (dut.u_core.u_inst_engine.u_inst_unit.commit.pc == cpu_kernel_end) kernel_clocks += cycle - kernel_stamp;
        end
    end
end

if (PE_COUNT == 1) begin : tile_scalar_cache
    `define TILE_CACHE dut.sdram_ple.private_cache.single.u_cache
    assign conflicting_lanes = 0;
    localparam [3:0] LOOKUP = 1;
    always @(posedge clock) if (measuring && `TILE_CACHE.state == LOOKUP) begin
        if (`TILE_CACHE.hit) phit++;
        else pmiss++;
    end
    `undef TILE_CACHE
end else begin : tile_banked_cache
    `define TILE_CACHE dut.sdram_ple.private_cache.banked.u_cache
    for (genvar lane = 0; lane < PE_COUNT; lane++) begin : conflict
        assign conflicting_lanes[lane] = `TILE_CACHE.idle && !`TILE_CACHE.valid &&
            `TILE_CACHE.request_hit[lane] && (|`TILE_CACHE.request_port[lane].earlier_request);
    end
    always @(posedge clock) if (reset_n) begin
        if (measuring && `TILE_CACHE.valid && !scalar_pending) begin
            if (`TILE_CACHE.scalar_hit) phit++;
            else pmiss++;
        end
        scalar_pending = `TILE_CACHE.valid && !`TILE_CACHE.ready;
        for (int i = 0; i < PE_COUNT; i++) begin
            if (measuring && `TILE_CACHE.lane_valid[i] && !lane_pending[i]) begin
                if (`TILE_CACHE.request_hit[i]) phit++;
                else pmiss++;
            end
            lane_pending[i] = `TILE_CACHE.lane_valid[i] && !`TILE_CACHE.lane_ready[i];
        end
    end
    `undef TILE_CACHE
end
