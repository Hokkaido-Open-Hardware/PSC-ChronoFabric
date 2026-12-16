// valid と ready がともに1のクロック立ち上がりでMMIOアクセスが完了する。
module ple #(
    parameter PE_COUNT    = 1,
    parameter CODE_DEPTH  = 512,
    parameter STATE_DEPTH = 512,
    parameter BANKED_RF   = 0
)(
    input  wire        clock,
    input  wire        reset_n,

    // MMIO
    input  wire        valid,
    input  wire        wr,
    input  wire [7:0]  addr,
    input  wire [31:0] wdata,
    output wire        ready,
    output reg  [31:0] rdata
);

    // ============================================================
    // 命令コード・バンク構成
    // ============================================================
    localparam IMM        = 34;
    localparam LD         = 35;
    localparam ST         = 36;
    localparam OUT        = 37;
    localparam END_OP     = 38;
    localparam VECTOR     = 39;
    localparam PAIR       = 40;
    localparam MUL16      = 41;
    localparam LD_NEXT    = 42;
    localparam IN_PORT    = 43;
    localparam NOP        = 63;
    localparam ROWS       = STATE_DEPTH / PE_COUNT;

    // ============================================================
    // 命令メモリ・パイプラインレジスタ
    // ============================================================
    // 命令バンクはPEごとに配置。アドレスのbit31が0のときはスロット0のみ更新する。
    reg [31:0] pc, queued_pc;
    reg [31:0] code_addr, code_low;
    reg [31:0] state_addr, input_addr, output_addr;
    reg wide [0:CODE_DEPTH-1];
    reg pre_wide, exec_wide;
    reg [63:0] front [0:PE_COUNT-1], packet [0:PE_COUNT-1];

    wire [30:0] upload = code_addr[30:0] >> 1;
    wire [30:0] upload_pc = code_addr[31] ? upload / PE_COUNT : upload;
    wire upload_high = valid && ready && wr && addr == 44 && code_addr[0] && upload_pc < CODE_DEPTH;

    reg [PE_COUNT-1:0] consumed, grant, selected, used_banks;
    reg split, partial;
    wire [63:0] pre_insn = front[0], insn = packet[0];
    wire bundle = exec_wide && insn[63:58] != END_OP;
    wire preparing = pre_wide && pre_insn[63:58] != END_OP;
    wire [PE_COUNT-1:0] alu_valid, slot_valid, mem_valid;
    reg [31:0] bank_read  [0:PE_COUNT-1];
    reg [31:0] bank_write [0:PE_COUNT-1];
    reg [31:0] store_data [0:PE_COUNT-1];
    reg [PE_COUNT-1:0] bank_we;
    wire [31:0] writeback [0:PE_COUNT-1];
    wire [31:0] src_a [0:PE_COUNT-1];
    wire [5:0] opcode [0:PE_COUNT-1];
    reg malformed, replay_load;
    reg [31:0] conflicts;

    reg [31:0] temps [0:127];
    reg [31:0] inputs [0:63];
    wire [31:0] output_data;
    reg [31:0] cycles, ticks, active, accesses, error;
    reg busy, queued, bank;
    reg [31:0] cursor, previous, reduction, vector_address;

    localparam FETCH      = 0;
    localparam PREFETCH   = 1;
    localparam EXEC       = 2;
    reg pre_valid, exec_valid;
    reg [31:0] fetch_pc, pre_pc;

    // ============================================================
    // 命令デコード
    // ============================================================
    // モニタ用ステージ番号
    wire [1:0] stage = exec_valid ? EXEC : pre_valid ? PREFETCH : FETCH;
    wire [5:0] op = insn[63:58], dest = insn[52:47];
    wire [4:0] width_m1 = insn[57:53];
    wire [31:0] imm = insn[31:0];
    wire [31:0] count = {16'd0, imm[15:0]};
    wire [7:0] stride = imm[23:16];
    wire vector_op = !bundle && op == VECTOR;
    reg second_half;
    wire pair_op = !bundle && op == PAIR;
    wire bad_pair = insn[57:52] > 18 || insn[28:23] > 18 ||
                  insn[46:41] >= 48 || insn[17:12] >= 48;

    // ============================================================
    // オペランド読み出し・バイパス
    // ============================================================
    // 複数PE構成でスカラー命令とPAIR命令に直前の演算結果を転送する。
    reg bypass_valid;
    reg [5:0] bypass_dest;
    reg [31:0] bypass_data;
    wire [31:0] operands [0:63];
    wire [31:0] single_a, single_b, single_c;
    localparam BANKED = BANKED_RF && PE_COUNT == 2;
    reg [31:0] rf_value [0:5];
    wire rf_wait;
    if (!BANKED) assign rf_wait = 0;
    wire [31:0] a = (PE_COUNT == 1 || BANKED) ? single_a : operands[insn[46:41]];
    wire [31:0] b = (PE_COUNT == 1 || BANKED) ? single_b : operands[insn[40:35]];
    wire [31:0] c = (PE_COUNT == 1 || BANKED) ? single_c : operands[insn[34:29]];

    wire [31:0] results [0:PE_COUNT-1];
    wire [31:0] old [0:PE_COUNT-1];
    wire [31:0] host_word [0:PE_COUNT-1];
    wire [31:0] next_word [0:PE_COUNT-1];
    wire [31:0] lane_word [0:PE_COUNT-1];
    wire [31:0] address_base = vector_op ? vector_address : imm;
    wire [31:0] last_word = PE_COUNT > 1 ? count - 1 : (count - 1) * stride;

    wire bad_vector = count == 0 || stride == 0 || last_word >= STATE_DEPTH ||
                    (PE_COUNT > 1 && stride != 1) || insn[46:41] > 33;
    wire bad = bundle ? malformed :
                       (op > IN_PORT) ||
                       (op == IN_PORT && (imm >= 64 || dest >= 48)) ||
                       (pair_op && bad_pair) ||
                       ((op == LD || op == ST || op == LD_NEXT) && imm >= STATE_DEPTH) ||
                       ((op <= LD || op == LD_NEXT || op == MUL16) && dest >= 48) ||
                       (vector_op && bad_vector);

    wire state_in_range = state_addr < STATE_DEPTH;
    wire host_state = reset_n && valid && ready && wr && (addr == 52 || addr == 80) && state_in_range;
    wire [31:0] scalar_result = results[0] & (32'hffffffff >> (31 - width_m1));
    reg [31:0] group_xor;
    integer k;

    always @* begin
        group_xor = 0;
        for (k = 0; k < PE_COUNT; k = k + 1) group_xor = group_xor ^ lane_word[k];
    end

    wire [31:0] stored = (insn[34] && !b) ? old[imm % PE_COUNT] : a;
    wire fault = bad || (pc == CODE_DEPTH - 1 && op != END_OP);
    wire execute = !rf_wait && busy && exec_valid && !fault;
    wire repeat_group = execute && vector_op && cursor + PE_COUNT < count;
    wire repeat_pair = execute && pair_op && PE_COUNT == 1 && !second_half;
    wire hold_exec = repeat_group || repeat_pair;
    wire flush = busy && exec_valid && (fault || op == END_OP);

    // ============================================================
    // パイプライン制御
    // ============================================================
    // 次状態RAMの同一行で読み書きが競合した場合はF/P段を保持し、書き込み後に再読出しする。
    wire [31:0] reload = pre_insn[31:0];
    wire collision = execute && pre_valid && (replay_load ||
        (!preparing && !bundle && pre_insn[63:58] == LD_NEXT &&
        ((op == ST && imm == reload) ||
         (vector_op && !repeat_group && reload >= vector_address &&
          reload - vector_address < count - cursor))));
    wire advance = !rf_wait && busy && !flush && !hold_exec && !collision;
    wire fetch_valid = advance && !split && fetch_pc < CODE_DEPTH &&
                     !(pre_valid && pre_insn[63:58] == END_OP);
    wire [31:0] pre_address = pre_insn[63:58] == VECTOR ? 0 : pre_insn[31:0];

    always @(posedge clock) begin
        if (fetch_valid)
            pre_wide       <= wide[fetch_pc[$clog2(CODE_DEPTH)-1:0]];
    end

    always @(posedge clock) begin
        if (upload_high) wide[upload_pc] <= code_addr[31];
    end

    // ============================================================
    // バンク競合判定・アクセス調停
    // ============================================================
    // 各バンクの先頭要求を許可し、競合したスロットはP段に残す。
    // 全スロットが揃うまでE段で結果を保持し、同一パケット内の書き込みを一括反映する。
    always @* begin
        used_banks = 0;
        grant = 0;
        split = 0;
        bank_we = 0;
        malformed = 0;
        replay_load = 0;
        for (integer i = 0; i < PE_COUNT; i++) begin
            bank_read[i] = pre_address;
            bank_write[i] = address_base;
            store_data[i] = stored;
        end

        for (integer i = 0; i < PE_COUNT; i++) begin
            if (pre_valid && preparing && !consumed[i] && front[i][63:58] != NOP) begin
                if (front[i][63:58] == LD_NEXT && !used_banks[front[i][31:0] % PE_COUNT]) begin
                    if (bundle) begin
                        for (integer j = 0; j < PE_COUNT; j++)
                            if (selected[j] && opcode[j] == ST && packet[j][31:0] == front[i][31:0])
                                replay_load = 1;
                    end else if ((op == ST && imm == front[i][31:0]) ||
                        (vector_op && cursor + PE_COUNT >= count && front[i][31:0] >= vector_address &&
                         front[i][31:0] - vector_address < count - cursor)) replay_load = 1;
                end
                if (front[i][63:58] == LD || front[i][63:58] == LD_NEXT || front[i][63:58] == ST) begin
                    if (used_banks[front[i][31:0] % PE_COUNT]) split = 1;
                    else begin
                        used_banks[front[i][31:0] % PE_COUNT] = 1;
                        bank_read[front[i][31:0] % PE_COUNT] = front[i][31:0];
                        grant[i] = 1;
                    end
                end else grant[i] = 1;
            end

            if (bundle) begin
                if (opcode[i] > OUT && opcode[i] != MUL16 && opcode[i] != LD_NEXT && opcode[i] != NOP) malformed = 1;
                if ((opcode[i] == LD || opcode[i] == LD_NEXT || opcode[i] == ST) &&
                    packet[i][31:0] >= STATE_DEPTH) malformed = 1;
                if (opcode[i] == OUT && packet[i][52]) malformed = 1;
                for (integer j = 0; j < i; j++) begin
                    if (packet[i][31:0] == packet[j][31:0] &&
                       ((opcode[i] == ST && (opcode[j] == ST || opcode[j] == LD_NEXT)) ||
                        (opcode[j] == ST && opcode[i] == LD_NEXT))) malformed = 1;
                    if (opcode[i] != NOP && opcode[j] != NOP && opcode[i] != ST && opcode[j] != ST &&
                       (opcode[i] == OUT) == (opcode[j] == OUT) && packet[i][52:46] == packet[j][52:46]) malformed = 1;
                end
                if (selected[i] && opcode[i] == ST) begin
                    bank_we[packet[i][31:0] % PE_COUNT] = 1;
                    bank_write[packet[i][31:0] % PE_COUNT] = packet[i][31:0];
                    store_data[packet[i][31:0] % PE_COUNT] = src_a[i];
                    if (!preparing && pre_insn[63:58] == LD_NEXT && reload == packet[i][31:0]) replay_load = 1;
                end
            end
        end
    end

    // ============================================================
    // ライトバック・フォワーディング
    // ============================================================
    // 先に完了したロードを含め、全スロットの結果を次のE段へ転送する。
    reg [PE_COUNT-1:0] forward_valid;
    reg [6:0] forward_dest [0:PE_COUNT-1];
    reg [31:0] forward_data [0:PE_COUNT-1];
    reg [31:0] fetch_cycles, exec_cycles, issued, retired;
    reg [31:0] stalls, memory_stalls, vector_cycles, flushes;

    // 転送によりRAW依存による追加ストールは発生しない。
    wire [31:0] raw_stalls = 0;

    // ============================================================
    // レジスタファイル
    // ============================================================
    wire clear = !reset_n || (valid && ready && wr && addr == 12);
    wire input_we = !clear && valid && ready && wr && addr == 28 && input_addr < 64;
    wire commit = !clear && execute;
    wire [31:0] checksum = reduction ^ group_xor;
    wire [31:0] vector_result = {16'd0, checksum[31:16] ^ checksum[15:0]};
    wire vector_last = vector_op && cursor + PE_COUNT >= count;

    // スカラー命令の 48～63 は入力ポート 0～15。
    function automatic [7:0] scalar_addr(input [5:0] id);
        scalar_addr = id >= 48 ? {4'b1000, id[3:0]} : {2'b00, id};
    endfunction

    function automatic [7:0] slot_addr(input [7:0] id);
        slot_addr = id[7] ? {2'b10, id[5:0]} : id;
    endfunction

    generate
        if (PE_COUNT == 1) begin : single_port
            // P段で読出し先を選択し、E段で同期RAM出力を使用する。
            // PAIRの後半は前半の実行中に読み出す。
            wire [63:0] rd_insn = repeat_pair ? insn : pre_insn;
            wire rd_pair = rd_insn[63:58] == PAIR;
            wire rd_slot = !repeat_pair && preparing;
            wire [28:0] half_word = repeat_pair ? insn[28:0] : pre_insn[57:29];

            wire [7:0] ra = rd_slot ? slot_addr(rd_insn[45:38]) :
                            rd_pair ? scalar_addr(half_word[11:6]) :
                            rd_insn[63:58] == IN_PORT ? {2'b10, rd_insn[5:0]} :
                            scalar_addr(rd_insn[46:41]);
            wire [7:0] rb = rd_slot ? slot_addr(rd_insn[37:30]) :
                            rd_pair ? scalar_addr(half_word[5:0]) :
                            scalar_addr(rd_insn[40:35]);
            // VECTORの継続中は後続命令ではなく実行中の第3オペランドを読む。
            wire [7:0] rc = repeat_group ? scalar_addr(insn[34:29]) :
                            rd_slot ? slot_addr(rd_insn[29:22]) : scalar_addr(rd_insn[34:29]);

            // 入力ポートと一時レジスタで書き込みポートを共用する。
            wire slot_we = op != NOP && op != ST && op != OUT;
            wire scalar_we = op <= LD || op == MUL16 || op == LD_NEXT || op == IN_PORT || pair_op;
            wire we = input_we || (commit && (bundle ? slot_we : scalar_we));
            wire [5:0] pair_dest = second_half ? insn[17:12] : insn[46:41];
            wire [7:0] wa = input_we ? {2'b10, input_addr[5:0]} :
                            bundle ? {1'b0, insn[52:46]} :
                            {2'b00, pair_op ? pair_dest : dest};
            wire [4:0] width_sel = pair_op ? (second_half ? insn[22:18] : insn[51:47]) : width_m1;
            wire [31:0] masked = results[0] & (32'hffff_ffff >> (31 - width_sel));
            wire [31:0] wd = input_we ? wdata :
                             op == IMM ? imm :
                             op == LD ? old[0] :
                             op == LD_NEXT ? next_word[0] :
                             op == IN_PORT ? single_a : masked;

            // 同じデータを3面に書き、同一クロックに3オペランドを取得する。
            reg [31:0] ram_a [0:255];
            reg [31:0] ram_b [0:255];
            reg [31:0] ram_c [0:255];
            reg [31:0] qa, qb, qc;
            reg [31:0] last_data;
            reg hit_a, hit_b, hit_c;

            always @(posedge clock) begin
                if (we) begin
                    ram_a[wa]      <= wd;
                    ram_b[wa]      <= wd;
                    ram_c[wa]      <= wd;
                end
                qa             <= ram_a[ra];
                qb             <= ram_b[rb];
                qc             <= ram_c[rc];

                // 同一アドレスの読み書き時は直前の書き込みを優先する。
                hit_a     <= we && wa == ra;
                hit_b     <= we && wa == rb;
                hit_c     <= we && wa == rc;
                last_data      <= wd;
            end

            // 波形モニタ用に従来の一時レジスタ名を維持する。
            // synthesis translate_off
            always @(posedge clock) begin
                if (we && !wa[7]) temps[wa[6:0]] <= wd;
            end
            // synthesis translate_on

            assign single_a = hit_a ? last_data : qa;
            assign single_b = hit_b ? last_data : qb;
            assign single_c = hit_c ? last_data : qc;

            // MMIOからの非同期読み出しを維持する。
            reg [31:0] output_ram [0:63];
            assign output_data = output_ram[output_addr[5:0]];
            wire out_we = clear || (commit && (op == OUT || vector_last));
            wire [5:0] out_addr = clear || vector_last ? 0 : bundle ? insn[51:46] : dest;
            wire [31:0] out_data = clear ? 0 : vector_last ? vector_result : single_a;

            always @(posedge clock) begin
                if (out_we) output_ram[out_addr] <= out_data;
            end

            for (genvar r = 0; r < 64; r = r + 1) begin : unused_operand
                assign operands[r] = 32'd0;
            end
        end else if (BANKED) begin : banked_port
            // 0～127: 一時レジスタ、128～191: 入力、192～255: 出力
            // 下位2ビットでバンクを選択。同一番地への要求は1回で配る。
            reg  [5:0] done;
            reg        retry;
            wire [7:0] source [0:5];
            wire [5:0] request, accepted;
            wire [5:0] pending = request & ~done;
            wire reading = |pending;
            wire [5:0] row_sel [0:3];
            wire [31:0] data [0:3];
            wire [7:0] target [0:1];
            wire [31:0] result [0:1];
            wire [1:0] write_req;
            wire clash = &write_req && target[0][1:0] == target[1][1:0];
            wire run = exec_valid && busy && !fault && op != END_OP;
            assign rf_wait = run && (reading || (clash && !retry));
            assign output_data = data[output_addr[1:0]];
            assign single_a = rf_value[0];
            assign single_b = rf_value[1];
            assign single_c = rf_value[2];

            for (genvar i = 0; i < 2; i++) begin : decode
                localparam P = i * 3;
                wire [63:0] u = packet[i];
                wire [28:0] half_op = i == 0 ? insn[57:29] : insn[28:0];
                wire [5:0] fn = bundle ? opcode[i] : pair_op ? half_op[28:23] :
                                vector_op ? insn[46:41] : op;
                wire use_slot = bundle ? selected[i] : pair_op || i == 0;
                wire math = fn < IMM || fn == MUL16;
                assign source[P] = bundle ? slot_addr(u[45:38]) :
                    pair_op ? scalar_addr(half_op[11:6]) :
                    op == IN_PORT ? {2'b10, imm[5:0]} : scalar_addr(insn[46:41]);
                assign source[P+1] = bundle ? slot_addr(u[37:30]) :
                    scalar_addr(pair_op ? half_op[5:0] : insn[40:35]);
                assign source[P+2] = bundle ? slot_addr(u[29:22]) : scalar_addr(insn[34:29]);
                assign request[P] = use_slot && !vector_op &&
                    (math || fn == ST || fn == OUT || fn == IN_PORT);
                assign request[P+1] = use_slot && !vector_op &&
                    ((math && fn != 0 && fn != 4 && fn != 22 && fn != 33) ||
                    (!bundle && fn == ST && insn[34]));
                assign request[P+2] = use_slot && (fn == 19 || fn == 20 || fn == 22 || fn == 23);
                assign target[i] = bundle ? (fn == OUT ? {2'b11, u[51:46]} : {1'b0, u[52:46]}) :
                    pair_op ? {2'b00, half_op[17:12]} : vector_op ? 8'hc0 : {op == OUT ? 2'b11 : 2'b00, dest};
                assign write_req[i] = bundle ? !partial && fn != ST && fn != NOP :
                    pair_op || (i == 0 && op != ST && op != END_OP && (!vector_op || vector_last));
                assign result[i] = bundle ? writeback[i] :
                    pair_op ? results[i] & (32'hffff_ffff >> (31 - half_op[22:18])) :
                    vector_op ? vector_result : op == OUT || op == IN_PORT ? single_a :
                    op == IMM ? imm : op == LD ? old[imm[0]] :
                    op == LD_NEXT ? next_word[imm[0]] : scalar_result;
            end

            // 全入力を確定してから書き込む。衝突時は後半の書き込みまでE段を保持。
            always @(posedge clock) begin
                if (clear || !rf_wait) begin
                    done  <= 0;
                    retry <= 0;
                end else begin
                    done  <= done | accepted;
                    retry <= !reading;
                end
            end

            for (genvar p = 0; p < 6; p++) begin : operand
                wire [1:0] sel = source[p][1:0];
                assign accepted[p] = pending[p] && row_sel[sel] == source[p][7:2];
                always @(posedge clock) begin
                    if (reading && accepted[p]) rf_value[p] <= data[sel];
                end
            end

            for (genvar n = 0; n < 4; n++) begin : registers
                reg [31:0] ram [0:63];
                reg [5:0] rd;
                always @* begin
                    rd = {2'b11, output_addr[5:2]};
                    for (integer p = 5; p >= 0; p--) begin
                        if (busy && pending[p] && source[p][1:0] == n) rd = source[p][7:2];
                    end
                end
                assign row_sel[n] = rd;
                assign data[n] = ram[rd];
                wire first = write_req[0] && target[0][1:0] == n && !retry;
                wire second = write_req[1] && target[1][1:0] == n;
                wire we = clear ? n == 0 : input_we ? input_addr[1:0] == n :
                          run && !reading && (first || second);
                wire [5:0] wa = clear ? 6'h30 : input_we ? {2'b10, input_addr[5:2]} :
                                first ? target[0][7:2] : target[1][7:2];
                wire [31:0] wd = clear ? 0 : input_we ? wdata : first ? result[0] : result[1];
                always @(posedge clock) begin
                    if (we) ram[wa] <= wd;
                end
            end
        end else begin : multi_port
            reg [31:0] outputs [0:63];
            assign output_data = outputs[output_addr[5:0]];
            assign single_a = 0;
            assign single_b = 0;
            assign single_c = 0;

            for (genvar r = 0; r < 48; r = r + 1) begin : temp_read
                assign operands[r] = bypass_valid && bypass_dest == r ? bypass_data : temps[r];
            end
            for (genvar r = 48; r < 64; r = r + 1) begin : input_read
                assign operands[r] = inputs[r - 48];
            end

            always @(posedge clock) begin
                if (clear) begin
                    outputs[0]     <= 0;
                end else if (execute) begin
                    if (bundle) begin
                        if (!partial) begin
                            for (integer i = 0; i < PE_COUNT; i++) begin
                                if (opcode[i] == OUT)
                                    outputs[packet[i][51:46]] <= writeback[i];
                                else if (opcode[i] != NOP && opcode[i] != ST)
                                    temps[packet[i][52:46]] <= writeback[i];
                            end
                        end
                    end else begin
                        case (op)
                            IN_PORT: temps[dest] <= inputs[imm[5:0]];
                            IMM:     temps[dest] <= imm;
                            LD:      temps[dest] <= old[imm % PE_COUNT];
                            LD_NEXT: temps[dest] <= next_word[imm % PE_COUNT];
                            OUT:     outputs[dest] <= a;
                            PAIR: begin
                                temps[insn[46:41]] <= results[0] & (32'hffff_ffff >> (31 - insn[51:47]));
                                temps[insn[17:12]] <= results[1] & (32'hffff_ffff >> (31 - insn[22:18]));
                            end
                            VECTOR: if (vector_last) outputs[0] <= vector_result;
                            ST, END_OP: begin end
                            default: temps[dest] <= scalar_result;
                        endcase
                    end
                end
            end
        end
    endgenerate

    // ============================================================
    // PEごとの命令メモリ・演算器・状態メモリ
    // ============================================================
    genvar g;
    generate
        for (g = 0; g < PE_COUNT; g = g + 1) begin : lane
            reg [63:0] code [0:CODE_DEPTH-1];

            always @(posedge clock) begin
                if (fetch_valid) front[g] <= code[fetch_pc[$clog2(CODE_DEPTH)-1:0]];
                if (upload_high && (code_addr[31] ? upload % PE_COUNT == g : g == 0))
                    code[upload_pc] <= {wdata, code_low};
                if (advance && pre_valid) packet[g] <= front[g];
            end

            wire [63:0] u = packet[g];
            assign opcode[g] = u[63:58];

            wire [7:0] rid [0:2];
            assign rid[0] = u[45:38];
            assign rid[1] = u[37:30];
            assign rid[2] = u[29:22];
            wire [31:0] value_in [0:2];

            if (PE_COUNT == 1) begin : single_read
                assign value_in[0] = single_a;
                assign value_in[1] = single_b;
                assign value_in[2] = single_c;
            end else if (BANKED) begin : banked_read
                for (genvar p = 0; p < 3; p++) begin : port_data
                    assign value_in[p] = rf_value[g*3+p];
                end
            end else begin : multi_read
                for (genvar port = 0; port < 3; port++) begin : read_port
                    wire [7:0] id = rid[port];
                    reg [31:0] forwarded;
                    always @* begin
                        forwarded = temps[id[6:0]];
                        if (bypass_valid && id == bypass_dest) forwarded = bypass_data;
                        for (integer j = 0; j < PE_COUNT; j++)
                            if (forward_valid[j] && forward_dest[j] == id[6:0]) forwarded = forward_data[j];
                    end
                    assign value_in[port] = id[7] ? inputs[id[5:0]] : forwarded;
                end
            end

            assign src_a[g] = value_in[0];
            assign slot_valid[g] = bundle && selected[g];
            assign alu_valid[g] = slot_valid[g] && (opcode[g] < IMM || opcode[g] == MUL16);
            assign mem_valid[g] = slot_valid[g] && (opcode[g] == LD || opcode[g] == LD_NEXT || opcode[g] == ST);

            wire [31:0] wb = opcode[g] == IMM ? u[31:0] : opcode[g] == LD ? old[u[31:0] % PE_COUNT] :
                opcode[g] == LD_NEXT ? next_word[u[31:0] % PE_COUNT] :
                opcode[g] == OUT ? src_a[g] : results[g] & (32'hffffffff >> (31 - u[57:53]));

            always @(posedge clock) begin
                forward_valid[g] <= reset_n && execute && bundle && !partial &&
                    opcode[g] != NOP && opcode[g] != ST && opcode[g] != OUT;
                forward_dest[g] <= u[52:46];
                forward_data[g] <= writeback[g];
            end

            reg [31:0] buffered;
            assign writeback[g] = selected[g] ? wb : buffered;
            always @(posedge clock) begin
                if (execute && partial && slot_valid[g]) buffered <= wb;
            end

            // 現状態・次状態・初期値の同期RAM
            reg [31:0] ram_a [0:ROWS-1];
            reg [31:0] ram_b [0:ROWS-1];
            reg [31:0] seeds [0:ROWS-1];
            wire [31:0] row = (busy ? bank_write[g] : state_addr) / PE_COUNT;
            wire [$clog2(ROWS)-1:0] idx = row;
            wire [$clog2(ROWS)-1:0] read_idx = !busy ? idx : repeat_group
                ? (vector_address + PE_COUNT * stride) / PE_COUNT : bank_read[g] / PE_COUNT;
            reg [31:0] q_a, q_b, q_seed;

            always @(posedge clock) begin
                if (!rf_wait && (busy || state_in_range)) begin
                    q_a <= ram_a[read_idx];
                    q_b <= ram_b[read_idx];
                    q_seed <= seeds[read_idx];
                end
            end

            assign old[g] = bank ? q_b : q_a;
            assign host_word[g] = old[g];
            assign next_word[g] = bank ? q_a : q_b;

            wire [31:0] feed;
            if (g == 0) assign feed = cursor == 0 ? inputs[0] << 16 : previous;
            else assign feed = old[g - 1];

            wire [28:0] half_insn = (g == 0 && !second_half) ? insn[57:29] : insn[28:0];
            wire [5:0] pa = half_insn[11:6], pb = half_insn[5:0];
            wire [31:0] va = BANKED ? value_in[0] : operands[pa];
            wire [31:0] vb = BANKED ? value_in[1] : operands[pb];

            ple_pe alu (
                .clock (clock),
                .latch_shift (1'b0),
                .op (bundle ? opcode[g]   : vector_op ? insn[46:41] : pair_op ? half_insn[28:23] : op),
                .a  (vector_op ? old[g] : bundle ? src_a[g] : pair_op && PE_COUNT > 1 ? va : a),
                .b  (vector_op ? feed : bundle ? value_in[1] : pair_op && PE_COUNT > 1 ? vb : b),
                .c  (bundle ? value_in[2] : c),
                .y  (results[g])
            );

            wire enabled = cursor + g < count;
            wire [31:0] value = inputs[1][0] ? q_seed : results[g];
            assign lane_word[g] = !enabled ? 0 :
                (imm[24] && cursor + g == count - 1 ? value & 32'hffff : value);
            wire store_scalar = bundle ? bank_we[g] : op == ST && imm % PE_COUNT == g;
            wire store_vector = vector_op && enabled;

            always @(posedge clock) begin
                if (host_state && state_addr % PE_COUNT == g) begin
                    if (addr == 52) begin
                        if (bank) ram_b[idx] <= wdata;
                        else ram_a[idx] <= wdata;
                    end
                    seeds[idx]     <= wdata;
                end else if (reset_n && execute && (store_scalar || store_vector)) begin
                    if (bank) ram_a[idx] <= store_vector ? lane_word[g] : store_data[g];
                    else ram_b[idx] <= store_vector ? lane_word[g] : store_data[g];
                end
            end
        end
    endgenerate

    // ============================================================
    // MMIO 読み出し
    // ============================================================
    // 実行中もステータスとカウンタは読み出し可能。出力の読み出しは実行完了まで待機する。
    reg state_response;

    always @(posedge clock) begin
        state_response <= reset_n && valid && !wr && addr == 52 &&
                          !busy && !queued && !state_response;
    end

    assign ready = (wr || addr != 52 || state_response) && valid &&
                   (!(busy || queued) || (wr && addr == 20 && !queued) ||
                    (!wr && addr != 8'h24 && addr != 8'h34));

    always @* begin
        case (addr)
            0:        rdata = 32'h504c4531;
            4:        rdata = 1;
            8:        rdata = PE_COUNT;
            16:       rdata = {30'd0, error != 0, busy || queued};
            36:       rdata = output_data;
            52:       rdata = state_in_range ? host_word[state_addr % PE_COUNT] : 0;
            56:       rdata = ticks;
            60:       rdata = cycles;
            64:       rdata = active;
            68:       rdata = conflicts;
            72:       rdata = error;
            76:       rdata = accesses;
            84:       rdata = CODE_DEPTH;
            88:       rdata = STATE_DEPTH;
            92:       rdata = 1;  // MUL16 and next-bank spill reload
            96:       rdata = fetch_cycles;
            100:      rdata = exec_cycles;
            104:      rdata = issued;
            108:      rdata = retired;
            112:      rdata = stalls;
            116:      rdata = raw_stalls;
            120:      rdata = memory_stalls;
            124:      rdata = vector_cycles;
            128:      rdata = flushes;
            132:      rdata = 1;  // packet upload and 64 ports
            default:  rdata = 0;
        endcase
    end

    // ============================================================
    // MMIO 書き込み・命令実行
    // ============================================================
    always @(posedge clock) begin
        if (clear) begin
            consumed       <= 0;
            partial        <= 0;
            conflicts      <= 0;
            exec_wide      <= 0;
            pre_valid      <= 0;
            exec_valid     <= 0;
            fetch_pc       <= 0;
            bypass_valid   <= 0;
            fetch_cycles   <= 0;
            exec_cycles    <= 0;
            issued         <= 0;
            retired        <= 0;
            stalls         <= 0;
            memory_stalls  <= 0;
            vector_cycles  <= 0;
            flushes        <= 0;
            second_half    <= 0;
            vector_address <= 0;
            busy           <= 0;
            queued         <= 0;
            bank           <= 0;
            ticks          <= 0;
            cycles         <= 0;
            active         <= 0;
            accesses       <= 0;
            error          <= 0;
            pc             <= 0;
            cursor         <= 0;
            previous       <= 0;
            reduction      <= 0;
            input_addr     <= 0;
            output_addr    <= 0;
            state_addr     <= 0;
            code_addr      <= 0;
            code_low       <= 0;
        end else begin
            if (valid && ready && wr) begin
                case (addr)
                    20: begin
                        if (wdata < CODE_DEPTH) begin
                            queued    <= 1;
                            queued_pc      <= wdata;
                        end else begin
                            error          <= 1;
                        end
                    end
                    24: input_addr <= wdata;
                    28: begin
                        if (input_addr < 64) begin
                            inputs[input_addr[5:0]] <= wdata;
                            input_addr              <= input_addr + 1;
                        end else begin
                            error          <= 2;
                        end
                    end
                    32: output_addr <= wdata;
                    40: code_addr   <= wdata;
                    44: begin
                        if (upload_pc >= CODE_DEPTH) begin
                            error          <= 3;
                        end else begin
                            if (!code_addr[0]) code_low <= wdata;
                            code_addr      <= code_addr + 1;
                        end
                    end
                    48: state_addr <= wdata;
                    52, 80: begin
                        if (state_in_range) state_addr <= state_addr + 1;
                        else error <= 4;
                    end
                    default: error <= 5;
                endcase
            end
            if (valid && ready && !wr && addr == 52 && !state_in_range) error <= 4;

            if (queued && !busy) begin
                fetch_pc       <= queued_pc;
                pre_valid      <= 0;
                exec_valid     <= 0;
                second_half    <= 0;
                vector_address <= 0;
                busy           <= 1;
                queued         <= 0;
                cursor         <= 0;
                reduction      <= 0;
                previous       <= 0;
            end

            bypass_valid   <= execute && !bundle && (op <= LD || op == LD_NEXT || op == MUL16 || op == IN_PORT);

            if (busy) begin
                cycles         <= cycles + 1;

                if (fetch_valid) begin
                    pre_pc         <= fetch_pc;
                    fetch_pc       <= fetch_pc + 1;
                    fetch_cycles   <= fetch_cycles + 1;
                end

                if (flush) begin
                    consumed       <= 0;
                    pre_valid      <= 0;
                    exec_valid     <= 0;
                    busy           <= 0;
                    flushes        <= flushes + 1;
                    if (fault) error <= 6;
                end else if (collision) begin
                    exec_valid     <= 0;
                    memory_stalls  <= memory_stalls + 1;
                end else if (advance) begin
                    pre_valid      <= fetch_valid || split;
                    consumed       <= split ? consumed | grant : 0;
                    if (split) begin
                        conflicts      <= conflicts + 1;
                        memory_stalls  <= memory_stalls + 1;
                    end
                    exec_valid     <= pre_valid;
                    if (pre_valid) begin
                        exec_wide      <= pre_wide;
                        selected       <= grant;
                        partial        <= split;
                        pc             <= pre_pc;
                        if (!split) issued <= issued + 1;
                    end
                end

                if (rf_wait || hold_exec || collision || (advance && split)) stalls <= stalls + 1;

                if (execute) begin
                    exec_cycles    <= exec_cycles + 1;
                    if (!hold_exec && !partial) retired <= retired + 1;
                    if (vector_op) vector_cycles <= vector_cycles + 1;

                    if (bundle) begin
                        active         <= active + $countones(alu_valid);
                        accesses       <= accesses + $countones(mem_valid);
                    end else begin
                        bypass_dest    <= dest;
                        case (op)
                            IN_PORT: bypass_data <= inputs[imm[5:0]];
                            IMM: bypass_data <= imm;
                            LD: bypass_data <= old[imm % PE_COUNT];
                            LD_NEXT: bypass_data <= next_word[imm % PE_COUNT];
                            default: bypass_data <= scalar_result;
                        endcase

                        case (op)
                            IN_PORT, IMM, OUT: begin end
                            LD, LD_NEXT, ST: accesses <= accesses + 1;
                            END_OP: begin
                                busy           <= 0;
                                if (|imm[1:0]) bank <= !bank;
                                if (imm[0]) ticks <= ticks + 1;
                            end

                            PAIR: begin
                                second_half    <= PE_COUNT == 1 && !second_half;
                                active         <= active + (PE_COUNT == 1 ? 1 : 2);
                            end

                            VECTOR: begin
                                active         <= active + (count - cursor < PE_COUNT ? count - cursor : PE_COUNT);
                                accesses       <= accesses + 2 * (count - cursor < PE_COUNT ? count - cursor : PE_COUNT);
                                previous       <= old[PE_COUNT - 1];
                                if (cursor + PE_COUNT >= count) begin
                                    cursor         <= 0;
                                    vector_address <= 0;
                                    reduction      <= 0;
                                end else begin
                                    vector_address <= vector_address + PE_COUNT * stride;
                                    cursor         <= cursor + PE_COUNT;
                                    reduction      <= reduction ^ group_xor;
                                end
                            end
                            default: begin
                                active         <= active + 1;
                            end
                        endcase
                    end
                end
            end
        end
    end

endmodule
