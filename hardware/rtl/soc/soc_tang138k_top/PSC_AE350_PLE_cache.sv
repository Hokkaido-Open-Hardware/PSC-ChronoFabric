`timescale 1ns/1ps

// Single synchronous 256-bit port for Gowin block RAM. The PLE holds
// requests until completion. A bundle is serviced one distinct word at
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
    // IDLE snapshots the requests. No BSRAM address or write enable
    // depends combinationally on the engine or on the returning AXI bus.
    typedef enum logic [4:0] {
        INIT, IDLE, SELECT_LINE, MATCH, ACCESS, TAG_READ, LOOKUP, MERGE, COMMIT, RESPONSE,
        WRITE_REQ, WRITE_WAIT, READ_REQ, READ_WAIT, FILL,
        SCAN, CHECK_DIRTY, INVALIDATE, DONE
    } state_t;
    state_t state;
    reg [N-1:0] cursor, request_index;
    reg sweeping, scalar, writing, whole;
    reg [18:0] line;
    reg [PE_COUNT-1:0] active, grant, match;
    reg [21:0] address [0:PE_COUNT-1];
    reg [31:0] payload [0:PE_COUNT-1];
    reg [21:0] single_addr;
    reg [255:0] single_data, refill;
    wire [T-1:0] tag = line[18:N];
    wire [N-1:0] index = sweeping ? cursor : request_index;

    // Select the lowest pending lane, then broadcast to all requesters of the same word.
    wire [PE_COUNT-1:0] first = lane_valid & (~lane_valid + 1'b1);
    reg [21:0] selected;
    reg [2:0] word_index;
    always @* begin
        selected = scalar ? single_addr : 22'b0;
        for (integer i=0; i<PE_COUNT; i++)
            selected = selected | ({22{grant[i]}} & address[i]);
    end
    always @(posedge clock) begin
        if (state == IDLE) begin
            scalar <= valid;
            writing <= valid ? write : lane_write;
            whole <= valid && write && line_write;
            single_addr <= addr[23:2];
            single_data <= line_write ? wline : {8{wdata}};
            grant <= valid ? '0 : first;
            active <= valid ? '0 : lane_valid;
            for (integer i=0; i<PE_COUNT; i++) begin
                address[i] <= lane_addr[32*i+2 +: 22];
                payload[i] <= lane_wdata[32*i +: 32];
            end
        end
        if (state == SELECT_LINE) {line,word_index} <= selected;
        if (state == MATCH) begin
            request_index <= line[N-1:0] ^ N'(tag);
            for (integer i=0; i<PE_COUNT; i++)
                match[i] <= active[i] && address[i] == {line,word_index};
        end
        if (state == READ_WAIT && axi_ready) refill <= axi_rdata;
    end

    reg [T+1:0] meta [0:LINES-1];
    reg [T+1:0] entry;
    reg hit, dirty;
    always @(posedge clock) begin
        hit <= entry[T+1] && entry[T-1:0] == tag;
        dirty <= entry[T];
    end
    wire store = state == COMMIT && writing;
    wire fill = state == FILL;
    wire invalidate = state == INIT || state == INVALIDATE;
    wire reading = state == ACCESS || state == SCAN;
    always @(posedge clock) begin
        if (invalidate || fill || store)
            meta[index] <= invalidate ? '0 : {1'b1, store, tag};
        else if (reading) entry <= meta[index];
    end

    assign ready = scalar && state == RESPONSE;
    assign lane_ready = state == RESPONSE ? match : '0;
    reg [31:0] single_result;
    always @(posedge clock)
        single_result <= rline[32*word_index +: 32];
    assign rdata = single_result;
    assign lane_rdata = {PE_COUNT{single_result}};

    // Resolve coincident stores once, before distributing a single
    // write word to the banks. No per-bank lane crossbar is needed.
    reg [PE_COUNT-1:0] winner;
    reg [31:0] merged, lane_data;
    always @* begin
        merged = 0;
        for (integer i=0; i<PE_COUNT; i++)
            merged = merged | ({32{winner[i]}} & payload[i]);
    end
    always @(posedge clock) begin
        for (integer i=0; i<PE_COUNT; i++)
            winner[i] <= match[i] && !(|(match >> (i+1)));
        lane_data <= merged;
    end
    for (genvar b=0; b<8; b++) begin : banks
        (* ram_style = "block" *) reg [31:0] words [0:LINES-1];
        // Register each BSRAM output locally during TAG_READ. The wide
        // lane mux then uses only FF outputs during LOOKUP.
        reg [31:0] ram_q, q, data;
        reg enable;
        always @(posedge clock) begin
            enable <= whole || word_index == b;
            data <= scalar ? single_data[b*32 +: 32] : lane_data;
            if (fill || (store && enable))
                words[index] <= fill ? refill[32*b +: 32] : data;
            else if (reading) ram_q <= words[index];
            q <= ram_q;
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
            end else if (valid || |lane_valid) state <= SELECT_LINE;
            SELECT_LINE: state <= MATCH;
            MATCH: state <= ACCESS;
            ACCESS: state <= TAG_READ;
            TAG_READ: state <= LOOKUP;
            // A full-line store needs no refill. Preserve a dirty victim
            // before installing the new tag and all eight words together.
            LOOKUP: if (hit || (whole && !dirty)) state <= writing ? MERGE : RESPONSE;
                    else state <= dirty ? WRITE_REQ : READ_REQ;
            MERGE: state <= COMMIT;
            COMMIT: state <= RESPONSE;
            RESPONSE: state <= IDLE;
            WRITE_REQ: state <= WRITE_WAIT;
            WRITE_WAIT: if (axi_ready) state <= sweeping ? INVALIDATE : whole ? MERGE : READ_REQ;
            READ_REQ: state <= READ_WAIT;
            READ_WAIT: if (axi_ready) state <= FILL;
            FILL: state <= ACCESS;
            SCAN: state <= CHECK_DIRTY;
            CHECK_DIRTY: state <= entry[T] ? WRITE_REQ : INVALIDATE;
            DONE: state <= IDLE;
            default: state <= IDLE;
        endcase
    end
endmodule
