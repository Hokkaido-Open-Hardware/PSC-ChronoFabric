`timescale 1ns/1ps

// Private, write-back cache for the PLE-owned SDRAM region. The narrow RAM
// keeps ordinary operand hits independent of the line transfer datapath.
module ple_cache #(
    parameter integer CACHE_KIB = 4,
    parameter [31:0]  BASE      = 32'h0012_0000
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
    // The PLE only issues addresses inside its 75 KiB reserved region.
    localparam integer OFFSET_BITS = 17;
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
