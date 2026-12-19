// Yosys library declarations for the vendor IP used in PSC_ONE_138K_Chip.
// Keep ports in sync with the simulation models in ae350_bus_tb.sv.

module RiscV_AE350_SOC_Top (
    input wire CORE_CLK, DDR_CLK, AHB_CLK, APB_CLK, RTC_CLK, POR_RSTN, HW_RSTN,
    inout wire FLASH_SPI_CSN, FLASH_SPI_MISO, FLASH_SPI_MOSI, FLASH_SPI_CLK,
               FLASH_SPI_HOLDN, FLASH_SPI_WPN,
    input wire TCK_IN, TMS_IN, TRST_IN, TDI_IN,
    output wire TDO_OUT, TDO_OE,
    input wire [15:0] EXT_INT,
    input wire UART2_RXD, UART2_CTSN, UART2_DCDN, UART2_DSRN, UART2_RIN,
    output wire UART2_TXD, UART2_RTSN, UART2_DTRN, UART2_OUT1N, UART2_OUT2N,
    input wire [31:0] EXTM_HADDR,
    input wire [2:0] EXTM_HBURST, EXTM_HSIZE,
    input wire [3:0] EXTM_HPROT,
    input wire [1:0] EXTM_HTRANS,
    input wire [63:0] EXTM_HWDATA,
    input wire EXTM_HREADY, EXTM_HSEL, EXTM_HWRITE,
    output wire [63:0] EXTM_HRDATA,
    output wire EXTM_HREADYOUT, EXTM_HRESP,
    input wire [63:0] DDR_HRDATA,
    input wire DDR_HREADY, DDR_HRESP,
    output wire [31:0] DDR_HADDR,
    output wire [63:0] DDR_HWDATA,
    output wire [2:0] DDR_HSIZE, DDR_HBURST,
    output wire [3:0] DDR_HPROT,
    output wire [1:0] DDR_HTRANS,
    output wire DDR_HWRITE,
    output wire DDR_HCLK, DDR_HRSTN,
    input wire [31:0] EXTS_HRDATA,
    input wire EXTS_HREADYIN, EXTS_HRESP,
    output wire [31:0] EXTS_HADDR, EXTS_HWDATA,
    output wire [2:0] EXTS_HSIZE, EXTS_HBURST,
    output wire [3:0] EXTS_HPROT,
    output wire [1:0] EXTS_HTRANS,
    output wire EXTS_HWRITE, EXTS_HSEL,
    output wire EXTS_HCLK, EXTS_HRSTN
);
endmodule

module Gowin_PLL_AE350(input wire clkin, init_clk, reset, enclk0, enclk1, enclk2, enclk3, enclk4,
                       output wire clkout0, clkout1, clkout2, clkout3, clkout4, lock);
endmodule

module Gowin_PLL(input wire clkin, init_clk, reset, enclk0, enclk1, enclk2,
                 output wire clkout0, clkout1, clkout2, lock);
endmodule

module Gowin_HDMI_PLL(input wire clkin, init_clk, reset, enclk0, enclk1,
                      output wire clkout0, clkout1, lock);
endmodule

module Gowin_CLKDIV(input wire hclkin, resetn, output wire clkout);
endmodule

module DDR3_Memory_Interface_Top (
    input wire clk, rst_n, memory_clk, cmd_en, wr_data_en, wr_data_end,
               sr_req, ref_req, pll_lock, burst,
    input wire [2:0] cmd,
    input wire [28:0] addr,
    input wire [255:0] wr_data,
    input wire [31:0] wr_data_mask,
    output wire pll_stop, cmd_ready, wr_data_rdy, rd_data_valid, rd_data_end,
                sr_ack, ref_ack, init_calib_complete, clk_out, ddr_rst,
    output wire [255:0] rd_data,
    output wire [14:0] O_ddr_addr,
    output wire [2:0] O_ddr_ba,
    output wire O_ddr_cs_n, O_ddr_ras_n, O_ddr_cas_n, O_ddr_we_n, O_ddr_clk,
                O_ddr_clk_n, O_ddr_cke, O_ddr_odt, O_ddr_reset_n,
    output wire [3:0] O_ddr_dqm,
    inout wire [31:0] IO_ddr_dq,
    inout wire [3:0] IO_ddr_dqs, IO_ddr_dqs_n
);
endmodule
