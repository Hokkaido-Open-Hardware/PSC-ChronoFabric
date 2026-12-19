// The issuer holds all operands for SHIFT_ALIGN and ALU_RUN.
// Compare the pipelined PE against the single-cycle PE used by ple.sv.
// From hardware/sim: make -f makefiles/Makefile.tang138k.nextpnr.ple test-alu
module pe_pipeline;
    bit clock, latch_shift;
    logic [5:0] op;
    logic [31:0] a, b, c;
    wire [31:0] expected, actual;

    ple_pe reference_pe (.y(expected), .*);
    ple_pe #(.PIPELINE_SHIFT(1)) pipelined_pe (.y(actual), .*);

    initial begin
        for (int k = 0; k < 64; k++) begin
            op = k[5:0];
            for (int i = 0; i < 4096; i++) begin
                a = $urandom;
                b = $urandom;
                c = $urandom;
                if (i[0]) b = 32'(i[6:1]);
                if (i[4:1] == 0) c = 0;
                if (i[4:1] == 1) b = a;
                if (i == 0) begin
                    a = 32'hffff_ffff;
                    b = 32'hffff_ffff;
                end
                latch_shift = 1;
                #1 clock = 1;
                #1 clock = 0;
                latch_shift = 0;
                #1 clock = 1;
                #1 clock = 0;
                if ($isunknown(actual) || actual !== expected)
                    $fatal(1, "op=%d a=%h b=%h c=%h expected=%h actual=%h",
                           op, a, b, c, expected, actual);
            end
        end
        $display("PASS pipelined PE vs direct PE, 64 opcodes x 4096 cases");
        $finish;
    end
endmodule
