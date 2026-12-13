module fsm(input clk, rst, go, output logic [1:0] state);
    localparam IDLE = 0, ACTIVE = 1, DONE = 2;
    always_ff @(posedge clk)
        if (rst) state <= IDLE;
        else case (state)
            IDLE: if (go) state <= ACTIVE;
            ACTIVE: state <= DONE;
            default: state <= IDLE;
        endcase
endmodule
