// Runs inside the AE350 EXTS bus model. Group -1 installs the image.
// Every subsequent group is one complete SV tick with checked readback.
`define ENGINE ae350_bus_tb.dut.u_soc.u_ple.u_engine
    int unsigned rd_lines, wr_lines;
    always @(posedge DDR_CLK) begin
        if (ae350_bus_tb.dut.bt_axi_arvalid && ae350_bus_tb.dut.bt_axi_arready) rd_lines <= rd_lines+1;
        if (ae350_bus_tb.dut.bt_axi_awvalid && ae350_bus_tb.dut.bt_axi_awready) wr_lines <= wr_lines+1;
    end

    task automatic run_sv_bench;
        string path;
        int fd, count, nticks, wr, offset;
        logic [31:0] value, mask, busy0, fetch0, rd0, wr0;
        time t0;
        if (!$value$plusargs("trace=%s", path)) $fatal(1,"Missing input trace");
        fd = $fopen(path, "r");
        if (!fd || $fscanf(fd,"%d",nticks) != 1 || nticks < 1) $fatal(1,"Bad trace");
        if (ae350_bus_tb.dut.u_soc.u_ple.CACHE_KIB != 64) $fatal(1,"Unexpected cache");
        io(0, PLE, 'h504c4531);
        io(0, PLE + 8, 8);
        io(0, PLE + 84, 1024);
        io(0, PLE + 88, 512);
        for (int tick = -1; tick < nticks; tick++) begin
            if ($fscanf(fd,"%d",count) != 1 || count < 1) $fatal(1,"Missing group %0d",tick);
            t0 = $time;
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
        end
        $fclose(fd);
        io(0, PLE + 72, 0);
        io(0, PLE + 56, nticks);
        $display("PASS ticks=%0d", nticks);
    endtask
`undef ENGINE
