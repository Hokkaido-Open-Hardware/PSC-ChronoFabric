`timescale 1ns/1ps

// AE350 Extended AHB Slave window (E800_0000) -> PSC register offsets.
// One transfer in flight. The request and reply toggles cross through
// synchronizers. Each payload is held until the other side acknowledges it.
module PSC_AE350_MMIO (
    input wire hclk, hreset_n,
    input wire hsel,
    input wire [31:0] haddr, hwdata,
    input wire [1:0] htrans,
    input wire [2:0] hsize,
    input wire hwrite,
    output reg [31:0] hrdata,
    output wire hready, hresp,

    input wire clock,
    output reg valid, rw,
    output reg [31:0] addr, wdata,
    input wire ready, hold_until_ready,
    input wire [31:0] rdata
);
    localparam IDLE=0, DATA=1, WAIT_ACK=2, ERROR=3, DONE=4;
    reg [2:0] state;
    reg request, reply;
    reg [15:0] offset;
    reg write;
    reg [31:0] payload, result;
    reg fault, response_error;
    (* ASYNC_REG = "TRUE" *) reg [1:0] request_sync, reply_sync;
    assign hready = state == IDLE || state == DONE;
    assign hresp = state == ERROR || (state == DONE && response_error);

    always @(posedge hclk or negedge hreset_n) begin
        if (!hreset_n) begin
            state <= IDLE;
            request <= 0;
            reply_sync <= 0;
            offset <= 0;
            write <= 0;
            payload <= 0;
            hrdata <= 0;
            response_error <= 0;
        end else begin
            reply_sync <= {reply_sync[0],reply};
            case (state)
                IDLE, DONE: begin
                    response_error <= 0;
                    if (!hsel || !htrans[1]) state <= IDLE;
                    else if (haddr[31:16] != 16'he800 || hsize != 2 || |haddr[1:0])
                        state <= ERROR;
                    else begin
                        offset <= haddr[15:0];
                        write <= hwrite;
                        state <= DATA;
                    end
                end
                DATA: begin
                    payload <= hwdata;
                    request <= !request;
                    state <= WAIT_ACK;
                end
                WAIT_ACK: if (reply_sync[1] == request) begin
                    hrdata <= result;
                    state <= fault ? ERROR : DONE;
                end
                ERROR: begin response_error <= 1; state <= DONE; end
                default: state <= IDLE;
            endcase
        end
    end

    // A single-cycle valid pulse is required by the PSC FIFOs. Keep
    // address/data stable through the registered peripheral response.
    reg pending;
    reg [7:0] timeout_count;
    (* ASYNC_REG = "TRUE" *) reg [1:0] reset_sync;
    always @(posedge clock or negedge hreset_n)
        if (!hreset_n) reset_sync <= 0;
        else reset_sync <= {reset_sync[0],1'b1};

    always @(posedge clock or negedge reset_sync[1]) begin
        if (!reset_sync[1]) begin
            request_sync <= 0;
            reply <= 0;
            valid <= 0;
            pending <= 0;
            timeout_count <= 0;
            rw <= 0;
            addr <= 0;
            wdata <= 0;
            result <= 0;
            fault <= 0;
        end else begin
            request_sync <= {request_sync[0],request};
            valid <= 0;
            if (!pending && request_sync[1] != reply) begin
                addr <= {16'h1000,offset};
                wdata <= payload;
                rw <= write;
                valid <= 1;
                pending <= 1;
                timeout_count <= 0;
            end else if (pending) begin
                timeout_count <= timeout_count + 1'b1;
                // PLE memory operations and fences can take many cycles.
                if (ready || (!hold_until_ready && &timeout_count)) begin
                    fault <= !ready;
                    result <= rdata;
                    reply <= request_sync[1];
                    pending <= 0;
                end else if (hold_until_ready) valid <= 1;
            end
        end
    end
endmodule
