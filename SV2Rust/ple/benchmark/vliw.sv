// Four-way directed test of split issue, dependencies and mixed upload modes.
module vliw;
    bit clock,reset_n,valid,wr;
    reg [7:0] addr;
    reg [31:0] wdata;
    wire ready;
    wire [31:0] rdata;
    always #1 clock=!clock;
    ple #(.PE_COUNT(4)) dut(.*);
    localparam [63:0] NOP=64'd63<<58;
    task put(input [7:0] offset,input [31:0] value);
        @(negedge clock); valid=1;wr=1;addr=offset;wdata=value;
        @(posedge clock); if(!ready) $fatal;
        @(negedge clock);valid=0;wr=0;
    endtask
    task emit(input [63:0] word);
        put(44,word[31:0]);put(44,word[63:32]);
    endtask
    function automatic [63:0] slot(input [5:0] op,input [6:0] dst,
        input [7:0] a,b,input [31:0] imm);
        slot={op,5'd31,dst,a,b,30'b0}|imm;
    endfunction
    integer stores;
    always @(posedge clock) if(dut.execute && dut.bundle)
        for(integer k=0;k<4;k++) if(dut.bank_we[k]) stores++;
    initial begin
        stores=0;
        repeat(2) @(negedge clock); reset_n=1;
        put(28,0);put(28,0);
        for(integer j=0;j<8;j++) put(52,j+1);
        put(40,32'h80000000);
        // Two reads from bank 0. No partial result may change a sibling source.
        emit(slot(35,0,0,0,0));emit(slot(35,1,0,0,4));
        emit(slot(34,2,0,0,10));emit(NOP);
        emit(slot(8,0,0,1,0));emit(slot(8,1,0,2,0));
        emit(slot(0,2,1,0,0));emit(slot(8,3,1,2,0));
        // Switch to legacy VECTOR NOT and back to packet LD_NEXT.
        put(40,4);emit((64'd39<<58)|(64'd4<<41)|(64'd1<<16)|4);
        put(40,32'h80000018);
        emit(slot(42,4,0,0,0));emit(NOP);emit(NOP);emit(NOP);
        // Two conflicts, one retry cycle. The second grant reads old t0.
        emit(slot(36,0,1,0,0));emit(slot(36,0,0,0,4));
        emit(slot(34,0,0,0,99));emit(slot(36,0,4,0,1));
        emit(slot(42,5,0,0,4));emit(NOP);emit(NOP);emit(NOP);
        emit(slot(36,0,0,0,2));emit(slot(36,0,5,0,3));
        emit(slot(36,0,2,0,5));emit(slot(36,0,3,0,6));
        emit((64'd38<<58)|1);emit(NOP);emit(NOP);emit(NOP);
        put(20,0);
        repeat(24) @(negedge clock);
        if(dut.error || dut.busy || dut.ticks!=1 || dut.bank!==1 || stores!=7 ||
           dut.issued!=8 || dut.retired!=8 || dut.conflicts!=3 || dut.memory_stalls!=5 ||
           dut.vector_cycles!=1 || dut.active!=8) $fatal(1,"issue count or replay failure");
        if(dut.lane[0].ram_b[0]!==11 || dut.lane[0].ram_b[1]!==6 ||
           dut.lane[1].ram_b[0]!==~32'd1 || dut.lane[2].ram_b[0]!==99 ||
           dut.lane[3].ram_b[0]!==6 || dut.lane[1].ram_b[1]!==5 ||
           dut.lane[2].ram_b[1]!==15) $fatal(1,"bad commit");
        put(40,32'h80000000);
        emit(slot(34,0,0,0,3));emit(slot(34,0,0,0,4));emit(NOP);emit(NOP);
        put(20,0);
        repeat(8) @(negedge clock);
        if(dut.error!=6 || dut.ticks!=1 || dut.temps[0]!==99) $fatal(1,"WAW accepted");
        $display("PASS VLIW bank replay, RAW/WAR/WAW, VECTOR, END");$finish;
    end
endmodule
