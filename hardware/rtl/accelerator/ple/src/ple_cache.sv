`timescale 1ns/1ps

// Private, write-back cache for the PLE-owned SDRAM region. The narrow RAM
// keeps ordinary operand hits independent of the line transfer datapath.
module ple_cache #(
    parameter integer CACHE_KIB = 4,
    parameter [31:0]  BASE      = 32'h0012_0000,
    parameter TILE_DMA = 1'b0
) (
    input  wire         clock,
    input  wire         reset_n,
    input  wire         valid,
    input  wire         write,
    input  wire         line_read,
    input  wire [31:0]  addr,
    input  wire [31:0]  wdata,
    output wire         ready,
    output wire [31:0]  rdata,
    output wire [255:0] rline,
    input  wire         flush,
    output wire         flush_done,
    output wire         axi_valid,
    output wire         axi_write,
    output wire [31:0]  axi_addr,
    output wire [255:0] axi_wdata,
    input  wire         axi_ready,
    input  wire [255:0] axi_rdata
);
    localparam integer LINE_COUNT = CACHE_KIB * 32;
    localparam integer INDEX_BITS = $clog2(LINE_COUNT);
    localparam integer TAG_LOW = INDEX_BITS + 5;
    // The tile DMA can also use the window above the legacy scratch area.
    localparam integer OFFSET_BITS = TILE_DMA ? 20 : 17;
    localparam integer TAG_BITS = OFFSET_BITS - TAG_LOW;
    typedef enum logic [3:0] {
        IDLE, LOOKUP, GATHER_FIRST, GATHER_NEXT, GATHER_LAST,
        WRITE_REQUEST, WRITE_WAIT, READ_REQUEST, READ_WAIT, FILL,
        RESPONSE, SWEEP, FLUSH_RESPONSE
    } state_t;
    state_t state;

    (* ram_style = "block" *) reg [31:0] words [0:LINE_COUNT*8-1];
    reg [TAG_BITS-1:0] tags [0:LINE_COUNT-1];
    reg [LINE_COUNT-1:0] valid_lines, dirty_lines;
    reg [INDEX_BITS-1:0] sweep_index;
    reg [OFFSET_BITS-1:0] request_offset;
    reg [31:0] request_data;
    reg request_write, request_line, sweeping, gather_for_write;
    reg [TAG_BITS-1:0] stored_tag;
    reg stored_valid, stored_dirty;
    reg [2:0] beat;
    reg [31:0] ram_q, refill_q;
    reg response_from_fill;
    reg [255:0] line_buffer;

    wire [OFFSET_BITS-1:0] offset = OFFSET_BITS'(addr - BASE);
    wire [INDEX_BITS-1:0] incoming_index = offset[TAG_LOW-1:5];
    wire [INDEX_BITS-1:0] request_index = request_offset[TAG_LOW-1:5];
    wire [INDEX_BITS-1:0] index = sweeping ? sweep_index : request_index;
    wire [2:0] request_word = request_offset[4:2];
    wire hit = stored_valid && stored_tag == request_offset[OFFSET_BITS-1:TAG_LOW];
    wire gather = state == GATHER_FIRST || state == GATHER_NEXT;
    wire accept = state == IDLE && valid && !flush;
    wire read_word = accept && !write && !line_read;
    wire write_word = state == LOOKUP && hit && request_write;
    wire fill_word = state == FILL;
    wire ram_write = write_word || fill_word;
    wire [INDEX_BITS+2:0] read_address = read_word ? {incoming_index, offset[4:2]} : {index, beat};
    wire [INDEX_BITS+2:0] write_address = {index, fill_word ? beat : request_word};
    wire [INDEX_BITS+2:0] ram_address = ram_write ? write_address : read_address;
    wire [31:0] write_data = fill_word && !(request_write && beat == request_word) ?
                             line_buffer[31:0] : request_data;
    wire [OFFSET_BITS-1:0] axi_offset = axi_write ? {stored_tag, index, 5'b0} :
                                         {request_offset[OFFSET_BITS-1:5], 5'b0};

    assign ready = state == RESPONSE || (state == LOOKUP && hit && (request_write || !request_line));
    assign rdata = response_from_fill ? refill_q : ram_q;
    assign rline = line_buffer;
    assign flush_done = state == FLUSH_RESPONSE;
    assign axi_valid = state == READ_REQUEST || state == WRITE_REQUEST;
    assign axi_write = state == WRITE_REQUEST || state == WRITE_WAIT;
    assign axi_addr = BASE + 32'(axi_offset);
    assign axi_wdata = line_buffer;

    always @(posedge clock) begin
        // Reading and modifying the backing store occupy separate states.
        if (ram_write) words[ram_address] <= write_data;
        else if (read_word || gather) ram_q <= words[ram_address];
        if (fill_word && beat == request_word) refill_q <= line_buffer[31:0];
    end

    always @(posedge clock) begin
        if (accept) begin
            stored_tag   <= tags[incoming_index];
            stored_valid <= valid_lines[incoming_index];
            stored_dirty <= dirty_lines[incoming_index];
        end else if (state == SWEEP) begin
            stored_tag <= tags[sweep_index];
        end
        if (fill_word && beat == 7) tags[index] <= request_offset[OFFSET_BITS-1:TAG_LOW];
    end

    // Collect and install a line through the same word-wide RAM port. Eight
    // rotations leave the whole response line in its original order.
    always @(posedge clock) begin
        if (state == READ_WAIT && axi_ready)
            line_buffer <= axi_rdata;
        else if (state == GATHER_NEXT || state == GATHER_LAST || fill_word)
            line_buffer <= {fill_word ? line_buffer[31:0] : ram_q, line_buffer[255:32]};
    end

    always @(posedge clock) begin
        if (!reset_n) begin
            state <= IDLE;
            valid_lines <= '0;
            dirty_lines <= '0;
            sweeping <= 0;
        end else begin
            case (state)
                IDLE: if (flush) begin
                    sweeping <= 1;
                    sweep_index <= '0;
                    state <= SWEEP;
                end else if (valid) begin
                    request_offset <= offset;
                    request_data <= wdata;
                    request_write <= write;
                    request_line <= line_read;
                    response_from_fill <= 0;
                    state <= LOOKUP;
                end
                LOOKUP: if (hit) begin
                    if (request_write) begin
                        dirty_lines[index] <= 1;
                        state <= IDLE;
                    end else if (request_line) begin
                        beat <= 0;
                        gather_for_write <= 0;
                        state <= GATHER_FIRST;
                    end else state <= IDLE;
                end else if (stored_dirty) begin
                    beat <= 0;
                    gather_for_write <= 1;
                    state <= GATHER_FIRST;
                end else state <= READ_REQUEST;
                GATHER_FIRST: begin
                    beat <= 1;
                    state <= GATHER_NEXT;
                end
                GATHER_NEXT: begin
                    beat <= beat + 1'b1;
                    if (beat == 7) state <= GATHER_LAST;
                end
                GATHER_LAST: begin
                    state <= gather_for_write ? WRITE_REQUEST : RESPONSE;
                end
                WRITE_REQUEST: state <= WRITE_WAIT;
                WRITE_WAIT: if (axi_ready) begin
                    dirty_lines[index] <= 0;
                    if (sweeping) state <= SWEEP;
                    else state <= READ_REQUEST;
                end
                READ_REQUEST: state <= READ_WAIT;
                READ_WAIT: if (axi_ready) begin
                    beat <= 0;
                    state <= FILL;
                end
                FILL: begin
                    beat <= beat + 1'b1;
                    if (beat == 7) begin
                        valid_lines[index] <= 1;
                        dirty_lines[index] <= request_write;
                        response_from_fill <= 1;
                        state <= RESPONSE;
                    end
                end
                RESPONSE: state <= IDLE;
                SWEEP: if (dirty_lines[index]) begin
                    beat <= 0;
                    gather_for_write <= 1;
                    state <= GATHER_FIRST;
                end else if (sweep_index == {INDEX_BITS{1'b1}}) begin
                    valid_lines <= '0;
                    sweeping <= 0;
                    state <= FLUSH_RESPONSE;
                end else sweep_index <= sweep_index + 1'b1;
                FLUSH_RESPONSE: state <= IDLE;
                default: state <= IDLE;
            endcase
        end
    end
endmodule

// Each word has exactly one owner, selected by its position in the line.
// Different banks serve hits concurrently and share a single AXI refill path.
module ple_banked_cache #(
    parameter integer CACHE_KIB = 4,
    parameter integer PE_COUNT = 8,
    parameter [31:0] BASE = 32'h0012_0000,
    parameter STREAMING = 1'b0,
    parameter TILE_DMA = 1'b0
) (
    input  wire         clock,
    input  wire         reset_n,
    input  wire         valid,
    input  wire         write,
    input  wire [31:0]  addr,
    input  wire [31:0]  wdata,
    input  wire         line_write,
    input  wire         allocate_line,
    input  wire [255:0] wline,
    output wire         ready,
    output wire [31:0]  rdata,
    output wire [255:0] rline,
    input  wire [PE_COUNT-1:0] lane_valid,
    input  wire         lane_write,
    input  wire [PE_COUNT*32-1:0] lane_addr, lane_wdata,
    output wire [PE_COUNT-1:0] lane_ready,
    output wire [PE_COUNT*32-1:0] lane_rdata,
    input  wire         flush,
    output wire         flush_done,
    output wire         axi_valid,
    output wire         axi_write,
    output wire [31:0]  axi_addr,
    output wire [255:0] axi_wdata,
    input  wire         axi_ready,
    input  wire [255:0] axi_rdata
);
    localparam integer LINE_COUNT = CACHE_KIB * 32;
    localparam integer INDEX_BITS = $clog2(LINE_COUNT);
    localparam integer BANK_BITS = $clog2(PE_COUNT);
    localparam integer WORDS_PER_BANK = 8 / PE_COUNT;
    localparam integer OFFSET_BITS = TILE_DMA ? 20 : STREAMING ? 19 : 17;
    localparam integer LINE_LOW = INDEX_BITS + 5;
    localparam integer TAG_BITS = OFFSET_BITS - LINE_LOW;

    typedef enum logic [2:0] {
        IDLE, WRITE_REQUEST, WRITE_WAIT, READ_REQUEST, READ_WAIT, SWEEP, FLUSH_RESPONSE, LINE_STORE
    } cache_state_t;
    cache_state_t state;
    reg [TAG_BITS-1:0] tags [0:LINE_COUNT-1];
    reg [LINE_COUNT-1:0] valid_lines, dirty_lines;
    reg [INDEX_BITS-1:0] sweep_index, refill_index;
    reg [TAG_BITS-1:0] refill_tag;
    reg sweeping;

    // Fold the tag into the upper index bits so the code and data regions,
    // which are 64 KiB apart, do not map to the same indices at 64 KiB.
    function automatic [INDEX_BITS-1:0] index_mask(input [TAG_BITS-1:0] tag);
        reg [1:0] folded_tag;
        begin
            folded_tag = (2'(tag) * 2'd3) ^ 2'(tag >> (17 - LINE_LOW));
            index_mask = {folded_tag, {(INDEX_BITS-2){1'b0}}};
        end
    endfunction

    wire [INDEX_BITS-1:0] transfer_index = sweeping ? sweep_index : refill_index;
    wire [OFFSET_BITS-1:0] scalar_offset = OFFSET_BITS'(addr - BASE);
    wire [TAG_BITS-1:0] scalar_tag = scalar_offset[OFFSET_BITS-1:LINE_LOW];
    wire [INDEX_BITS-1:0] scalar_index = scalar_offset[LINE_LOW-1:5] ^ index_mask(scalar_tag);
    wire [2:0] scalar_word = scalar_offset[4:2];
    wire scalar_hit = valid_lines[scalar_index] && tags[scalar_index] == scalar_tag;
    wire idle = state == IDLE && !flush;
    wire fill = state == READ_WAIT && axi_ready;
    wire full_store = STREAMING && valid && write && line_write;
    wire store_fill = STREAMING && state == LINE_STORE;
    wire [INDEX_BITS-1:0] line_index = state == IDLE ? scalar_index : transfer_index;
    wire [INDEX_BITS-1:0] request_index [0:PE_COUNT-1];
    wire [TAG_BITS-1:0] request_tag [0:PE_COUNT-1];
    wire [2:0] request_word [0:PE_COUNT-1];
    wire [PE_COUNT-1:0] request_hit;
    wire [31:0] bank_rdata [0:PE_COUNT-1];
    reg miss;
    reg [INDEX_BITS-1:0] miss_index;
    reg [TAG_BITS-1:0] miss_tag;

    assign ready = (idle && valid && scalar_hit) || store_fill;
    assign rdata = rline[32*scalar_word +: 32];
    assign flush_done = state == FLUSH_RESPONSE;
    assign axi_valid = state == READ_REQUEST || state == WRITE_REQUEST;
    assign axi_write = state == WRITE_REQUEST || state == WRITE_WAIT;
    wire [TAG_BITS-1:0] transfer_tag = axi_write ? tags[transfer_index] : refill_tag;
    wire [INDEX_BITS-1:0] physical_index = transfer_index ^ index_mask(transfer_tag);
    assign axi_addr = BASE + 32'({transfer_tag, physical_index, 5'b0});
    assign axi_wdata = rline;

    for (genvar p = 0; p < PE_COUNT; p++) begin : request_port
        wire [OFFSET_BITS-1:0] offset = OFFSET_BITS'(lane_addr[32*p +: 32] - BASE);
        wire [BANK_BITS-1:0] selected_bank = offset[BANK_BITS+1:2];
        wire [PE_COUNT-1:0] earlier_request;
        assign request_word[p] = offset[4:2];
        assign request_tag[p] = offset[OFFSET_BITS-1:LINE_LOW];
        assign request_index[p] = offset[LINE_LOW-1:5] ^ index_mask(request_tag[p]);
        assign request_hit[p] = lane_valid[p] && valid_lines[request_index[p]] &&
                                tags[request_index[p]] == request_tag[p];
        for (genvar q = 0; q < PE_COUNT; q++) begin : priority_check
            if (q < p)
                assign earlier_request[q] = request_hit[q] &&
                    request_word[q][BANK_BITS-1:0] == selected_bank &&
                    (lane_write || request_word[q] != request_word[p] ||
                     request_index[q] != request_index[p]);
            else
                assign earlier_request[q] = 0;
        end
        assign lane_ready[p] = idle && !valid && request_hit[p] && !(|earlier_request);
        assign lane_rdata[32*p +: 32] = bank_rdata[selected_bank];
    end

    for (genvar b = 0; b < PE_COUNT; b++) begin : banks
        reg [32*WORDS_PER_BANK-1:0] words [0:LINE_COUNT-1];
        reg [INDEX_BITS-1:0] bank_index;
        reg [2:0] bank_word;
        reg [31:0] bank_wdata;
        reg bank_write;
        wire [32*WORDS_PER_BANK-1:0] line_data = words[line_index];
        wire [2:0] word_in_bank = bank_word >> BANK_BITS;

        always @* begin
            bank_index = scalar_index;
            bank_word = scalar_word;
            bank_write = ready && write && !full_store && scalar_word[BANK_BITS-1:0] == BANK_BITS'(b);
            bank_wdata = wdata;
            for (integer i = 0; i < PE_COUNT; i++) begin
                if (lane_ready[i] && request_word[i][BANK_BITS-1:0] == BANK_BITS'(b)) begin
                    bank_index = request_index[i];
                    bank_word = request_word[i];
                    bank_write = lane_write;
                    bank_wdata = lane_wdata[32*i +: 32];
                end
            end
        end

        assign bank_rdata[b] = words[bank_index][32*word_in_bank +: 32];
        for (genvar j = 0; j < WORDS_PER_BANK; j++) begin : line_word
            localparam integer LINE_WORD = j*PE_COUNT + b;
            assign rline[32*LINE_WORD +: 32] = line_data[32*j +: 32];
            always @(posedge clock) begin
                if (store_fill)
                    words[refill_index][32*j +: 32] <= wline[32*LINE_WORD +: 32];
                else if (fill)
                    words[refill_index][32*j +: 32] <= axi_rdata[32*LINE_WORD +: 32];
                else if (full_store && ready)
                    words[scalar_index][32*j +: 32] <= wline[32*LINE_WORD +: 32];
                else if (bank_write && word_in_bank == 3'(j))
                    words[bank_index][32*j +: 32] <= bank_wdata;
            end
        end
    end

    always @* begin
        miss = valid && !scalar_hit;
        miss_index = scalar_index;
        miss_tag = scalar_tag;
        // Finish all pending hits before evicting a line for a miss. This
        // also lets batches with different tags at the same index progress.
        if (!valid && !(|request_hit)) begin
            for (integer i = 0; i < PE_COUNT; i++) begin
                if (lane_valid[i] && !miss) begin
                    miss = 1;
                    miss_index = request_index[i];
                    miss_tag = request_tag[i];
                end
            end
        end
    end

    always @(posedge clock) begin
        if (!reset_n) begin
            state <= IDLE;
            valid_lines <= '0;
            dirty_lines <= '0;
            sweeping <= 0;
        end else begin
            case (state)
                IDLE: if (flush) begin
                    sweeping <= 1;
                    sweep_index <= 0;
                    state <= SWEEP;
                end else if (miss) begin
                    refill_index <= miss_index;
                    refill_tag <= miss_tag;
                    state <= dirty_lines[miss_index] ? WRITE_REQUEST :
                             full_store && allocate_line ? LINE_STORE : READ_REQUEST;
                end else begin
                    if (ready && write) dirty_lines[scalar_index] <= 1;
                    for (integer i = 0; i < PE_COUNT; i++)
                        if (lane_ready[i] && lane_write) dirty_lines[request_index[i]] <= 1;
                end
                WRITE_REQUEST: state <= WRITE_WAIT;
                WRITE_WAIT: if (axi_ready) begin
                    dirty_lines[transfer_index] <= 0;
                    state <= sweeping ? SWEEP : full_store && allocate_line ? LINE_STORE : READ_REQUEST;
                end
                READ_REQUEST: state <= READ_WAIT;
                READ_WAIT: if (fill) begin
                    tags[refill_index] <= refill_tag;
                    valid_lines[refill_index] <= 1;
                    state <= IDLE;
                end
                LINE_STORE: begin
                    tags[refill_index] <= refill_tag;
                    valid_lines[refill_index] <= 1;
                    dirty_lines[refill_index] <= 1;
                    state <= IDLE;
                end
                SWEEP: if (dirty_lines[sweep_index]) begin
                    state <= WRITE_REQUEST;
                end else if (&sweep_index) begin
                    valid_lines <= '0;
                    sweeping <= 0;
                    state <= FLUSH_RESPONSE;
                end else sweep_index <= sweep_index + 1'b1;
                FLUSH_RESPONSE: state <= IDLE;
                default: state <= IDLE;
            endcase
        end
    end
endmodule
