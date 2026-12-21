`timescale 1ns/1ps

// PSC-side endpoint of the AE350 EXTS bridge. All ports use the DDR user clock.
module PSC_AE350_PLE #(
    parameter integer PE_COUNT = 8,
    parameter integer CACHE_KIB = 64,
    parameter [31:0] BASE = 32'h0012_0000,
    parameter integer L1_ROWS = 0,
    parameter TILE_DMA = 0
) (
    input wire clock, reset_n,
    input wire valid, wr,
    input wire [8:0] addr,
    input wire [31:0] wdata,
    output wire ready, irq,
    output wire [31:0] rdata,
    output wire axi_valid, axi_write,
    output wire [31:0] axi_addr,
    output wire [255:0] axi_wdata,
    input wire axi_ready,
    input wire [255:0] axi_rdata
);
    reg host_valid, host_wr, ack;
    reg [8:0] host_addr;
    reg [31:0] host_wdata, read_result;
    assign ready = ack;
    assign rdata = read_result;
    wire reg_ready, quiescent, flush_done;
    wire [31:0] reg_data;
    wire control = host_valid && host_addr == 9'h100;
    wire flush = host_valid && host_wr && host_addr == 9'h104;
    reg armed, pending, irq_enable;
    assign irq = pending && irq_enable;
    localparam PROFILE = L1_ROWS != 0 || CACHE_KIB > 64;
    wire [2:0] cache_events;
    wire stats = PROFILE && host_valid && !host_wr && host_addr >= 264 && host_addr <= 292;
    wire accepted = stats || reg_ready || control || flush_done || (host_valid && !host_wr && host_addr == 9'h104);
    reg [31:0] l2_hits, l2_misses, line_defers, reads, writes, mmio_cycles, mmio_count;
    reg [31:0] stats_data;
    always @* case (host_addr[4:2])
        2: stats_data = l2_hits;
        3: stats_data = l2_misses;
        4: stats_data = reads;
        5: stats_data = writes;
        6: stats_data = line_defers;
        7: stats_data = mmio_cycles;
        0: stats_data = mmio_count;
        default: stats_data = {L1_ROWS[15:0],CACHE_KIB[15:0]};
    endcase
    reg clear_stats;
    always @(posedge clock) begin
        clear_stats <= reg_ready && host_wr && host_addr == 12;
        if (!reset_n || clear_stats) begin
            l2_hits <= 0; l2_misses <= 0; line_defers <= 0;
            reads <= 0; writes <= 0; mmio_cycles <= 0; mmio_count <= 0;
        end else if (PROFILE) begin
            if (cache_events[0]) l2_hits <= l2_hits + 1;
            if (cache_events[1]) l2_misses <= l2_misses + 1;
            if (cache_events[2]) line_defers <= line_defers + 1;
            if (axi_valid && !axi_write) reads <= reads + 1;
            if (axi_valid && axi_write) writes <= writes + 1;
            if (host_valid && !stats) mmio_cycles <= mmio_cycles + 1;
            if (accepted && !stats) mmio_count <= mmio_count + 1;
        end
    end
    wire [31:0] response = stats ? stats_data : control ? {29'd0, armed, irq_enable, pending} :
                   host_addr[8] ? 32'd0 : reg_data;

    // Buffer one EXTS transaction. The master holds valid through ack.
    always @(posedge clock) begin
        if (!reset_n) begin
            host_valid <= 0;
            ack <= 0;
        end else begin
            ack <= accepted;
            if (accepted) read_result <= response;
            if (accepted || ack) host_valid <= 0;
            else if (valid && !host_valid) host_valid <= 1;
            // An acceptance requires a buffered transaction. Keep the
            // engine's ready decode off the payload register enables.
            if (valid && !host_valid && !ack) begin
                host_addr <= addr;
                host_wr <= wr;
                host_wdata <= wdata;
            end
        end
    end

    // Latch completion once the entire queue drains. Host uploads and
    // cache flushes alone must never raise an execution interrupt.
    always @(posedge clock) begin
        if (!reset_n || (reg_ready && host_wr && host_addr == 12)) begin
            armed <= 0;
            pending <= 0;
            irq_enable <= 0;
        end else begin
            if (control && host_wr) begin
                irq_enable <= host_wdata[1];
                if (host_wdata[0]) pending <= 0;
            end
            if (reg_ready && host_wr && (host_addr == 20 || host_addr == 164)) armed <= 1;
            if (armed && quiescent) begin
                armed <= 0;
                pending <= 1;
            end
        end
    end

    wire mem_valid, mem_write, mem_done, line_write;
    wire [31:0] mem_addr, mem_wdata, mem_rdata;
    wire [255:0] rline, wline;
    wire [PE_COUNT-1:0] lane_valid, lane_done;
    wire lane_write;
    wire [PE_COUNT*32-1:0] lane_addr, lane_wdata, lane_rdata;

    ple_sdram #(
        .PE_COUNT(PE_COUNT), .BASE(BASE), .PARALLEL_MEM(1'b1),
        .L1_ROWS(L1_ROWS), .HOST_STREAM(PROFILE), .STREAMING(PE_COUNT == 8), .STREAM_GROUP(1'b1), .TILE_DMA(TILE_DMA)
    ) u_engine (
        .clock(clock), .reset_n(reset_n), .invalidate_l1(flush_done),
        .valid(host_valid && !host_addr[8]), .wr(host_wr), .addr(host_addr[7:0]), .wdata(host_wdata),
        .ready(reg_ready), .rdata(reg_data), .quiescent(quiescent),
        .mem_valid(mem_valid), .mem_write(mem_write), .mem_addr(mem_addr),
        .mem_wdata(mem_wdata), .mem_done(mem_done), .mem_rdata(mem_rdata),
        .mem_line_read(), .mem_line_write(line_write), .mem_line_allocate(),
        .mem_wline(wline), .mem_rline(rline),
        .lane_valid(lane_valid), .lane_write(lane_write), .lane_addr(lane_addr),
        .lane_wdata(lane_wdata), .lane_done(lane_done), .lane_rdata(lane_rdata)
    );

    // The VLIW TEMP window is private while resident. Route scalar
    // references and cache maintenance through the same ownership gate.
    wire c_valid, c_write, c_line_write, c_ready, c_flush;
    wire [31:0] c_addr;
    wire [255:0] c_wline;
    wire [PE_COUNT-1:0] c_lanes, c_ack;
    wire [PE_COUNT*32-1:0] c_data;
    PSC_AE350_PLE_temp #(.PE_COUNT(PE_COUNT), .BASE(BASE)) u_temp (
        .clock, .reset_n, .mem_valid, .mem_write, .mem_addr, .mem_done,
        .line_write, .wline, .rline, .lane_valid, .lane_write, .lane_addr,
        .lane_wdata, .lane_done, .lane_rdata, .flush(flush && quiescent),
        .c_valid, .c_write, .c_addr, .c_line_write, .c_wline, .c_ready,
        .c_lanes, .c_ack, .c_data, .c_flush
    );

    PSC_AE350_PLE_cache #(.CACHE_KIB(CACHE_KIB), .PE_COUNT(PE_COUNT)) u_cache (
        .clock(clock), .reset_n(reset_n),
        .valid(c_valid), .write(c_write), .addr(c_addr), .wdata(mem_wdata),
        .line_write(c_line_write), .wline(c_wline), .ready(c_ready),
        .rdata(mem_rdata), .rline(rline),
        .lane_valid(c_lanes), .lane_write(lane_write), .lane_addr(lane_addr),
        .lane_wdata(lane_wdata), .lane_ready(c_ack), .lane_rdata(c_data),
        .flush(c_flush), .flush_done(flush_done),
        .axi_valid(axi_valid), .axi_write(axi_write), .axi_addr(axi_addr),
        .axi_wdata(axi_wdata), .axi_ready(axi_ready), .axi_rdata(axi_rdata), .events(cache_events)
    );
endmodule

// TEMP is 128 words starting at word offset 0x4a00 in ple_sdram.
// Load all 16 lines on first lane use so reads of untouched words and
// scalar/parallel transitions have exactly the same backing contents.
// No host-visible address, instruction or maintenance operation changes.
module PSC_AE350_PLE_temp #(
    parameter integer PE_COUNT = 8,
    parameter [31:0] BASE = 32'h0012_0000
) (
    input wire clock, reset_n, mem_valid, mem_write, line_write, flush,
    input wire [31:0] mem_addr,
    input wire [255:0] wline, rline,
    output wire mem_done,
    input wire [PE_COUNT-1:0] lane_valid,
    input wire lane_write,
    input wire [PE_COUNT*32-1:0] lane_addr, lane_wdata,
    output wire [PE_COUNT-1:0] lane_done,
    output wire [PE_COUNT*32-1:0] lane_rdata,
    output wire c_valid, c_write, c_line_write, c_flush,
    output wire [31:0] c_addr,
    output wire [255:0] c_wline,
    input wire c_ready,
    output wire [PE_COUNT-1:0] c_lanes,
    input wire [PE_COUNT-1:0] c_ack,
    input wire [PE_COUNT*32-1:0] c_data
);
    localparam [31:0] TEMP = BASE + 32'h12800;
    // A non-aligned custom BASE retains the original cache path.
    localparam ENABLE = TEMP[8:0] == 0 && PE_COUNT == 8;
    wire [PE_COUNT-1:0] local_req;
    wire [255:0] bank_line;
    reg resident, loading, saving;
    reg [3:0] row;
    wire copy_active = loading || saving;
    wire acquire = !resident && |local_req;
    wire release_req = resident && (flush || (mem_valid && mem_addr[31:9] == TEMP[31:9]));
    assign c_flush = flush && !resident && !copy_active;
    assign c_valid = copy_active || (mem_valid && !release_req);
    assign c_write = copy_active ? saving : mem_write;
    assign c_line_write = copy_active ? saving : line_write;
    assign c_addr = copy_active ? {TEMP[31:9],row,5'b0} : mem_addr;
    assign c_wline = saving ? bank_line : wline;
    assign mem_done = c_ready && !copy_active;
    assign c_lanes = (copy_active || acquire) ? '0 : lane_valid & ~local_req;

    always @(posedge clock) begin
        if (!reset_n) begin
            resident <= 0;
            loading <= 0;
            saving <= 0;
            row <= 0;
        end else if (copy_active) begin
            if (c_ready) begin
                row <= row + 1'b1;
                if (&row) begin
                    resident <= loading;
                    loading <= 0;
                    saving <= 0;
                end
            end
        end else begin
            loading <= acquire;
            saving <= release_req;
        end
    end

    // All lanes share one pipelined word port. Grant the lowest pending
    // lane first so the highest lane wins on coincident stores. One-hot
    // selection keeps a single 32-bit bus between the PEs and TEMP.
    reg [PE_COUNT-1:0] queued, grant, issued, returning, done;
    wire [PE_COUNT-1:0] pending = {PE_COUNT{resident}} & local_req & ~queued;
    wire [PE_COUNT-1:0] first = pending & (~pending + 1'b1);
    reg [6:0] selected, index;
    reg [2:0] read_bank;
    reg [31:0] data, payload, operand;
    wire [255:0] bank_data;
    always @* begin
        selected = 0;
        data = 0;
        for (integer i=0; i<PE_COUNT; i++) begin
            selected = selected | ({7{grant[i]}} & lane_addr[32*i+2 +: 7]);
            data = data | ({32{grant[i]}} & lane_wdata[32*i +: 32]);
        end
    end
    always @(posedge clock) begin
        if (!reset_n) begin
            queued <= 0;
            grant <= 0;
            issued <= 0;
            returning <= 0;
            done <= 0;
        end else begin
            queued <= (queued | first) & ~done;
            grant <= first;
            issued <= grant;
            returning <= issued;
            done <= returning;
        end
        index <= selected;
        payload <= data;
        // Carry the bank and lane tags through the synchronous RAM read.
        read_bank <= index[2:0];
        operand <= bank_data[read_bank*32 +: 32];
    end

    assign lane_done = c_ack | done;
    for (genvar i=0; i<PE_COUNT; i++) begin : lanes
        wire [31:0] a = lane_addr[32*i +: 32];
        assign local_req[i] = ENABLE && lane_valid[i] && a[31:9] == TEMP[31:9];
        assign lane_rdata[32*i +: 32] = done[i] ? operand : c_data[32*i +: 32];
    end

    // Keep TEMP in synchronous block RAM, off the asynchronous RAM16SDP4
    // read path. Prime row zero on release and advance only on a cache ack.
    // During backpressure the address and all eight words stay together.
    wire [3:0] read_row = saving ? row + {3'd0,c_ready} :
                          release_req ? 4'd0 : index[6:3];
    for (genvar b=0; b<8; b++) begin : banks
        (* ram_style = "block", syn_ramstyle = "block_ram" *) reg [31:0] words [0:15];
        reg [31:0] q;
        always @(posedge clock) begin
            if (loading && c_ready) words[row] <= rline[32*b +: 32];
            else if (lane_write && |issued && index[2:0] == b) words[index[6:3]] <= payload;
            else q <= words[read_row];
        end
        assign bank_data[32*b +: 32] = q;
    end
    assign bank_line = bank_data;
endmodule

// One outstanding transfer. A source holds the payload from request to reply.
// Only the two toggles are synchronized. The SDC bounds both payload paths.
// The EXTS register port needs a level until ack, the AXI adapter a single
// launch pulse. Both retain the request data through the response.
module PSC_AE350_PLE_cdc #(
    parameter integer REQUEST_BITS = 42,
    parameter integer REPLY_BITS = 32,
    parameter HOLD_VALID = 1
) (
    input wire src_clk, src_reset_n, src_valid,
    input wire [REQUEST_BITS-1:0] src_request,
    output reg src_ready,
    output reg [REPLY_BITS-1:0] src_result,
    input wire dst_clk, dst_reset_n,
    output reg dst_valid,
    output reg [REQUEST_BITS-1:0] dst_request,
    input wire dst_ready,
    input wire [REPLY_BITS-1:0] dst_result
);
    reg request, reply, pending, active;
    reg [REQUEST_BITS-1:0] payload;
    reg [REPLY_BITS-1:0] response;
    (* ASYNC_REG = "TRUE" *) reg [1:0] req_sync, ack_sync;

    always @(posedge src_clk) begin
        if (!src_reset_n) begin
            request <= 0;
            pending <= 0;
            src_ready <= 0;
            ack_sync <= 0;
        end else begin
            ack_sync <= {ack_sync[0], reply};
            src_ready <= 0;
            if (pending) begin
                if (ack_sync[1] == request) begin
                    src_result <= response;
                    src_ready <= 1;
                    pending <= 0;
                end
            end else if (src_valid && !src_ready) begin
                payload <= src_request;
                request <= !request;
                pending <= 1;
            end
        end
    end

    always @(posedge dst_clk) begin
        if (!dst_reset_n) begin
            req_sync <= 0;
            reply <= 0;
            active <= 0;
            dst_valid <= 0;
        end else begin
            req_sync <= {req_sync[0], request};
            if (!active && req_sync[1] != reply) begin
                dst_request <= payload;
                dst_valid <= 1;
                active <= 1;
            end else if (active) begin
                dst_valid <= HOLD_VALID && !dst_ready;
                if (dst_ready) begin
                    response <= dst_result;
                    active <= 0;
                    reply <= req_sync[1];
                end
            end
        end
    end
endmodule
