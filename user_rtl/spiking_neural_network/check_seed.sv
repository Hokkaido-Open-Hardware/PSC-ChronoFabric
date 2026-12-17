// Verify the complete output for a synthetic state before testing sparse execution.
module check_seed #(parameter integer NEURONS = 100000);
    localparam integer INDEX_BITS = NEURONS > 1 ? $clog2(NEURONS) : 1;
    bit clk, rst, start;
    logic [7:0] drive, drive_mask;
    wire ready, valid, done, spike;
    wire [6:0] potential;
    wire [INDEX_BITS-1:0] neuron_id;
    logic [7:0] reference [0:NEURONS-1];
    int drive_value, mask_value;
    spiking_neural_network #(.NEURONS(NEURONS)) dut (.*);

    task automatic tick;
        #1 clk = 1;
        #1 clk = 0;
    endtask

    initial begin
        rst = 1;
        tick();
        rst = 0;
        repeat (NEURONS) tick();
        if (!ready || !$value$plusargs("DRIVE=%d", drive_value) ||
            !$value$plusargs("MASK=%d", mask_value)) $fatal(1, "missing seed test inputs");
        $readmemh("initial.hex", dut.state_mem);
        $readmemh("expected.hex", reference);
        // Load the reference's boundary input for the injected snapshot.
        dut.previous_spike = dut.state_mem[NEURONS-1][7];
        drive = 8'(drive_value);
        drive_mask = 8'(mask_value);
        start = 1;
        tick();
        start = 0;
        for (int i = 0; i < NEURONS; i++) begin
            tick();
            if (!valid || neuron_id != INDEX_BITS'(i) || done != (i == NEURONS-1) ||
                {spike, potential} !== reference[i])
                $fatal(1, "seeded output differs at neuron %0d", i);
        end
        $display("PASS seeded RTL: %0d neurons", NEURONS);
    end
endmodule
