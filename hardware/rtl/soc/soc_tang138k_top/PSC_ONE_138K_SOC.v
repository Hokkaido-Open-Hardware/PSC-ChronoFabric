`timescale 1ns / 1ps

// Phase Flow Engine OFF mode
//`define PFE_OFF

// Yosys mode
//`define YOSYS

// CPU_RV64 mode
//`define CPU_RV64

module PSC_ONE_138K_SOC #(
    parameter integer CLK_FREQ     = 80,
    parameter integer ADDR_WIDTH   = 32,
    parameter integer ID_WIDTH     = 1,
    parameter integer DATA_WIDTH   = 32,   // AXI Data bus. fixed 32bit Bus

    // MMIO MASK BITS
    parameter [ADDR_WIDTH-1:0]  MMMIO_BASK_BITS     = 32'h1000_FFFF,
    // MMIO アドレス（0なら無効）
    parameter [ADDR_WIDTH-1:0]  UART_ADDRESS_TX     = 32'h1000_0000,
    parameter [ADDR_WIDTH-1:0]  UART_ADDRESS_RX     = 32'h1000_0004,
    parameter [ADDR_WIDTH-1:0]  UART_ADDRESS_ST     = 32'h1000_0008,
    parameter [ADDR_WIDTH-1:0]  UART_ADDRESS_CT     = 32'h1000_000C,
    parameter [ADDR_WIDTH-1:0]  PIO_ADDRESS         = 32'h1000_1000,
    parameter [ADDR_WIDTH-1:0]  TIMER_WRITE_ADDR    = 32'h1000_2000,
    parameter [ADDR_WIDTH-1:0]  TIMER_READ_ADDR     = 32'h1000_2004,
    parameter [ADDR_WIDTH-1:0]  TIMER_ST_ADDR       = 32'h1000_2008,
    parameter [ADDR_WIDTH-1:0]  LCD_PIXS_DATA       = 32'h1000_3000,
    parameter [ADDR_WIDTH-1:0]  LCD_PIXS_ST         = 32'h1000_3004,
    parameter [ADDR_WIDTH-1:0]  LED_ADDRESS         = 32'h1000_4000,
    parameter [ADDR_WIDTH-1:0]  PSC_SA_CTRL         = 32'h0,
    parameter [ADDR_WIDTH-1:0]  PSC_SA_STATUS       = 32'h0,
    parameter [ADDR_WIDTH-1:0]  PSC_SD_IF_READ_DATA = 32'h1000_6000,
    parameter [ADDR_WIDTH-1:0]  PSC_SD_IF_SECTOR    = 32'h1000_6004,
    parameter [ADDR_WIDTH-1:0]  PSC_SD_IF_CTRL      = 32'h1000_6008,
    parameter [ADDR_WIDTH-1:0]  PSC_I2S_ADDR_RX     = 32'h1000_7000,
    parameter [ADDR_WIDTH-1:0]  PSC_I2S_ADDR_ST     = 32'h1000_7004,
    parameter [ADDR_WIDTH-1:0]  PSC_PFE_IF_DATA     = 32'h1000_8000,    // TBD
    parameter [ADDR_WIDTH-1:0]  PSC_PFE_IF_CTRL     = 32'h1000_8004,    // TBD
    parameter [ADDR_WIDTH-1:0]  I2C_ADDR_INPUT      = 32'h1000_9000,
    parameter [ADDR_WIDTH-1:0]  I2C_ADDR_STATUS     = 32'h1000_9004,
    parameter [ADDR_WIDTH-1:0]  I2C_ADDR_OUTPUT     = 32'h1000_9008,
    parameter [ADDR_WIDTH-1:0]  I2C_ADDR_CONTROL    = 32'h1000_900C,
    parameter [ADDR_WIDTH-1:0]  I2C_ADDR_SEQ        = 32'h1000_9010,
    parameter [ADDR_WIDTH-1:0]  RGBZ_CONTROL        = 32'h1000_A000,
    parameter [ADDR_WIDTH-1:0]  RGBZ_STATUS         = 32'h1000_A004,
    parameter [ADDR_WIDTH-1:0]  PLE_BASE            = 32'h1000_B000,
    parameter [ADDR_WIDTH-1:0]  PLE_GPIO_ADDRESS    = 32'h1000_C000,
    parameter integer PSC_CACHE_2WAY                = 0,
    parameter integer PSC_CACHE_IO_2WAY             = 0,
    parameter integer ICACHE_TAGLSB                 = 12,
    parameter integer DCACHE_TAGLSB                 = 10,
    parameter integer PLE_CACHE_KIB                 = 64,
    parameter ENABLE_SV32_TLB                       = 1'b0,
    parameter ENABLE_RGBZ                           = 1'b0,
    parameter DECODE_RGBZ_MMIO                      = ENABLE_RGBZ,
    parameter integer PLE_GPIO_WIDTH                = 32,
    parameter PLE_PE_COUNT                          = 8,     // Supported PE counts: 1, 2, 4, 8. Board tops may override.
    parameter PLE_BANKED_RF                         = 0,
    parameter PLE_SDRAM                             = 1,
    parameter [31:0] PLE_RAM_BASE                   = 32'h0012_0000,
    parameter PLE_SEPARATE_CLOCK                    = 0,
    parameter integer PLE_L1_ROWS                   = 0,
    parameter PLE_TILE_DMA                          = 0
)(
    // ==== RV32IS CPU IF ====
    input  wire         clock,
    input  wire         clock_RISCV,

    inout  wire         FLASH_SPI_CSN,
    inout  wire         FLASH_SPI_MISO,
    inout  wire         FLASH_SPI_MOSI,
    inout  wire         FLASH_SPI_CLK,
    inout  wire         FLASH_SPI_HOLDN,
    inout  wire         FLASH_SPI_WPN,

    input  wire         TCK_IN,
    input  wire         TMS_IN,
    input  wire         TRST_IN,
    input  wire         TDI_IN,
    output wire         TDO_OUT,
    output wire         TDO_OE,

    input  wire         UART2_RXD,
    output wire         UART2_TXD,

`ifndef COCOTB_SIM
    input  wire         AHB_CLK,
    input  wire         APB_CLK,
    input  wire         RTC_CLK,
    input  wire         ae350_pll_lock,
`endif

    input  wire         reset_n,
    input  wire         cpu_stop,
    input  wire         sdram_init_fin,
    output wire         Boot_rom_done,

    // ---- UART(RS-232C) ----
    input  wire         UART_RXD,
    output wire         UART_TXD,

    // ---------------- PSC-ONE I2C ----------------
    input  wire         PSCONE_SCL,
    input  wire         PSCONE_SDA,
    output wire         PSCONE_SDA_DRIVE_LOW,

    // ---------------- PSC-ONE SW ----------------
    input wire          PSCONE_SW1,
    input wire          PSCONE_SW2,

    // ------------------ I2S ------------------
    output  wire        I2S_SCK,
    output  wire        I2S_WS,
    output  wire        I2S_LR,
    input  wire         I2S_SD,

    // ---- SD-CARD I/F ----
    output wire         SD_D3,
    output wire         SD_CLK,
    output wire         SD_CMD,
    input  wire         SD_D0,  // sd_miso

    // ---------------- PSC-ONE LCD ----------------
    output wire         PSCONE_LCD_CS,
    output wire         PSCONE_LCD_RST,
    output wire         PSCONE_LCD_BL,
    output wire         PSCONE_LCD_DC,
    output wire         PSCONE_LCD_SCK,
    output wire         PSCONE_LCD_SDI,
    input  wire         PSCONE_LCD_SDO,

    // ---------------- PSC-ONE TP ----------------
    input  wire         PSCONE_TP_PEN,
    input  wire         PSCONE_TP_TDO,
    output wire         PSCONE_TP_TDI,
    output wire         PSCONE_TP_TCS,
    output wire         PSCONE_TP_TCK,

    // ------------------ LEDs ------------------
    output wire [5:0]   PSCONE_LED_OUT,

    // ------------------ PLE ------------------
    input  wire         ple_core_clock,
    input  wire         PLE_CLK,
    inout  wire [PLE_GPIO_WIDTH-1:0] PLE_GPIO,

    // ---------------- Program AXI I/F ----------------
    output wire [ID_WIDTH-1:0]       p_axi_awid,
    output wire [ADDR_WIDTH-1:0]     p_axi_awaddr,
    output wire [7:0]                p_axi_awlen,
    output wire [2:0]                p_axi_awsize,
    output wire [1:0]                p_axi_awburst,
    output wire                      p_axi_awvalid,
    input  wire                      p_axi_awready,
    output wire [DATA_WIDTH-1:0]     p_axi_wdata,
    output wire [(DATA_WIDTH/8)-1:0] p_axi_wstrb,
    output wire                      p_axi_wlast,
    output wire                      p_axi_wvalid,
    input  wire                      p_axi_wready,
    input  wire [ID_WIDTH-1:0]       p_axi_bid,
    input  wire [1:0]                p_axi_bresp,
    input  wire                      p_axi_bvalid,
    output wire                      p_axi_bready,
    output wire [ID_WIDTH-1:0]       p_axi_arid,
    output wire [ADDR_WIDTH-1:0]     p_axi_araddr,
    output wire [7:0]                p_axi_arlen,
    output wire [2:0]                p_axi_arsize,
    output wire [1:0]                p_axi_arburst,
    output wire                      p_axi_arvalid,
    input  wire                      p_axi_arready,
    input  wire [ID_WIDTH-1:0]       p_axi_rid,
    input  wire [DATA_WIDTH-1:0]     p_axi_rdata,
    input  wire [1:0]                p_axi_rresp,
    input  wire                      p_axi_rlast,
    input  wire                      p_axi_rvalid,
    output wire                      p_axi_rready,

    // ---------------- DMA / SA AXI I/F ----------------
    output wire [ID_WIDTH-1:0]       dma_axi_awid,
    output wire [ADDR_WIDTH-1:0]     dma_axi_awaddr,
    output wire [7:0]                dma_axi_awlen,
    output wire [2:0]                dma_axi_awsize,
    output wire [1:0]                dma_axi_awburst,
    output wire                      dma_axi_awvalid,
    input  wire                      dma_axi_awready,
    output wire [DATA_WIDTH-1:0]     dma_axi_wdata,
    output wire [(DATA_WIDTH/8)-1:0] dma_axi_wstrb,
    output wire                      dma_axi_wlast,
    output wire                      dma_axi_wvalid,
    input  wire                      dma_axi_wready,
    input  wire [ID_WIDTH-1:0]       dma_axi_bid,
    input  wire [1:0]                dma_axi_bresp,
    input  wire                      dma_axi_bvalid,
    output wire                      dma_axi_bready,
    output wire [ID_WIDTH-1:0]       dma_axi_arid,
    output wire [ADDR_WIDTH-1:0]     dma_axi_araddr,
    output wire [7:0]                dma_axi_arlen,
    output wire [2:0]                dma_axi_arsize,
    output wire [1:0]                dma_axi_arburst,
    output wire                      dma_axi_arvalid,
    input  wire                      dma_axi_arready,
    input  wire [ID_WIDTH-1:0]       dma_axi_rid,
    input  wire [DATA_WIDTH-1:0]     dma_axi_rdata,
    input  wire [1:0]                dma_axi_rresp,
    input  wire                      dma_axi_rlast,
    input  wire                      dma_axi_rvalid,
    output wire                      dma_axi_rready,

    // ---------------- Boot ROM AXI I/F ----------------
    output wire [ID_WIDTH-1:0]       bt_axi_awid,
    output wire [ADDR_WIDTH-1:0]     bt_axi_awaddr,
    output wire [7:0]                bt_axi_awlen,
    output wire [2:0]                bt_axi_awsize,
    output wire [1:0]                bt_axi_awburst,
    output wire                      bt_axi_awvalid,
    input  wire                      bt_axi_awready,
    output wire [DATA_WIDTH-1:0]     bt_axi_wdata,
    output wire [(DATA_WIDTH/8)-1:0] bt_axi_wstrb,
    output wire                      bt_axi_wlast,
    output wire                      bt_axi_wvalid,
    input  wire                      bt_axi_wready,
    input  wire [ID_WIDTH-1:0]       bt_axi_bid,
    input  wire [1:0]                bt_axi_bresp,
    input  wire                      bt_axi_bvalid,
    output wire                      bt_axi_bready,
    output wire [ID_WIDTH-1:0]       bt_axi_arid,
    output wire [ADDR_WIDTH-1:0]     bt_axi_araddr,
    output wire [7:0]                bt_axi_arlen,
    output wire [2:0]                bt_axi_arsize,
    output wire [1:0]                bt_axi_arburst,
    output wire                      bt_axi_arvalid,
    input  wire                      bt_axi_arready,
    input  wire [ID_WIDTH-1:0]       bt_axi_rid,
    input  wire [DATA_WIDTH-1:0]     bt_axi_rdata,
    input  wire [1:0]                bt_axi_rresp,
    input  wire                      bt_axi_rlast,
    input  wire                      bt_axi_rvalid,
    output wire                      bt_axi_rready,
    output wire                      rgbz_start,
    input wire [3:0]                 rgbz_status
);

    localparam [31:0] DMA_BASE = 32'h1000_5000;
    // The touch controller is not selected by the PSC LCD controller.
    assign PSCONE_TP_TCS = 1'b1;
    assign PSCONE_TP_TDI = 1'b0;
    assign PSCONE_TP_TCK = 1'b0;
    assign PSCONE_LCD_BL = 1'b1;

    // LED（MMIO）
    wire [7:0] LED_external_out;
	//assign  PSCONE_LED_OUT = {LED_external_out[2:0], PSCONE_TP_PEN, PSCONE_SW1, PSCONE_SW2};
	assign  PSCONE_LED_OUT = ~LED_external_out[5:0];

    // --------------------------------
    // MMIO bus
    // --------------------------------
    wire [31:0] mmio_addr;
    wire [31:0] mmio_wdata;
    reg [31:0]  mmio_rdata;
    wire [31:0] mmio_rdata_pio;
    wire [31:0] mmio_rdata_ple_gpio;
    reg [31:0] ple_clock_edges;
    wire [31:0] mmio_rdata_uart;
    wire [31:0] mmio_i2c_rdata;
    wire [31:0] mmio_rdata_timer;
    wire [31:0] mmio_rdata_led;     // not used
    wire [31:0] mmio_rdata_lcd;
    wire [31:0] mmio_rdata_sd;
    wire [31:0] mmio_rdata_i2s;
    wire [31:0] mmio_rdata_pfe;

    wire [31:0] csr_DMA_CTRL, csr_DMA_WORDS, csr_DMA_SRC, csr_DMA_DST;
    wire dma_busy, dma_done;
    wire [31:0] csr_DMA_STATUS = {30'd0, dma_busy, dma_done};
    wire irq_tx, irq_uart_cpu;
`ifndef COCOTB_SIM
    wire ple_select = mmio_addr[31:8] == PLE_BASE[31:8] ||
                      mmio_addr == PLE_BASE + 256 || mmio_addr == PLE_BASE + 260 ||
                      ((PLE_L1_ROWS != 0 || PLE_CACHE_KIB > 64) &&
                       !mmio_rw && mmio_addr >= PLE_BASE + 264 && mmio_addr <= PLE_BASE + 292);
    wire ple_ready, ple_irq;
    wire [31:0] ple_rdata;
`endif
    
    always @(*) begin
        case(mmio_addr)    // byte address.
`ifndef COCOTB_SIM
            DMA_BASE:            mmio_rdata = csr_DMA_CTRL;
            DMA_BASE + 4:        mmio_rdata = csr_DMA_WORDS;
            DMA_BASE + 8:        mmio_rdata = csr_DMA_SRC;
            DMA_BASE + 12:       mmio_rdata = csr_DMA_DST;
            DMA_BASE + 16:       mmio_rdata = csr_DMA_STATUS;
            LED_ADDRESS:         mmio_rdata = {24'd0,LED_external_out};
            PIO_ADDRESS + 4:     mmio_rdata = mmio_rdata_pio;
`endif
            PIO_ADDRESS:         mmio_rdata = mmio_rdata_pio;
            PLE_GPIO_ADDRESS + 8: mmio_rdata = ple_clock_edges;
            PLE_GPIO_ADDRESS,
            PLE_GPIO_ADDRESS + 4: mmio_rdata = mmio_rdata_ple_gpio;
            UART_ADDRESS_TX:     mmio_rdata = mmio_rdata_uart;
            UART_ADDRESS_RX:     mmio_rdata = mmio_rdata_uart;
            UART_ADDRESS_ST:     mmio_rdata = mmio_rdata_uart;
            UART_ADDRESS_CT:     mmio_rdata = mmio_rdata_uart;
            LCD_PIXS_ST:         mmio_rdata = mmio_rdata_lcd;
            PSC_SD_IF_READ_DATA: mmio_rdata = mmio_rdata_sd;
            PSC_SD_IF_SECTOR:    mmio_rdata = mmio_rdata_sd;
            PSC_SD_IF_CTRL:      mmio_rdata = mmio_rdata_sd;
            PSC_I2S_ADDR_RX:     mmio_rdata = mmio_rdata_i2s;
            PSC_I2S_ADDR_ST:     mmio_rdata = mmio_rdata_i2s;
            TIMER_READ_ADDR:     mmio_rdata = mmio_rdata_timer;
            TIMER_ST_ADDR:       mmio_rdata = mmio_rdata_timer;
            PSC_PFE_IF_DATA:     mmio_rdata = mmio_rdata_pfe;
            PSC_PFE_IF_CTRL:     mmio_rdata = mmio_rdata_pfe;
            I2C_ADDR_INPUT:      mmio_rdata = mmio_i2c_rdata;
            I2C_ADDR_STATUS:     mmio_rdata = mmio_i2c_rdata;
            I2C_ADDR_OUTPUT:     mmio_rdata = mmio_i2c_rdata;
            I2C_ADDR_CONTROL:    mmio_rdata = mmio_i2c_rdata;
            I2C_ADDR_SEQ:        mmio_rdata = mmio_i2c_rdata;
            I2C_ADDR_SEQ + 4:    mmio_rdata = mmio_i2c_rdata;
            I2C_ADDR_SEQ + 8:    mmio_rdata = mmio_i2c_rdata;
            I2C_ADDR_SEQ + 12:   mmio_rdata = mmio_i2c_rdata;
            RGBZ_CONTROL:        mmio_rdata = ENABLE_RGBZ ? 32'h5247425a : 0; // RGBZ signature
            RGBZ_STATUS:         mmio_rdata = ENABLE_RGBZ ? {28'b0,rgbz_status} : 0;
`ifndef COCOTB_SIM
            default: mmio_rdata = ple_select ? ple_rdata : 32'd0;
`else
            default: mmio_rdata = 32'd0;
`endif
        endcase
    end

    //==========================================================
    // RISC-V CPU: 
    // PSC_RV32IS_core_cache_axi
    //==========================================================
    wire    mmio_valid;
    wire    mmio_rw;
    wire    mmio_rready_pio;
    wire    mmio_wready_pio;
    wire    mmio_rready_ple_gpio;
    wire    mmio_wready_ple_gpio;
    wire    mmio_rready_uart;
    wire    mmio_wready_uart;
    wire    mmio_i2c_wready;
    wire    mmio_i2c_rready;
    wire    mmio_wready_timer;
    wire    mmio_rready_timer;
    wire    mmio_rready_sd;
    wire    mmio_wready_sd;
    wire    mmio_rready_i2s;
    wire    mmio_wready_i2s;
    wire    mmio_rready_led;
    wire    mmio_wready_led;
    wire    mmio_rready_lcd;
    wire    mmio_wready_lcd;
    wire    mmio_rready_pfe;
    wire    mmio_wready_pfe;

    assign rgbz_start = ENABLE_RGBZ && mmio_valid && mmio_rw &&
                        mmio_addr == RGBZ_CONTROL && mmio_wdata[0];
    wire rgbz_ready = DECODE_RGBZ_MMIO && mmio_valid &&
                      (mmio_addr == RGBZ_CONTROL || mmio_addr == RGBZ_STATUS);
    wire    mmio_ready = (mmio_valid && !mmio_rw && mmio_addr == PLE_GPIO_ADDRESS + 8) | rgbz_ready |
`ifndef COCOTB_SIM
                ple_ready |
                (mmio_valid && mmio_addr >= DMA_BASE && mmio_addr <= DMA_BASE + 16) |
`endif
                mmio_rready_pio | mmio_wready_pio |
                mmio_rready_ple_gpio | mmio_wready_ple_gpio |
                mmio_rready_uart | mmio_wready_uart |
                mmio_i2c_rready  | mmio_i2c_wready |
                mmio_wready_timer | mmio_rready_timer |
                mmio_rready_sd | 
                mmio_rready_i2s | 
                mmio_wready_i2s | 
                mmio_wready_led | 
                mmio_rready_led | 
                mmio_rready_lcd | 
                mmio_wready_lcd |
                mmio_rready_pfe |
                mmio_wready_pfe |
                mmio_wready_sd;

`ifndef COCOTB_SIM
    // The SPI flash is the AE350 instruction memory. Do not copy the
    // CPU_V1 test ROM into live DDR. Release the core after calibration.
    wire ae350_ready = reset_n && sdram_init_fin && ae350_pll_lock;
    reg [7:0] reset_pipe;
    always @(posedge clock or negedge ae350_ready)
        if (!ae350_ready) reset_pipe <= 0;
        else reset_pipe <= {reset_pipe[6:0], 1'b1};
    wire ae350_rstn = reset_pipe[7];
    assign Boot_rom_done = ae350_rstn;

    // The hardware boots from flash, freeing the boot AXI port (ch2).
    wire line_valid, line_write, line_ready;
    wire [31:0] line_addr;
    wire [255:0] line_wdata, line_rdata;
    wire engine_clk = PLE_SEPARATE_CLOCK ? ple_core_clock : clock;
    wire engine_reset_n, engine_valid, engine_wr, engine_ready;
    wire [8:0] engine_addr;
    wire [31:0] engine_wdata, engine_data;
    wire cache_valid, cache_write, cache_ready;
    wire [31:0] cache_addr;
    wire [255:0] cache_wdata, cache_rdata;
    generate if (PLE_SEPARATE_CLOCK) begin : split
        // Same reset source as the AXI adapter, released locally on PLE edges.
        (* ASYNC_REG = "TRUE" *) reg [2:0] reset_sync;
        always @(posedge ple_core_clock or negedge ae350_ready)
            if (!ae350_ready) reset_sync <= 0;
            else reset_sync <= {reset_sync[1:0], 1'b1};
        assign engine_reset_n = reset_sync[2];

        PSC_AE350_PLE_cdc mmio_cdc (
            .src_clk(clock), .src_reset_n(ae350_rstn),
            .src_valid(mmio_valid && ple_select),
            .src_request({mmio_rw,mmio_addr[8:0],mmio_wdata}),
            .src_ready(ple_ready), .src_result(ple_rdata),
            .dst_clk(engine_clk), .dst_reset_n(engine_reset_n),
            .dst_valid(engine_valid), .dst_request({engine_wr,engine_addr,engine_wdata}),
            .dst_ready(engine_ready), .dst_result(engine_data)
        );
        PSC_AE350_PLE_cdc #(.REQUEST_BITS(289), .REPLY_BITS(256), .HOLD_VALID(0)) line_cdc (
            .src_clk(engine_clk), .src_reset_n(engine_reset_n),
            .src_valid(cache_valid), .src_request({cache_write,cache_addr,cache_wdata}),
            .src_ready(cache_ready), .src_result(cache_rdata),
            .dst_clk(clock), .dst_reset_n(ae350_rstn),
            .dst_valid(line_valid), .dst_request({line_write,line_addr,line_wdata}),
            .dst_ready(line_ready), .dst_result(line_rdata)
        );
    end else begin : shared
        assign engine_reset_n = ae350_rstn;
        assign engine_valid = mmio_valid && ple_select;
        assign {engine_wr,engine_addr,engine_wdata} = {mmio_rw,mmio_addr[8:0],mmio_wdata};
        assign {ple_ready,ple_rdata} = {engine_ready,engine_data};
        assign {line_valid,line_write,line_addr,line_wdata} = {cache_valid,cache_write,cache_addr,cache_wdata};
        assign {cache_ready,cache_rdata} = {line_ready,line_rdata};
    end endgenerate

    PSC_AE350_PLE #(
        .PE_COUNT(PLE_PE_COUNT), .CACHE_KIB(PLE_CACHE_KIB),
        .BASE(PLE_RAM_BASE), .TILE_DMA(PLE_TILE_DMA), .L1_ROWS(PLE_L1_ROWS)
    ) u_ple (
        .clock(engine_clk), .reset_n(engine_reset_n),
        .valid(engine_valid), .wr(engine_wr),
        .addr(engine_addr), .wdata(engine_wdata),
        .ready(engine_ready), .rdata(engine_data), .irq(ple_irq),
        .axi_valid(cache_valid), .axi_write(cache_write), .axi_addr(cache_addr),
        .axi_wdata(cache_wdata), .axi_ready(cache_ready), .axi_rdata(cache_rdata)
    );


    //==========================================================
    // PSC-ONE: AXI
    //==========================================================
    PSC_RV32_CacheAXI #(
        .ID_WIDTH           (ID_WIDTH),
        .ENABLE_PLE_PORT    (1)
    ) u_ple_axi (
        // ---- Clock / Reset ----
        .clock              (clock),                // input
        .reset_n            (ae350_rstn),           // input

        // ---- I-Cache (unused) ----
        .i_read_valid       (1'b0),                 // input
        .i_read_addr        (32'd0),                // input [31:0]
        .i_read_ready       (),                     // output
        .i_read_data        (),                     // output [255:0]

        // ---- D-Cache (unused) ----
        .d_read_valid       (1'b0),                 // input
        .d_read_addr        (32'd0),                // input [31:0]
        .d_read_ready       (),                     // output
        .d_read_data        (),                     // output [255:0]
        .d_write_valid      (1'b0),                 // input
        .d_write_addr       (32'd0),                // input [31:0]
        .d_write_data       (256'd0),               // input [255:0]
        .d_write_ready      (),                     // output

        // ---- PLE ----
        .ple_valid          (line_valid),           // input
        .ple_write          (line_write),           // input
        .ple_addr           (line_addr),            // input [31:0]
        .ple_wdata          (line_wdata),           // input [255:0]
        .ple_ready          (line_ready),           // output
        .ple_rdata          (line_rdata),           // output [255:0]

        // ---- AXI Write Address ----
        .m_axi_awid         (bt_axi_awid),          // output [ID_WIDTH-1:0]
        .m_axi_awaddr       (bt_axi_awaddr),        // output [31:0]
        .m_axi_awlen        (bt_axi_awlen),         // output [7:0]
        .m_axi_awsize       (bt_axi_awsize),        // output [2:0]
        .m_axi_awburst      (bt_axi_awburst),       // output [1:0]
        .m_axi_awvalid      (bt_axi_awvalid),       // output
        .m_axi_awready      (bt_axi_awready),       // input

        // ---- AXI Write Data ----
        .m_axi_wdata        (bt_axi_wdata),         // output [31:0]
        .m_axi_wstrb        (bt_axi_wstrb),         // output [3:0]
        .m_axi_wlast        (bt_axi_wlast),         // output
        .m_axi_wvalid       (bt_axi_wvalid),        // output
        .m_axi_wready       (bt_axi_wready),        // input

        // ---- AXI Write Response ----
        .m_axi_bid          (bt_axi_bid),           // input [ID_WIDTH-1:0]
        .m_axi_bresp        (bt_axi_bresp),         // input [1:0]
        .m_axi_bvalid       (bt_axi_bvalid),        // input
        .m_axi_bready       (bt_axi_bready),        // output

        // ---- AXI Read Address ----
        .m_axi_arid         (bt_axi_arid),          // output [ID_WIDTH-1:0]
        .m_axi_araddr       (bt_axi_araddr),        // output [31:0]
        .m_axi_arlen        (bt_axi_arlen),         // output [7:0]
        .m_axi_arsize       (bt_axi_arsize),        // output [2:0]
        .m_axi_arburst      (bt_axi_arburst),       // output [1:0]
        .m_axi_arvalid      (bt_axi_arvalid),       // output
        .m_axi_arready      (bt_axi_arready),       // input

        // ---- AXI Read Data ----
        .m_axi_rid          (bt_axi_rid),           // input [ID_WIDTH-1:0]
        .m_axi_rdata        (bt_axi_rdata),         // input [31:0]
        .m_axi_rresp        (bt_axi_rresp),         // input [1:0]
        .m_axi_rlast        (bt_axi_rlast),         // input
        .m_axi_rvalid       (bt_axi_rvalid),        // input
        .m_axi_rready       (bt_axi_rready)         // output
    );

    wire [63:0] DDR_HRDATA, DDR_HWDATA;
    wire [31:0] DDR_HADDR, EXTS_HADDR, EXTS_HWDATA, EXTS_HRDATA;
    wire [2:0] DDR_HSIZE, EXTS_HSIZE;
    wire [1:0] DDR_HTRANS, EXTS_HTRANS;
    wire DDR_HCLK, DDR_HRSTN, DDR_HREADY, DDR_HRESP, DDR_HWRITE;
    wire EXTS_HCLK, EXTS_HRSTN, EXTS_HSEL, EXTS_HREADY, EXTS_HRESP, EXTS_HWRITE;

    // GP_INT is sampled on APB_CLK. All three sources are pending levels
    // held until software acknowledgement.
    (* ASYNC_REG = "TRUE" *) reg [1:0] ple_irq_sync, timer_irq_sync, uart_irq_sync;
    always @(posedge APB_CLK or negedge EXTS_HRSTN) begin
        if (!EXTS_HRSTN) begin
            ple_irq_sync <= 0;
            timer_irq_sync <= 0;
            uart_irq_sync <= 0;
        end else begin
            ple_irq_sync <= {ple_irq_sync[0], ple_irq};
            timer_irq_sync <= {timer_irq_sync[0], irq_tx};
            uart_irq_sync <= {uart_irq_sync[0], irq_uart_cpu};
        end
    end

    RiscV_AE350_SOC_Top u_RiscV_AE350_SOC_Top (
        // ---- SPI Flash ----
        .FLASH_SPI_CSN      (FLASH_SPI_CSN),        // inout
        .FLASH_SPI_MISO     (FLASH_SPI_MISO),       // inout
        .FLASH_SPI_MOSI     (FLASH_SPI_MOSI),       // inout
        .FLASH_SPI_CLK      (FLASH_SPI_CLK),        // inout
        .FLASH_SPI_HOLDN    (FLASH_SPI_HOLDN),      // inout
        .FLASH_SPI_WPN      (FLASH_SPI_WPN),        // inout

        // ---- JTAG ----
        .TCK_IN             (TCK_IN),               // input
        .TMS_IN             (TMS_IN),               // input
        .TRST_IN            (TRST_IN),              // input
        .TDI_IN             (TDI_IN),               // input
        .TDO_OUT            (TDO_OUT),              // output
        .TDO_OE             (TDO_OE),               // output

        // ---- DDR AHB ----
        .DDR_HRDATA         (DDR_HRDATA),           // input [63:0]
        .DDR_HREADY         (DDR_HREADY),           // input
        .DDR_HRESP          (DDR_HRESP),            // input
        .DDR_HADDR          (DDR_HADDR),            // output [31:0]
        .DDR_HBURST         (),                     // output [2:0]
        .DDR_HPROT          (),                     // output [3:0]
        .DDR_HSIZE          (DDR_HSIZE),            // output [2:0]
        .DDR_HTRANS         (DDR_HTRANS),           // output [1:0]
        .DDR_HWDATA         (DDR_HWDATA),           // output [63:0]
        .DDR_HWRITE         (DDR_HWRITE),           // output
        .DDR_HCLK           (DDR_HCLK),             // output
        .DDR_HRSTN          (DDR_HRSTN),            // output

        // ---- EXTS AHB ----
        .EXTS_HRDATA        (EXTS_HRDATA),          // input [31:0]
        .EXTS_HREADYIN      (EXTS_HREADY),          // input
        .EXTS_HRESP         (EXTS_HRESP),           // input
        .EXTS_HADDR         (EXTS_HADDR),           // output [31:0]
        .EXTS_HBURST        (),                     // output [2:0]
        .EXTS_HPROT         (),                     // output [3:0]
        .EXTS_HSEL          (EXTS_HSEL),            // output
        .EXTS_HSIZE         (EXTS_HSIZE),           // output [2:0]
        .EXTS_HTRANS        (EXTS_HTRANS),          // output [1:0]
        .EXTS_HWDATA        (EXTS_HWDATA),          // output [31:0]
        .EXTS_HWRITE        (EXTS_HWRITE),          // output
        .EXTS_HCLK          (EXTS_HCLK),            // output
        .EXTS_HRSTN         (EXTS_HRSTN),           // output

        // ---- EXTM AHB ----
        // PSC DMA has a dedicated DDR3 AXI channel. No external AHB master.
        .EXTM_HADDR         (32'd0),                // input [31:0]
        .EXTM_HBURST        (3'd0),                 // input [2:0]
        .EXTM_HPROT         (4'd0),                 // input [3:0]
        .EXTM_HREADY        (1'b1),                 // input
        .EXTM_HSEL          (1'b0),                 // input
        .EXTM_HSIZE         (3'd0),                 // input [2:0]
        .EXTM_HTRANS        (2'd0),                 // input [1:0]
        .EXTM_HWDATA        (64'd0),                // input [63:0]
        .EXTM_HWRITE        (1'b0),                 // input
        .EXTM_HRDATA        (),                     // output [63:0]
        .EXTM_HREADYOUT     (),                     // output
        .EXTM_HRESP         (),                     // output

        // ---- External Interrupt ----
        .EXT_INT            ({13'd0, ple_irq_sync[1], uart_irq_sync[1], timer_irq_sync[1]}),    // input [15:0]

        // ---- UART2 ----
        .UART2_TXD          (UART2_TXD),            // output
        .UART2_RXD          (UART2_RXD),            // input
        .UART2_RTSN         (),                     // output
        .UART2_CTSN         (1'b0),                 // input
        .UART2_DCDN         (1'b0),                 // input
        .UART2_DSRN         (1'b0),                 // input
        .UART2_RIN          (1'b1),                 // input
        .UART2_DTRN         (),                     // output
        .UART2_OUT1N        (),                     // output
        .UART2_OUT2N        (),                     // output

        // ---- Clock / Reset ----
        .CORE_CLK           (clock_RISCV),          // input
        .DDR_CLK            (clock),                // input
        .AHB_CLK            (AHB_CLK),              // input
        .APB_CLK            (APB_CLK),              // input
        .RTC_CLK            (RTC_CLK),              // input
        .POR_RSTN           (ae350_rstn),           // input
        .HW_RSTN            (ae350_rstn)            // input
    );

    assign p_axi_awid = 0;
    assign p_axi_arid = 0;
    assign p_axi_awsize = 3'd2;
    assign p_axi_arsize = 3'd2;
    assign p_axi_awburst = 2'b01;
    assign p_axi_arburst = 2'b01;
    assign p_axi_araddr = p_axi_awaddr;
    assign p_axi_arlen = p_axi_awlen;
    PSC_AE350_DDR u_ae350_ddr (
        .clk(DDR_HCLK), .reset_n(DDR_HRSTN),
        .haddr(DDR_HADDR), .htrans(DDR_HTRANS), .hsize(DDR_HSIZE),
        .hwrite(DDR_HWRITE), .hwdata(DDR_HWDATA), .hrdata(DDR_HRDATA),
        .hready(DDR_HREADY), .hresp(DDR_HRESP),
        .axi_addr(p_axi_awaddr), .axi_len(p_axi_awlen),
        .awvalid(p_axi_awvalid), .awready(p_axi_awready),
        .wdata(p_axi_wdata), .wstrb(p_axi_wstrb), .wlast(p_axi_wlast),
        .wvalid(p_axi_wvalid), .wready(p_axi_wready),
        .bvalid(p_axi_bvalid), .bready(p_axi_bready), .bresp(p_axi_bresp),
        .arvalid(p_axi_arvalid), .arready(p_axi_arready),
        .rvalid(p_axi_rvalid), .rready(p_axi_rready), .rdata(p_axi_rdata),
        .rresp(p_axi_rresp), .rlast(p_axi_rlast)
    );

    PSC_AE350_MMIO u_ae350_mmio (
        .hclk(EXTS_HCLK), .hreset_n(EXTS_HRSTN), .hsel(EXTS_HSEL),
        .haddr(EXTS_HADDR), .hwdata(EXTS_HWDATA), .htrans(EXTS_HTRANS),
        .hsize(EXTS_HSIZE), .hwrite(EXTS_HWRITE), .hrdata(EXTS_HRDATA),
        .hready(EXTS_HREADY), .hresp(EXTS_HRESP),
        .clock(clock), .valid(mmio_valid), .rw(mmio_rw), .addr(mmio_addr),
        .wdata(mmio_wdata), .ready(mmio_ready), .rdata(mmio_rdata),
        .hold_until_ready(ple_select)
    );

    // The AE350 cannot access CPU_V1 custom CSRs. Expose the PSC DMA
    // at EXTS + 0x5000 (start, count in words, source, destination, status).
    reg [31:0] dma_words, dma_src, dma_dst;
    reg [1:0] dma_start;
    assign csr_DMA_CTRL = {31'b0, |dma_start};
    assign csr_DMA_WORDS = dma_words;
    assign csr_DMA_SRC = dma_src;
    assign csr_DMA_DST = dma_dst;
    always @(posedge clock or negedge reset_n) begin
        if (!reset_n) begin
            dma_words <= 0;
            dma_src <= 0;
            dma_dst <= 0;
            dma_start <= 0;
        end else begin
            dma_start <= dma_start >> 1;
            if (mmio_valid && mmio_rw && !dma_busy) begin
                case (mmio_addr)
                    // The first cycle also acknowledges a previous ST_DONE.
                    DMA_BASE: if (mmio_wdata[0]) dma_start <= 2'b11;
                    DMA_BASE + 4: dma_words <= mmio_wdata;
                    DMA_BASE + 8: dma_src <= mmio_wdata;
                    DMA_BASE + 12: dma_dst <= mmio_wdata;
                    default: ;
                endcase
            end
        end
    end
`else
`ifdef PSC_TANG138K_DUAL_CLK
    // Only the cocotb CPU_V1 core and its I/D caches run at 800 MHz.
    wire cpu_io_valid, cpu_io_rw, cpu_io_done;
    wire [31:0] cpu_io_addr, cpu_io_wdata, cpu_io_rdata;
    tang138k_cdc #(.REQ(65), .PULSE(1)) u_cpu_io_cdc (
        .reset_n(reset_n),
        .src_clk(clock_RISCV), .src_valid(cpu_io_valid), .src_done(cpu_io_done),
        .src_data({cpu_io_rw,cpu_io_addr,cpu_io_wdata}), .src_result(cpu_io_rdata),
        .dst_clk(clock), .dst_valid(mmio_valid), .dst_done(mmio_ready),
        .dst_data({mmio_rw,mmio_addr,mmio_wdata}), .dst_result(mmio_rdata)
    );

    // DMA_CTRL can be asserted and cleared between two fabric edges.
    wire [31:0] cpu_dma_ctrl, cpu_dma_words, cpu_dma_src, cpu_dma_dst;
    reg dma_ctrl_d, dma_pending, dma_start_d;
    reg [1:0] irq_sync, stop_sync, status_meta, status_sync;
    wire dma_request = cpu_dma_ctrl[0] && !dma_ctrl_d;
    wire dma_accepted;
    wire [1:0] cpu_dma_status = (dma_request || dma_pending) ? 2'b10 : status_sync;
    always @(posedge clock_RISCV or negedge reset_n) begin
        if (!reset_n) begin
            dma_ctrl_d <= 0;
            dma_pending <= 0;
            irq_sync <= 0;
            stop_sync <= 2'b11;
            status_meta <= 0;
            status_sync <= 0;
        end else begin
            dma_ctrl_d <= cpu_dma_ctrl[0];
            if (dma_request) dma_pending <= 1;
            else if (dma_accepted) dma_pending <= 0;
            irq_sync <= {irq_sync[0],irq_tx | irq_uart_cpu};
            stop_sync <= {stop_sync[0],cpu_stop};
            status_meta <= csr_DMA_STATUS[1:0];
            status_sync <= status_meta;
        end
    end
    // As in the AE350 register interface, allow one edge to leave ST_DONE
    // and a second edge to accept the new command from ST_IDLE.
    always @(posedge clock or negedge reset_n)
        if (!reset_n) dma_start_d <= 0;
        else dma_start_d <= csr_DMA_CTRL[0];
    assign csr_DMA_CTRL[31:1] = 0;
    tang138k_cdc #(.REQ(96), .RSP(1)) u_dma_start_cdc (
        .reset_n(reset_n),
        .src_clk(clock_RISCV), .src_valid(dma_request), .src_done(dma_accepted),
        .src_data({cpu_dma_words,cpu_dma_src,cpu_dma_dst}), .src_result(),
        .dst_clk(clock), .dst_valid(csr_DMA_CTRL[0]), .dst_done(dma_start_d),
        .dst_data({csr_DMA_WORDS,csr_DMA_SRC,csr_DMA_DST}), .dst_result(1'b0)
    );
`endif
`ifdef CPU_RV64
    PSC_ONE_RV64_core #(
        .CPU_DATA_WIDTH      (32), // Existing MMIO/DMA peripherals are 32-bit.
`else
    PSC_ONE_RV32_core #(
        .ENABLE_SV32_TLB     (ENABLE_SV32_TLB),
`ifdef PSC_ENABLE_PLE
        .PLE_GPIO_ADDRESS    (PLE_GPIO_ADDRESS),
        .PLE_BASE            (PLE_BASE),
        .PLE_SDRAM_LANES     (PLE_SDRAM ? PLE_PE_COUNT : 0),
        .PLE_LOCAL_LANES     (PLE_SDRAM ? 0 : PLE_PE_COUNT),
        .PLE_BANKED_RF       (PLE_BANKED_RF),
        .PLE_RAM_BASE        (PLE_RAM_BASE),
        .PLE_CACHE_KIB       (PLE_CACHE_KIB),
        .PLE_TILE_DMA        (PLE_TILE_DMA),
        .ICACHE_TAGLSB       (ICACHE_TAGLSB),
        .DCACHE_TAGLSB       (DCACHE_TAGLSB),
`endif
`endif
        .PSC_CACHE_2WAY      (PSC_CACHE_2WAY),
        .PSC_CACHE_IO_2WAY   (PSC_CACHE_IO_2WAY),
        .ADDR_WIDTH          (ADDR_WIDTH),
        .ID_WIDTH            (ID_WIDTH),
        .DATA_WIDTH          (DATA_WIDTH),
        // MMIO MASK BITS
        .MMMIO_BASK_BITS     (MMMIO_BASK_BITS),
        // MMIO ADDRESS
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
        .RGBZ_CONTROL        (DECODE_RGBZ_MMIO ? RGBZ_CONTROL : {ADDR_WIDTH{1'b0}}),
        .RGBZ_STATUS         (DECODE_RGBZ_MMIO ? RGBZ_STATUS : {ADDR_WIDTH{1'b0}}),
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
        .I2C_ADDR_SEQ        (I2C_ADDR_SEQ)
`ifdef CPU_RV64
    ) u_rv_core_axi (
`else
    ) u_rv_core_axi (
`endif
`ifdef PSC_TANG138K_DUAL_CLK
        .clock              (clock_RISCV),
        .clock_bus          (clock),
        .reset_n            (reset_n),
        .cpu_stop           (stop_sync[1]),
        .timer_irq_ext      (irq_sync[1]),
        .uart_out           (),

        // ---- External MMIO ----
        .mmio_valid         (cpu_io_valid),
        .mmio_rw            (cpu_io_rw),
        .mmio_addr          (cpu_io_addr),
        .mmio_rdata         (cpu_io_rdata),
        .mmio_ready         (cpu_io_done),
        .mmio_wdata         (cpu_io_wdata),

        // ---- DMA ----
        .csr_DMA_CTRL       (cpu_dma_ctrl),
        .csr_DMA_WORDS      (cpu_dma_words),
        .csr_DMA_SRC        (cpu_dma_src),
        .csr_DMA_DST        (cpu_dma_dst),
        .csr_DMA_STATUS     ({30'd0,cpu_dma_status}),
`else
        .clock              (clock),
        .reset_n            (reset_n),
        .cpu_stop           (cpu_stop),
        .timer_irq_ext      (irq_tx | irq_uart_cpu),
        .uart_out           (),

        // ---- 外部 IO ----
        .mmio_valid         (mmio_valid),
        .mmio_rw            (mmio_rw),
        .mmio_addr          (mmio_addr),
        .mmio_rdata         (mmio_rdata),
        .mmio_ready         (mmio_ready),
        .mmio_wdata         (mmio_wdata),

        // ---- DMA ----
        .csr_DMA_CTRL       (csr_DMA_CTRL),
        .csr_DMA_WORDS      (csr_DMA_WORDS),
        .csr_DMA_SRC        (csr_DMA_SRC),
        .csr_DMA_DST        (csr_DMA_DST),
        .csr_DMA_STATUS     (csr_DMA_STATUS),

`endif
        // ---- Program AXI (SLAVE interface of this module) ----
        .p_axi_awid         (p_axi_awid),
        .p_axi_awaddr       (p_axi_awaddr),
        .p_axi_awlen        (p_axi_awlen),
        .p_axi_awsize       (p_axi_awsize),
        .p_axi_awburst      (p_axi_awburst),
        .p_axi_awvalid      (p_axi_awvalid),
        .p_axi_awready      (p_axi_awready),

        .p_axi_wdata        (p_axi_wdata),
        .p_axi_wstrb        (p_axi_wstrb),
        .p_axi_wlast        (p_axi_wlast),
        .p_axi_wvalid       (p_axi_wvalid),
        .p_axi_wready       (p_axi_wready),

        .p_axi_bid          (p_axi_bid),
        .p_axi_bresp        (p_axi_bresp),
        .p_axi_bvalid       (p_axi_bvalid),
        .p_axi_bready       (p_axi_bready),

        .p_axi_arid         (p_axi_arid),
        .p_axi_araddr       (p_axi_araddr),
        .p_axi_arlen        (p_axi_arlen),
        .p_axi_arsize       (p_axi_arsize),
        .p_axi_arburst      (p_axi_arburst),
        .p_axi_arvalid      (p_axi_arvalid),
        .p_axi_arready      (p_axi_arready),

        .p_axi_rid          (p_axi_rid),
        .p_axi_rdata        (p_axi_rdata),
        .p_axi_rresp        (p_axi_rresp),
        .p_axi_rlast        (p_axi_rlast),
        .p_axi_rvalid       (p_axi_rvalid),
        .p_axi_rready       (p_axi_rready)
    );

    //==========================================================
    // Boot
    //==========================================================

    // Boot Module
    PSC_ONE_Boot_axi #(
        .ADDR_WIDTH         (ADDR_WIDTH),
        .ID_WIDTH           (ID_WIDTH),
        .DATA_WIDTH         (DATA_WIDTH)
    ) u_bt_rom (
        .clock              (clock),
        .reset_n            (reset_n),

        .sdram_init_fin     (sdram_init_fin),
        .done               (Boot_rom_done),

        // ---- Boot (AXI Master) ----
        .bt_axi_awid        (bt_axi_awid),
        .bt_axi_awaddr      (bt_axi_awaddr),
        .bt_axi_awlen       (bt_axi_awlen),
        .bt_axi_awsize      (bt_axi_awsize),
        .bt_axi_awburst     (bt_axi_awburst),
        .bt_axi_awvalid     (bt_axi_awvalid),
        .bt_axi_awready     (bt_axi_awready),

        .bt_axi_wdata       (bt_axi_wdata),
        .bt_axi_wstrb       (bt_axi_wstrb),
        .bt_axi_wlast       (bt_axi_wlast),
        .bt_axi_wvalid      (bt_axi_wvalid),
        .bt_axi_wready      (bt_axi_wready),

        .bt_axi_bid         (bt_axi_bid),
        .bt_axi_bresp       (bt_axi_bresp),
        .bt_axi_bvalid      (bt_axi_bvalid),
        .bt_axi_bready      (bt_axi_bready),

        .bt_axi_arid        (bt_axi_arid),
        .bt_axi_araddr      (bt_axi_araddr),
        .bt_axi_arlen       (bt_axi_arlen),
        .bt_axi_arsize      (bt_axi_arsize),
        .bt_axi_arburst     (bt_axi_arburst),
        .bt_axi_arvalid     (bt_axi_arvalid),
        .bt_axi_arready     (bt_axi_arready),

        .bt_axi_rid         (bt_axi_rid),
        .bt_axi_rdata       (bt_axi_rdata),
        .bt_axi_rresp       (bt_axi_rresp),
        .bt_axi_rlast       (bt_axi_rlast),
        .bt_axi_rvalid      (bt_axi_rvalid),
        .bt_axi_rready      (bt_axi_rready)
    );
`endif

    // PSC DMA
    PSC_ONE_DMA_axi #(
        .ADDR_WIDTH         (ADDR_WIDTH),
        .ID_WIDTH           (1),
        .DATA_WIDTH         (32)
    ) u_dma (
        .clock              (clock),
        .reset_n            (reset_n),

        // DMA Control
        .dma_start          (csr_DMA_CTRL[0]),
        .dma_busy           (dma_busy),
        .dma_done           (dma_done),

        // Transfer Mount & Address
        .DMA_WORDS          (csr_DMA_WORDS),
        .BASE_ADDR_READ     (csr_DMA_SRC),
        .BASE_ADDR_WRITE    (csr_DMA_DST),

        //================ Write Address =================
        .dma_axi_awid       (dma_axi_awid),
        .dma_axi_awaddr     (dma_axi_awaddr),
        .dma_axi_awlen      (dma_axi_awlen),
        .dma_axi_awsize     (dma_axi_awsize),
        .dma_axi_awburst    (dma_axi_awburst),
        .dma_axi_awvalid    (dma_axi_awvalid),
        .dma_axi_awready    (dma_axi_awready),

        //================ Write Data =================
        .dma_axi_wdata      (dma_axi_wdata),
        .dma_axi_wstrb      (dma_axi_wstrb),
        .dma_axi_wlast      (dma_axi_wlast),
        .dma_axi_wvalid     (dma_axi_wvalid),
        .dma_axi_wready     (dma_axi_wready),

        //================ Write Response =================
        .dma_axi_bid        (dma_axi_bid),
        .dma_axi_bresp      (dma_axi_bresp),
        .dma_axi_bvalid     (dma_axi_bvalid),
        .dma_axi_bready     (dma_axi_bready),

        //================ Read Address =================
        .dma_axi_arid       (dma_axi_arid),
        .dma_axi_araddr     (dma_axi_araddr),
        .dma_axi_arlen      (dma_axi_arlen),
        .dma_axi_arsize     (dma_axi_arsize),
        .dma_axi_arburst    (dma_axi_arburst),
        .dma_axi_arvalid    (dma_axi_arvalid),
        .dma_axi_arready    (dma_axi_arready),

        //================ Read Data =================
        .dma_axi_rid        (dma_axi_rid),
        .dma_axi_rdata      (dma_axi_rdata),
        .dma_axi_rresp      (dma_axi_rresp),
        .dma_axi_rlast      (dma_axi_rlast),
        .dma_axi_rvalid     (dma_axi_rvalid),
        .dma_axi_rready     (dma_axi_rready)
    );

    //==========================================================
    // UART:
    //==========================================================

    // UART インスタンス
    PSC_RV32IS_UART #(
        .CLK_FREQ_MHz   (CLK_FREQ),
`ifdef FST_UART_MODE
        .BAUDRATE       (11520000*2),        // Simulation高速化のため200倍にする
`else
        .BAUDRATE       (115200),
`endif
        .UART_ADDR_TX   (UART_ADDRESS_TX),
        .UART_ADDR_RX   (UART_ADDRESS_RX),
        .UART_ADDR_ST   (UART_ADDRESS_ST),
        .UART_ADDR_CT   (UART_ADDRESS_CT)
    ) u_uart (
        .clock          (clock),
        .reset_n        (reset_n),

        .uart_rx        (UART_RXD),
        .uart_tx        (UART_TXD),

        .cpu_wvalid     (mmio_valid & mmio_rw),
        .cpu_waddr      (mmio_addr),
        .cpu_wdata      (mmio_wdata),
        .cpu_wready     (mmio_wready_uart),

        .cpu_rvalid     (mmio_valid & ~mmio_rw),
        .cpu_raddr      (mmio_addr),
        .cpu_rdata      (mmio_rdata_uart),
        .cpu_rready     (mmio_rready_uart),

        .irq_rx         (),
        .irq_cpu        (irq_uart_cpu)
    );

    //==========================================================
    // I2C Slave Controller
    //==========================================================
    wire        i2c_sda_drive_low;
    wire        i2c_irq_rx;

    // Resolve open-drain SDA at the physical chip boundary.
    assign PSCONE_SDA_DRIVE_LOW = i2c_sda_drive_low;

    PSC_RV32_I2C #(
        .ADDR_WIDTH       (32),
        .SLAVE_ADDRESS    (7'h42),
        .I2C_ADDR_INPUT   (I2C_ADDR_INPUT),
        .I2C_ADDR_STATUS  (I2C_ADDR_STATUS),
        .I2C_ADDR_OUTPUT  (I2C_ADDR_OUTPUT),
        .I2C_ADDR_CONTROL (I2C_ADDR_CONTROL),
        .I2C_ADDR_SEQ     (I2C_ADDR_SEQ)
    ) u_i2c (
        .clock          (clock),
        .reset_n        (reset_n),

        // I2C Interface
        .scl_i          (PSCONE_SCL),
        .sda_i          (PSCONE_SDA),
        .sda_drive_low  (i2c_sda_drive_low),

        // CPU Write Interface
        .cpu_wvalid     (mmio_valid & mmio_rw),
        .cpu_waddr      (mmio_addr),
        .cpu_wdata      (mmio_wdata),
        .cpu_wready     (mmio_i2c_wready),

        // CPU Read Interface
        .cpu_rvalid     (mmio_valid & ~mmio_rw),
        .cpu_raddr      (mmio_addr),
        .cpu_rdata      (mmio_i2c_rdata),
        .cpu_rready     (mmio_i2c_rready),

        // Interrupt
        .irq_rx         (i2c_irq_rx)
    );

    //==========================================================
    // PSC_PFE:
    // TBD
    //==========================================================

    // PSC_PFE インスタンス
    PSC_PFE #(
        .ADDR_WIDTH       (ADDR_WIDTH),
        .QUBO_NUM_VARS    (8),
        .PFE_IF_DATA      (PSC_PFE_IF_DATA),
        .PFE_IF_CTRL      (PSC_PFE_IF_CTRL)
    ) u_pfe (
        .clock            (clock),
        `ifdef PFE_OFF
        .reset_n          (1'b0),
        `else
        .reset_n          (reset_n),
        `endif

        // CPU read IF（1clkパルス）
        .cpu_rvalid       (mmio_valid & ~mmio_rw),
        .cpu_raddr        (mmio_addr),
        .cpu_rdata        (mmio_rdata_pfe),
        .cpu_rready       (mmio_rready_pfe),

        // CPU write IF（1clkパルス）
        .cpu_wvalid       (mmio_valid & mmio_rw),
        .cpu_waddr        (mmio_addr),
        .cpu_wdata        (mmio_wdata),
        .cpu_wready       (mmio_wready_pfe)
    );

    //==========================================================
    // TIMER:
    //==========================================================

    // TIMER インスタンス
    PSC_RV32IS_TIMER #(
        .CLK_FREQ_MHz     (CLK_FREQ),
        .FRAC             (1),
        .TIMER_BITS       (16),
        .ADDR_WIDTH       (ADDR_WIDTH),
        .TIMER_WRITE_ADDR (TIMER_WRITE_ADDR),
        .TIMER_READ_ADDR  (TIMER_READ_ADDR),
        .TIMER_ST_ADDR    (TIMER_ST_ADDR)
    ) u_timer (
        .clock            (clock),
        .reset_n          (reset_n),

        // CPU write IF（1clkパルス）
        .cpu_wvalid       (mmio_valid & mmio_rw),
        .cpu_waddr        (mmio_addr),
        .cpu_wdata        (mmio_wdata),
        .cpu_wready       (mmio_wready_timer),

        // CPU read IF（1clkパルス）
        .cpu_rvalid       (mmio_valid & ~mmio_rw),
        .cpu_raddr        (mmio_addr),
        .cpu_rdata        (mmio_rdata_timer),
        .cpu_rready       (mmio_rready_timer),

        // 割り込み出力
        .irq_tx           (irq_tx)
    );

    //==========================================================
    // LED x 8
    //==========================================================

    // MMIO インスタンス
    PSC_RV32IS_LED #(
        .LED_NUMBER     (8),
        .LED_ADDRESS    (LED_ADDRESS)
    ) u_led (
        .clock          (clock),
        .reset_n        (reset_n),

        .LED_out        (LED_external_out), // 実際の外部へ出力   : 8bit bus

        // CPU BUS
		.cpu_rvalid     (mmio_valid & ~mmio_rw),
        .cpu_raddr      (mmio_addr),
        .cpu_rdata      (mmio_rdata_led),
        .cpu_rready     (mmio_rready_led),

        .cpu_wvalid     (mmio_valid & mmio_rw),
        .cpu_waddr      (mmio_addr),
        .cpu_wdata      (mmio_wdata),
        .cpu_wready     (mmio_wready_led)
    );


    //==========================================================
    // TFT LCD
    //==========================================================
    PSC_ONE_LCD #(
        .CLK_FREQ       (CLK_FREQ),
        .LCD_PIXS_DATA  (LCD_PIXS_DATA),
        .LCD_PIXS_ST    (LCD_PIXS_ST)
    ) u_lcd (
        .clock          (clock),
        .reset_n        (reset_n),
        .tft_sdo        (PSCONE_LCD_SDO),
        .tft_sck        (PSCONE_LCD_SCK),
        .tft_sdi        (PSCONE_LCD_SDI),
        .tft_dc         (PSCONE_LCD_DC),
        .tft_reset      (PSCONE_LCD_RST),
        .tft_cs         (PSCONE_LCD_CS),

        // CPU BUS
		.cpu_rvalid     (mmio_valid & ~mmio_rw),
        .cpu_raddr      (mmio_addr),
        .cpu_rdata      (mmio_rdata_lcd),
        .cpu_rready     (mmio_rready_lcd),

        .cpu_wvalid     (mmio_valid & mmio_rw),
        .cpu_waddr      (mmio_addr),
        .cpu_wdata      (mmio_wdata),
        .cpu_wready     (mmio_wready_lcd)
    );

    //==========================================================
    // SD Card I/F
    //==========================================================
    PSC_SDCard #(
        .CLK_FREQ_MHz   (CLK_FREQ),
        .ADDR_WIDTH     (ADDR_WIDTH),
        .INIT_80CLK     (80),
        .SD_IF_DATA     (PSC_SD_IF_READ_DATA),
        .SD_IF_SECTOR   (PSC_SD_IF_SECTOR),
		.SD_IF_CTRL     (PSC_SD_IF_CTRL),
        .FIFO_DEPTH     (512),     // max: 512
        .SD_SELF_TEST_ST(10000)
    ) u_sd_if (
        .clock          (clock),
        .reset_n        (reset_n),

        // self test mode
        .SD_SELF_TESTMODE (1'b0),

        // CPU BUS
		.cpu_rvalid     (mmio_valid & ~mmio_rw),
        .cpu_raddr      (mmio_addr),
        .cpu_rdata      (mmio_rdata_sd),
        .cpu_rready     (mmio_rready_sd),

        .cpu_wvalid     (mmio_valid & mmio_rw),
        .cpu_waddr      (mmio_addr),
        .cpu_wdata      (mmio_wdata),
        .cpu_wready     (mmio_wready_sd),

        // SPI PINS
        .sd_cs_n        (SD_D3),
        .sd_sck         (SD_CLK),
        .sd_mosi        (SD_CMD),
        .sd_miso        (SD_D0)     // input
    );

    //==========================================================
    // I2S I/F
    //==========================================================
    PSC_I2SRX #(
        .CLK_FREQ_MHz   (CLK_FREQ),
        .FIFO_DEPTH     (64),        // max: 256
        .I2S_ADDR_RX    (PSC_I2S_ADDR_RX),
        .I2S_ADDR_ST    (PSC_I2S_ADDR_ST)
    ) u_i2s_if (
        .clock          (clock),
        .reset_n        (reset_n),

        // CPU BUS
		.cpu_rvalid     (mmio_valid & ~mmio_rw),
        .cpu_raddr      (mmio_addr),
        .cpu_rdata      (mmio_rdata_i2s),
        .cpu_rready     (mmio_rready_i2s),

		.cpu_wvalid     (mmio_valid & mmio_rw),
        .cpu_waddr      (mmio_addr),
        .cpu_wdata      (mmio_wdata),
        .cpu_wready     (mmio_wready_i2s),


        // I2S IF
        .I2S_SCK        (I2S_SCK),
        .I2S_WS         (I2S_WS),
        .I2S_LR         (I2S_LR),
        .I2S_SD         (I2S_SD)
    );


    // ==============================================
    // GPIO
    // ==============================================
    wire [7:0]  PIO_external_out;
    wire [7:0]  PIO_oe_unused;
    wire [31:0] ple_gpio_out;
    wire [31:0] ple_gpio_oe;
    genvar ple_gpio_pin;
    generate
        for (ple_gpio_pin = 0; ple_gpio_pin < PLE_GPIO_WIDTH; ple_gpio_pin = ple_gpio_pin + 1) begin : ple_gpio_pins
            assign PLE_GPIO[ple_gpio_pin] = ple_gpio_oe[ple_gpio_pin] ? ple_gpio_out[ple_gpio_pin] : 1'bz;
        end
    endgenerate
    // PLE_CLK is an asynchronous input sampled in the main clock domain.
    reg ple_clk_meta, ple_clk_sync, ple_clk_sync_d;
    reg [31:0] ple_gpio_input_sample;
    wire ple_gpio_select = mmio_addr == PLE_GPIO_ADDRESS || mmio_addr == PLE_GPIO_ADDRESS + 4;
    wire ple_gpio_rready_local, ple_gpio_wready_local;
    always @(posedge clock or negedge reset_n) begin
        if (!reset_n) begin
            ple_clk_meta <= 1'b0;
            ple_clk_sync <= 1'b0;
            ple_clk_sync_d <= 1'b0;
            ple_clock_edges <= 0;
            ple_gpio_input_sample <= 32'd0;
        end else begin
            ple_clk_meta <= PLE_CLK;
            ple_clk_sync <= ple_clk_meta;
            ple_clk_sync_d <= ple_clk_sync;
            if (ple_clk_sync && !ple_clk_sync_d) begin
                ple_gpio_input_sample <= {{(32-PLE_GPIO_WIDTH){1'b0}}, PLE_GPIO};
                ple_clock_edges <= ple_clock_edges + 1'b1;
            end
        end
    end
    assign mmio_rready_ple_gpio = ple_gpio_rready_local;
    assign mmio_wready_ple_gpio = ple_gpio_wready_local;

    // GPIO インスタンス
    PSC_RV32_GPIO #(
        .PIO_DATA_WIDTH (8),
        .PIO_ADDRESS    (PIO_ADDRESS)
    ) u_mmap_io (
        .clock          (clock),
        .reset_n        (reset_n),

        .PIO_out        (PIO_external_out), // 実際の外部へ出力   : 8bit bus
        .PIO_oe         (PIO_oe_unused),
        `ifdef COCOTB_SIM
        .PIO_in         (8'h03),            // pio_test1.cpp 対応
        `else
        .PIO_in         ({6'd0, PSCONE_SW2, PSCONE_SW1}),
        `endif

        .cpu_wvalid     (mmio_valid & mmio_rw),
        .cpu_waddr      (mmio_addr),
        .cpu_wdata      (mmio_wdata),
        .cpu_wready     (mmio_wready_pio),

        .cpu_rvalid     (mmio_valid & ~mmio_rw),
        .cpu_raddr      (mmio_addr),
        .cpu_rdata      (mmio_rdata_pio),
        .cpu_rready     (mmio_rready_pio)
    );

    // ==============================================
    // PLE GPIO
    // ==============================================
    // PLE用32bit GPIO。directionはPLE_GPIO_ADDRESS+4で設定し、
    // reset直後は全bitを入力として解放する。
    PSC_RV32_GPIO #(
        .PIO_DATA_WIDTH (32),
        .PIO_ADDRESS    (PLE_GPIO_ADDRESS)
    ) u_ple_gpio (
        .clock          (clock),
        .reset_n        (reset_n),
        .PIO_out        (ple_gpio_out),
        .PIO_oe         (ple_gpio_oe),
        .PIO_in         (ple_gpio_input_sample),
        .cpu_wvalid     (mmio_valid & mmio_rw & ple_gpio_select),
        .cpu_waddr      (mmio_addr),
        .cpu_wdata      (mmio_wdata),
        .cpu_wready     (ple_gpio_wready_local),
        .cpu_rvalid     (mmio_valid & ~mmio_rw & ple_gpio_select),
        .cpu_raddr      (mmio_addr),
        .cpu_rdata      (mmio_rdata_ple_gpio),
        .cpu_rready     (ple_gpio_rready_local)
    );

endmodule
