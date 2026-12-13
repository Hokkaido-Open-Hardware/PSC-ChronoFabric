module manual;
    reg clock=0, reset_n=0,valid=0,wr=0;
    reg [7:0] addr=0;
    reg [31:0] wdata=0;
    wire ready;
    wire [31:0] rdata;
    always #1 clock=!clock;
    ple dut(.*);
    task write_word(input [7:0] off,input [31:0] data);
        @(negedge clock);addr=off;wdata=data;wr=1;valid=1;
        @(posedge clock); if(!ready) $fatal;
        @(negedge clock);valid=0;wr=0;
    endtask
    task emit(input [63:0] word);
        write_word(44,word[31:0]);write_word(44,word[63:32]);
    endtask
    task check(input [7:0] off,input [31:0] expected);
        @(negedge clock);addr=off;valid=1;
        @(posedge clock);if(!ready || rdata!==expected) $fatal(1,"reg %d got %h expected %h",off,rdata,expected);
        @(negedge clock);valid=0;
    endtask
    always @(posedge clock) if(dut.busy) $display("pc=%h op=%d old=%h a=%h b=%h t2=%h res=%h",dut.pc,dut.op,dut.old[0],dut.a,dut.b,dut.temps[2],dut.scalar_result);
    initial begin
        repeat(2) @(negedge clock);reset_n=1;
        write_word(48,0);write_word(52,19);write_word(52,23);
        emit(64'd35<<58); // LD Q[0] -> t0
        emit((64'd35<<58)|(64'd1<<47)|1); // LD Q[1] -> t1
        emit((64'd8<<58)|(64'd31<<53)|(64'd2<<47)|(64'd1<<35));
        emit((64'd36<<58)|(64'd2<<41)); // next[0]=sum
        emit((64'd36<<58)|1); // next[1]=old[0]
        emit((64'd37<<58)|(64'd2<<41));
        emit((64'd38<<58)|1);
        write_word(20,0);repeat(12) @(posedge clock);
        check(36,42);check(56,1);write_word(48,1);check(52,19);
        write_word(20,0);repeat(12) @(posedge clock);check(36,61);check(72,0);
        $display("manual PASS");$finish;
    end
endmodule
