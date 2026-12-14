// 同じプログラムを並列版と4バンク版で実行し、完了後の内容を比較する。
module banked;
    bit clock, reset_n, valid, wr;
    reg [7:0] addr;
    reg [31:0] wdata;
    wire ready, ref_ready;
    wire [31:0] rdata, ref_data;
    always #1 clock = !clock;

    ple #(.PE_COUNT(2)) baseline (.ready(ref_ready), .rdata(ref_data), .*);
    ple #(.PE_COUNT(2), .BANKED_RF(1)) dut (.*);

    task put(input [7:0] offset, input [31:0] value);
        @(negedge clock);
        valid = 1;
        wr = 1;
        addr = offset;
        wdata = value;
        @(posedge clock);
        if (!ready || !ref_ready) $fatal(1, "MMIO busy");
        @(negedge clock);
        valid = 0;
        wr = 0;
    endtask

    task emit(input [63:0] word);
        put(44, word[31:0]);
        put(44, word[63:32]);
    endtask

    function automatic [63:0] slot(input [5:0] op, input [6:0] dst,
                                   input [7:0] a, b, c);
        slot = {op, 5'd31, dst, a, b, c, 22'd0};
    endfunction

    wire [31:0] mem [0:255];
    for (genvar i = 0; i < 256; i++) begin : observe
        assign mem[i] = dut.banked_port.registers[i%4].ram[i/4];
    end

    integer reads = 0, writes = 0;
    always @(posedge clock) begin
        if (dut.rf_wait && dut.banked_port.reading) reads++;
        if (dut.rf_wait && !dut.banked_port.reading) writes++;
    end

    initial begin
        repeat (2) @(negedge clock);
        reset_n = 1;
        for (integer j = 0; j < 64; j++) put(28, j + 1);
        for (integer j = 0; j < 16; j++) put(52, j + 10);
        put(40, 32'h80000000);
        for (integer j = 0; j < 128; j++) emit(slot(34, j, 0, 0, 0) | $urandom);
        // 同一バンクのLD、WAR、同一番地の共有、書き込みの競合
        emit(slot(35, 0, 0, 0, 0));
        emit(slot(35, 4, 0, 0, 0) | 2);
        emit(slot(8, 0, 0, 4, 0));
        emit(slot(8, 4, 0, 0, 0));
        emit(slot(36, 0, 0, 0, 0));
        emit(slot(36, 0, 4, 0, 0) | 2);
        emit(slot(42, 0, 0, 0, 0));
        emit(slot(42, 4, 0, 0, 0) | 2);
        for (integer j = 0; j < 300; j++) begin
            emit(slot(j % 34, j % 64, $urandom, $urandom, $urandom));
            emit(slot((j+7) % 34, 64 + (j*3) % 64, $urandom, $urandom, $urandom));
        end
        for (integer j = 0; j < 64; j++) emit(slot(37, j, j, 0, 0));
        emit(64'd38 << 58 | 1);
        emit(64'd63 << 58);
        put(20, 0);
        repeat (5000) @(negedge clock);
        if (dut.busy || baseline.busy || dut.error || baseline.error ||
            dut.ticks != 1 || dut.retired != baseline.retired || !writes || !reads) $fatal;
        if (dut.lane[0].ram_b[0] !== 22 || dut.lane[0].ram_b[1] !== 20) $fatal;
        for (integer j = 0; j < 128; j++)
            if (mem[j] !== baseline.temps[j]) $fatal(1, "R%0d mismatch", j);
        for (integer j = 0; j < 64; j++)
            if (mem[192+j] !== baseline.multi_port.outputs[j]) $fatal(1, "OUT%0d mismatch", j);
        $display("PASS baseline=%0d banked=%0d read=%0d write_retry=%0d",
                 baseline.cycles, dut.cycles, reads, writes);
        $finish;
    end
endmodule
