`timescale 1ns/1ps
// CPU_V1のデータキャッシュを共有するPLE。永続データは全てSDRAMに置く。
// mem_validと要求内容はmem_doneまで保持する。未完了の要求は最大1件。
module ple_sdram #(
    parameter integer PE_COUNT = 1,
    parameter [31:0] BASE = 32'h0012_0000,
    parameter PARALLEL_MEM = 1'b0,
    parameter STREAMING = 1'b0,
    parameter [6:0] STREAM_FEATURES = 7'h7f,
    parameter TILE_DMA = 1'b0,
    parameter TILE_REDUCE = 1'b1,
    parameter STREAM_GROUP = 1'b0,
    parameter integer L1_ROWS = 0,
    parameter WINDOW_BUFFER = 1'b1,
    parameter HOST_STREAM = 1'b0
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
    output wire        mem_line_write, mem_line_allocate,
    output wire [255:0] mem_wline,
    output wire        quiescent,
    output wire [PE_COUNT-1:0] lane_valid,
    output wire        lane_write,
    output wire [PE_COUNT*32-1:0] lane_addr, lane_wdata,
    input  wire [PE_COUNT-1:0] lane_done,
    input  wire [PE_COUNT*32-1:0] lane_rdata,
    input  wire invalidate_l1
);

    if (PE_COUNT != 1 && PE_COUNT != 2 && PE_COUNT != 4 && PE_COUNT != 8) begin : unsupported
        initial $fatal(1, "PLE supports 1, 2, 4 or 8 lanes");
    end
    if (BASE[4:0] != 0) begin : unaligned_base
        initial $fatal(1, "PLE SDRAM base must be cache-line aligned");
    end
    if (STREAMING && (PE_COUNT != 8 || !PARALLEL_MEM)) begin : unsupported_stream
        initial $fatal(1, "The line streamer requires the eight-bank PLE");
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
               BUNDLE_A = 24, BUNDLE_B = 25, BUNDLE_C = 26, BUNDLE_STATE = 27, BUNDLE_STORE = 28,
               STREAM_PREV = 29, STREAM_INPUT = 30, STREAM_CARRY = 31,
               STREAM_REPLAY = 32, STREAM_WRITE = 33, STREAM_ZERO_CHECK = 34;

    localparam PACKET_LOAD = 35, VALIDATE = 36, ALU_INPUT = 37, ALU_RUN = 38,
               ALU_SELECT = 39, STREAM_INDEX = 40, STREAM_DATA = 41, CLASSIFY = 42,
               REPLAY_LOOKUP = 43, CHECK_ZERO = 44, CHECK_SLOTS = 45, STREAM_BATCH = 46;
    reg [5:0] phase;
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

    // Break the return path from the cache before decoding the next phase.
    reg resp_done;
    reg [31:0] resp_rdata;
    reg [255:0] resp_rline;
    always @(posedge clock) begin
        resp_done <= reset_n && mem_done;
        resp_rdata <= mem_rdata;
        resp_rline <= mem_rline;
    end

    // パケットと演算中のオペランドだけをフリップフロップに保持する。
    reg [64*PE_COUNT-1:0] fetched_packet;
    wire [64*PE_COUNT-1:0] packet_in;
    reg [64*PE_COUNT-1:0] packet;
    // Never drive the 8 lane decoders directly from the replay BSRAM.
    always @(posedge clock)
        if (phase == PACKET_LOAD) packet <= packet_in;
    reg [32*PE_COUNT-1:0] arg_a, arg_b, arg_c, old_word, result;
    wire [63:0] insn = packet[63:0];
    // In parallel mode the scalar datapath only executes slot 0.
    wire [63:0] slot = PARALLEL_MEM ? insn : packet[lane*64 +: 64];
    wire [5:0] op = insn[63:58];
    wire [5:0] dest = insn[52:47];
    wire [31:0] imm = insn[31:0];
    reg bundle, pair_op, vector_op;
    always @(posedge clock) begin
        bundle <= wide && op != END_OP;
        pair_op <= !wide && op == PAIR;
        vector_op <= !wide && op == VECTOR;
    end
    wire [28:0] half_op = second || lane != 0 ? insn[28:0] : insn[57:29];
    reg [5:0] scalar_fn;
    always @(posedge clock) scalar_fn <= op;
    wire [5:0] fn = !PARALLEL_MEM && bundle ? slot[63:58] : scalar_fn;
    wire [5:0] alu_fn = vector_op ? insn[46:41] : pair_op ? half_op[28:23] : op;
    // Slot zero is stable throughout scalar issue. Serial bundles still
    // decode the active slot on every lane change.
    reg scalar_skip, scalar_load, scalar_a_only, scalar_old, end_packet;
    always @(posedge clock) begin
        scalar_skip <= op == NOP || op == IMM;
        scalar_load <= op == LD || op == LD_NEXT;
        scalar_a_only <= op == OUT || op == IN_PORT || (op == ST && !insn[34]);
        scalar_old <= vector_op || (!bundle && op == ST && insn[34]);
        end_packet <= op == END_OP;
    end
    wire serial_bundle = !PARALLEL_MEM && bundle;
    wire no_operands = serial_bundle ? fn == NOP || fn == IMM : scalar_skip;
    wire load_state = serial_bundle ? fn == LD || fn == LD_NEXT : scalar_load;
    wire read_a_only = serial_bundle ? fn == OUT || fn == IN_PORT || fn == ST : scalar_a_only;
    // MOV, NOT, bit extraction and parity do not consume B. Only the
    // select, mask and bitfield ALU operations consume a third operand.
    reg [5:0] selected_fn;
    always @(posedge clock) selected_fn <= alu_fn;
    wire [5:0] read_fn = serial_bundle ? fn : selected_fn;
    wire consumes_b = read_fn != 0 && read_fn != 4 && read_fn != 22 && read_fn != 33;
    wire consumes_c = read_fn == 19 || read_fn == 20 || read_fn == 22 || read_fn == 23;
    // Scalar and PAIR always wait for READ_A before using these flags.
    reg scalar_b, scalar_c;
    always @(posedge clock) begin
        scalar_b <= consumes_b;
        scalar_c <= consumes_c;
    end
    wire need_b = serial_bundle ? consumes_b : scalar_b;
    wire need_c = serial_bundle ? consumes_c : scalar_c;
    // A vector group advances by the active width, so its unit-stride words fit
    // in one 32-byte line even when the final group contains fewer lanes.
    reg vector_line_read;
    always @(posedge clock)
        vector_line_read <= vector_op && PE_COUNT > 1 && !consumes_c;
    wire [4:0] vector_read_phase = need_c ? READ_C : READ_OLD;
    wire [255:0] shifted_line = resp_rline >> {cursor[2:0], 5'b0};
    wire [32*PE_COUNT-1:0] vector_words = shifted_line[32*PE_COUNT-1:0];
    // DECODE checks all state indices before any memory request.
    wire [8:0] vector_index = PE_COUNT == 1 ? cursor * imm[23:16] : cursor + 9'(lane);
    wire [8:0] index = !PARALLEL_MEM && bundle ? slot[8:0] : vector_op ? vector_index : imm[8:0];
    wire [31:0] count = {16'd0, imm[15:0]};
    wire [31:0] last_word = (count - 1) * imm[23:16];
    // Multi-lane vectors require unit stride, so the bound needs no multiply.
    wire invalid_vector_span = PE_COUNT > 1 ? (imm[23:16] != 1 || count > STATE_DEPTH) :
                               (imm[23:16] == 0 || last_word >= STATE_DEPTH);
    // DECODE guarantees 1..512 words and cursor advances by whole groups.
    wire [9:0] remaining = count[9:0] - {1'b0, cursor};
    wire [3:0] vector_lanes = remaining < 10'(active_pe) ? remaining[3:0] : active_pe;
    reg [3:0] lanes;
    reg more_vector;
    always @(posedge clock) begin
        more_vector <= remaining > 10'(active_pe);
        lanes <= bundle ? active_pe : pair_op && PE_COUNT > 1 ? 4'd2 :
                 vector_op ? vector_lanes : 4'd1;
    end
    wire last_lane = {1'b0, lane} + 4'd1 >= lanes;
    wire [31:0] a = PARALLEL_MEM ? arg_a[31:0] : arg_a[lane*32 +: 32];
    reg [31:0] scalar_store;
    always @(posedge clock)
        scalar_store <= insn[34] && arg_b[31:0] == 0 ? old_word[31:0] : arg_a[31:0];
    wire [31:0] old = old_word[lane*32 +: 32];
    wire [31:0] value = result[lane*32 +: 32];

    // Select a source register before translating its ID to a memory region.
    wire [7:0] bundle_src = phase == READ_A ? slot[45:38] :
                            phase == READ_B ? slot[37:30] : slot[29:22];
    wire [5:0] scalar_src = phase == READ_A ? (pair_op ? half_op[11:6] : insn[46:41]) :
                            phase == READ_B ? (pair_op ? half_op[5:0] : insn[40:35]) :
                                              insn[34:29];
    reg input_op;
    always @(posedge clock) input_op <= op == IN_PORT;
    wire direct_port = phase == READ_A && input_op;
    wire src_is_port = !PARALLEL_MEM && bundle ? bundle_src[7] : direct_port || scalar_src >= 48;
    wire [6:0] src_index = !PARALLEL_MEM && bundle ? (src_is_port ? {1'b0, bundle_src[5:0]} : bundle_src[6:0]) :
                           direct_port ? {1'b0, imm[5:0]} :
                           src_is_port ? {3'b0, scalar_src[3:0]} : {1'b0, scalar_src};
    // VLIW fetch starts at slot zero, then slot four for an 8-PE row.
    wire [SLOT_BITS-1:0] fetch_slot = (SLOT_BITS'(pc) << $clog2(PE_COUNT)) |
                                     (SLOT_BITS'(lane) & SLOT_BITS'(PE_COUNT-1));
    localparam integer FETCH_BITS = 64 * (PE_COUNT < 4 ? PE_COUNT : 4);
    wire [FETCH_BITS-1:0] code_line;
    if (PE_COUNT == 1) assign code_line = resp_rline[fetch_slot[1:0]*64 +: 64];
    else if (PE_COUNT == 2) assign code_line = resp_rline[fetch_slot[1]*128 +: 128];
    else assign code_line = resp_rline;
    reg [14:0] word_offset;

    // Optional strided VLIW execution over two line-aligned SDRAM windows.
    // The compiler continues to emit ordinary input ports and OUT instructions.
    localparam L1 = L1_ROWS != 0;
    localparam integer REPLAY_ROWS = L1 ? L1_ROWS : 128;
    if (L1 && L1_ROWS != 128 && L1_ROWS != 256 && L1_ROWS != 512) begin : invalid_rows
        initial $fatal(1, "Unsupported L1 depth");
    end
    // Host access is through EXTS only. No CPU-side DDR alias or pointer.
    localparam WINDOW = HOST_STREAM && STREAMING && !TILE_DMA;
    reg clear_pending;
    reg [15:0] window_word;
    wire window_access = WINDOW && addr == 188;
    wire [31:0] window_address = BASE + 32'h20000 + {14'b0,window_word,2'b0};
    always @(posedge clock) begin
        if (!reset_n || clear_pending) window_word <= 0;
        else if (ready && wr && addr == 184) window_word <= wdata[15:0];
        else if (ready && window_access) window_word <= window_word + 1'b1;
    end
    reg stream, stream_bank, stream_prev, stream_tail, stream_replayed;
    reg [6:0] stream_options;
    reg [5:0] stream_first_port, stream_carry_port;
    reg [11:0] stream_last, stream_start, stream_count_m1, stream_tile;
    reg [12:0] stream_left;
    reg [2:0] stream_last_word;
    reg [4:0] stream_last_bit, stream_carry_bit;
    reg [PC_BITS-1:0] stream_pc;
    reg [255:0] stream_input_line, stream_output_line;
    reg [7:0] stream_written;
    reg [31:0] stream_skipped;
    wire [31:0] stream_current_base = BASE + (stream_bank ? 32'h40000 : 32'h20000);
    wire [31:0] stream_next_base = BASE + (stream_bank ? 32'h20000 : 32'h40000);
    wire [31:0] stream_input_addr = stream_current_base + {15'b0, stream_tile, 5'b0};
    wire [31:0] stream_output_addr = stream_next_base + {15'b0, stream_tile, 5'b0};
    wire [11:0] prev_tile = stream_tile == 0 ? stream_last : stream_tile - 12'd1;
    wire [31:0] prev_addr = stream_current_base + {15'b0, prev_tile, 5'b0};
    reg [7:0] prev_bit;
    always @(posedge clock)
        prev_bit <= stream_tile == 0 ? {stream_last_word, stream_last_bit} : {3'd7, stream_carry_bit};

    reg [31:0] prev_word;
    reg input_nonzero;
    wire [5:0] opcode [0:PE_COUNT-1];
    wire [PE_COUNT-1:0] arithmetic, state_op;
    wire parallel_bundle = PARALLEL_MEM && bundle;
    wire dma_busy, dma_launch, dma_replay, dma_req, dma_write;
    wire [PC_BITS-1:0] dma_pc;
    wire [31:0] dma_rdata, dma_addr, dma_wdata;
    wire [7:0] dma_error;
    wire dma_mmio = TILE_DMA && addr >= 184;
    wire dma_kernel = TILE_DMA && dma_busy && busy;
    wire dma_bad = dma_kernel && (!wide || (op == END_OP ? imm != 0 : |state_op));
    wire invalid_packet = bad || (pc == PC_BITS'(CODE_DEPTH - 1) && op != END_OP) ||
                       dma_bad || (STREAMING && stream && (!wide || (op == END_OP &&
                       (stream_written != '1 || imm != 0))));
    reg decode_error;
    always @(posedge clock) decode_error <= invalid_packet;
    reg [63:0] dma_outputs;
    if (TILE_DMA) begin : tile_dma
        always @(posedge clock) begin
            if (dma_launch) dma_outputs <= 0;
            else if (dma_kernel) begin
                if (parallel_bundle && phase == BUNDLE_STORE) begin
                    for (integer i = 0; i < PE_COUNT; i++)
                        if (lane_valid[i] && lane_done[i] && opcode[i] == OUT)
                            dma_outputs[packet[i*64+46 +: 6]] <= 1;
                end else if (phase == STORE && fn == OUT && resp_done)
                    dma_outputs[bundle ? slot[51:46] : dest] <= 1;
            end
        end
        ple_tile_dma #(
            .BASE(BASE), .REPLAY(STREAMING && STREAM_FEATURES[0]),
            .REDUCTIONS(TILE_REDUCE)
        ) controller (
            .clock(clock), .reset_n(reset_n && !(ready && wr && addr == 12)),
            .config_write(ready && wr && dma_mmio && addr[1:0] == 0),
            .reg_addr(addr), .wdata(wdata), .rdata(dma_rdata),
            .busy(dma_busy), .error(dma_error),
            .launch(dma_launch), .entry(dma_pc), .replay(dma_replay),
            .kernel_done(dma_kernel && phase == DECODE && (decode_error || op == END_OP)),
            .kernel_error(decode_error), .outputs_written(dma_outputs),
            .request(dma_req), .write(dma_write), .address(dma_addr), .data(dma_wdata),
            .done(resp_done && !busy), .read_data(resp_rdata)
        );
    end else begin : no_tile_dma
        assign dma_busy = 0;
        assign dma_launch = 0;
        assign dma_replay = 0;
        assign dma_req = 0;
        assign dma_write = 0;
        assign dma_pc = 0;
        assign dma_addr = 0;
        assign dma_wdata = 0;
        assign dma_rdata = 0;
        assign dma_error = 0;
    end
    // Each PE owns a 64-bit slice. All slices share the validated PC.
    wire ordinary_l1 = L1 && !stream && !dma_busy;
    wire replay_enabled = ordinary_l1 || (stream && stream_options[0]) || (dma_kernel && dma_replay);
    wire stream_fetch_hit, stream_prefetch;
    if (L1 || (STREAMING && STREAM_FEATURES[0])) begin : instruction_replay
        reg [REPLAY_ROWS-1:0] valid_rows;
        reg replay_dma;
        wire launch_stream = ready && wr && addr == 164;
        wire replay_change = TILE_DMA && ((dma_launch && !replay_dma) ||
                                          (launch_stream && replay_dma));

        reg [64*PE_COUNT-1:0] rows [0:REPLAY_ROWS-1];
        reg [64*PE_COUNT-1:0] cached_packet;
        localparam integer RW = $clog2(REPLAY_ROWS);
        wire [RW-1:0] row = pc[RW-1:0];
        wire [RW-1:0] next_row = row + 1'b1;
        reg invalidate_q, install_q;
        reg [RW-1:0] install_row;
        reg row_hit, next_hit;
        assign stream_fetch_hit = row_hit;
        assign packet_in = stream_replayed ? cached_packet : fetched_packet;
        always @(posedge clock) begin
            row_hit <= replay_enabled && !(L1 && invalidate_q) && pc < PC_BITS'(REPLAY_ROWS) && valid_rows[row];
            next_hit <= !(L1 && invalidate_q) && pc < PC_BITS'(REPLAY_ROWS-1) && valid_rows[next_row];
        end
        // Prefetch the next replay row during writeback, including END.
        reg prefetch_q;
        always @(posedge clock)
            prefetch_q <= (ordinary_l1 || (STREAM_FEATURES[6] && stream_options[6] &&
                          stream && stream_options[0])) && stream_replayed && next_hit &&
                          phase == BUNDLE_STORE;
        assign stream_prefetch = prefetch_q;

        wire cache_row = phase == DECODE && replay_enabled && wide &&
                         !stream_replayed && !decode_error && pc < PC_BITS'(REPLAY_ROWS);
        // Break the host address -> ready -> valid bitmap fanout. EXTS
        // takes multiple cycles between accepted commands. Block a hit
        // during the invalidation cycle as well as clearing the bitmap.
        wire clear_rows = (HOST_STREAM && invalidate_l1) || replay_change ||
                          (ready && wr && (addr == 12 || addr == 44 || addr == 136));
        always @(posedge clock) begin
            invalidate_q <= reset_n && clear_rows;
            install_q <= reset_n && cache_row && !clear_rows;
            install_row <= row;
            if (!reset_n || (L1 ? invalidate_q : clear_rows))
                valid_rows <= '0;
            else if (L1 ? install_q : cache_row)
                valid_rows[L1 ? install_row : row] <= 1;
            if (!reset_n || launch_stream) replay_dma <= 0;
            else if (dma_launch) replay_dma <= 1;
            if (cache_row) rows[row] <= fetched_packet;
            if (phase == BUNDLE_STORE || phase == STREAM_REPLAY)
                cached_packet <= rows[phase == BUNDLE_STORE ? next_row : row];
        end
    end else begin : no_replay
        assign stream_fetch_hit = 0;
        assign stream_prefetch = 0;
        assign packet_in = fetched_packet;
    end
    // After one checked tile, run groups of eight. Leave at least one
    // ordinary tile at the end to publish all architectural TEMP values.
    localparam GROUPS = STREAM_GROUP && STREAMING && PE_COUNT == 8;
    wire group_eligible, group_done, group_tail, group_request, group_store;
    // The remaining count is stable throughout a tile. Register the
    // exit and replay decisions early, away from the high-fanout FSM.
    reg stream_final, batch_next, batch_last;
    always @(posedge clock) begin
        stream_final <= stream_left == 1;
        batch_next <= group_eligible && stream_left >= 10;
        batch_last <= stream_left < 17;
    end
    // Set and clear on the same edges as STREAM_BATCH entry and exit.
    // This lets synthesis replicate one FF near the eight ALU input muxes.
    reg batch_active;
    wire group_run = GROUPS && batch_active;
    wire group_fire, group_arith, group_commit;
    wire [5:0] group_op;
    wire [31:0] group_addr;
    wire [255:0] group_line, group_a, group_b, group_c;
    wire [32*PE_COUNT-1:0] raw_results;
    if (GROUPS) begin : grouped
        ple_stream_group #(.BASE(BASE), .FAST(L1)) unit (
            .clock, .reset_n, .begin_stream(phase == STREAM_PREV),
            .candidate(active_pe == 8 && stream_options[0] && stream_options[3] &&
                       !stream_options[1] && stream_left >= 10),
            .decode(phase == DECODE && stream && !decode_error),
            .end_row(end_packet), .packet, .pc, .run(group_run), .prev(stream_prev),
            .input_addr(stream_input_addr), .output_addr(stream_output_addr),
            .first_port(stream_first_port), .carry_port(stream_carry_port),
            .carry_bit(stream_carry_bit), .eligible(group_eligible), .done(group_done),
            .tail(group_tail), .request(group_request), .store(group_store),
            .address(group_addr), .line(group_line), .response(resp_done),
            .read_line(resp_rline), .read_word(resp_rdata),
            .fire(group_fire), .arithmetic(group_arith), .commit(group_commit),
            .op(group_op), .a(group_a), .b(group_b), .c(group_c), .alu(raw_results)
        );
    end else begin : single_tile
        assign {group_eligible,group_done,group_tail,group_request,group_store,
                group_fire,group_arith,group_commit} = '0;
        assign {group_op,group_addr,group_line,group_a,group_b,group_c} = '0;
    end

    // Capture an entire scalar request before exposing it to the cache.
    // Consecutive fetches/stores can stay in the same phase on completion.
    reg issue, issue_write;
    reg [31:0] issue_data;
    reg [31:0] offset_q, info_q;
    reg req_q, write_q, line_q, word_q;
    reg [31:0] addr_q;
    reg line_write_q, line_read_q;
    wire request_line = (group_run && !group_store) || phase == FETCH_CODE ||
                         (STREAMING && (phase == STREAM_INPUT || phase == STREAM_PREV ||
                                        phase == STREAM_ZERO_CHECK)) ||
                         (vector_line_read && (phase == READ_OLD || phase == READ_SEED));
    wire direct_address = (window_access && phase == HOST) || group_run || dma_req || (STREAMING && (phase == STREAM_PREV ||
                          phase == STREAM_INPUT || phase == STREAM_WRITE || phase == STREAM_ZERO_CHECK));
    wire [31:0] external_address = (window_access && phase == HOST) ? window_address : group_run ? group_addr : dma_req ? dma_addr : phase == STREAM_PREV ? prev_addr :
                                  phase == STREAM_INPUT ? stream_input_addr : stream_output_addr;
    always @(posedge clock) begin
        if (!reset_n || mem_done || resp_done) begin
            req_q <= 0;
            mem_valid <= 0;
        end else begin
            req_q <= issue;
            mem_valid <= req_q;
        end
        write_q <= issue_write;
        line_q <= (group_run && group_store) || (STREAMING && phase == STREAM_WRITE);
        word_q <= request_line;
        offset_q <= direct_address ? external_address : {15'b0, word_offset, 2'b00};
        info_q <= issue_data;
        addr_q <= direct_address ? 0 : BASE;
        mem_addr <= addr_q + offset_q;
        mem_write <= write_q;
        mem_wdata <= info_q;
        line_write_q <= line_q;
        line_read_q <= word_q;
    end
    assign mem_line_read = line_read_q;
    assign mem_line_write = line_write_q;
    assign mem_line_allocate = STREAMING && stream_options[4];
    assign mem_wline = group_run ? group_line : STREAMING ? stream_output_line : '0;

    // 全スロットを検査してから最初の書き込みを許可する。
    wire [31:0] calculated [0:PE_COUNT-1];

    reg [PE_COUNT-1:0] take_a, take_b, take_c, take_state;
    reg [32*PE_COUNT-1:0] incoming;
    wire [PE_COUNT-1:0] bundle_uses_b, bundle_uses_c, stream_local;
    wire bundle_memory = PARALLEL_MEM && phase >= BUNDLE_A && phase <= BUNDLE_STORE;
    // Decode each bundle phase before source selection and address generation.
    // Drop requests on the completion edge before starting the next phase.
    reg first_stage, second_stage;
    reg select_a, select_b, select_c, select_state, select_store;
    reg lanes_primed, bundle_memory_done;
    always @(posedge clock) begin
        select_a <= phase == BUNDLE_A;
        select_b <= phase == BUNDLE_B;
        select_c <= phase == BUNDLE_C;
        select_state <= phase == BUNDLE_STATE;
        select_store <= phase == BUNDLE_STORE;
        if (!reset_n || bundle_memory_done) begin
            first_stage <= 0;
            second_stage <= 0;
            lanes_primed <= 0;
            bundle_memory_done <= 0;
        end else begin
            first_stage <= bundle_memory;
            second_stage <= first_stage;
            lanes_primed <= second_stage;
            bundle_memory_done <= lanes_primed && (lane_valid & ~lane_done) == 0;
        end
    end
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
            wire [7:0] source = select_a ? u[45:38] : select_b ? u[37:30] : u[29:22];
            wire [14:0] source_word = source[7] ? PORT | 15'(source[5:0]) : TEMP | 15'(source[6:0]);
            wire [5:0] stream_index = source[5:0] - stream_first_port;
            wire line_port = STREAMING && stream && source[7] && stream_index < 8;
            wire carry_port = STREAMING && stream && source[7] && source[5:0] == stream_carry_port;
            wire operand = select_a || select_b || select_c;
            assign bundle_uses_b[g] = uses_b;
            assign bundle_uses_c[g] = uses_c;
            // Per-lane single-entry write-through TEMP L1. Only the immediately
            // preceding validated bundle can supply a value. Duplicate destinations
            // are illegal, and every commit or scalar transition kills older copies.
            reg forward_valid, forward_q;
            reg [6:0] forward_tag;
            wire forward = L1 && forward_valid && !source[7] && source[6:0] == forward_tag;
            always @(posedge clock) begin
                if (!reset_n || phase == IDLE || phase == DECODE && !parallel_bundle)
                    forward_valid <= 0;
                else if (phase == EXEC) begin
                    forward_valid <= parallel_bundle && arithmetic[g];
                    forward_tag <= u[52:46];
                end
                forward_q <= forward;
            end
            reg local_q, local_qq, carry_q, line_q, request_q, request_qq;
            reg [2:0] source_q;
            reg [14:0] word_q;
            reg [31:0] lane_address_q, lane_data_q, local_data_q;
            assign stream_local[g] = lanes_primed && local_qq;
            reg request;
            reg [14:0] address_word;
            reg [31:0] data;

            always @* begin
                request = 0;
                address_word = source_word;
                data = result[32*g +: 32];
                case (1'b1)
                    select_a: request = uses_a;
                    select_b: request = uses_b;
                    select_c: request = uses_c;
                    select_state: begin
                        request = state_load;
                        address_word = (operation == LD_NEXT ? next_base : current_base) | 15'(u[8:0]);
                    end
                    select_store: begin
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

            // Separate source selection from absolute addressing and the
            // local line mux. The request remains stable until lane_done.
            always @(posedge clock) begin
                local_q <= operand && request && (forward || (stream_options[3] && (line_port || carry_port)));
                line_q <= operand && line_port;
                carry_q <= carry_port;
                source_q <= stream_index[2:0];
                word_q <= address_word;
                request_q <= request && !(STREAMING && stream && select_store && operation == OUT);
                lane_data_q <= data;
                local_qq <= local_q;
                request_qq <= request_q && !local_q;
                local_data_q <= L1 && forward_q ? result[32*g +: 32] : carry_q ? {31'b0,stream_prev} : stream_input_line[32*source_q +: 32];
                lane_address_q <= line_q ? {stream_input_addr[31:5], source_q, 2'b00} :
                                          BASE + {15'b0, word_q, 2'b00};
            end
            assign lane_valid[g] = lanes_primed && request_qq && !completed_lanes[g];
            wire take = lane_valid[g] && lane_done[g];
            always @(posedge clock) begin
                take_a[g] <= select_a && (take || stream_local[g]);
                take_b[g] <= select_b && (take || stream_local[g]);
                take_c[g] <= select_c && (take || stream_local[g]);
                take_state[g] <= select_state && take;
                incoming[32*g +: 32] <= stream_local[g] ? local_data_q : lane_rdata[32*g +: 32];
            end
            assign lane_addr[32*g +: 32] = lane_address_q;
            assign lane_wdata[32*g +: 32] = lane_data_q;
        end else begin : disabled
            assign lane_valid[g] = 0;
            assign lane_addr[32*g +: 32] = 0;
            assign lane_wdata[32*g +: 32] = 0;
            assign bundle_uses_b[g] = 0;
            assign bundle_uses_c[g] = 0;
            assign stream_local[g] = 0;
        end
    end
    reg [PE_COUNT-1:0] errors, errors_q;
    always @(posedge clock) errors_q <= errors;
    reg malformed;
    always @(posedge clock) malformed <= |errors_q;
    always @* begin
        errors = '0;
        for (integer i = 0; i < PE_COUNT; i++) begin
            if (i >= 32'(active_pe) && opcode[i] != NOP) errors[i] = 1;
            if (opcode[i] > OUT && opcode[i] != MUL16 && opcode[i] != LD_NEXT &&
                opcode[i] != NOP) errors[i] = 1;
            if (state_op[i] && packet[i*64 +: 32] >= STATE_DEPTH) errors[i] = 1;
            if (opcode[i] == OUT && packet[i*64+52]) errors[i] = 1;
            if (STREAMING && stream && (state_op[i] ||
                (opcode[i] == OUT && packet[i*64+49 +: 3] != 0))) errors[i] = 1;
            for (integer j = 0; j < i; j++) begin
                if (packet[i*64 +: 9] == packet[j*64 +: 9] &&
                    ((opcode[i] == ST && (opcode[j] == ST || opcode[j] == LD_NEXT)) ||
                     (opcode[j] == ST && opcode[i] == LD_NEXT))) errors[i] = 1;
                if (opcode[i] != NOP && opcode[j] != NOP && opcode[i] != ST &&
                    opcode[j] != ST && (opcode[i] == OUT) == (opcode[j] == OUT) &&
                    packet[i*64+46 +: 7] == packet[j*64+46 +: 7]) errors[i] = 1;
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
            if (!group_run) exec_op <= alu_op;
            else if (group_fire) exec_op <= group_op;
            exec_vector <= vector_op;
            exec_mask <= vector_op ? (imm[24] && remaining == 10'(g + 1) ?
                                      32'hffff : 32'hffff_ffff) :
                                     (32'hffff_ffff >> (5'd31 - width_m1));
        end
        reg [31:0] in_a, in_b, in_c;
        always @(posedge clock) begin
            if (!group_run) begin
                in_a <= exec_vector ? old_word[g*32 +: 32] : arg_a[g*32 +: 32];
                in_b <= exec_vector ? feed : arg_b[g*32 +: 32];
                in_c <= arg_c[g*32 +: 32];
            end else if (group_fire) begin
                in_a <= group_a[g*32 +: 32];
                in_b <= group_b[g*32 +: 32];
                in_c <= group_c[g*32 +: 32];
            end
        end
        wire [31:0] y;
        ple_pe #(.PIPELINE_SHIFT(1), .SHORT_ISSUE(GROUPS && L1)) alu (
            .clock (clock),
            .latch_shift (phase == SHIFT_ALIGN || group_run),
            .op (exec_op),
            .a  (in_a),
            .b  (in_b),
            .c  (in_c),
            .y  (y)
        );
        reg [31:0] alu_result;
        always @(posedge clock) alu_result <= y;
        assign raw_results[32*g +: 32] = alu_result;
        wire [31:0] v = exec_vector && use_seed ? arg_a[g*32 +: 32] : alu_result;
        assign calculated[g] = v & exec_mask;
        assign opcode[g] = u[63:58];
        assign arithmetic[g] = opcode[g] < IMM || opcode[g] == MUL16;
        assign state_op[g] = opcode[g] == ST || opcode[g] == LD || opcode[g] == LD_NEXT;

    end

    // Validation rejects duplicate output indices. Decode the destination
    // before the ALU stages so each output uses one balanced OR tree.
    reg [PE_COUNT-1:0] stream_dest [0:7];
    reg [31:0] stream_data [0:7];
    for (genvar d = 0; d < 8; d++) begin : stream_port
        reg [31:0] merged;
        always @* begin
            merged = 0;
            for (integer i = 0; i < PE_COUNT; i++)
                merged = merged | ({32{stream_dest[d][i]}} & arg_a[32*i +: 32]);
        end
        always @(posedge clock) begin
            for (integer i = 0; i < PE_COUNT; i++)
                stream_dest[d][i] <= opcode[i] == OUT && packet[64*i+46 +: 3] == 3'(d);
            stream_data[d] <= merged;
        end
    end

    reg any_b, any_c;
    always @(posedge clock) begin
        any_b <= |bundle_uses_b;
        any_c <= |bundle_uses_c;
    end
    reg [5:0] bundle_next;
    always @(posedge clock) begin
        if (((STREAMING && stream && stream_options[2]) || dma_kernel || (ordinary_l1 && !(|state_op))) && phase != BUNDLE_STORE) begin
            if (phase == BUNDLE_A && any_b) bundle_next <= BUNDLE_B;
            else if (phase != BUNDLE_C && any_c) bundle_next <= BUNDLE_C;
            else bundle_next <= ALU_INPUT;
        end else case (phase)
            BUNDLE_A: bundle_next <= BUNDLE_B;
            BUNDLE_B: bundle_next <= BUNDLE_C;
            BUNDLE_C: bundle_next <= BUNDLE_STATE;
            BUNDLE_STATE: bundle_next <= ALU_INPUT;
            default: bundle_next <= RETIRE;
        endcase
    end
    reg [3:0] arith_count, state_count;
    always @(posedge clock) begin
        arith_count <= 4'($countones(arithmetic));
        state_count <= 4'($countones(state_op));
    end

    // Instruction row accesses include consumed prefetches, never speculative reads.
    reg [31:0] l1_hits, l1_misses, alu_clocks;
    always @(posedge clock) begin
        if (!reset_n || clear_pending) begin
            l1_hits <= 0;
            l1_misses <= 0;
            alu_clocks <= 0;
        end else begin
            if (phase == PACKET_LOAD && stream_replayed) l1_hits <= l1_hits + 1;
            if (phase == PACKET_LOAD && !stream_replayed) l1_misses <= l1_misses + 1;
            if ((phase == EXEC && |arithmetic) || (group_run && group_arith))
                alu_clocks <= alu_clocks + 1;
        end
    end

    // MMIO。処理中はカウンタ参照と次の起動要求だけを受け付ける。
    wire state_in_range = state_addr < 10'(STATE_DEPTH);
    // Only the PLE-private state data behind the auto-incrementing port
    // is buffered. Every register access still completes individually.
    // Any cursor write, data write, launch or maintenance kills the line.
    reg [255:0] window_line;
    reg window_valid;
    wire reuse_line = WINDOW_BUFFER && L1 && window_access && !wr &&
                      window_valid && window_word[2:0] != 0;
    always @(posedge clock) begin
        if (!reset_n || clear_pending || (HOST_STREAM && invalidate_l1) ||
            busy || dma_busy || (ready && wr))
            window_valid <= 0;
        else if (phase == HOST && resp_done && window_access && !wr) begin
            window_line <= resp_rline;
            window_valid <= 1;
        end
    end
    wire host_memory = window_access || (wr ? (addr == 28 && input_addr < 64) ||
                       ((addr == 52 || addr == 80) && state_in_range) ||
                       (addr == 44 && code_addr[0] && upload_pc < CODE_DEPTH) :
                       addr == 36 || (addr == 52 && state_in_range));
    // The stream completion read is a fence. A polling caller may still use 16.
    wire immediate = (!wr && !host_memory && addr != 52 && !(STREAMING && addr == 180) &&
                      !(dma_mmio && addr == 252)) ||
                     (wr && addr == 20 && !queued && !dma_busy);
    assign quiescent = !clear_pending && !valid && ((phase == IDLE && !queued && !dma_busy) ||
                                 (phase == CLEAR_OUT && !initialized));
    reg stream_legal, config_dirty;
    always @(posedge clock) begin
        config_dirty <= reset_n && ready && wr && (addr == 152 || addr == 156 || addr == 160);
        stream_legal <= ({1'b0, stream_start} + {1'b0, stream_count_m1} <= {1'b0, stream_last}) &&
                        stream_first_port <= 56 && (stream_carry_port < stream_first_port ||
                        stream_carry_port - stream_first_port >= 8);
    end
    always @(posedge clock) clear_pending <= reset_n && ready && wr && addr == 12;
    assign ready = valid && !clear_pending && !(STREAMING && config_dirty && addr == 164) && (phase == HOST_DONE ||
                   (phase == IDLE && !queued && !dma_busy && !host_memory) ||
                   (phase != CLEAR_OUT && (busy || queued || dma_busy) && immediate));

    always @* begin
        case (addr)
            0:   rdata = 32'h504c4531;
            4, 92, 132, 140: rdata = 1;
            8:   rdata = PE_COUNT;
            16:  rdata = {30'd0, error != 0 || dma_error != 0, busy || queued || dma_busy};
            36:  rdata = host_data;
            52:  rdata = state_in_range ? host_data : 0;
            56:  rdata = ticks;
            60:  rdata = cycles;
            64:  rdata = active;
            72:  rdata = dma_error != 0 ? {24'd0, dma_error} : error;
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
            144: rdata = STREAMING ? 32'h53545231 : 0;
            168: rdata = STREAMING ? {31'b0, stream_bank} : 0;
            172: rdata = STREAMING ? stream_skipped : 0;
            176: rdata = STREAMING ? BASE : 0;
            184: rdata = WINDOW ? 32'h534e4e31 : (dma_mmio ? dma_rdata : 0);
            188: rdata = WINDOW ? host_data : (dma_mmio ? dma_rdata : 0);
            192: rdata = HOST_STREAM && !TILE_DMA ? l1_hits : (dma_mmio ? dma_rdata : 0);
            196: rdata = HOST_STREAM && !TILE_DMA ? l1_misses : (dma_mmio ? dma_rdata : 0);
            200: rdata = HOST_STREAM && !TILE_DMA ? alu_clocks : (dma_mmio ? dma_rdata : 0);
            180: rdata = STREAMING ? {30'd0, error != 0, busy || queued} : 0;
            default: rdata = dma_mmio ? dma_rdata : 0;
        endcase
    end

    // MMIO要求はキャッシュ側で応答まで保持される。
    always @* begin
        issue = 1;
        issue_write = 0;
        word_offset = 0;
        issue_data = wdata;
        case (phase)
            CLEAR_OUT: begin
                // ブート中は自発的にキャッシュを起動しない。
                issue = initialized || valid;
                word_offset = OUTS;
                issue_write = 1;
                issue_data = 0;
            end
            HOST: begin
                issue_write = wr;
                case (addr)
                    28: word_offset = PORT | 15'(input_addr[5:0]);
                    36: word_offset = OUTS | 15'(output_addr[5:0]);
                    80: word_offset = SEED | 15'(state_addr[8:0]);
                    default: word_offset = current_base | 15'(state_addr[8:0]);
                endcase
            end
            HOST_SEED: begin
                issue_write = 1;
                word_offset = SEED | 15'(state_addr[8:0]);
            end
            PUT_LO, PUT_HI: begin
                issue_write = 1;
                word_offset = {1'b0, upload_slot[SLOT_BITS-1:0], phase == PUT_HI};
                if (phase == PUT_LO) issue_data = code_low;
            end
            PUT_TAG: begin
                issue_write = 1;
                word_offset = TAGS | 15'(upload_pc[PC_BITS-1:0]);
                issue_data = {31'd0, upload_wide};
            end
            FETCH_TAG: word_offset = TAGS | 15'(pc);
            FETCH_CODE: word_offset = {1'b0, fetch_slot, 1'b0};
            STREAM_PREV, STREAM_INPUT, STREAM_ZERO_CHECK: issue = STREAMING;
            STREAM_BATCH: begin
                issue = group_request;
                issue_write = group_store;
            end
            STREAM_CARRY: begin
                issue = 0;
                if (STREAMING) begin
                    issue = 1;
                    word_offset = PORT | 15'(stream_carry_port);
                    issue_write = 1;
                    issue_data = {31'b0, stream_prev};
                end
            end
            STREAM_WRITE: begin
                issue = STREAMING;
                issue_write = 1;
            end
            VECTOR_INIT: word_offset = PORT;
            VECTOR_MODE: word_offset = PORT | 15'd1;
            READ_A, READ_B, READ_C: begin
                issue = phase != READ_A || (!no_operands && !load_state);
                word_offset = (src_is_port ? PORT : TEMP) | 15'(src_index);
            end
            READ_OLD: word_offset = (fn == LD_NEXT ? next_base : current_base) | 15'(index);
            READ_SEED: word_offset = SEED | 15'(index);
            STORE: begin
                issue = fn != NOP;
                issue_write = 1;
                word_offset = !PARALLEL_MEM && bundle ? TEMP | 15'(slot[52:46]) :
                           pair_op ? TEMP | 15'(half_op[17:12]) : TEMP | 15'(dest);
                issue_data = value;
                case (fn)
                    ST, VECTOR: begin
                        word_offset = next_base | 15'(index);
                        if (fn == ST) issue_data = bundle ? a : scalar_store;
                    end
                    OUT: begin
                        word_offset = OUTS | 15'(bundle ? slot[51:46] : dest);
                        issue_data = a;
                    end
                    IMM: issue_data = slot[31:0];
                    LD, LD_NEXT: issue_data = old;
                    IN_PORT: issue_data = a;
                    default: begin end
                endcase
            end
            CHECKSUM: begin
                issue_write = 1;
                word_offset = OUTS;
                issue_data = {16'd0, reduction[31:16] ^ reduction[15:0]};
            end
            IDLE: begin
                issue = dma_req;
                issue_write = dma_write;
                issue_data = dma_wdata;
            end
            default: issue = 0;
        endcase
    end

    // 読み出し完了後に次のPEへ進む。同じパケットの全入力が揃うまで書き込まない。
    wire need_old = scalar_old;
    wire finish_read = (phase == READ_A && no_operands) ||
        (resp_done && ((phase == READ_A && (read_a_only || (!need_b && !need_c && !need_old))) ||
                     (phase == READ_B && !need_c && !need_old) || (phase == READ_C && !need_old) ||
                     (phase == READ_OLD && !(vector_op && use_seed)) || phase == READ_SEED));

    always @(posedge clock) begin
        if (!reset_n || clear_pending) begin
            phase         <= CLEAR_OUT;
            batch_active  <= 0;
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
            stream <= 0;
            stream_bank <= 0;
            stream_options <= 0;
            stream_replayed <= 0;
            stream_skipped <= 0;
            stream_first_port <= 0;
            stream_carry_port <= 0;
            stream_last <= 0;
            stream_start <= 0;
            stream_count_m1 <= 0;
            stream_last_word <= 0;
            stream_last_bit <= 0;
            stream_carry_bit <= 0;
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
                    184, 188: if (!WINDOW && !dma_mmio) error <= 5;
                    148: if (STREAMING) stream_options <= wdata[6:0] & STREAM_FEATURES; else error <= 5;
                    152: if (STREAMING) begin
                        {stream_carry_bit, stream_last_bit, stream_last_word, stream_last} <= wdata[24:0];
                    end else error <= 5;
                    156: if (STREAMING) begin
                        {stream_carry_port, stream_first_port} <= wdata[11:0];
                    end else error <= 5;
                    160: if (STREAMING) begin
                        {stream_count_m1, stream_start} <= wdata[23:0];
                    end else error <= 5;
                    164: if (STREAMING && wdata < CODE_DEPTH && stream_legal) begin
                        stream <= 1;
                        stream_pc <= wdata[PC_BITS-1:0];
                        stream_tile <= stream_start;
                        stream_left <= {1'b0, stream_count_m1} + 13'd1;
                        busy <= 1;
                        phase <= STREAM_PREV;
                    end else error <= 7;
                    168: if (STREAMING) stream_bank <= wdata[0]; else error <= 5;
                    default: if (!dma_mmio || addr[1:0] != 0) error <= 5;
                endcase
            end
            if (ready && !wr && addr == 52 && !state_in_range) error <= 4;
            if (busy || dma_busy) begin
                cycles <= cycles + 1;
                if ((mem_valid && !mem_done) || (bundle_memory && !bundle_memory_done))
                    stalls <= stalls + 1;
                if (phase == FETCH_TAG || phase == FETCH_CODE ||
                    (STREAMING && (phase == REPLAY_LOOKUP || phase == STREAM_REPLAY)))
                    fetch_cycles <= fetch_cycles + 1;
            end
            case (phase)
                CLEAR_OUT: if (resp_done) begin
                    initialized <= 1;
                    phase <= IDLE;
                end
                IDLE: begin
                    if (dma_launch) begin
                        pc <= dma_pc;
                        busy <= 1;
                        phase <= STREAMING && dma_replay ? REPLAY_LOOKUP : FETCH_TAG;
                    end else if (queued) begin
                        pc <= queued_pc;
                        queued <= 0;
                        busy <= 1;
                        phase <= L1 ? REPLAY_LOOKUP : FETCH_TAG;
                    end else if (!dma_busy && valid && host_memory) begin
                        if (reuse_line) begin
                            host_data <= window_line[32*window_word[2:0] +: 32];
                            phase <= HOST_DONE;
                        end else phase <= addr == 44 ? PUT_LO : HOST;
                    end
                end
                HOST: if (resp_done) begin
                    host_data <= resp_rdata;
                    phase <= wr && addr == 52 ? HOST_SEED : HOST_DONE;
                end
                HOST_SEED: if (resp_done) phase <= HOST_DONE;
                HOST_DONE: if (ready) phase <= IDLE;
                PUT_LO: if (resp_done) phase <= PUT_HI;
                PUT_HI: if (resp_done) phase <= PUT_TAG;
                PUT_TAG: if (resp_done) phase <= HOST_DONE;
                STREAM_PREV: if (STREAMING && resp_done) begin
                    prev_word <= resp_rline[32*prev_bit[7:5] +: 32];
                    phase <= STREAM_INDEX;
                end
                STREAM_INDEX: begin
                    stream_prev <= prev_word[prev_bit[4:0]];
                    phase <= STREAM_INPUT;
                end
                STREAM_INPUT: if (STREAMING && resp_done) begin
                    stream_input_line <= resp_rline;
                    stream_tail <= resp_rline[{3'd7, stream_carry_bit}];
                    stream_written <= 0;
                    pc <= stream_pc;
                    input_nonzero <= |resp_rline;
                    phase <= STREAM_DATA;
                end
                STREAM_DATA: begin
                    if (stream_options[1] && !stream_prev && !input_nonzero) begin
                        stream_output_line <= 0;
                        stream_skipped <= stream_skipped + 1;
                        phase <= stream_options[5] ? STREAM_ZERO_CHECK : STREAM_WRITE;
                    end else phase <= stream_options[3] ? REPLAY_LOOKUP : STREAM_CARRY;
                end
                STREAM_CARRY: if (STREAMING && resp_done) phase <= REPLAY_LOOKUP;
                REPLAY_LOOKUP: phase <= STREAM_REPLAY;
                STREAM_REPLAY: if (STREAMING || L1) begin
                    stream_replayed <= stream_fetch_hit;
                    if (stream_fetch_hit) begin
                        lane <= 0;
                        second <= 0;
                        wide <= 1;
                        phase <= PACKET_LOAD;
                    end else phase <= FETCH_TAG;
                end
                STREAM_ZERO_CHECK: if (STREAMING && resp_done) begin
                    input_nonzero <= |resp_rline;
                    phase <= CHECK_ZERO;
                end
                CHECK_ZERO, STREAM_WRITE: if (STREAMING && (phase == CHECK_ZERO || resp_done)) begin
                    if (phase == CHECK_ZERO && input_nonzero) phase <= STREAM_WRITE;
                    else if (stream_final) begin
                        stream <= 0;
                        busy <= 0;
                        phase <= IDLE;
                    end else begin
                        stream_tile <= stream_tile + 12'd1;
                        stream_left <= stream_left - 13'd1;
                        stream_prev <= stream_tail;
                        phase <= GROUPS && batch_next ? STREAM_BATCH : STREAM_INPUT;
                        batch_active <= GROUPS && batch_next;
                    end
                end
                STREAM_BATCH: if (GROUPS) begin
                    if (group_arith) active <= active + 8;
                    // One committed bundle per tile, including the checked END.
                    if (group_commit || group_done) begin
                        issued <= issued + 8;
                        retired <= retired + 8;
                        exec_cycles <= exec_cycles + 8;
                    end
                    if (group_done) begin
                        flushes <= flushes + 8;
                        stream_tile <= stream_tile + 12'd8;
                        stream_left <= stream_left - 13'd8;
                        stream_prev <= group_tail;
                        if (batch_last) begin
                            phase <= STREAM_INPUT;
                            batch_active <= 0;
                        end
                    end
                end
                FETCH_TAG: if (resp_done) begin
                    stream_replayed <= 0;
                    wide <= resp_rdata[0];
                    lane <= 0;
                    second <= 0;
                    phase <= FETCH_CODE;
                end
                FETCH_CODE: if (resp_done) begin
                    if (PE_COUNT > 4 && lane != 0) fetched_packet[64*PE_COUNT-FETCH_BITS +: FETCH_BITS] <= code_line;
                    else fetched_packet[0 +: FETCH_BITS] <= code_line;
                    // Scalar and END instructions need only the first line.
                    if (PE_COUNT > 4 && wide && lane == 0 && code_line[63:58] != END_OP) begin
                        lane <= 4;
                    end else begin
                        lane <= 0;
                        phase <= PACKET_LOAD;
                    end
                end
                PACKET_LOAD: phase <= CLASSIFY;
                CLASSIFY: phase <= CHECK_SLOTS;
                CHECK_SLOTS: phase <= VALIDATE;
                VALIDATE: phase <= DECODE;
                DECODE: begin
                    issued <= issued + 1;
                    if (decode_error) begin
                        busy <= 0;
                        stream <= 0;
                        stream_replayed <= 0;
                        error <= 6;
                        flushes <= flushes + 1;
                        phase <= IDLE;
                    end else if (end_packet) begin
                        if (|imm[1:0]) bank <= !bank;
                        if (imm[0]) ticks <= ticks + 1;
                        exec_cycles <= exec_cycles + 1;
                        retired <= retired + 1;
                        flushes <= flushes + 1;
                        if (STREAMING && stream) phase <= STREAM_WRITE;
                        else begin
                            busy <= 0;
                            phase <= IDLE;
                        end
                    end else if (vector_op) begin
                        cursor <= 0;
                        reduction <= 0;
                        phase <= VECTOR_INIT;
                    end else phase <= parallel_bundle ? BUNDLE_A : READ_A;
                end
                BUNDLE_A, BUNDLE_B, BUNDLE_C, BUNDLE_STATE, BUNDLE_STORE: begin
                    for (integer g = 0; g < PE_COUNT; g++) begin
                        if (take_a[g]) arg_a[32*g +: 32] <= incoming[32*g +: 32];
                        if (take_b[g]) arg_b[32*g +: 32] <= incoming[32*g +: 32];
                        if (take_c[g]) arg_c[32*g +: 32] <= incoming[32*g +: 32];
                        if (take_state[g]) old_word[32*g +: 32] <= incoming[32*g +: 32];
                    end
                    if (STREAMING && stream && phase == BUNDLE_STORE)
                        for (integer d = 0; d < 8; d++)
                            if (|stream_dest[d]) begin
                                stream_output_line[32*d +: 32] <= stream_data[d];
                                stream_written[d] <= 1;
                            end
                    completed_lanes <= bundle_memory_done ? '0 : completed_lanes | (lane_valid & lane_done);
                    if (bundle_memory_done) begin
                        if (stream_prefetch) begin
                            retired <= retired + 1;
                            pc <= pc + 1;
                            // Validate the captured row before issuing it.
                            phase <= PACKET_LOAD;
                        end else phase <= bundle_next;
                    end
                end
                VECTOR_INIT: if (resp_done) begin
                    previous <= resp_rdata << 16;
                    phase <= VECTOR_MODE;
                end
                VECTOR_MODE: if (resp_done) begin
                    use_seed <= resp_rdata[0];
                    phase <= vector_read_phase;
                end
                READ_A: begin
                    if (load_state) phase <= READ_OLD;
                    else if (resp_done && !no_operands) begin
                        arg_a[lane*32 +: 32] <= resp_rdata;
                        phase <= need_b ? READ_B : READ_C;
                    end
                end
                READ_B: if (resp_done) begin
                    arg_b[lane*32 +: 32] <= resp_rdata;
                    phase <= need_c ? READ_C : READ_OLD;
                end
                READ_C: if (resp_done) begin
                    arg_c[lane*32 +: 32] <= resp_rdata;
                    if (need_old) phase <= READ_OLD;
                end
                READ_OLD: if (resp_done) begin
                    if (vector_line_read) old_word <= vector_words;
                    else old_word[lane*32 +: 32] <= resp_rdata;
                    if (vector_op && use_seed) phase <= READ_SEED;
                end
                // VECTOR skips READ_A, so its seed can reuse the A register.
                READ_SEED: if (resp_done) begin
                    if (vector_line_read) arg_a <= vector_words;
                    else arg_a[lane*32 +: 32] <= resp_rdata;
                end
                ALU_INPUT:   phase <= SHIFT_ALIGN;
                SHIFT_ALIGN: phase <= ALU_RUN;
                ALU_RUN:     phase <= ALU_SELECT;
                ALU_SELECT:  phase <= EXEC;
                EXEC: begin
                    for (integer j = 0; j < PE_COUNT; j++)
                        result[j*32 +: 32] <= calculated[j];
                    exec_cycles <= exec_cycles + 1;
                    if (bundle) begin
                        active <= active + 32'(arith_count);
                        accesses <= accesses + 32'(state_count);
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
                STORE: if (fn == NOP || resp_done) begin
                    if (vector_op) reduction <= reduction ^ value;
                    if (!last_lane) lane <= lane + 1;
                    else begin
                        lane <= 0;
                        if (pair_op && PE_COUNT == 1 && !second) begin
                            second <= 1;
                            phase <= READ_A;
                        end else if (vector_op && more_vector) begin
                            cursor <= cursor + 9'(active_pe);
                            previous <= old;
                            phase <= vector_read_phase;
                        end else phase <= vector_op ? CHECKSUM : RETIRE;
                    end
                end
                CHECKSUM: if (resp_done) phase <= RETIRE;
                RETIRE: begin
                    retired <= retired + 1;
                    pc <= pc + 1;
                    phase <= ordinary_l1 || (STREAMING && (stream || (dma_kernel && dma_replay))) ?
                             REPLAY_LOOKUP : FETCH_TAG;
                end
                default: phase <= IDLE;
            endcase
            if (finish_read) begin
                if (last_lane || vector_line_read) begin
                    lane <= 0;
                    phase <= ALU_INPUT;
                end else begin
                    lane <= lane + 1;
                    phase <= vector_op ? vector_read_phase : READ_A;
                end
            end
        end
    end
endmodule

// Word DMA for stateless VLIW tiles. The existing PORT/OUTS regions stage
// operands, so kernels use the same ordinary input and output instructions.
module ple_tile_dma #(
    parameter [31:0] BASE = 32'h0012_0000,
    parameter REPLAY = 1'b0,
    parameter REDUCTIONS = 1'b1
)(
    input wire clock, reset_n, config_write,
    input wire [7:0] reg_addr,
    input wire [31:0] wdata,
    output reg [31:0] rdata,
    output wire busy,
    output reg [7:0] error,
    output wire launch,
    output reg [9:0] entry,
    output wire replay,
    input wire kernel_done, kernel_error,
    input wire [63:0] outputs_written,
    output reg request, write,
    output reg [31:0] address, data,
    input wire done,
    input wire [31:0] read_data
);
    localparam [31:0] DATA_BEGIN = 32'h20000, DATA_END = 32'he0000;
    localparam [31:0] PORT = BASE + 32'h12a00, OUTS = BASE + 32'h12b00;
    typedef enum logic [3:0] {
        IDLE, MAP, LOCATE, ADDRESS, CHECK, LOAD, PUT, LAUNCH, EXECUTE,
        GET, SAVE, ADVANCE
    } state_t;
    state_t state;
    reg [15:0] rows, cols, tile_rows, tile_cols, stride;
    reg [15:0] row, col;
    wire [16:0] next_row = {1'b0, row} + {1'b0, tile_rows};
    wire [16:0] next_col = {1'b0, col} + {1'b0, tile_cols};
    reg [6:0] inputs, outputs;
    wire [7:0] total = {1'b0, inputs} + {1'b0, outputs};
    reg [7:0] index, loaded;
    reg [1:0] descriptor_fields;
    reg enable_replay;
    reg [1:0] plane;
    reg [19:0] plane_base [0:3];
    reg [19:0] plane_end [0:3];
    reg [1:0] plane_fields [0:3];

    // One descriptor is read at a time. The streamed MMIO writes use the
    // same index for all three fields and advance after the fill word.
    reg [17:0] controls [0:127];
    reg [31:0] offsets [0:127];
    reg [31:0] fills [0:127];
    reg [17:0] control;
    reg [31:0] offset, fill, value;
    wire [5:0] port = control[5:0];
    wire [1:0] region = control[7:6];
    wire [1:0] kind = control[9:8]; // 0 array input, 1 constant, 2 keep port, 3 output
    wire [1:0] reducer = control[11:10]; // 0 disabled, 1 accumulator 0, 2 accumulator 1
    wire store = control[12];
    wire [4:0] input_width_m1 = control[17:13];
    wire input_port = index < {1'b0, inputs};
    wire signed [17:0] y = $signed({2'b0, row}) + $signed({{2{offset[31]}}, offset[31:16]});
    wire signed [17:0] x = $signed({2'b0, col}) + $signed({{2{offset[15]}}, offset[15:0]});
    wire in_bounds = y >= 0 && x >= 0 && y < $signed({2'b0, rows}) && x < $signed({2'b0, cols});
    reg [31:0] row_words;
    reg [15:0] column;
    wire [34:0] byte_offset = {1'b0, row_words, 2'b0} +
                              {17'b0, column, 2'b0} + {15'b0, plane_base[region]};
    reg [34:0] resolved;
    wire needs_address = input_port || store;
    wire bad_address = !(&plane_fields[region]) ||
                       plane_base[region] < 20'(DATA_BEGIN) ||
                       plane_end[region] > 20'(DATA_END) ||
                       resolved >= {15'b0, plane_end[region]} ||
                       resolved < {15'b0, plane_base[region]};

    reg [8:0] reduce_config [0:1];
    reg [31:0] initial_value [0:1];
    reg [31:0] result [0:1];
    wire reduce_slot = reducer == 2;
    wire [8:0] reduce_mode = reduce_config[reduce_slot];
    wire [31:0] accumulator_mask = 32'hffff_ffff >> (5'd31 - reduce_mode[7:3]);
    wire [31:0] input_mask = 32'hffff_ffff >> (5'd31 - input_width_m1);
    wire [31:0] sign = reduce_mode[8] ? (32'd1 << reduce_mode[7:3]) : 0;
    wire [31:0] operand = ((read_data & input_mask) |
          ((reduce_mode[8] && read_data[input_width_m1]) ? ~input_mask : 32'd0)) & accumulator_mask;
    wire [31:0] accumulated = result[reduce_slot] & accumulator_mask;
    wire less = (accumulated ^ sign) < (operand ^ sign);
    reg [31:0] reduced;
    always @* begin
        case (reduce_mode[2:0])
            1: reduced = accumulated + operand;
            2: reduced = accumulated ^ operand;
            3: reduced = accumulated & operand;
            4: reduced = accumulated | operand;
            5: reduced = less ? accumulated : operand;
            6: reduced = less ? operand : accumulated;
            default: reduced = accumulated;
        endcase
    end

    assign busy = state != IDLE;
    assign launch = state == LAUNCH;
    assign replay = REPLAY && enable_replay;
    always @* begin
        case (reg_addr)
            184: rdata = 32'h54494c31;
            188: rdata = BASE;
            240: rdata = REDUCTIONS ? result[0] & (32'hffff_ffff >> (5'd31 - reduce_config[0][7:3])) : 0;
            244: rdata = REDUCTIONS ? result[1] & (32'hffff_ffff >> (5'd31 - reduce_config[1][7:3])) : 0;
            252: rdata = {24'b0, error};
            default: rdata = 0;
        endcase
    end

    always @* begin
        request = 1;
        write = 0;
        address = BASE + 32'(resolved);
        data = value;
        case (state)
            LOAD: ;
            PUT: begin
                write = 1;
                address = PORT + {24'b0, port, 2'b0};
            end
            GET: address = OUTS + {24'b0, port, 2'b0};
            SAVE: write = 1;
            default: request = 0;
        endcase
    end

    always @(posedge clock) begin
        if (config_write && !busy && loaded < 128) begin
            case (reg_addr)
                224: controls[loaded[6:0]] <= wdata[17:0];
                228: offsets[loaded[6:0]] <= wdata;
                232: if (&descriptor_fields) fills[loaded[6:0]] <= wdata;
                default: ;
            endcase
        end
        if (state == MAP) begin
            control <= controls[index[6:0]];
            offset <= offsets[index[6:0]];
            fill <= fills[index[6:0]];
        end
    end

    always @(posedge clock) begin
        if (!reset_n) begin
            state <= IDLE;
            error <= 0;
            rows <= 0;
            cols <= 0;
            tile_rows <= 0;
            tile_cols <= 0;
            stride <= 0;
            inputs <= 0;
            outputs <= 0;
            enable_replay <= 0;
            loaded <= 0;
            descriptor_fields <= 0;
            plane <= 0;
            for (integer i = 0; i < 4; i++) plane_fields[i] <= 0;
            for (integer i = 0; i < 2; i++) begin
                reduce_config[i] <= 0;
                initial_value[i] <= 0;
                result[i] <= 0;
            end
        end else case (state)
            IDLE: if (config_write) begin
                case (reg_addr)
                    192: {rows, cols} <= wdata;
                    196: {tile_rows, tile_cols} <= wdata;
                    200: stride <= wdata[31:16] == 0 ? wdata[15:0] : 0;
                    204: {enable_replay, outputs, inputs} <= wdata[14:0];
                    208: plane <= wdata[1:0];
                    212: begin
                        plane_base[plane] <= wdata[19:0];
                        plane_fields[plane][0] <= {wdata[31:20], wdata[1:0]} == 0;
                    end
                    216: begin
                        plane_end[plane] <= wdata[19:0];
                        plane_fields[plane][1] <= {wdata[31:20], wdata[1:0]} == 0;
                    end
                    220: if (wdata == 0) begin
                        loaded <= 0;
                        descriptor_fields <= 0;
                    end
                    224: descriptor_fields[0] <= wdata[31:18] == 0;
                    228: descriptor_fields[1] <= 1;
                    232: begin
                        if (loaded < 128 && (&descriptor_fields)) loaded <= loaded + 1'b1;
                        descriptor_fields <= 0;
                    end
                    236: {reduce_config[1], reduce_config[0]} <= wdata[17:0];
                    240: initial_value[0] <= wdata;
                    244: initial_value[1] <= wdata;
                    248: begin
                        if (rows == 0 || cols == 0 || tile_rows == 0 || tile_cols == 0 ||
                            stride < cols || inputs > 64 || outputs > 64 || loaded != total ||
                            {1'b0, BASE} + {1'b0, DATA_END} > 33'h1_0000_0000 ||
                            (REDUCTIONS && (reduce_config[0][2:0] == 7 || reduce_config[1][2:0] == 7)) ||
                            wdata >= 1024) begin
                            error <= 8;
                        end else begin
                            error <= 0;
                            entry <= wdata[9:0];
                            row <= 0;
                            col <= 0;
                            index <= 0;
                            result[0] <= initial_value[0];
                            result[1] <= initial_value[1];
                            state <= inputs != 0 ? MAP : LAUNCH;
                        end
                    end
                    default: ;
                endcase
            end
            MAP: state <= LOCATE;
            LOCATE: begin
                row_words <= $unsigned(y[15:0]) * stride;
                column <= x[15:0];
                value <= fill;
                if (input_port && kind == 1) state <= PUT;
                else if (input_port && kind == 2) state <= ADVANCE;
                else if ((input_port && kind != 0) ||
                         (!input_port && (kind != 3 || reducer == 3 || (!REDUCTIONS && reducer != 0)))) begin
                    error <= 8;
                    state <= IDLE;
                end else if (!in_bounds) state <= input_port ? PUT : ADVANCE;
                else state <= ADDRESS;
            end
            ADDRESS: begin
                resolved <= byte_offset;
                state <= CHECK;
            end
            CHECK: begin
                if (needs_address && bad_address) begin
                    error <= 9;
                    state <= IDLE;
                end else if (!input_port && !outputs_written[port]) begin
                    error <= 10;
                    state <= IDLE;
                end else state <= input_port ? LOAD : GET;
            end
            LOAD: if (done) begin
                value <= read_data;
                state <= PUT;
            end
            PUT: if (done) state <= ADVANCE;
            LAUNCH: state <= EXECUTE;
            EXECUTE: if (kernel_done) begin
                if (kernel_error) begin
                    error <= 11;
                    state <= IDLE;
                end else state <= outputs != 0 ? MAP : ADVANCE;
            end
            GET: if (done) begin
                value <= read_data;
                if (REDUCTIONS && reducer != 0 && reduce_mode[2:0] != 0)
                    result[reduce_slot] <= reduced & accumulator_mask;
                state <= store ? SAVE : ADVANCE;
            end
            SAVE: if (done) state <= ADVANCE;
            ADVANCE: begin
                if (input_port) begin
                    index <= index + 1'b1;
                    state <= index + 1'b1 == {1'b0, inputs} ? LAUNCH : MAP;
                end else if (index + 1'b1 < total) begin
                    index <= index + 1'b1;
                    state <= MAP;
                end else if (next_col < {1'b0, cols} || next_row < {1'b0, rows}) begin
                    if (next_col < {1'b0, cols}) col <= next_col[15:0];
                    else begin
                        col <= 0;
                        row <= next_row[15:0];
                    end
                    index <= 0;
                    state <= inputs != 0 ? MAP : LAUNCH;
                end else state <= IDLE;
            end
            default: state <= IDLE;
        endcase
    end
endmodule

// Transpose a group of eight independent stream tiles. Each PE executes
// the same VLIW slot on a different tile. All eight slots read the old
// register file before any slot commits. No compiler or MMIO changes.
module ple_stream_group #(
    parameter FAST = 0,
    parameter [31:0] BASE = 32'h0012_0000
) (
    input wire clock, reset_n, begin_stream, decode, end_row,
    input wire [511:0] packet,
    input wire [9:0] pc,
    input wire candidate, run, prev,
    input wire [31:0] input_addr, output_addr,
    input wire [5:0] first_port, carry_port,
    input wire [4:0] carry_bit,
    output wire eligible, done, tail,
    output wire request, store,
    output wire [31:0] address,
    output reg [255:0] line,
    input wire response,
    input wire [255:0] read_line,
    input wire [31:0] read_word,
    output wire fire, arithmetic, commit,
    output wire [5:0] op,
    output reg [255:0] a,
    output wire [255:0] b,
    output wire [255:0] c,
    input wire [255:0] alu
);
    localparam IMM = 34, OUT = 37, NOP = 63;
    // Record only the first, fully validated, sequential execution.
    // The ordinary pipeline spends more than eight clocks per row.
    // Reject a read of TEMP that depends on a preceding tile (including
    // reads of a destination first written in the very same bundle).
    reg learning, safe, recorded;
    reg [127:0] defined_words, visible;
    // The regular pipeline holds the checked instruction until the next
    // PACKET_LOAD. Capture one slot at a time instead of copying 512 bits.
    reg [63:0] capture;
    reg [3:0] remaining;
    wire [2:0] capture_slot = 3'd1 - remaining[2:0];
    reg [9:0] length;
    // In the fast path, rename each TEMP write at capture time. Source
    // versions are frozen for the entire row. Destinations alternate between
    // the lower and upper halves of the same 512 x 32 physical RAM.
    reg [127:0] versions, snapshot;
    reg [70:0] code [0:1023];
    wire [5:0] fn = capture[63:58];
    wire [7:0] sa = capture[45:38], sb = capture[37:30], sc = capture[29:22];
    wire uses_a = fn != NOP && fn != IMM;
    wire uses_b = uses_a && fn != OUT && fn != 0 && fn != 4 && fn != 22 && fn != 33;
    wire uses_c = fn == 19 || fn == 20 || fn == 22 || fn == 23;
    wire dependency = (uses_a && !sa[7] && !visible[sa[6:0]]) ||
                      (uses_b && !sb[7] && !visible[sb[6:0]]) ||
                      (uses_c && !sc[7] && !visible[sc[6:0]]);
    // The last dependency check trails capture by one cycle.
    reg dependency_q;
    always @(posedge clock) dependency_q <= learning && remaining != 0 && dependency;
    assign eligible = safe && recorded;
    // Sample before slot zero. Keep both snapshots frozen for eight
    // capture cycles. The wide enables depend only on a local counter.
    always @(posedge clock) if (remaining == 0) begin
        visible <= defined_words;
        snapshot <= versions;
    end
    always @(posedge clock) begin
        if (!reset_n || begin_stream) begin
            learning <= reset_n && candidate;
            safe <= reset_n && candidate;
            recorded <= 0;
            remaining <= 0;
            length <= 0;
            defined_words <= 0;
            versions <= 0;
        end else if (learning) begin
            if (dependency_q) safe <= 0;
            if (decode) begin
                if (remaining != 0 || pc >= 128) safe <= 0;
                if (end_row) begin
                    learning <= 0;
                    recorded <= length != 0;
                end else begin
                    capture <= packet[63:0];
                    remaining <= 8;
                end
            end else if (remaining != 0) begin
                if (fn != NOP && fn != OUT) begin
                    defined_words[capture[52:46]] <= 1;
                    versions[capture[52:46]] <= !snapshot[capture[52:46]];
                end
                capture <= packet[64*capture_slot +: 64];
                length <= length + 1'b1;
                remaining <= remaining - 1'b1;
            end
        end
    end

    typedef enum logic [3:0] {
        IDLE, PORTS, LOAD, UNPACK, PRIME, READ_A, READ_B, READ_C,
        DRAIN, WRITEBACK, GATHER, SEND, FINISH
    } state_t;
    state_t state;
    reg ports_loaded, carry;
    reg [5:0] port_id;
    reg [2:0] tile, slot;
    reg [3:0] word_id;
    reg [255:0] input_line;
    reg [9:0] pointer;
    reg [70:0] inst;
    reg [67:0] executing;
    wire [5:0] issue_fn = inst[63:58];
    wire third = issue_fn == 19 || issue_fn == 20 || issue_fn == 22 || issue_fn == 23;
    wire finish_slot = state == READ_C || (FAST && state == READ_B && !third);
    reg two_reads;
    wire [3:0] rename_bits = FAST ? {!snapshot[capture[52:46]], snapshot[sa[6:0]],
                                      snapshot[sb[6:0]],snapshot[sc[6:0]]} : 4'b0;
    wire [9:0] next_pointer = pointer + 1'b1;
    // Encode the RAW interlock once while learning. A TEMP produced by
    // the previous slot is safe to read five clocks after fire. Every
    // intervening slot takes at least two clocks. Three-entry history is
    // sufficient, including the last-slot -> first-slot bundle boundary.
    reg [8:0] recent [0:2];
    reg [67:0] renamed;
    reg [9:0] capture_pc;
    reg capture_valid;
    reg [2:0] reads;
    wire [2:0] hazard;
    for (genvar h=0; h<3; h++) begin : interlock
        assign hazard[h] = recent[h][8] &&
            ((reads[2] && recent[h][7:0] == {renamed[66],renamed[44:38]}) ||
             (reads[1] && recent[h][7:0] == {renamed[65],renamed[36:30]}) ||
             (reads[0] && recent[h][7:0] == {renamed[64],renamed[28:22]}));
    end
    wire [2:0] bubbles = !FAST ? 0 : hazard[0] ? 5 : hazard[1] ? 3 : hazard[2] ? 1 : 0;
    always @(posedge clock) begin
        capture_valid <= reset_n && learning && remaining != 0;
        capture_pc <= length;
        renamed <= {rename_bits,capture};
        reads <= {uses_a && !sa[7],uses_b && !sb[7],uses_c && !sc[7]};
        if (begin_stream) begin
            for (integer j=0; j<3; j++) recent[j] <= 0;
        end else if (capture_valid) begin
            recent[0] <= {renamed[63:58] != NOP && renamed[63:58] != OUT,
                          renamed[67],renamed[52:46]};
            recent[1] <= recent[0];
            recent[2] <= recent[1];
        end
        if (FAST && capture_valid) code[capture_pc] <= {bubbles,renamed};
        else if (!FAST && learning && remaining != 0) code[length] <= {7'b0,capture};
        inst <= code[finish_slot ? next_pointer : pointer];
    end

    assign tail = carry;
    assign done = state == FINISH;
    assign request = state == PORTS || state == LOAD || state == SEND;
    assign store = state == SEND;
    assign address = state == PORTS ? BASE + 32'h12a00 + {24'b0,port_id,2'b0} :
                     (store ? output_addr : input_addr) + {24'b0,tile,5'b0};

    // Unified vector file: 128 TEMP, 64 input ports, 8 outputs. Each
    // physical bank has one synchronous read port and one write port.
    wire [7:0] source = state == READ_A ? inst[45:38] :
                        state == READ_B ? inst[37:30] : inst[29:22];
    // Use the spare addresses 200..207 in each vector bank to buffer
    // the eight results of a bundle. During issue only the write port
    // is needed for results. During commit read the next slot ahead.
    reg [2:0] head;
    reg [8:0] queue [0:7];
    reg [8:0] entry;
    wire [2:0] lookahead = state == WRITEBACK ? slot + 3'd1 : 3'd0;
    wire [7:0] read_index = state == GATHER ? {5'b11000,word_id[2:0]} :
                            state == DRAIN || state == WRITEBACK ? {5'b11001,lookahead} :
                            source[7] ? {2'b10,source[5:0]} : source;
    wire [255:0] q;
    reg [255:0] saved_b;
    assign b = FAST && two_reads ? q : saved_b;
    wire version = state == READ_A ? inst[66] : state == READ_B ? inst[65] : inst[64];
    wire read_upper = FAST && !source[7] && version &&
                      (state == READ_A || state == READ_B || state == READ_C);
    reg [3:0] valid_pipe;
    reg [7:0] dst, dst_q;
    reg upper, upper_q;
    reg write_en, write_q, bypass, bypass_q;
    reg [31:0] mask, mask_q;
    reg [255:0] direct, direct_q;
    wire [255:0] result = bypass_q ? direct_q : (alu & {8{mask_q}});
    wire [5:0] local_port = word_id == 8 ? carry_port : first_port + {3'b0,word_id[2:0]};
    wire [7:0] write_index = state == PORTS ? {2'b10,port_id} :
                             state == UNPACK ? {2'b10,local_port} :
                             state == WRITEBACK ? entry[7:0] : FAST ? dst_q : {5'b11001,head};
    wire [31:0] input_value = word_id == 8 ? {31'b0,carry} : input_line[31:0];
    for (genvar i=0; i<8; i++) begin : banks
        (* ram_style = "block" *) reg [31:0] words [0:(FAST ? 511 : 255)];
        localparam AW = FAST ? 9 : 8;
        reg [31:0] data;
        wire write_en = (state == PORTS && response) || (state == UNPACK && tile == i) ||
                        (state == WRITEBACK && entry[8]) || (valid_pipe[3] && (!FAST || write_q));
        always @(posedge clock) begin
            data <= words[AW'({read_upper,read_index})];
            if (write_en)
                words[AW'({valid_pipe[3] && upper_q,write_index})] <= state == PORTS ? read_word :
                                      state == UNPACK ? input_value :
                                      state == WRITEBACK ? data : result[32*i +: 32];
        end
        assign q[32*i +: 32] = data;
    end

    // FAST skips the third read for two-source operations.
    // The existing eight ALUs sample on fire. Hold their inputs through
    // the barrel and select stages. Queue masked results four edges later.
    assign c = q;
    assign op = executing[63:58];
    reg launch;
    reg [3:0] last_pipe;
    reg [2:0] waited;
    always @(posedge clock) begin
        launch <= reset_n && run && finish_slot;
        last_pipe <= !reset_n || !run ? 0 : {last_pipe[2:0],fire && slot == 0};
        waited <= state == READ_A && run ? waited + 1'b1 : 0;
    end
    assign fire = FAST ? launch : (state == READ_A && slot != 0) || (state == DRAIN && word_id == 0);
    assign arithmetic = fire && (op < IMM || op == 41);
    assign commit = FAST ? last_pipe[3] : state == WRITEBACK && slot == 7;
    always @(posedge clock) begin
        valid_pipe <= !reset_n || !run ? 0 : {valid_pipe[2:0],fire};
        if (fire) begin
            upper <= executing[67] && op != OUT;
            dst <= op == OUT ? {5'b11000,executing[48:46]} : {1'b0,executing[52:46]};
            write_en <= op != NOP;
            mask <= 32'hffff_ffff >> ~executing[57:53];
            bypass <= op == IMM || op == OUT;
            direct <= op == IMM ? {8{executing[31:0]}} : a;
        end
        if (valid_pipe[1]) begin
            dst_q <= dst;
            upper_q <= upper;
            write_q <= write_en;
            mask_q <= mask;
            bypass_q <= bypass;
            direct_q <= direct;
        end
        if (state == PRIME) head <= 0;
        else if (valid_pipe[3]) head <= head + 1'b1;
        if (valid_pipe[3])
            queue[head] <= {write_q, dst_q};
        entry <= queue[lookahead];
    end

    always @(posedge clock) begin
        if (!reset_n || !run) begin
            state <= IDLE;
            ports_loaded <= 0;
        end else case (state)
            IDLE: begin
                port_id <= 0;
                tile <= 0;
                carry <= prev;
                state <= ports_loaded ? LOAD : PORTS;
            end
            PORTS: if (response) begin
                port_id <= port_id + 1'b1;
                if (&port_id) begin
                    ports_loaded <= 1;
                    state <= LOAD;
                end
            end
            LOAD: if (response) begin
                input_line <= read_line;
                word_id <= 0;
                state <= UNPACK;
            end
            UNPACK: begin
                if (word_id != 8) input_line <= {input_line[31:0],input_line[255:32]};
                word_id <= word_id + 1'b1;
                if (word_id == 8) begin
                    carry <= input_line[{3'd7,carry_bit}];
                    tile <= tile + 1'b1;
                    pointer <= 0;
                    state <= tile == 7 ? PRIME : LOAD;
                end
            end
            PRIME: begin
                slot <= 0;
                state <= READ_A;
            end
            READ_A: if (!FAST || waited == inst[70:68]) state <= READ_B;
            READ_B, READ_C: begin
                if (state == READ_B) a <= q;
                else saved_b <= q;
                if (finish_slot) begin
                    two_reads <= state == READ_B;
                    executing <= inst[67:0];
                    pointer <= next_pointer;
                    slot <= slot + 1'b1;
                    word_id <= 0;
                    state <= (FAST ? next_pointer == length : slot == 7) ? DRAIN : READ_A;
                end else state <= READ_C;
            end
            DRAIN: begin
                word_id <= word_id + 1'b1;
                if (word_id == 4) begin
                    word_id <= 0;
                    state <= FAST ? GATHER : WRITEBACK;
                end
            end
            WRITEBACK: begin
                slot <= slot + 1'b1;
                if (slot == 7) begin
                    word_id <= 0;
                    state <= pointer == length ? GATHER : PRIME;
                end
            end
            GATHER: begin
                word_id <= word_id + 1'b1;
                if (word_id != 0) line <= {q[32*tile +: 32],line[255:32]};
                if (word_id == 8) state <= SEND;
            end
            SEND: if (response) begin
                tile <= tile + 1'b1;
                word_id <= 0;
                state <= tile == 7 ? FINISH : GATHER;
            end
            FINISH: state <= IDLE;
            default: state <= IDLE;
        endcase
    end
endmodule
