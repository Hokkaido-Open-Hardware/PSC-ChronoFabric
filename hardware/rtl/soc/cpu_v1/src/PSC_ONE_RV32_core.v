// ===============================================================
//  NISHIHARU Combined Top (CORE + I-Cache + D-Cache + Shared Bridge)
//  外部I/F：32bit AXI SDRAM バーストアクセス
// ===============================================================
`timescale 1ns/1ps

// PSC_NPU_OFF mode
//`define PSC_NPU_OFF

module PSC_ONE_RV32_core #(
    // Mode 
`ifdef PSCOS_SIM
    parameter PROTECT_MODE         = 1,
    parameter PROTECT_ADDR         = 32'h0001_0000,
`else
    parameter PROTECT_MODE         = 0,
    parameter PROTECT_ADDR         = 32'h0001_0000,
`endif
    // Parameter
    parameter integer ADDR_WIDTH   = 32,
    parameter integer ID_WIDTH     = 1,
    parameter integer DATA_WIDTH   = 32,    // AXI bus. fixed 32
    parameter integer CPU_DATA_WIDTH  = 32,  

    // MMIO MASK BITS
    parameter [ADDR_WIDTH-1:0]  MMMIO_BASK_BITS         = 32'h1000_FFFF,
    // MMIO アドレス（0なら無効）
    parameter [ADDR_WIDTH-1:0]  UART_ADDRESS_TX         = 32'h1000_0000,
    parameter [ADDR_WIDTH-1:0]  UART_ADDRESS_RX         = 32'h1000_0004,
    parameter [ADDR_WIDTH-1:0]  UART_ADDRESS_ST         = 32'h1000_0008,
    parameter [ADDR_WIDTH-1:0]  UART_ADDRESS_CT         = 32'h1000_000C,
    parameter [ADDR_WIDTH-1:0]  PIO_ADDRESS             = 32'h1000_1000,
    parameter [ADDR_WIDTH-1:0]  TIMER_WRITE_ADDR        = 32'h1000_2000,
    parameter [ADDR_WIDTH-1:0]  TIMER_READ_ADDR         = 32'h1000_2004,
    parameter [ADDR_WIDTH-1:0]  TIMER_ST_ADDR           = 32'h1000_2008,
    parameter [ADDR_WIDTH-1:0]  LCD_PIXS_DATA           = 32'h1000_3000,
    parameter [ADDR_WIDTH-1:0]  LCD_PIXS_ST             = 32'h1000_3004,
    parameter [ADDR_WIDTH-1:0]  LED_ADDRESS             = 32'h1000_4000,
    parameter [ADDR_WIDTH-1:0]  PSC_SA_CTRL             = 32'h0,
    parameter [ADDR_WIDTH-1:0]  PSC_SA_STATUS           = 32'h0,
    parameter [ADDR_WIDTH-1:0]  PSC_SD_IF_READ_DATA     = 32'h1000_6000,
    parameter [ADDR_WIDTH-1:0]  PSC_SD_IF_SECTOR        = 32'h1000_6004,
    parameter [ADDR_WIDTH-1:0]  PSC_SD_IF_CTRL          = 32'h1000_6008,
    parameter [ADDR_WIDTH-1:0]  PSC_I2S_ADDR_RX         = 32'h1000_7000,
    parameter [ADDR_WIDTH-1:0]  PSC_I2S_ADDR_ST         = 32'h1000_7004,
    parameter [ADDR_WIDTH-1:0]  PSC_PFE_IF_DATA         = 32'h1000_8000,
    parameter [ADDR_WIDTH-1:0]  PSC_PFE_IF_CTRL         = 32'h1000_8004,
    parameter [ADDR_WIDTH-1:0]  I2C_ADDR_INPUT          = 32'h1000_9000,
    parameter [ADDR_WIDTH-1:0]  I2C_ADDR_STATUS         = 32'h1000_9004,
    parameter [ADDR_WIDTH-1:0]  I2C_ADDR_OUTPUT         = 32'h1000_9008,
    parameter [ADDR_WIDTH-1:0]  I2C_ADDR_CONTROL        = 32'h1000_900C,
    parameter [ADDR_WIDTH-1:0]  I2C_ADDR_SEQ            = 32'h1000_9010,
    parameter [ADDR_WIDTH-1:0]  RGBZ_CONTROL            = 32'h1000_A000,
    parameter [ADDR_WIDTH-1:0]  RGBZ_STATUS             = 32'h1000_A004,
    // PSC Logic Engine
    parameter integer           PLE_SDRAM_LANES         = 0,
    parameter integer           PLE_LOCAL_LANES         = 0,
    parameter                   PLE_BANKED_RF           = 0,
    parameter integer           PLE_CACHE_KIB           = 0,
    parameter [31:0]            PLE_RAM_BASE            = 32'h0012_0000,
    parameter [ADDR_WIDTH-1:0]  PLE_GPIO_ADDRESS        = 32'h1000_C000,
    parameter [ADDR_WIDTH-1:0]  PLE_BASE                = 32'h1000_B000,
    // CPU caches
    parameter integer PSC_CACHE_2WAY                    = 0,
    parameter integer PSC_CACHE_IO_2WAY                 = 0,
    parameter ICACHE_TAGLSB                             = 12,
    parameter DCACHE_TAGLSB                             = 10,
    parameter ENABLE_PULP                               = 1'b1,
    parameter ENABLE_SV32_TLB                           = 1'b0,
    parameter PLE_TILE_DMA                              = 0
)(
    // CLK, RESET
`ifdef PSC_TANG138K_DUAL_CLK
    input  wire                         clock_bus,
