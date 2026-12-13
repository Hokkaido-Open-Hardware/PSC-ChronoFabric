// Passive monitor, sampled on the same rising edges as the MMIO device.
wire start_window = dut.u_inst_engine.u_inst_unit.commit.valid &&
                    dut.u_inst_engine.u_inst_unit.commit.pc == begin_pc;
wire end_window = dut.u_inst_engine.u_inst_unit.commit.valid &&
                  dut.u_inst_engine.u_inst_unit.commit.pc == end_pc;
integer stamp, code_start, code_span, start_stamp, last_publication;
integer mmio, waits, issue_stall, data_requests, decoded, conflict_wait;
integer lane_cycles[0:`PSC_PLE_BENCH-1];
integer result_wait, last_result, command_stamp, setup_cycles;
integer prev_pc, prev_cursor;
bit prev_exec, prev_half;
integer peak_parallel, lanes_now, start_latency, drain;
bit observing, accepted;
always @(posedge clock) if (reset_n) begin
    stamp++;
    if (engine.core.valid && ple_ready && engine.core.wr) begin
        if (engine.core.addr == 40) code_start = stamp;
        if (engine.core.addr == 44) code_span = stamp - code_start + 1;
    end
    if (start_window) begin
        observing=1; start_stamp=stamp; accepted=0; start_latency=0;
        last_publication=0; mmio=0; waits=0; decoded=0; peak_parallel=0;
        issue_stall=0; data_requests=0; conflict_wait=0; result_wait=0;
        last_result=0; command_stamp=0; setup_cycles=0; prev_exec=0;
        foreach (lane_cycles[i]) lane_cycles[i]=0;
    end
    if (end_window) begin
`ifdef PSC_PIPE_COUNTERS
        $display("PIPE %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d",
            engine.core.fetch_cycles,engine.core.exec_cycles,engine.core.issued,engine.core.retired,
            engine.core.stalls,engine.core.raw_stalls,engine.core.memory_stalls,
            engine.core.vector_cycles,engine.core.flushes,engine.core.active);
`endif
        observing=0;
        drain=last_publication ? stamp-last_publication : 0;
        $write("PROFILE %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d", code_span,
            decoded,mmio,waits,start_latency,drain,issue_stall,data_requests,peak_parallel,conflict_wait);
        $write(" %0d %0d %0d",result_wait,accepted ? last_result-command_stamp+1 : 0,setup_cycles);
        foreach (lane_cycles[i]) $write(" %0d",lane_cycles[i]);
        $display("");
    end
    if (observing) begin
        if (engine.core.valid) mmio++;
        if (engine.core.valid && !ple_ready) waits++;
        if (rv || wv) data_requests++;
        if (dut.u_inst_engine.u_inst_unit.id_issue.valid && !dut.u_inst_engine.u_inst_unit.issue_fire)
            issue_stall++;
        if (engine.core.valid && ple_ready && engine.core.wr && engine.core.addr==20 && !accepted) begin
            accepted=1; command_stamp=stamp; start_latency=stamp-start_stamp;
        end
        if (engine.core.valid && !engine.core.wr && engine.core.addr==36) begin
            if (ple_ready) last_result=stamp; else result_wait++;
        end
        if (engine.core.busy && engine.core.stage!=engine.core.EXEC) setup_cycles++;
        if (engine.core.busy && engine.core.stage==engine.core.EXEC) begin
            if (engine.core.bad) $fatal(1,"invalid PLE instruction");
            // A blocked memory issue retains its PC, vector element and sub-issue.
            if (prev_exec && engine.core.pc==prev_pc && engine.core.cursor==prev_cursor &&
                engine.core.second_half==prev_half &&
                (engine.core.vector_op || engine.core.op==engine.core.LD || engine.core.op==engine.core.ST || engine.core.op==engine.core.LD_NEXT))
                conflict_wait++;
            if ((!engine.core.vector_op || engine.core.cursor==0) && !engine.core.second_half) decoded++;
            if (engine.core.op==engine.core.END_OP) last_publication=stamp;
            lanes_now=0;
            foreach (lane_cycles[i]) begin
                if ((engine.core.vector_op && engine.core.cursor+i<engine.core.count) ||
                    (engine.core.pair_op && i<2) || ((engine.core.op<engine.core.IMM || engine.core.op==engine.core.MUL16) && i==0)) begin
                    lane_cycles[i]++; lanes_now++;
                end
            end
            if (lanes_now>peak_parallel) peak_parallel=lanes_now;
        end
        prev_exec=engine.core.busy && engine.core.stage==engine.core.EXEC;
        prev_pc=engine.core.pc; prev_cursor=engine.core.cursor; prev_half=engine.core.second_half;
    end
end
