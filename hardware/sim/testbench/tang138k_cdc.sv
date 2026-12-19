`timescale 1ns/1ps
// Simulation bridge for a single outstanding transaction. Hold each payload
// until its toggle has crossed both synchronizers. Some slaves require a
// one-cycle request pulse, others expect valid until completion.
module tang138k_cdc #(
    parameter integer REQ = 32,
    parameter integer RSP = 32,
    parameter bit PULSE = 0
)(
    input  wire           reset_n,
    input  wire           src_clk,
    input  wire           src_valid,
    input  wire [REQ-1:0] src_data,
    output wire           src_done,
    output reg  [RSP-1:0] src_result,
    input  wire           dst_clk,
    output wire           dst_valid,
    output reg  [REQ-1:0] dst_data,
    input  wire           dst_done,
    input  wire [RSP-1:0] dst_result
);
    reg request, reply, active, issued;
    reg [1:0] req_sync, ack_sync;
    wire pending = req_sync[1] != reply;
    assign dst_valid = pending && (!PULSE || !issued);
    assign src_done = active && ack_sync[1] == request;

    always @(posedge src_clk or negedge reset_n) begin
        if (!reset_n) begin
            request <= 0;
            ack_sync <= 0;
            active <= 0;
            dst_data <= 0;
        end else begin
            ack_sync <= {ack_sync[0],reply};
            if (src_done) active <= 0;
            if (src_valid && !active) begin
                dst_data <= src_data;
                request <= !request;
                active <= 1;
            end
            if (PULSE && src_valid && active)
                $fatal(1, "Overlapping request in %m");
        end
    end

    always @(posedge dst_clk or negedge reset_n) begin
        if (!reset_n) begin
            reply <= 0;
            req_sync <= 0;
            issued <= 0;
            src_result <= 0;
        end else begin
            req_sync <= {req_sync[0],request};
            if (pending) begin
                issued <= !dst_done;
                if (dst_done) begin
                    src_result <= dst_result;
                    reply <= req_sync[1];
                end
            end
        end
    end
endmodule
