`timescale 1ns/1ps

// Exercise the hardware branch of the Tang138K chip. The AE350 bus model
// generates transfers, not instructions. No vendor CPU model is required.
module ae350_bus_tb #(parameter integer PES = 8, L1 = 0, KIB = 64);
    bit refclk, reset_n;
    bit uart_rx = 1;
    GSR GSR (.GSRI(reset_n));
    always #10 refclk = !refclk;
    initial begin
        #200 reset_n = 1;
`ifdef AE350_SV_BENCH
        repeat (400000000) @(posedge refclk);
        $fatal(1, "SV benchmark timeout");
`else
        #5000000 $fatal(1, "AE350 bus timeout");
`endif
    end
    PSC_ONE_138K_Chip #(.PLE_PE_COUNT(PES), .PLE_L1_ROWS(L1), .PLE_CACHE_KIB(KIB)) dut (.sys_clk(refclk), .sys_reset(reset_n),
        .UART_RXD(1'b1), .gpio_uart_rx(uart_rx), .SD_D0(1'b1));

`ifdef PSC_PLE_60_DDR_400
    int bus_edges, ple_edges, mem_edges, cpu_edges;
    always @(posedge dut.clk_x1) bus_edges++;
    always @(posedge dut.u_soc.engine_clk) ple_edges++;
    always @(posedge dut.memory_clk) mem_edges++;
    always @(posedge dut.ae350_core) cpu_edges++;
    initial begin
        #1000;
        if (bus_edges != 100 || ple_edges != 60 || mem_edges != 400 || cpu_edges != 800)
            $fatal(1,"Unexpected DDR user/PLE/memory/core edges %d %d %d %d",
                   bus_edges, ple_edges, mem_edges, cpu_edges);
        $display("PASS clock model DDR user/PLE/memory/core 100/60/400/800 MHz");
    end
`endif

    always @(posedge dut.u_soc.engine_clk) if (reset_n) begin
        if (dut.u_soc.engine_reset_n) begin
            if (dut.u_soc.u_ple.u_engine.group_run !==
                (dut.u_soc.u_ple.u_engine.phase == dut.u_soc.u_ple.u_engine.STREAM_BATCH))
                $fatal(1, "Grouped execution out of phase");
            if (dut.u_soc.u_ple.accepted && !dut.u_soc.u_ple.host_valid)
                $fatal(1, "PLE accepted an unbuffered transaction");
        end
    end
    always @(posedge dut.clk_x1) if (reset_n) begin
`ifndef PSC_ENABLE_HDMI_USER_LOGIC
        if ({dut.u_axi_awvalid, dut.u_axi_wvalid, dut.u_axi_arvalid,
             dut.requested_page, dut.rgbz_start, dut.rgbz_status} !== '0)
            $fatal(1, "Disabled RGBZ port is not idle");
`endif
`ifdef PSC_DISABLE_HDMI
        if ({dut.pix_axi_awvalid, dut.pix_axi_wvalid, dut.pix_axi_arvalid,
             dut.pix_axi_bready, dut.pix_axi_rready, dut.displayed_page, dut.scanout_busy} !== '0)
            $fatal(1, "Disabled scanout port is not idle");
`endif
        if (dut.err) $fatal(1, "DDR controller fault");
        if (dut.bt_axi_awvalid && (dut.bt_axi_awaddr[4:0] != 0 ||
                dut.bt_axi_awlen != 7 || dut.bt_axi_awsize != 2 || dut.bt_axi_awburst != 1 ||
                dut.bt_axi_awaddr < 'h120000 || dut.bt_axi_awaddr >= 'h180000))
            $fatal(1, "Unexpected PLE write burst");
        if (dut.bt_axi_arvalid && (dut.bt_axi_araddr[4:0] != 0 ||
                dut.bt_axi_arlen != 7 || dut.bt_axi_arsize != 2 || dut.bt_axi_arburst != 1 ||
                dut.bt_axi_araddr < 'h120000 || dut.bt_axi_araddr >= 'h180000))
            $fatal(1, "Unexpected PLE read burst");
        if (!dut.sdram_init_fin && dut.u_soc.ae350_rstn)
            $fatal(1, "AE350 released before calibration");
    end
