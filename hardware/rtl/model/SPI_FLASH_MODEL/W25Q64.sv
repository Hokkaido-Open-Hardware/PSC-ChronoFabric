`timescale 1ns/1ps

// Simulation-only SPI NOR, MSB first, modes 0 and 3. One instance per IC.
// IMAGE_HEX is a byte-oriented readmemh file. @ addresses are byte offsets.
// W25Q64JV-IQ/JQ functional subset, 8 MiB (0x000000..0x7fffff).
// Program and erase complete at CS rising (BUSY=0). No protection registers,
// wear, timing checks, QPI or continuous-read mode. WP# is only used as IO2.
// With QE clear, drive HOLD# high for normal operation. Change HOLD# at SCK low.
module spi_flash_model #(
    parameter integer ADDR_BITS   = 23,          // 12..24, always 3 address bytes
    parameter [23:0]  JEDEC_ID    = 24'hef4017,
    parameter         IMAGE_HEX   = "",
    parameter bit     QUAD_ENABLE = 1'b1         // IQ/JQ: QE fixed high. 0: writable, initially clear
)(
    input  wire         FLASH_SPI_CSN,
    inout  wire         FLASH_SPI_MISO,          // IO1
    inout  wire         FLASH_SPI_MOSI,          // IO0
    input  wire         FLASH_SPI_CLK,
    inout  wire         FLASH_SPI_HOLDN,         // IO3
    inout  wire         FLASH_SPI_WPN            // IO2
);

    localparam integer SIZE = 1 << ADDR_BITS;
    localparam [7:0] READ_ID = 8'h9f, RDSR1 = 8'h05, RDSR2 = 8'h35,
                     WREN = 8'h06, WRDI = 8'h04, WRSR2 = 8'h31,
                     READ = 8'h03, FAST_READ = 8'h0b, DUAL_OUT = 8'h3b,
                     QUAD_OUT = 8'h6b, PAGE_PROGRAM = 8'h02,
                     SECTOR_ERASE = 8'h20, BLOCK_ERASE = 8'hd8,
                     CHIP_ERASE = 8'hc7, CHIP_ERASE_ALT = 8'h60;

    typedef enum logic [2:0] {COMMAND, ADDRESS, DUMMY, SEND, RECEIVE, DONE, IGNORE} phase_t;
    phase_t phase = COMMAND;

    reg [7:0] mem [0:SIZE-1];
    reg [7:0] page [0:255];
    reg [7:0] opcode, shift_in, status_in;
    reg [23:0] addr;
    reg [7:0] page_index;
    reg [2:0] bit_index = 0;
    reg [1:0] byte_index = 0;
    reg       have_data = 0;
    reg       wel = 0;
    reg       qe = QUAD_ENABLE;
    wire      held = !qe && !FLASH_SPI_HOLDN;

    initial begin
        if (ADDR_BITS < 12 || ADDR_BITS > 24)
            $fatal(1, "SPI NOR requires 12..24 address bits");
        for (integer i = 0; i < SIZE; i = i + 1)
            mem[i] = 8'hff;
        if (IMAGE_HEX != "")
            $readmemh(IMAGE_HEX, mem);
    end

    // Byte writes wrap within the selected page. A repeated offset replaces
    // the earlier buffered byte. NOR programming itself can only clear bits.
    task automatic finish_write;
        integer base, length;
        begin
            case (opcode)
                PAGE_PROGRAM: begin
                    base = int'(addr[ADDR_BITS-1:0]) & ~255;
                    for (integer i = 0; i < 256; i = i + 1)
                        mem[base+i] = mem[base+i] & page[i];
                end
                WRSR2: qe = QUAD_ENABLE | status_in[1];
                default: begin
                    case (opcode)
                        SECTOR_ERASE: length = 4096;
                        BLOCK_ERASE:  length = (SIZE < 65536) ? SIZE : 65536;
                        default:      length = SIZE;
                    endcase
                    base = (length == SIZE) ? 0 : int'(addr[ADDR_BITS-1:0]) & ~(length-1);
                    for (integer i = 0; i < length; i = i + 1)
                        mem[base+i] = 8'hff;
                end
            endcase
            wel = 0;
        end
    endtask

    task automatic receive_byte(input [7:0] data);
        case (phase)
            COMMAND: begin
                opcode = data;
                case (data)
                    READ_ID, RDSR1, RDSR2: phase = SEND;
                    READ, FAST_READ, DUAL_OUT, PAGE_PROGRAM,
                    SECTOR_ERASE, BLOCK_ERASE: phase = ADDRESS;
                    QUAD_OUT: begin
                        if (qe) phase = ADDRESS;
                        else phase = IGNORE;
                    end
                    WREN, WRDI, CHIP_ERASE, CHIP_ERASE_ALT: phase = DONE;
                    WRSR2: phase = RECEIVE;
                    default: phase = IGNORE;
                endcase
            end
            ADDRESS: begin
                addr = {addr[15:0], data};
                if (byte_index == 2) begin
                    byte_index = 0;
                    case (opcode)
                        READ: phase = SEND;
                        FAST_READ, DUAL_OUT, QUAD_OUT: phase = DUMMY;
                        PAGE_PROGRAM: begin
                            page_index = data;
                            for (integer i = 0; i < 256; i = i + 1)
                                page[i] = 8'hff;
                            phase = RECEIVE;
                        end
                        default: phase = DONE;
                    endcase
                end else byte_index = byte_index + 1'b1;
            end
            DUMMY: phase = SEND;  // eight SCKs, including dual/quad output reads
            RECEIVE: begin
                if (opcode == WRSR2) begin
                    status_in = data;
                    phase = DONE;
                end else begin
                    page[page_index] = data;
                    page_index = page_index + 1'b1;
                    have_data = 1;
                end
            end
            default: phase = IGNORE;
        endcase
    endtask

    // Sample on rising edges. CS rising discards truncated frames.
    always @(posedge FLASH_SPI_CLK or posedge FLASH_SPI_CSN) begin
        if (FLASH_SPI_CSN) begin
            if (phase == DONE || (phase == RECEIVE && have_data && bit_index == 0)) begin
                if (opcode == WREN) wel = 1;
                else if (opcode == WRDI) wel = 0;
                else if (wel) finish_write();
            end
            phase = COMMAND;
            bit_index = 0;
            byte_index = 0;
            have_data = 0;
        end else if (!held) begin
            case (phase)
                SEND: begin
                    case (opcode)
                        QUAD_OUT: bit_index = bit_index + 3'd4;
                        DUAL_OUT: bit_index = bit_index + 3'd2;
                        default:  bit_index = bit_index + 3'd1;
                    endcase
                    if (bit_index == 0) begin
                        if (opcode == READ_ID) begin
                            if (byte_index == 2) phase = IGNORE;
                            else byte_index = byte_index + 1'b1;
                        end else addr = addr + 1'b1;
                    end
                end
                DONE: phase = IGNORE;  // unexpected extra clocks
                IGNORE: ;
                default: begin
                    shift_in = {shift_in[6:0], FLASH_SPI_MOSI};
                    bit_index = bit_index + 1'b1;
                    if (bit_index == 0) receive_byte(shift_in);
                end
            endcase
        end
    end

    // Launch data on falling edges, leaving all unused lanes high impedance.
    reg [7:0] tx;
    reg [3:0] drive = 0;
    reg [3:0] dout;
    always @(negedge FLASH_SPI_CLK or posedge FLASH_SPI_CSN) begin
        if (FLASH_SPI_CSN) drive = 0;
        else if (!held) begin
            drive = 0;
            if (phase == SEND) begin
                case (opcode)
                    READ_ID: tx = JEDEC_ID[23 - byte_index*8 -: 8];
                    RDSR1:   tx = {6'b0, wel, 1'b0};
                    RDSR2:   tx = {6'b0, qe, 1'b0};
                    default: tx = mem[addr[ADDR_BITS-1:0]];
                endcase
                tx = tx << bit_index;
                case (opcode)
                    QUAD_OUT: begin drive = 4'b1111; dout = tx[7:4]; end
                    DUAL_OUT: begin drive = 4'b0011; dout = {2'b0, tx[7:6]}; end
                    default:  begin drive = 4'b0010; dout = {2'b0, tx[7], 1'b0}; end
                endcase
            end
        end
    end

    wire active = !FLASH_SPI_CSN && !held;
    assign FLASH_SPI_MOSI  = active && drive[0] ? dout[0] : 1'bz;
    assign FLASH_SPI_MISO  = active && drive[1] ? dout[1] : 1'bz;
    assign FLASH_SPI_WPN   = active && drive[2] ? dout[2] : 1'bz;
    assign FLASH_SPI_HOLDN = !FLASH_SPI_CSN && drive[3] ? dout[3] : 1'bz;

endmodule
