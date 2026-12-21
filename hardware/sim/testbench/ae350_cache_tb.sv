`timescale 1ns/1ps
// Independent word scoreboard and delayed line-memory model.
// Run with BANKS=1,2,4,8. Never release a requester before its own ack.
module ae350_cache_tb #(parameter integer BANKS=8);
    bit clock, reset_n, flush, lane_write;
    always #5 clock = !clock;
    reg [7:0] lane_valid = 0;
    reg [255:0] lane_addr, lane_wdata;
    wire [7:0] lane_ready;
    wire [255:0] lane_rdata;
    wire flush_done, axi_valid, axi_write;
    wire [31:0] axi_addr;
    wire [255:0] axi_wdata;
    reg [255:0] axi_rdata;
    reg axi_ready = 0;
    wire [2:0] events;
    PSC_AE350_PLE_cache #(.WORD_BANKS(BANKS)) dut (
        .valid(1'b0), .write(1'b0), .line_write(1'b0), .addr(32'd0),
        .wdata(32'd0), .wline(256'd0), .ready(), .rdata(), .rline(), .*
    );

    // Two disjoint windows. Line 0 and 2049 share the same folded index.
    reg [255:0] backing[0:2063];
    reg [31:0] expected[0:16511];
    integer delay_count=0, reads=0, writes=0;
    reg [31:0] pending_addr;
    reg [255:0] pending_data;
    reg pending_write;
    always @(posedge clock) begin
        axi_ready <= 0;
        if (axi_valid) begin
            if (delay_count || axi_ready || axi_addr[4:0]!=0 || axi_addr[31:5]>2063)
                $fatal(1,"Invalid or overlapping AXI request");
            pending_addr <= axi_addr;
            pending_write <= axi_write;
            pending_data <= axi_wdata;
            // Keep random input generation independent of the number of
            // line requests. Exercise all eight response delays.
            delay_count <= 1 + (reads + writes) % 8;
        end else if (delay_count>0) begin
            delay_count <= delay_count-1;
            if (axi_addr !== pending_addr || axi_write !== pending_write ||
                (pending_write && axi_wdata !== pending_data))
                $fatal(1,"Unstable line request");
            if (delay_count==1) begin
                axi_ready <= 1;
                if (pending_write) begin
                    backing[pending_addr>>5] <= pending_data;
                    writes++;
                end else begin
                    axi_rdata <= backing[pending_addr>>5];
                    reads++;
                end
            end
        end
    end

    task automatic access_lanes(input bit wr, input [7:0] mask);
        integer selected[0:7];
        integer row, idx;
        reg [7:0] expected_ack;
        lane_valid=mask;
        lane_write=wr;
        while (lane_valid!=0) begin
            row=-1;
            expected_ack=0;
            for (integer b=0; b<BANKS; b++) selected[b]=-1;
            for (integer i=0; i<8; i++) if (lane_valid[i]) begin
                idx=lane_addr[32*i+:32]>>2;
                if (row<0) row=idx/8;
                if (idx/8==row) begin
                    if (selected[idx%BANKS]<0) selected[idx%BANKS]=idx;
                    expected_ack[i]=selected[idx%BANKS]==idx;
                end
            end
            do @(posedge clock); while (!lane_ready);
            if (lane_ready !== expected_ack)
                $fatal(1,"grant %h expected %h pending %h",lane_ready,expected_ack,lane_valid);
            for (integer i=0; i<8; i++) if (lane_ready[i]) begin
                idx=lane_addr[32*i+:32]>>2;
                // Ascending update order models the highest-lane winner.
                if (wr) expected[idx]=lane_wdata[32*i+:32];
                else if (lane_rdata[32*i+:32] !== expected[idx])
                    $fatal(1,"lane %d index %h data mismatch",i,idx);
            end
            @(negedge clock);
            lane_valid=lane_valid & ~expected_ack;
        end
    endtask

    task automatic drain;
        flush=1;
        do @(posedge clock); while (!flush_done);
        @(negedge clock);
        flush=0;
        for (integer i=0; i<16512; i++)
            if (backing[i/8][32*(i%8)+:32] !== expected[i])
                $fatal(1,"writeback mismatch %h",i);
    endtask

    initial #10000000 $fatal(1,"deadlock");
    initial begin
        time start;
        for (integer i=0; i<16512; i++) begin
            expected[i]=32'h53000000+i;
            backing[i/8][32*(i%8)+:32]=expected[i];
        end
        repeat(3) @(negedge clock);
        reset_n=1;
        for (integer i=0; i<8; i++) begin
            lane_addr[32*i+:32]=4*(7-i);
            lane_wdata[32*i+:32]=i+100;
        end
        access_lanes(0,255);
        // All eight words are now hot. Measure complete service intervals
        // between falling edges, including the next request's IDLE slot.
        start=$time;
        access_lanes(1,255);
        if ($time-start != 10*9*(8/BANKS)) $fatal(1,"unexpected write hit interval");
        start=$time;
        access_lanes(0,255);
        if ($time-start != 10*7*(8/BANKS)) $fatal(1,"unexpected read hit interval");
        if (reads!=1 || writes) $fatal(1,"same line refilled twice");
        lane_addr=0;
        access_lanes(1,8'had);
        access_lanes(0,255);
        // Evict dirty line zero through a partial write, then recover it.
        lane_addr={8{32'd65568}};
        access_lanes(1,1);
        lane_addr=0;
        access_lanes(0,255);
        if (reads!=3 || writes!=2) $fatal(1,"missing dirty eviction");
        drain();
        access_lanes(0,255);
        if (reads!=4) $fatal(1,"flush did not invalidate");
        // The higher lanes revisit earlier words even when a different
        // tag intervenes. Both lines map to row zero. Check both winners
        // after eviction and flush, including a deferred duplicate.
        lane_addr={32'd65572,32'd4,32'd65568,32'd0,
                   32'd65572,32'd4,32'd65568,32'd0};
        access_lanes(1,255);
        access_lanes(0,255);
        drain();
        if (expected[0]!=104 || expected[1]!=106 ||
            expected[16392]!=105 || expected[16393]!=107)
            $fatal(1,"interleaved store priority");
        for (integer k=0; k<256; k++) begin
            for (integer i=0; i<8; i++) begin
                lane_addr[32*i+:32]=4*$urandom_range(7) +
                    (k%2 ? 0 : 32*$urandom_range(3)+65536*$urandom_range(1));
                lane_wdata[32*i+:32]=$urandom;
            end
            access_lanes(1,$urandom_range(255,1));
            access_lanes(0,255);
            if (k%64==63) drain();
        end
        $display("PASS banks=%0d refills=%0d writebacks=%0d",BANKS,reads,writes);
        $finish;
    end
endmodule
