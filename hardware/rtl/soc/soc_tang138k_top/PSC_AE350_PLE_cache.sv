`timescale 1ns/1ps

// Single synchronous 256-bit port for Gowin block RAM. The PLE holds
// requests until completion. A bundle is serviced one distinct line at
// a time, including broadcasts to lanes reading the same word.
module PSC_AE350_PLE_cache #(
    parameter integer CACHE_KIB = 64,
    parameter integer PE_COUNT = 8
) (
    input wire clock, reset_n,
    input wire valid, write, line_write,
    input wire [31:0] addr, wdata,
    input wire [255:0] wline,
    output wire ready,
    output wire [31:0] rdata,
    output wire [255:0] rline,
    input wire [PE_COUNT-1:0] lane_valid,
    input wire lane_write,
    input wire [32*PE_COUNT-1:0] lane_addr, lane_wdata,
    output wire [PE_COUNT-1:0] lane_ready,
    output wire [32*PE_COUNT-1:0] lane_rdata,
    input wire flush,
    output wire flush_done,
    output wire axi_valid, axi_write,
    output wire [31:0] axi_addr,
    output wire [255:0] axi_wdata,
    input wire axi_ready,
    input wire [255:0] axi_rdata
);
    localparam integer LINES = CACHE_KIB * 32;
    localparam integer N = $clog2(LINES);
    // Store absolute DDR3 line numbers. Fold high bits into the index
    // so code and data separated by 64 KiB can be resident together.
    localparam integer T = 19 - N;
    typedef enum logic [3:0] {
        INIT, IDLE, LOOKUP, WRITE_REQ, WRITE_WAIT, READ_REQ, READ_WAIT,
        SCAN, CHECK_DIRTY, INVALIDATE, DONE
    } state_t;
    state_t state;
    reg [N-1:0] cursor;
    reg sweeping;
    reg [18:0] line;
    always @* begin
        line = addr[23:5];
        if (!valid)
            for (integer i = PE_COUNT-1; i >= 0; i = i-1)
                if (lane_valid[i]) line = lane_addr[32*i+5 +: 19];
    end
    wire [T-1:0] tag = line[18:N];
    wire [N-1:0] index = sweeping ? cursor : line[N-1:0] ^ N'(tag);
    reg [T+1:0] meta [0:LINES-1];
    reg [T+1:0] entry;
    wire hit = entry[T+1] && entry[T-1:0] == tag;
    wire dirty = entry[T];
    wire complete = state == LOOKUP && hit;
    wire store = complete && (valid ? write : lane_write);
    wire fill = state == READ_WAIT && axi_ready;
    wire invalidate = state == INIT || state == INVALIDATE;
    wire reading = state == IDLE || state == SCAN;
    always @(posedge clock) begin
        if (invalidate || fill || store)
            meta[index] <= invalidate ? '0 : {1'b1, store, tag};
        else if (reading) entry <= meta[index];
    end

    assign ready = valid && complete;
    assign rdata = rline[32*addr[4:2] +: 32];
    for (genvar i=0; i<PE_COUNT; i++) begin : lanes
        assign lane_ready[i] = complete && !valid && lane_valid[i] &&
                               lane_addr[32*i+5 +: 19] == line;
        assign lane_rdata[32*i +: 32] = rline[32*lane_addr[32*i+2 +: 3] +: 32];
    end

    for (genvar b=0; b<8; b++) begin : banks
        (* ram_style = "block" *) reg [31:0] words [0:LINES-1];
        reg [31:0] q, data;
        reg enable;
        always @* begin
            enable = valid && (line_write || addr[4:2] == b);
            data = line_write ? wline[32*b +: 32] : wdata;
            for (integer i=0; i<PE_COUNT; i++) begin
                if (lane_ready[i] && lane_addr[32*i+2 +: 3] == b) begin
                    enable = 1;
                    data = lane_wdata[32*i +: 32];
                end
            end
        end
        always @(posedge clock) begin
            if (fill || (store && enable))
                words[index] <= fill ? axi_rdata[32*b +: 32] : data;
            else if (reading) q <= words[index];
        end
        assign rline[32*b +: 32] = q;
    end

    wire [T-1:0] old_tag = entry[T-1:0];
    assign axi_valid = state == READ_REQ || state == WRITE_REQ;
    assign axi_write = state == WRITE_REQ || state == WRITE_WAIT;
    assign axi_addr = {8'b0, axi_write ? {old_tag, index ^ N'(old_tag)} : line, 5'b0};
    assign axi_wdata = rline;
    assign flush_done = state == DONE;

    always @(posedge clock) begin
        if (!reset_n) begin
            state <= INIT;
            cursor <= 0;
            sweeping <= 1;
        end else case (state)
            INIT, INVALIDATE: begin
                cursor <= cursor + 1'b1;
                if (&cursor) begin
                    sweeping <= 0;
                    state <= state == INIT ? IDLE : DONE;
                end else if (state == INVALIDATE) state <= SCAN;
            end
            IDLE: if (flush) begin
                sweeping <= 1;
                cursor <= 0;
                state <= SCAN;
            end else if (valid || |lane_valid) state <= LOOKUP;
            LOOKUP: if (hit) state <= IDLE;
                    else state <= dirty ? WRITE_REQ : READ_REQ;
            WRITE_REQ: state <= WRITE_WAIT;
            WRITE_WAIT: if (axi_ready) state <= sweeping ? INVALIDATE : READ_REQ;
            READ_REQ: state <= READ_WAIT;
            READ_WAIT: if (axi_ready) state <= IDLE;
            SCAN: state <= CHECK_DIRTY;
            CHECK_DIRTY: state <= dirty ? WRITE_REQ : INVALIDATE;
            DONE: state <= IDLE;
            default: state <= IDLE;
        endcase
    end
endmodule
