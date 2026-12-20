`timescale 1ns/1ps
// Single, aligned EXTS transfers from the RV32 emulator. The PSC bridge,
// controller and card communicate over the same interfaces as the board.
module sd_tb;
    bit hclk, clock, reset_n, select, write;
    always #10 hclk = !hclk;
    always #6.25 clock = !clock;

    logic [31:0] address, value;
    wire [31:0] response, addr, wdata, sd_data, uart_data, edges;
    wire hready, hresp, valid, rw, rready, wready, bypass;
    wire uart_rready, uart_wready, gpio_uart_tx;
    PSC_AE350_MMIO bridge (
        .hclk(hclk), .hreset_n(reset_n), .hsel(select), .haddr(address),
        .htrans({select, 1'b0}), .hsize(3'd2), .hwrite(write), .hwdata(value),
        .hrdata(response), .hready(hready), .hresp(hresp),
        .clock(clock), .valid(valid), .rw(rw), .addr(addr), .wdata(wdata),
        .ready(rready | wready | uart_rready | uart_wready), .hold_until_ready(1'b0),
        .rdata(uart_rready ? uart_data : sd_data)
    );

    sim_PSC_SDCard card (
        .clock(clock), .reset_n(reset_n), .self_test_en(1'b0),
        .cpu_rvalid(valid && !rw), .cpu_raddr(addr), .cpu_rready(rready), .cpu_rdata(sd_data),
        .cpu_wvalid(valid && rw), .cpu_waddr(addr), .cpu_wready(wready), .cpu_wdata(wdata),
        .spi_bypass_enabled(bypass), .spi_sck_edges(edges)
    );

    // Loop A13 back to B15 in simulation only.
    PSC_RV32IS_UART #(.CLK_FREQ_MHz(80), .BAUDRATE(115200)) uart (
        .clock(clock), .reset_n(reset_n), .uart_tx(gpio_uart_tx), .uart_rx(gpio_uart_tx),
        .cpu_rvalid(valid && !rw), .cpu_raddr(addr), .cpu_rready(uart_rready), .cpu_rdata(uart_data),
        .cpu_wvalid(valid && rw), .cpu_waddr(addr), .cpu_wready(uart_wready), .cpu_wdata(wdata),
        .irq_rx(), .irq_cpu()
    );

    // Sample the serial line at the adapter's nominal baud rate.
    localparam realtime BIT_NS = 1.0e9 / 115200;
    integer serial;
    logic [7:0] received;
    initial begin
        serial = $fopen("gpio_uart.bin", "wb");
        if (!serial) $fatal(1, "Cannot capture GPIO UART");
        wait (reset_n);
        forever begin
            @(negedge gpio_uart_tx);
            #(BIT_NS / 2);
            if (gpio_uart_tx) $fatal(1, "Invalid UART start bit");
            for (int i = 0; i < 8; i++) begin
                #(BIT_NS);
                received[i] = gpio_uart_tx;
            end
            #(BIT_NS);
            if (!gpio_uart_tx) $fatal(1, "Invalid UART stop bit");
            $fwrite(serial, "%c", received);
            $fflush(serial);
        end
    end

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
