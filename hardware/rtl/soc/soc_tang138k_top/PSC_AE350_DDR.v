`timescale 1ns/1ps

// The AE350 wrapper forwards DDR_CLK to DDR_HCLK. Both buses use the
// DDR3 IP user clock. Each AHB beat (including SEQ/WRAP) supplies its own
// address. Stall its data phase until the entire AXI response has arrived.
module PSC_AE350_DDR #(
    parameter integer DDR_ADDR_BITS = 24
)(
    input wire clk, reset_n,
    input wire [31:0] haddr,
    input wire [1:0] htrans,
    input wire [2:0] hsize,
    input wire hwrite,
    input wire [63:0] hwdata,
    output wire [63:0] hrdata,
    output wire hready, hresp,

    output wire [31:0] axi_addr,
    output wire [7:0] axi_len,
    output wire awvalid,
    input wire awready,
    output wire [31:0] wdata,
    output wire [3:0] wstrb,
    output wire wlast, wvalid,
    input wire wready,
    input wire [1:0] bresp,
    input wire bvalid,
    output wire bready,
    output wire arvalid,
    input wire arready,
    input wire [31:0] rdata,
    input wire [1:0] rresp,
    input wire rlast, rvalid,
    output wire rready
);
    localparam IDLE=0, WRITE=1, RESP=2, READ_ADDR=3, READ=4, ERROR=5, DONE=6;
    reg [2:0] state;
    reg [31:0] address;
    reg [2:0] size;
    reg second, aw_sent, data_sent, failed;
    reg [31:0] lo, hi;

    wire invalid = |(haddr >> DDR_ADDR_BITS) || hsize > 3 ||
                   (hsize == 1 && haddr[0]) ||
                   (hsize == 2 && |haddr[1:0]) ||
                   (hsize == 3 && |haddr[2:0]);
    wire pair = size == 3;
    wire upper = pair ? second : address[2];
    assign axi_addr = {address[31:2], 2'b00};
    assign axi_len = {7'b0, pair};
    assign awvalid = state == WRITE && !aw_sent;
    assign wvalid = state == WRITE && !data_sent;
    // AHB holds the write data stable while HREADY is low.
    assign wdata = upper ? hwdata[63:32] : hwdata[31:0];
    assign wstrb = size == 0 ? (4'b0001 << address[1:0]) :
                   size == 1 ? (4'b0011 << address[1:0]) : 4'b1111;
    assign wlast = !pair || second;
    assign bready = state == RESP;
    assign arvalid = state == READ_ADDR;
    assign rready = state == READ;
    assign hrdata = {hi, lo};
    assign hready = state == IDLE || state == DONE;
    assign hresp = state == ERROR || (state == DONE && failed);

    always @(posedge clk or negedge reset_n) begin
        if (!reset_n) begin
            state <= IDLE;
            address <= 0;
            size <= 0;
            second <= 0;
            failed <= 0;
            aw_sent <= 0;
            data_sent <= 0;
            lo <= 0;
            hi <= 0;
        end else case (state)
            IDLE, DONE: begin
                failed <= 0;
                aw_sent <= 0;
                data_sent <= 0;
                second <= 0;
                if (!htrans[1]) state <= IDLE;
                else begin
                    address <= haddr;
                    size <= hsize;
                    state <= invalid ? ERROR : hwrite ? WRITE : READ_ADDR;
                end
            end
            WRITE: begin
                if (awvalid && awready) aw_sent <= 1;
                if (wvalid && wready) begin
                    if (wlast) data_sent <= 1;
                    else second <= 1;
                end
                if ((aw_sent || awready) && (data_sent || (wready && wlast)))
                    state <= RESP;
            end
            RESP: if (bvalid) state <= bresp[1] ? ERROR : DONE;
            READ_ADDR: if (arready) state <= READ;
            READ: if (rvalid) begin
                if (upper) hi <= rdata;
                else lo <= rdata;
                second <= 1;
                if (rresp[1] || (rlast != (!pair || second))) failed <= 1;
                if (rlast) state <= (failed || rresp[1] || (pair && !second)) ? ERROR : DONE;
            end
            // AHB ERROR must span two cycles, first stalled then ready.
            ERROR: begin failed <= 1; state <= DONE; end
            default: state <= IDLE;
        endcase
    end
endmodule