`endif
    input  wire                         clock,
    input  wire                         reset_n,
    input  wire                         cpu_stop,
    input  wire                         timer_irq_ext,
    output wire [8:0]                   uart_out,

    // MMIO
    output  wire                         mmio_valid,
    output  wire                         mmio_rw,          // 1:W, 0:R
    output  wire [ADDR_WIDTH-1:0]        mmio_addr,        // byte address
    input   wire [CPU_DATA_WIDTH-1:0]    mmio_rdata,
    input wire                           mmio_ready,
    output wire  [CPU_DATA_WIDTH-1:0]    mmio_wdata,

    // -------------------------------
    // DMA IF
    // -------------------------------
    output wire  [CPU_DATA_WIDTH-1:0]    csr_DMA_CTRL,
    output wire  [CPU_DATA_WIDTH-1:0]    csr_DMA_WORDS,
    output wire  [CPU_DATA_WIDTH-1:0]    csr_DMA_SRC,
    output wire  [CPU_DATA_WIDTH-1:0]    csr_DMA_DST,
    input  wire  [CPU_DATA_WIDTH-1:0]    csr_DMA_STATUS,

    // -------------------------------
    // 外部：Shared I/D 32bit AXI IF (p_axi_*)
    // -------------------------------
    // ===== AXI4 Master (32-bit) =====
    // Write Address
    output wire  [ID_WIDTH-1:0]      p_axi_awid,
    output wire  [ADDR_WIDTH-1:0]    p_axi_awaddr,
    output wire  [7:0]               p_axi_awlen,         // 7 (=8beat)
    output wire  [2:0]               p_axi_awsize,        // 1 (2B)
    output wire  [1:0]               p_axi_awburst,       // INCR=01
    output wire                      p_axi_awvalid,
    input  wire                      p_axi_awready,

    // Write Data
    output wire  [DATA_WIDTH-1:0]    p_axi_wdata,
    output wire  [(DATA_WIDTH/8)-1:0]p_axi_wstrb,         // 2'b11
    output wire                      p_axi_wlast,
    output wire                      p_axi_wvalid,
    input  wire                      p_axi_wready,

    // Write Response
    input  wire [ID_WIDTH-1:0]       p_axi_bid,
    input  wire [1:0]                p_axi_bresp,
    input  wire                      p_axi_bvalid,
    output wire                      p_axi_bready,

    // Read Address
    output wire  [ID_WIDTH-1:0]      p_axi_arid,
    output wire  [ADDR_WIDTH-1:0]    p_axi_araddr,
    output wire  [7:0]               p_axi_arlen,         // 7 (=8beat)
    output wire  [2:0]               p_axi_arsize,        // 1
    output wire  [1:0]               p_axi_arburst,       // INCR
    output wire                      p_axi_arvalid,
    input  wire                      p_axi_arready,

    // Read Data
    input  wire [ID_WIDTH-1:0]       p_axi_rid,
    input  wire [DATA_WIDTH-1:0]     p_axi_rdata,
    input  wire [1:0]                p_axi_rresp,
    input  wire                      p_axi_rlast,
    input  wire                      p_axi_rvalid,
    output wire                      p_axi_rready
);

    // --------------------------------
    // Csr to Data Cache
    // --------------------------------
    wire [31:0]  csr_DCACHE_CTRL;
    
    // --------------------------------
    // Csr to SynapEngine
    // --------------------------------
    wire [31:0]  csr_SA_CTRL;
    wire [31:0]  csr_SA_SIZE;
    wire [31:0]  csr_SA_STATUS;
    wire [31:0]  csr_SA_ADDR_A;
    wire [31:0]  csr_SA_ADDR_B;
    wire [31:0]  csr_SA_ADDR_C;
    
    // --------------------------------
    // Csr to CPU MONITOR
    // --------------------------------
    wire [31:0]  csr_CPU_MON_CTRL;
    wire [31:0]  csr_CPU_MON_CYCLE;

    // --------------------------------
    // CORE <-> I/D メモリIF
    // --------------------------------
    wire         program_mem_burst_mode;
    wire         program_mem_read_valid;
    wire         program_mem_read_ready;
    wire [31:0]  program_mem_read_address;
    wire [31:0]  program_mem_read_data;
    wire         program_mem_req_ready;

    wire         is_fence_i;

    wire         data_mem_read_valid;
    wire         data_mem_read_ready;
    wire [31:0]  data_mem_read_address;
    wire [63:0]  data_mem_read_data;

    wire         data_mem_write_valid;
    wire         data_mem_write_ready;
    wire [31:0]  data_mem_write_address;
 
    wire         mmu_mem_read_valid;    // MMU
    wire         mmu_mem_read_ready;
    wire [31:0]  mmu_mem_read_address;
    wire [31:0]  mmu_mem_read_data;

    wire [2:0]   mem_write_sel;
    wire [31:0]  mem_write_data;

    wire         data_mem_req_ready;
    wire         mmu_data_req_ready;

    // --------------------------------
    // CORE
    // --------------------------------
    PSC_RV32_core #(
        .ENABLE_SV32_TLB            (ENABLE_SV32_TLB),
        .COUNTER_MMIO_ADDR          (32'hF004_FFF0),
        .ENABLE_PULP                (ENABLE_PULP)
    ) u_core (
        .clock                      (clock),
        .reset_n                    (reset_n),
        .cpu_stop                   (cpu_stop),
        .timer_irq_ext              (timer_irq_ext),

        .program_mem_burst_mode     (program_mem_burst_mode),
        .program_mem_read_valid     (program_mem_read_valid),
        .program_mem_read_ready     (program_mem_read_ready),
        .program_mem_read_address   (program_mem_read_address),
        .program_mem_read_data      (program_mem_read_data),
        .program_mem_req_ready      (program_mem_req_ready),

        .data_mem_read_valid        (data_mem_read_valid),
        .data_mem_read_ready        (data_mem_read_ready),
        .data_mem_read_address      (data_mem_read_address),
        .data_mem_read_data         (data_mem_read_data[31:0]),
        .data_mem_req_ready         (data_mem_req_ready),

        .data_mem_write_ready       (data_mem_write_ready),
        .data_mem_write_valid       (data_mem_write_valid),
        .mem_write_sel              (mem_write_sel),
        .mem_write_address          (data_mem_write_address),
        .mem_write_data             (mem_write_data),

        .mmu_data_mem_read_valid    (mmu_mem_read_valid),
        .mmu_data_mem_read_ready    (mmu_mem_read_ready),     
        .mmu_data_mem_read_address  (mmu_mem_read_address),
        .mmu_data_mem_read_data     (mmu_mem_read_data),
        .mmu_data_req_ready         (mmu_data_req_ready),

        .is_fence_i                 (is_fence_i),       // cache clear

        .csr_DCACHE_CTRL            (csr_DCACHE_CTRL),  // DATA Cache

        .csr_DMA_CTRL               (csr_DMA_CTRL),     // DMA
        .csr_DMA_WORDS              (csr_DMA_WORDS), 
        .csr_DMA_SRC                (csr_DMA_SRC), 
        .csr_DMA_DST                (csr_DMA_DST), 
        .csr_DMA_STATUS             (csr_DMA_STATUS), 

        .csr_SA_CTRL                (csr_SA_CTRL),      // SynapEngine
        .csr_SA_SIZE                (csr_SA_SIZE), 
        .csr_SA_STATUS              (csr_SA_STATUS),
        .csr_SA_ADDR_A              (csr_SA_ADDR_A),
        .csr_SA_ADDR_B              (csr_SA_ADDR_B),
        .csr_SA_ADDR_C              (csr_SA_ADDR_C),

        .csr_CPU_MON_CTRL           (csr_CPU_MON_CTRL),
        .csr_CPU_MON_CYCLE          (csr_CPU_MON_CYCLE),

        .uart_out                   (uart_out)
    );

    // ============================================================
    //  SynapEngine 4x4 or 2x2
    // ============================================================
    wire sa_read_valid;
    wire sa_read_ready;
    wire sa_write_valid;
    wire sa_write_ready;
    wire [31:0] sa_read_addr;
    wire [31:0] sa_read_data;
    wire [31:0] sa_write_addr;
    wire [31:0] sa_write_data;

    // sa controll.
    wire sa_busy;
    wire sa_done;
    wire [31:0] sa_status_extra;
    assign csr_SA_STATUS = sa_status_extra | {30'b0, sa_busy, sa_done};
    wire sa_start         = csr_SA_CTRL[0];
    wire sa_state_reset   = csr_SA_CTRL[1];
    wire sa_clear         = csr_SA_CTRL[2];
    wire signed_mode      = csr_SA_CTRL[3];
    wire sa_os_mode       = csr_SA_CTRL[4];
    wire [3:0] sa_os_instruction 
                          = csr_SA_CTRL[11:8];
    wire [7:0] sa_matrix_size_x 
                          = csr_SA_SIZE[7:0];
    wire [7:0] sa_matrix_size_y 
                          = csr_SA_SIZE[15:8];
    wire [7:0] sa_matrix_size_m
                          = csr_SA_SIZE[23:16];
    
    // addr, data, valid
    wire sa_valid = sa_read_valid | sa_write_valid;
    wire [31:0] sa_addr =   sa_read_valid  ? sa_read_addr  : 
                            sa_write_valid ? sa_write_addr : 32'h0;
    wire [31:0] sa_data =   sa_write_data;

    // sa_ready
    wire sa_ready;
    assign sa_read_ready    = sa_ready;
    assign sa_write_ready   = sa_ready;

    // sa_data_out
    wire [31:0] sa_data_out;
    assign sa_read_data = sa_data_out;

    wire sa_rw = sa_write_valid;
    wire sa_req_ready;

    //PSC_NPU_Controller u_npu (
    PSC_NPU_Controller u_npu (
        .clock              (clock),
        `ifdef PSC_NPU_OFF
        .reset_n            (1'b0),
        `else
        .reset_n            (reset_n),
        `endif

        // SA Control
        .signed_mode        (signed_mode),
        .start              (sa_start),
        .sa_state_reset     (sa_state_reset),
        .sa_os_instruction  (sa_os_instruction),
        .sa_clear           (sa_clear),

        .matrix_size_x      (sa_matrix_size_x),
        .matrix_size_y      (sa_matrix_size_y),
        .matrix_size_m      (sa_matrix_size_m),

        // SDRAM base address
        .BASE_ADDR_A        (csr_SA_ADDR_A),
        .BASE_ADDR_B        (csr_SA_ADDR_B),
        .BASE_ADDR_C        (csr_SA_ADDR_C),

        // cache_io ready
        .sa_req_ready       (sa_req_ready),

        // READ port
        .rd_read_addr       (sa_read_addr),
        .rd_read_valid      (sa_read_valid),
        .rd_read_ready      (sa_read_ready),
        .rd_read_data       (sa_read_data),

        // WRITE port
        .c_write_valid      (sa_write_valid),
        .c_write_addr       (sa_write_addr),
        .c_write_wdata      (sa_write_data),
        .c_write_ready      (sa_write_ready),

        // status
        .busy               (sa_busy),
        .status_extra       (sa_status_extra),
        .done               (sa_done)
    );

    // ===========================================================
    //  Program キャッシュ（I-Cache 相当）
    // ===========================================================
    // cache <-> bridge（256bit ライン側）
    wire         p_mem_valid256;
    wire         p_mem_rw256;
    wire         p_mem_ready256;
    wire [255:0] p_mem_rdata256;
    wire [31:0]  p_mem_addr256;
    wire [255:0] p_mem_wdata256;

    wire         program_cache_hit_pulse;
    wire         program_cache_miss_pulse;

    cache_dma_controller #(
        .PSC_CACHE_2WAY      (PSC_CACHE_2WAY),
        .ADDR_WIDTH          (32),
        .CPU_DATA_WIDTH      (32),
        .CACHE_DATA_WIDTH    (256),
        .MAIN_MEM_DATA_WIDTH (256),
        .TAGMSB              (31),
        .TAGLSB              (ICACHE_TAGLSB)
    ) u_program_dma_ctrl (
        .clock              (clock),
        .reset_n            (reset_n),
        .cpu_valid          (program_mem_read_valid),
        .cpu_rw             (1'b0),
        .cpu_addr           (program_mem_read_address),
        .cpu_data           (32'd0),            // 未使用
        .burst_mode         (program_mem_burst_mode),
        .cpu_ready          (program_mem_read_ready),
        .cpu_data_out       (program_mem_read_data),
        .cpu_req_ready      (program_mem_req_ready),
        .cpu_cache_clear    (is_fence_i),
        // 256b 側
        .mem_req_ready      (1'b1),             // 1'b1 fix
        .mem_valid          (p_mem_valid256),
        .mem_rw             (p_mem_rw256),
        .mem_ready          (p_mem_ready256),
        .mem_data_in        (p_mem_rdata256),
        .mem_addr           (p_mem_addr256),
        .mem_data_out       (p_mem_wdata256),
        // CACHE MONITOR
        .cache_hit_pulse    (program_cache_hit_pulse),
        .cache_miss_pulse   (program_cache_miss_pulse)
    );

    // ===========================================================
    //  PSC Logic Engine（PLE）と専用キャッシュ
    // ===========================================================
    localparam integer PRIVATE_PLE_CACHE = PLE_SDRAM_LANES != 0 && PLE_CACHE_KIB > 0;

    // CPU からの MMIO と、共有 D-Cache を使う構成のアクセス
    wire         ple_valid, ple_rw, ple_ready;
    wire [31:0]  ple_addr, ple_wdata, ple_rdata;
    wire         ple_mem_valid, ple_mem_rw, ple_mem_ready;
    wire [31:0]  ple_mem_addr, ple_mem_wdata, ple_mem_rdata;
    wire [255:0] ple_mem_rline;

    // 専用キャッシュの AXI ライン要求と cpu_cache_wb による書き戻し
    wire         ple_axi_valid, ple_axi_write, ple_axi_ready;
    wire [31:0] ple_axi_addr;
    wire [255:0] ple_axi_wdata, ple_axi_rdata;
    wire         ple_flush_valid, ple_flush_done;

    // In the Tang138K functional model the CPU caches run on clock and
    // the PLE, its private cache and the AXI bridge use the fabric clock.
`ifdef PSC_TANG138K_DUAL_CLK
    wire fabric_clock = clock_bus;
    wire cpu_ple_valid, cpu_ple_rw, cpu_ple_ready, cpu_flush, cpu_flush_done;
    wire [31:0] cpu_ple_addr, cpu_ple_wdata, cpu_ple_rdata;
    tang138k_cdc #(.REQ(65)) u_ple_mmio_cdc (
        .reset_n(reset_n),
        .src_clk(clock), .src_valid(cpu_ple_valid), .src_done(cpu_ple_ready),
        .src_data({cpu_ple_rw,cpu_ple_addr,cpu_ple_wdata}), .src_result(cpu_ple_rdata),
        .dst_clk(clock_bus), .dst_valid(ple_valid), .dst_done(ple_ready),
        .dst_data({ple_rw,ple_addr,ple_wdata}), .dst_result(ple_rdata)
    );
    tang138k_cdc #(.REQ(1), .RSP(1)) u_ple_flush_cdc (
        .reset_n(reset_n),
        .src_clk(clock), .src_valid(cpu_flush), .src_done(cpu_flush_done),
        .src_data(1'b0), .src_result(),
        .dst_clk(clock_bus), .dst_valid(ple_flush_valid), .dst_done(ple_flush_done),
        .dst_data(), .dst_result(1'b0)
    );
`else
    wire fabric_clock = clock;
`endif

    if (PLE_SDRAM_LANES != 0) begin : sdram_ple
        localparam BANKED_CACHE = PRIVATE_PLE_CACHE && PLE_SDRAM_LANES > 1;
        localparam STREAMING = BANKED_CACHE && PLE_SDRAM_LANES == 8;
        wire valid, write, ready, line_read, quiescent;
        wire line_write, allocate_line;
        wire [31:0] addr, wdata, rdata;
        wire [255:0] rline, wline;
        wire [PLE_SDRAM_LANES-1:0] lane_valid, lane_ready;
        wire lane_write;
        wire [PLE_SDRAM_LANES*32-1:0] lane_addr, lane_wdata, lane_rdata;
        ple_sdram #(
            .PE_COUNT (PLE_SDRAM_LANES),
            .BASE     (PLE_RAM_BASE),
            .PARALLEL_MEM (BANKED_CACHE),
            .TILE_DMA (PLE_TILE_DMA && PRIVATE_PLE_CACHE),
            .STREAMING (STREAMING)
        ) u_ple (
            .clock     (fabric_clock),
            .reset_n   (reset_n),
            .invalidate_l1 (1'b0),
            .valid     (ple_valid),
            .wr        (ple_rw),
            .addr      (ple_addr[7:0]),
            .wdata     (ple_wdata),
            .ready     (ple_ready),
            .rdata     (ple_rdata),
            .mem_valid (valid),
            .mem_write (write),
            .mem_addr  (addr),
            .mem_wdata (wdata),
            .mem_done  (ready),
            .mem_rdata (rdata),
            .mem_rline (rline),
            .mem_line_read (line_read),
            .mem_line_write (line_write),
            .mem_line_allocate (allocate_line),
            .mem_wline (wline),
            .quiescent (quiescent),
            .lane_valid (lane_valid),
            .lane_write (lane_write),
            .lane_addr  (lane_addr),
            .lane_wdata (lane_wdata),
            .lane_done  (lane_ready),
            .lane_rdata (lane_rdata)
        );
        if (PRIVATE_PLE_CACHE) begin : private_cache
            if (BANKED_CACHE) begin : banked
                ple_banked_cache #(
                    .CACHE_KIB (PLE_CACHE_KIB),
                    .TILE_DMA  (PLE_TILE_DMA),
                    .PE_COUNT  (PLE_SDRAM_LANES),
                    .BASE      (PLE_RAM_BASE),
                    .STREAMING (STREAMING)
                ) u_cache (
                    .clock      (fabric_clock),
                    .reset_n    (reset_n),
                    .valid      (valid),
                    .write      (write),
                    .addr       (addr),
                    .wdata      (wdata),
                    .line_write (line_write),
                    .allocate_line (allocate_line),
                    .wline      (wline),
                    .ready      (ready),
                    .rdata      (rdata),
                    .rline      (rline),
                    .lane_valid (lane_valid),
                    .lane_write (lane_write),
                    .lane_addr  (lane_addr),
                    .lane_wdata (lane_wdata),
                    .lane_ready (lane_ready),
                    .lane_rdata (lane_rdata),
                    .flush      (ple_flush_valid && quiescent),
                    .flush_done (ple_flush_done),
                    .axi_valid  (ple_axi_valid),
                    .axi_write  (ple_axi_write),
                    .axi_addr   (ple_axi_addr),
                    .axi_wdata  (ple_axi_wdata),
                    .axi_ready  (ple_axi_ready),
                    .axi_rdata  (ple_axi_rdata)
                );
            end else begin : single
                ple_cache #(
                    .CACHE_KIB  (PLE_CACHE_KIB),
                    .TILE_DMA   (PLE_TILE_DMA),
                    .BASE       (PLE_RAM_BASE)
                ) u_cache (
                    .clock      (fabric_clock),
                    .reset_n    (reset_n),
                    .valid      (valid),
                    .write      (write),
                    .line_read  (line_read),
                    .addr       (addr),
                    .wdata      (wdata),
                    .ready      (ready),
                    .rdata      (rdata),
                    .rline      (rline),
                    .flush      (ple_flush_valid && quiescent),
                    .flush_done (ple_flush_done),
                    .axi_valid  (ple_axi_valid),
                    .axi_write  (ple_axi_write),
                    .axi_addr   (ple_axi_addr),
                    .axi_wdata  (ple_axi_wdata),
                    .axi_ready  (ple_axi_ready),
                    .axi_rdata  (ple_axi_rdata)
                );
                assign lane_ready = 0;
                assign lane_rdata = 0;
            end
            assign ple_mem_valid = 0;
            assign ple_mem_rw = 0;
            assign ple_mem_addr = 0;
            assign ple_mem_wdata = 0;
        end else begin : shared_cache
            assign lane_ready = 0;
            assign lane_rdata = 0;
`ifdef PSC_TANG138K_DUAL_CLK
            // Requests in the opposite direction must complete even while
            // the CPU is waiting for a blocking PLE register read.
            tang138k_cdc #(.REQ(65), .RSP(288)) u_ple_memory_cdc (
                .reset_n(reset_n),
                .src_clk(clock_bus), .src_valid(valid), .src_done(ready),
                .src_data({write,addr,wdata}), .src_result({rdata,rline}),
                .dst_clk(clock), .dst_valid(ple_mem_valid), .dst_done(ple_mem_ready),
                .dst_data({ple_mem_rw,ple_mem_addr,ple_mem_wdata}),
                .dst_result({ple_mem_rdata,ple_mem_rline})
            );
`else
            assign ple_mem_valid = valid;
            assign ple_mem_rw = write;
            assign ple_mem_addr = addr;
            assign ple_mem_wdata = wdata;
            assign ready = ple_mem_ready;
            assign rdata = ple_mem_rdata;
            assign rline = ple_mem_rline;
`endif
        end
    end else begin : local_ple
        assign ple_mem_valid = 0;
        assign ple_mem_rw    = 0;
        assign ple_mem_addr  = 0;
        assign ple_mem_wdata = 0;

        if (PLE_LOCAL_LANES != 0) begin : enabled
            ple_bus #(
                .PE_COUNT  (PLE_LOCAL_LANES),
                .BANKED_RF (PLE_BANKED_RF)
            ) u_ple (
                .clock          (clock),
                .reset_n        (reset_n),
                .valid          (ple_valid),
                .wr             (ple_rw),
                .addr           (ple_addr[7:0]),
                .wdata          (ple_wdata),
                .ready          (ple_ready),
                .rdata          (ple_rdata),
                .response_write ()
            );
        end else begin : disabled
            assign ple_ready = 0;
            assign ple_rdata = 0;
        end
    end
    if (!PRIVATE_PLE_CACHE) begin : no_private_cache
        assign ple_axi_valid = 0;
        assign ple_axi_write = 0;
        assign ple_axi_addr = 0;
        assign ple_axi_wdata = 0;
        assign ple_flush_done = 0;
    end

    // ===========================================================
    //  Data キャッシュ（D-Cache 相当）
    // ===========================================================
    wire         d_mem_valid256;
    wire         d_mem_rw256;
    wire         d_mem_ready256;
    wire [255:0] d_mem_rdata256;
    wire [31:0]  d_mem_addr256;
    wire [255:0] d_mem_wdata256;
    wire         dcache_ready;

    // コアへ返す ready（READ/WRITE 共通）
    assign data_mem_read_ready  = dcache_ready;
    assign data_mem_write_ready = dcache_ready;

    // CSR 0x7f0 のキャッシュ保守
    wire cpu_cache_clear = csr_DCACHE_CTRL[0];
    wire cpu_cache_wb    = csr_DCACHE_CTRL[1];

    cache_dma_controller_io #(
        .PSC_CACHE_IO_2WAY   (PSC_CACHE_IO_2WAY),
        .PLE_PRIVATE_CACHE   (PRIVATE_PLE_CACHE),
        .PROTECT_MODE        (PROTECT_MODE),
        .PROTECT_ADDR        (PROTECT_ADDR),
        .ADDR_WIDTH          (32),
        .CPU_DATA_WIDTH      (32),
        .CACHE_DATA_WIDTH    (256),
        .MAIN_MEM_DATA_WIDTH (256),
        .TAGMSB              (31),
        .TAGLSB              (DCACHE_TAGLSB),
        // MMIO MASK BITS
        .MMMIO_BASK_BITS     (MMMIO_BASK_BITS),
        // MMIO ADDR
        .UART_ADDRESS_TX     (UART_ADDRESS_TX),
        .UART_ADDRESS_RX     (UART_ADDRESS_RX),
        .UART_ADDRESS_ST     (UART_ADDRESS_ST),
        .UART_ADDRESS_CT     (UART_ADDRESS_CT),
        .PIO_ADDRESS         (PIO_ADDRESS),
        .TIMER_WRITE_ADDR    (TIMER_WRITE_ADDR),
        .TIMER_READ_ADDR     (TIMER_READ_ADDR),
        .TIMER_ST_ADDR       (TIMER_ST_ADDR),
        .LCD_PIXS_DATA       (LCD_PIXS_DATA),
        .LCD_PIXS_ST         (LCD_PIXS_ST),
        .LED_ADDRESS         (LED_ADDRESS),
        .PSC_SA_CTRL         (PSC_SA_CTRL),
        .PSC_SA_STATUS       (PSC_SA_STATUS),
        .PSC_SD_IF_READ_DATA (PSC_SD_IF_READ_DATA),
        .PSC_SD_IF_SECTOR    (PSC_SD_IF_SECTOR),
        .PSC_SD_IF_CTRL      (PSC_SD_IF_CTRL),
        .PSC_I2S_ADDR_RX     (PSC_I2S_ADDR_RX),
        .PSC_I2S_ADDR_ST     (PSC_I2S_ADDR_ST),
        .PSC_PFE_IF_DATA     (PSC_PFE_IF_DATA),
        .PSC_PFE_IF_CTRL     (PSC_PFE_IF_CTRL),
        .I2C_ADDR_INPUT      (I2C_ADDR_INPUT),
        .I2C_ADDR_STATUS     (I2C_ADDR_STATUS),
        .I2C_ADDR_OUTPUT     (I2C_ADDR_OUTPUT),
        .I2C_ADDR_CONTROL    (I2C_ADDR_CONTROL),
        .I2C_ADDR_SEQ        (I2C_ADDR_SEQ),
        .RGBZ_CONTROL        (RGBZ_CONTROL),
        .RGBZ_STATUS         (RGBZ_STATUS),
        .ENABLE_PLE          (PLE_SDRAM_LANES != 0 || PLE_LOCAL_LANES != 0),
        .PLE_SDRAM_LANES     (PLE_SDRAM_LANES),
        .PLE_RAM_BASE        (PLE_RAM_BASE),
        .PLE_GPIO_ADDRESS    (PLE_GPIO_ADDRESS),
        .PLE_BASE            (PLE_BASE)
    ) u_data_dma_ctrl (
        .clock              (clock),
        .reset_n            (reset_n),
        // CPU Data
        .cpu_rvalid         (data_mem_read_valid),
        .cpu_wvalid         (data_mem_write_valid),
        .cpu_rw             (data_mem_write_valid),
        .cpu_rw_double      (1'b0),
        .cpu_write_sel      (mem_write_sel),
        .cpu_raddr          (data_mem_read_address),
        .cpu_waddr          (data_mem_write_address),
        .cpu_data           ({32'h0, mem_write_data}),
        .cpu_ready          (dcache_ready),
        .cpu_data_out       (data_mem_read_data),
        .cpu_req_ready      (data_mem_req_ready),
        .cpu_cache_clear    (cpu_cache_clear),
        .cpu_cache_wb       (cpu_cache_wb),
        // SynapEngine
        .sa_valid           (sa_valid),    
        .sa_rw              (sa_rw),    
        .sa_addr            (sa_addr),
        .sa_data            (sa_data),
        .sa_ready           (sa_ready),
        .sa_data_out        (sa_data_out),
        .sa_req_ready       (sa_req_ready),
        // MMU
        .mmu_valid          (mmu_mem_read_valid),
        .mmu_addr           (mmu_mem_read_address),
        .mmu_ready          (mmu_mem_read_ready),
        .mmu_data_out       (mmu_mem_read_data),
        .mmu_req_ready      (mmu_data_req_ready),
        // MMIO
        .mmio_valid         (mmio_valid),
        .mmio_rw            (mmio_rw),
        .mmio_addr          (mmio_addr),
        .mmio_rdata         (mmio_rdata),
        .mmio_ready         (mmio_ready),
        .mmio_wdata         (mmio_wdata),
        // PLE
`ifdef PSC_TANG138K_DUAL_CLK
        .ple_valid          (cpu_ple_valid),
        .ple_rw             (cpu_ple_rw),
        .ple_addr           (cpu_ple_addr),
        .ple_wdata          (cpu_ple_wdata),
        .ple_ready          (cpu_ple_ready),
        .ple_rdata          (cpu_ple_rdata),
`else
        .ple_valid          (ple_valid),
        .ple_rw             (ple_rw),
        .ple_addr           (ple_addr),
        .ple_wdata          (ple_wdata),
        .ple_ready          (ple_ready),
        .ple_rdata          (ple_rdata),
`endif
        .ple_mem_valid      (ple_mem_valid),
        .ple_mem_rw         (ple_mem_rw),
        .ple_mem_addr       (ple_mem_addr),
        .ple_mem_wdata      (ple_mem_wdata),
        .ple_mem_ready      (ple_mem_ready),
        .ple_mem_rdata      (ple_mem_rdata),
        .ple_mem_rline      (ple_mem_rline),
        // PLE 専用キャッシュを先に書き戻す
`ifdef PSC_TANG138K_DUAL_CLK
        .ple_flush_valid    (cpu_flush),
        .ple_flush_done     (cpu_flush_done),
`else
        .ple_flush_valid    (ple_flush_valid),
        .ple_flush_done     (ple_flush_done),
`endif
        // 256b 側
        .mem_req_ready      (1'b1),             // 1'b1 fix
        .mem_valid          (d_mem_valid256),
        .mem_rw             (d_mem_rw256),
        .mem_ready          (d_mem_ready256),
        .mem_data_in        (d_mem_rdata256),
        .mem_addr           (d_mem_addr256),
        .mem_data_out       (d_mem_wdata256),
        // CACHE MONITOR
        .cache_hit_pulse    (data_cache_hit_pulse),
        .cache_miss_pulse   (data_cache_miss_pulse)
    );

    // ============================================================
    // D-Cache completion and unused AXI tie-offs
    // ============================================================

    wire d_cache_rd_ready;
    wire d_cache_wr_ready;
`ifdef PSC_TANG138K_DUAL_CLK
    wire bus_i_valid, bus_i_ready, bus_d_valid, bus_d_write;
    wire [31:0] bus_i_addr, bus_d_addr;
    wire [255:0] bus_i_rdata, bus_d_rdata, bus_d_wdata;
    tang138k_cdc #(.REQ(32), .RSP(256), .PULSE(1)) u_icache_cdc (
        .reset_n(reset_n),
        .src_clk(clock), .src_valid(p_mem_valid256 && !p_mem_rw256), .src_done(p_mem_ready256),
        .src_data(p_mem_addr256), .src_result(p_mem_rdata256),
        .dst_clk(clock_bus), .dst_valid(bus_i_valid), .dst_done(bus_i_ready),
        .dst_data(bus_i_addr), .dst_result(bus_i_rdata)
    );
    tang138k_cdc #(.REQ(289), .RSP(256), .PULSE(1)) u_dcache_cdc (
        .reset_n(reset_n),
        .src_clk(clock), .src_valid(d_mem_valid256), .src_done(d_mem_ready256),
        .src_data({d_mem_rw256,d_mem_addr256,d_mem_wdata256}), .src_result(d_mem_rdata256),
        .dst_clk(clock_bus), .dst_valid(bus_d_valid), .dst_done(d_cache_rd_ready | d_cache_wr_ready),
        .dst_data({bus_d_write,bus_d_addr,bus_d_wdata}), .dst_result(bus_d_rdata)
    );
`else
    assign d_mem_ready256 = d_cache_rd_ready | d_cache_wr_ready;
`endif
    
    // ============================================================
    // Bridge (256b ⇄ AXI4-M(32b)) と AXI配線
    // ============================================================
    localparam integer SYS_ADDR_WIDTH = 32;
    localparam integer AXI_ID_WIDTH   = 1;
    localparam integer AXI_DATA_WIDTH = 32;

    wire         data_cache_hit_pulse;
    wire         data_cache_miss_pulse;

    // ---------------- Bridge (AXI Master, 32-bit) ----------------
    PSC_RV32_CacheAXI #(
        .ADDR_WIDTH         (SYS_ADDR_WIDTH),
        .ID_WIDTH           (AXI_ID_WIDTH),
        .DATA_WIDTH         (AXI_DATA_WIDTH),
        .ENABLE_PLE_PORT    (PRIVATE_PLE_CACHE)
    ) shared_axi_bridge (
        .clock              (fabric_clock),
        .reset_n            (reset_n),

        // Independent cache line ports; all transactions use p_axi_*.
`ifdef PSC_TANG138K_DUAL_CLK
        .i_read_valid       (bus_i_valid),
        .i_read_ready       (bus_i_ready),
        .i_read_addr        (bus_i_addr),
        .i_read_data        (bus_i_rdata),
        .d_read_valid       (bus_d_valid && !bus_d_write),
        .d_read_ready       (d_cache_rd_ready),
        .d_read_addr        (bus_d_addr),
        .d_read_data        (bus_d_rdata),
        .d_write_valid      (bus_d_valid && bus_d_write),
        .d_write_ready      (d_cache_wr_ready),
        .d_write_addr       (bus_d_addr),
        .d_write_data       (bus_d_wdata),
`else
        .i_read_valid       (p_mem_valid256 & ~p_mem_rw256),
        .i_read_ready       (p_mem_ready256),
        .i_read_addr        (p_mem_addr256),
        .i_read_data        (p_mem_rdata256),
        .d_read_valid       (d_mem_valid256 & ~d_mem_rw256),
        .d_read_ready       (d_cache_rd_ready),
        .d_read_addr        (d_mem_addr256),
        .d_read_data        (d_mem_rdata256),
        .d_write_valid      (d_mem_valid256 & d_mem_rw256),
        .d_write_ready      (d_cache_wr_ready),
        .d_write_addr       (d_mem_addr256),
        .d_write_data       (d_mem_wdata256),
`endif
        // PLE 専用キャッシュのライン転送ポート
        .ple_valid          (ple_axi_valid),
        .ple_write          (ple_axi_write),
        .ple_addr           (ple_axi_addr),
        .ple_wdata          (ple_axi_wdata),
        .ple_ready          (ple_axi_ready),
        .ple_rdata          (ple_axi_rdata),

        // AXI4 Master (to SDRAM AXI-S)
        .m_axi_awid         (p_axi_awid),
        .m_axi_awaddr       (p_axi_awaddr),
        .m_axi_awlen        (p_axi_awlen),
        .m_axi_awsize       (p_axi_awsize),
        .m_axi_awburst      (p_axi_awburst),
        .m_axi_awvalid      (p_axi_awvalid),
        .m_axi_awready      (p_axi_awready),

        .m_axi_wdata        (p_axi_wdata),
        .m_axi_wstrb        (p_axi_wstrb),
        .m_axi_wlast        (p_axi_wlast),
        .m_axi_wvalid       (p_axi_wvalid),
        .m_axi_wready       (p_axi_wready),

        .m_axi_bid          (p_axi_bid),
        .m_axi_bresp        (p_axi_bresp),
        .m_axi_bvalid       (p_axi_bvalid),
        .m_axi_bready       (p_axi_bready),

        .m_axi_arid         (p_axi_arid),
        .m_axi_araddr       (p_axi_araddr),
        .m_axi_arlen        (p_axi_arlen),
        .m_axi_arsize       (p_axi_arsize),
        .m_axi_arburst      (p_axi_arburst),
        .m_axi_arvalid      (p_axi_arvalid),
        .m_axi_arready      (p_axi_arready),

        .m_axi_rid          (p_axi_rid),
        .m_axi_rdata        (p_axi_rdata),
        .m_axi_rresp        (p_axi_rresp),
        .m_axi_rlast        (p_axi_rlast),
        .m_axi_rvalid       (p_axi_rvalid),
        .m_axi_rready       (p_axi_rready)
    );

    //==========================================================
    // CPU monitor
    //==========================================================

    // CPU Monitor
    PSC_RV32_Monitor #(
        .CLK_FREQ_MHz       (80)
    ) u_cpu_monitor (
        .clock              (clock),
        .reset_n            (reset_n),

        // CSR
        .PSC_CPU_MON_CTRL           (csr_CPU_MON_CTRL),
        .PSC_CPU_MON_CYCLE          (csr_CPU_MON_CYCLE),
        // CACHE MONITOR
        .program_cache_hit_pulse    (program_cache_hit_pulse),
        .program_cache_miss_pulse   (program_cache_miss_pulse),
        .data_cache_hit_pulse       (data_cache_hit_pulse),
        .data_cache_miss_pulse      (data_cache_miss_pulse)
    );

endmodule
