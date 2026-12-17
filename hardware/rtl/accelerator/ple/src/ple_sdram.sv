`timescale 1ns/1ps
// CPU_V1のデータキャッシュを共有するPLE。永続データは全てSDRAMに置く。
// mem_validと要求内容はmem_doneまで保持する。未完了の要求は最大1件。
module ple_sdram #(
    parameter integer PE_COUNT = 1,
    parameter [31:0] BASE = 32'h0012_0000,
    parameter PARALLEL_MEM = 1'b0
)(
    input  wire        clock,
    input  wire        reset_n,
    input  wire        valid,
    input  wire        wr,
    input  wire [7:0]  addr,
    input  wire [31:0] wdata,
    output wire        ready,
    output reg  [31:0] rdata,
    output reg         mem_valid,
    output reg         mem_write,
    output reg  [31:0] mem_addr,
    output reg  [31:0] mem_wdata,
    input  wire        mem_done,
    input  wire [31:0] mem_rdata,
    input  wire [255:0] mem_rline, // addressed cache line, valid with read completion
    output wire        mem_line_read,
    output wire        quiescent,
    output wire [PE_COUNT-1:0] lane_valid,
    output wire        lane_write,
    output wire [PE_COUNT*32-1:0] lane_addr, lane_wdata,
    input  wire [PE_COUNT-1:0] lane_done,
    input  wire [PE_COUNT*32-1:0] lane_rdata
);

    if (PE_COUNT != 1 && PE_COUNT != 2 && PE_COUNT != 4 && PE_COUNT != 8) begin : unsupported
        initial $fatal(1, "PLE supports 1, 2, 4 or 8 lanes");
    end
    if (BASE[4:0] != 0) begin : unaligned_base
        initial $fatal(1, "PLE SDRAM base must be cache-line aligned");
    end

    localparam integer CODE_DEPTH = 1024;
    localparam integer STATE_DEPTH = 512;
    localparam integer PC_BITS = $clog2(CODE_DEPTH);
    localparam integer SLOT_BITS = PC_BITS + 3;
    // BASE からの32ビット語オフセット。命令は最大8スロット×1024行。
    // The cache writeback window covers all regions through OUTS + 64 words.
    localparam [14:0] TAGS  = 15'h4000, RAM_A = 15'h4400, RAM_B = 15'h4600,
                      SEED  = 15'h4800, TEMP  = 15'h4a00, PORT  = 15'h4a80,
                      OUTS  = 15'h4ac0;
    localparam IMM = 34, LD = 35, ST = 36, OUT = 37, END_OP = 38,
               VECTOR = 39, PAIR = 40, MUL16 = 41, LD_NEXT = 42, IN_PORT = 43, NOP = 63;

    localparam IDLE = 0, CLEAR_OUT = 1, HOST = 2, HOST_SEED = 3, HOST_DONE = 4,
               PUT_LO = 5, PUT_HI = 6, PUT_TAG = 7, FETCH_TAG = 8, FETCH_CODE = 9,
               DECODE = 11, READ_A = 12, READ_B = 13, READ_C = 14,
               READ_OLD = 15, READ_SEED = 16, EXEC = 17, STORE = 18, RETIRE = 19,
               VECTOR_INIT = 20, VECTOR_MODE = 21, CHECKSUM = 22, SHIFT_ALIGN = 23,
               BUNDLE_A = 24, BUNDLE_B = 25, BUNDLE_C = 26, BUNDLE_STATE = 27, BUNDLE_STORE = 28;

    reg [4:0] phase;
    // Invalid host cursors stay out of range until the next address write.
    // Each extra high bit also catches the increment past the last entry.
    localparam CODE_BITS = PC_BITS + 1 + $clog2(PE_COUNT);
    reg [CODE_BITS:0] code_addr;
    reg upload_wide;
    reg [6:0] input_addr;
    reg [5:0] output_addr;
    reg [9:0] state_addr;
    reg [31:0] code_low;
    reg [31:0] ticks, cycles, active, accesses, error, issued, retired;
    reg [31:0] fetch_cycles, exec_cycles, stalls, vector_cycles, flushes;
    reg [PC_BITS-1:0] pc, queued_pc;
    reg [8:0] cursor;
    reg [2:0] lane;
    wire [3:0] active_pe;
    wire width_valid = wdata <= PE_COUNT &&
        (wdata == 1 || wdata == 2 || wdata == 4 || wdata == 8);
    if (PE_COUNT == 1) begin : fixed_width
        assign active_pe = 1;
    end else begin : selectable_width
        reg [3:0] width_reg;
        assign active_pe = width_reg;
        always @(posedge clock) begin
            if (!reset_n || (ready && wr && addr == 12))
                width_reg <= 4'(PE_COUNT);
            else if (ready && wr && addr == 136 && width_valid)
                width_reg <= wdata[3:0];
        end
    end
    reg busy, queued, bank, wide, second, use_seed, initialized;
    reg [31:0] host_data, previous, reduction;
    wire [14:0] current_base = bank ? RAM_B : RAM_A;
    wire [14:0] next_base = bank ? RAM_A : RAM_B;
    wire [31:0] upload = 32'(code_addr[CODE_BITS:1]);
    wire [31:0] upload_pc = upload_wide ? upload / PE_COUNT : upload;
    wire [31:0] upload_slot = upload_wide ? upload : upload * PE_COUNT;

    // パケットと演算中のオペランドだけをフリップフロップに保持する。
    reg [64*PE_COUNT-1:0] packet;
    reg [32*PE_COUNT-1:0] arg_a, arg_b, arg_c, old_word, result;
    wire [63:0] insn = packet[63:0];
    wire [63:0] slot = packet[lane*64 +: 64];
    wire [5:0] op = insn[63:58];
    wire [5:0] dest = insn[52:47];
    wire [31:0] imm = insn[31:0];
    wire bundle = wide && op != END_OP;
    wire pair_op = !bundle && op == PAIR;
    wire vector_op = !bundle && op == VECTOR;
    wire [28:0] half_op = second || lane != 0 ? insn[28:0] : insn[57:29];
    wire [5:0] fn = bundle ? slot[63:58] : op;
    wire [5:0] alu_fn = vector_op ? insn[46:41] : pair_op ? half_op[28:23] : fn;
    wire no_operands = fn == NOP || fn == IMM;
    wire load_state = fn == LD || fn == LD_NEXT;
    wire read_a_only = fn == OUT || fn == IN_PORT ||
                       (fn == ST && (bundle || !insn[34]));
    // MOV, NOT, bit extraction and parity do not consume B. Only the
    // select, mask and bitfield ALU operations consume a third operand.
    wire need_b = alu_fn != 0 && alu_fn != 4 && alu_fn != 22 && alu_fn != 33;
    wire need_c = alu_fn == 19 || alu_fn == 20 || alu_fn == 22 || alu_fn == 23;
    // A vector group advances by the active width, so its unit-stride words fit
    // in one 32-byte line even when the final group contains fewer lanes.
    wire vector_line_read = vector_op && PE_COUNT > 1 && !need_c;
    wire [4:0] vector_read_phase = need_c ? READ_C : READ_OLD;
    wire [255:0] shifted_line = mem_rline >> {cursor[2:0], 5'b0};
    wire [32*PE_COUNT-1:0] vector_words = shifted_line[32*PE_COUNT-1:0];
    // DECODE checks all state indices before any memory request.
    wire [8:0] vector_index = PE_COUNT == 1 ? cursor * imm[23:16] : cursor + 9'(lane);
    wire [8:0] index = bundle ? slot[8:0] : vector_op ? vector_index : imm[8:0];
    wire [31:0] count = {16'd0, imm[15:0]};
    wire [31:0] last_word = (count - 1) * imm[23:16];
    // Multi-lane vectors require unit stride, so the bound needs no multiply.
    wire invalid_vector_span = PE_COUNT > 1 ? (imm[23:16] != 1 || count > STATE_DEPTH) :
                               (imm[23:16] == 0 || last_word >= STATE_DEPTH);
    // DECODE guarantees 1..512 words and cursor advances by whole groups.
    wire [9:0] remaining = count[9:0] - {1'b0, cursor};
    wire [3:0] vector_lanes = remaining < 10'(active_pe) ? remaining[3:0] : active_pe;
    wire [3:0] lanes = bundle ? active_pe : pair_op && PE_COUNT > 1 ? 4'd2 :
                       vector_op ? vector_lanes : 4'd1;
    wire last_lane = {1'b0, lane} + 4'd1 >= lanes;
    wire [31:0] a = arg_a[lane*32 +: 32];
    wire [31:0] b = arg_b[lane*32 +: 32];
    wire [31:0] old = old_word[lane*32 +: 32];
    wire [31:0] value = result[lane*32 +: 32];

    // Select a source register before translating its ID to a memory region.
    wire [7:0] bundle_src = phase == READ_A ? slot[45:38] :
                            phase == READ_B ? slot[37:30] : slot[29:22];
    wire [5:0] scalar_src = phase == READ_A ? (pair_op ? half_op[11:6] : insn[46:41]) :
                            phase == READ_B ? (pair_op ? half_op[5:0] : insn[40:35]) :
                                              insn[34:29];
    wire direct_port = phase == READ_A && op == IN_PORT;
    wire src_is_port = bundle ? bundle_src[7] : direct_port || scalar_src >= 48;
    wire [6:0] src_index = bundle ? (src_is_port ? {1'b0, bundle_src[5:0]} : bundle_src[6:0]) :
                           direct_port ? {1'b0, imm[5:0]} :
                           src_is_port ? {3'b0, scalar_src[3:0]} : {1'b0, scalar_src};
    // VLIW fetch starts at slot zero, then slot four for an 8-PE row.
    wire [SLOT_BITS-1:0] fetch_slot = (SLOT_BITS'(pc) << $clog2(PE_COUNT)) |
                                     (SLOT_BITS'(lane) & SLOT_BITS'(PE_COUNT-1));
    localparam integer FETCH_BITS = 64 * (PE_COUNT < 4 ? PE_COUNT : 4);
    wire [FETCH_BITS-1:0] code_line;
    if (PE_COUNT == 1) assign code_line = mem_rline[fetch_slot[1:0]*64 +: 64];
    else if (PE_COUNT == 2) assign code_line = mem_rline[fetch_slot[1]*128 +: 128];
    else assign code_line = mem_rline;
    reg [14:0] word_offset;
    assign mem_addr = BASE + {15'b0, word_offset, 2'b00};

    // 全スロットを検査してから最初の書き込みを許可する。
    wire [5:0] opcode [0:PE_COUNT-1];
    wire [31:0] calculated [0:PE_COUNT-1];
    wire [PE_COUNT-1:0] arithmetic, state_op;
    wire [PE_COUNT-1:0] shift_op;
    wire parallel_bundle = PARALLEL_MEM && bundle;
    wire bundle_memory = PARALLEL_MEM && phase >= BUNDLE_A && phase <= BUNDLE_STORE;
    wire bundle_memory_done = (lane_valid & ~lane_done) == 0;
    reg [PE_COUNT-1:0] completed_lanes;
    assign lane_write = phase == BUNDLE_STORE;

    // A bundle reads every source before any slot writes back. Each memory
    // phase holds a lane's request until its bank acknowledges that lane.
    for (genvar g = 0; g < PE_COUNT; g++) begin : bundle_memory_port
        if (PARALLEL_MEM) begin : enabled
            wire [63:0] u = packet[64*g +: 64];
            wire [5:0] operation = opcode[g];
            wire state_load = operation == LD || operation == LD_NEXT;
            wire uses_a = operation != NOP && operation != IMM && !state_load;
            wire uses_b = uses_a && operation != ST && operation != OUT &&
                          operation != 0 && operation != 4 && operation != 22 && operation != 33;
            wire uses_c = operation == 19 || operation == 20 || operation == 22 || operation == 23;
            wire [7:0] source = phase == BUNDLE_A ? u[45:38] :
                               phase == BUNDLE_B ? u[37:30] : u[29:22];
            wire [14:0] source_word = source[7] ? PORT | 15'(source[5:0]) : TEMP | 15'(source[6:0]);
            reg request;
            reg [14:0] address_word;
            reg [31:0] data;

            always @* begin
                request = 0;
                address_word = source_word;
                data = result[32*g +: 32];
                case (phase)
                    BUNDLE_A: request = uses_a;
                    BUNDLE_B: request = uses_b;
                    BUNDLE_C: request = uses_c;
                    BUNDLE_STATE: begin
                        request = state_load;
                        address_word = (operation == LD_NEXT ? next_base : current_base) | 15'(u[8:0]);
                    end
                    BUNDLE_STORE: begin
                        request = operation != NOP;
                        address_word = TEMP | 15'(u[52:46]);
                        case (operation)
                            IMM: data = u[31:0];
                            LD, LD_NEXT: data = old_word[32*g +: 32];
                            ST: begin
                                address_word = next_base | 15'(u[8:0]);
                                data = arg_a[32*g +: 32];
                            end
                            OUT: begin
                                address_word = OUTS | 15'(u[51:46]);
                                data = arg_a[32*g +: 32];
                            end
                            default: ;
                        endcase
                    end
                    default: ;
                endcase
            end

            assign lane_valid[g] = request && !completed_lanes[g];
            assign lane_addr[32*g +: 32] = BASE + {15'b0, address_word, 2'b00};
            assign lane_wdata[32*g +: 32] = data;
        end else begin : disabled
            assign lane_valid[g] = 0;
            assign lane_addr[32*g +: 32] = 0;
            assign lane_wdata[32*g +: 32] = 0;
        end
    end
    reg malformed;
    always @* begin
        malformed = 0;
        for (integer i = 0; i < PE_COUNT; i++) begin
            if (i >= 32'(active_pe) && opcode[i] != NOP) malformed = 1;
            if (opcode[i] > OUT && opcode[i] != MUL16 && opcode[i] != LD_NEXT &&
                opcode[i] != NOP) malformed = 1;
            if (state_op[i] && packet[i*64 +: 32] >= STATE_DEPTH) malformed = 1;
            if (opcode[i] == OUT && packet[i*64+52]) malformed = 1;
            for (integer j = 0; j < i; j++) begin
                if (packet[i*64 +: 32] == packet[j*64 +: 32] &&
                    ((opcode[i] == ST && (opcode[j] == ST || opcode[j] == LD_NEXT)) ||
                     (opcode[j] == ST && opcode[i] == LD_NEXT))) malformed = 1;
                if (opcode[i] != NOP && opcode[j] != NOP && opcode[i] != ST &&
                    opcode[j] != ST && (opcode[i] == OUT) == (opcode[j] == OUT) &&
                    packet[i*64+46 +: 7] == packet[j*64+46 +: 7]) malformed = 1;
            end
        end
    end
    wire bad = bundle ? malformed :
        op > IN_PORT || (op == IN_PORT && (imm >= 64 || dest >= 48)) ||
        ((op == LD || op == ST || op == LD_NEXT) && imm >= STATE_DEPTH) ||
        ((op <= LD || op == LD_NEXT || op == MUL16) && dest >= 48) ||
        (pair_op && (insn[57:52] > 18 || insn[28:23] > 18 ||
                     insn[46:41] >= 48 || insn[17:12] >= 48)) ||
        (vector_op && (count == 0 || invalid_vector_span || insn[46:41] > 33));

    for (genvar g = 0; g < PE_COUNT; g++) begin : pe
        wire [63:0] u = packet[g*64 +: 64];
        wire [28:0] sub = g == 0 && !second ? insn[57:29] : insn[28:0];
        wire [5:0] alu_op = bundle ? u[63:58] : pair_op ? sub[28:23] :
                            vector_op ? insn[46:41] : op;
        wire [4:0] width_m1 = pair_op ? sub[22:18] : u[57:53];
        wire [31:0] feed;
        if (g == 0) assign feed = previous;
        else assign feed = old_word[(g-1)*32 +: 32];
        // Instruction fields settle during operand reads, before EXEC.
        reg [5:0] exec_op;
        reg exec_vector;
        reg [31:0] exec_mask;
        always @(posedge clock) begin
            exec_op <= alu_op;
            exec_vector <= vector_op;
            exec_mask <= vector_op ? (imm[24] && remaining == 10'(g + 1) ?
                                      32'hffff : 32'hffff_ffff) :
                                     (32'hffff_ffff >> (5'd31 - width_m1));
        end
        wire [31:0] y;
        ple_pe #(.PIPELINE_SHIFT(1)) alu (
            .clock (clock),
            .latch_shift (phase == SHIFT_ALIGN),
            .op (exec_op),
            .a  (exec_vector ? old_word[g*32 +: 32] : arg_a[g*32 +: 32]),
            .b  (exec_vector ? feed : arg_b[g*32 +: 32]),
            .c  (arg_c[g*32 +: 32]),
            .y  (y)
        );
        wire [31:0] v = exec_vector && use_seed ? arg_a[g*32 +: 32] : y;
        assign calculated[g] = v & exec_mask;
        assign opcode[g] = u[63:58];
        assign arithmetic[g] = opcode[g] < IMM || opcode[g] == MUL16;
        assign state_op[g] = opcode[g] == ST || opcode[g] == LD || opcode[g] == LD_NEXT;
        assign shift_op[g] = (alu_op >= 10 && alu_op <= 14) || alu_op == 22 || alu_op == 23;
    end

    // MMIO。処理中はカウンタ参照と次の起動要求だけを受け付ける。
    wire state_in_range = state_addr < 10'(STATE_DEPTH);
    wire host_memory = wr ? (addr == 28 && input_addr < 64) ||
                       ((addr == 52 || addr == 80) && state_in_range) ||
                       (addr == 44 && code_addr[0] && upload_pc < CODE_DEPTH) :
                       addr == 36 || (addr == 52 && state_in_range);
    wire immediate = (!wr && !host_memory && addr != 52) || (wr && addr == 20 && !queued);
    assign quiescent = !valid && ((phase == IDLE && !queued) ||
                                 (phase == CLEAR_OUT && !initialized));
    assign mem_line_read = phase == FETCH_CODE ||
                           (vector_line_read && (phase == READ_OLD || phase == READ_SEED));
    assign ready = valid && (phase == HOST_DONE ||
                   (phase == IDLE && !queued && !host_memory) ||
                   (phase != CLEAR_OUT && (busy || queued) && immediate));

    always @* begin
        case (addr)
            0:   rdata = 32'h504c4531;
            4, 92, 132, 140: rdata = 1;
            8:   rdata = PE_COUNT;
            16:  rdata = {30'd0, error != 0, busy || queued};
            36:  rdata = host_data;
            52:  rdata = state_in_range ? host_data : 0;
            56:  rdata = ticks;
            60:  rdata = cycles;
            64:  rdata = active;
            72:  rdata = error;
            76:  rdata = accesses;
            84:  rdata = CODE_DEPTH;
            88:  rdata = STATE_DEPTH;
            96:  rdata = fetch_cycles;
            100: rdata = exec_cycles;
            104: rdata = issued;
            108: rdata = retired;
            112, 120: rdata = stalls;
            124: rdata = vector_cycles;
            128: rdata = flushes;
            136: rdata = 32'(active_pe);
            default: rdata = 0;
        endcase
    end

    // MMIO要求はキャッシュ側で応答まで保持される。
    always @* begin
        mem_valid = 1;
        mem_write = 0;
        word_offset = 0;
        mem_wdata = wdata;
        case (phase)
            CLEAR_OUT: begin
                // ブート中は自発的にキャッシュを起動しない。
                mem_valid = initialized || valid;
                word_offset = OUTS;
                mem_write = 1;
                mem_wdata = 0;
            end
            HOST: begin
                mem_write = wr;
                case (addr)
                    28: word_offset = PORT | 15'(input_addr[5:0]);
                    36: word_offset = OUTS | 15'(output_addr[5:0]);
                    80: word_offset = SEED | 15'(state_addr[8:0]);
                    default: word_offset = current_base | 15'(state_addr[8:0]);
                endcase
            end
            HOST_SEED: begin
                mem_write = 1;
                word_offset = SEED | 15'(state_addr[8:0]);
            end
            PUT_LO, PUT_HI: begin
                mem_write = 1;
                word_offset = {1'b0, upload_slot[SLOT_BITS-1:0], phase == PUT_HI};
                if (phase == PUT_LO) mem_wdata = code_low;
            end
            PUT_TAG: begin
                mem_write = 1;
                word_offset = TAGS | 15'(upload_pc[PC_BITS-1:0]);
                mem_wdata = {31'd0, upload_wide};
            end
            FETCH_TAG: word_offset = TAGS | 15'(pc);
            FETCH_CODE: word_offset = {1'b0, fetch_slot, 1'b0};
            VECTOR_INIT: word_offset = PORT;
            VECTOR_MODE: word_offset = PORT | 15'd1;
            READ_A, READ_B, READ_C: begin
                mem_valid = phase != READ_A || (!no_operands && !load_state);
                word_offset = (src_is_port ? PORT : TEMP) | 15'(src_index);
            end
            READ_OLD: word_offset = (fn == LD_NEXT ? next_base : current_base) | 15'(index);
            READ_SEED: word_offset = SEED | 15'(index);
            STORE: begin
                mem_valid = fn != NOP;
                mem_write = 1;
                word_offset = bundle ? TEMP | 15'(slot[52:46]) :
                           pair_op ? TEMP | 15'(half_op[17:12]) : TEMP | 15'(dest);
                mem_wdata = value;
                case (fn)
                    ST, VECTOR: begin
                        word_offset = next_base | 15'(index);
                        if (fn == ST) mem_wdata = !bundle && insn[34] && b == 0 ? old : a;
                    end
                    OUT: begin
                        word_offset = OUTS | 15'(bundle ? slot[51:46] : dest);
                        mem_wdata = a;
                    end
                    IMM: mem_wdata = slot[31:0];
                    LD, LD_NEXT: mem_wdata = old;
                    IN_PORT: mem_wdata = a;
                    default: begin end
                endcase
            end
            CHECKSUM: begin
                mem_write = 1;
                word_offset = OUTS;
                mem_wdata = {16'd0, reduction[31:16] ^ reduction[15:0]};
            end
            default: mem_valid = 0;
        endcase
    end

    // 読み出し完了後に次のPEへ進む。同じパケットの全入力が揃うまで書き込まない。
    wire need_old = vector_op || (!bundle && op == ST && insn[34]);
    wire finish_read = (phase == READ_A && no_operands) ||
        (mem_done && ((phase == READ_A && (read_a_only || (!need_b && !need_c && !need_old))) ||
                     (phase == READ_B && !need_c && !need_old) || (phase == READ_C && !need_old) ||
                     (phase == READ_OLD && !(vector_op && use_seed)) || phase == READ_SEED));

    always @(posedge clock) begin
        if (!reset_n || (ready && wr && addr == 12)) begin
            phase         <= CLEAR_OUT;
            initialized   <= reset_n;
            code_addr     <= 0;
            upload_wide   <= 0;
            code_low      <= 0;
            input_addr    <= 0;
            output_addr   <= 0;
            state_addr    <= 0;
            bank          <= 0;
            busy          <= 0;
            queued        <= 0;
            ticks         <= 0;
            cycles        <= 0;
            active        <= 0;
            accesses      <= 0;
            error         <= 0;
            issued        <= 0;
            retired       <= 0;
            fetch_cycles  <= 0;
            exec_cycles   <= 0;
            vector_cycles <= 0;
            stalls        <= 0;
            flushes       <= 0;
            completed_lanes <= 0;
        end else begin
            if (ready && wr) begin
                case (addr)
                    20: begin
                        if (wdata < CODE_DEPTH) begin
                            queued <= 1;
                            queued_pc <= wdata[PC_BITS-1:0];
                        end else error <= 1;
                    end
                    24: input_addr <= {|wdata[31:6], wdata[5:0]};
                    28: if (input_addr < 64) input_addr <= input_addr + 1;
                        else error <= 2;
                    32: output_addr <= wdata[5:0];
                    40: begin
                        upload_wide <= wdata[31];
                        code_addr <= {|wdata[30:CODE_BITS], wdata[CODE_BITS-1:0]};
                    end
                    44: begin
                        if (upload_pc >= CODE_DEPTH) error <= 3;
                        else begin
                            if (!code_addr[0]) code_low <= wdata;
                            code_addr <= code_addr + 1;
                        end
                    end
                    48: state_addr <= {|wdata[31:9], wdata[8:0]};
                    52, 80: if (state_in_range) state_addr <= state_addr + 1;
                            else error <= 4;
                    136: if (!width_valid) error <= 5;
                    default: error <= 5;
                endcase
            end
            if (ready && !wr && addr == 52 && !state_in_range) error <= 4;
            if (busy) begin
                cycles <= cycles + 1;
                if ((mem_valid && !mem_done) || (bundle_memory && !bundle_memory_done))
                    stalls <= stalls + 1;
                if (phase == FETCH_TAG || phase == FETCH_CODE)
                    fetch_cycles <= fetch_cycles + 1;
            end
            case (phase)
                CLEAR_OUT: if (mem_done) begin
                    initialized <= 1;
                    phase <= IDLE;
                end
                IDLE: begin
                    if (queued) begin
                        pc <= queued_pc;
                        queued <= 0;
                        busy <= 1;
                        phase <= FETCH_TAG;
                    end else if (valid && host_memory) begin
                        phase <= addr == 44 ? PUT_LO : HOST;
                    end
                end
                HOST: if (mem_done) begin
                    host_data <= mem_rdata;
                    phase <= wr && addr == 52 ? HOST_SEED : HOST_DONE;
                end
                HOST_SEED: if (mem_done) phase <= HOST_DONE;
                HOST_DONE: if (ready) phase <= IDLE;
                PUT_LO: if (mem_done) phase <= PUT_HI;
                PUT_HI: if (mem_done) phase <= PUT_TAG;
                PUT_TAG: if (mem_done) phase <= HOST_DONE;
                FETCH_TAG: if (mem_done) begin
                    wide <= mem_rdata[0];
                    lane <= 0;
                    second <= 0;
                    phase <= FETCH_CODE;
                end
                FETCH_CODE: if (mem_done) begin
                    if (PE_COUNT > 4 && lane != 0) packet[64*PE_COUNT-FETCH_BITS +: FETCH_BITS] <= code_line;
                    else packet[0 +: FETCH_BITS] <= code_line;
                    // Scalar and END instructions need only the first line.
                    if (PE_COUNT > 4 && wide && lane == 0 && code_line[63:58] != END_OP) begin
                        lane <= 4;
                    end else begin
                        lane <= 0;
                        phase <= DECODE;
                    end
                end
                DECODE: begin
                    issued <= issued + 1;
                    if (bad || (pc == PC_BITS'(CODE_DEPTH - 1) && op != END_OP)) begin
                        busy <= 0;
                        error <= 6;
                        flushes <= flushes + 1;
                        phase <= IDLE;
                    end else if (op == END_OP) begin
                        if (|imm[1:0]) bank <= !bank;
                        if (imm[0]) ticks <= ticks + 1;
                        exec_cycles <= exec_cycles + 1;
                        retired <= retired + 1;
                        flushes <= flushes + 1;
                        busy <= 0;
                        phase <= IDLE;
                    end else if (vector_op) begin
                        cursor <= 0;
                        reduction <= 0;
                        phase <= VECTOR_INIT;
                    end else phase <= parallel_bundle ? BUNDLE_A : READ_A;
                end
                BUNDLE_A, BUNDLE_B, BUNDLE_C, BUNDLE_STATE, BUNDLE_STORE: begin
                    for (integer g = 0; g < PE_COUNT; g++) begin
                        if (lane_valid[g] && lane_done[g]) begin
                            case (phase)
                                BUNDLE_A: arg_a[32*g +: 32] <= lane_rdata[32*g +: 32];
                                BUNDLE_B: arg_b[32*g +: 32] <= lane_rdata[32*g +: 32];
                                BUNDLE_C: arg_c[32*g +: 32] <= lane_rdata[32*g +: 32];
                                BUNDLE_STATE: old_word[32*g +: 32] <= lane_rdata[32*g +: 32];
                                default: ;
                            endcase
                        end
                    end
                    completed_lanes <= bundle_memory_done ? '0 : completed_lanes | (lane_valid & lane_done);
                    if (bundle_memory_done) begin
                        case (phase)
                            BUNDLE_A: phase <= BUNDLE_B;
                            BUNDLE_B: phase <= BUNDLE_C;
                            BUNDLE_C: phase <= BUNDLE_STATE;
                            BUNDLE_STATE: phase <= (|shift_op) ? SHIFT_ALIGN : EXEC;
                            default: phase <= RETIRE;
                        endcase
                    end
                end
                VECTOR_INIT: if (mem_done) begin
                    previous <= mem_rdata << 16;
                    phase <= VECTOR_MODE;
                end
                VECTOR_MODE: if (mem_done) begin
                    use_seed <= mem_rdata[0];
                    phase <= vector_read_phase;
                end
                READ_A: begin
                    if (load_state) phase <= READ_OLD;
                    else if (mem_done && !no_operands) begin
                        arg_a[lane*32 +: 32] <= mem_rdata;
                        phase <= need_b ? READ_B : READ_C;
                    end
                end
                READ_B: if (mem_done) begin
                    arg_b[lane*32 +: 32] <= mem_rdata;
                    phase <= need_c ? READ_C : READ_OLD;
                end
                READ_C: if (mem_done) begin
                    arg_c[lane*32 +: 32] <= mem_rdata;
                    if (need_old) phase <= READ_OLD;
                end
                READ_OLD: if (mem_done) begin
                    if (vector_line_read) old_word <= vector_words;
                    else old_word[lane*32 +: 32] <= mem_rdata;
                    if (vector_op && use_seed) phase <= READ_SEED;
                end
                // VECTOR skips READ_A, so its seed can reuse the A register.
                READ_SEED: if (mem_done) begin
                    if (vector_line_read) arg_a <= vector_words;
                    else arg_a[lane*32 +: 32] <= mem_rdata;
                end
                SHIFT_ALIGN: phase <= EXEC;
                EXEC: begin
                    for (integer j = 0; j < PE_COUNT; j++)
                        result[j*32 +: 32] <= calculated[j];
                    exec_cycles <= exec_cycles + 1;
                    if (bundle) begin
                        active <= active + $countones(arithmetic);
                        accesses <= accesses + $countones(state_op);
                    end else if (vector_op) begin
                        vector_cycles <= vector_cycles + 1;
                        active <= active + 32'(lanes);
                        accesses <= accesses + 32'(lanes) * 2;
                    end else if (op == LD || op == LD_NEXT || op == ST)
                        accesses <= accesses + 1;
                    else if (op != IMM && op != OUT && op != IN_PORT)
                        active <= active + 32'(lanes);
                    phase <= parallel_bundle ? BUNDLE_STORE : STORE;
                end
                STORE: if (fn == NOP || mem_done) begin
                    if (vector_op) reduction <= reduction ^ value;
                    if (!last_lane) lane <= lane + 1;
                    else begin
                        lane <= 0;
                        if (pair_op && PE_COUNT == 1 && !second) begin
                            second <= 1;
                            phase <= READ_A;
                        end else if (vector_op && remaining > 10'(active_pe)) begin
                            cursor <= cursor + 9'(active_pe);
                            previous <= old;
                            phase <= vector_read_phase;
                        end else phase <= vector_op ? CHECKSUM : RETIRE;
                    end
                end
                CHECKSUM: if (mem_done) phase <= RETIRE;
                RETIRE: begin
                    retired <= retired + 1;
                    pc <= pc + 1;
                    phase <= FETCH_TAG;
                end
                default: phase <= IDLE;
            endcase
            if (finish_read) begin
                if (last_lane || vector_line_read) begin
                    lane <= 0;
                    phase <= (|shift_op) ? SHIFT_ALIGN : EXEC;
                end else begin
                    lane <= lane + 1;
                    phase <= vector_op ? vector_read_phase : READ_A;
                end
            end
        end
    end
endmodule
