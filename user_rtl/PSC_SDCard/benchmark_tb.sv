module tb;
  reg clock=0, reset_n=0, self_test_en=0;
  reg cpu_rvalid=0, cpu_wvalid=0;
  reg [31:0] cpu_raddr=0, cpu_waddr=0, cpu_wdata=0;
  wire [31:0] cpu_rdata;
  wire cpu_rready, cpu_wready, bypass;
  wire [31:0] sck_edges;
  sim_PSC_SDCard #(.IMAGE_HEX("benchmark_sdcard.hex")) dut(
    .clock(clock), .reset_n(reset_n), .self_test_en(self_test_en),
    .cpu_rvalid(cpu_rvalid), .cpu_raddr(cpu_raddr), .cpu_rdata(cpu_rdata), .cpu_rready(cpu_rready),
    .cpu_wvalid(cpu_wvalid), .cpu_waddr(cpu_waddr), .cpu_wdata(cpu_wdata), .cpu_wready(cpu_wready),
    .spi_bypass_enabled(bypass), .spi_sck_edges(sck_edges));
  integer cycles=0, i, n;
  reg [31:0] digest=0, status, word;
  always #5 clock=~clock;
  always @(posedge clock) if(reset_n) cycles<=cycles+1;
  task write_reg(input [31:0] addr, input [31:0] value);
    begin
      @(negedge clock); cpu_waddr=addr; cpu_wdata=value; cpu_wvalid=1;
      @(negedge clock); cpu_wvalid=0;
      n=0;
      while (!cpu_wready && n<100) begin @(negedge clock); n=n+1; end
      if (!cpu_wready) $fatal(1,"write timeout");
    end
  endtask
  task read_reg(input [31:0] addr, output [31:0] value);
    begin
      @(negedge clock); cpu_raddr=addr; cpu_rvalid=1;
      @(negedge clock); cpu_rvalid=0;
      n=0;
      while (!cpu_rready && n<100) begin @(negedge clock); n=n+1; end
      if (!cpu_rready) $fatal(1,"read timeout addr=%h",addr);
      value=cpu_rdata;
    end
  endtask
  initial begin
    #2 reset_n=0; repeat(4) @(negedge clock); reset_n=1;
    write_reg(32'h10006008, 4);
    write_reg(32'h10006008, 1);
    status=0; n=0;
    while ((status & 4)==0 && n<200000) begin
      read_reg(32'h10006008,status); n=n+1;
    end
    if ((status & 4)==0) $fatal(1,"init timeout status=%h",status);
    read_reg(32'h10006004,word);
    write_reg(32'h10006004,0);
    write_reg(32'h10006008,2);
    status=4; n=0;
    while ((status & 4)!=0 && n<1000) begin
      read_reg(32'h10006008,status); n=n+1;
    end
    if ((status & 4)!=0) $fatal(1,"read did not start status=%h",status);
    n=0;
    while ((status & 4)==0 && n<200000) begin
      read_reg(32'h10006008,status); n=n+1;
    end
    if ((status & 4)==0) $fatal(1,"read timeout status=%h",status);
    for(i=0;i<128;i=i+1) begin
      read_reg(32'h10006000,word);
      if (i==0 && word!==32'h67452301) $fatal(1,"sector word 0 mismatch %h",word);
      if (i==1 && word!==32'hefcdab89) $fatal(1,"sector word 1 mismatch %h",word);
      if (i>1 && word!==0) $fatal(1,"sparse sector word %0d mismatch %h",i,word);
      digest={digest[26:0],digest[31:27]} ^ word;
    end
    $display("RESULT %08x %0d %0d %0d %0d",digest,cycles,sck_edges,dut.u_sd_model.command_count,dut.u_sd_model.read_count);
    $finish;
  end
endmodule
