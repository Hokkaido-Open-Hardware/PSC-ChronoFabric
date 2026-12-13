// Bus transaction completes on a rising edge with valid && ready.
module ple #(parameter PE_COUNT=1, CODE_DEPTH=512, STATE_DEPTH=512)(
    input wire clock, reset_n, valid, wr, input wire [7:0] addr,
    input wire [31:0] wdata, output wire ready, output reg [31:0] rdata
);
    localparam IMM=34, LD=35, ST=36, OUT=37, END_OP=38, VECTOR=39, PAIR=40, MUL16=41, LD_NEXT=42;
    localparam ROWS=STATE_DEPTH/PE_COUNT;
    reg [63:0] code[0:CODE_DEPTH-1];
    reg [31:0] temps[0:47], inputs[0:15], outputs[0:15];
    reg [31:0] pc, queued_pc, code_addr, code_low, state_addr, input_addr, output_addr;
    reg [31:0] cycles,ticks,active,accesses,error;
    reg busy,queued,bank;
    reg [31:0] cursor,previous,reduction,vector_address;
    localparam FETCH=0, PREFETCH=1, EXEC=2;
    reg pre_valid, exec_valid;
    reg [31:0] fetch_pc, pre_pc;
    reg [63:0] pre_insn, insn;
    // Compatibility view for the passive retirement monitor.
    wire [1:0] stage=exec_valid ? EXEC : pre_valid ? PREFETCH : FETCH;
    wire [5:0] op=insn[63:58], dest=insn[52:47];
    wire [4:0] width_m1=insn[57:53];
    wire [31:0] imm=insn[31:0];
    wire [31:0] count={16'd0,imm[15:0]};
    wire [7:0] stride=imm[23:16];
    wire vector_op=op==VECTOR;
    reg second_half;
    wire pair_op=op==PAIR;
    wire bad_pair=insn[57:52]>18 || insn[28:23]>18 ||
                  insn[46:41]>=48 || insn[17:12]>=48;
    // Last write bypass covers immediate RAWs on all scalar and PAIR ports.
    reg bypass_valid;
    reg [5:0] bypass_dest;
    reg [31:0] bypass_data;
    wire [31:0] operands[0:63];
    for(genvar r=0;r<48;r=r+1) begin: temp_read
        assign operands[r]=bypass_valid && bypass_dest==r ? bypass_data : temps[r];
    end
    for(genvar r=48;r<64;r=r+1) begin: input_read
        assign operands[r]=inputs[r-48];
    end
    wire [31:0] a=operands[insn[46:41]];
    wire [31:0] b=operands[insn[40:35]];
    wire [31:0] c=operands[insn[34:29]];
    wire [31:0] results[0:PE_COUNT-1], old[0:PE_COUNT-1], host_word[0:PE_COUNT-1];
    wire [31:0] next_word[0:PE_COUNT-1];
    wire [31:0] lane_word[0:PE_COUNT-1];
    wire [31:0] address_base=vector_op ? vector_address : imm;
    wire [31:0] last_word=(count-1)*stride;
    wire bad_vector=count==0 || stride==0 || last_word>=STATE_DEPTH ||
                    (PE_COUNT>1 && stride!=1) || insn[46:41]>33;
    wire bad=(op>LD_NEXT) || (pair_op && bad_pair) || ((op==LD || op==ST || op==LD_NEXT) && imm>=STATE_DEPTH) ||
             ((op<=LD || op==LD_NEXT || op==MUL16) && dest>=48) || (op==OUT && dest>=16) ||
             (vector_op && bad_vector);
    wire host_state=reset_n && valid && ready && wr && (addr==52 || addr==80) && state_addr<STATE_DEPTH;
    wire [31:0] scalar_result=results[0] & (32'hffffffff>>(31-width_m1));
    reg [31:0] group_xor;
    integer k;
    always @* begin
        group_xor=0;
        for(k=0;k<PE_COUNT;k=k+1) group_xor=group_xor^lane_word[k];
    end
    wire [31:0] stored=(insn[34] && !b) ? old[imm%PE_COUNT] : a;
    wire fault=bad || (pc==CODE_DEPTH-1 && op!=END_OP);
    wire execute=busy && exec_valid && !fault;
    wire repeat_group=execute && vector_op && cursor+PE_COUNT<count;
    wire repeat_pair=execute && pair_op && PE_COUNT==1 && !second_half;
    wire hold_exec=repeat_group || repeat_pair;
    wire flush=busy && exec_valid && (fault || op==END_OP);
    // Simultaneous next-bank read/write of one row has undefined RAM semantics.
    // Retire the writer, hold F/P and insert one bubble before the reload.
    wire [31:0] reload=pre_insn[31:0];
    wire collision=execute && pre_valid && pre_insn[63:58]==LD_NEXT &&
        ((op==ST && imm==reload) ||
         (vector_op && !repeat_group && reload>=vector_address &&
          reload-vector_address<count-cursor));
    wire advance=busy && !flush && !hold_exec && !collision;
    wire fetch_valid=advance && fetch_pc<CODE_DEPTH &&
                     !(pre_valid && pre_insn[63:58]==END_OP);
    wire [31:0] pre_address=pre_insn[63:58]==VECTOR ? 0 : pre_insn[31:0];
    always @(posedge clock) if(fetch_valid)
        pre_insn<=code[fetch_pc[$clog2(CODE_DEPTH)-1:0]];

    reg [31:0] fetch_cycles,exec_cycles,issued,retired,stalls,memory_stalls,vector_cycles,flushes;
    // Register sources are consumed in EXEC after the prior write edge.
    // Every producer completes before a dependent instruction enters EXEC.
    wire [31:0] raw_stalls=0;
    genvar g;
    generate for(g=0;g<PE_COUNT;g=g+1) begin: lane
        reg [31:0] ram_a[0:ROWS-1],ram_b[0:ROWS-1],seeds[0:ROWS-1];
        wire [31:0] row=(busy ? address_base : state_addr)/PE_COUNT;
        wire [$clog2(ROWS)-1:0] idx=row;
        wire [$clog2(ROWS)-1:0] read_idx=!busy ? idx : repeat_group
            ? (vector_address+PE_COUNT*stride)/PE_COUNT : pre_address/PE_COUNT;
        reg [31:0] q_a,q_b,q_seed;
        always @(posedge clock) begin
            q_a<=ram_a[read_idx];
            q_b<=ram_b[read_idx];
            q_seed<=seeds[read_idx];
        end
        assign old[g]=bank ? q_b : q_a;
        assign host_word[g]=old[g];
        assign next_word[g]=bank ? q_a : q_b;
        wire [31:0] feed;
        if(g==0) assign feed=cursor==0 ? inputs[0]<<16 : previous;
        else assign feed=old[g-1];
        wire [28:0] half_insn=(g==0 && !second_half) ? insn[57:29] : insn[28:0];
        wire [5:0] pa=half_insn[11:6], pb=half_insn[5:0];
        wire [31:0] va=operands[pa];
        wire [31:0] vb=operands[pb];
        ple_pe alu(vector_op ? insn[46:41] : pair_op ? half_insn[28:23] : op,
                   vector_op ? old[g] : pair_op ? va : a,
                   vector_op ? feed : pair_op ? vb : b,c,results[g]);
        wire enabled=cursor+g<count;
        wire [31:0] value=inputs[1][0] ? q_seed : results[g];
        assign lane_word[g]=!enabled ? 0 :
            (imm[24] && cursor+g==count-1 ? value & 32'hffff : value);
        wire store_scalar=op==ST && imm%PE_COUNT==g;
        wire store_vector=vector_op && enabled;
        always @(posedge clock) begin
            if(host_state && state_addr%PE_COUNT==g) begin
                if(addr==52) begin
                    if(bank) ram_b[idx]<=wdata; else ram_a[idx]<=wdata;
                end
                seeds[idx]<=wdata;
            end else if(reset_n && execute && (store_scalar || store_vector)) begin
                if(bank) ram_a[idx]<=store_vector ? lane_word[g] : stored;
                else ram_b[idx]<=store_vector ? lane_word[g] : stored;
            end
        end
    end endgenerate
    // Status and counters remain readable. Output reads wait for publication.
    reg state_response;
    always @(posedge clock) state_response<=reset_n && valid && !wr && addr==52 && !busy && !queued && !state_response;
    assign ready=(wr || addr!=52 || state_response) && valid && (!(busy||queued) || (wr && addr==20 && !queued) || (!wr && addr!=8'h24 && addr!=8'h34));
    always @* begin
        case(addr)
            0:rdata=32'h504c4531;
            4:rdata=1;
            8:rdata=PE_COUNT;
            16:rdata={30'd0,error!=0,busy||queued};
            36:rdata=outputs[output_addr[3:0]];
            52:rdata=host_word[state_addr%PE_COUNT];
            56:rdata=ticks;
            60:rdata=cycles;
            64:rdata=active;
            68:rdata=0; // statically conflict-free issue
            72:rdata=error;
            76:rdata=accesses;
            84:rdata=CODE_DEPTH;
            88:rdata=STATE_DEPTH;
            92:rdata=1; // MUL16 and next-bank spill reload
            96:rdata=fetch_cycles;
            100:rdata=exec_cycles;
            104:rdata=issued;
            108:rdata=retired;
            112:rdata=stalls;
            116:rdata=raw_stalls;
            120:rdata=memory_stalls;
            124:rdata=vector_cycles;
            128:rdata=flushes;
            default:rdata=0;
        endcase
    end
    always @(posedge clock) begin
        if(!reset_n || (valid && ready && wr && addr==12)) begin
            pre_valid<=0;exec_valid<=0;fetch_pc<=0;bypass_valid<=0;
            fetch_cycles<=0;exec_cycles<=0;issued<=0;retired<=0;
            stalls<=0;memory_stalls<=0;vector_cycles<=0;flushes<=0;
            second_half<=0;vector_address<=0;busy<=0; queued<=0; bank<=0; ticks<=0;cycles<=0;active<=0;
            accesses<=0;error<=0;pc<=0;cursor<=0;previous<=0;reduction<=0;
            outputs[0]<=0;input_addr<=0;output_addr<=0;state_addr<=0;code_addr<=0;code_low<=0;
        end else begin
            if(valid && ready && wr) case(addr)
                20: if(wdata<CODE_DEPTH) begin queued<=1;queued_pc<=wdata;end else error<=1;
                24: input_addr<=wdata;
                28: if(input_addr<16) begin inputs[input_addr[3:0]]<=wdata;input_addr<=input_addr+1;end else error<=2;
                32: output_addr<=wdata;
                40: code_addr<=wdata;
                44: if(code_addr/2>=CODE_DEPTH) error<=3;
                    else begin
                        if(code_addr[0]) code[code_addr/2]<={wdata,code_low}; else code_low<=wdata;
                        code_addr<=code_addr+1;
                    end
                48: state_addr<=wdata;
                52,80: if(state_addr<STATE_DEPTH) state_addr<=state_addr+1;else error<=4;
                default:error<=5;
            endcase
            if(queued && !busy) begin
                fetch_pc<=queued_pc;
                pre_valid<=0;exec_valid<=0;second_half<=0;vector_address<=0;busy<=1;queued<=0;cursor<=0;reduction<=0;previous<=0;
            end
            bypass_valid<=execute && (op<=LD || op==LD_NEXT || op==MUL16);
            if(busy) begin
                cycles<=cycles+1;
                if(fetch_valid) begin
                    pre_pc<=fetch_pc;
                    fetch_pc<=fetch_pc+1;
                    fetch_cycles<=fetch_cycles+1;
                end
                if(flush) begin
                    pre_valid<=0;
                    exec_valid<=0;
                    busy<=0;
                    flushes<=flushes+1;
                    if(fault) error<=6;
                end else if(collision) begin
                    exec_valid<=0;
                    memory_stalls<=memory_stalls+1;
                end else if(advance) begin
                    pre_valid<=fetch_valid;
                    exec_valid<=pre_valid;
                    if(pre_valid) begin
                        insn<=pre_insn;
                        pc<=pre_pc;
                        issued<=issued+1;
                    end
                end
                if(hold_exec || collision) stalls<=stalls+1;
                if(execute) begin
                    exec_cycles<=exec_cycles+1;
                    if(!hold_exec) retired<=retired+1;
                    if(vector_op) vector_cycles<=vector_cycles+1;
                    bypass_dest<=dest;
                    case(op)
                        IMM: bypass_data<=imm;
                        LD: bypass_data<=old[imm%PE_COUNT];
                        LD_NEXT: bypass_data<=next_word[imm%PE_COUNT];
                        default: bypass_data<=scalar_result;
                    endcase
                    case(op)
                        IMM: temps[dest]<=imm;
                        LD: begin temps[dest]<=old[imm%PE_COUNT];accesses<=accesses+1;end
                        LD_NEXT: begin temps[dest]<=next_word[imm%PE_COUNT];accesses<=accesses+1;end
                        ST: accesses<=accesses+1;
                        OUT: outputs[dest]<=a;
                        END_OP: begin
                            busy<=0;
                            if(|imm[1:0]) bank<=!bank;
                            if(imm[0]) ticks<=ticks+1;
                        end
                        PAIR: begin
                            if(!second_half)
                                temps[insn[46:41]]<=results[0] & (32'hffffffff>>(31-insn[51:47]));
                            if(PE_COUNT==1 && !second_half) begin
                                second_half<=1;
                            end else begin
                                temps[insn[17:12]]<=results[PE_COUNT==1 ? 0 : 1] &
                                    (32'hffffffff>>(31-insn[22:18]));
                                second_half<=0;
                            end
                            active<=active+(PE_COUNT==1 ? 1 : 2);
                        end
                        VECTOR: begin
                            active<=active+(count-cursor<PE_COUNT ? count-cursor : PE_COUNT);
                            accesses<=accesses+2*(count-cursor<PE_COUNT ? count-cursor : PE_COUNT);
                            previous<=old[PE_COUNT-1];
                            if(cursor+PE_COUNT>=count) begin
                                outputs[0]<=((reduction^group_xor)^((reduction^group_xor)>>16))&32'hffff;
                                cursor<=0;vector_address<=0;reduction<=0;
                            end else begin vector_address<=vector_address+PE_COUNT*stride;cursor<=cursor+PE_COUNT;reduction<=reduction^group_xor;end
                        end
                        default:begin temps[dest]<=scalar_result;active<=active+1;end
                    endcase
                end
            end
        end
    end
endmodule
