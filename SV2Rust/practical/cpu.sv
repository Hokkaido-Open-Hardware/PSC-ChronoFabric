// Separate instruction ROM, 16-word data RAM, memory-mapped UART TX.
module cpu(input clock, reset_n, input [31:0] stim,
           output [31:0] fetch, wb_data, wb_addr, load_addr, load_data,
                         store_addr, store_data, pins);
    wire request, burst, rd, wr;
    wire [31:0] pa, ra, wa, wd;
    wire [2:0] size_sel;
    wire [37:0] wb;
    reg [3:0] remaining;
    reg [31:0] next_word;
    wire [31:0] index = request ? pa >> 2 : next_word;
    wire valid = request || remaining != 0;
    wire [31:0] instruction;
    program_rom rom(index, instruction);
    always @(posedge clock or negedge reset_n) begin
        if (!reset_n) begin
            remaining <= 0;
            next_word <= 0;
        end else if (valid) begin
            remaining <= request ? (burst ? 7 : 0) : remaining - 1'b1;
            next_word <= index + 1'b1;
        end
    end
    wire [31:0] read_value;
    wire tx, busy, received;
    wire [7:0] byte_out;
`ifdef SYSTEM
    reg [31:0] ram [0:15];
    always @(posedge clock)
        if (wr && wa < 64 && size_sel == 2) ram[wa[5:2]] <= wd;
    assign read_value = rd && ra < 64 ? ram[ra[5:2]] : 0;
    UART_TX #(.CLKS_PER_BIT(8), .CNTW(3)) transmitter(
        .clock(clock), .reset_n(reset_n), .tx_start(wr && wa == 256),
        .tx_data(wd[7:0]), .tx_busy(busy), .uart_tx(tx));
    UART_RX #(.CLKS_PER_BIT(8), .CNTW(3)) receiver(
        .clock(clock), .reset_n(reset_n), .uart_rx(tx),
        .rx_data(byte_out), .rx_ready(received));
`else
    assign {read_value, tx, busy, received, byte_out} = 0;
`endif
    PSC_RV32_core core(.clock(clock), .reset_n(reset_n), .cpu_stop(1'b0),
        .timer_irq_ext(1'b0), .program_mem_burst_mode(burst), .program_mem_read_valid(request),
        .program_mem_read_ready(valid), .program_mem_read_address(pa),
        .program_mem_read_data(instruction), .program_mem_req_ready(remaining == 0),
        .data_mem_read_valid(rd), .data_mem_read_ready(rd), .data_mem_read_address(ra),
        .data_mem_read_data(read_value), .data_mem_req_ready(1'b1),
        .data_mem_write_valid(wr), .data_mem_write_ready(wr), .mem_write_address(wa),
        .mem_write_data(wd), .mem_write_sel(size_sel), .mmu_data_mem_read_ready(1'b0),
        .mmu_data_mem_read_data(32'd0), .mmu_data_req_ready(1'b1),
        .csr_DMA_STATUS(32'd0), .csr_SA_STATUS(32'd0), .csr_CPU_MON_CYCLE(32'd0),
        .bench_wb(wb));
    assign fetch = valid ? index : 0;
    assign wb_data = wb[31:0];
    assign wb_addr = {26'd0,wb[37:32]};
    assign load_addr = rd ? ra : 0;
    assign load_data = read_value;
    assign store_addr = wr ? wa : 0;
    assign store_data = wr ? wd : 0;
    assign pins = {17'd0, valid, wr, rd, tx, busy, received, byte_out, reset_n};
endmodule
