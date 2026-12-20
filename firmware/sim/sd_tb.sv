`timescale 1ns/1ps
// Single, aligned EXTS transfers from the RV32 emulator. The PSC bridge,
// controller and card communicate over the same interfaces as the board.
module sd_tb;
    bit hclk, clock, reset_n, select, write;
    always #10 hclk = !hclk;
    always #6.25 clock = !clock;

    logic [31:0] address, value;
    wire [31:0] response, addr, wdata, rdata, edges;
    wire hready, hresp, valid, rw, rready, wready, bypass;
    PSC_AE350_MMIO bridge (
        .hclk(hclk), .hreset_n(reset_n), .hsel(select), .haddr(address),
        .htrans({select, 1'b0}), .hsize(3'd2), .hwrite(write), .hwdata(value),
        .hrdata(response), .hready(hready), .hresp(hresp),
        .clock(clock), .valid(valid), .rw(rw), .addr(addr), .wdata(wdata),
        .ready(rready | wready), .hold_until_ready(1'b0), .rdata(rdata)
    );

    sim_PSC_SDCard card (
        .clock(clock), .reset_n(reset_n), .self_test_en(1'b0),
        .cpu_rvalid(valid && !rw), .cpu_raddr(addr), .cpu_rready(rready), .cpu_rdata(rdata),
        .cpu_wvalid(valid && rw), .cpu_waddr(addr), .cpu_wready(wready), .cpu_wdata(wdata),
        .spi_bypass_enabled(bypass), .spi_sck_edges(edges)
    );

    integer request, wait_cycles;
    initial begin
        repeat (8) @(negedge hclk);
        reset_n = 1;
        repeat (8) @(negedge hclk);
        if (bypass) $fatal(1, "SD SPI bypass is not allowed");
        while ($fscanf(32'h80000000, "%d %h %h", request, address, value) == 3) begin
            write = request != 0;
            select = 1;
            @(negedge hclk);
            select = 0;
            wait_cycles = 0;
            while (!hready) begin
                @(negedge hclk);
                wait_cycles++;
                if (wait_cycles == 1024) $fatal(1, "EXTS timeout %h", address);
            end
            if (hresp) $fatal(1, "EXTS error %h", address);
            $display("%08x %0d %0d", response, edges, card.u_sd_model.read_count);
            $fflush();
            @(negedge hclk);
        end
        $finish;
    end
endmodule
