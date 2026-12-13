// Observation ports keep protocol signals visible in all three simulators.
module uart(input clock, reset_n, input [31:0] stim, output [31:0] pins);
    wire tx, busy, ready;
    wire [1:0] tx_state, rx_state;
    wire [7:0] data;
    UART_TX #(.CLKS_PER_BIT(8), .CNTW(3)) transmitter(
        .clock(clock), .reset_n(reset_n), .tx_start(stim[8]), .tx_data(stim[7:0]),
        .bench_state(tx_state), .tx_busy(busy), .uart_tx(tx));
    UART_RX #(.CLKS_PER_BIT(8), .CNTW(3)) receiver(
        .clock(clock), .reset_n(reset_n), .uart_rx(tx),
        .bench_state(rx_state), .rx_ready(ready), .rx_data(data));
    assign pins = {17'b0, tx_state, rx_state, busy, tx, ready, data};
endmodule

module spi(input clock, reset_n, input [31:0] stim, output [31:0] pins);
    wire [7:0] rx;
    wire busy, cs, sck, mosi;
    wire [3:0] state;
    PSC_SDCard_SPI #(.INIT_SCK_DIV(4), .FAST_SCK_DIV(2)) device(
        .clock(clock), .reset_n(reset_n), .sck_fast_mode(stim[10]),
        .sck_cs_high(stim[11]), .spi_tx_data_valid(stim[8]), .spi_tx_start(stim[8]),
        .spi_tx_data(stim[7:0]), .spi_rx_data(rx), .spi_busy(busy),
        .bench_state(state), .CS_N(cs), .SCK(sck), .MOSI(mosi), .MISO(stim[9]));
    assign pins = {16'b0, state, cs, sck, mosi, busy, rx};
endmodule

module fifo(input clock, reset_n, input [31:0] stim,
            output [31:0] pins, data, pc);
    wire full, empty, ready_in, ready_req, ready_out;
    wire [3:0] count;
    Fetch_Fifo device(.clock(clock), .reset_n(reset_n), .in_valid(stim[8]),
        .in_data(stim), .in_pc_data(~stim), .in_ready(ready_in),
        .out_req_ready(ready_req), .out_valid(stim[9]), .out_ready(ready_out),
        .out_data(data), .out_pc_data(pc), .full(full), .empty(empty),
        .count(count), .flush(stim[15:10] == 0));
    assign pins = {23'b0, full, empty, ready_in, ready_req, ready_out, count};
endmodule
