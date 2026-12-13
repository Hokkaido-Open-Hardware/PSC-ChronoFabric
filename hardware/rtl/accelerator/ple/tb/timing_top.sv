module timing_top #(parameter PE_COUNT=1)(input wire clock,reset_n,output reg timing_keep);
    reg [42:0] serial;
    wire ready, rw;
    wire [31:0] data;
    always @(posedge clock) begin
        if(!reset_n) serial<=1;
        else serial<={serial[41:0],serial[42]^serial[21]^serial[0]};
        timing_keep<=^data^ready^rw;
    end
    ple_bus #(.PE_COUNT(PE_COUNT)) dut(.clock,.reset_n,.valid(serial[42]),
       .wr(serial[41]),.addr(serial[39:32]),.wdata(serial[31:0]),
       .ready,.rdata(data),.response_write(rw));
endmodule
