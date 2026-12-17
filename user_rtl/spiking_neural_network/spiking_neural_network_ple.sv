// Combinational tile for one step of the LIF ring. Each byte is one old
// neuron, with its spike in bit 7 and its potential in bits 6:0. The host
// streams consecutive tiles of the ring and supplies the old boundary spike.
module spiking_neural_network_ple (
    input  wire        predecessor,
    input  wire [31:0] drive_even, drive_odd,
    input  wire [31:0] old0, old1, old2, old3, old4, old5, old6, old7,
    output wire [31:0] next0, next1, next2, next3, next4, next5, next6, next7
);
    // Each 16-bit lane holds one neuron. The largest sum is 399, so
    // additions, leakage and firing masks cannot carry across lanes.
    function automatic [31:0] update_pair(input [31:0] old, synapses, drive);
        reg [31:0] potential, integrated, spike_bits, fired;
        begin
            potential = old & 32'h007f007f;
            integrated = potential - ((potential >> 2) & 32'h001f001f) +
                         (synapses << 5) + (synapses << 4) + drive;
            fired = ((integrated >> 7) | (integrated >> 8)) & 32'h00010001;
            spike_bits = fired << 7;
            update_pair = (integrated & 32'h007f007f & ~(spike_bits - fired)) | spike_bits;
        end
    endfunction

    function automatic [31:0] update_word(input [31:0] old, input prev,
                                          input [31:0] drive);
        reg [31:0] synapses, low, high;
        begin
            synapses = ((old << 1) & 32'h01010100) | {31'd0, prev};
            low = update_pair(old, synapses & 32'h00010001, drive & 32'h00ff00ff);
            high = update_pair(old >> 8, (synapses >> 8) & 32'h00010001,
                               (drive >> 8) & 32'h00ff00ff);
            update_word = low | (high << 8);
        end
    endfunction

    // The even and odd words use drive masks for IDs 0..3 and 4..7 modulo 8.
    assign next0 = update_word(old0, predecessor, drive_even);
    assign next1 = update_word(old1, old0[31], drive_odd);
    assign next2 = update_word(old2, old1[31], drive_even);
    assign next3 = update_word(old3, old2[31], drive_odd);
    assign next4 = update_word(old4, old3[31], drive_even);
    assign next5 = update_word(old5, old4[31], drive_odd);
    assign next6 = update_word(old6, old5[31], drive_even);
    assign next7 = update_word(old7, old6[31], drive_odd);
endmodule
