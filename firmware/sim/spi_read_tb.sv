`timescale 1ns/1ps
// Test master for the repository's SPI NOR model. Each stdin request is a
// 4 KiB XIP page address. Return only bytes sampled on MISO (SPI mode 0).
module spi_read_tb;
    bit cs_n = 1, sck, mosi;
    tri miso, io0;
    tri1 hold_n, wp_n;
    assign io0 = mosi;
    spi_flash_model #(.IMAGE_HEX("flash.hex")) flash (
        .FLASH_SPI_CSN(cs_n), .FLASH_SPI_CLK(sck),
        .FLASH_SPI_MOSI(io0), .FLASH_SPI_MISO(miso),
        .FLASH_SPI_HOLDN(hold_n), .FLASH_SPI_WPN(wp_n)
    );

    logic [31:0] page_addr;
    logic [23:0] offset;
    logic [7:0] data;
    initial begin
        #20;
        while ($fscanf(32'h80000000, "%h", page_addr) == 1) begin
            if (page_addr < 32'h80000000 || page_addr >= 32'h80200000 || |page_addr[11:0])
                $fatal(1, "invalid XIP page %h", page_addr);
            offset = 24'h600000 + page_addr[23:0];
            cs_n = 0;
            for (int i = 31; i >= 0; i--) begin
                mosi = {8'h03, offset} >> i;
                #10 sck = 1;
                #10 sck = 0;
            end
            mosi = 0;
            repeat (4096) begin
                for (int i = 7; i >= 0; i--) begin
                    #10 sck = 1;
                    data[i] = miso;
                    #10 sck = 0;
                end
                if (^data === 1'bx) $fatal(1, "undriven SPI data");
                $write("%02x", data);
            end
            #10 cs_n = 1;
            #10;
            if (miso !== 1'bz) $fatal(1, "MISO was not released");
            $display("");
            $fflush();
        end
    end
endmodule
