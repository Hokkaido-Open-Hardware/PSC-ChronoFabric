// Runs inside the AE350 EXTS bus model. Group -1 installs the image.
// Every subsequent group is one complete SV tick with checked readback.
`define ENGINE ae350_bus_tb.dut.u_soc.u_ple.u_engine
    int unsigned rd_lines, wr_lines;
    always @(posedge DDR_CLK) begin
        if (ae350_bus_tb.dut.bt_axi_arvalid && ae350_bus_tb.dut.bt_axi_arready) rd_lines <= rd_lines+1;
        if (ae350_bus_tb.dut.bt_axi_awvalid && ae350_bus_tb.dut.bt_axi_awready) wr_lines <= wr_lines+1;
    end

    // Optional stream trace: tile count, initial state, then one expected
    // state per sweep. Each tile is a 256-bit little-endian DDR line.
    int tiles, observed;
    logic [31:0] destination;
    logic [255:0] expected_line [0:4095];
    always @(posedge DDR_CLK) begin
        if (tiles && `ENGINE.stream && `ENGINE.mem_done &&
            (`ENGINE.mem_line_write || (`ENGINE.phase == `ENGINE.STREAM_ZERO_CHECK &&
                                         `ENGINE.mem_rline == 0))) begin
            if (observed >= tiles || `ENGINE.mem_addr != destination + 32*observed ||
                (`ENGINE.mem_line_write ? `ENGINE.mem_wline : `ENGINE.mem_rline) !== expected_line[observed])
                $fatal(1,"Stream mismatch at address %h, tile %0d", `ENGINE.mem_addr, observed);
            observed++;
        end
    end

    task automatic run_sv_bench;
        string path;
        int fd, count, nticks, wr, offset, states;
        logic [31:0] value, mask, busy0, fetch0, rd0, wr0, skipped0, retired0;
        time t0;
        if (!$value$plusargs("trace=%s", path)) $fatal(1,"Missing input trace");
        fd = $fopen(path, "r");
        if (!fd || $fscanf(fd,"%d",nticks) != 1 || nticks < 1) $fatal(1,"Bad trace");
        if (ae350_bus_tb.dut.u_soc.u_ple.CACHE_KIB != 64) $fatal(1,"Unexpected cache");
        io(0, PLE, 'h504c4531);
        io(0, PLE + 8, 8);
        io(0, PLE + 84, 1024);
        io(0, PLE + 88, 512);
        if ($value$plusargs("stream=%s", path)) begin
            states = $fopen(path, "r");
            if (!states || $fscanf(states,"%d",tiles) != 1 || tiles < 1 || tiles > 4096)
                $fatal(1,"Bad stream trace");
            io(0, PLE + 144, 'h53545231);
            io(0, PLE + 176, 'h120000);
        end
        for (int tick = -1; tick < nticks; tick++) begin
            if ($fscanf(fd,"%d",count) != 1 || count < 1) $fatal(1,"Missing group %0d",tick);
            if (states) begin
                destination = tick[0] ? 'h140000 : 'h160000;
                observed = 0;
                for (int i=0; i<tiles; i++)
                    if ($fscanf(states,"%h",expected_line[i]) != 1)
                        $fatal(1,"Missing state for sweep %0d tile %0d",tick,i);
            end
            t0 = $time;
            if (states && tick == -1) begin
                for (int i=0; i<tiles; i++)
                    for (int j=0; j<4; j++) begin
                        mem(1, 'h140000 + 32*i + 8*j, 3, expected_line[i][64*j +: 64]);
                        mem(1, 'h160000 + 32*i + 8*j, 3, 0);
                    end
            end
            skipped0 = `ENGINE.stream_skipped;
            retired0 = `ENGINE.retired;
            busy0 = `ENGINE.cycles;
            fetch0 = `ENGINE.fetch_cycles;
            rd0 = rd_lines;
            wr0 = wr_lines;
            for (int j=0; j<count; j++) begin
                if ($fscanf(fd,"%d %d %h %h",wr,offset,value,mask) != 4)
                    $fatal(1,"Missing command at tick %0d",tick);
                io(wr[0], PLE + offset, value, 0, mask);
            end
            $display("SAMPLE %0d %0d %0d %0d %0d %0d",tick,$time-t0,
                     `ENGINE.cycles-busy0,`ENGINE.fetch_cycles-fetch0,rd_lines-rd0,wr_lines-wr0);
            if (states && tick >= 0) begin
                if (observed != tiles) $fatal(1,"Checked %0d of %0d tiles",observed,tiles);
                $display("STREAM %0d %0d %0d",tick,`ENGINE.stream_skipped-skipped0,`ENGINE.retired-retired0);
                if (tick == nticks-1 || $test$plusargs("readback")) begin
                    t0 = $time;
                    io(1, PLE + 'h104, 1);
                    for (int i=0; i<tiles; i++)
                        for (int j=0; j<4; j++)
                            mem(0, destination + 32*i + 8*j, 3, expected_line[i][64*j +: 64]);
                    $display("READBACK %0d %0d",tick,$time-t0);
                end
            end
        end
        $fclose(fd);
        io(0, PLE + 72, 0);
        if (states) $fclose(states);
        else io(0, PLE + 56, nticks);
        $display("PASS ticks=%0d", nticks);
    endtask
`undef ENGINE
