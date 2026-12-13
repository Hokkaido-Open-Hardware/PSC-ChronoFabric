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
                `ifdef PSC_VLIW
                if (engine.core.bundle ? engine.core.alu_valid[i] :
`else
                if (
`endif
                    (engine.core.vector_op && engine.core.cursor+i<engine.core.count) ||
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

`ifdef PSC_VLIW
integer packets,filled,io_cycles;
integer check_words,valid_ops,first_in,last_in,first_out,last_out;
initial if(!$value$plusargs("STATE_WORDS=%d",check_words)) check_words=0;
always @(posedge clock) if(reset_n) begin
    if(start_window) begin
        packets=0;filled=0;io_cycles=0;valid_ops=0;
        first_in=0;last_in=0;first_out=0;last_out=0;
    end
    if(engine.core.valid && ple_ready) begin
        if(engine.core.addr==24) first_in=cycle;
        if(engine.core.addr==28) last_in=cycle;
        if((engine.core.addr==32 || engine.core.addr==36) && !first_out) first_out=cycle;
        if(engine.core.addr==36) last_out=cycle;
    end
    if(engine.core.valid && ple_ready && (engine.core.addr==24 || engine.core.addr==28 ||
        engine.core.addr==32 || engine.core.addr==36)) io_cycles++;
    if(engine.core.execute && engine.core.bundle) begin
        if(!engine.core.partial) packets++;
        filled+=$countones(engine.core.slot_valid);
        valid_ops+=$countones(engine.core.slot_valid);
    end else if(engine.core.execute && engine.core.op!=engine.core.END_OP) begin
        if(engine.core.vector_op)
            valid_ops+=(engine.core.count-engine.core.cursor<`PSC_PLE_BENCH ?
                engine.core.count-engine.core.cursor : `PSC_PLE_BENCH);
        else valid_ops+=(engine.core.pair_op && `PSC_PLE_BENCH>1 ? 2 : 1);
    end
    if(end_window) $display("PACK %0d %0d %0d %0d %0d %0d %0d",packets,filled,
        io_cycles,engine.core.conflicts,valid_ops,last_in-first_in+1,last_out-first_out+1);
end
for(genvar j=0;j<`PSC_PLE_BENCH;j++) begin
    // Observe the actual published bank after tick and eval, without MMIO traffic.
    always @(posedge clock) if(end_window)
        for(integer k=j;k<check_words;k+=`PSC_PLE_BENCH)
            $display("STATE %0d %08x",k,engine.core.bank ?
                engine.core.lane[j].ram_b[k/`PSC_PLE_BENCH] : engine.core.lane[j].ram_a[k/`PSC_PLE_BENCH]);
end
`endif
