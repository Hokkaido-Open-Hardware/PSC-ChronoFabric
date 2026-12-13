module tb;
    reg clock, reset_n;
    reg [31:0] stim, stimulus [0:4095];
    wire [31:0] data, pc, pins;
    fifo dut(.*);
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
            if (trace && i != 0) $display("%08x %08x %08x", data, pc, pins);
            clock = 1; #1;
            if (trace) $display("%08x %08x %08x", data, pc, pins);
        digest = ({digest[26:0], digest[31:27]} + data) ^ 32'h9e3779b9;
        digest = ({digest[26:0], digest[31:27]} + pc) ^ 32'h9e3779b9;
        digest = ({digest[26:0], digest[31:27]} + pins) ^ 32'h9e3779b9;
        end
        elapsed = $wall_time() - start_time;
        $display("R %08x %.9f", digest, elapsed);
    end
endmodule
