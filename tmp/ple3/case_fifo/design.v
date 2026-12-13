module Fetch_Fifo (
	clock,
	reset_n,
	in_valid,
	in_data,
	in_pc_data,
	in_ready,
	out_req_ready,
	out_valid,
	out_ready,
	out_data,
	out_pc_data,
	full,
	empty,
	count,
	flush
);
	reg _sv2v_0;
	parameter signed [31:0] WIDTH = 32;
	parameter signed [31:0] DEPTH = 8;
	parameter signed [31:0] ADDR_BITS = $clog2(DEPTH);
	input wire clock;
	input wire reset_n;
	input wire in_valid;
	input wire [WIDTH - 1:0] in_data;
	input wire [WIDTH - 1:0] in_pc_data;
	output wire in_ready;
	output wire out_req_ready;
	input wire out_valid;
	output reg out_ready;
	output reg [WIDTH - 1:0] out_data;
	output reg [WIDTH - 1:0] out_pc_data;
	output wire full;
	output wire empty;
	output reg [ADDR_BITS:0] count;
	input wire flush;
	(* syn_keep = 1 *) reg [WIDTH - 1:0] mem [0:DEPTH - 1];
	(* syn_keep = 1 *) reg [WIDTH - 1:0] pc_mem [0:DEPTH - 1];
	reg [ADDR_BITS - 1:0] wptr;
	reg [ADDR_BITS - 1:0] rptr;
	wire push;
	wire pop;
	integer i;
	assign full = count == DEPTH;
	assign empty = count == 0;
	assign in_ready = !full;
	assign out_req_ready = !empty;
	assign push = in_valid && in_ready;
	assign pop = out_valid && out_req_ready;
	always @(*) begin
		if (_sv2v_0)
			;
		out_data = mem[rptr];
		out_pc_data = pc_mem[rptr];
		out_ready = pop;
	end
	function automatic signed [ADDR_BITS - 1:0] sv2v_cast_5DD1B_signed;
		input reg signed [ADDR_BITS - 1:0] inp;
		sv2v_cast_5DD1B_signed = inp;
	endfunction
	always @(posedge clock or negedge reset_n)
		if (!reset_n) begin
			wptr <= 1'sb0;
			rptr <= 1'sb0;
			count <= 1'sb0;
			for (i = 0; i < DEPTH; i = i + 1)
				begin
					mem[i] <= 1'sb0;
					pc_mem[i] <= 1'sb0;
				end
		end
		else if (flush) begin
			wptr <= 1'sb0;
			rptr <= 1'sb0;
			count <= 1'sb0;
			for (i = 0; i < DEPTH; i = i + 1)
				begin
					mem[i] <= 1'sb0;
					pc_mem[i] <= 1'sb0;
				end
		end
		else
			case ({push, pop})
				2'b10: begin
					mem[wptr] <= in_data;
					pc_mem[wptr] <= in_pc_data;
					wptr <= (wptr == sv2v_cast_5DD1B_signed(DEPTH - 1) ? {ADDR_BITS {1'sb0}} : wptr + 1'b1);
					count <= count + 1'b1;
				end
				2'b01: begin
					rptr <= (rptr == sv2v_cast_5DD1B_signed(DEPTH - 1) ? {ADDR_BITS {1'sb0}} : rptr + 1'b1);
					count <= count - 1'b1;
				end
				2'b11: begin
					mem[wptr] <= in_data;
					pc_mem[wptr] <= in_pc_data;
					wptr <= (wptr == sv2v_cast_5DD1B_signed(DEPTH - 1) ? {ADDR_BITS {1'sb0}} : wptr + 1'b1);
					rptr <= (rptr == sv2v_cast_5DD1B_signed(DEPTH - 1) ? {ADDR_BITS {1'sb0}} : rptr + 1'b1);
				end
				default:
					;
			endcase
	initial _sv2v_0 = 0;
endmodule
module fifo (
	clock,
	reset_n,
	stim,
	pins,
	data,
	pc
);
	input clock;
	input reset_n;
	input [31:0] stim;
	output wire [31:0] pins;
	output wire [31:0] data;
	output wire [31:0] pc;
	wire full;
	wire empty;
	wire ready_in;
	wire ready_req;
	wire ready_out;
	wire [3:0] count;
	Fetch_Fifo device(
		.clock(clock),
		.reset_n(reset_n),
		.in_valid(stim[8]),
		.in_data(stim),
		.in_pc_data(~stim),
		.in_ready(ready_in),
		.out_req_ready(ready_req),
		.out_valid(stim[9]),
		.out_ready(ready_out),
		.out_data(data),
		.out_pc_data(pc),
		.full(full),
		.empty(empty),
		.count(count),
		.flush(stim[15:10] == 0)
	);
	assign pins = {23'b00000000000000000000000, full, empty, ready_in, ready_req, ready_out, count};
endmodule
