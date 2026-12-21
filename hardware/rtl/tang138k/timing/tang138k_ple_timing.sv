// Timing harness only. Shift in the two buses so that every bit is
// controllable without requiring a package pin for each data bit.
module tang138k_ple_timing #(
    parameter integer PLE_PE_COUNT = 8,
    parameter integer PLE_L1_ROWS = 0,
    parameter integer PLE_CACHE_KIB = 64
) (
    input wire clock, reset_n, serial_in,
    output reg observed
);
    reg [299:0] stimulus;
    wire valid, wr, axi_ready, ready, irq, axi_valid, axi_write;
    wire [8:0] addr;
    wire [31:0] wdata, rdata, axi_addr;
    wire [255:0] axi_rdata, axi_wdata;
    reg [10:0] parity;

    assign {valid, wr, addr, wdata, axi_ready, axi_rdata} = stimulus;
    always @(posedge clock) begin
        stimulus <= {stimulus[298:0], serial_in};
        parity[10:8] <= {^rdata, ^axi_addr, ready ^ irq ^ axi_valid ^ axi_write};
        observed <= ^parity;
    end
    for (genvar i = 0; i < 8; i++) begin : observe
        always @(posedge clock)
            parity[i] <= ^axi_wdata[32*i +: 32];
    end

    PSC_AE350_PLE #(
        .PE_COUNT(PLE_PE_COUNT), .L1_ROWS(PLE_L1_ROWS), .CACHE_KIB(PLE_CACHE_KIB)
    ) u_ple (
        .clock, .reset_n, .valid, .wr, .addr, .wdata, .ready, .irq, .rdata,
        .axi_valid, .axi_write, .axi_addr, .axi_wdata, .axi_ready, .axi_rdata
    );
endmodule
