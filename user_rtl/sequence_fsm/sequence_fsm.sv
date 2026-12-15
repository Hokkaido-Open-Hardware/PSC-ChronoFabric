// One byte per edge, MSB first within CRC calculation.
// Frame: AA 55 AA 7E | type (01/02) | length (1..16) | payload | CRC | 0D 0A
// CRC-8 polynomial 07, initial value 00, covers type through payload.
// result = {error[2:0], accepted, state[3:0], remaining[7:0], crc[7:0]}.
// Errors pulse for one clock: 1 type, 2 length, 3 CRC, 4 terminator.
// A rejected AA byte can start the next frame.
module sequence_fsm(
    input logic clk, rst,
    input logic [7:0] stimulus,
    output logic [23:0] result
);
    localparam logic [3:0] SEARCH = 0, SYNC1 = 1, SYNC2 = 2, SYNC3 = 3,
        KIND = 4, LENGTH = 5, DATA = 6, CHECK = 7, CR = 8, LF = 9;
    logic [3:0] state;
    logic [7:0] remaining, crc;
    logic [2:0] error;
    logic accepted;
    wire [3:0] restart = stimulus == 8'haa ? SYNC1 : SEARCH;
    assign result = {error, accepted, state, remaining, crc};

    function automatic [7:0] crc8(input logic [7:0] value);
        logic [7:0] c;
        begin
            c = value;
            for (integer i = 0; i < 8; i = i + 1)
                c = (c << 1) ^ (c[7] ? 8'h07 : 8'h00);
            crc8 = c;
        end
    endfunction

    always_ff @(posedge clk) begin
        if (rst) begin
            state <= SEARCH;
            remaining <= 0;
            crc <= 0;
            error <= 0;
            accepted <= 0;
        end else begin
            error <= 0;
            accepted <= 0;
            case (state)
                SEARCH: state <= restart;
                SYNC1: state <= stimulus == 8'h55 ? SYNC2 : restart;
                SYNC2: state <= stimulus == 8'haa ? SYNC3 : SEARCH;
                SYNC3: begin
                    if (stimulus == 8'h7e) begin
                        state <= KIND;
                        crc <= 0;
                    end else
                        state <= stimulus == 8'h55 ? SYNC2 : restart;
                end
                KIND: begin
                    if (stimulus == 1 || stimulus == 2) begin
                        crc <= crc8(stimulus);
                        state <= LENGTH;
                    end else begin
                        error <= 1;
                        state <= restart;
                    end
                end
                LENGTH: begin
                    if (stimulus >= 1 && stimulus <= 16) begin
                        remaining <= stimulus;
                        crc <= crc8(crc ^ stimulus);
                        state <= DATA;
                    end else begin
                        error <= 2;
                        state <= restart;
                    end
                end
                DATA: begin
                    crc <= crc8(crc ^ stimulus);
                    remaining <= remaining - 1'b1;
                    if (remaining == 1) state <= CHECK;
                end
                CHECK: begin
                    if (stimulus == crc) state <= CR;
                    else begin
                        error <= 3;
                        state <= restart;
                    end
                end
                CR: begin
                    if (stimulus == 8'h0d) state <= LF;
                    else begin
                        error <= 4;
                        state <= restart;
                    end
                end
                LF: begin
                    accepted <= stimulus == 8'h0a;
                    error <= stimulus == 8'h0a ? 3'd0 : 3'd4;
                    state <= restart;
                end
                default: state <= SEARCH;
            endcase
        end
    end
endmodule
