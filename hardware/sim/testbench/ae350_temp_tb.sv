`timescale 1ns/1ps

// Exercise the production TEMP and cache together, including ownership
// changes that are rare in the streaming benchmark.
module ae350_temp_tb;
    localparam [31:0] TEMP = 32'h0013_2800;
    localparam [31:0] PORT = TEMP + 512;
    reg clock = 0, reset_n = 0;
    always #5 clock = !clock;
    reg mem_valid = 0, mem_write = 0, line_write = 0, flush = 0;
    reg [31:0] mem_addr, mem_wdata;
    reg [255:0] wline;
    wire [255:0] rline;
    wire [31:0] mem_rdata;
    wire mem_done, flush_done;
    reg [7:0] lane_valid = 0;
    reg lane_write = 0;
    reg [255:0] lane_addr, lane_wdata;
    wire [7:0] lane_done, c_lanes, c_ack;
    wire [255:0] lane_rdata, c_data, c_wline;
    wire [31:0] c_addr;
    wire c_valid, c_write, c_line_write, c_flush, c_ready;
    wire axi_valid, axi_write;
    wire [31:0] axi_addr;
    wire [255:0] axi_wdata;
    reg axi_ready = 0;
    reg [255:0] axi_rdata;

    PSC_AE350_PLE_temp local_store (.*);
    wire [2:0] events;
    PSC_AE350_PLE_cache cache (
        .valid(c_valid), .write(c_write), .addr(c_addr), .wdata(mem_wdata),
        .line_write(c_line_write), .wline(c_wline), .ready(c_ready),
        .rdata(mem_rdata), .lane_valid(c_lanes), .lane_ready(c_ack),
        .lane_rdata(c_data), .flush(c_flush), .*
    );

    reg [255:0] backing [0:32767];
    integer reads = 0, writes = 0;
    always @(posedge clock) begin
        axi_ready <= axi_valid;
        if (axi_valid) begin
            if (axi_write) begin
                backing[axi_addr[19:5]] <= axi_wdata;
                writes <= writes + 1;
            end else begin
                axi_rdata <= backing[axi_addr[19:5]];
                reads <= reads + 1;
            end
        end
    end

    task automatic scalar(input [31:0] address, input wr, full, input [31:0] value);
        mem_addr = address;
        mem_valid = 1;
        mem_write = wr;
        line_write = full;
        mem_wdata = value;
        wline = {8{value}};
        do @(posedge clock); while (!mem_done);
        if (!wr && mem_rdata !== value)
            $fatal(1, "scalar %h got %h expected %h", address, mem_rdata, value);
        @(negedge clock);
        mem_valid = 0;
        mem_write = 0;
        line_write = 0;
    endtask

    reg [31:0] expected [0:135];
    task automatic bundle(input wr, input [7:0] mask);
        reg [7:0] responses;
        integer offset;
        lane_write = wr;
        lane_valid = mask;
        while (lane_valid != 0) begin
            @(posedge clock);
            responses = lane_done;
            if (|(responses & ~lane_valid)) $fatal(1, "unexpected lane ack");
            for (integer i=0; i<8; i++) if (responses[i] && !wr) begin
                offset = (lane_addr[32*i +: 32] - TEMP) >> 2;
                if (lane_rdata[32*i +: 32] !== expected[offset])
                    $fatal(1, "lane %d word %d got %h expected %h", i, offset,
                           lane_rdata[32*i +: 32], expected[offset]);
            end
            @(negedge clock);
            lane_valid = lane_valid & ~responses;
        end
        // Highest active lane wins when several writes alias.
        for (integer i=0; i<8; i++) if (mask[i] && wr) begin
            offset = (lane_addr[32*i +: 32] - TEMP) >> 2;
            expected[offset] = lane_wdata[32*i +: 32];
        end
    endtask

    task automatic drain;
        flush = 1;
        do @(posedge clock); while (!flush_done);
        @(negedge clock);
        flush = 0;
        for (integer i=0; i<136; i++)
            if (backing[TEMP[19:5]+i/8][32*(i%8) +: 32] !== expected[i])
                $fatal(1, "flush mismatch at word %d", i);
    endtask

    initial #2000000 $fatal(1, "timeout");
    initial begin
        for (integer i=0; i<136; i++) begin
            expected[i] = 32'hcd000000 + i;
            backing[TEMP[19:5]+i/8][32*(i%8) +: 32] = expected[i];
        end
        repeat (3) @(negedge clock);
        reset_n = 1;
        // Same folded index. A dirty victim must be written back but
        // neither whole-line miss should generate a backing read.
        scalar('h140000, 1, 1, 'hface);
        scalar('h150020, 1, 1, 'hbeef);
        if (reads != 0 || writes != 1 || backing['h40000/32] !== {8{32'hface}})
            $fatal(1, "full-line allocation");
        scalar('h15003c, 0, 0, 'hbeef);
        scalar('h140004, 1, 0, 'h1234);
        if (reads != 1 || writes != 2) $fatal(1, "partial allocation");
        scalar('h140008, 0, 0, 'hface);
        scalar('h140004, 0, 0, 'h1234);

        // Cold mixed bundle, then contention for one bank and one word.
        for (integer i=0; i<8; i++) begin
            lane_addr[32*i +: 32] = i[0] ? PORT + i*4 : TEMP + i*32;
            lane_wdata[32*i +: 32] = 100 + i;
        end
        bundle(0, 'hff);
        bundle(1, 'h6d);
        bundle(0, 'hff);
        lane_addr = {8{TEMP + 32'd508}};
        bundle(1, 'hff);
        bundle(0, 'hff);
        scalar(TEMP+508, 0, 0, 107);
        scalar(TEMP+508, 1, 0, 999);
        expected[127] = 999;
        bundle(0, 'hff);
        for (integer k=0; k<256; k++) begin
            for (integer i=0; i<8; i++) begin
                lane_addr[32*i +: 32] = TEMP + 4*$urandom_range(135);
                lane_wdata[32*i +: 32] = $urandom;
            end
            bundle(1, $urandom_range(255,1));
            bundle(0, 'hff);
            if (k%64 == 63) drain();
        end
        $display("PASS full/partial allocation, mixed lanes, TEMP conflicts, scalar access and flush");
        $finish;
    end
endmodule
