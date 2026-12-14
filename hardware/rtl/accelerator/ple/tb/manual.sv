module manual;

    reg         clock   = 0;
    reg         reset_n = 0;
    reg         valid   = 0;
    reg         wr      = 0;
    reg  [7:0]  addr    = 0;
    reg  [31:0] wdata   = 0;
    wire        ready;
    wire [31:0] rdata;

    always #1 clock = !clock;

    ple dut (
        .clock   (clock),
        .reset_n (reset_n),
        .valid   (valid),
        .wr      (wr),
        .addr    (addr),
        .wdata   (wdata),
        .ready   (ready),
        .rdata   (rdata)
    );

    task write_word(input [7:0] off, input [31:0] data);
        @(negedge clock);
        addr  = off;
        wdata = data;
        wr    = 1;
        valid = 1;

        @(posedge clock);
        if (!ready) $fatal;

        @(negedge clock);
        valid = 0;
        wr    = 0;
    endtask

    task emit(input [63:0] word);
        write_word(44, word[31:0]);
        write_word(44, word[63:32]);
    endtask

    task check(input [7:0] off, input [31:0] expected);
        @(negedge clock);
        addr  = off;
        valid = 1;

        @(posedge clock);
        while (!ready) @(posedge clock);
        if (rdata !== expected) begin
            $fatal(1, "reg %d got %h expected %h", off, rdata, expected);
        end

        @(negedge clock);
        valid = 0;
    endtask

    initial begin
        repeat (2) @(negedge clock);
        reset_n = 1;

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
        repeat (32) @(posedge clock);
        check(36, 42);
        check(56, 1);
        write_word(48, 1);
        check(52, 19);

        write_word(20, 0);
        repeat (32) @(posedge clock);
        check(36, 61);
        check(72, 0);

        // 1 PEのPAIR後半は前半の結果を使用する。直後の命令でも転送を確認する。
        write_word(12, 1);
        write_word(24, 63);
        write_word(28, 7);
        emit({6'd43, 5'd31, 6'd0, 15'd0, 32'd63});  // t0 = input[63]
        emit({6'd40, 6'd8, 5'd31, 6'd1, 6'd0, 6'd0,
                     6'd8, 5'd31, 6'd2, 6'd1, 6'd1});
        emit({6'd37, 5'd31, 6'd3, 6'd2, 41'd0});
        emit(64'd38 << 58);
        write_word(32, 3);
        write_word(20, 0);
        check(36, 28);
        check(72, 0);
        check(100, 5);

        // パケット形式の最上位レジスタと、3番目のオペランドへの転送。
        write_word(12, 1);
        write_word(40, 32'h8000_0000);
        emit({6'd34, 5'd31, 7'd127, 14'd0, 32'd1});
        emit({6'd19, 5'd31, 7'd126, 8'd127, 8'd191, 8'd127, 22'd0});
        emit({6'd37, 5'd31, 7'd63, 8'd126, 38'd0});
        emit(64'd38 << 58);
        write_word(32, 63);
        write_word(20, 0);
        check(36, 7);
        check(72, 0);
        check(100, 4);

        $display("manual PASS");
        $finish;
    end

endmodule
