`define TOP ae350_bus_tb.dut
`define P `TOP.u_soc.u_ple
`define E `P.u_engine
`define C `P.u_cache
bit boot,ack;
wire fetch,load,store,burst;
wire [31:0] pc,ra,wa,wd;
wire [2:0] sel;
logic [31:0] ram[0:262143],resp;
int left,ip;
longint cycles,ddrreads,ddrwrites,hostwait,ddrwait,mmio,dcnt,peclk,temps,readwait,l2busy;
longint launches, grouped_tiles, completions;
always @(posedge CORE_CLK) cycles++;
always @(posedge DDR_CLK) if (`TOP.app_en && `TOP.app_rdy) begin
    if (`TOP.app_cmd==1) ddrreads++; else ddrwrites++;
end
always @(posedge `TOP.u_soc.engine_clk) begin
    peclk++;
    if (`E.group_run && `E.group_done) grouped_tiles+=8;
    if (`E.busy && `E.phase==`E.DECODE && `E.end_packet) completions++;
    if (`C.state==12 || `C.state==13) readwait++;
    if (`C.state!=1) l2busy++;
    if (`E.busy && $countones(`P.u_temp.pending)>1) temps++;
end
always @(negedge CORE_CLK) if (boot) begin
    if (fetch) begin ip=pc>>2; left=burst?8:1; end
    else if (left>0) begin ip++;left--; end
    if (cpu.illegal_instruction || cpu.d_pf_event) $fatal(1,"CPU fault %h",pc);
end
PSC_RV32_core cpu(
    .clock(CORE_CLK),.reset_n(boot),.cpu_stop(1'b0),.timer_irq_ext(1'b0),
    .program_mem_burst_mode(burst),.program_mem_req_ready(left==0),
    .program_mem_read_valid(fetch),.program_mem_read_address(pc),
    .program_mem_read_ready(left!=0),.program_mem_read_data(ram[ip]),
    .data_mem_req_ready(1'b1),.data_mem_read_valid(load),.data_mem_read_address(ra),
    .data_mem_read_ready(ack),.data_mem_read_data(resp),
    .data_mem_write_valid(store),.mem_write_address(wa),.mem_write_data(wd),
    .mem_write_sel(sel),.data_mem_write_ready(ack),.mmu_data_mem_read_ready(1'b0),
    .mmu_data_mem_read_data('0),.mmu_data_req_ready(1'b1),
    .csr_DMA_STATUS('0),.csr_SA_STATUS('0),.csr_CPU_MON_CYCLE('0)
);
task automatic stats(input int tag);
    $display("STAT %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d",tag,cycles,peclk,`E.cycles,`E.stalls,`E.fetch_cycles,`E.active,`P.l2_hits,`P.l2_misses,`P.reads,`P.writes,ddrreads,ddrwrites,hostwait,ddrwait,mmio,dcnt,temps,readwait,l2busy,`E.ticks,`P.line_defers,launches,grouped_tiles,completions);
    $fflush();
endtask
task automatic run_sv_bench;
    logic [31:0] a;
    longint t;
    int stop_at;
    if (!$value$plusargs("stop=%d",stop_at)) stop_at=0;
    $readmemh("fw.mem",ram);
    $readmemh("model.hex",`TOP.u_ddr3.mem.mem,131072,134513);
    $readmemh("image.hex",`TOP.u_ddr3.mem.mem,163840,163864);
    @(posedge CORE_CLK);boot=1;
    forever begin
        @(negedge CORE_CLK);
        ack=0;
        if(load||store) begin
            a=store?wa:ra;
            t=cycles;
            if(a<'h100000) begin
                resp=ram[a>>2];
                if(store) case(sel)
                    0:ram[a>>2][8*a[1:0]+:8]=wd[7:0];
                    1:ram[a>>2][16*a[1]+:16]=wd[15:0];
                    2:ram[a>>2]=wd;
                    default:$fatal;
                endcase
            end else if(a=='h100000) begin
                stats(wd);
                if(wd==3||(stop_at!=0 && wd==stop_at)) return;
            end else if(a=='h100004) $display("OUT %08x",wd);
            else if(a[31:12]==20'h1000b) begin
                if(store && (a[11:0]==20 || a[11:0]==164)) launches++;
                io(store,PLE+a[11:0],store?wd:0,0,store?'1:0);
                resp=EXTS_HRDATA;
                @(negedge CORE_CLK);
                hostwait+=cycles-t;
                mmio++;
            end else if(load && (a[31:20]==4 || a[31:20]==5)) begin
                if(a[1:0]!=0) $fatal(1,"unaligned %x",a);
                @(negedge DDR_CLK);
                DDR_HTRANS=2;DDR_HADDR=a;DDR_HSIZE=2;DDR_HWRITE=0;
                @(negedge DDR_CLK);
                DDR_HTRANS=0;DDR_HADDR=~a;
                while(!DDR_HREADY) @(negedge DDR_CLK);
                if(DDR_HRESP) $fatal(1,"DDR error");
                resp=a[2]?DDR_HRDATA[63:32]:DDR_HRDATA[31:0];
                @(negedge CORE_CLK);
                ddrwait+=cycles-t;
                dcnt++;
            end else $fatal(1,"invalid address %x pc=%x",a,pc);
            ack=1;
        end
    end
endtask
