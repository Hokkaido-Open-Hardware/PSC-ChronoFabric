`timescale 1ns/1ps
module cycle_tb;
    logic clock = 0;
    logic reset_n = 0;
    logic [11:0] addr = 12'hC00;
    wire [31:0] data;
    Csr dut(.clock(clock), .reset_n(reset_n), .csr_valid(1'b0), .csr_enb(1'b0),
            .csr_read_addr(addr), .csr_rdata(data), .in_CPU_MON_CYCLE(32'd77));
    always #5 clock = ~clock;
    initial begin
        @(negedge clock);
        if (data !== 0) $fatal(1, "reset");
        reset_n = 1;
        dut.cycle_count = 64'h00000007_fffffffe;
        @(negedge clock);
        if (data !== 32'hffffffff) $fatal(1, "low");
        addr = 12'hC80;
        #1;
        if (data !== 7) $fatal(1, "high before carry");
        @(negedge clock);
        if (data !== 8) $fatal(1, "high after carry");
        addr = 12'hC00;
        #1;
        if (data !== 0) $fatal(1, "low after carry");
        addr = 12'hBC4;
        #1;
        if (data !== 77) $fatal(1, "monitor");
        $display("PASS CPU_V1 cycle rollover during commit stalls");
        $finish;
    end
endmodule
