`timescale 1ns/1ps
// Standalone TEMP regression. +fault models the measured error at the read
// interface. It never changes the memory array or the production PE.
module ae350_temp101_tb;
    bit clock, reset_n, flush, lane_write;
    always #5 clock = ~clock;
    logic [7:0] lane_valid;
    logic [255:0] addr, data;
    wire [7:0] done;
    wire [255:0] result, saved;
    wire valid, wr, full, drain;
    wire [31:0] line;
    bit [255:0] memory [0:15];
    bit [31:0] model [0:127];
    int cycles, saves, fills;
    localparam BASE = 32'h132800;
    wire ready = valid && cycles % 5 >= 2;
    PSC_AE350_PLE_temp dut(
        .clock, .reset_n, .flush, .mem_valid(1'b0), .mem_write(1'b0),
        .line_write(1'b0), .mem_addr(32'd0), .wline(256'd0),
        .rline(memory[line[8:5]]), .mem_done(), .lane_valid, .lane_write,
        .lane_addr(addr), .lane_wdata(data), .lane_done(done), .lane_rdata(result),
        .c_valid(valid), .c_write(wr), .c_addr(line), .c_line_write(full),
        .c_wline(saved), .c_ready(ready), .c_lanes(), .c_ack(8'd0),
        .c_data(256'd0), .c_flush(drain)
    );
    bit stalled;
    logic [31:0] held_addr;
    logic [255:0] held_data;
    always @(posedge clock) begin
        cycles <= cycles + 1;
        if (cycles > 20000) $fatal(1, "TEMP timeout");
        if (stalled && (!valid || held_addr !== line || (wr && held_data !== saved)))
            $fatal(1, "TEMP changed while stalled");
        stalled <= valid && !ready;
        held_addr <= line;
        held_data <= saved;
        if (ready) begin
            if (line !== BASE + 32*((wr ? saves : fills) % 16) || wr !== full)
                $fatal(1, "TEMP line sequence");
            if (wr) begin
                for (int i=0; i<8; i++)
                    if (saved[i*32+:32] !== model[8*line[8:5]+i]) $fatal(1,"writeback");
                memory[line[8:5]] <= saved;
                saves <= saves + 1;
            end else fills <= fills + 1;
        end
    end
    bit fault;
    bit [31:0] observed;
    // Rotate each group so physical lane and bank need not match.
    task automatic packet(input int base, input int rotate, input bit store,
                          input logic [31:0] pattern);
        int slot;
        logic [31:0] value;
        lane_write = store;
        for (int i=0; i<8; i++) begin
            slot = base + ((rotate + i) % 8);
            addr[32*i+:32] = BASE + 4*slot;
            data[32*i+:32] = pattern ^ slot;
            if (store) model[slot] = pattern ^ slot;
        end
        lane_valid = 8'hff;
        while (lane_valid != 0) begin
            @(negedge clock);
            if ((done & ~lane_valid) != 0 || !$onehot0(done)) $fatal(1,"duplicate ack");
            for (int i=0; i<8; i++) if (done[i] && !store) begin
                slot = base + ((rotate + i) % 8);
                value = result[i*32+:32];
                if (value !== model[slot]) $fatal(1,"TEMP[%0d] read %h expected %h",slot,value,model[slot]);
                if (slot==101) observed = value | (fault ? 32'h4000 : 0);
            end
            lane_valid = lane_valid & ~done;
        end
    endtask
    bit [5:0] op;
    bit [31:0] a,b,c;
    wire [31:0] y;
    ple_pe #(.PIPELINE_SHIFT(1)) pe(.clock,.latch_shift(1'b1),.op,.a,.b,.c,.y);
    task automatic execute(input int code, x, z, cond, expected);
        op=code; a=x; b=z; c=cond;
        repeat(3) @(negedge clock);
        if (y !== expected) $fatal(1,"op=%0d got=%h expected=%h",code,y,expected);
    endtask
    initial begin
        fault = $test$plusargs("fault");
        lane_valid = 0;
        repeat(4) @(negedge clock);
        reset_n = 1;
        // PC 21 loads the reset value, PC 22 lane 5 adds TEMP[100:101].
        packet(96,2,0,0);
        execute(8,0,observed,0,fault ? 16384 : 0);
        // PC 233 lane 0 consumes the zero flag directly. PC 232 lane 6
        // reduces another TEMP[101] value before PC 233 lane 7 selects.
        execute(19,66,255,observed,fault ? 255 : 66);
        execute(16,observed,0,0,fault);
        execute(19,88,255,y,fault ? 255 : 88);
        $display("TEMP101=%h row83=%0d row85=%0d", observed, fault ? 255 : 66, y);
        for (int pass=0; pass<2; pass++) begin
            for (int i=0; i<128; i+=8) packet(i,3,1,pass ? 32'h55555555 : 32'haaaaaaaa);
            for (int i=0; i<128; i+=8) packet(i,6,0,0);
            flush = 1;
            do @(negedge clock); while (!drain);
            flush = 0;
            for (int i=0; i<128; i+=8) packet(i,1,0,0);
        end
        if (fills!=48 || saves!=32) $fatal(1,"copy counts");
        $display("PASS TEMP fault=%0d fills=%0d saves=%0d",fault,fills,saves);
        $finish;
    end
endmodule
