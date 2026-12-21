// Simulation-only. All events refer to the PLE clock.
// Count one first lookup per line transaction, never the retry after FILL.
`define CACHE ae350_bus_tb.dut.u_soc.u_ple.u_cache
    // The simulator (Verilator 5.050) cannot resolve cross-module enum references on
    // parameterized instances. Encodings match state_t in both versions.
    localparam logic [4:0] C_IDLE=1, C_LOOKUP=6, C_RESPONSE=9,
        C_WRITE_REQ=10, C_WRITE_WAIT=11, C_READ_REQ=12, C_READ_WAIT=13;
    wire [31:0] NP = ae350_bus_tb.PES;
    integer accesses, misses, conflicts, other_line, requests, peak, max_words;
    integer fetch_wait, state_wait, temp_wait, port_wait, mixed_wait, other_wait;
    integer refill_wait, victim_wait, dirty_misses, cache_cycles;
    integer stall_base;
    time reload_ns, command_start;
    bit retry_lookup;

    task automatic profile_start;
        accesses=0; misses=0; conflicts=0; other_line=0;
        requests=0; peak=0; max_words=0; cache_cycles=0;
        fetch_wait=0; state_wait=0; temp_wait=0; port_wait=0; mixed_wait=0; other_wait=0;
        refill_wait=0; victim_wait=0; dirty_misses=0;
        reload_ns=0;
        stall_base=`ENGINE.stalls;
    endtask

    always @(posedge ae350_bus_tb.dut.u_soc.engine_clk) begin : monitor_cache
        integer count;
        bit [7:0] words;
        bit [2:0] kinds;
        if (`CACHE.state == C_IDLE) retry_lookup=0;
        if (`CACHE.state == C_LOOKUP && !retry_lookup) begin
            retry_lookup=1;
            accesses++;
            if (!`CACHE.hit) begin
                misses++;
                if (`CACHE.dirty) dirty_misses++;
            end
        end
        if (`CACHE.state == C_READ_REQ || `CACHE.state == C_READ_WAIT) refill_wait++;
        if (`CACHE.state == C_WRITE_REQ || `CACHE.state == C_WRITE_WAIT) victim_wait++;
        if (`CACHE.state != C_IDLE) cache_cycles++;
        if (`CACHE.state == C_RESPONSE) begin
            count = `CACHE.scalar ? 1 : $countones(`CACHE.lane_ready);
            requests += count;
            if (count > peak) peak=count;
            words='0;
            for (int i=0; i<NP; i++) begin
                if (`CACHE.lane_ready[i]) words[`CACHE.address[i][2:0]]=1;
                // Deferred lane-dispatches. A later retry may defer it again.
                if (`CACHE.active[i] && !`CACHE.lane_ready[i]) begin
                    if (`CACHE.address[i][21:3] == `CACHE.line) conflicts++;
                    else other_line++;
                end
            end
            if ($countones(words)>max_words) max_words=$countones(words);
        end
        if ((`ENGINE.busy || `ENGINE.dma_busy) &&
            ((`ENGINE.mem_valid && !`ENGINE.mem_done) ||
             (`ENGINE.bundle_memory && !`ENGINE.bundle_memory_done))) begin
            // Non-overlapping attribution. Priming and drain have no live lanes.
            kinds=0;
            for (int i=0; i<NP; i++) if (`ENGINE.lane_valid[i]) begin
                case (`ENGINE.lane_addr[32*i+12 +: 12])
                    12'h131: kinds[0]=1; // 0x131000 .. 0x131fff
                    default: if (`ENGINE.lane_addr[32*i+9 +: 15]==15'h994)
                                 kinds[1]=1; // 0x132800 .. 0x1329ff
                             else kinds[2]=1;
                endcase
            end
            if (`ENGINE.phase==`ENGINE.FETCH_TAG || `ENGINE.phase==`ENGINE.FETCH_CODE)
                fetch_wait++;
            else case (kinds)
                1: state_wait++;
                2: temp_wait++;
                4: port_wait++;
                0: other_wait++;
                default: mixed_wait++;
            endcase
        end
    end

    task automatic profile_end(input integer tick);
        if (tick>=0) begin
            if (`ENGINE.stalls-stall_base != fetch_wait+state_wait+temp_wait+port_wait+mixed_wait+other_wait)
                $fatal(1, "Incomplete stall accounting");
            $display("UPLOAD %0d %0d",tick,reload_ns);
            $display("CACHE %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d",
                tick,`ENGINE.stalls-stall_base,accesses,misses,dirty_misses,requests,peak,max_words,
                conflicts,other_line,cache_cycles,refill_wait,victim_wait,fetch_wait,state_wait,
                temp_wait,port_wait,mixed_wait,other_wait);
        end
    endtask
`undef CACHE
