// CPUの1クロック要求をPLEの応答まで保持する。
module ple_bus #(
    parameter PE_COUNT    = 1,
    parameter CODE_DEPTH  = 512,
    parameter STATE_DEPTH = 512,
    parameter BANKED_RF   = 0
)(
    input  wire        clock,
    input  wire        reset_n,

    input  wire        valid,
    input  wire        wr,
    input  wire [7:0]  addr,
    input  wire [31:0] wdata,
    output wire        ready,
    output wire [31:0] rdata,
    output wire        response_write
);

    reg        pending;
    reg        saved_wr;
    reg [7:0]  saved_addr;
    reg [31:0] saved_data;

    assign response_write = pending ? saved_wr : wr;

    ple #(
        .PE_COUNT    (PE_COUNT),
        .CODE_DEPTH  (CODE_DEPTH),
        .STATE_DEPTH (STATE_DEPTH),
        .BANKED_RF   (BANKED_RF)
    ) core (
        .clock   (clock),
        .reset_n (reset_n),
        .valid   (valid || pending),
        .wr      (response_write),
        .addr    (pending ? saved_addr : addr),
        .wdata   (pending ? saved_data : wdata),
        .ready   (ready),
        .rdata   (rdata)
    );

    always @(posedge clock) begin
        if (!reset_n || ready) begin
            pending <= 1'b0;
        end else if (valid && !pending) begin
            pending    <= 1'b1;
            saved_wr   <= wr;
            saved_addr <= addr;
            saved_data <= wdata;
        end
    end

endmodule
