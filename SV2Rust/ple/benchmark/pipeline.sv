module pipeline #(parameter PE_COUNT=1);
    bit clock,reset_n,valid,wr;
    reg [7:0] addr;
    reg [31:0] wdata;
    wire ready;
    wire [31:0] rdata;
    always #1 clock=!clock;
    ple #(.PE_COUNT(PE_COUNT)) dut(.*);
    task put(input [7:0] offset,input [31:0] value);
        @(negedge clock); valid=1;wr=1;addr=offset;wdata=value;
        @(posedge clock); if(!ready) $fatal;
        @(negedge clock);valid=0;wr=0;
    endtask
    task emit(input [63:0] word);
        put(44,word[31:0]);put(44,word[63:32]);
    endtask
    initial begin
        repeat(2) @(negedge clock); reset_n=1;
        put(28,0);put(28,0);
        for(integer j=0;j<16;j++) put(52,j+1);
        emit(64'd35<<58);
        repeat(4) emit((64'd8<<58)|(64'd31<<53)); // double t0 four times
        emit(64'd36<<58);
        emit(64'd42<<58);
        emit(64'd37<<58);
        emit((64'd39<<58)|(64'd4<<41)|(64'd1<<16)|16);
        emit((64'd42<<58)|15);
        emit((64'd36<<58)|1);
        emit((64'd38<<58)|1);
        emit(64'd38<<58|1);
        put(20,0);
        repeat(50) @(negedge clock);
        if(dut.busy || dut.error || dut.ticks!=1 || dut.issued!=12 ||
           dut.retired!=12 || dut.memory_stalls!=2 || dut.vector_cycles!=16/PE_COUNT ||
           dut.cycles!=12+2+2+16/PE_COUNT-1 || dut.temps[0]!==~32'd16) $fatal;
        put(48,1);
        addr=52;valid=1;
        @(posedge clock);while(!ready) @(posedge clock);
        if(rdata!==~32'd16) $fatal;
        @(negedge clock);valid=0;
        put(20,0);
        repeat(6) @(negedge clock);
        if(!dut.exec_valid || dut.temps[0]!==~32'd1 * 4) $fatal;
        reset_n=0;@(negedge clock);reset_n=1;
        repeat(8) @(negedge clock);
        if(dut.exec_valid || dut.pre_valid || dut.busy || dut.ticks || dut.retired) $fatal;
        $display("pipeline PASS %d",PE_COUNT);$finish;
    end
endmodule
