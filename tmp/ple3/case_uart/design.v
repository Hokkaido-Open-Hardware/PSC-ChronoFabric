module UART_TX (
	clock,
	reset_n,
	tx_start,
	tx_data,
	tx_busy,
	uart_tx,
	bench_state
);
	parameter integer CLKS_PER_BIT = 868;
	parameter integer CNTW = 10;
	input wire clock;
	input wire reset_n;
	input wire tx_start;
	input wire [7:0] tx_data;
	output reg tx_busy;
	output reg uart_tx;
	output wire [1:0] bench_state;
	localparam [1:0] IDLE = 0;
	localparam [1:0] START = 1;
	localparam [1:0] DATA = 2;
	localparam [1:0] STOP = 3;
	reg [1:0] state;
	reg [CNTW - 1:0] clk_cnt;
	reg [2:0] bit_idx;
	reg [7:0] shift_reg;
	always @(posedge clock or negedge reset_n)
		if (!reset_n) begin
			state <= IDLE;
			uart_tx <= 1'b1;
			tx_busy <= 1'b0;
			clk_cnt <= {CNTW {1'b0}};
			bit_idx <= 3'd0;
			shift_reg <= 8'd0;
		end
		else
			case (state)
				IDLE: begin
					uart_tx <= 1'b1;
					tx_busy <= 1'b0;
					if (tx_start) begin
						tx_busy <= 1'b1;
						shift_reg <= tx_data;
						clk_cnt <= {CNTW {1'b0}};
						state <= START;
					end
				end
				START: begin
					uart_tx <= 1'b0;
					if (clk_cnt < (CLKS_PER_BIT - 1))
						clk_cnt <= clk_cnt + 1'b1;
					else begin
						clk_cnt <= {CNTW {1'b0}};
						state <= DATA;
						bit_idx <= 3'd0;
					end
				end
				DATA: begin
					uart_tx <= shift_reg[bit_idx];
					if (clk_cnt < (CLKS_PER_BIT - 1))
						clk_cnt <= clk_cnt + 1'b1;
					else begin
						clk_cnt <= {CNTW {1'b0}};
						if (bit_idx < 3'd7)
							bit_idx <= bit_idx + 1'b1;
						else
							state <= STOP;
					end
				end
				STOP: begin
					uart_tx <= 1'b1;
					if (clk_cnt < (CLKS_PER_BIT - 1))
						clk_cnt <= clk_cnt + 1'b1;
					else
						state <= IDLE;
				end
			endcase
	assign bench_state = state;
endmodule
module UART_RX (
	clock,
	reset_n,
	uart_rx,
	rx_data,
	rx_ready,
	bench_state
);
	parameter integer CLKS_PER_BIT = 868;
	parameter integer CNTW = 10;
	input wire clock;
	input wire reset_n;
	input wire uart_rx;
	output reg [7:0] rx_data;
	output reg rx_ready;
	output wire [1:0] bench_state;
	localparam [1:0] IDLE = 0;
	localparam [1:0] START = 1;
	localparam [1:0] DATA = 2;
	localparam [1:0] STOP = 3;
	localparam integer HALF_CLKS = CLKS_PER_BIT / 2;
	reg [1:0] state;
	reg [CNTW - 1:0] clk_cnt;
	reg [2:0] bit_idx;
	reg [7:0] shift_reg;
	reg rx_sync1;
	reg rx_sync2;
	always @(posedge clock or negedge reset_n)
		if (!reset_n) begin
			rx_sync1 <= 1'b1;
			rx_sync2 <= 1'b1;
		end
		else begin
			rx_sync1 <= uart_rx;
			rx_sync2 <= rx_sync1;
		end
	wire rx_s = rx_sync2;
	always @(posedge clock or negedge reset_n)
		if (!reset_n) begin
			state <= IDLE;
			clk_cnt <= {CNTW {1'b0}};
			bit_idx <= 3'd0;
			shift_reg <= 8'd0;
			rx_data <= 8'd0;
			rx_ready <= 1'b0;
		end
		else begin
			rx_ready <= 1'b0;
			case (state)
				IDLE:
					if (rx_s == 1'b0) begin
						state <= START;
						clk_cnt <= HALF_CLKS[CNTW - 1:0];
					end
				START:
					if (clk_cnt != {CNTW {1'b0}})
						clk_cnt <= clk_cnt - 1'b1;
					else if (rx_s == 1'b0) begin
						state <= DATA;
						clk_cnt <= CLKS_PER_BIT - 1;
						bit_idx <= 3'd0;
					end
					else
						state <= IDLE;
				DATA:
					if (clk_cnt != {CNTW {1'b0}})
						clk_cnt <= clk_cnt - 1'b1;
					else begin
						shift_reg[bit_idx] <= rx_s;
						clk_cnt <= CLKS_PER_BIT - 1;
						if (bit_idx < 3'd7)
							bit_idx <= bit_idx + 1'b1;
						else
							state <= STOP;
					end
				STOP:
					if (clk_cnt != {CNTW {1'b0}})
						clk_cnt <= clk_cnt - 1'b1;
					else begin
						if (rx_s == 1'b1) begin
							rx_data <= shift_reg;
							rx_ready <= 1'b1;
						end
						state <= IDLE;
					end
			endcase
		end
	assign bench_state = state;
endmodule
module uart (
	clock,
	reset_n,
	stim,
	pins
);
	input clock;
	input reset_n;
	input [31:0] stim;
	output wire [31:0] pins;
	wire tx;
	wire busy;
	wire ready;
	wire [1:0] tx_state;
	wire [1:0] rx_state;
	wire [7:0] data;
	UART_TX #(
		.CLKS_PER_BIT(8),
		.CNTW(3)
	) transmitter(
		.clock(clock),
		.reset_n(reset_n),
		.tx_start(stim[8]),
		.tx_data(stim[7:0]),
		.bench_state(tx_state),
		.tx_busy(busy),
		.uart_tx(tx)
	);
	UART_RX #(
		.CLKS_PER_BIT(8),
		.CNTW(3)
	) receiver(
		.clock(clock),
		.reset_n(reset_n),
		.uart_rx(tx),
		.bench_state(rx_state),
		.rx_ready(ready),
		.rx_data(data)
	);
	assign pins = {17'b00000000000000000, tx_state, rx_state, busy, tx, ready, data};
endmodule
