module PSC_SDCard_SPI (
	clock,
	reset_n,
	sck_fast_mode,
	sck_cs_high,
	spi_tx_data_valid,
	spi_tx_data,
	spi_tx_start,
	spi_rx_data,
	spi_busy,
	CS_N,
	SCK,
	MOSI,
	MISO,
	bench_state
);
	parameter INIT_SCK_DIV = 125;
	parameter FAST_SCK_DIV = 12;
	input wire clock;
	input wire reset_n;
	input wire sck_fast_mode;
	input wire sck_cs_high;
	input wire spi_tx_data_valid;
	input wire [7:0] spi_tx_data;
	input wire spi_tx_start;
	output reg [7:0] spi_rx_data;
	output wire spi_busy;
	output reg CS_N;
	output reg SCK;
	output reg MOSI;
	input wire MISO;
	output wire [3:0] bench_state;
	reg [15:0] sck_div;
	always @(*)
		if (sck_fast_mode)
			sck_div = FAST_SCK_DIV;
		else
			sck_div = INIT_SCK_DIV;
	reg [15:0] divcnt;
	reg [2:0] bitcnt;
	reg spi_active;
	reg [7:0] sh_tx;
	reg [7:0] sh_rx;
	reg sck_d1;
	wire pos_sck = ~sck_d1 & SCK;
	wire neg_sck = sck_d1 & ~SCK;
	assign spi_busy = spi_active;
	always @(posedge clock or negedge reset_n)
		if (!reset_n) begin
			CS_N <= 1'b1;
			SCK <= 1'b0;
			MOSI <= 1'b1;
			divcnt <= 16'd0;
			bitcnt <= 3'd0;
			spi_active <= 1'b0;
			sh_tx <= 8'hff;
			sh_rx <= 8'h00;
			spi_rx_data <= 8'h00;
			sck_d1 <= 1'b0;
		end
		else begin
			sck_d1 <= SCK;
			if (spi_tx_start && !spi_active) begin
				spi_active <= 1'b1;
				bitcnt <= 3'd7;
				sh_tx <= spi_tx_data;
				sh_rx <= 8'h00;
			end
			if (spi_tx_data_valid) begin
				sh_tx <= spi_tx_data;
				if (sck_cs_high)
					CS_N <= 1'b1;
				else
					CS_N <= 1'b0;
			end
			if (spi_active) begin
				if (divcnt == (sck_div - 16'd1)) begin
					divcnt <= 16'd0;
					SCK <= ~SCK;
				end
				else
					divcnt <= divcnt + 16'd1;
			end
			else begin
				divcnt <= 16'd0;
				SCK <= 1'b0;
			end
			if (spi_active) begin
				if (pos_sck)
					sh_rx[bitcnt] <= MISO;
				if (neg_sck) begin
					if (bitcnt == 3'd0) begin
						spi_active <= 1'b0;
						spi_rx_data <= sh_rx;
					end
					else
						bitcnt <= bitcnt - 3'd1;
				end
				if (SCK == 1'b0)
					MOSI <= sh_tx[bitcnt];
			end
		end
	assign bench_state = {spi_active, bitcnt};
endmodule
module spi (
	clock,
	reset_n,
	stim,
	pins
);
	input clock;
	input reset_n;
	input [31:0] stim;
	output wire [31:0] pins;
	wire [7:0] rx;
	wire busy;
	wire cs;
	wire sck;
	wire mosi;
	wire [3:0] state;
	PSC_SDCard_SPI #(
		.INIT_SCK_DIV(4),
		.FAST_SCK_DIV(2)
	) device(
		.clock(clock),
		.reset_n(reset_n),
		.sck_fast_mode(stim[10]),
		.sck_cs_high(stim[11]),
		.spi_tx_data_valid(stim[8]),
		.spi_tx_start(stim[8]),
		.spi_tx_data(stim[7:0]),
		.spi_rx_data(rx),
		.spi_busy(busy),
		.bench_state(state),
		.CS_N(cs),
		.SCK(sck),
		.MOSI(mosi),
		.MISO(stim[9])
	);
	assign pins = {16'b0000000000000000, state, cs, sck, mosi, busy, rx};
endmodule
