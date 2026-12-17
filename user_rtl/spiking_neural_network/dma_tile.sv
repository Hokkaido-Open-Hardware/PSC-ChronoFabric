// The DMA gathers whole words. The LIF tile consumes the preceding spike.
module snn_dma_tile (
    input  wire [31:0] predecessor_word, drive_even, drive_odd,
    input  wire [31:0] old0, old1, old2, old3, old4, old5, old6, old7,
    output wire [31:0] next0, next1, next2, next3, next4, next5, next6, next7
);
    spiking_neural_network_ple lif (
        .predecessor(predecessor_word[31]), .drive_even, .drive_odd,
        .old0, .old1, .old2, .old3, .old4, .old5, .old6, .old7,
        .next0, .next1, .next2, .next3, .next4, .next5, .next6, .next7
    );
endmodule

module dma_read_word(input wire [31:0] word, output wire [31:0] value);
    assign value = word;
endmodule
