module check #(parameter integer NEURONS = 100000);
    localparam integer INDEX_BITS = NEURONS > 1 ? $clog2(NEURONS) : 1;
    bit clk;
    logic rst, start;
    logic [7:0] drive, drive_mask;
    wire ready, valid, done, spike;
    wire [6:0] potential;
    wire [INDEX_BITS-1:0] neuron_id;
    wire [27:0] output_word = {ready, done, valid, 17'(neuron_id), spike, potential};
    spiking_neural_network #(.NEURONS(NEURONS)) dut (.*);

    integer file, fields;
    integer cycle = 0;
    logic [17:0] stimulus;
    logic [27:0] expected;
    initial begin
        file = $fopen("vectors.txt", "r");
        if (!file) $fatal(1, "cannot open vectors.txt");
        fields = $fscanf(file, "%h %h", stimulus, expected);
        while (fields == 2) begin
            {drive_mask, drive, start, rst} = stimulus;
            #1 clk = 1;
            #1;
            if (output_word !== expected)
                $fatal(1, "edge %0d expected %h got %h", cycle, expected, output_word);
            clk = 0;
            cycle++;
            fields = $fscanf(file, "%h %h", stimulus, expected);
        end
        if (!$feof(file)) $fatal(1, "invalid vector file");
        $fclose(file);
        $display("PASS RTL: %0d edges", cycle);
    end
endmodule
