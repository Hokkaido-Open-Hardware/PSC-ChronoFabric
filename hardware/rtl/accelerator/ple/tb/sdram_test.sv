`timescale 1ns/1ps
// 実キャッシュにCPUの単発要求を入力し、外部ライン転送まで検証する。
module sdram_test #(parameter PE_COUNT = 1, parameter WAYS = 0);
    localparam BASE = 32'h0012_0000;
    localparam MMIO = 32'h1000_b000;
    localparam CODE_DEPTH = 1024;
    localparam OUT_BASE = BASE + 'h12b00;
    localparam RAM_END = BASE + 'h12c00;
    reg clock = 0; always #5 clock = ~clock;
    reg reset_n = 0;
    reg cpu_rvalid = 0;
    reg cpu_wvalid = 0;
    reg cpu_rw = 0;
    reg cpu_rw_double = 1'b0;
    reg [2:0] cpu_write_sel = 0;
    reg [31:0] cpu_raddr = 0;
    reg [31:0] cpu_waddr = 0;
    reg [63:0] cpu_data = 0;
    wire cpu_ready;
    wire [63:0] cpu_data_out;
    wire cpu_req_ready;
    reg cpu_cache_clear = 0;
    reg cpu_cache_wb = 0;
    reg sa_valid = 0;
    reg sa_rw = 0;
    reg [31:0] sa_addr = 0;
    reg [31:0] sa_data = 0;
    wire sa_ready;
    wire [31:0] sa_data_out;
    wire sa_req_ready;
    reg mmu_valid = 0;
    reg [31:0] mmu_addr = 0;
    wire mmu_ready;
    wire [31:0] mmu_data_out;
    wire mmu_req_ready;
    wire mmio_valid;
    wire mmio_rw;
    wire [31:0] mmio_addr;
    wire [31:0] mmio_wdata;
    reg mmio_ready = 0;
    reg [31:0] mmio_rdata = 0;
    reg mem_ready = 0;
    reg [255:0] mem_data_in = 0;
    reg mem_req_ready = 1;
    wire mem_valid;
    wire mem_rw;
    wire [31:0] mem_addr;
    wire [255:0] mem_data_out;
    wire cache_hit_pulse;
    wire cache_miss_pulse;

    wire        ple_valid, ple_rw, ple_ready;
    wire [31:0] ple_addr, ple_wdata, ple_rdata;
    wire        ple_mem_valid, ple_mem_rw, ple_mem_ready;
    wire [31:0] ple_mem_addr, ple_mem_wdata, ple_mem_rdata;
    wire [255:0] ple_mem_rline;

    ple_sdram #(
        .PE_COUNT (PE_COUNT),
        .BASE     (BASE)
    ) u_ple (
        .clock     (clock),
        .reset_n   (reset_n),
        .invalidate_l1 (1'b0),
        .valid     (ple_valid),
        .wr        (ple_rw),
        .addr      (ple_addr[7:0]),
        .wdata     (ple_wdata),
        .ready     (ple_ready),
        .rdata     (ple_rdata),
        .mem_valid (ple_mem_valid),
        .mem_write (ple_mem_rw),
        .mem_addr  (ple_mem_addr),
        .mem_wdata (ple_mem_wdata),
        .mem_done  (ple_mem_ready),
        .mem_rdata (ple_mem_rdata),
        .mem_rline (ple_mem_rline)
    );

    // 応答待ち中の全アドレス・書き込みデータの保持とMMIOとの分離を検査。
    reg waiting = 0;
    reg [64:0] held_request;
    always @(posedge clock) begin
        if (waiting && (!ple_valid || held_request !== {ple_rw, ple_addr, ple_wdata}))
            $fatal(1, "PLE request changed before response");
        if (ple_valid && ple_addr[31:8] !== MMIO[31:8]) $fatal(1, "PLE base address lost");
        if (ple_mem_valid && ple_mem_ready && !ple_mem_rw &&
            ple_mem_rdata !== ple_mem_rline[ple_mem_addr[4:2]*32 +: 32])
            $fatal(1, "PLE word and line responses disagree");
        waiting <= ple_valid && !ple_ready;
        held_request <= {ple_rw, ple_addr, ple_wdata};
    end

    cache_dma_controller_io #(
        .PSC_CACHE_IO_2WAY (WAYS),
        .TAGLSB (8),
        .PLE_BASE (MMIO),
        .PLE_RAM_BASE (BASE),
        .PLE_SDRAM_LANES (PE_COUNT)
    ) dut (
        .ple_flush_valid (),
        .ple_flush_done  (1'b0),
        .*
    );

    reg [255:0] memory [0:4095];
    integer delay_count = 0;
    integer writes = 0;
    reg [11:0] line;
    reg [255:0] data;
    reg write_line;
    always @(posedge clock) begin
        mem_ready <= 0;
        if (mmio_valid) $fatal(1, "unexpected external MMIO");
        if (mem_valid) begin
            if (delay_count || mem_addr < BASE || mem_addr >= RAM_END || mem_addr[4:0])
                $fatal(1, "bad SDRAM address %h", mem_addr);
            delay_count <= 3;
            write_line <= mem_rw;
            line <= 12'((mem_addr - BASE) >> 5);
            data <= mem_data_out;
        end else if (delay_count > 0) begin
            delay_count <= delay_count - 1;
            if (delay_count == 1) begin
                mem_ready <= 1;
                if (write_line) begin
                    memory[line] <= data;
                    writes <= writes + 1;
                end else mem_data_in <= memory[line];
            end
        end
    end

    task access_word(input bit write, input [31:0] address, input [31:0] value);
        @(negedge clock);
        while (!cpu_req_ready) @(negedge clock);
        cpu_rw = write;
        cpu_wvalid = write;
        cpu_rvalid = !write;
        cpu_waddr = address;
        cpu_raddr = address;
        cpu_write_sel = 3'b010;
        cpu_data = value;
        @(negedge clock);
        cpu_wvalid = 0;
        cpu_rvalid = 0;
        while (!cpu_ready) @(negedge clock);
        if (!write && cpu_data_out !== {32'd0, value})
            $fatal(1, "address=%h actual=%h expected=%h", address, cpu_data_out, value);
    endtask

    task write_word(input [7:0] off, input [31:0] value);
        access_word(1, MMIO + off, value);
    endtask

    task check(input [7:0] off, input [31:0] value);
        access_word(0, MMIO + off, value);
    endtask

    task emit(input [63:0] word);
        write_word(44, word[31:0]);
        write_word(44, word[63:32]);
    endtask

    initial begin
        repeat (100000) @(posedge clock);
        $fatal(1, "timeout");
    end

    initial begin
        repeat (3) @(negedge clock);
        reset_n = 1;
        check(0, 32'h504c4531);
        check(8, PE_COUNT);
        check(84, CODE_DEPTH);
        check(88, 512);
        check(36, 0);
        // 状態メモリから2ワードを読み出し、加算結果を次状態に保存する。
        write_word(48, 0);
        write_word(52, 19);
        write_word(52, 23);
        emit(64'd35 << 58);                         // LD Q[0] -> t0
        emit((64'd35 << 58) | (64'd1 << 47) | 1);  // LD Q[1] -> t1
        emit((64'd8 << 58) | (64'd31 << 53) | (64'd2 << 47) | (64'd1 << 35));
        emit((64'd36 << 58) | (64'd2 << 41));      // next[0] = sum
        emit((64'd36 << 58) | 1);                  // next[1] = old[0]
        emit((64'd37 << 58) | (64'd2 << 41));
        emit((64'd38 << 58) | 1);

        write_word(20, 0);

        check(36, 42);
        check(56, 1);
        write_word(48, 1);
        check(52, 19);

        write_word(20, 0);

        check(36, 61);
        check(72, 0);


        // キャッシュ経由で命令と状態を直接参照する。
        access_word(0, BASE + 4, 35 << 26);
        access_word(0, BASE + 'h11000, 61);
        access_word(0, BASE + 'h12000, 19);
        access_word(0, OUT_BASE, 61);
        write_word(12, 1);
        write_word(28, 0);
        write_word(28, 1);
        for (integer j = 0; j < 5; j++) write_word(80, j + 100);
        emit((64'd39 << 58) | (64'd4 << 41) | (64'd1 << 16) | 5);
        emit((64'd38 << 58) | 1);
        write_word(20, 0);
        check(36, 104);
        write_word(48, 4);
        check(52, 104);
        check(72, 0);

        // 同じパケットで上書きする前の値を読み出す。
        write_word(12, 1);
        write_word(40, 32'h8000_0000);
        for (integer j = 0; j < PE_COUNT; j++)
            emit((64'd34 << 58) | (64'd31 << 53) | (64'(j) << 46) | (j + 5));
        for (integer j = 0; j < PE_COUNT; j++)
            emit((64'd8 << 58) | (64'd31 << 53) | (64'(j) << 46) | (64'(j) << 38));
        for (integer j = 0; j < PE_COUNT; j++)
            emit((64'd37 << 58) | (64'(j) << 46) | (64'(j) << 38));
        emit((64'd38 << 58) | 1);
        for (integer j = 1; j < PE_COUNT; j++) emit(64'd63 << 58);
        write_word(20, 0);
        for (integer j = 0; j < PE_COUNT; j++) begin
            write_word(32, j);
            check(36, 10 + j);
        end
        check(72, 0);
        check(56, 1);
        // PAIRの後半は1 PEなら先の書き戻し、複数PEなら同一時点の入力を使う。
        write_word(12, 1);
        write_word(24, 63);
        write_word(28, 7);
        emit({6'd43, 5'd31, 6'd0, 15'd0, 32'd63});
        emit({6'd34, 5'd31, 6'd1, 15'd0, 32'd3});
        emit({6'd40, 6'd8, 5'd31, 6'd1, 6'd0, 6'd0,
                     6'd8, 5'd31, 6'd2, 6'd1, 6'd1});
        emit({6'd37, 5'd31, 6'd0, 6'd2, 41'd0});
        emit((64'd38 << 58) | 1);
        write_word(20, 0);
        write_word(20, 0);
        check(36, PE_COUNT == 1 ? 28 : 6);
        check(56, 2);
        check(72, 0);

        // BEXT consumes A and C. Prime the output line before the PLE replaces it.
        write_word(12, 1);
        emit({6'd34, 5'd31, 6'd0, 15'd0, 32'h1234_5678});
        emit({6'd34, 5'd31, 6'd1, 15'd0, 32'h44});
        emit({6'd22, 5'd31, 6'd2, 6'd0, 6'd0, 6'd1, 29'd0});
        emit({6'd37, 5'd31, 6'd0, 6'd2, 41'd0});
        emit((64'd38 << 58) | 1);
        access_word(0, OUT_BASE, 0);
        write_word(20, 0);
        check(36, 7);
        access_word(0, OUT_BASE, 7);
        check(72, 0);

        // A vector ALU operation that consumes C still reads it for each lane.
        write_word(12, 1);
        write_word(28, 1);
        write_word(28, 0);
        for (integer j = 0; j < 5; j++) write_word(52, j + 100);
        emit({6'd34, 5'd31, 6'd0, 15'd0, 32'd1});
        emit((64'd39 << 58) | (64'd19 << 41) | (64'd1 << 16) | 5);
        emit((64'd38 << 58) | 1);
        write_word(20, 0);
        check(36, 1); // 0x00010000 XOR 100..103, folded to 16 bits.
        write_word(48, 0);
        check(52, 32'h0001_0000);
        write_word(48, 4);
        check(52, 103);
        check(72, 0);

        if (PE_COUNT == 8) begin
            // A fault in the second cache line must prevent the first line's OUT.
            write_word(12, 1);
            write_word(28, 55);
            write_word(40, 32'h8000_0000);
            for (integer j = 0; j < PE_COUNT; j++) begin
                case (j)
                    0: emit((64'd37 << 58) | (64'h80 << 38));
                    4: emit(64'd60 << 58);
                    default: emit(64'd63 << 58);
                endcase
            end
            write_word(20, 0);
            check(36, 0);
            check(72, 6);
        end

        // 不正な状態番地が予約範囲外の書き込みに化けないこと。
        write_word(12, 1);
        emit((64'd36 << 58) | 512);
        write_word(20, 0);
        check(36, 0);
        check(72, 6);

        // Cross the old PC boundary, then start at the final legal row.
        write_word(12, 1);
        write_word(40, 2 * 511);
        emit((64'd34 << 58) | (64'd31 << 53) | 32'h1357_9bdf);
        emit(64'd37 << 58);
        emit((64'd38 << 58) | 1);
        write_word(20, 511);
        check(36, 32'h1357_9bdf);
        check(56, 1);
        check(72, 0);
        write_word(40, 2 * (CODE_DEPTH - 1));
        emit((64'd38 << 58) | 1);
        write_word(20, CODE_DEPTH - 1);
        check(36, 32'h1357_9bdf);
        check(56, 2);
        write_word(20, CODE_DEPTH);
        check(72, 1);
        write_word(40, 2 * (CODE_DEPTH - 1));
        emit(64'd34 << 58);  // A non-END at the last row must fault before wrapping.
        write_word(20, CODE_DEPTH - 1);
        check(36, 32'h1357_9bdf);
        check(72, 6);

        // 短縮したアドレスカウンタが最終番地の次で先頭へ戻らないこと。
        write_word(12, 1);
        write_word(24, 63);
        write_word(28, 7);
        check(72, 0);
        write_word(28, 9);
        check(72, 2);
        write_word(48, 511);
        write_word(52, 17);
        write_word(52, 18);
        check(72, 4);
        write_word(40, 32'h8000_0000 + 2 * CODE_DEPTH * PE_COUNT - 2);
        emit(64'h01234567_89abcdef);
        access_word(0, BASE + 8 * CODE_DEPTH * PE_COUNT - 4, 32'h01234567);
        emit(64'hdeadbeef_87654321);
        check(72, 3);
        write_word(12, 1);
        write_word(40, 32'hffff_0000);
        emit(64'hdeadbeef_87654321);
        check(72, 3);

        // Out-of-range reads must not fetch the aliased state word from SDRAM.
        write_word(12, 1);
        write_word(48, 0);
        write_word(52, 32'h1122_3344);
        write_word(48, 511);
        write_word(52, 32'h5566_7788);
        check(52, 0);  // A write to the last word advances the cursor to 512.
        check(72, 4);
        write_word(12, 1);
        write_word(48, 32'hffff_ffff);
        check(52, 0);
        check(72, 4);
        write_word(48, 511);
        check(52, 32'h5566_7788);
        write_word(48, 0);
        check(52, 32'h1122_3344);

        // Changing the active width leaves the physical instruction layout intact.
        check(140, 1);
        for (integer width = 1; width <= PE_COUNT; width = width * 2) begin
            write_word(12, 1);
            check(136, PE_COUNT);
            write_word(136, width);
            check(136, width);
            write_word(28, 0);
            write_word(28, 0);
            for (integer j = 0; j < 13; j++)
                write_word(52, 100 + j);
            emit((64'd39 << 58) | (64'd4 << 41) | (64'd1 << 16) | 13);
            emit((64'd38 << 58) | 1);
            write_word(20, 0);
            for (integer j = 0; j < 13; j++) begin
                write_word(48, j);
                check(52, ~(32'd100 + j));
            end
            check(124, (13 + width - 1) / width);
            check(72, 0);
        end
        write_word(12, 1);
        write_word(136, 3);
        check(72, 5);
        check(136, PE_COUNT);
        if (PE_COUNT > 1) begin
            write_word(12, 1);
            write_word(136, 1);
            write_word(40, 32'h8000_0000);
            for (integer j = 0; j < PE_COUNT; j++)
                emit((j == 1 ? 64'd34 : 64'd63) << 58);
            write_word(20, 0);
            check(36, 0);
            check(72, 6);
        end
        write_word(12, 1);
        check(136, PE_COUNT);

        // CPUから書いた値をクリア前にSDRAMへ退避し、再充填して照合する。
        access_word(1, OUT_BASE, 32'h87654321);
        @(negedge clock);
        cpu_cache_clear = 1;
        @(negedge clock);
        cpu_cache_clear = 0;
        wait (!cpu_req_ready);
        wait (cpu_req_ready);
        if (memory[(OUT_BASE - BASE) >> 5][31:0] !== 32'h87654321) $fatal(1, "clear lost dirty line");
        write_word(32, 0);
        check(36, 32'h87654321);
        if (writes == 0) $fatal(1, "missing dirty evictions");
        $display("PASS SDRAM PE=%0d ways=%0d writes=%0d", PE_COUNT, WAYS+1, writes);
        $finish;
    end
endmodule
