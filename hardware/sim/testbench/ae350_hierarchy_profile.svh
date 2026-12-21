// Optional chip bench instrumentation. The bins partition physical busy clocks.
integer duration[0:46], lane_ops[0:7], lane_used[0:7], op_count[0:63], op_ns[0:63];
integer packet_hits, packet_fills, temp_conflict, concurrent, l1_forward, act_base;
task automatic hierarchy_start;
    foreach (duration[i]) duration[i]=0;
    foreach (lane_ops[i]) begin lane_ops[i]=0; lane_used[i]=0; end
    foreach (op_count[i]) begin op_count[i]=0; op_ns[i]=0; end
    temp_conflict=0; concurrent=0; packet_hits=0; packet_fills=0; l1_forward=0;
    act_base=`ENGINE.active;
endtask
always @(posedge ae350_bus_tb.dut.u_soc.engine_clk) if (`ENGINE.busy || `ENGINE.dma_busy) begin
    duration[`ENGINE.phase]++;
    if (`ENGINE.phase == `ENGINE.PACKET_LOAD) begin
        if (`ENGINE.stream_replayed) packet_hits++; else packet_fills++;
    end
    if (`ENGINE.phase == `ENGINE.EXEC) begin
        if ($countones(`ENGINE.arithmetic)>concurrent) concurrent=$countones(`ENGINE.arithmetic);
        for (int j=0;j<ae350_bus_tb.PES;j++) begin
            if (`ENGINE.arithmetic[j]) lane_ops[j]++;
            if (`ENGINE.opcode[j]!=63) lane_used[j]++;
        end
    end
    if ($countones(ae350_bus_tb.dut.u_soc.u_ple.u_temp.pending)>1) temp_conflict++;
    if (`ENGINE.bundle_memory_done && !`ENGINE.stream)
        l1_forward+=$countones(`ENGINE.stream_local);
end
task automatic hierarchy_end(input integer tick, input integer busy_count);
    integer counted;
    counted=0;
    foreach(duration[i]) counted+=duration[i];
    if (counted!=busy_count) $fatal(1,"busy attribution mismatch");
    $write("DETAIL %0d %0d %0d %0d %0d %0d %0d",tick,packet_hits,packet_fills,
           temp_conflict,concurrent,l1_forward,`ENGINE.active-act_base);
    foreach(duration[i]) $write(" %0d",duration[i]);
    foreach(lane_ops[i]) $write(" %0d",lane_ops[i]);
    foreach(lane_used[i]) $write(" %0d",lane_used[i]);
    $display("");
    foreach(op_count[i]) if (op_count[i]) $display("HOST %0d %0d %0d %0d",tick,4*i,op_count[i],op_ns[i]);
endtask
