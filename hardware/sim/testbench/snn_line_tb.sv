`timescale 1ns/1ps
// Factorial experiment. Both engines and both caches see the identical
// command stream, initial data and one-cycle line response. No SoC or AXI.
module snn_line_tb;
    bit clock, reset_n, valid, wr;
    always #5 clock = !clock;
    logic [7:0] addr;
    logic [31:0] wdata;
    wire ready;
    wire [31:0] rdata;
    wire mem_valid, mem_write, mem_done, line_write, allocate_line, lane_write;
    wire [31:0] mem_addr, mem_wdata, mem_rdata, axi_addr;
    wire [255:0] wline, rline, lane_addr, lane_wdata, lane_rdata, axi_wdata;
    wire [7:0] lane_valid, lane_ready;
    wire axi_valid, axi_write;
    logic axi_ready;
    logic [255:0] axi_rdata;
    logic [255:0] ram [0:16383];
    logic [255:0] expected_line [0:4095];
    localparam logic [31:0] BASE = 'h120000;
    ple_sdram #(.PE_COUNT(8), .BASE(BASE), .PARALLEL_MEM(1), .STREAMING(1)) engine (
`ifndef SNN_PRE_L1
        .invalidate_l1(1'b0),
`endif
        .clock, .reset_n, .valid, .wr, .addr, .wdata, .ready, .rdata,
        .mem_valid, .mem_write, .mem_addr, .mem_wdata, .mem_done, .mem_rdata,
        .mem_line_read(), .mem_line_write(line_write), .mem_line_allocate(allocate_line),
        .mem_wline(wline), .mem_rline(rline), .quiescent(),
        .lane_valid, .lane_write, .lane_addr, .lane_wdata, .lane_done(lane_ready), .lane_rdata
    );
`ifdef BANKED
    ple_banked_cache #(.CACHE_KIB(64), .PE_COUNT(8), .STREAMING(1), .BASE(BASE)) cache (
        .allocate_line,
`else
    PSC_AE350_PLE_cache #(.CACHE_KIB(64), .PE_COUNT(8)) cache (
`endif
        .clock, .reset_n, .valid(mem_valid), .write(mem_write), .addr(mem_addr), .wdata(mem_wdata),
        .line_write, .wline, .ready(mem_done), .rdata(mem_rdata), .rline,
        .lane_valid, .lane_write, .lane_addr, .lane_wdata, .lane_ready, .lane_rdata,
        .flush(1'b0), .flush_done(), .axi_valid, .axi_write, .axi_addr, .axi_wdata, .axi_ready, .axi_rdata
    );

    int tiles, observed, step, reads, writes;
    always @(posedge clock) begin
        axi_ready <= axi_valid;
        if (axi_valid) begin
            if (axi_addr < BASE || axi_addr >= BASE+'h60000 || axi_addr[4:0] != 0)
                $fatal(1,"Bad line address");
            if (axi_write) ram[(axi_addr-BASE)>>5] <= axi_wdata;
            else axi_rdata <= ram[(axi_addr-BASE)>>5];
            if (engine.busy) begin
                if (axi_write) writes++;
                else reads++;
            end
        end
        if (engine.stream && mem_done && line_write) begin
            if (observed >= tiles || mem_addr != (step[0] ? 'h140000 : 'h160000) + 32*observed ||
                wline !== expected_line[observed]) $fatal(1,"Mismatch at tile %0d",observed);
            observed++;
        end
    end

    initial begin
        int fd, states, steps, commands, op, offset;
        logic [31:0] value, mask, start_cycle, start_rows;
        fd = $fopen("mmio.txt","r");
        states = $fopen("states.txt","r");
        if (!fd || !states || $fscanf(fd,"%d",steps)!=1 || $fscanf(states,"%d",tiles)!=1 ||
            steps!=3 || tiles!=3125) $fatal(1,"Invalid trace");
        repeat(4) @(negedge clock);
        reset_n = 1;
        for (step=-1; step<steps; step++) begin
            for (int i=0; i<tiles; i++) begin
                if ($fscanf(states,"%h",expected_line[i])!=1) $fatal(1,"Missing state");
                if (step==-1) begin
                    ram[4096+i] = expected_line[i];
                    ram[8192+i] = 0;
                end
            end
            reads = 0;
            writes = 0;
            observed = 0;
            start_cycle = engine.cycles;
            start_rows = engine.retired;
            if ($fscanf(fd,"%d",commands)!=1) $fatal(1,"Missing trace group");
            repeat(commands) begin
                if ($fscanf(fd,"%d %d %h %h",op,offset,value,mask)!=4) $fatal(1,"Bad MMIO command");
                @(negedge clock);
                valid = 1;
                wr = op[0];
                addr = offset[7:0];
                wdata = value;
                do @(posedge clock); while (!ready);
                if (!wr && (rdata & mask)!==value) $fatal(1,"Bad MMIO response");
                @(negedge clock);
                valid = 0;
            end
            if (step>=0) begin
                if (observed!=tiles || engine.retired-start_rows!=303125) $fatal(1,"Incomplete sweep");
                $display("IDEAL %0d %0d %0d %0d",step+1,engine.cycles-start_cycle,reads,writes);
            end
        end
        $finish;
    end
    initial begin
        repeat(150000000) @(posedge clock);
        $fatal(1,"Timeout");
    end
endmodule
