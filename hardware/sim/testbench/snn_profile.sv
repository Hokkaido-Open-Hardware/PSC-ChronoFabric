`timescale 1ns/1ps
// Passive PLE probe. Compile separately for the two chip benches.
`ifdef SNN_SDRAM
 `define HOST_PATH chip_tb.dut.u_chip.u_soc.u_rv_core_axi
 `define E `HOST_PATH.sdram_ple.u_ple
 `define C `HOST_PATH.sdram_ple.private_cache.banked.u_cache
 `define X `HOST_PATH.shared_axi_bridge
 bind chip_tb snn_profile probe();
`else
 `define CHIP ae350_bus_tb.dut
 `define E `CHIP.u_soc.u_ple.u_engine
 `define C `CHIP.u_soc.u_ple.u_cache
 `define X `CHIP.u_soc.u_ple_axi
 `define APP `CHIP.u_4port_ddr3_axi.u_ddr3_controller_if
 bind ae350_bus_tb snn_profile probe();
`endif

module snn_profile;
    int counts [0:63][0:7];
    int n, step, svc, prev_phase, groups, beats, grants, hits, misses;
    bit active, refill;
    wire [7:0] lanes = `E.lane_valid;
    wire [7:0] ack = `E.lane_done;
    wire ar = `X.m_axi_arvalid && `X.m_axi_arready;
    wire aw = `X.m_axi_awvalid && `X.m_axi_awready;
    wire rd = `X.m_axi_rvalid && `X.m_axi_rready;
    wire wr = `X.m_axi_wvalid && `X.m_axi_wready;
    wire b = `X.m_axi_bvalid && `X.m_axi_bready;
`ifdef SNN_SDRAM
    wire [4:0] app = 0;
`else
    wire [4:0] app = {`APP.active && `APP.state == `APP.WRITE_CMD && !`CHIP.app_en,
                      `APP.active && `APP.state == `APP.READ_CMD && !`CHIP.app_en,
                      `CHIP.app_rd_data_valid, `CHIP.app_en && `CHIP.app_cmd == 0,
                      `CHIP.app_en && `CHIP.app_cmd == 1};
`endif
    wire [13:0] events = {app, `C.axi_ready, `C.axi_valid, b, wr && `X.m_axi_wlast,
                          wr, aw, rd && `X.m_axi_rlast, rd, ar};

    always @(posedge `E.clock) begin
        if (`E.busy && `E.stream) begin
            if (!active) begin
                active = 1;
                step++;
                n = 0;
                beats = 0;
                grants = 0;
                hits = 0;
                misses = 0;
                prev_phase = -1;
                refill = 0;
                $display("CONFIG %0d %0d %0d %0d",step,`E.stream_options,`E.stream_last,`E.active_pe);
            end
            // Exclusive service buckets: engine, first access, contention,
            // local miss handling, external read, external write.
            svc = 0;
            if (prev_phase != `E.phase) groups = 0;
            prev_phase = `E.phase;
`ifdef SNN_SDRAM
            // ple_banked_cache.cache_state_t (inside a generate block).
            case (`C.state)
                3,4: svc = 4;
                1,2: svc = 5;
                7: svc = 3;
                default: begin
                    if (`C.miss) begin svc = 3; misses++; end
                    else if (`C.idle && !`C.valid && |(`C.request_hit & ~ack)) svc = 2;
                    else if (`C.valid || |lanes) svc = 1;
                end
            endcase
`else
            if (`C.state == `C.IDLE) refill = 0;
            if (`C.state == `C.LOOKUP) begin
                if (!`C.hit) begin misses++; refill = 1; end
                else if (!refill) hits++;
            end
            case (`C.state)
                `C.READ_REQ, `C.READ_WAIT: svc = 4;
                `C.WRITE_REQ, `C.WRITE_WAIT: svc = 5;
                default: begin
                    if (refill) svc = 3;
                    else if (`C.state != `C.IDLE || |lanes || `C.valid)
                        svc = groups && `E.phase != 46 ? 2 : 1;
                end
            endcase
            if (`C.state == `C.RESPONSE) begin groups++; refill = 0; end
`ifdef SNN_TEMP
            // Backing transfers take priority. Charge overlapping local
            // work to the cache, and report only unhidden TEMP cycles.
            if (`CHIP.u_soc.u_ple.u_temp.copy_active || `CHIP.u_soc.u_ple.u_temp.acquire) begin
                if (svc != 4 && svc != 5) svc = 7;
                groups = 0;
            end else if (|lanes && `C.state == `C.IDLE && !`C.valid && !(|`C.lane_valid))
                svc = 6;
`endif
`endif
            counts[`E.phase][svc]++;
            if (|ack) begin grants++; beats += $countones(ack); end
            if (ar || aw) begin
                if ((ar && (`X.m_axi_arlen != 7 || `X.m_axi_arsize != 2 || `X.m_axi_arburst != 1)) ||
                    (aw && (`X.m_axi_awlen != 7 || `X.m_axi_awsize != 2 || `X.m_axi_awburst != 1)))
                    $fatal(1,"Unexpected AXI burst");
            end
            if (|events)
                $display("BUS %0d %0d %0d %h %h %0d",step,n,`E.phase,events,`C.axi_addr,`C.axi_write);
            if (step == 1 && `E.stream_tile == 1)
                $display("WAVE %0d %0d %0d %0d %0d %h %h %h %0d %0d",n,`E.pc,`E.phase,svc,
                         `C.state,lanes,ack,events,`E.mem_valid,`E.mem_done);
`ifdef SNN_GROUP
            if (step == 1 && `E.stream_tile == 1 && `E.group_run)
                $display("GROUP %0d %0d %0d %0d %0d %0d %0d",n,`E.grouped.unit.state,
                         `E.grouped.unit.pointer,`E.grouped.unit.tile,`E.group_fire,
                         `E.group_commit,`E.group_done);
`endif
            n++;
        end else if (active) begin
            active = 0;
            $display("WINDOW %0d %0d %0d %0d %0d %0d",step,n,grants,beats,hits,misses);
            for (int p=0; p<64; p++) for (int k=0; k<8; k++) begin
                if (counts[p][k]) $display("COST %0d %0d %0d %0d",step,p,k,counts[p][k]);
                counts[p][k] = 0;
            end
        end
    end
endmodule
