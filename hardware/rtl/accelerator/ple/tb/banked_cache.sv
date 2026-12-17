`timescale 1ns/1ps
module banked_cache #(parameter integer PE_COUNT = 8);
    localparam [31:0] BASE = 32'h0012_0000;
    localparam [31:0] OTHER_LINE = BASE + 32;
    // With a 1 KiB cache, tag 1 folds into the upper two index bits.
    localparam [31:0] ALIAS_LINE = BASE + 1024 + 24*32;
    localparam [31:0] STREAM_A = BASE + 32'h20000;
    localparam [31:0] STREAM_B = BASE + 32'h40000 + 24*32;

    reg clock = 0;
    always #5 clock = !clock;
    reg reset_n = 0;
    reg valid = 0, write = 0, flush = 0;
    reg [31:0] addr = 0, wdata = 0;
    reg line_write = 0, allocate_line = 0;
    reg [255:0] wline = 0;
    wire ready, flush_done;
    wire [31:0] rdata;
    wire [255:0] rline;
    reg [PE_COUNT-1:0] lane_valid = 0;
    reg lane_write = 0;
    reg [PE_COUNT*32-1:0] lane_addr = 0, lane_wdata = 0;
    wire [PE_COUNT-1:0] lane_ready;
    wire [PE_COUNT*32-1:0] lane_rdata;
    wire axi_valid, axi_write;
    wire [31:0] axi_addr;
    wire [255:0] axi_wdata;
    reg axi_ready = 0;
    reg [255:0] axi_rdata;
    reg [255:0] memory [0:16383];
    integer reads = 0, writes = 0;

    ple_banked_cache #(.CACHE_KIB(1), .PE_COUNT(PE_COUNT), .BASE(BASE), .STREAMING(1)) dut (.*);

    always @(posedge clock) begin
        axi_ready <= axi_valid;
        if (axi_valid) begin
            if (axi_addr < BASE || axi_addr >= BASE + 32'h80000 || axi_addr[4:0] != 0)
                $fatal(1, "unexpected line address %h", axi_addr);
            if (axi_write) begin
                memory[(axi_addr-BASE)/32] <= axi_wdata;
                writes <= writes + 1;
            end else begin
                axi_rdata <= memory[(axi_addr-BASE)/32];
                reads <= reads + 1;
            end
        end
    end

    task automatic scalar(input bit wr, input [31:0] address, input [31:0] data);
        @(negedge clock);
        valid = 1;
        write = wr;
        addr = address;
        wdata = data;
        do @(posedge clock); while (!ready);
        if (!wr && (rdata !== data || rline[32*addr[4:2] +: 32] !== data))
            $fatal(1, "scalar address=%h data=%h expected=%h", address, rdata, data);
        @(negedge clock);
        valid = 0;
    endtask

    task automatic store_line(input [31:0] address, input [31:0] value, input bit no_refill);
        @(negedge clock);
        line_write = 1;
        allocate_line = no_refill;
        wline = {8{value}};
        valid = 1;
        write = 1;
        addr = address;
        do @(posedge clock); while (!ready);
        @(negedge clock);
        valid = 0;
        line_write = 0;
    endtask

    initial begin
        repeat (1000) @(posedge clock);
        $fatal(1, "timeout");
    end

    initial begin
        for (integer line = 0; line < 64; line++)
            for (integer word = 0; word < 8; word++)
                memory[line][32*word +: 32] = line*8 + word;
        repeat (3) @(negedge clock);
        reset_n = 1;
        scalar(0, BASE, 0);
        scalar(0, OTHER_LINE, 8);

        // A hit in each bank writes in a single cycle.
        for (integer p = 0; p < PE_COUNT; p++) begin
            lane_addr[32*p +: 32] = BASE + 4*p;
            lane_wdata[32*p +: 32] = 100 + p;
        end
        lane_valid = '1;
        lane_write = 1;
        @(posedge clock);
        if (lane_ready !== {PE_COUNT{1'b1}}) $fatal(1, "parallel writes");

        // Swap the readers around so a different PE sees each written word.
        @(negedge clock);
        lane_write = 0;
        for (integer p = 0; p < PE_COUNT; p++)
            lane_addr[32*p +: 32] = BASE + 4*((p+1)%PE_COUNT);
        @(posedge clock);
        if (lane_ready !== {PE_COUNT{1'b1}}) $fatal(1, "parallel reads");
        for (integer p = 0; p < PE_COUNT; p++)
            if (lane_rdata[32*p +: 32] !== 100 + (p+1)%PE_COUNT)
                $fatal(1, "cross-PE read at lane %d", p);

        // A shared read can use one bank response on multiple lanes.
        @(negedge clock);
        lane_valid = 3;
        lane_addr[31:0] = BASE;
        lane_addr[63:32] = BASE;
        @(posedge clock);
        if (lane_ready !== PE_COUNT'(3) || lane_rdata[63:0] !== {32'd100, 32'd100})
            $fatal(1, "read broadcast");

        // Distinct addresses at the same bank complete separately.
        @(negedge clock);
        lane_addr[63:32] = OTHER_LINE;
        @(posedge clock);
        if (lane_ready !== PE_COUNT'(1) || lane_rdata[31:0] !== 32'd100)
            $fatal(1, "same-bank first hit");
        @(negedge clock);
        lane_valid = 2;
        @(posedge clock);
        if (lane_ready !== PE_COUNT'(2) || lane_rdata[63:32] !== 32'd8)
            $fatal(1, "same-bank second hit");
        @(negedge clock);
        lane_valid = 0;

        scalar(0, ALIAS_LINE, (ALIAS_LINE - BASE)/4);
        if (writes != 1 || memory[0][31:0] !== 32'd100 ||
            memory[0][32*(PE_COUNT-1) +: 32] !== 100 + PE_COUNT-1)
            $fatal(1, "dirty eviction");
        scalar(0, BASE, 100);

        // Flushing writes each dirty line to its physical address and invalidates it.
        scalar(1, ALIAS_LINE, 999);
        flush = 1;
        do @(posedge clock); while (!flush_done);
        @(negedge clock);
        flush = 0;
        if (writes != 2 || memory[(ALIAS_LINE-BASE)/32][31:0] !== 32'd999)
            $fatal(1, "flush writeback");
        memory[(ALIAS_LINE-BASE)/32][31:0] = 1001;
        scalar(0, ALIAS_LINE, 1001);
        if (reads != 6) $fatal(1, "refill count %d", reads);

        // Two lines in the expanded SDRAM window fold to the same index.
        // A full overwrite must publish the victim and skip the target read.
        store_line(STREAM_A, 32'h1234, 1);
        store_line(STREAM_A, 32'h5678, 1);
        store_line(STREAM_B, 32'habcd, 1);
        if (reads != 6 || writes != 3 || memory[(STREAM_A-BASE)/32] !== {8{32'h5678}})
            $fatal(1, "full-line allocation or high-bit dirty eviction");
        scalar(0, STREAM_B + 28, 32'habcd);
        store_line(STREAM_A, 32'hbeef, 0);
        if (reads != 7 || writes != 4 || memory[(STREAM_B-BASE)/32] !== {8{32'habcd}})
            $fatal(1, "read-for-ownership path or physical high-bit tag");
        scalar(0, STREAM_A + 28, 32'hbeef);
        $display("PASS banked PLE cache, %0d PEs", PE_COUNT);
        $finish;
    end
endmodule
