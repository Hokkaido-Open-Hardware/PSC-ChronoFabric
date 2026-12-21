// Optional instruction-driven launch test. Only the bus master is substituted.
// One ideal instruction ROM, no OS, no simulated AE350 instruction timing.
bit v1_reset_n, v1_ack;
wire v1_fetch, v1_load, v1_store, v1_burst;
wire [31:0] v1_pc, v1_ra, v1_wa, v1_data;
logic [31:0] v1_rom[0:127], v1_reply;
logic [6:0] rom_index;
logic [3:0] beats;
always @(posedge CORE_CLK) begin
    if (!v1_reset_n) beats <= 0;
    else if (v1_fetch) begin
        rom_index <= v1_pc[8:2];
        beats <= v1_burst ? 8 : 1;
    end else if (beats != 0) begin
        beats <= beats-1;
        rom_index <= rom_index+1;
    end
end
PSC_RV32_core v1(
    .clock(CORE_CLK), .reset_n(v1_reset_n), .cpu_stop(1'b0), .timer_irq_ext(1'b0),
    .program_mem_burst_mode(v1_burst), .program_mem_req_ready(beats==0),
    .program_mem_read_valid(v1_fetch), .program_mem_read_address(v1_pc),
    .program_mem_read_ready(beats!=0), .program_mem_read_data(v1_rom[rom_index]),
    .data_mem_req_ready(1'b1), .data_mem_read_valid(v1_load), .data_mem_read_address(v1_ra),
    .data_mem_read_ready(v1_ack), .data_mem_read_data(v1_reply),
    .data_mem_write_valid(v1_store), .mem_write_address(v1_wa), .mem_write_data(v1_data),
    .data_mem_write_ready(v1_ack), .mmu_data_mem_read_ready(1'b0),
    .mmu_data_mem_read_data('0), .mmu_data_req_ready(1'b0),
    .csr_DMA_STATUS('0), .csr_SA_STATUS('0), .csr_CPU_MON_CYCLE('0)
);

task automatic v1_launch(input int fd, count, tick);
    int wr[0:31], off[0:31], p, timeout_cycles;
    logic [31:0] data[0:31], mask, high, bus_addr;
    if (count!=18) $fatal(1,"Expected resident launch");
    v1_reset_n=0;
    v1_rom[0]={PLE[31:12],5'd1,7'h37}; // lui x1, PLE
    p=1;
    for (int j=0;j<count;j++) begin
        if ($fscanf(fd,"%d %d %h %h",wr[j],off[j],data[j],mask)!=4 ||
            wr[j]>1 || mask!='1 || off[j]>=2048) $fatal(1,"Bad resident request");
        if (wr[j]) begin
            high=data[j]+2048;
            v1_rom[p]={high[31:12],5'd2,7'h37};
            v1_rom[p+1]={data[j][11:0],5'd2,3'b000,5'd2,7'h13}; // addi
            v1_rom[p+2]={off[j][11:5],5'd2,5'd1,3'b010,off[j][4:0],7'h23}; // sw
            p+=3;
        end else begin
            v1_rom[p]={off[j][11:0],5'd1,3'b010,5'd3,7'h03}; // lw
            p++;
        end
    end
    v1_rom[p]=32'h6f;
    @(negedge CORE_CLK);
    v1_reset_n=1;
    for (int j=0;j<count;j++) begin
        timeout_cycles=0;
        do begin
            @(negedge CORE_CLK);
            if (++timeout_cycles>4096) $fatal(1,"V1 timeout op=%d pc=%h",j,v1_pc);
        end while (!v1_store && !v1_load);
        bus_addr=v1_store ? v1_wa : v1_ra;
        if (v1_store != wr[j] || bus_addr != PLE+off[j] || (v1_store && v1_data!=data[j]))
            $fatal(1,"V1 request %d addr=%h data=%h",j,bus_addr,v1_data);
        io(v1_store,bus_addr,v1_store ? v1_data : data[j]);
        v1_reply=EXTS_HRDATA;
        // AHB completion may fall after the last rising core edge.
        // Present the reply across exactly one rising edge at both rates.
        @(negedge CORE_CLK);
        v1_ack=1;
        @(negedge CORE_CLK);
        v1_ack=0;
    end
    v1_reset_n=0;
    $display("V1_LAUNCH %0d %0d",tick,count);
endtask
