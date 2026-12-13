module tb;
logic clock=0, reset_n=1;
logic [31:0] pc, op, alu;
RV32I dut(clock,reset_n,pc,op,alu);
integer i;
logic [31:0] digest=0;
time start_time;
initial begin
 $readmemh("test.hex", dut.mem);
 #1 reset_n=0; #1 reset_n=1;
 start_time=$time;
 for(i=0;i<1000000;i=i+1) begin
  #1 clock=1;
  digest={digest[26:0],digest[31:27]} ^ pc ^ op ^ alu;
  #1 clock=0;
 end
 $display("RESULT %08x %0t",digest,$time-start_time);
 $finish;
end
endmodule