endmodule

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
    output logic [31:0] DDR_HADDR,
    output logic [63:0] DDR_HWDATA,
    output logic [2:0] DDR_HSIZE, DDR_HBURST,
    output logic [3:0] DDR_HPROT,
    output logic [1:0] DDR_HTRANS,
    output logic DDR_HWRITE,
    output wire DDR_HCLK, DDR_HRSTN,
    input wire [31:0] EXTS_HRDATA,
    input wire EXTS_HREADYIN, EXTS_HRESP,
    output logic [31:0] EXTS_HADDR, EXTS_HWDATA,
    output logic [2:0] EXTS_HSIZE, EXTS_HBURST,
    output logic [3:0] EXTS_HPROT,
    output logic [1:0] EXTS_HTRANS,
    output logic EXTS_HWRITE, EXTS_HSEL,
    output wire EXTS_HCLK, EXTS_HRSTN
);
    assign DDR_HCLK = DDR_CLK;
    assign EXTS_HCLK = AHB_CLK;
    assign DDR_HRSTN = POR_RSTN && HW_RSTN;
    assign EXTS_HRSTN = DDR_HRSTN;

    task automatic mem(input bit wr, input logic [31:0] a, input logic [2:0] size,
                       input logic [63:0] value, input bit fault = 0);
        bit first_error;
        @(negedge DDR_CLK);
        DDR_HTRANS = 2'b10;
        DDR_HADDR = a;
        DDR_HSIZE = size;
        DDR_HWRITE = wr;
        @(negedge DDR_CLK);
        DDR_HTRANS = 0;
        DDR_HADDR = ~a;
        DDR_HWDATA = value;
        first_error = 0;
        while (!DDR_HREADY) begin
            if (DDR_HRESP) first_error = 1;
            @(negedge DDR_CLK);
        end
        if (DDR_HRESP !== fault || first_error != fault) $fatal(1,"DDR response %h",a);
        if (!wr && !fault && DDR_HRDATA !== value) $fatal(1,"DDR %h: %h != %h",a,DDR_HRDATA,value);
    endtask

    task automatic io(input bit wr, input logic [31:0] a, input logic [31:0] value,
                      input bit fault = 0, input logic [31:0] mask = '1,
                      input int tick = -1, input int cmd = -1);
        bit first_error;
        @(negedge AHB_CLK);
        EXTS_HSEL = 1;
        EXTS_HTRANS = 2'b10;
        EXTS_HADDR = a;
        EXTS_HSIZE = 2;
        EXTS_HWRITE = wr;
        @(negedge AHB_CLK);
        EXTS_HTRANS = 0;
        EXTS_HSEL = 0;
        EXTS_HADDR = ~a;
        EXTS_HWDATA = value;
        first_error = 0;
        while (!EXTS_HREADYIN) begin
            if (EXTS_HRESP) first_error = 1;
            @(negedge AHB_CLK);
        end
        if (EXTS_HRESP !== fault || first_error != fault)
            $fatal(1,"EXTS response %h tick=%0d cmd=%0d",a,tick,cmd);
        if (!wr && !fault && (EXTS_HRDATA & mask) !== value)
            $fatal(1,"MMIO %h tick=%0d cmd=%0d got=%h expected=%h mask=%h",
                   a,tick,cmd,EXTS_HRDATA,value,mask);
    endtask

    localparam logic [31:0] PLE = 32'he800_b000;
    task automatic interrupt_test;
        logic [9:0] frame;
        // One-shot timer. Check that its level survives the UART transfer.
        io(1, 'he8002000, 'h50001);
        wait (EXT_INT[0]);
        io(1, 'he800000c, 9);
        frame = {1'b1, 8'ha5, 1'b0};
        for (int i=0; i<10; i++) begin
            ae350_bus_tb.uart_rx = frame[i];
            repeat (ae350_bus_tb.dut.CLK_FREQ*1000000/115200) @(negedge DDR_CLK);
        end
        wait (EXT_INT[1]);
        if (EXT_INT[2:0] !== 3'b011) $fatal(1,"Missing timer or UART IRQ");
        io(0, 'he8000004, 'ha5);
        wait (!EXT_INT[1]);
        if (!EXT_INT[0]) $fatal(1,"UART read cleared timer IRQ");
        io(1, 'he8002000, 'h140000);
        wait (!EXT_INT[0]);
        io(1, 'he800000c, 1);
        $display("PASS AE350 timer and UART pending IRQs");
    endtask

    task automatic ple_test;
        io(0, PLE, 'h504c4531);
        io(0, PLE + 8, 8);
        io(0, PLE + 144, 'h53545231);
        io(0, PLE + 176, 'h120000);
        if (ae350_bus_tb.L1 || ae350_bus_tb.KIB > 64) begin
            io(0, PLE + 'h124, (ae350_bus_tb.L1 << 16) | ae350_bus_tb.KIB);
            io(1, PLE + 'h108, 0, 1);
            io(0, PLE + 'h128, 0, 1);
        end else io(0, PLE + 'h108, 0, 1);
        io(1, PLE + 'h100, 2);
        // Wide IMM and OUT bundles. Alternate temporary registers between
        // two cache lines, then read them back in reverse order.
        io(1, PLE + 40, 'h80000000);
        for (int i=0; i<8; i++) begin
            io(1, PLE + 44, 'hba110000 + i);
            io(1, PLE + 44, (34 << 26) | ((i + 8*(i%2)) << 14));
        end
        for (int i=0; i<8; i++) begin
            io(1, PLE + 44, 0);
            io(1, PLE + 44, (37 << 26) | (i << 14) | ((7-i + 8*((7-i)%2)) << 6));
        end
        io(1, PLE + 44, 1);
        io(1, PLE + 44, 38 << 26); // END with one tick
        if (EXT_INT[2]) $fatal(1,"IRQ during upload");
        io(1, PLE + 20, 0);
        wait (EXT_INT[2]);
        io(0, PLE + 'h100, 3);
        io(0, PLE + 16, 0);
        io(0, PLE + 56, 1);
        io(1, PLE + 'h100, 3);
        if (EXT_INT[2]) $fatal(1,"IRQ clear failed");
        for (int i=0; i<8; i++) begin
            io(1, PLE + 32, i);
            io(0, PLE + 36, 'hba110007 - i);
        end
        // Blocking writeback + invalidate crosses the usual MMIO timeout.
        io(1, PLE + 'h104, 1);
        mem(0, 'h132b00, 3, 64'hba110006_ba110007);
        mem(0, 'h132b18, 3, 64'hba110000_ba110001);
        mem(1, 'h132b00, 3, 64'h11223344_55667788);
        io(1, PLE + 32, 1);
        io(0, PLE + 36, 'h11223344);
        if (EXT_INT[2]) $fatal(1,"Spurious IRQ after flush");
        io(1, PLE + 'h100, 0);
        io(1, PLE + 20, 0);
        io(0, PLE + 180, 0);
        io(0, PLE + 56, 2);
        io(0, PLE + 'h100, 1);
        if (EXT_INT[2]) $fatal(1,"Masked IRQ");

        // Dirty code line 0 and evict it via row 8's tag at 0x130020.
        io(1, PLE + 40, 'h80000000);
        io(1, PLE + 44, 'hfacecafe);
        io(1, PLE + 44, 34 << 26);
        io(1, PLE + 40, 'h80000080);
        for (int i=0; i<8; i++) begin
            io(1, PLE + 44, 0);
            io(1, PLE + 44, (37 << 26) | (i << 14) | ((128+7-i) << 6));
        end
        io(1, PLE + 44, 0);
        io(1, PLE + 44, 38 << 26);
        if (ae350_bus_tb.KIB != 64) io(1, PLE + 'h104, 1);
        mem(0, 'h120000, 3, 64'h88000000_facecafe);

        // Stream one 256-bit input line to the opposite bank in reverse.
        mem(1, 'h140000, 3, 64'h00000002_00000001);
        mem(1, 'h140008, 3, 64'h00000004_00000003);
        mem(1, 'h140010, 3, 64'h00000006_00000005);
        mem(1, 'h140018, 3, 64'h00000008_00000007);
        io(1, PLE + 'h100, 3);
        io(1, PLE + 148, 8);
        io(1, PLE + 152, 0);
        io(1, PLE + 156, 8 << 6);
        io(1, PLE + 160, 0);
        io(1, PLE + 164, 8);
        io(1, PLE + 'h104, 1);
        if (!EXT_INT[2]) $fatal(1,"Missing stream IRQ");
        io(0, PLE + 16, 0);
        mem(0, 'h160000, 3, 64'h00000007_00000008);
        mem(0, 'h160008, 3, 64'h00000005_00000006);
        mem(0, 'h160010, 3, 64'h00000003_00000004);
        mem(0, 'h160018, 3, 64'h00000001_00000002);

        // Reuse the program across two different input sets. Every third
        // input is zero. Its destination may already be zero or need clearing.
        io(1, PLE + 152, 9);
        io(1, PLE + 160, 9 << 12);
        for (int pass = 0; pass < 2; pass++) begin
            for (int t = 0; t < 10; t++) begin
                for (int j = 0; j < 4; j++) begin
                    int x = pass*100 + t*8 + 2*j;
                    mem(1, 'h140000 + t*32 + j*8, 3, t%3 == 0 ? 0 : {32'(x+2), 32'(x+1)});
                    mem(1, 'h160000 + t*32 + j*8, 3, t == 6 ? 0 : '1);
                end
            end
            io(1, PLE + 148, pass == 0 ? 'h7f : 'h45);
            io(1, PLE + 164, 8);
            io(0, PLE + 180, 0);
            io(0, PLE + 72, 0);
            io(1, PLE + 'h104, 1);
            for (int t = 0; t < 10; t++) begin
                for (int j = 0; j < 4; j++) begin
                    int x = pass*100 + t*8 - 2*j;
                    mem(0, 'h160000 + t*32 + j*8, 3, t%3 == 0 ? 0 : {32'(x+7), 32'(x+8)});
                end
            end
        end
        $display("PASS two 10-line stream passes, replay and zero suppression");
        io(1, PLE + 12, 1);
        io(0, PLE + 'h100, 0);
        if (EXT_INT[2]) $fatal(1,"Reset failed to clear IRQ");
    endtask

`ifdef AE350_COUNTER
    bit ref_clk, rst, en;
    wire [7:0] count;
    counter reference_counter(.clk(ref_clk), .rst(rst), .en(en), .count(count));

    task automatic counter_test;
        string path;
        integer fd, slots;
        logic [63:0] instruction;
        if (!$value$plusargs("code=%s", path)) $fatal(1,"Missing counter image");
        fd = $fopen(path, "r");
        if (!fd) $fatal(1,"Cannot open counter image");
        slots = 0;
        io(1, PLE + 40, 'h80000000);
        while ($fscanf(fd, "%h", instruction) == 1) begin
            io(1, PLE + 44, instruction[31:0]);
            io(1, PLE + 44, instruction[63:32]);
            slots++;
        end
        $fclose(fd);
        if (slots == 0 || slots % 8 != 0) $fatal(1,"Incomplete VLIW image");
        io(1, PLE + 48, 0);
        io(1, PLE + 52, 0);
        for (int tick=0; tick<32; tick++) begin
            rst = tick == 0 || tick == 19;
            en = tick % 4 != 2;
            io(1, PLE + 24, 0);
            io(1, PLE + 28, rst);
            io(1, PLE + 28, en);
            ref_clk = 1;
            io(1, PLE + 20, 0);
            ref_clk = 0;
            io(0, PLE + 180, 0);
            io(1, PLE + 48, 0);
            io(0, PLE + 52, count);
        end
        io(0, PLE + 56, 32);
        $display("PASS AE350 EXTS PLE vs counter.sv (32 ticks, %0d slots)", slots);
    endtask
`endif

`ifdef AE350_SV_BENCH
    `include "testbench/ae350_sv_bench.svh"
`endif
    initial begin
        DDR_HTRANS = 0;
        EXTS_HTRANS = 0;
        EXTS_HSEL = 0;
        wait (DDR_HRSTN);
        repeat (5) @(posedge DDR_CLK);
`ifdef AE350_SV_BENCH
        begin
            int runs;
            if (!$value$plusargs("runs=%d", runs)) runs = 1;
            if (runs < 1) $fatal(1,"Expected a positive run count");
            for (int i=0; i<runs; i++) begin
                if ($test$plusargs("audit")) $display("RUN %0d",i+1);
                if (i) io(1, PLE + 12, 1); // ple.rs release(), no FPGA reset
                run_sv_bench();
            end
        end
`else
        mem(1, 'h18, 3, 64'h01234567_89abcdef);
        mem(0, 'h18, 3, 64'h01234567_89abcdef);
        mem(1, 'h1d, 0, 64'h0000aa00_00000000);
        mem(1, 'h1a, 1, 64'h00000000_13570000);
        mem(0, 'h18, 3, 64'h0123aa67_1357cdef);
        mem(1, 'h1c, 2, 64'hdeadbeef_00000000);
        mem(1, 'h19, 1, 0, 1);
        mem(1, 'h1000018, 3, 0, 1);
        mem(0, 'h18, 3, 64'hdeadbeef_1357cdef);
        // Pipelined INCR read, present the second address throughout the stall.
        mem(1, 'h20, 3, 64'h12345678_01234567);
        @(negedge DDR_CLK);
        DDR_HWRITE=0; DDR_HADDR='h18; DDR_HSIZE=3; DDR_HTRANS=2; DDR_HBURST=1;
        @(negedge DDR_CLK);
        DDR_HTRANS=3; DDR_HADDR='h20;
        while (!DDR_HREADY) @(negedge DDR_CLK);
        if (DDR_HRESP || DDR_HRDATA !== 64'hdeadbeef_1357cdef) $fatal(1,"INCR first beat");
        @(negedge DDR_CLK);
        DDR_HTRANS=0;
        while (!DDR_HREADY) @(negedge DDR_CLK);
        if (DDR_HRESP || DDR_HRDATA !== 64'h12345678_01234567) $fatal(1,"INCR second beat");
        io(1, 'he8004000, 'h25);
        io(0, 'he8004000, 'h25);
`ifdef PSC_ENABLE_HDMI_USER_LOGIC
        io(0, 'he800a000, 'h5247425a);
`else
        io(0, 'he800a000, 0);
        io(1, 'he800a000, 1);
        io(0, 'he800a004, 0);
`endif
        io(0, 'he8014000, 0, 1);
        io(0, 'he800f000, 0, 1);
        interrupt_test();
        // Copy two 32-bit words on the PSC DMA port.
        io(1, 'he8005004, 2);
        io(1, 'he8005008, 'h18);
        io(1, 'he800500c, 'h38);
        io(1, 'he8005000, 1);
        repeat (120) @(posedge DDR_CLK);
        io(0, 'he8005010, 1);
        mem(0, 'h38, 3, 64'hdeadbeef_1357cdef);
        ple_test();
        if (ae350_bus_tb.L1) begin
            // Unaligned cursor, wrap to the other state window, then a
            // partial overwrite. No stale word may survive maintenance.
            io(1,PLE+184,65531);
            for (int i=0;i<10;i++) io(1,PLE+188,'h52000000+i);
            io(1,PLE+184,65531);
            for (int i=0;i<10;i++) io(0,PLE+188,'h52000000+i);
            io(1,PLE+184,1);
            io(1,PLE+188,'hdead1234);
            io(1,PLE+184,0);
            io(0,PLE+188,'h52000005);
            io(1,PLE+'h104,1);
            mem(0,'h140000,3,64'hdead1234_52000005);
            mem(1,'h140000,3,64'habcd4321_52000005);
            io(0,PLE+188,'habcd4321);
            $display("PASS cursor wrap, partial store, dirty writeback and window invalidation");
        end
`ifdef AE350_COUNTER
        counter_test();
`endif
        $display("PASS AE350 DDR_H, EXTS MMIO, PSC DMA, 8-PE execution, IRQ, eviction, streaming and DDR writeback/refill");
`endif
        $finish;
    end
endmodule

module Gowin_PLL_AE350(input wire clkin, init_clk, reset, enclk0, enclk1, enclk2, enclk3, enclk4,
                       output wire clkout0, clkout1, clkout2, clkout3, clkout4, lock);
    bit ref80;
`ifdef AE350_CORE80
    assign clkout1 = ref80;
`else
    bit core800;
    always #0.625 core800 = !core800;
    assign clkout1 = core800;
`endif
    always #6.25 ref80 = !ref80;
    assign clkout0 = ref80;
    assign clkout2 = clkin;
    assign clkout3 = clkin;
    assign lock = !reset;
endmodule
module Gowin_PLL(input wire clkin, init_clk, reset, enclk0, enclk1, enclk2,
                 output wire clkout0, clkout1, clkout2, lock);
`ifdef PSC_PLE_60_DDR_400
    bit bus100, ple60, mem400;
    always #5 bus100 = !bus100;
    always #1.25 mem400 = !mem400;
    // Exact average of 60 MHz at 1 ps resolution.
    always begin
        #8.333 ple60 = !ple60;
        #8.333 ple60 = !ple60;
        #8.334 ple60 = !ple60;
    end
    assign clkout0 = bus100;
    assign clkout1 = ple60;
    assign clkout2 = mem400;
`else
    assign clkout0 = clkin;
    assign clkout1 = clkin;
`endif
    assign lock = !reset;
endmodule
module Gowin_HDMI_PLL(input wire clkin, init_clk, reset, enclk0, enclk1,
                      output wire clkout0, clkout1, lock);
    assign clkout0 = clkin;
    assign clkout1 = clkin;
    assign lock = !reset;
endmodule
module Gowin_CLKDIV(input wire hclkin, resetn, output wire clkout);
    assign clkout = hclkin;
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
    assign clk_out = clk;
    ddr3_app_model mem(.*);
endmodule
