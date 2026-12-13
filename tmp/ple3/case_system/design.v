module Branch (
	clock,
	reset_n,
	cpu_stop,
	valid,
	decoder_ctrl,
	in_vaddr,
	r_data2,
	mode_sv32,
	mmu_valid,
	mmu_ready,
	access_fault,
	d_paddr,
	data_mem_address,
	data_mem_write_data,
	data_mem_read_valid,
	data_mem_write_valid,
	data_mem_req_ready,
	data_mem_read_ready,
	data_mem_write_ready,
	uart,
	pending,
	done,
	misaligned_fault
);
	parameter [31:0] UART_MMIO_ADDR = 32'hf00400f0;
	input wire clock;
	input wire reset_n;
	input wire cpu_stop;
	input wire valid;
	input wire [129:0] decoder_ctrl;
	input wire [31:0] in_vaddr;
	input wire [31:0] r_data2;
	input wire mode_sv32;
	output reg mmu_valid;
	input wire mmu_ready;
	input wire access_fault;
	input wire [31:0] d_paddr;
	output reg [31:0] data_mem_address;
	output reg [31:0] data_mem_write_data;
	output reg data_mem_read_valid;
	output reg data_mem_write_valid;
	input wire data_mem_req_ready;
	input wire data_mem_read_ready;
	input wire data_mem_write_ready;
	output reg [8:0] uart;
	output reg pending;
	output wire done;
	output reg misaligned_fault;
	reg mmu_started;
	reg translated;
	reg [31:0] translated_address;
	wire misaligned_address;
	assign misaligned_address = (((decoder_ctrl[77-:3] == 3'b001) || (decoder_ctrl[7] && (decoder_ctrl[77-:3] == 3'b101))) && in_vaddr[0]) || ((decoder_ctrl[77-:3] == 3'b010) && |in_vaddr[1:0]);
	assign done = pending && (decoder_ctrl[6] ? data_mem_write_ready : data_mem_read_ready);
	always @(posedge clock or negedge reset_n)
		if (!reset_n) begin
			pending <= 1'b0;
			mmu_started <= 1'b0;
			translated <= 1'b0;
			translated_address <= 32'd0;
			mmu_valid <= 1'b0;
			data_mem_read_valid <= 1'b0;
			data_mem_write_valid <= 1'b0;
			data_mem_address <= 32'd0;
			data_mem_write_data <= 32'd0;
			uart <= 9'd0;
			misaligned_fault <= 1'b0;
		end
		else begin
			mmu_valid <= 1'b0;
			data_mem_read_valid <= 1'b0;
			data_mem_write_valid <= 1'b0;
			uart <= 9'd0;
			misaligned_fault <= 1'b0;
			if ((cpu_stop || (access_fault || misaligned_fault)) || done) begin
				pending <= 1'b0;
				mmu_started <= 1'b0;
				translated <= 1'b0;
			end
			else if (valid && !pending) begin
				if (misaligned_address)
					misaligned_fault <= 1'b1;
				else if (mode_sv32 && !translated) begin
					if (!mmu_started) begin
						mmu_valid <= 1'b1;
						mmu_started <= 1'b1;
					end
					if (mmu_ready) begin
						translated_address <= d_paddr;
						translated <= 1'b1;
					end
				end
				else if (data_mem_req_ready) begin
					pending <= 1'b1;
					data_mem_read_valid <= decoder_ctrl[7];
					data_mem_write_valid <= decoder_ctrl[6];
					data_mem_address <= (mode_sv32 ? translated_address : in_vaddr);
					data_mem_write_data <= r_data2;
					if (decoder_ctrl[6] && (in_vaddr == UART_MMIO_ADDR))
						uart <= {1'b1, r_data2[7:0]};
				end
			end
		end
endmodule
module Csr (
	clock,
	reset_n,
	csr_enb,
	csr_valid,
	csr_wr,
	csr_cmd,
	csr_use_imm,
	csr_addr,
	csr_read_addr,
	csr_old_value,
	csr_rs1_val,
	csr_zimm,
	csr_rdata,
	set_trap,
	trap_sepc,
	trap_scause,
	trap_stval,
	do_sret,
	set_mtrap,
	trap_mepc,
	trap_mcause,
	do_mret,
	set_msip,
	clr_msip,
	set_mtip,
	clr_mtip,
	set_meip,
	clr_meip,
	priv_mode,
	out_mstatus,
	out_medeleg,
	out_mie,
	out_mip,
	out_mtvec,
	out_mepc,
	out_mcause,
	out_sstatus,
	out_stvec,
	out_sepc,
	out_scause,
	out_stval,
	out_satp,
	out_DCACHE_CTRL,
	out_DMA_CTRL,
	out_DMA_WORDS,
	out_DMA_SRC,
	out_DMA_DST,
	in_DMA_STATUS,
	out_SA_CTRL,
	out_SA_SIZE,
	in_SA_STATUS,
	out_SA_ADDR_A,
	out_SA_ADDR_B,
	out_SA_ADDR_C,
	out_CPU_MON_CTRL,
	in_CPU_MON_CYCLE
);
	reg _sv2v_0;
	input wire clock;
	input wire reset_n;
	input wire csr_enb;
	input wire csr_valid;
	input wire csr_wr;
	input wire [1:0] csr_cmd;
	input wire csr_use_imm;
	input wire [11:0] csr_addr;
	input wire [11:0] csr_read_addr;
	input wire [31:0] csr_old_value;
	input wire [31:0] csr_rs1_val;
	input wire [4:0] csr_zimm;
	output reg [31:0] csr_rdata;
	input wire set_trap;
	input wire [31:0] trap_sepc;
	input wire [31:0] trap_scause;
	input wire [31:0] trap_stval;
	input wire do_sret;
	input wire set_mtrap;
	input wire [31:0] trap_mepc;
	input wire [31:0] trap_mcause;
	input wire do_mret;
	input wire set_msip;
	input wire clr_msip;
	input wire set_mtip;
	input wire clr_mtip;
	input wire set_meip;
	input wire clr_meip;
	output reg [1:0] priv_mode;
	output reg [31:0] out_mstatus;
	output reg [31:0] out_medeleg;
	output reg [31:0] out_mie;
	output reg [31:0] out_mip;
	output reg [31:0] out_mtvec;
	output reg [31:0] out_mepc;
	output reg [31:0] out_mcause;
	output reg [31:0] out_sstatus;
	output reg [31:0] out_stvec;
	output reg [31:0] out_sepc;
	output reg [31:0] out_scause;
	output reg [31:0] out_stval;
	output reg [31:0] out_satp;
	output reg [31:0] out_DCACHE_CTRL;
	output reg [31:0] out_DMA_CTRL;
	output reg [31:0] out_DMA_WORDS;
	output reg [31:0] out_DMA_SRC;
	output reg [31:0] out_DMA_DST;
	input wire [31:0] in_DMA_STATUS;
	output reg [31:0] out_SA_CTRL;
	output reg [31:0] out_SA_SIZE;
	input wire [31:0] in_SA_STATUS;
	output reg [31:0] out_SA_ADDR_A;
	output reg [31:0] out_SA_ADDR_B;
	output reg [31:0] out_SA_ADDR_C;
	output reg [31:0] out_CPU_MON_CTRL;
	input wire [31:0] in_CPU_MON_CYCLE;
	localparam [31:0] SA_ADDR_A = 32'h00020000;
	localparam [31:0] SA_ADDR_B = 32'h00020010;
	localparam [31:0] SA_ADDR_C = 32'h00020020;
	localparam [1:0] PRIV_U = 2'b00;
	localparam [1:0] PRIV_S = 2'b01;
	localparam [1:0] PRIV_M = 2'b11;
	reg [31:0] csr_mstatus;
	reg [31:0] csr_medeleg;
	localparam [31:0] CSR_MISA = 32'h40140100;
	reg [31:0] csr_mie;
	reg [31:0] csr_mip;
	reg [31:0] csr_mtvec;
	reg [31:0] csr_mscratch;
	reg [31:0] csr_mepc;
	reg [31:0] csr_mcause;
	reg [31:0] csr_mtval;
	localparam signed [31:0] S_MXR_BIT = 19;
	localparam signed [31:0] S_SIE_BIT = 1;
	localparam signed [31:0] S_SPIE_BIT = 5;
	localparam signed [31:0] S_SPP_BIT = 8;
	localparam signed [31:0] S_SUM_BIT = 18;
	localparam [31:0] SSTATUS_MASK = ((((32'h00000001 << S_SIE_BIT) | (32'h00000001 << S_SPIE_BIT)) | (32'h00000001 << S_SPP_BIT)) | (32'h00000001 << S_SUM_BIT)) | (32'h00000001 << S_MXR_BIT);
	wire [31:0] csr_sstatus = csr_mstatus & SSTATUS_MASK;
	reg [31:0] csr_sie;
	reg [31:0] csr_stvec;
	reg [31:0] csr_sscratch;
	reg [31:0] csr_sepc;
	reg [31:0] csr_scause;
	reg [31:0] csr_stval;
	reg [31:0] csr_satp;
	reg [1:0] csr_priv_mode;
	reg [31:0] csr_DCACHE_CTRL;
	reg [31:0] csr_DMA_CTRL;
	reg [31:0] csr_DMA_WORDS;
	reg [31:0] csr_DMA_SRC;
	reg [31:0] csr_DMA_DST;
	reg [31:0] csr_DMA_STATUS;
	reg [31:0] csr_SA_CTRL;
	reg [31:0] csr_SA_SIZE;
	reg [31:0] csr_SA_STATUS;
	reg [31:0] csr_SA_ADDR_A;
	reg [31:0] csr_SA_ADDR_B;
	reg [31:0] csr_SA_ADDR_C;
	reg [31:0] csr_CPU_MON_CTRL;
	localparam [31:0] MSIP_MASK = 32'h00000001 << 3;
	localparam [31:0] MTIP_MASK = 32'h00000001 << 7;
	localparam [31:0] MEIP_MASK = 32'h00000001 << 11;
	localparam [31:0] MIRQ_MASK = (MSIP_MASK | MTIP_MASK) | MEIP_MASK;
	localparam [31:0] SSIP_MASK = 32'h00000001 << 1;
	localparam [31:0] STIP_MASK = 32'h00000001 << 5;
	localparam [31:0] SEIP_MASK = 32'h00000001 << 9;
	localparam [31:0] SIRQ_MASK = (SSIP_MASK | STIP_MASK) | SEIP_MASK;
	function automatic [31:0] pack_tvec_direct;
		input reg [31:0] v;
		pack_tvec_direct = {v[31:2], 2'b00};
	endfunction
	function automatic [31:0] pack_epc;
		input reg [31:0] v;
		pack_epc = {v[31:2], 2'b00};
	endfunction
	function automatic [31:0] pack_satp_sv32;
		input reg [31:0] v;
		begin
			pack_satp_sv32 = 32'b00000000000000000000000000000000;
			pack_satp_sv32[31] = v[31];
			pack_satp_sv32[30:22] = v[30:22];
			pack_satp_sv32[21:0] = v[21:0];
		end
	endfunction
	function automatic [31:0] sip_view;
		input reg [31:0] mip;
		reg [31:0] v;
		begin
			v = 32'b00000000000000000000000000000000;
			v[1] = mip[3];
			v[5] = mip[7];
			v[9] = mip[11];
			sip_view = v;
		end
	endfunction
	wire [31:0] csr_wr_val;
	wire side_effect_none_rs;
	assign csr_wr_val = (csr_use_imm ? {27'b000000000000000000000000000, csr_zimm} : csr_rs1_val);
	assign side_effect_none_rs = (csr_use_imm ? csr_zimm == 5'd0 : csr_rs1_val == 32'd0);
	function automatic [31:0] csr_apply;
		input reg [1:0] cmd;
		input reg no_side_effect_rs;
		input reg [31:0] oldv;
		input reg [31:0] wv;
		case (cmd)
			2'b00: csr_apply = wv;
			2'b01: csr_apply = (no_side_effect_rs ? oldv : oldv | wv);
			2'b10: csr_apply = (no_side_effect_rs ? oldv : oldv & ~wv);
			default: csr_apply = oldv;
		endcase
	endfunction
	wire trap_to_s;
	assign trap_to_s = (priv_mode != PRIV_M) && csr_medeleg[trap_scause];
	always @(*) begin
		if (_sv2v_0)
			;
		out_mstatus = csr_mstatus;
		out_medeleg = csr_medeleg;
		out_mie = csr_mie;
		out_mip = csr_mip;
		out_mtvec = csr_mtvec;
		out_mepc = csr_mepc;
		out_mcause = csr_mcause;
		out_sstatus = csr_sstatus;
		out_stvec = csr_stvec;
		out_sepc = csr_sepc;
		out_scause = csr_scause;
		out_stval = csr_stval;
		out_satp = csr_satp;
		priv_mode = csr_priv_mode;
		out_DCACHE_CTRL = csr_DCACHE_CTRL;
		out_DMA_CTRL = csr_DMA_CTRL;
		out_DMA_WORDS = csr_DMA_WORDS;
		out_DMA_SRC = csr_DMA_SRC;
		out_DMA_DST = csr_DMA_DST;
		out_SA_CTRL = csr_SA_CTRL;
		out_SA_SIZE = csr_SA_SIZE;
		out_SA_ADDR_A = csr_SA_ADDR_A;
		out_SA_ADDR_B = csr_SA_ADDR_B;
		out_SA_ADDR_C = csr_SA_ADDR_C;
		out_CPU_MON_CTRL = csr_CPU_MON_CTRL;
	end
	always @(posedge clock or negedge reset_n)
		if (!reset_n) begin
			csr_DMA_STATUS <= 32'd0;
			csr_SA_STATUS <= 32'd0;
		end
		else if (csr_valid) begin
			csr_DMA_STATUS <= in_DMA_STATUS;
			csr_SA_STATUS <= in_SA_STATUS;
		end
	function automatic [31:0] csr_read_mux;
		input reg [11:0] a;
		case (a)
			12'h100: csr_read_mux = csr_sstatus & SSTATUS_MASK;
			12'h104: csr_read_mux = csr_sie & SIRQ_MASK;
			12'h105: csr_read_mux = csr_stvec;
			12'h140: csr_read_mux = csr_sscratch;
			12'h141: csr_read_mux = csr_sepc;
			12'h142: csr_read_mux = csr_scause;
			12'h143: csr_read_mux = csr_stval;
			12'h144: csr_read_mux = sip_view(csr_mip);
			12'h180: csr_read_mux = csr_satp;
			12'h300: csr_read_mux = csr_mstatus;
			12'h301: csr_read_mux = CSR_MISA;
			12'h302: csr_read_mux = csr_medeleg;
			12'h304: csr_read_mux = csr_mie & MIRQ_MASK;
			12'h305: csr_read_mux = csr_mtvec;
			12'h340: csr_read_mux = csr_mscratch;
			12'h341: csr_read_mux = csr_mepc;
			12'h342: csr_read_mux = csr_mcause;
			12'h343: csr_read_mux = csr_mtval;
			12'h344: csr_read_mux = csr_mip & MIRQ_MASK;
			12'h7f0: csr_read_mux = csr_DMA_STATUS;
			12'h7c8: csr_read_mux = csr_SA_STATUS;
			12'hbc4: csr_read_mux = in_CPU_MON_CYCLE;
			default: csr_read_mux = 32'b00000000000000000000000000000000;
		endcase
	endfunction
	wire [31:0] oldv;
	wire [31:0] newv;
	always @(csr_read_addr or in_CPU_MON_CYCLE or csr_SA_STATUS or csr_DMA_STATUS or csr_mip or csr_mtval or csr_mcause or csr_mepc or csr_mscratch or csr_mtvec or csr_mie or csr_medeleg or csr_mstatus or csr_satp or csr_stval or csr_scause or csr_sepc or csr_sscratch or csr_stvec or csr_sie or csr_sstatus or _sv2v_0) begin
		if (_sv2v_0)
			;
		csr_rdata = csr_read_mux(csr_read_addr);
	end
	assign oldv = csr_old_value;
	assign newv = csr_apply(csr_cmd, side_effect_none_rs, oldv, csr_wr_val);
	always @(posedge clock or negedge reset_n)
		if (!reset_n) begin
			csr_priv_mode <= PRIV_M;
			csr_mstatus <= 32'h00001800;
			csr_medeleg <= 32'b00000000000000000000000000000000;
			csr_mie <= 32'b00000000000000000000000000000000;
			csr_mtvec <= 32'b00000000000000000000000000000000;
			csr_mscratch <= 32'b00000000000000000000000000000000;
			csr_mepc <= 32'b00000000000000000000000000000000;
			csr_mcause <= 32'b00000000000000000000000000000000;
			csr_mtval <= 32'b00000000000000000000000000000000;
			csr_mip <= 32'b00000000000000000000000000000000;
			csr_sie <= 32'b00000000000000000000000000000000;
			csr_stvec <= 32'b00000000000000000000000000000000;
			csr_sscratch <= 32'b00000000000000000000000000000000;
			csr_sepc <= 32'b00000000000000000000000000000000;
			csr_scause <= 32'b00000000000000000000000000000000;
			csr_stval <= 32'b00000000000000000000000000000000;
			csr_satp <= 32'b00000000000000000000000000000000;
			csr_DCACHE_CTRL <= 32'b00000000000000000000000000000000;
			csr_DMA_CTRL <= 32'b00000000000000000000000000000000;
			csr_DMA_WORDS <= 32'b00000000000000000000000000000000;
			csr_DMA_SRC <= 32'b00000000000000000000000000000000;
			csr_DMA_DST <= 32'b00000000000000000000000000000000;
			csr_SA_CTRL <= 32'b00000000000000000000000000000000;
			csr_SA_SIZE <= 32'b00000000000000000000000000000000;
			csr_SA_ADDR_A <= SA_ADDR_A;
			csr_SA_ADDR_B <= SA_ADDR_B;
			csr_SA_ADDR_C <= SA_ADDR_C;
			csr_CPU_MON_CTRL <= 32'b00000000000000000000000000000000;
		end
		else begin
			if (csr_wr & csr_enb)
				case (csr_addr)
					12'h100: csr_mstatus <= (csr_mstatus & ~SSTATUS_MASK) | (newv & SSTATUS_MASK);
					12'h104: csr_sie <= newv & SIRQ_MASK;
					12'h105: csr_stvec <= pack_tvec_direct(newv);
					12'h140: csr_sscratch <= newv;
					12'h141: csr_sepc <= pack_epc(newv);
					12'h142: csr_scause <= newv;
					12'h143: csr_stval <= newv;
					12'h144:
						if (!side_effect_none_rs)
							csr_mip[3] <= newv[1];
					12'h180:
						if ((priv_mode == PRIV_M) || ((priv_mode == PRIV_S) && !csr_mstatus[20]))
							csr_satp <= pack_satp_sv32(newv);
					12'h300: csr_mstatus <= newv;
					12'h302: csr_medeleg <= newv;
					12'h301:
						;
					12'h304: csr_mie <= newv & MIRQ_MASK;
					12'h305: csr_mtvec <= pack_tvec_direct(newv);
					12'h340: csr_mscratch <= newv;
					12'h341: csr_mepc <= pack_epc(newv);
					12'h342: csr_mcause <= newv;
					12'h343: csr_mtval <= newv;
					12'h344: csr_mip <= newv & MIRQ_MASK;
					12'h7f0: csr_DCACHE_CTRL <= newv;
					12'h7e0: csr_DMA_CTRL <= newv;
					12'h7e4: csr_DMA_WORDS <= newv;
					12'h7e8: csr_DMA_SRC <= newv;
					12'h7ec: csr_DMA_DST <= newv;
					12'h7c0: csr_SA_CTRL <= newv;
					12'h7c4: csr_SA_SIZE <= newv;
					12'h7d0: csr_SA_ADDR_A <= newv;
					12'h7d4: csr_SA_ADDR_B <= newv;
					12'h7d8: csr_SA_ADDR_C <= newv;
					12'hbc0: csr_CPU_MON_CTRL <= newv;
					default:
						;
				endcase
			if (set_trap) begin
				if (trap_to_s) begin
					csr_priv_mode <= PRIV_S;
					csr_sepc <= pack_epc(trap_sepc);
					csr_scause <= trap_scause;
					csr_stval <= trap_stval;
					csr_mstatus[S_SPIE_BIT] <= csr_sstatus[S_SIE_BIT];
					csr_mstatus[S_SIE_BIT] <= 1'b0;
					csr_mstatus[S_SPP_BIT] <= priv_mode[0];
				end
				else begin
					csr_priv_mode <= PRIV_M;
					csr_mepc <= pack_epc(trap_sepc);
					csr_mcause <= trap_scause;
					csr_mtval <= trap_stval;
					csr_mstatus[7] <= csr_mstatus[3];
					csr_mstatus[3] <= 1'b0;
					csr_mstatus[12:11] <= priv_mode;
				end
			end
			if (csr_enb) begin
				if (do_sret) begin
					csr_priv_mode <= {1'b0, csr_sstatus[S_SPP_BIT]};
					csr_mstatus[17] <= 1'b0;
					csr_sepc <= pack_epc(csr_sepc);
					csr_mstatus[S_SIE_BIT] <= csr_sstatus[S_SPIE_BIT];
					csr_mstatus[S_SPIE_BIT] <= 1'b1;
					csr_mstatus[S_SPP_BIT] <= 1'b0;
				end
				if (do_mret) begin
					csr_priv_mode <= csr_mstatus[12:11];
					if (csr_mstatus[12:11] != PRIV_M)
						csr_mstatus[17] <= 1'b0;
					csr_mstatus[3] <= csr_mstatus[7];
					csr_mstatus[7] <= 1'b1;
					csr_mstatus[12:11] <= 2'b00;
				end
			end
			if (set_mtrap) begin
				csr_priv_mode <= PRIV_M;
				csr_mepc <= pack_epc(trap_mepc);
				csr_mcause <= trap_mcause;
				csr_mstatus[7] <= csr_mstatus[3];
				csr_mstatus[3] <= 1'b0;
				csr_mstatus[12:11] <= priv_mode;
			end
			if (set_msip)
				csr_mip[3] <= 1'b1;
			if (clr_msip)
				csr_mip[3] <= 1'b0;
			if (set_mtip)
				csr_mip[7] <= 1'b1;
			if (clr_mtip)
				csr_mip[7] <= 1'b0;
			if (set_meip)
				csr_mip[11] <= 1'b1;
			if (clr_meip)
				csr_mip[11] <= 1'b0;
		end
	initial _sv2v_0 = 0;
endmodule
module Decoder (
	clock,
	reset_n,
	decode_enb,
	opcode,
	in_pc,
	current_priv,
	tvm,
	decode_done,
	decoder_ctrl
);
	reg _sv2v_0;
	parameter [0:0] ENABLE_PULP = 1'b1;
	input wire clock;
	input wire reset_n;
	input wire decode_enb;
	input wire [31:0] opcode;
	input wire [31:0] in_pc;
	input wire [1:0] current_priv;
	input wire tvm;
	output reg decode_done;
	output reg [129:0] decoder_ctrl;
	localparam [1:0] PRIV_U = 2'b00;
	localparam [1:0] PRIV_S = 2'b01;
	localparam [1:0] PRIV_M = 2'b11;
	wire [4:0] r_addr1_w;
	wire [4:0] r_addr2_w;
	wire [4:0] w_addr_w;
	wire [31:0] imm_w;
	wire [4:0] alucon_w;
	wire [2:0] funct3_w;
	wire op1sel_w;
	wire op2sel_w;
	wire mem_rw_w;
	wire rf_wen_w;
	wire [1:0] wb_sel_w;
	wire [1:0] pc_sel_w;
	wire [6:0] op = opcode[6:0];
	localparam [6:0] RFORMAT = 7'b0110011;
	localparam [6:0] IFORMAT_ALU = 7'b0010011;
	localparam [6:0] IFORMAT_LOAD = 7'b0000011;
	localparam [6:0] SFORMAT = 7'b0100011;
	localparam [6:0] SBFORMAT = 7'b1100011;
	localparam [6:0] UFORMAT_LUI = 7'b0110111;
	localparam [6:0] UFORMAT_AUIPC = 7'b0010111;
	localparam [6:0] UJFORMAT = 7'b1101111;
	localparam [6:0] IFORMAT_JALR = 7'b1100111;
	localparam [6:0] ECALLEBREAK = 7'b1110011;
	localparam [6:0] FENCE = 7'b0001111;
	localparam [6:0] MULDIV = 7'b0110011;
	wire is_cv_dotup_h = ENABLE_PULP && ((opcode & 32'hfe00707f) == 32'h8000007b);
	wire is_cv_dotsp_b = ENABLE_PULP && ((opcode & 32'hfe00707f) == 32'h9000107b);
	wire is_pulp = is_cv_dotup_h || is_cv_dotsp_b;
	wire illegal_pulp = (op == 7'h7b) && !is_pulp;
	wire custom0 = op == 7'h0b;
	wire rol16 = (custom0 && (opcode[31:20] == 0)) && (opcode[14:12] == 0);
	wire add16 = (custom0 && (opcode[31:25] == 0)) && (opcode[14:12] == 1);
	wire chain16 = (custom0 && (opcode[31:25] == 0)) && (opcode[14:12] == 2);
	wire lut4 = (custom0 && (opcode[31:25] == 0)) && (opcode[14:12] == 3);
	wire bext = (opcode & 32'hfe00707f) == 32'h48005033;
	wire accel = (((rol16 || add16) || chain16) || lut4) || bext;
	wire is_system = op == ECALLEBREAK;
	wire [2:0] sys_f3 = opcode[14:12];
	wire is_sfence_vma_w = ((is_system && (sys_f3 == 3'b000)) && (opcode[31:25] == 7'b0001001)) && (opcode[11:7] == 5'b00000);
	wire is_trap_like = (is_system && (sys_f3 == 3'b000)) && !is_sfence_vma_w;
	wire is_ecall_w = (is_system && (sys_f3 == 3'b000)) && (opcode[31:20] == 12'h000);
	wire is_sret_w = (is_system && (sys_f3 == 3'b000)) && (opcode[31:20] == 12'h102);
	wire is_mret_w = (is_system && (sys_f3 == 3'b000)) && (opcode[31:20] == 12'h302);
	wire raise_illegal_instruction_sw = is_sret_w && (current_priv != PRIV_S);
	wire raise_illegal_instruction_mw = is_mret_w && (current_priv != PRIV_M);
	wire is_fence_family = opcode[6:0] == FENCE;
	wire is_fence_w = is_fence_family && (opcode[14:12] == 3'b000);
	wire is_fence_i_w = ((is_fence_family && (opcode[14:12] == 3'b001)) && (opcode[19:15] == 5'b00000)) && (opcode[11:7] == 5'b00000);
	wire is_csrrw = is_system && (sys_f3 == 3'b001);
	wire is_csrrs = is_system && (sys_f3 == 3'b010);
	wire is_csrrc = is_system && (sys_f3 == 3'b011);
	wire is_csrrwi = is_system && (sys_f3 == 3'b101);
	wire is_csrrsi = is_system && (sys_f3 == 3'b110);
	wire is_csrrci = is_system && (sys_f3 == 3'b111);
	wire is_csri = (is_csrrwi | is_csrrsi) | is_csrrci;
	wire is_csr_any = ((is_csrrw | is_csrrs) | is_csrrc) | is_csri;
	wire illegal_vm = (is_sfence_vma_w || (is_csr_any && (opcode[31:20] == 12'h180))) && ((current_priv == PRIV_U) || ((current_priv == PRIV_S) && tvm));
	wire [1:0] csr_cmd_norm = (is_csrrw | is_csrrwi ? 2'b00 : (is_csrrs | is_csrrsi ? 2'b01 : (is_csrrc | is_csrrci ? 2'b10 : 2'b00)));
	wire [11:0] csr_addr_w = opcode[31:20];
	assign r_addr1_w = (op == UFORMAT_LUI ? 5'b00000 : (is_csri ? 5'b00000 : opcode[19:15]));
	assign r_addr2_w = opcode[24:20];
	assign w_addr_w = opcode[11:7];
	wire [31:0] imm_i;
	wire [31:0] imm_s;
	wire [31:0] imm_b;
	wire [31:0] imm_u;
	wire [31:0] imm_j;
	assign imm_i = {{20 {opcode[31]}}, opcode[31:20]};
	assign imm_s = {{20 {opcode[31]}}, opcode[31:25], opcode[11:7]};
	assign imm_b = {{19 {opcode[31]}}, opcode[31], opcode[7], opcode[30:25], opcode[11:8], 1'b0};
	assign imm_u = {opcode[31:12], 12'b000000000000};
	assign imm_j = {{11 {opcode[31]}}, opcode[31], opcode[19:12], opcode[20], opcode[30:21], 1'b0};
	assign imm_w = (op == UJFORMAT ? imm_j : (op == SBFORMAT ? imm_b : (op == SFORMAT ? imm_s : (((op == IFORMAT_ALU) || (op == IFORMAT_LOAD)) || (op == IFORMAT_JALR) ? imm_i : ((op == UFORMAT_LUI) || (op == UFORMAT_AUIPC) ? imm_u : 32'b00000000000000000000000000000000)))));
	wire is_mul;
	wire is_mulh;
	wire is_mulhsu;
	wire is_mulhu;
	wire is_div;
	wire is_divu;
	wire is_rem;
	wire is_remu;
	assign is_mul = ((op == RFORMAT) && (opcode[31:25] == 7'b0000001)) && (opcode[14:12] == 3'b000);
	assign is_mulh = ((op == RFORMAT) && (opcode[31:25] == 7'b0000001)) && (opcode[14:12] == 3'b001);
	assign is_mulhsu = ((op == RFORMAT) && (opcode[31:25] == 7'b0000001)) && (opcode[14:12] == 3'b010);
	assign is_mulhu = ((op == RFORMAT) && (opcode[31:25] == 7'b0000001)) && (opcode[14:12] == 3'b011);
	assign is_div = ((op == RFORMAT) && (opcode[31:25] == 7'b0000001)) && (opcode[14:12] == 3'b100);
	assign is_divu = ((op == RFORMAT) && (opcode[31:25] == 7'b0000001)) && (opcode[14:12] == 3'b101);
	assign is_rem = ((op == RFORMAT) && (opcode[31:25] == 7'b0000001)) && (opcode[14:12] == 3'b110);
	assign is_remu = ((op == RFORMAT) && (opcode[31:25] == 7'b0000001)) && (opcode[14:12] == 3'b111);
	wire raise_illegal_instruction_alu = 0;
	localparam [4:0] PSC_Types_ALU_CV_DOTSP_B = 5'b01001;
	localparam [4:0] PSC_Types_ALU_CV_DOTUP_H = 5'b01000;
	assign alucon_w = (rol16 ? 5'd10 : (add16 ? 5'd11 : (chain16 ? 5'd12 : (lut4 ? 5'd13 : (bext ? 5'd14 : (is_cv_dotup_h ? PSC_Types_ALU_CV_DOTUP_H : (is_cv_dotsp_b ? PSC_Types_ALU_CV_DOTSP_B : (is_mul ? 5'b11000 : (is_mulh ? 5'b11001 : (is_mulhsu ? 5'b11010 : (is_mulhu ? 5'b11011 : (is_div ? 5'b11100 : (is_divu ? 5'b11101 : (is_rem ? 5'b11110 : (is_remu ? 5'b11111 : (op == RFORMAT ? {opcode[30], opcode[25], opcode[14:12]} : ((op == IFORMAT_ALU) && (opcode[14:12] == 3'b101) ? {opcode[30], opcode[25], opcode[14:12]} : (op == IFORMAT_ALU ? {2'b00, opcode[14:12]} : 5'b00000))))))))))))))))));
	assign funct3_w = opcode[14:12];
	assign op1sel_w = (((op == SBFORMAT) || (op == UFORMAT_AUIPC)) || (op == UJFORMAT) ? 1'b1 : 1'b0);
	assign op2sel_w = ((((op == RFORMAT) || (op == MULDIV)) || accel) || is_pulp ? 1'b0 : 1'b1);
	assign mem_rw_w = (op == SFORMAT ? 1'b1 : 1'b0);
	assign wb_sel_w = (op == IFORMAT_LOAD ? 2'b01 : ((op == UJFORMAT) || (op == IFORMAT_JALR) ? 2'b10 : (is_csr_any ? 2'b11 : 2'b00)));
	wire rf_wen_noncsr = ((((((((accel || is_pulp) || ((op == RFORMAT) && ({opcode[31], opcode[29:25]} == 6'b000000))) || ((op == MULDIV) && (opcode[31:25] == 7'b0000001))) || ((op == IFORMAT_ALU) && (((((((({opcode[31:25], opcode[14:12]} == 10'b0000000001) || ({opcode[31], opcode[29:25], opcode[14:12]} == 9'b000000101)) || (opcode[14:12] == 3'b000)) || (opcode[14:12] == 3'b010)) || (opcode[14:12] == 3'b011)) || (opcode[14:12] == 3'b100)) || (opcode[14:12] == 3'b110)) || (opcode[14:12] == 3'b111)))) || (op == IFORMAT_LOAD)) || (op == UFORMAT_LUI)) || (op == UFORMAT_AUIPC)) || (op == UJFORMAT)) || (op == IFORMAT_JALR);
	assign rf_wen_w = (is_csr_any ? w_addr_w != 5'b00000 : rf_wen_noncsr);
	assign pc_sel_w = (op == SBFORMAT ? 2'b01 : (((op == UJFORMAT) || (op == IFORMAT_JALR)) || is_trap_like ? 2'b10 : 2'b00));
	wire csr_wr_w = is_csr_any && !illegal_vm;
	wire [1:0] csr_cmd_w = csr_cmd_norm;
	wire csr_use_imm_w = is_csri;
	wire [11:0] csr_addr_mux = csr_addr_w;
	wire [4:0] csr_zimm_w = opcode[19:15];
	wire is_load_w = op == IFORMAT_LOAD;
	wire is_store_w = op == SFORMAT;
	wire use_rs1_w = ((((((((((accel || is_pulp) || (op == RFORMAT)) || (op == IFORMAT_ALU)) || (op == IFORMAT_LOAD)) || (op == SFORMAT)) || (op == SBFORMAT)) || (op == IFORMAT_JALR)) || is_csrrw) || is_csrrs) || is_csrrc) || is_sfence_vma_w;
	wire use_rs2_w = ((((accel || is_pulp) || (op == RFORMAT)) || (op == SFORMAT)) || (op == SBFORMAT)) || is_sfence_vma_w;
	wire is_R_type_w = ((op == RFORMAT) || accel) || is_pulp;
	wire is_op_imm_w = op == IFORMAT_ALU;
	wire is_nop;
	assign is_nop = opcode == 32'h00000013;
	wire is_mul_div_w = ((((((is_mul | is_mulh) | is_mulhsu) | is_mulhu) | is_div) | is_divu) | is_rem) | is_remu;
	wire is_pipeline_memory_w = (is_load_w && (((((funct3_w == 3'b000) || (funct3_w == 3'b001)) || (funct3_w == 3'b010)) || (funct3_w == 3'b100)) || (funct3_w == 3'b101))) || (is_store_w && (((funct3_w == 3'b000) || (funct3_w == 3'b001)) || (funct3_w == 3'b010)));
	wire pipeline_type_w = (is_R_type_w || is_op_imm_w) || is_pipeline_memory_w;
	reg [129:0] decoder_ctrl_next;
	always @(*) begin
		decoder_ctrl_next[129-:5] = r_addr1_w;
		decoder_ctrl_next[124-:5] = r_addr2_w;
		decoder_ctrl_next[119-:5] = w_addr_w;
		decoder_ctrl_next[114-:32] = imm_w;
		decoder_ctrl_next[82-:5] = alucon_w;
		decoder_ctrl_next[77-:3] = funct3_w;
		decoder_ctrl_next[74] = op1sel_w;
		decoder_ctrl_next[73] = op2sel_w;
		decoder_ctrl_next[72] = mem_rw_w;
		decoder_ctrl_next[71] = rf_wen_w;
		decoder_ctrl_next[70-:2] = wb_sel_w;
		decoder_ctrl_next[68-:2] = pc_sel_w;
		decoder_ctrl_next[34] = is_fence_w;
		decoder_ctrl_next[33] = is_fence_i_w;
		decoder_ctrl_next[32] = is_sfence_vma_w && !illegal_vm;
		decoder_ctrl_next[31] = csr_wr_w;
		decoder_ctrl_next[30-:2] = csr_cmd_w;
		decoder_ctrl_next[28] = csr_use_imm_w;
		decoder_ctrl_next[27-:12] = csr_addr_mux;
		decoder_ctrl_next[15-:5] = csr_zimm_w;
		decoder_ctrl_next[10] = is_sret_w;
		decoder_ctrl_next[9] = is_mret_w;
		decoder_ctrl_next[8] = is_ecall_w;
		decoder_ctrl_next[7] = is_load_w;
		decoder_ctrl_next[6] = is_store_w;
		decoder_ctrl_next[5] = use_rs1_w;
		decoder_ctrl_next[4] = use_rs2_w;
		decoder_ctrl_next[3] = is_R_type_w;
		decoder_ctrl_next[2] = is_op_imm_w;
		decoder_ctrl_next[1] = pipeline_type_w;
		decoder_ctrl_next[66-:32] = in_pc;
		decoder_ctrl_next[0] = ((((raise_illegal_instruction_sw | raise_illegal_instruction_mw) | raise_illegal_instruction_alu) | illegal_pulp) | (custom0 && !accel)) | illegal_vm;
	end
	always @(*) begin
		if (_sv2v_0)
			;
		decoder_ctrl = decoder_ctrl_next;
		decode_done = decode_enb;
	end
	initial _sv2v_0 = 0;
endmodule
module Execute (
	clock,
	reset_n,
	execute_enb,
	reg_data_addr1,
	reg_data_addr2,
	decoder_ctrl,
	alu_data,
	r_data1,
	r_data2,
	out_pc,
	busy,
	done
);
	reg _sv2v_0;
	parameter [0:0] ENABLE_MUL = 1'b1;
	parameter [0:0] ENABLE_DIV = 1'b1;
	parameter [0:0] ENABLE_PULP = 1'b1;
	input wire clock;
	input wire reset_n;
	input wire execute_enb;
	input wire [31:0] reg_data_addr1;
	input wire [31:0] reg_data_addr2;
	input wire [129:0] decoder_ctrl;
	output reg [31:0] alu_data;
	output reg [31:0] r_data1;
	output reg [31:0] r_data2;
	output reg [31:0] out_pc;
	output reg busy;
	output reg done;
	reg [1:0] state;
	wire [31:0] operand_1;
	wire [31:0] operand_2;
	reg [31:0] multi_result;
	wire is_div_op;
	wire is_mul_op;
	wire div_start;
	wire div_busy;
	wire div_done;
	wire div_signed;
	wire mul_start;
	wire mul_busy;
	wire mul_done;
	wire [31:0] div_quotient;
	wire [31:0] div_remainder;
	wire [31:0] mul_out;
	assign operand_1 = (decoder_ctrl[74] ? decoder_ctrl[66-:32] : reg_data_addr1);
	assign operand_2 = (decoder_ctrl[73] ? decoder_ctrl[114-:32] : reg_data_addr2);
	assign is_div_op = ENABLE_DIV && (decoder_ctrl[82:80] == 3'b111);
	localparam [4:0] PSC_Types_ALU_CV_DOTSP_B = 5'b01001;
	localparam [4:0] PSC_Types_ALU_CV_DOTUP_H = 5'b01000;
	assign is_mul_op = ENABLE_MUL && ((decoder_ctrl[82:80] == 3'b110) || (ENABLE_PULP && ((decoder_ctrl[82-:5] == PSC_Types_ALU_CV_DOTUP_H) || (decoder_ctrl[82-:5] == PSC_Types_ALU_CV_DOTSP_B))));
	assign div_signed = (decoder_ctrl[82-:5] == 5'b11100) || (decoder_ctrl[82-:5] == 5'b11110);
	assign div_start = (execute_enb && (state == 2'd0)) && is_div_op;
	assign mul_start = (execute_enb && (state == 2'd0)) && is_mul_op;
	Execute_Divider u_divider(
		.clk(clock),
		.reset_n(reset_n),
		.start(div_start),
		.signed_mode(div_signed),
		.dividend(operand_1),
		.divisor(operand_2),
		.busy(div_busy),
		.done(div_done),
		.quotient(div_quotient),
		.remainder(div_remainder)
	);
	Execute_Mul #(.ENABLE_PULP(ENABLE_PULP)) u_multiplier(
		.clk(clock),
		.reset_n(reset_n),
		.start(mul_start),
		.alucon(decoder_ctrl[79:78]),
		.dotup_h(ENABLE_PULP && (decoder_ctrl[82-:5] == PSC_Types_ALU_CV_DOTUP_H)),
		.dotsp_b(ENABLE_PULP && (decoder_ctrl[82-:5] == PSC_Types_ALU_CV_DOTSP_B)),
		.data_1(operand_1),
		.data_2(operand_2),
		.busy(mul_busy),
		.done(mul_done),
		.mul_out(mul_out)
	);
	function automatic [31:0] alu_exec;
		input reg [4:0] control;
		input reg [31:0] data1;
		input reg [31:0] data2;
		reg [15:0] lo;
		reg [15:0] hi;
		begin
			lo = {data1[14:0], data1[15]};
			hi = {data1[30:16], data1[31]};
			case (control)
				5'd10: alu_exec = {hi, lo};
				5'd11: alu_exec = {data1[31:16] + data2[31:16], data1[15:0] + data2[15:0]};
				5'd12: alu_exec = {hi + data1[15:0], lo + data2[31:16]};
				5'd13: alu_exec = {31'd0, data1[{1'b0, data2[3:0]}]};
				5'd14: alu_exec = {31'd0, data1[data2[4:0]]};
				5'b00000: alu_exec = data1 + data2;
				5'b10000: alu_exec = data1 - data2;
				5'b00001: alu_exec = data1 << data2[4:0];
				5'b00010: alu_exec = {31'd0, $signed(data1) < $signed(data2)};
				5'b00011: alu_exec = {31'd0, data1 < data2};
				5'b00100: alu_exec = data1 ^ data2;
				5'b00101: alu_exec = data1 >> data2[4:0];
				5'b10101: alu_exec = $signed(data1) >>> data2[4:0];
				5'b00110: alu_exec = data1 | data2;
				5'b00111: alu_exec = data1 & data2;
				default: alu_exec = 32'd0;
			endcase
		end
	endfunction
	always @(*) begin
		if (_sv2v_0)
			;
		r_data1 = reg_data_addr1;
		r_data2 = reg_data_addr2;
		out_pc = decoder_ctrl[66-:32];
		busy = state != 2'd0;
		done = 1'b0;
		alu_data = alu_exec(decoder_ctrl[82-:5], operand_1, operand_2);
		if (state == 2'd3) begin
			alu_data = multi_result;
			done = execute_enb;
		end
		else if ((((state == 2'd0) && execute_enb) && !is_mul_op) && !is_div_op)
			done = 1'b1;
	end
	always @(posedge clock or negedge reset_n)
		if (!reset_n) begin
			state <= 2'd0;
			multi_result <= 32'd0;
		end
		else
			case (state)
				2'd0:
					if (div_start)
						state <= 2'd1;
					else if (mul_start)
						state <= 2'd2;
				2'd1:
					if (div_done) begin
						multi_result <= (decoder_ctrl[79] ? div_remainder : div_quotient);
						state <= 2'd3;
					end
				2'd2:
					if (mul_done) begin
						multi_result <= mul_out;
						state <= 2'd3;
					end
				2'd3:
					if (execute_enb)
						state <= 2'd0;
				default: state <= 2'd0;
			endcase
	initial _sv2v_0 = 0;
endmodule
module Execute_Divider (
	clk,
	reset_n,
	start,
	signed_mode,
	dividend,
	divisor,
	busy,
	done,
	quotient,
	remainder
);
	input wire clk;
	input wire reset_n;
	input wire start;
	input wire signed_mode;
	input wire [31:0] dividend;
	input wire [31:0] divisor;
	output wire busy;
	output wire done;
	output reg [31:0] quotient;
	output reg [31:0] remainder;
	reg [2:0] state;
	reg [31:0] dividend_abs;
	reg [31:0] divisor_abs;
	reg [31:0] quotient_reg;
	reg [32:0] remainder_reg;
	reg [5:0] count;
	reg quotient_neg;
	reg remainder_neg;
	wire dividend_is_neg;
	wire divisor_is_neg;
	wire [31:0] dividend_abs_w;
	wire [31:0] divisor_abs_w;
	wire quotient_neg_w;
	wire remainder_neg_w;
	wire [32:0] rem_shift_w;
	wire [32:0] rem_sub_w;
	wire rem_ge_div_w;
	assign busy = (state != 3'd0) && (state != 3'd4);
	assign done = state == 3'd4;
	assign dividend_is_neg = signed_mode && dividend[31];
	assign divisor_is_neg = signed_mode && divisor[31];
	assign dividend_abs_w = (dividend_is_neg ? ~dividend + 1'b1 : dividend);
	assign divisor_abs_w = (divisor_is_neg ? ~divisor + 1'b1 : divisor);
	assign quotient_neg_w = signed_mode && (dividend[31] ^ divisor[31]);
	assign remainder_neg_w = signed_mode && dividend[31];
	assign rem_shift_w = {remainder_reg[31:0], dividend_abs[31]};
	assign rem_ge_div_w = rem_shift_w >= {1'b0, divisor_abs};
	assign rem_sub_w = rem_shift_w - {1'b0, divisor_abs};
	always @(posedge clk or negedge reset_n)
		if (!reset_n) begin
			state <= 3'd0;
			dividend_abs <= 1'sb0;
			divisor_abs <= 1'sb0;
			quotient_reg <= 1'sb0;
			remainder_reg <= 1'sb0;
			count <= 1'sb0;
			quotient_neg <= 1'b0;
			remainder_neg <= 1'b0;
			quotient <= 1'sb0;
			remainder <= 1'sb0;
		end
		else
			case (state)
				3'd0:
					if (start)
						state <= 3'd1;
				3'd1: begin
					dividend_abs <= dividend_abs_w;
					divisor_abs <= divisor_abs_w;
					quotient_reg <= 1'sb0;
					remainder_reg <= 1'sb0;
					count <= 6'd32;
					quotient_neg <= quotient_neg_w;
					remainder_neg <= remainder_neg_w;
					quotient <= 1'sb0;
					remainder <= 1'sb0;
					state <= 3'd2;
				end
				3'd2:
					if (divisor_abs == 0) begin
						quotient_reg <= 32'hffffffff;
						remainder_reg <= {1'b0, dividend_abs};
						state <= 3'd3;
					end
					else begin
						dividend_abs <= {dividend_abs[30:0], 1'b0};
						remainder_reg <= (rem_ge_div_w ? rem_sub_w : rem_shift_w);
						quotient_reg <= {quotient_reg[30:0], rem_ge_div_w};
						count <= count - 1'b1;
						if (count == 1)
							state <= 3'd3;
					end
				3'd3: begin
					if (divisor_abs == 0) begin
						quotient <= 32'hffffffff;
						remainder <= dividend;
					end
					else begin
						quotient <= (quotient_neg ? ~quotient_reg + 1'b1 : quotient_reg);
						remainder <= (remainder_neg ? ~remainder_reg[31:0] + 1'b1 : remainder_reg[31:0]);
					end
					state <= 3'd4;
				end
				3'd4:
					if (!start)
						state <= 3'd0;
				default: state <= 3'd0;
			endcase
endmodule
module Execute_Mul (
	clk,
	reset_n,
	start,
	alucon,
	dotup_h,
	dotsp_b,
	data_1,
	data_2,
	busy,
	done,
	mul_out
);
	parameter [0:0] ENABLE_PULP = 1'b1;
	input wire clk;
	input wire reset_n;
	input wire start;
	input wire [1:0] alucon;
	input wire dotup_h;
	input wire dotsp_b;
	input wire [31:0] data_1;
	input wire [31:0] data_2;
	output wire busy;
	output reg done;
	output reg [31:0] mul_out;
	reg [2:0] state;
	reg signed [32:0] data_1_q;
	reg signed [32:0] data_2_q;
	reg [1:0] alucon_q;
	reg dotup_h_q;
	reg dotsp_b_q;
	reg [63:0] mul_product_q;
	wire signed [65:0] mul_product;
	wire [15:0] dot_a0;
	wire [15:0] dot_a1;
	wire [15:0] dot_b0;
	wire [15:0] dot_b1;
	reg [31:0] dot_lo;
	reg [31:0] dot_hi;
	wire [32:0] dot_sum;
	wire signed [7:0] byte_a [0:3];
	wire signed [7:0] byte_b [0:3];
	reg signed [15:0] byte_product [0:3];
	reg signed [16:0] byte_pair0;
	reg signed [16:0] byte_pair1;
	wire signed [17:0] byte_sum;
	genvar _gv_lane_1;
	generate
		for (_gv_lane_1 = 0; _gv_lane_1 < 4; _gv_lane_1 = _gv_lane_1 + 1) begin : signed_lanes
			localparam lane = _gv_lane_1;
			assign byte_a[lane] = $signed(data_1_q[lane * 8+:8]);
			assign byte_b[lane] = $signed(data_2_q[lane * 8+:8]);
		end
	endgenerate
	assign byte_sum = $signed({byte_pair0[16], byte_pair0}) + $signed({byte_pair1[16], byte_pair1});
	integer k;
	assign dot_a0 = data_1_q[15:0];
	assign dot_a1 = data_1_q[31:16];
	assign dot_b0 = data_2_q[15:0];
	assign dot_b1 = data_2_q[31:16];
	assign dot_sum = {1'b0, dot_lo} + {1'b0, dot_hi};
	assign busy = state != 3'd0;
	assign mul_product = data_1_q * data_2_q;
	always @(posedge clk or negedge reset_n)
		if (!reset_n) begin
			state <= 3'd0;
			done <= 1'b0;
			mul_out <= 32'd0;
			data_1_q <= 33'sd0;
			data_2_q <= 33'sd0;
			alucon_q <= 2'd0;
			dotup_h_q <= 1'b0;
			dotsp_b_q <= 1'b0;
			mul_product_q <= 64'd0;
			dot_lo <= 32'd0;
			dot_hi <= 32'd0;
			for (k = 0; k < 4; k = k + 1)
				byte_product[k] <= 16'sd0;
			byte_pair0 <= 17'sd0;
			byte_pair1 <= 17'sd0;
		end
		else begin
			done <= 1'b0;
			(* full_case, parallel_case *)
			case (state)
				3'd0:
					if (start) begin
						data_1_q <= {((alucon == 2'b01) || (alucon == 2'b10)) && data_1[31], data_1};
						data_2_q <= {(alucon == 2'b01) && data_2[31], data_2};
						alucon_q <= alucon;
						dotup_h_q <= ENABLE_PULP && dotup_h;
						dotsp_b_q <= ENABLE_PULP && dotsp_b;
						state <= 3'd1;
					end
				3'd1:
					if (ENABLE_PULP && dotsp_b_q) begin
						for (k = 0; k < 4; k = k + 1)
							byte_product[k] <= byte_a[k] * byte_b[k];
						state <= 3'd3;
					end
					else if (ENABLE_PULP && dotup_h_q) begin
						dot_lo <= {16'b0000000000000000, dot_a0} * {16'b0000000000000000, dot_b0};
						dot_hi <= {16'b0000000000000000, dot_a1} * {16'b0000000000000000, dot_b1};
						state <= 3'd2;
					end
					else begin
						mul_product_q <= mul_product[63:0];
						state <= 3'd5;
					end
				3'd5: begin
					mul_out <= (alucon_q == 2'b00 ? mul_product_q[31:0] : mul_product_q[63:32]);
					done <= 1'b1;
					state <= 3'd0;
				end
				3'd2: begin
					mul_out <= dot_sum[31:0];
					done <= 1'b1;
					state <= 3'd0;
				end
				3'd3: begin
					byte_pair0 <= $signed({byte_product[0][15], byte_product[0]}) + $signed({byte_product[1][15], byte_product[1]});
					byte_pair1 <= $signed({byte_product[2][15], byte_product[2]}) + $signed({byte_product[3][15], byte_product[3]});
					state <= 3'd4;
				end
				3'd4: begin
					mul_out <= {{14 {byte_sum[17]}}, byte_sum};
					done <= 1'b1;
					state <= 3'd0;
				end
				default: state <= 3'd0;
			endcase
		end
endmodule
module Fetch (
	clock,
	reset_n,
	fetch_enb,
	mode_sv32,
	fetch_address,
	mmu_valid,
	mmu_ready,
	mmu_fault,
	vaddr,
	paddr,
	program_mem_burst_mode,
	program_mem_read_valid,
	program_mem_read_ready,
	program_mem_read_address,
	program_mem_read_data,
	program_mem_req_ready,
	fifo_read_valid,
	fifo_read_data,
	fifo_read_pc,
	done,
	busy,
	opcode
);
	parameter [0:0] BURST_MODE = 1'b0;
	input wire clock;
	input wire reset_n;
	input wire fetch_enb;
	input wire mode_sv32;
	input wire [31:0] fetch_address;
	output reg mmu_valid;
	input wire mmu_ready;
	input wire mmu_fault;
	output reg [31:0] vaddr;
	input wire [31:0] paddr;
	output wire program_mem_burst_mode;
	output reg program_mem_read_valid;
	input wire program_mem_read_ready;
	output reg [31:0] program_mem_read_address;
	input wire [31:0] program_mem_read_data;
	input wire program_mem_req_ready;
	output wire fifo_read_valid;
	output wire [31:0] fifo_read_data;
	output wire [31:0] fifo_read_pc;
	output reg done;
	output reg busy;
	output reg [31:0] opcode;
	reg [2:0] burst_count;
	assign fifo_read_pc = (BURST_MODE ? {vaddr[31:5], 5'b00000} + {27'd0, burst_count[2:0], 2'b00} : vaddr);
	reg [3:0] state;
	reg [2:0] burst_start_word;
	assign program_mem_burst_mode = BURST_MODE;
	assign fifo_read_valid = program_mem_read_ready && (!BURST_MODE || (burst_count[2:0] >= burst_start_word));
	assign fifo_read_data = program_mem_read_data;
	always @(posedge clock or negedge reset_n)
		if (!reset_n) begin
			state <= 4'd0;
			vaddr <= 32'h00000000;
			mmu_valid <= 1'b0;
			program_mem_read_valid <= 1'b0;
			program_mem_read_address <= 32'h00000000;
			done <= 1'b0;
			busy <= 1'b0;
			opcode <= 32'd0;
			burst_count <= 3'd0;
			burst_start_word <= 3'd0;
		end
		else begin
			mmu_valid <= 1'b0;
			program_mem_read_valid <= 1'b0;
			done <= 1'b0;
			(* full_case, parallel_case *)
			case (state)
				4'd0:
					if (fetch_enb) begin
						vaddr <= fetch_address;
						program_mem_read_address <= fetch_address;
						busy <= 1'b1;
						burst_count <= 3'd0;
						burst_start_word <= fetch_address[4:2];
						if (mode_sv32)
							state <= 4'd1;
						else
							state <= 4'd4;
					end
				4'd1:
					if (program_mem_req_ready) begin
						mmu_valid <= 1'b1;
						state <= 4'd2;
					end
				4'd2:
					if (mmu_ready && mmu_fault)
						state <= 4'd5;
					else if (mmu_ready) begin
						program_mem_read_address <= paddr;
						burst_count <= 3'd0;
						burst_start_word <= paddr[4:2];
						state <= 4'd4;
					end
				4'd4:
					if (program_mem_req_ready) begin
						burst_count <= 3'd0;
						if (BURST_MODE) begin
							program_mem_read_valid <= 1'b1;
							program_mem_read_address <= {program_mem_read_address[31:5], 5'b00000};
							state <= 4'd3;
						end
						else begin
							program_mem_read_valid <= 1'b1;
							state <= 4'd3;
						end
					end
				4'd3:
					if (program_mem_read_ready) begin
						if (!BURST_MODE)
							opcode <= program_mem_read_data;
						else if (burst_count[2:0] == burst_start_word)
							opcode <= program_mem_read_data;
						if (BURST_MODE) begin
							if (burst_count == 3'd7) begin
								burst_count <= 3'd0;
								state <= 4'd5;
							end
							else
								burst_count <= burst_count + 3'd1;
						end
						else
							state <= 4'd5;
					end
				4'd5: begin
					busy <= 1'b0;
					done <= 1'b1;
					state <= 4'd0;
				end
				default: begin
					state <= 4'd0;
					mmu_valid <= 1'b0;
					program_mem_read_valid <= 1'b0;
					done <= 1'b0;
					busy <= 1'b0;
					burst_count <= 3'd0;
				end
			endcase
		end
endmodule
module MMU (
	clk,
	reset_n,
	MMU_enb,
	vaddr,
	satp,
	priv_mode,
	mstatus,
	access_r,
	access_w,
	access_x,
	mem_req_ready,
	mem_rdata,
	mem_addr,
	mem_valid,
	mem_access_fault,
	mem_ready,
	cpu_state_done,
	sfence_vma,
	paddr,
	page_fault,
	access_fault,
	mode_sv32,
	mmu_done
);
	reg _sv2v_0;
	parameter [0:0] ENABLE_SV32_TLB = 1'b0;
	input wire clk;
	input wire reset_n;
	input wire MMU_enb;
	input wire [31:0] vaddr;
	input wire [31:0] satp;
	input wire [1:0] priv_mode;
	input wire [31:0] mstatus;
	input wire access_r;
	input wire access_w;
	input wire access_x;
	input wire mem_req_ready;
	input wire [31:0] mem_rdata;
	output wire [31:0] mem_addr;
	output reg mem_valid;
	input wire mem_access_fault;
	input wire mem_ready;
	input wire cpu_state_done;
	input wire sfence_vma;
	output wire [31:0] paddr;
	output reg page_fault;
	output reg access_fault;
	output wire mode_sv32;
	output reg mmu_done;
	reg [31:0] req_vaddr;
	reg [31:0] req_satp;
	reg [31:0] req_mstatus;
	reg [1:0] req_priv;
	reg req_r;
	reg req_w;
	reg req_x;
	wire [1:0] effective_priv = (!access_x && mstatus[17] ? mstatus[12:11] : priv_mode);
	localparam [1:0] PRIV_U = 2'b00;
	localparam [1:0] PRIV_S = 2'b01;
	localparam [1:0] PRIV_M = 2'b11;
	reg sfence_vma_req;
	wire [9:0] vpn1;
	wire [9:0] vpn0;
	wire [11:0] page_offset;
	assign vpn1 = req_vaddr[31:22];
	assign vpn0 = req_vaddr[21:12];
	assign page_offset = req_vaddr[11:0];
	reg [33:0] paddr_34bit;
	assign paddr = paddr_34bit[31:0];
	reg [33:0] mem_addr_34bit;
	assign mem_addr = mem_addr_34bit[31:0];
	assign mode_sv32 = satp[31];
	wire [21:0] root_ppn;
	assign root_ppn = req_satp[21:0];
	reg [3:0] state;
	reg [31:0] l1_pte;
	reg [31:0] l0_pte;
	reg l1_cache_valid;
	reg [21:0] l1_cache_root_ppn;
	reg [9:0] l1_cache_vpn;
	reg [31:0] l1_cache_pte;
	wire l1_cache_hit;
	reg [8:0] cache_asid;
	assign l1_cache_hit = ((((l1_cache_valid && (l1_cache_root_ppn == root_ppn)) && (cache_asid == req_satp[30:22])) && !sfence_vma) && !sfence_vma_req) && (l1_cache_vpn == vpn1);
	reg l0_cache_valid;
	reg [9:0] l0_cache_vpn;
	reg [31:0] l0_cache_pte;
	wire l0_cache_hit;
	assign l0_cache_hit = (l0_cache_valid && l1_cache_hit) && (l0_cache_vpn == vpn0);
	function automatic illegal_rw;
		input reg [31:0] pte;
		illegal_rw = pte[2] && !pte[1];
	endfunction
	function automatic is_leaf;
		input reg [31:0] pte;
		is_leaf = pte[1] || pte[3];
	endfunction
	function automatic pte_valid;
		input reg [31:0] pte;
		pte_valid = (pte[0] && !illegal_rw(pte)) && (is_leaf(pte) || !((pte[7] || pte[6]) || pte[4]));
	endfunction
	function automatic perm_ok;
		input reg [31:0] pte;
		input reg r;
		input reg w;
		input reg x;
		perm_ok = ((((((!r || pte[1]) || (req_mstatus[19] && pte[3])) && (!w || pte[2])) && (!x || pte[3])) && (req_priv == PRIV_U ? pte[4] : !pte[4] || (!x && req_mstatus[18]))) && pte[6]) && (!w || pte[7]);
	endfunction
	wire tlb_hit;
	wire [31:0] tlb_pte;
	generate
		if (ENABLE_SV32_TLB) begin : g_tlb
			reg [30:0] context_tag;
			reg [7:0] valid;
			reg [7:0] read_select;
			reg [19:0] vpn [0:7];
			reg [31:0] pte [0:7];
			wire same_context = context_tag == req_satp[30:0];
			wire [7:0] matches_vpn;
			wire [7:0] oldest;
			wire [7:0] newer [0:7];
			assign tlb_hit = ((same_context && |matches_vpn) && !sfence_vma) && !sfence_vma_req;
			wire fill = (((((((state == 4'd7) && !sfence_vma) && !sfence_vma_req) && !tlb_hit) && pte_valid(l0_pte)) && is_leaf(l0_pte)) && perm_ok(l0_pte, req_r, req_w, req_x)) && !(|l0_pte[31:30]);
			wire [7:0] touched = (fill ? oldest : (state == 4'd9 ? read_select : 8'b00000000));
			always @(posedge clk or negedge reset_n)
				if (!reset_n) begin
					valid <= 0;
					context_tag <= 0;
				end
				else if (sfence_vma || sfence_vma_req)
					valid <= 0;
				else if (fill) begin
					valid <= (same_context ? valid : 8'b00000000) | oldest;
					context_tag <= req_satp[30:0];
				end
			always @(posedge clk)
				if (state == 4'd1)
					read_select <= matches_vpn;
			reg [31:0] selected_pte;
			always @(*) begin
				if (_sv2v_0)
					;
				selected_pte = 0;
				begin : sv2v_autoblock_1
					integer i;
					for (i = 0; i < 8; i = i + 1)
						selected_pte = selected_pte | (pte[i] & {32 {read_select[i]}});
				end
			end
			assign tlb_pte = selected_pte;
			genvar _gv_i_1;
			for (_gv_i_1 = 0; _gv_i_1 < 8; _gv_i_1 = _gv_i_1 + 1) begin : way
				localparam i = _gv_i_1;
				assign matches_vpn[i] = valid[i] && (vpn[i] == req_vaddr[31:12]);
				assign newer[i][i] = 1'b0;
				assign oldest[i] = ~|newer[i];
				genvar _gv_j_1;
				for (_gv_j_1 = 0; _gv_j_1 < i; _gv_j_1 = _gv_j_1 + 1) begin : pair
					localparam j = _gv_j_1;
					reg more_recent;
					always @(posedge clk or negedge reset_n)
						if (!reset_n)
							more_recent <= 1'b1;
						else if (touched[i] || touched[j])
							more_recent <= touched[i];
					assign newer[i][j] = more_recent;
					assign newer[j][i] = !more_recent;
				end
				always @(posedge clk)
					if (fill && oldest[i]) begin
						vpn[i] <= req_vaddr[31:12];
						pte[i] <= l0_pte;
					end
			end
		end
		else begin : g_no_tlb
			assign tlb_hit = 1'b0;
			assign tlb_pte = 32'b00000000000000000000000000000000;
		end
	endgenerate
	always @(posedge clk or negedge reset_n)
		if (!reset_n) begin
			req_vaddr <= 0;
			req_satp <= 0;
			req_mstatus <= 0;
			req_priv <= PRIV_M;
			req_r <= 0;
			req_w <= 0;
			req_x <= 0;
			cache_asid <= 0;
			access_fault <= 0;
			state <= 4'd0;
			mem_valid <= 1'b0;
			mem_addr_34bit <= 34'h000000000;
			paddr_34bit <= 34'h000000000;
			page_fault <= 1'b0;
			l1_pte <= 32'h00000000;
			l0_pte <= 32'h00000000;
			l1_cache_valid <= 1'b0;
			l1_cache_root_ppn <= 22'h000000;
			l1_cache_vpn <= 10'h000;
			l1_cache_pte <= 32'h00000000;
			l0_cache_valid <= 1'b0;
			l0_cache_vpn <= 10'h000;
			l0_cache_pte <= 32'h00000000;
			sfence_vma_req <= 1'b0;
			mmu_done <= 1'b0;
		end
		else begin
			if (cpu_state_done) begin
				page_fault <= 1'b0;
				access_fault <= 1'b0;
			end
			if (sfence_vma)
				sfence_vma_req <= 1'b1;
			mem_valid <= 1'b0;
			mmu_done <= 1'b0;
			(* full_case, parallel_case *)
			case (state)
				4'd0: begin
					if (MMU_enb) begin
						req_vaddr <= vaddr;
						req_satp <= satp;
						req_mstatus <= mstatus;
						req_priv <= effective_priv;
						req_r <= access_r;
						req_w <= access_w;
						req_x <= access_x;
						state <= 4'd1;
					end
					if (sfence_vma_req)
						sfence_vma_req <= 1'b0;
				end
				4'd1: begin
					access_fault <= 1'b0;
					sfence_vma_req <= 1'b0;
					page_fault <= 1'b0;
					if (!req_satp[31] || (req_priv == PRIV_M)) begin
						paddr_34bit <= {2'b00, req_vaddr};
						state <= 4'd8;
					end
					else if (|root_ppn[21:20]) begin
						access_fault <= 1'b1;
						state <= 4'd8;
					end
					else if (tlb_hit)
						state <= 4'd9;
					else if (l1_cache_hit) begin
						l1_pte <= l1_cache_pte;
						state <= 4'd4;
					end
					else begin
						mem_addr_34bit <= {root_ppn, 12'b000000000000} + {22'b0000000000000000000000, vpn1, 2'b00};
						if (mem_req_ready)
							state <= 4'd2;
					end
				end
				4'd2: begin
					mem_valid <= 1'b1;
					state <= 4'd3;
				end
				4'd3:
					if (mem_ready && mem_access_fault) begin
						access_fault <= 1'b1;
						state <= 4'd8;
					end
					else if (mem_ready) begin
						cache_asid <= req_satp[30:22];
						l1_pte <= mem_rdata;
						l1_cache_pte <= mem_rdata;
						l1_cache_vpn <= vpn1;
						l1_cache_root_ppn <= root_ppn;
						l1_cache_valid <= 1'b1;
						l0_cache_valid <= 1'b0;
						state <= 4'd4;
					end
				4'd4:
					if (sfence_vma_req || sfence_vma) begin
						sfence_vma_req <= 1'b0;
						state <= 4'd1;
					end
					else if (!pte_valid(l1_pte)) begin
						page_fault <= 1'b1;
						state <= 4'd8;
					end
					else if (is_leaf(l1_pte)) begin
						if (|l1_pte[19:10]) begin
							page_fault <= 1'b1;
							state <= 4'd8;
						end
						else if (!perm_ok(l1_pte, req_r, req_w, req_x)) begin
							page_fault <= 1'b1;
							state <= 4'd8;
						end
						else if (|l1_pte[31:30]) begin
							access_fault <= 1'b1;
							state <= 4'd8;
						end
						else begin
							paddr_34bit <= {l1_pte[31:20], vpn0, page_offset};
							state <= 4'd8;
						end
					end
					else if (|l1_pte[31:30]) begin
						access_fault <= 1'b1;
						state <= 4'd8;
					end
					else if (l0_cache_hit) begin
						l0_pte <= l0_cache_pte;
						state <= 4'd7;
					end
					else begin
						mem_addr_34bit <= {l1_pte[31:10], 12'b000000000000} + {22'b0000000000000000000000, vpn0, 2'b00};
						if (mem_req_ready)
							state <= 4'd5;
					end
				4'd5: begin
					mem_valid <= 1'b1;
					state <= 4'd6;
				end
				4'd6:
					if (mem_ready && mem_access_fault) begin
						access_fault <= 1'b1;
						state <= 4'd8;
					end
					else if (mem_ready) begin
						l0_pte <= mem_rdata;
						l0_cache_pte <= mem_rdata;
						l0_cache_vpn <= vpn0;
						l0_cache_valid <= 1'b1;
						state <= 4'd7;
					end
				4'd9: begin
					l0_pte <= tlb_pte;
					state <= 4'd7;
				end
				4'd7:
					if (sfence_vma_req || sfence_vma) begin
						sfence_vma_req <= 1'b0;
						state <= 4'd1;
					end
					else if (!pte_valid(l0_pte)) begin
						page_fault <= 1'b1;
						state <= 4'd8;
					end
					else if (!is_leaf(l0_pte)) begin
						page_fault <= 1'b1;
						state <= 4'd8;
					end
					else if (!perm_ok(l0_pte, req_r, req_w, req_x)) begin
						page_fault <= 1'b1;
						state <= 4'd8;
					end
					else if (|l0_pte[31:30]) begin
						access_fault <= 1'b1;
						state <= 4'd8;
					end
					else begin
						paddr_34bit <= {l0_pte[31:10], page_offset};
						state <= 4'd8;
					end
				4'd8: begin
					mmu_done <= 1'b1;
					state <= 4'd0;
				end
				default: state <= 4'd0;
			endcase
			if (sfence_vma || sfence_vma_req) begin
				l1_cache_valid <= 1'b0;
				l0_cache_valid <= 1'b0;
			end
		end
	initial _sv2v_0 = 0;
endmodule
module PSC_FetchPredict (
	clock,
	reset_n,
	cpu_stop,
	fetch_valid,
	fetch_ready,
	execute_task_busy,
	fifo_flush,
	pc,
	prediction_enable,
	branch_resolve_valid,
	branch_resolve_taken,
	branch_resolve_pc,
	branch_resolve_target,
	fetch_pc,
	fetch_enb,
	fetch_done,
	fetch_busy,
	cpu_state_done,
	in_valid,
	in_data,
	in_pc,
	fifo_req_ready,
	fifo_full,
	fifo_read_valid,
	fifo_read_ready,
	fifo_ready,
	out_data,
	out_pc
);
	parameter [0:0] BURST_MODE = 1'b1;
	parameter signed [31:0] FIFO_DEPTH = 16;
	input wire clock;
	input wire reset_n;
	input wire cpu_stop;
	input wire fetch_valid;
	output reg fetch_ready;
	input wire execute_task_busy;
	input wire fifo_flush;
	input wire [31:0] pc;
	input wire prediction_enable;
	input wire branch_resolve_valid;
	input wire branch_resolve_taken;
	input wire [31:0] branch_resolve_pc;
	input wire [31:0] branch_resolve_target;
	output reg [31:0] fetch_pc;
	output wire fetch_enb;
	input wire fetch_done;
	input wire fetch_busy;
	output wire cpu_state_done;
	input wire in_valid;
	input wire [31:0] in_data;
	input wire [31:0] in_pc;
	output wire fifo_req_ready;
	output wire fifo_full;
	input wire fifo_read_valid;
	output wire fifo_read_ready;
	output wire fifo_ready;
	output wire [31:0] out_data;
	output wire [31:0] out_pc;
	localparam signed [31:0] TARGET_DEPTH = 8;
	localparam signed [31:0] COUNT_BITS = $clog2(FIFO_DEPTH) + 1;
	reg [2:0] state;
	reg [9:0] wakeup;
	reg [31:0] normal_next_pc;
	reg [31:0] predicted_pc;
	reg [31:0] prediction_pc;
	reg prediction_pending;
	reg predicted_taken;
	reg target_requested;
	reg target_complete;
	reg target_active;
	reg request_target;
	reg request_killed;
	wire [COUNT_BITS - 1:0] normal_count;
	wire [3:0] target_count;
	wire normal_valid;
	wire target_valid;
	wire [31:0] normal_data;
	wire [31:0] normal_pc;
	wire [31:0] target_data;
	wire [31:0] target_pc;
	wire normal_flush;
	wire target_flush;
	wire redirect;
	wire resolved;
	wire promote;
	wire pop;
	wire predict;
	wire head_branch;
	wire head_jal;
	wire [31:0] head_offset;
	wire [31:0] candidate_data;
	wire [31:0] candidate_pc;
	wire candidate_head;
	wire candidate_valid;
	assign candidate_head = normal_valid && ((normal_data[6:0] == 7'b1100011) || (normal_data[6:0] == 7'b1101111));
	assign candidate_data = (candidate_head ? normal_data : in_data);
	assign candidate_pc = (candidate_head ? normal_pc : in_pc);
	assign candidate_valid = candidate_head || ((in_valid && !request_target) && !request_killed);
	assign out_data = (target_active ? target_data : normal_data);
	assign out_pc = (target_active ? target_pc : normal_pc);
	assign fifo_req_ready = (((target_active ? target_valid : normal_valid) && (state != 3'd3)) && (state != 3'd4)) && !cpu_stop;
	assign fifo_ready = fifo_req_ready;
	function automatic signed [COUNT_BITS - 1:0] sv2v_cast_2F759_signed;
		input reg signed [COUNT_BITS - 1:0] inp;
		sv2v_cast_2F759_signed = inp;
	endfunction
	assign fifo_full = normal_count == sv2v_cast_2F759_signed(FIFO_DEPTH);
	assign pop = fifo_read_valid && fifo_req_ready;
	assign fifo_read_ready = pop;
	assign head_branch = candidate_data[6:0] == 7'b1100011;
	assign head_jal = candidate_data[6:0] == 7'b1101111;
	assign head_offset = (head_jal ? {{11 {candidate_data[31]}}, candidate_data[31], candidate_data[19:12], candidate_data[20], candidate_data[30:21], 1'b0} : {{19 {candidate_data[31]}}, candidate_data[31], candidate_data[7], candidate_data[30:25], candidate_data[11:8], 1'b0});
	assign predict = (((((((candidate_valid && prediction_enable) && !prediction_pending) && !target_active) && !(request_target && (state != 3'd0))) && (head_branch || head_jal)) && !head_offset[1]) && (state != 3'd3)) && (state != 3'd4);
	assign resolved = (branch_resolve_valid && prediction_pending) && (branch_resolve_pc == prediction_pc);
	assign promote = ((resolved && branch_resolve_taken) && predicted_taken) && (branch_resolve_target == predicted_pc);
	assign redirect = fifo_flush && !promote;
	assign normal_flush = ((cpu_stop || redirect) || promote) || (state == 3'd3);
	assign target_flush = (((cpu_stop || redirect) || (state == 3'd3)) || predict) || (resolved && !promote);
	PSC_PathFifo #(.DEPTH(FIFO_DEPTH)) u_normal(
		.clock(clock),
		.reset_n(reset_n),
		.flush(normal_flush),
		.push((in_valid && !request_target) && !request_killed),
		.data(in_data),
		.pc(in_pc),
		.pop(pop && !target_active),
		.valid(normal_valid),
		.out_data(normal_data),
		.out_pc(normal_pc),
		.count(normal_count)
	);
	PSC_PathFifo #(.DEPTH(TARGET_DEPTH)) u_target(
		.clock(clock),
		.reset_n(reset_n),
		.flush(target_flush),
		.push((in_valid && request_target) && !request_killed),
		.data(in_data),
		.pc(in_pc),
		.pop(pop && target_active),
		.valid(target_valid),
		.out_data(target_data),
		.out_pc(target_pc),
		.count(target_count)
	);
	assign fetch_enb = (((state == 3'd1) && !redirect) && !(promote && !request_target)) && !cpu_stop;
	assign cpu_state_done = state == 3'd2;
	always @(posedge clock or negedge reset_n)
		if (!reset_n) begin
			state <= 3'd0;
			wakeup <= 10'd0;
			fetch_ready <= 1'b0;
			fetch_pc <= 32'd0;
			normal_next_pc <= 32'd0;
			predicted_pc <= 32'd0;
			prediction_pc <= 32'd0;
			prediction_pending <= 1'b0;
			predicted_taken <= 1'b0;
			target_requested <= 1'b0;
			target_complete <= 1'b0;
			target_active <= 1'b0;
			request_target <= 1'b0;
			request_killed <= 1'b0;
		end
		else begin
			if (wakeup != 10'h3ff)
				wakeup <= wakeup + 1'b1;
			fetch_ready <= 1'b0;
			if (predict) begin
				prediction_pending <= 1'b1;
				prediction_pc <= candidate_pc;
				predicted_pc <= candidate_pc + head_offset;
				predicted_taken <= head_jal || candidate_data[31];
				target_requested <= 1'b0;
				target_complete <= 1'b0;
			end
			if (resolved) begin
				prediction_pending <= 1'b0;
				if (promote) begin
					target_active <= 1'b1;
					normal_next_pc <= (BURST_MODE ? {predicted_pc[31:5], 5'b00000} + 32'd32 : predicted_pc + 32'd4);
					if (!request_target)
						request_killed <= 1'b1;
				end
				else begin
					target_requested <= 1'b0;
					target_complete <= 1'b0;
					if (request_target)
						request_killed <= 1'b1;
				end
			end
			if ((target_active && target_complete) && !target_valid) begin
				target_active <= 1'b0;
				target_requested <= 1'b0;
				target_complete <= 1'b0;
			end
			case (state)
				3'd0:
					if ((fetch_valid && (wakeup > 10'h300)) && !resolved) begin
						if (((prediction_pending && predicted_taken) || target_active) && !target_requested) begin
							fetch_pc <= predicted_pc;
							request_target <= 1'b1;
							request_killed <= 1'b0;
							target_requested <= 1'b1;
							state <= 3'd1;
						end
						else if (normal_count <= sv2v_cast_2F759_signed(FIFO_DEPTH - (BURST_MODE ? 8 : 1))) begin
							fetch_pc <= normal_next_pc;
							normal_next_pc <= (BURST_MODE ? {normal_next_pc[31:5], 5'b00000} + 32'd32 : normal_next_pc + 32'd4);
							request_target <= 1'b0;
							request_killed <= 1'b0;
							state <= 3'd1;
						end
					end
				3'd1: begin
					state <= 3'd2;
					if (promote && !request_target)
						state <= 3'd0;
				end
				3'd2:
					if (fetch_done) begin
						state <= 3'd0;
						fetch_ready <= 1'b1;
						if ((request_target && !request_killed) && !(resolved && !promote))
							target_complete <= 1'b1;
					end
				3'd3:
					if (!fetch_busy && !execute_task_busy)
						state <= 3'd4;
				3'd4: begin
					normal_next_pc <= pc;
					state <= 3'd0;
				end
				default: state <= 3'd3;
			endcase
			if (cpu_stop || redirect) begin
				state <= 3'd3;
				prediction_pending <= 1'b0;
				target_active <= 1'b0;
				target_requested <= 1'b0;
				target_complete <= 1'b0;
				request_killed <= 1'b1;
				if (cpu_stop)
					wakeup <= 10'd0;
			end
		end
endmodule
module PSC_PathFifo (
	clock,
	reset_n,
	flush,
	push,
	pop,
	data,
	pc,
	valid,
	out_data,
	out_pc,
	count
);
	parameter signed [31:0] DEPTH = 16;
	parameter signed [31:0] BITS = $clog2(DEPTH);
	input wire clock;
	input wire reset_n;
	input wire flush;
	input wire push;
	input wire pop;
	input wire [31:0] data;
	input wire [31:0] pc;
	output wire valid;
	output wire [31:0] out_data;
	output reg [31:0] out_pc;
	output reg [BITS:0] count;
	reg [31:0] words [0:DEPTH - 1];
	reg [BITS - 1:0] rd;
	reg [BITS - 1:0] wr;
	wire put;
	wire take;
	assign valid = count != 0;
	assign out_data = words[rd];
	function automatic signed [((BITS + 0) >= 0 ? BITS + 1 : 1 - (BITS + 0)) - 1:0] sv2v_cast_5EEEB_signed;
		input reg signed [((BITS + 0) >= 0 ? BITS + 1 : 1 - (BITS + 0)) - 1:0] inp;
		sv2v_cast_5EEEB_signed = inp;
	endfunction
	assign put = push && (count < sv2v_cast_5EEEB_signed(DEPTH));
	assign take = pop && valid;
	always @(posedge clock)
		if (put && !flush)
			words[wr] <= data;
	function automatic signed [BITS - 1:0] sv2v_cast_9E780_signed;
		input reg signed [BITS - 1:0] inp;
		sv2v_cast_9E780_signed = inp;
	endfunction
	always @(posedge clock or negedge reset_n)
		if (!reset_n) begin
			rd <= 1'sb0;
			wr <= 1'sb0;
			count <= 1'sb0;
			out_pc <= 32'd0;
		end
		else if (flush) begin
			rd <= 1'sb0;
			wr <= 1'sb0;
			count <= 1'sb0;
		end
		else begin
			if (put)
				wr <= (wr == sv2v_cast_9E780_signed(DEPTH - 1) ? {BITS {1'sb0}} : wr + 1'b1);
			if (take)
				rd <= (rd == sv2v_cast_9E780_signed(DEPTH - 1) ? {BITS {1'sb0}} : rd + 1'b1);
			case ({put, take})
				2'b10: count <= count + 1'b1;
				2'b01: count <= count - 1'b1;
				default:
					;
			endcase
			if (put && !valid)
				out_pc <= pc;
			else if (take)
				out_pc <= out_pc + 32'd4;
		end
endmodule
module PSC_InstructionUnit (
	clock,
	reset_n,
	cpu_stop,
	cpu_trap,
	timer_irq_ext,
	branch_resolve_valid,
	branch_resolve_taken,
	branch_resolve_pc,
	branch_resolve_target,
	priv_mode,
	pc,
	counter,
	opcode,
	pc_now,
	fifo_req_ready,
	fifo_read_ready,
	fifo_read_valid,
	fifo_flush,
	decoded_ctrl,
	decode_enb,
	decode_done,
	execute_valid,
	execute_ctrl,
	execute_reg_data_1,
	execute_reg_data_2,
	execute_alu_data,
	execute_done,
	memory_ctrl,
	memory_alu_data,
	memory_reg_data_1,
	memory_reg_data_2,
	memory_pc,
	load_valid,
	store_valid,
	load_done,
	store_done,
	load_read_data,
	csr_state,
	csr_rdata,
	csr_read_addr,
	csr_old_value,
	csr_reg_data_1,
	csr_enb,
	csr_valid,
	commit_ctrl,
	commit_alu_data,
	commit_branch_taken,
	timer_irq_take,
	d_pf,
	i_pf,
	d_pf_event,
	i_pf_event,
	trap_scause,
	execute_task_busy,
	execute_task_done,
	bench_wb
);
	reg _sv2v_0;
	input wire clock;
	input wire reset_n;
	input wire cpu_stop;
	input wire cpu_trap;
	input wire timer_irq_ext;
	output wire branch_resolve_valid;
	output wire branch_resolve_taken;
	output wire [31:0] branch_resolve_pc;
	output wire [31:0] branch_resolve_target;
	input wire [1:0] priv_mode;
	output wire [31:0] pc;
	output wire [31:0] counter;
	input wire [31:0] opcode;
	input wire [31:0] pc_now;
	input wire fifo_req_ready;
	input wire fifo_read_ready;
	output wire fifo_read_valid;
	output wire fifo_flush;
	input wire [129:0] decoded_ctrl;
	output wire decode_enb;
	input wire decode_done;
	output wire execute_valid;
	output wire [129:0] execute_ctrl;
	output wire [31:0] execute_reg_data_1;
	output wire [31:0] execute_reg_data_2;
	input wire [31:0] execute_alu_data;
	input wire execute_done;
	output wire [129:0] memory_ctrl;
	output wire [31:0] memory_alu_data;
	output wire [31:0] memory_reg_data_1;
	output wire [31:0] memory_reg_data_2;
	output wire [31:0] memory_pc;
	output wire load_valid;
	output wire store_valid;
	input wire load_done;
	input wire store_done;
	input wire [31:0] load_read_data;
	input wire [415:0] csr_state;
	input wire [31:0] csr_rdata;
	output wire [11:0] csr_read_addr;
	output wire [31:0] csr_old_value;
	output wire [31:0] csr_reg_data_1;
	output wire csr_enb;
	output reg csr_valid;
	output wire [129:0] commit_ctrl;
	output wire [31:0] commit_alu_data;
	output wire commit_branch_taken;
	output wire timer_irq_take;
	input wire d_pf;
	input wire i_pf;
	input wire d_pf_event;
	input wire i_pf_event;
	input wire [4:0] trap_scause;
	output wire execute_task_busy;
	output wire execute_task_done;
	output wire [37:0] bench_wb;
	reg [162:0] id_issue;
	reg [226:0] issue_ex;
	reg [258:0] ex_mem;
	reg [259:0] mem_wb;
	reg [259:0] commit;
	wire [31:0] regfile_rdata_1;
	wire [31:0] regfile_rdata_2;
	wire regfile_wen;
	wire [31:0] regfile_wdata;
	wire decode_fire;
	wire issue_fire;
	wire ex_fire;
	wire mem_fire;
	wire id_issue_ready;
	wire issue_ex_ready;
	wire ex_mem_ready;
	wire mem_wb_ready;
	wire memory_complete;
	wire branch_taken_now;
	reg raw_hazard;
	reg raw_hazard_rs1;
	reg raw_hazard_rs2;
	reg [31:0] issue_reg_data_1;
	reg [31:0] issue_reg_data_2;
	reg [2:0] forward_sel_rs1;
	reg [2:0] forward_sel_rs2;
	reg mem_wb_forwardable;
	wire backend_serial;
	wire backend_empty;
	wire pipeline_empty;
	wire issue_serial;
	wire issue_forwarding_consumer;
	wire early_branch_valid;
	wire commit_branch_redirected;
	wire pc_update_valid;
	wire [129:0] pc_update_ctrl;
	wire [31:0] pc_update_alu_data;
	wire pc_update_branch_taken;
	wire timer_irq_request;
	function automatic serializing_instruction;
		input reg [129:0] ctrl;
		serializing_instruction = ((((((((((ctrl[7] || ctrl[6]) && !ctrl[1]) || (ctrl[68-:2] != 2'b00)) || ctrl[31]) || ctrl[34]) || ctrl[33]) || ctrl[32]) || ctrl[8]) || ctrl[9]) || ctrl[10]) || ctrl[0];
	endfunction
	function automatic early_redirect_instruction;
		input reg [129:0] ctrl;
		early_redirect_instruction = ((((ctrl[68-:2] != 2'b00) && !ctrl[8]) && !ctrl[9]) && !ctrl[10]) && !ctrl[0];
	endfunction
	function automatic branch_exec;
		input reg [1:0] pc_sel;
		input reg [2:0] funct3;
		input reg [31:0] data1;
		input reg [31:0] data2;
		case (pc_sel)
			2'b01:
				case (funct3)
					3'b000: branch_exec = data1 == data2;
					3'b001: branch_exec = data1 != data2;
					3'b100: branch_exec = $signed(data1) < $signed(data2);
					3'b101: branch_exec = $signed(data1) >= $signed(data2);
					3'b110: branch_exec = data1 < data2;
					3'b111: branch_exec = data1 >= data2;
					default: branch_exec = 1'b0;
				endcase
			2'b10: branch_exec = 1'b1;
			default: branch_exec = 1'b0;
		endcase
	endfunction
	function automatic [31:0] load_result;
		input reg [31:0] raw_data;
		input reg [1:0] low2;
		input reg [2:0] funct3;
		reg [7:0] byte_data;
		reg [15:0] half_data;
		begin
			case (low2)
				2'd0: byte_data = raw_data[7:0];
				2'd1: byte_data = raw_data[15:8];
				2'd2: byte_data = raw_data[23:16];
				default: byte_data = raw_data[31:24];
			endcase
			half_data = (low2[1] ? raw_data[31:16] : raw_data[15:0]);
			case (funct3)
				3'b000: load_result = {{24 {byte_data[7]}}, byte_data};
				3'b001: load_result = {{16 {half_data[15]}}, half_data};
				3'b100: load_result = {24'd0, byte_data};
				3'b101: load_result = {16'd0, half_data};
				default: load_result = raw_data;
			endcase
		end
	endfunction
	assign regfile_wen = (commit[259] && commit[200]) && (commit[248-:5] != 5'd0);
	assign regfile_wdata = commit[31-:32];
	PSC_Register u_regfile(
		.bench_wb(bench_wb),
		.clock(clock),
		.reset_n(reset_n),
		.register_wenb(regfile_wen),
		.rf_wen(regfile_wen),
		.w_addr(commit[248-:5]),
		.w_data(regfile_wdata),
		.r_addr1(id_issue[161-:5]),
		.r_addr2(id_issue[156-:5]),
		.reg_data_1(regfile_rdata_1),
		.reg_data_2(regfile_rdata_2)
	);
	always @(*) begin
		if (_sv2v_0)
			;
		mem_wb_forwardable = mem_wb[199-:2] != 2'b11;
		issue_reg_data_1 = regfile_rdata_1;
		raw_hazard_rs1 = 1'b0;
		forward_sel_rs1 = 3'd0;
		if (id_issue[37] && (id_issue[161-:5] != 5'd0)) begin
			if (((issue_ex[226] && issue_ex[167]) && (issue_ex[215-:5] != 5'd0)) && (id_issue[161-:5] == issue_ex[215-:5])) begin
				raw_hazard_rs1 = 1'b1;
				forward_sel_rs1 = 3'd1;
			end
			else if (((ex_mem[258] && ex_mem[199]) && (ex_mem[247-:5] != 5'd0)) && (id_issue[161-:5] == ex_mem[247-:5])) begin
				raw_hazard_rs1 = 1'b1;
				forward_sel_rs1 = 3'd2;
			end
			else if (((mem_wb[259] && mem_wb[200]) && (mem_wb[248-:5] != 5'd0)) && (id_issue[161-:5] == mem_wb[248-:5])) begin
				issue_reg_data_1 = mem_wb[31-:32];
				raw_hazard_rs1 = !mem_wb_forwardable;
				forward_sel_rs1 = 3'd3;
			end
			else if (((commit[259] && commit[200]) && (commit[248-:5] != 5'd0)) && (id_issue[161-:5] == commit[248-:5])) begin
				raw_hazard_rs1 = 1'b1;
				forward_sel_rs1 = 3'd4;
			end
		end
		issue_reg_data_2 = regfile_rdata_2;
		raw_hazard_rs2 = 1'b0;
		forward_sel_rs2 = 3'd0;
		if (id_issue[36] && (id_issue[156-:5] != 5'd0)) begin
			if (((issue_ex[226] && issue_ex[167]) && (issue_ex[215-:5] != 5'd0)) && (id_issue[156-:5] == issue_ex[215-:5])) begin
				raw_hazard_rs2 = 1'b1;
				forward_sel_rs2 = 3'd1;
			end
			else if (((ex_mem[258] && ex_mem[199]) && (ex_mem[247-:5] != 5'd0)) && (id_issue[156-:5] == ex_mem[247-:5])) begin
				raw_hazard_rs2 = 1'b1;
				forward_sel_rs2 = 3'd2;
			end
			else if (((mem_wb[259] && mem_wb[200]) && (mem_wb[248-:5] != 5'd0)) && (id_issue[156-:5] == mem_wb[248-:5])) begin
				issue_reg_data_2 = mem_wb[31-:32];
				raw_hazard_rs2 = !mem_wb_forwardable;
				forward_sel_rs2 = 3'd3;
			end
			else if (((commit[259] && commit[200]) && (commit[248-:5] != 5'd0)) && (id_issue[156-:5] == commit[248-:5])) begin
				raw_hazard_rs2 = 1'b1;
				forward_sel_rs2 = 3'd4;
			end
		end
		raw_hazard = raw_hazard_rs1 || raw_hazard_rs2;
	end
	assign memory_complete = (ex_mem[135] ? load_done : (ex_mem[134] ? store_done : 1'b1));
	assign mem_wb_ready = 1'b1;
	assign mem_fire = (ex_mem[258] && memory_complete) && mem_wb_ready;
	assign ex_mem_ready = !ex_mem[258] || mem_fire;
	assign execute_valid = issue_ex[226] && ex_mem_ready;
	assign ex_fire = (issue_ex[226] && execute_done) && ex_mem_ready;
	assign issue_ex_ready = !issue_ex[226] || ex_fire;
	assign backend_empty = ((!issue_ex[226] && !ex_mem[258]) && !mem_wb[259]) && !commit[259];
	assign pipeline_empty = !id_issue[162] && backend_empty;
	assign backend_serial = (((issue_ex[226] && serializing_instruction(issue_ex[225-:130])) || (ex_mem[258] && serializing_instruction(ex_mem[257-:130]))) || (mem_wb[259] && serializing_instruction(mem_wb[258-:130]))) || (commit[259] && serializing_instruction(commit[258-:130]));
	assign issue_serial = serializing_instruction(id_issue[161-:130]);
	assign issue_forwarding_consumer = id_issue[38] || (id_issue[100-:2] != 2'b00);
	assign id_issue_ready = !id_issue[162] || issue_fire;
	assign timer_irq_request = (timer_irq_ext && csr_state[387]) && csr_state[327];
	assign timer_irq_take = timer_irq_request && pipeline_empty;
	assign decode_enb = (((fifo_req_ready && id_issue_ready) && !cpu_stop) && !cpu_trap) && !timer_irq_request;
	assign decode_fire = ((decode_done && fifo_req_ready) && id_issue_ready) && !timer_irq_request;
	assign issue_fire = (((id_issue[162] && issue_ex_ready) && !raw_hazard) && !backend_serial) && ((!issue_serial || backend_empty) || issue_forwarding_consumer);
	assign fifo_read_valid = decode_fire;
	assign execute_ctrl = (issue_ex[226] ? issue_ex[225-:130] : {130 {1'sb0}});
	assign execute_reg_data_1 = issue_ex[63-:32];
	assign execute_reg_data_2 = issue_ex[31-:32];
	assign memory_ctrl = (ex_mem[258] ? ex_mem[257-:130] : {130 {1'sb0}});
	assign memory_alu_data = ex_mem[31-:32];
	assign memory_reg_data_1 = ex_mem[95-:32];
	assign memory_reg_data_2 = ex_mem[63-:32];
	assign memory_pc = ex_mem[127-:32];
	assign load_valid = ex_mem[258] && ex_mem[135];
	assign store_valid = ex_mem[258] && ex_mem[134];
	assign branch_taken_now = branch_exec(ex_mem[196-:2], ex_mem[205-:3], ex_mem[95-:32], ex_mem[63-:32]);
	assign commit_ctrl = (commit[259] ? commit[258-:130] : {130 {1'sb0}});
	assign commit_alu_data = commit[64-:32];
	assign commit_branch_taken = commit[259] && commit[32];
	assign csr_read_addr = ex_mem[155-:12];
	assign csr_old_value = commit[31-:32];
	assign csr_reg_data_1 = commit[96-:32];
	assign csr_enb = commit[259];
	assign commit_branch_redirected = (commit[259] && commit[32]) && early_redirect_instruction(commit[258-:130]);
	assign execute_task_busy = (((id_issue[162] || issue_ex[226]) || ex_mem[258]) || mem_wb[259]) || (commit[259] && !commit_branch_redirected);
	assign execute_task_done = commit[259];
	assign early_branch_valid = (mem_wb[259] && mem_wb[32]) && early_redirect_instruction(mem_wb[258-:130]);
	assign pc_update_valid = early_branch_valid || (commit[259] && !commit_branch_redirected);
	assign pc_update_ctrl = (early_branch_valid ? mem_wb[258-:130] : commit_ctrl);
	assign pc_update_alu_data = (early_branch_valid ? mem_wb[64-:32] : commit_alu_data);
	assign pc_update_branch_taken = early_branch_valid || ((commit[259] && commit[32]) && !commit_branch_redirected);
	assign fifo_flush = (((d_pf || i_pf) || timer_irq_take) || early_branch_valid) || (commit[259] && ((((((commit[162] || commit[161]) || commit[137]) || commit[138]) || commit[139]) || commit[129]) || cpu_trap));
	assign branch_resolve_valid = (((((mem_wb[259] && early_redirect_instruction(mem_wb[258-:130])) && !d_pf) && !i_pf) && !timer_irq_take) && !cpu_trap) && !(commit[259] && (((((commit[162] || commit[161]) || commit[137]) || commit[138]) || commit[139]) || commit[129]));
	assign branch_resolve_taken = mem_wb[32];
	assign branch_resolve_pc = mem_wb[128-:32];
	assign branch_resolve_target = {mem_wb[64:34], 1'b0};
	always @(posedge clock or negedge reset_n)
		if (!reset_n)
			csr_valid <= 1'b0;
		else
			csr_valid <= commit[259];
	always @(posedge clock or negedge reset_n)
		if (!reset_n)
			id_issue <= 1'sb0;
		else if (cpu_stop || fifo_flush)
			id_issue <= 1'sb0;
		else if (decode_fire) begin
			id_issue[162] <= 1'b1;
			id_issue[161-:130] <= decoded_ctrl;
			id_issue[31-:32] <= pc_now;
		end
		else if (issue_fire)
			id_issue[162] <= 1'b0;
	always @(posedge clock or negedge reset_n)
		if (!reset_n)
			issue_ex <= 1'sb0;
		else if (cpu_stop || d_pf)
			issue_ex <= 1'sb0;
		else if (issue_fire) begin
			issue_ex[226] <= 1'b1;
			issue_ex[225-:130] <= id_issue[161-:130];
			issue_ex[95-:32] <= id_issue[31-:32];
			issue_ex[63-:32] <= issue_reg_data_1;
			issue_ex[31-:32] <= issue_reg_data_2;
		end
		else if (ex_fire)
			issue_ex[226] <= 1'b0;
	always @(posedge clock or negedge reset_n)
		if (!reset_n)
			ex_mem <= 1'sb0;
		else if (cpu_stop || d_pf)
			ex_mem <= 1'sb0;
		else if (ex_fire) begin
			ex_mem[258] <= 1'b1;
			ex_mem[257-:130] <= issue_ex[225-:130];
			ex_mem[127-:32] <= issue_ex[95-:32];
			ex_mem[95-:32] <= issue_ex[63-:32];
			ex_mem[63-:32] <= issue_ex[31-:32];
			ex_mem[31-:32] <= execute_alu_data;
		end
		else if (mem_fire)
			ex_mem[258] <= 1'b0;
	always @(posedge clock or negedge reset_n)
		if (!reset_n)
			mem_wb <= 1'sb0;
		else if (cpu_stop || d_pf)
			mem_wb <= 1'sb0;
		else if (mem_fire) begin
			mem_wb[259] <= 1'b1;
			mem_wb[258-:130] <= ex_mem[257-:130];
			mem_wb[128-:32] <= ex_mem[127-:32];
			mem_wb[96-:32] <= ex_mem[95-:32];
			mem_wb[64-:32] <= ex_mem[31-:32];
			mem_wb[32] <= branch_taken_now;
			case (ex_mem[198-:2])
				2'b00: mem_wb[31-:32] <= ex_mem[31-:32];
				2'b01: mem_wb[31-:32] <= load_result(load_read_data, ex_mem[1:0], ex_mem[205-:3]);
				2'b10: mem_wb[31-:32] <= ex_mem[127-:32] + 32'd4;
				default: mem_wb[31-:32] <= csr_rdata;
			endcase
		end
		else
			mem_wb[259] <= 1'b0;
	always @(posedge clock or negedge reset_n)
		if (!reset_n)
			commit <= 1'sb0;
		else if (cpu_stop || d_pf)
			commit <= 1'sb0;
		else if (mem_wb[259]) begin
			commit[259] <= 1'b1;
			commit[258-:130] <= mem_wb[258-:130];
			commit[128-:32] <= mem_wb[128-:32];
			commit[96-:32] <= mem_wb[96-:32];
			commit[64-:32] <= mem_wb[64-:32];
			commit[32] <= mem_wb[32];
			commit[31-:32] <= mem_wb[31-:32];
		end
		else
			commit[259] <= 1'b0;
	PSC_PC u_PSC_PC(
		.clock(clock),
		.reset_n(reset_n),
		.cpu_stop(cpu_stop),
		.execute_task_done(pc_update_valid),
		.alu_data(pc_update_alu_data),
		.pc_sel2(pc_update_branch_taken),
		.decoder_ctrl(pc_update_ctrl),
		.cpu_trap(cpu_trap),
		.priv_mode(priv_mode),
		.d_pf(d_pf_event),
		.i_pf(i_pf_event),
		.trap_scause(trap_scause),
		.timer_irq_take(timer_irq_take),
		.csr_state(csr_state),
		.pc(pc),
		.counter(counter)
	);
	initial _sv2v_0 = 0;
endmodule
module PSC_PC (
	clock,
	reset_n,
	cpu_stop,
	execute_task_done,
	alu_data,
	pc_sel2,
	decoder_ctrl,
	cpu_trap,
	priv_mode,
	d_pf,
	i_pf,
	trap_scause,
	timer_irq_take,
	csr_state,
	pc,
	counter
);
	parameter signed [31:0] THREADS_NUM = 1;
	input wire clock;
	input wire reset_n;
	input wire cpu_stop;
	input wire execute_task_done;
	input wire [31:0] alu_data;
	input wire pc_sel2;
	input wire [129:0] decoder_ctrl;
	input wire cpu_trap;
	input wire [1:0] priv_mode;
	input wire d_pf;
	input wire i_pf;
	input wire [4:0] trap_scause;
	input wire timer_irq_take;
	input wire [415:0] csr_state;
	output reg [31:0] pc;
	output reg [31:0] counter;
	localparam [1:0] PRIV_M = 2'b11;
	localparam [3:0] CPU_TRAP = 4'd2;
	wire exception;
	wire interrupt;
	wire trap;
	wire trap_deleg_to_s;
	wire [31:0] trap_pc;
	wire [31:0] branch_target_pc;
	wire [31:0] seq_pc;
	wire [31:0] sret_pc;
	assign exception = ((decoder_ctrl[8] | decoder_ctrl[0]) | d_pf) | i_pf;
	assign interrupt = timer_irq_take;
	assign trap = exception | interrupt;
	assign trap_deleg_to_s = (priv_mode != PRIV_M) && (((csr_state[383-:32] >> trap_scause) & 32'd1) != 32'd0);
	assign trap_pc = (!interrupt && trap_deleg_to_s ? csr_state[159-:32] : csr_state[287-:32]);
	assign branch_target_pc = {alu_data[31:1], 1'b0};
	assign seq_pc = pc + 32'd4;
	assign sret_pc = csr_state[127-:32];
	wire [31:0] next_pc;
	assign next_pc = (decoder_ctrl[9] ? csr_state[255-:32] : (decoder_ctrl[10] ? csr_state[127-:32] : (trap ? trap_pc : (pc_sel2 ? branch_target_pc : seq_pc))));
	always @(posedge clock or negedge reset_n)
		if (!reset_n) begin
			pc <= 32'd0;
			counter <= 32'd0;
		end
		else if (cpu_stop) begin
			pc <= 32'd0;
			counter <= 32'd0;
		end
		else if (trap) begin
			pc <= trap_pc;
			counter <= counter + 32'd1;
		end
		else if (execute_task_done) begin
			pc <= next_pc;
			counter <= counter + 32'd1;
		end
endmodule
module PSC_RV32_FetchUnit (
	clock,
	reset_n,
	cpu_stop,
	fetch_valid,
	fetch_ready,
	execute_task_busy,
	execute_task_done,
	fifo_req_ready,
	fifo_full,
	fifo_read_valid,
	fifo_read_ready,
	fifo_flush,
	branch_resolve_valid,
	branch_resolve_taken,
	branch_resolve_pc,
	branch_resolve_target,
	pc,
	csr_satp,
	csr_mstatus,
	priv_mode,
	is_load,
	is_store,
	is_sfence_vma,
	fifo_ready,
	i_pf,
	i_access_fault,
	i_fault_vaddr,
	program_mem_burst_mode,
	program_mem_read_valid,
	program_mem_read_ready,
	program_mem_read_address,
	program_mem_read_data,
	program_mem_req_ready,
	data_mem_read_valid,
	data_mem_read_ready,
	data_mem_read_address,
	data_mem_read_data,
	data_mem_read_req_ready,
	opcode,
	fifo_opcode_data,
	out_fetch_pc
);
	parameter [0:0] BURST_MODE = 1'b1;
	parameter signed [31:0] FIFO_DEPTH = 16;
	parameter [0:0] ENABLE_SV32_TLB = 1'b0;
	input wire clock;
	input wire reset_n;
	input wire cpu_stop;
	input wire fetch_valid;
	output wire fetch_ready;
	input wire execute_task_busy;
	input wire execute_task_done;
	output wire fifo_req_ready;
	output wire fifo_full;
	input wire fifo_read_valid;
	output wire fifo_read_ready;
	input wire fifo_flush;
	input wire branch_resolve_valid;
	input wire branch_resolve_taken;
	input wire [31:0] branch_resolve_pc;
	input wire [31:0] branch_resolve_target;
	input wire [31:0] pc;
	input wire [31:0] csr_satp;
	input wire [31:0] csr_mstatus;
	input wire [1:0] priv_mode;
	input wire is_load;
	input wire is_store;
	input wire is_sfence_vma;
	output wire fifo_ready;
	output reg i_pf;
	output reg i_access_fault;
	output reg [31:0] i_fault_vaddr;
	output wire program_mem_burst_mode;
	output wire program_mem_read_valid;
	input wire program_mem_read_ready;
	output wire [31:0] program_mem_read_address;
	input wire [31:0] program_mem_read_data;
	input wire program_mem_req_ready;
	output wire data_mem_read_valid;
	input wire data_mem_read_ready;
	output wire [31:0] data_mem_read_address;
	input wire [31:0] data_mem_read_data;
	input wire data_mem_read_req_ready;
	output wire [31:0] opcode;
	output wire [31:0] fifo_opcode_data;
	output wire [31:0] out_fetch_pc;
	wire [31:0] fetch_pc;
	wire fetch_enb;
	wire cpu_state_done;
	wire opcode_read_valid;
	wire fetch_done;
	wire fetch_busy;
	wire [31:0] opcode_read_data;
	wire mmu_valid;
	wire i_mmu_done;
	wire [31:0] vaddr;
	wire [31:0] i_paddr;
	wire [31:0] opcode_read_pc;
	wire i_mmu_access_fault;
	wire i_page_fault;
	wire i_mmu_fault = i_page_fault || i_mmu_access_fault;
	wire i_mode_sv32;
	Fetch #(.BURST_MODE(BURST_MODE)) u_fetch(
		.clock(clock),
		.reset_n(reset_n),
		.fetch_enb(fetch_enb && !i_pf),
		.mode_sv32(i_mode_sv32),
		.fetch_address(fetch_pc),
		.mmu_valid(mmu_valid),
		.mmu_ready(i_mmu_done),
		.mmu_fault(i_mmu_fault || i_pf),
		.vaddr(vaddr),
		.paddr(i_paddr),
		.program_mem_burst_mode(program_mem_burst_mode),
		.program_mem_read_valid(program_mem_read_valid),
		.program_mem_read_ready(program_mem_read_ready),
		.program_mem_read_address(program_mem_read_address),
		.program_mem_read_data(program_mem_read_data),
		.program_mem_req_ready(program_mem_req_ready),
		.fifo_read_valid(opcode_read_valid),
		.fifo_read_data(opcode_read_data),
		.fifo_read_pc(opcode_read_pc),
		.done(fetch_done),
		.busy(fetch_busy),
		.opcode(opcode)
	);
	PSC_FetchPredict #(
		.BURST_MODE(BURST_MODE),
		.FIFO_DEPTH(FIFO_DEPTH)
	) u_predict(
		.clock(clock),
		.reset_n(reset_n),
		.cpu_stop(cpu_stop),
		.fetch_valid(fetch_valid),
		.fetch_ready(fetch_ready),
		.execute_task_busy(execute_task_busy),
		.fifo_flush(fifo_flush),
		.pc(pc),
		.prediction_enable(!csr_satp[31]),
		.branch_resolve_valid(branch_resolve_valid),
		.branch_resolve_taken(branch_resolve_taken),
		.branch_resolve_pc(branch_resolve_pc),
		.branch_resolve_target(branch_resolve_target),
		.fetch_pc(fetch_pc),
		.fetch_enb(fetch_enb),
		.fetch_done(fetch_done),
		.fetch_busy(fetch_busy),
		.cpu_state_done(cpu_state_done),
		.in_valid(opcode_read_valid),
		.in_data(opcode_read_data),
		.in_pc(opcode_read_pc),
		.fifo_req_ready(fifo_req_ready),
		.fifo_full(fifo_full),
		.fifo_read_valid(fifo_read_valid),
		.fifo_read_ready(fifo_read_ready),
		.fifo_ready(fifo_ready),
		.out_data(fifo_opcode_data),
		.out_pc(out_fetch_pc)
	);
	reg discard_walk;
	always @(posedge clock or negedge reset_n)
		if (!reset_n) begin
			i_pf <= 1'b0;
			i_access_fault <= 1'b0;
			i_fault_vaddr <= 32'd0;
			discard_walk <= 1'b0;
		end
		else if (cpu_stop || fifo_flush) begin
			i_pf <= 1'b0;
			i_access_fault <= 1'b0;
			discard_walk <= 1'b1;
		end
		else begin
			if (mmu_valid)
				discard_walk <= 1'b0;
			if (i_mmu_fault && !discard_walk) begin
				i_pf <= 1'b1;
				i_access_fault <= i_mmu_access_fault;
				i_fault_vaddr <= vaddr;
			end
		end
	MMU #(.ENABLE_SV32_TLB(ENABLE_SV32_TLB)) u_mmu_i(
		.clk(clock),
		.reset_n(reset_n),
		.MMU_enb(mmu_valid),
		.vaddr(vaddr),
		.satp(csr_satp),
		.priv_mode(priv_mode),
		.mstatus(csr_mstatus),
		.mem_access_fault(1'b0),
		.access_fault(i_mmu_access_fault),
		.access_r(1'b0),
		.access_w(1'b0),
		.access_x(1'b1),
		.mem_req_ready(data_mem_read_req_ready),
		.mem_rdata(data_mem_read_data),
		.mem_addr(data_mem_read_address),
		.mem_valid(data_mem_read_valid),
		.mem_ready(data_mem_read_ready),
		.cpu_state_done(cpu_state_done),
		.sfence_vma(fifo_flush && is_sfence_vma),
		.paddr(i_paddr),
		.page_fault(i_page_fault),
		.mode_sv32(i_mode_sv32),
		.mmu_done(i_mmu_done)
	);
endmodule
module PSC_RV32_InstructionEngine (
	clock,
	reset_n,
	cpu_stop,
	cpu_state,
	cpu_trap,
	timer_irq_ext,
	branch_resolve_valid,
	branch_resolve_taken,
	branch_resolve_pc,
	branch_resolve_target,
	fifo_req_ready,
	execute_task_busy,
	execute_task_done,
	fifo_read_state_sig,
	execute_state_sig,
	fifo_read_ready,
	fifo_flush_sig,
	pc,
	counter,
	opcode,
	pc_now,
	csr_satp,
	priv_mode,
	alu_data,
	pc_sel2,
	decoder_ctrl,
	i_pf,
	d_pf,
	d_access_fault,
	i_pf_event,
	d_pf_event,
	data_fault_pc,
	data_fault_vaddr,
	data_fault_is_store,
	data_fault_misaligned,
	trap_scause,
	csr_state,
	csr_enb,
	csr_valid,
	timer_irq_take,
	csr_rdata,
	csr_read_addr,
	csr_old_value,
	csr_reg_data_1,
	data_mem_read_valid,
	data_mem_read_ready,
	data_mem_read_address,
	data_mem_read_data,
	data_mem_req_ready,
	data_mem_write_valid,
	data_mem_write_ready,
	data_mem_write_address,
	data_mem_write_data,
	mem_write_sel,
	vaddr,
	uart_out,
	bench_wb
);
	parameter [31:0] UART_MMIO_ADDR = 32'hf00400f0;
	parameter [31:0] UART_MMIO_FLAG = 32'hf00400f4;
	parameter [31:0] COUNTER_MMIO_ADDR = 32'hf004fff0;
	parameter [0:0] ENABLE_PULP = 1'b1;
	parameter [0:0] ENABLE_SV32_TLB = 1'b0;
	input wire clock;
	input wire reset_n;
	input wire cpu_stop;
	input wire [3:0] cpu_state;
	input wire cpu_trap;
	input wire timer_irq_ext;
	output wire branch_resolve_valid;
	output wire branch_resolve_taken;
	output wire [31:0] branch_resolve_pc;
	output wire [31:0] branch_resolve_target;
	input wire fifo_req_ready;
	output wire execute_task_busy;
	output wire execute_task_done;
	output wire fifo_read_state_sig;
	output wire execute_state_sig;
	input wire fifo_read_ready;
	output wire fifo_flush_sig;
	output wire [31:0] pc;
	output wire [31:0] counter;
	input wire [31:0] opcode;
	input wire [31:0] pc_now;
	input wire [31:0] csr_satp;
	input wire [1:0] priv_mode;
	output wire [31:0] alu_data;
	output wire pc_sel2;
	output wire [129:0] decoder_ctrl;
	input wire i_pf;
	output wire d_pf;
	output wire d_access_fault;
	input wire i_pf_event;
	input wire d_pf_event;
	output wire [31:0] data_fault_pc;
	output wire [31:0] data_fault_vaddr;
	output wire data_fault_is_store;
	output wire data_fault_misaligned;
	input wire [4:0] trap_scause;
	input wire [415:0] csr_state;
	output wire csr_enb;
	output wire csr_valid;
	output wire timer_irq_take;
	input wire [31:0] csr_rdata;
	output wire [11:0] csr_read_addr;
	output wire [31:0] csr_old_value;
	output wire [31:0] csr_reg_data_1;
	output wire data_mem_read_valid;
	input wire data_mem_read_ready;
	output wire [31:0] data_mem_read_address;
	input wire [31:0] data_mem_read_data;
	input wire data_mem_req_ready;
	output wire data_mem_write_valid;
	input wire data_mem_write_ready;
	output wire [31:0] data_mem_write_address;
	output wire [31:0] data_mem_write_data;
	output wire [2:0] mem_write_sel;
	output wire [31:0] vaddr;
	output wire [8:0] uart_out;
	output wire [37:0] bench_wb;
	wire decode_enb;
	wire decode_done;
	wire [129:0] decoded_ctrl;
	wire execute_valid;
	wire [129:0] execute_ctrl;
	wire [31:0] execute_reg_data_1;
	wire [31:0] execute_reg_data_2;
	wire [31:0] execute_alu_data;
	wire execute_done;
	wire [129:0] memory_ctrl;
	wire [31:0] memory_alu_data;
	wire [31:0] memory_reg_data_1;
	wire [31:0] memory_reg_data_2;
	wire [31:0] memory_pc;
	wire load_valid;
	wire store_valid;
	wire load_done;
	wire store_done;
	wire [31:0] load_read_data;
	wire [129:0] commit_ctrl;
	wire [31:0] commit_alu_data;
	wire commit_branch_taken;
	wire d_mmu_mem_valid;
	wire d_mmu_done;
	wire d_mmu_fault;
	wire d_page_fault;
	assign d_mmu_fault = d_page_fault || d_access_fault;
	wire d_mode_sv32;
	wire [31:0] d_mmu_mem_addr;
	wire [31:0] d_paddr;
	wire d_mmu_enb;
	wire cpu_state_done;
	wire [31:0] raw_load_data;
	wire is_counter_load;
	wire is_uart_flag_load;
	wire mem_access;
	wire mem_pending;
	wire mem_mmu_valid;
	wire mem_read_valid;
	wire mem_write_valid;
	wire [31:0] mem_address;
	wire [31:0] mem_write_data;
	wire mem_done;
	wire [8:0] mem_uart;
	assign mem_access = load_valid || store_valid;
	assign load_done = load_valid && mem_done;
	assign store_done = store_valid && mem_done;
	assign d_pf = d_mmu_fault || data_fault_misaligned;
	Branch #(.UART_MMIO_ADDR(UART_MMIO_ADDR)) u_memory(
		.clock(clock),
		.reset_n(reset_n),
		.cpu_stop(cpu_stop),
		.valid(mem_access),
		.decoder_ctrl(memory_ctrl),
		.in_vaddr(memory_alu_data),
		.r_data2(memory_reg_data_2),
		.mode_sv32(d_mode_sv32),
		.mmu_valid(mem_mmu_valid),
		.mmu_ready(d_mmu_done),
		.access_fault(d_mmu_fault),
		.d_paddr(d_paddr),
		.data_mem_address(mem_address),
		.data_mem_write_data(mem_write_data),
		.data_mem_read_valid(mem_read_valid),
		.data_mem_write_valid(mem_write_valid),
		.data_mem_req_ready(data_mem_req_ready),
		.data_mem_read_ready(data_mem_read_ready),
		.data_mem_write_ready(data_mem_write_ready),
		.uart(mem_uart),
		.pending(mem_pending),
		.done(mem_done),
		.misaligned_fault(data_fault_misaligned)
	);
	assign execute_state_sig = execute_valid;
	assign decoder_ctrl = commit_ctrl;
	assign alu_data = commit_alu_data;
	assign pc_sel2 = commit_branch_taken;
	assign mem_write_sel = memory_ctrl[77-:3];
	assign is_counter_load = (memory_ctrl[77-:3] == 3'b010) && (memory_alu_data == COUNTER_MMIO_ADDR);
	assign is_uart_flag_load = !memory_ctrl[76:75] && (memory_alu_data == UART_MMIO_FLAG);
	assign raw_load_data = (is_counter_load ? counter : (is_uart_flag_load ? 32'd1 : data_mem_read_data));
	assign load_read_data = raw_load_data;
	assign vaddr = memory_alu_data;
	assign data_fault_pc = memory_pc;
	assign data_fault_vaddr = memory_alu_data;
	assign data_fault_is_store = memory_ctrl[6];
	assign d_mmu_enb = mem_mmu_valid && mem_access;
	assign cpu_state_done = (load_done || store_done) || (d_pf && d_mmu_done);
	assign data_mem_read_valid = d_mmu_mem_valid | mem_read_valid;
	assign data_mem_read_address = (d_mmu_mem_valid ? d_mmu_mem_addr : mem_address);
	assign data_mem_write_address = mem_address;
	assign data_mem_write_valid = mem_write_valid;
	assign data_mem_write_data = mem_write_data;
	assign uart_out = mem_uart;
	PSC_InstructionUnit u_inst_unit(
		.bench_wb(bench_wb),
		.clock(clock),
		.reset_n(reset_n),
		.cpu_stop(cpu_stop),
		.cpu_trap(cpu_trap),
		.timer_irq_ext(timer_irq_ext),
		.branch_resolve_valid(branch_resolve_valid),
		.branch_resolve_taken(branch_resolve_taken),
		.branch_resolve_pc(branch_resolve_pc),
		.branch_resolve_target(branch_resolve_target),
		.priv_mode(priv_mode),
		.pc(pc),
		.counter(counter),
		.opcode(opcode),
		.pc_now(pc_now),
		.fifo_req_ready(fifo_req_ready),
		.fifo_read_ready(fifo_read_ready),
		.fifo_read_valid(fifo_read_state_sig),
		.fifo_flush(fifo_flush_sig),
		.decoded_ctrl(decoded_ctrl),
		.decode_enb(decode_enb),
		.decode_done(decode_done),
		.execute_valid(execute_valid),
		.execute_ctrl(execute_ctrl),
		.execute_reg_data_1(execute_reg_data_1),
		.execute_reg_data_2(execute_reg_data_2),
		.execute_alu_data(execute_alu_data),
		.execute_done(execute_done),
		.memory_ctrl(memory_ctrl),
		.memory_alu_data(memory_alu_data),
		.memory_reg_data_1(memory_reg_data_1),
		.memory_reg_data_2(memory_reg_data_2),
		.memory_pc(memory_pc),
		.load_valid(load_valid),
		.store_valid(store_valid),
		.load_done(load_done),
		.store_done(store_done),
		.load_read_data(load_read_data),
		.csr_state(csr_state),
		.csr_rdata(csr_rdata),
		.csr_read_addr(csr_read_addr),
		.csr_old_value(csr_old_value),
		.csr_reg_data_1(csr_reg_data_1),
		.csr_enb(csr_enb),
		.csr_valid(csr_valid),
		.timer_irq_take(timer_irq_take),
		.commit_ctrl(commit_ctrl),
		.commit_alu_data(commit_alu_data),
		.commit_branch_taken(commit_branch_taken),
		.d_pf(d_pf),
		.i_pf(i_pf),
		.d_pf_event(d_pf_event),
		.i_pf_event(i_pf_event),
		.trap_scause(trap_scause),
		.execute_task_busy(execute_task_busy),
		.execute_task_done(execute_task_done)
	);
	Decoder #(.ENABLE_PULP(ENABLE_PULP)) u_Decorder(
		.clock(clock),
		.reset_n(reset_n),
		.decode_enb(decode_enb),
		.opcode(opcode),
		.in_pc(pc_now),
		.current_priv(priv_mode),
		.tvm(csr_state[404]),
		.decode_done(decode_done),
		.decoder_ctrl(decoded_ctrl)
	);
	Execute #(
		.ENABLE_MUL(1'b1),
		.ENABLE_DIV(1'b1),
		.ENABLE_PULP(ENABLE_PULP)
	) u_execute(
		.clock(clock),
		.reset_n(reset_n),
		.execute_enb(execute_valid),
		.decoder_ctrl(execute_ctrl),
		.reg_data_addr1(execute_reg_data_1),
		.reg_data_addr2(execute_reg_data_2),
		.alu_data(execute_alu_data),
		.r_data1(),
		.r_data2(),
		.out_pc(),
		.busy(),
		.done(execute_done)
	);
	MMU #(.ENABLE_SV32_TLB(ENABLE_SV32_TLB)) u_mmu_d(
		.clk(clock),
		.reset_n(reset_n),
		.MMU_enb(d_mmu_enb),
		.vaddr(vaddr),
		.satp(csr_satp),
		.priv_mode(priv_mode),
		.mstatus(csr_state[415-:32]),
		.mem_access_fault(1'b0),
		.access_fault(d_access_fault),
		.access_r(memory_ctrl[7]),
		.access_w(memory_ctrl[6]),
		.access_x(1'b0),
		.mem_req_ready(data_mem_req_ready),
		.mem_rdata(data_mem_read_data),
		.mem_addr(d_mmu_mem_addr),
		.mem_valid(d_mmu_mem_valid),
		.mem_ready(data_mem_read_ready),
		.cpu_state_done(cpu_state_done),
		.sfence_vma(fifo_flush_sig && commit_ctrl[32]),
		.paddr(d_paddr),
		.page_fault(d_page_fault),
		.mode_sv32(d_mode_sv32),
		.mmu_done(d_mmu_done)
	);
endmodule
module PSC_RV32_core (
	clock,
	reset_n,
	cpu_stop,
	timer_irq_ext,
	program_mem_burst_mode,
	program_mem_read_valid,
	program_mem_read_ready,
	program_mem_read_address,
	program_mem_read_data,
	program_mem_req_ready,
	data_mem_read_valid,
	data_mem_read_ready,
	data_mem_read_address,
	data_mem_read_data,
	data_mem_req_ready,
	data_mem_write_valid,
	data_mem_write_ready,
	mem_write_sel,
	mem_write_address,
	mem_write_data,
	mmu_data_mem_read_valid,
	mmu_data_mem_read_ready,
	mmu_data_mem_read_address,
	mmu_data_mem_read_data,
	mmu_data_req_ready,
	is_fence_i,
	csr_DCACHE_CTRL,
	csr_DMA_CTRL,
	csr_DMA_WORDS,
	csr_DMA_SRC,
	csr_DMA_DST,
	csr_DMA_STATUS,
	csr_SA_CTRL,
	csr_SA_SIZE,
	csr_SA_STATUS,
	csr_SA_ADDR_A,
	csr_SA_ADDR_B,
	csr_SA_ADDR_C,
	csr_CPU_MON_CTRL,
	csr_CPU_MON_CYCLE,
	uart_out,
	bench_wb
);
	parameter [31:0] UART_MMIO_ADDR = 32'hf00400f0;
	parameter [31:0] UART_MMIO_FLAG = 32'hf00400f4;
	parameter [31:0] COUNTER_MMIO_ADDR = 32'hf004fff0;
	parameter [0:0] ENABLE_PULP = 1'b1;
	parameter [0:0] ENABLE_SV32_TLB = 1'b0;
	input wire clock;
	input wire reset_n;
	input wire cpu_stop;
	input wire timer_irq_ext;
	output wire program_mem_burst_mode;
	output wire program_mem_read_valid;
	input wire program_mem_read_ready;
	output wire [31:0] program_mem_read_address;
	input wire [31:0] program_mem_read_data;
	input wire program_mem_req_ready;
	output wire data_mem_read_valid;
	input wire data_mem_read_ready;
	output wire [31:0] data_mem_read_address;
	input wire [31:0] data_mem_read_data;
	input wire data_mem_req_ready;
	output wire data_mem_write_valid;
	input wire data_mem_write_ready;
	output wire [2:0] mem_write_sel;
	output wire [31:0] mem_write_address;
	output wire [31:0] mem_write_data;
	output wire mmu_data_mem_read_valid;
	input wire mmu_data_mem_read_ready;
	output wire [31:0] mmu_data_mem_read_address;
	input wire [31:0] mmu_data_mem_read_data;
	input wire mmu_data_req_ready;
	output wire is_fence_i;
	output wire [31:0] csr_DCACHE_CTRL;
	output wire [31:0] csr_DMA_CTRL;
	output wire [31:0] csr_DMA_WORDS;
	output wire [31:0] csr_DMA_SRC;
	output wire [31:0] csr_DMA_DST;
	input wire [31:0] csr_DMA_STATUS;
	output wire [31:0] csr_SA_CTRL;
	output wire [31:0] csr_SA_SIZE;
	input wire [31:0] csr_SA_STATUS;
	output wire [31:0] csr_SA_ADDR_A;
	output wire [31:0] csr_SA_ADDR_B;
	output wire [31:0] csr_SA_ADDR_C;
	output wire [31:0] csr_CPU_MON_CTRL;
	input wire [31:0] csr_CPU_MON_CYCLE;
	output wire [8:0] uart_out;
	output wire [37:0] bench_wb;
	wire [129:0] decoder_ctrl;
	wire [31:0] pc;
	wire [31:0] counter;
	reg [3:0] cpu_state;
	reg fetch_valid;
	wire fetch_ready;
	wire d_pf;
	wire i_pf;
	wire illegal_instruction;
	always @(posedge clock or negedge reset_n)
		if (!reset_n) begin
			cpu_state <= 4'd0;
			fetch_valid <= 1'b0;
		end
		else if (cpu_stop) begin
			cpu_state <= 4'd0;
			fetch_valid <= 1'b0;
		end
		else
			(* full_case, parallel_case *)
			case (cpu_state)
				4'd0: begin
					cpu_state <= 4'd1;
					fetch_valid <= 1'b0;
				end
				4'd1: begin
					fetch_valid <= 1'b1;
					if ((illegal_instruction | i_pf) | d_pf)
						cpu_state <= 4'd2;
				end
				4'd2: cpu_state <= 4'd1;
				4'd3: fetch_valid <= 1'b0;
				default: begin
					cpu_state <= 4'd0;
					fetch_valid <= 1'b0;
				end
			endcase
	wire [415:0] csr_state;
	localparam [1:0] PRIV_U = 2'b00;
	localparam [1:0] PRIV_S = 2'b01;
	localparam [1:0] PRIV_M = 2'b11;
	wire ecall_u;
	wire ecall_s;
	wire ecall_m;
	wire set_trap;
	wire [31:0] trap_sepc;
	reg fault_seen;
	wire d_pf_event;
	wire i_pf_event;
	wire [1:0] priv_mode;
	assign ecall_u = decoder_ctrl[8] && (priv_mode == PRIV_U);
	assign ecall_s = decoder_ctrl[8] && (priv_mode == PRIV_S);
	assign ecall_m = decoder_ctrl[8] && (priv_mode == PRIV_M);
	assign d_pf_event = d_pf && !fault_seen;
	assign i_pf_event = i_pf && !fault_seen;
	always @(posedge clock or negedge reset_n)
		if (!reset_n)
			fault_seen <= 1'b0;
		else if (!d_pf && !i_pf)
			fault_seen <= 1'b0;
		else
			fault_seen <= 1'b1;
	assign set_trap = ((decoder_ctrl[8] || decoder_ctrl[0]) || i_pf_event) || d_pf_event;
	wire [31:0] data_fault_pc;
	wire [31:0] data_fault_vaddr;
	wire data_fault_is_store;
	wire data_fault_misaligned;
	wire [31:0] i_fault_vaddr;
	assign trap_sepc = (d_pf_event ? data_fault_pc : (i_pf_event ? i_fault_vaddr : pc));
	wire [31:0] execute_vaddr;
	wire [31:0] trap_stval;
	wire [31:0] trap_scause;
	wire set_mtrap;
	wire [31:0] trap_mepc;
	wire [31:0] trap_mcause;
	wire timer_irq_take;
	assign trap_stval = (i_pf_event ? i_fault_vaddr : (d_pf_event ? data_fault_vaddr : 32'h00000000));
	wire d_access_fault;
	wire i_access_fault;
	assign trap_scause = (ecall_u ? 32'd8 : (ecall_s ? 32'd9 : (decoder_ctrl[0] ? 32'd2 : (i_pf_event ? (i_access_fault ? 32'd1 : 32'd12) : (d_pf_event ? (data_fault_misaligned ? (data_fault_is_store ? 32'd6 : 32'd4) : (d_access_fault ? (data_fault_is_store ? 32'd7 : 32'd5) : (data_fault_is_store ? 32'd15 : 32'd13))) : 32'd0)))));
	assign set_mtrap = ecall_m || timer_irq_take;
	assign trap_mepc = pc;
	assign trap_mcause = (timer_irq_take ? 32'h80000007 : (ecall_m ? 32'd11 : 32'd0));
	wire set_msip;
	wire clr_msip;
	wire set_mtip;
	wire clr_mtip;
	wire set_meip;
	wire clr_meip;
	assign set_msip = 1'b0;
	assign clr_msip = 1'b0;
	assign set_mtip = timer_irq_ext;
	assign clr_mtip = !timer_irq_ext;
	assign set_meip = 1'b0;
	assign clr_meip = 1'b0;
	wire [31:0] alu_data;
	wire pc_sel2;
	wire csr_enb;
	wire csr_valid;
	wire [31:0] csr_rdata;
	wire [11:0] csr_read_addr;
	wire [31:0] csr_old_value;
	wire [31:0] csr_reg_data_1;
	Csr u_csr(
		.clock(clock),
		.reset_n(reset_n),
		.csr_enb(csr_enb),
		.csr_valid(csr_valid),
		.csr_wr(decoder_ctrl[31]),
		.csr_cmd(decoder_ctrl[30-:2]),
		.csr_use_imm(decoder_ctrl[28]),
		.csr_addr(decoder_ctrl[27-:12]),
		.csr_read_addr(csr_read_addr),
		.csr_old_value(csr_old_value),
		.csr_zimm(decoder_ctrl[15-:5]),
		.csr_rs1_val(csr_reg_data_1),
		.csr_rdata(csr_rdata),
		.set_trap(set_trap),
		.trap_sepc(trap_sepc),
		.trap_scause(trap_scause),
		.trap_stval(trap_stval),
		.do_sret(decoder_ctrl[10]),
		.set_mtrap(set_mtrap),
		.trap_mepc(trap_mepc),
		.trap_mcause(trap_mcause),
		.do_mret(decoder_ctrl[9]),
		.set_msip(set_msip),
		.clr_msip(clr_msip),
		.set_mtip(set_mtip),
		.clr_mtip(clr_mtip),
		.set_meip(set_meip),
		.clr_meip(clr_meip),
		.priv_mode(priv_mode),
		.out_mstatus(csr_state[415-:32]),
		.out_medeleg(csr_state[383-:32]),
		.out_mie(csr_state[351-:32]),
		.out_mip(csr_state[319-:32]),
		.out_mtvec(csr_state[287-:32]),
		.out_mepc(csr_state[255-:32]),
		.out_mcause(csr_state[223-:32]),
		.out_sstatus(csr_state[191-:32]),
		.out_stvec(csr_state[159-:32]),
		.out_sepc(csr_state[127-:32]),
		.out_scause(csr_state[95-:32]),
		.out_stval(csr_state[63-:32]),
		.out_satp(csr_state[31-:32]),
		.out_DCACHE_CTRL(csr_DCACHE_CTRL),
		.out_DMA_CTRL(csr_DMA_CTRL),
		.out_DMA_WORDS(csr_DMA_WORDS),
		.out_DMA_SRC(csr_DMA_SRC),
		.out_DMA_DST(csr_DMA_DST),
		.in_DMA_STATUS(csr_DMA_STATUS),
		.out_SA_CTRL(csr_SA_CTRL),
		.out_SA_SIZE(csr_SA_SIZE),
		.in_SA_STATUS(csr_SA_STATUS),
		.out_SA_ADDR_A(csr_SA_ADDR_A),
		.out_SA_ADDR_B(csr_SA_ADDR_B),
		.out_SA_ADDR_C(csr_SA_ADDR_C),
		.out_CPU_MON_CTRL(csr_CPU_MON_CTRL),
		.in_CPU_MON_CYCLE(csr_CPU_MON_CYCLE)
	);
	wire [31:0] opcode;
	wire [31:0] fifo_opcode_data;
	wire [31:0] fifo_fetch_pc;
	wire fifo_req_ready;
	wire fifo_full;
	wire fifo_flush_sig;
	wire branch_resolve_valid;
	wire branch_resolve_taken;
	wire [31:0] branch_resolve_pc;
	wire [31:0] branch_resolve_target;
	wire fifo_read_ready;
	wire execute_task_busy;
	wire execute_task_done;
	wire fifo_read_state_sig;
	wire is_sfence_vma;
	assign is_sfence_vma = decoder_ctrl[32];
	assign is_fence_i = decoder_ctrl[33];
	wire i_fetch_fault_pending;
	assign i_pf = ((i_fetch_fault_pending && !execute_task_busy) && !fifo_req_ready) && (pc == i_fault_vaddr);
	wire [31:0] fetch_pc;
	assign fetch_pc = pc;
	PSC_RV32_FetchUnit #(.ENABLE_SV32_TLB(ENABLE_SV32_TLB)) u_fetch_unit(
		.clock(clock),
		.reset_n(reset_n),
		.cpu_stop(cpu_stop),
		.fetch_valid(fetch_valid),
		.fetch_ready(fetch_ready),
		.execute_task_busy(execute_task_busy),
		.execute_task_done(execute_task_done),
		.fifo_req_ready(fifo_req_ready),
		.fifo_full(fifo_full),
		.fifo_read_valid(fifo_read_state_sig),
		.fifo_read_ready(fifo_read_ready),
		.fifo_flush(fifo_flush_sig),
		.branch_resolve_valid(branch_resolve_valid),
		.branch_resolve_taken(branch_resolve_taken),
		.branch_resolve_pc(branch_resolve_pc),
		.branch_resolve_target(branch_resolve_target),
		.pc(fetch_pc),
		.csr_satp(csr_state[31-:32]),
		.csr_mstatus(csr_state[415-:32]),
		.i_access_fault(i_access_fault),
		.i_fault_vaddr(i_fault_vaddr),
		.priv_mode(priv_mode),
		.is_load(decoder_ctrl[7]),
		.is_store(decoder_ctrl[6]),
		.is_sfence_vma(is_sfence_vma),
		.fifo_ready(),
		.i_pf(i_fetch_fault_pending),
		.program_mem_burst_mode(program_mem_burst_mode),
		.program_mem_read_valid(program_mem_read_valid),
		.program_mem_read_ready(program_mem_read_ready),
		.program_mem_read_address(program_mem_read_address),
		.program_mem_read_data(program_mem_read_data),
		.program_mem_req_ready(program_mem_req_ready),
		.data_mem_read_valid(mmu_data_mem_read_valid),
		.data_mem_read_ready(mmu_data_mem_read_ready),
		.data_mem_read_address(mmu_data_mem_read_address),
		.data_mem_read_data(mmu_data_mem_read_data),
		.data_mem_read_req_ready(mmu_data_req_ready),
		.opcode(opcode),
		.fifo_opcode_data(fifo_opcode_data),
		.out_fetch_pc(fifo_fetch_pc)
	);
	wire execute_state_sig;
	assign illegal_instruction = decoder_ctrl[0];
	PSC_RV32_InstructionEngine #(
		.ENABLE_PULP(ENABLE_PULP),
		.ENABLE_SV32_TLB(ENABLE_SV32_TLB)
	) u_inst_engine(
		.bench_wb(bench_wb),
		.clock(clock),
		.reset_n(reset_n),
		.cpu_stop(cpu_stop),
		.cpu_state(cpu_state),
		.cpu_trap(cpu_state == 4'd2),
		.timer_irq_ext(timer_irq_ext),
		.fifo_req_ready(fifo_req_ready),
		.execute_task_busy(execute_task_busy),
		.execute_task_done(execute_task_done),
		.fifo_read_state_sig(fifo_read_state_sig),
		.execute_state_sig(execute_state_sig),
		.fifo_read_ready(fifo_read_ready),
		.fifo_flush_sig(fifo_flush_sig),
		.branch_resolve_valid(branch_resolve_valid),
		.branch_resolve_taken(branch_resolve_taken),
		.branch_resolve_pc(branch_resolve_pc),
		.branch_resolve_target(branch_resolve_target),
		.pc(pc),
		.counter(counter),
		.opcode(fifo_opcode_data),
		.pc_now(fifo_fetch_pc),
		.csr_satp(csr_state[31-:32]),
		.priv_mode(priv_mode),
		.alu_data(alu_data),
		.pc_sel2(pc_sel2),
		.decoder_ctrl(decoder_ctrl),
		.csr_state(csr_state),
		.csr_enb(csr_enb),
		.csr_valid(csr_valid),
		.timer_irq_take(timer_irq_take),
		.csr_rdata(csr_rdata),
		.csr_read_addr(csr_read_addr),
		.csr_old_value(csr_old_value),
		.csr_reg_data_1(csr_reg_data_1),
		.i_pf(i_pf),
		.d_pf(d_pf),
		.d_access_fault(d_access_fault),
		.i_pf_event(i_pf_event),
		.d_pf_event(d_pf_event),
		.data_fault_pc(data_fault_pc),
		.data_fault_vaddr(data_fault_vaddr),
		.data_fault_is_store(data_fault_is_store),
		.data_fault_misaligned(data_fault_misaligned),
		.trap_scause(trap_scause[4:0]),
		.data_mem_read_valid(data_mem_read_valid),
		.data_mem_read_ready(data_mem_read_ready),
		.data_mem_read_address(data_mem_read_address),
		.data_mem_read_data(data_mem_read_data),
		.data_mem_write_valid(data_mem_write_valid),
		.data_mem_write_ready(data_mem_write_ready),
		.data_mem_write_address(mem_write_address),
		.data_mem_write_data(mem_write_data),
		.mem_write_sel(mem_write_sel),
		.data_mem_req_ready(data_mem_req_ready),
		.vaddr(execute_vaddr),
		.uart_out(uart_out)
	);
endmodule
module PSC_Register (
	clock,
	reset_n,
	register_wenb,
	rf_wen,
	w_addr,
	w_data,
	r_addr1,
	r_addr2,
	reg_data_1,
	reg_data_2,
	bench_wb
);
	reg _sv2v_0;
	parameter signed [31:0] THREADS_NUM = 1;
	input wire clock;
	input wire reset_n;
	input wire register_wenb;
	input wire rf_wen;
	input wire [4:0] w_addr;
	input wire [31:0] w_data;
	input wire [4:0] r_addr1;
	input wire [4:0] r_addr2;
	output reg [31:0] reg_data_1;
	output reg [31:0] reg_data_2;
	output wire [37:0] bench_wb;
	reg [31:0] registers [0:31];
	integer i;
	always @(posedge clock or negedge reset_n)
		if (!reset_n)
			for (i = 0; i < 32; i = i + 1)
				registers[i] <= 32'd0;
		else if ((register_wenb && rf_wen) && (w_addr != 5'd0))
			registers[w_addr] <= w_data;
	always @(*) begin
		if (_sv2v_0)
			;
		reg_data_1 = (r_addr1 == 5'd0 ? 32'd0 : registers[r_addr1]);
		reg_data_2 = (r_addr2 == 5'd0 ? 32'd0 : registers[r_addr2]);
	end
	assign bench_wb = ((register_wenb && rf_wen) && (w_addr != 0) ? {1'b1, w_addr, w_data} : 38'b00000000000000000000000000000000000000);
	initial _sv2v_0 = 0;
endmodule
module UART_TX (
	clock,
	reset_n,
	tx_start,
	tx_data,
	tx_busy,
	uart_tx
);
	parameter integer CLKS_PER_BIT = 868;
	parameter integer CNTW = 10;
	input wire clock;
	input wire reset_n;
	input wire tx_start;
	input wire [7:0] tx_data;
	output reg tx_busy;
	output reg uart_tx;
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
endmodule
module UART_RX (
	clock,
	reset_n,
	uart_rx,
	rx_data,
	rx_ready
);
	parameter integer CLKS_PER_BIT = 868;
	parameter integer CNTW = 10;
	input wire clock;
	input wire reset_n;
	input wire uart_rx;
	output reg [7:0] rx_data;
	output reg rx_ready;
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
endmodule
module program_rom (
	addr,
	insn
);
	input [31:0] addr;
	output reg [31:0] insn;
	always @(*)
		case (addr)
			0: insn = 32'h04000293;
			1: insn = 32'h00000313;
			2: insn = 32'h00128293;
			3: insn = 32'h07f2f293;
			4: insn = 32'h00532023;
			5: insn = 32'h00032383;
			6: insn = 32'h10702023;
			7: insn = 32'h00430313;
			8: insn = 32'h03f37313;
			9: insn = 32'h00800e13;
			10: insn = 32'hfffe0e13;
			11: insn = 32'hfe0e1ee3;
			12: insn = 32'hfd9ff06f;
			default: insn = 32'h00000013;
		endcase
endmodule
module cpu (
	clock,
	reset_n,
	stim,
	fetch,
	wb_data,
	wb_addr,
	load_addr,
	load_data,
	store_addr,
	store_data,
	pins
);
	input clock;
	input reset_n;
	input [31:0] stim;
	output wire [31:0] fetch;
	output wire [31:0] wb_data;
	output wire [31:0] wb_addr;
	output wire [31:0] load_addr;
	output wire [31:0] load_data;
	output wire [31:0] store_addr;
	output wire [31:0] store_data;
	output wire [31:0] pins;
	wire request;
	wire burst;
	wire rd;
	wire wr;
	wire [31:0] pa;
	wire [31:0] ra;
	wire [31:0] wa;
	wire [31:0] wd;
	wire [2:0] size_sel;
	wire [37:0] wb;
	reg [3:0] remaining;
	reg [31:0] next_word;
	wire [31:0] index = (request ? pa >> 2 : next_word);
	wire valid = request || (remaining != 0);
	wire [31:0] instruction;
	program_rom rom(
		.addr(index),
		.insn(instruction)
	);
	always @(posedge clock or negedge reset_n)
		if (!reset_n) begin
			remaining <= 0;
			next_word <= 0;
		end
		else if (valid) begin
			remaining <= (request ? (burst ? 7 : 0) : remaining - 1'b1);
			next_word <= index + 1'b1;
		end
	wire [31:0] read_value;
	wire tx;
	wire busy;
	wire received;
	wire [7:0] byte_out;
	reg [31:0] ram [0:15];
	always @(posedge clock)
		if ((wr && (wa < 64)) && (size_sel == 2))
			ram[wa[5:2]] <= wd;
	assign read_value = (rd && (ra < 64) ? ram[ra[5:2]] : 0);
	UART_TX #(
		.CLKS_PER_BIT(8),
		.CNTW(3)
	) transmitter(
		.clock(clock),
		.reset_n(reset_n),
		.tx_start(wr && (wa == 256)),
		.tx_data(wd[7:0]),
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
		.rx_data(byte_out),
		.rx_ready(received)
	);
	PSC_RV32_core core(
		.clock(clock),
		.reset_n(reset_n),
		.cpu_stop(1'b0),
		.timer_irq_ext(1'b0),
		.program_mem_burst_mode(burst),
		.program_mem_read_valid(request),
		.program_mem_read_ready(valid),
		.program_mem_read_address(pa),
		.program_mem_read_data(instruction),
		.program_mem_req_ready(remaining == 0),
		.data_mem_read_valid(rd),
		.data_mem_read_ready(rd),
		.data_mem_read_address(ra),
		.data_mem_read_data(read_value),
		.data_mem_req_ready(1'b1),
		.data_mem_write_valid(wr),
		.data_mem_write_ready(wr),
		.mem_write_address(wa),
		.mem_write_data(wd),
		.mem_write_sel(size_sel),
		.mmu_data_mem_read_ready(1'b0),
		.mmu_data_mem_read_data(32'd0),
		.mmu_data_req_ready(1'b1),
		.csr_DMA_STATUS(32'd0),
		.csr_SA_STATUS(32'd0),
		.csr_CPU_MON_CYCLE(32'd0),
		.bench_wb(wb)
	);
	assign fetch = (valid ? index : 0);
	assign wb_data = wb[31:0];
	assign wb_addr = {26'd0, wb[37:32]};
	assign load_addr = (rd ? ra : 0);
	assign load_data = read_value;
	assign store_addr = (wr ? wa : 0);
	assign store_data = (wr ? wd : 0);
	assign pins = {17'd0, valid, wr, rd, tx, busy, received, byte_out, reset_n};
endmodule
