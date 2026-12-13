module tb;
    reg clock, reset_n;
    reg [31:0] stim, stimulus [0:4095];
    wire [31:0] fetch, load_addr, load_data, pins, store_addr, store_data, wb_addr, wb_data;
    cpu dut(.*);
    reg [31:0] digest = 0;
    integer i, cycles;
    bit trace;
    real start_time, elapsed;
    initial begin
        if (!$value$plusargs("cycles=%d", cycles)) $fatal;
        trace = $test$plusargs("trace");
        $readmemh("stim.hex", stimulus);
        clock = 0; reset_n = 1; stim = 0; #1;
        start_time = $wall_time();
        for (i = 0; i < cycles; i = i + 1) begin
            clock = 0; reset_n = (i & 4095) != 0;
            stim = stimulus[i & 4095]; #1;
            if (trace && i != 0) $display("%08x %08x %08x %08x %08x %08x %08x %08x", fetch, load_addr, load_data, pins, store_addr, store_data, wb_addr, wb_data);
            clock = 1; #1;
            if (trace) $display("%08x %08x %08x %08x %08x %08x %08x %08x", fetch, load_addr, load_data, pins, store_addr, store_data, wb_addr, wb_data);
        digest = ({digest[26:0], digest[31:27]} + fetch) ^ 32'h9e3779b9;
        digest = ({digest[26:0], digest[31:27]} + load_addr) ^ 32'h9e3779b9;
        digest = ({digest[26:0], digest[31:27]} + load_data) ^ 32'h9e3779b9;
        digest = ({digest[26:0], digest[31:27]} + pins) ^ 32'h9e3779b9;
        digest = ({digest[26:0], digest[31:27]} + store_addr) ^ 32'h9e3779b9;
        digest = ({digest[26:0], digest[31:27]} + store_data) ^ 32'h9e3779b9;
        digest = ({digest[26:0], digest[31:27]} + wb_addr) ^ 32'h9e3779b9;
        digest = ({digest[26:0], digest[31:27]} + wb_data) ^ 32'h9e3779b9;
        end
        elapsed = $wall_time() - start_time;
        $display("R %08x %.9f", digest, elapsed);
    end
endmodule
