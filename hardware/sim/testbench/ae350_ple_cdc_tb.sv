`timescale 1ps/1ps

// Send independent data in both directions with movable phase and response
// stalls. The line port launches a pulse, the MMIO port holds through ack.
module ple_cdc_driver #(parameter HOLD = 1, W = 42, R = 32) (
    input wire src_clk, dst_clk, reset_n, output reg finished
);
    reg valid, ready;
    reg [W-1:0] request, expected;
    reg [R-1:0] result, expected_result;
    wire [W-1:0] captured;
    wire [R-1:0] returned;
    wire ack, launch;
    integer received, sent, delay_cycles;
    reg active;
    PSC_AE350_PLE_cdc #(.REQUEST_BITS(W), .REPLY_BITS(R), .HOLD_VALID(HOLD)) dut (
        .src_clk, .src_reset_n(reset_n), .src_valid(valid), .src_request(request),
        .src_ready(ack), .src_result(returned), .dst_clk, .dst_reset_n(reset_n),
        .dst_valid(launch), .dst_request(captured), .dst_ready(ready), .dst_result(result)
    );
    always @(negedge dst_clk) begin
        if (!reset_n) begin
            received = 0;
            ready = 0;
            active = 0;
        end else if (ready) begin
            if (launch) $fatal(1,"Request repeated after completion");
            ready = 0;
            result = 'x;
        end else if (launch || active) begin
            if (active && launch !== HOLD[0]) $fatal(1,"Incorrect VALID behavior");
            if (captured !== expected) $fatal(1,"Torn request");
            if (!active) begin
                received = received + 1;
                delay_cycles = received % 17;
                active = 1;
            end
            if (delay_cycles == 0) begin
                active = 0;
                ready = 1;
                result = expected_result;
            end else delay_cycles = delay_cycles - 1;
        end
    end
    initial begin
        finished = 0;
        valid = 0;
        // The first request is cancelled by common reset.
        @(posedge reset_n);
        @(negedge src_clk);
        expected = '1;
        expected_result = '1;
        request = expected;
        valid = 1;
        @(negedge reset_n);
        valid = 0;
        @(posedge reset_n);
        repeat (6) begin
            @(negedge src_clk);
            if (ack || launch) $fatal(1,"Stray transaction across reset");
        end
        for (sent=1; sent<=1024; sent=sent+1) begin
            @(negedge src_clk);
            if (ack) $fatal(1,"Duplicate acknowledgement");
            expected = {$urandom,$urandom,$urandom,$urandom,$urandom,
                        $urandom,$urandom,$urandom,$urandom,$urandom};
            expected_result = {$urandom,$urandom,$urandom,$urandom,
                               $urandom,$urandom,$urandom,$urandom};
            request = expected;
            valid = 1;
            @(negedge src_clk);
            if (!HOLD) begin valid = 0; request = 'x; end
            while (!ack) @(negedge src_clk);
            if (returned !== expected_result || received != sent)
                $fatal(1,"Reply mismatch or repeated request");
            // Valid is high through the rising edge that consumes ack.
            @(negedge src_clk);
            valid = 0;
        end
        finished = 1;
    end
endmodule

module ae350_ple_cdc_tb;
    bit bus, ple, reset_n;
    wire mmio_done, line_done;
    integer phase;
    always #5000 bus = !bus;
    initial begin
        if (!$value$plusargs("phase=%d",phase)) phase=0;
        #(phase);
        forever begin
            #8333 ple = !ple;
            #8333 ple = !ple;
            #8334 ple = !ple;
        end
    end
    ple_cdc_driver mmio(bus, ple, reset_n, mmio_done);
    ple_cdc_driver #(.HOLD(0),.W(289),.R(256)) line_port(ple, bus, reset_n, line_done);
    initial begin
        #100000 reset_n=1;
        #26000 reset_n=0;
        #100000 reset_n=1;
        wait(mmio_done && line_done);
        $display("PASS 60/100 MHz phase=%0d ps, 1024 MMIO + 1024 lines",phase);
        $finish;
    end
    initial #1000000000 $fatal(1,"CDC timeout");
endmodule
