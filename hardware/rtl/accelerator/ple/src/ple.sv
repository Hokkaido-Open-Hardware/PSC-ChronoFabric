// Bus transaction completes on a rising edge with valid && ready.
module ple #(parameter PE_COUNT=1, CODE_DEPTH=512, STATE_DEPTH=512)(
    input wire clock, reset_n, valid, wr, input wire [7:0] addr,
    input wire [31:0] wdata, output wire ready, output reg [31:0] rdata
);
    localparam IMM=34, LD=35, ST=36, OUT=37, END_OP=38, VECTOR=39, PAIR=40, MUL16=41, LD_NEXT=42;
    localparam ROWS=STATE_DEPTH/PE_COUNT;
    // One synchronous bank per issue slot. Address bit 31 selects
    // interleaved packet loading, otherwise only slot zero is written.
    reg wide[0:CODE_DEPTH-1];
    reg pre_wide, exec_wide;
    reg [63:0] front[0:PE_COUNT-1], packet[0:PE_COUNT-1];
    wire [30:0] upload=code_addr[30:0]>>1;
    wire [30:0] upload_pc=code_addr[31] ? upload/PE_COUNT : upload;
    wire upload_high=valid && ready && wr && addr==44 && code_addr[0] && upload_pc<CODE_DEPTH;
    localparam NOP=63, IN_PORT=43;
    reg [PE_COUNT-1:0] consumed, grant, selected, used_banks;
    reg split, partial;
    wire [63:0] pre_insn=front[0], insn=packet[0];
    wire bundle=exec_wide && insn[63:58]!=END_OP;
    wire preparing=pre_wide && pre_insn[63:58]!=END_OP;
    wire [PE_COUNT-1:0] alu_valid, slot_valid, mem_valid;
    reg [31:0] bank_read[0:PE_COUNT-1], bank_write[0:PE_COUNT-1], store_data[0:PE_COUNT-1];
    reg [PE_COUNT-1:0] bank_we;
    wire [31:0] writeback[0:PE_COUNT-1];
    wire [31:0] src_a[0:PE_COUNT-1];
    wire [5:0] opcode[0:PE_COUNT-1];
    reg malformed, replay_load;
    reg [31:0] conflicts;
    reg [31:0] temps[0:127], inputs[0:63], outputs[0:63];
    reg [31:0] pc, queued_pc, code_addr, code_low, state_addr, input_addr, output_addr;
    reg [31:0] cycles,ticks,active,accesses,error;
    reg busy,queued,bank;
    reg [31:0] cursor,previous,reduction,vector_address;
    localparam FETCH=0, PREFETCH=1, EXEC=2;
    reg pre_valid, exec_valid;
    reg [31:0] fetch_pc, pre_pc;

    // Compatibility view for the passive retirement monitor.
    wire [1:0] stage=exec_valid ? EXEC : pre_valid ? PREFETCH : FETCH;
    wire [5:0] op=insn[63:58], dest=insn[52:47];
    wire [4:0] width_m1=insn[57:53];
    wire [31:0] imm=insn[31:0];
    wire [31:0] count={16'd0,imm[15:0]};
    wire [7:0] stride=imm[23:16];
    wire vector_op=!bundle && op==VECTOR;
    reg second_half;
    wire pair_op=!bundle && op==PAIR;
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
    wire bad=bundle ? malformed : (op>IN_PORT) || (op==IN_PORT && (imm>=64 || dest>=48)) || (pair_op && bad_pair) || ((op==LD || op==ST || op==LD_NEXT) && imm>=STATE_DEPTH) ||
             ((op<=LD || op==LD_NEXT || op==MUL16) && dest>=48) ||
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
    wire collision=execute && pre_valid && (replay_load ||
        (!preparing && !bundle && pre_insn[63:58]==LD_NEXT &&
        ((op==ST && imm==reload) ||
         (vector_op && !repeat_group && reload>=vector_address &&
          reload-vector_address<count-cursor))));
    wire advance=busy && !flush && !hold_exec && !collision;
    wire fetch_valid=advance && !split && fetch_pc<CODE_DEPTH &&
                     !(pre_valid && pre_insn[63:58]==END_OP);
    wire [31:0] pre_address=pre_insn[63:58]==VECTOR ? 0 : pre_insn[31:0];
    always @(posedge clock) if(fetch_valid)
        pre_wide<=wide[fetch_pc[$clog2(CODE_DEPTH)-1:0]];
    always @(posedge clock) if(upload_high) wide[upload_pc]<=code_addr[31];

    // P grants the first request per bank. Retain the other slots in P.
    // E buffers completed loads/ALU results until the last grant, so all
    // operands see the same register snapshot even with WAR aliases.
    always @* begin
        used_banks=0; grant=0; split=0; bank_we=0;
        malformed=0; replay_load=0;
        for(integer i=0;i<PE_COUNT;i++) begin
            bank_read[i]=pre_address;
            bank_write[i]=address_base;
            store_data[i]=stored;
        end
        for(integer i=0;i<PE_COUNT;i++) begin
            if(pre_valid && preparing && !consumed[i] && front[i][63:58]!=NOP) begin
                if(front[i][63:58]==LD_NEXT && !used_banks[front[i][31:0]%PE_COUNT]) begin
                    if(bundle) begin
                        for(integer j=0;j<PE_COUNT;j++)
                            if(selected[j] && opcode[j]==ST && packet[j][31:0]==front[i][31:0])
                                replay_load=1;
                    end else if((op==ST && imm==front[i][31:0]) ||
                        (vector_op && cursor+PE_COUNT>=count && front[i][31:0]>=vector_address &&
                         front[i][31:0]-vector_address<count-cursor)) replay_load=1;
                end
                if(front[i][63:58]==LD || front[i][63:58]==LD_NEXT || front[i][63:58]==ST) begin
                    if(used_banks[front[i][31:0]%PE_COUNT]) split=1;
                    else begin
                        used_banks[front[i][31:0]%PE_COUNT]=1;
                        bank_read[front[i][31:0]%PE_COUNT]=front[i][31:0];
                        grant[i]=1;
                    end
                end else grant[i]=1;
            end
            if(bundle) begin
                if(opcode[i]>OUT && opcode[i]!=MUL16 && opcode[i]!=LD_NEXT && opcode[i]!=NOP) malformed=1;
                if((opcode[i]==LD || opcode[i]==LD_NEXT || opcode[i]==ST) && packet[i][31:0]>=STATE_DEPTH) malformed=1;
                if(opcode[i]==OUT && packet[i][52]) malformed=1;
                for(integer j=0;j<i;j++) begin
                    if(packet[i][31:0]==packet[j][31:0] &&
                       ((opcode[i]==ST && (opcode[j]==ST || opcode[j]==LD_NEXT)) ||
                        (opcode[j]==ST && opcode[i]==LD_NEXT))) malformed=1;
                    if(opcode[i]!=NOP && opcode[j]!=NOP && opcode[i]!=ST && opcode[j]!=ST &&
                       (opcode[i]==OUT)==(opcode[j]==OUT) && packet[i][52:46]==packet[j][52:46]) malformed=1;
                end
                if(selected[i] && opcode[i]==ST) begin
                    bank_we[packet[i][31:0]%PE_COUNT]=1;
                    bank_write[packet[i][31:0]%PE_COUNT]=packet[i][31:0];
                    store_data[packet[i][31:0]%PE_COUNT]=src_a[i];
                    if(!preparing && pre_insn[63:58]==LD_NEXT && reload==packet[i][31:0]) replay_load=1;
                end
            end
        end
    end

    // Registered write ports forward all committed slots to the next
    // EXEC, including a load that completed in an earlier grant.
    reg [PE_COUNT-1:0] forward_valid;
    reg [6:0] forward_dest[0:PE_COUNT-1];
    reg [31:0] forward_data[0:PE_COUNT-1];
    reg [31:0] fetch_cycles,exec_cycles,issued,retired,stalls,memory_stalls,vector_cycles,flushes;
    // Register sources are consumed in EXEC after the prior write edge.
    // Every producer completes before a dependent instruction enters EXEC.
    wire [31:0] raw_stalls=0;
    genvar g;
    generate for(g=0;g<PE_COUNT;g=g+1) begin: lane
        reg [63:0] code[0:CODE_DEPTH-1];
        always @(posedge clock) begin
            if(fetch_valid) front[g]<=code[fetch_pc[$clog2(CODE_DEPTH)-1:0]];
            if(upload_high && (code_addr[31] ? upload%PE_COUNT==g : g==0))
                code[upload_pc]<={wdata,code_low};
            if(advance && pre_valid) packet[g]<=front[g];
        end
        wire [63:0] u=packet[g];
        assign opcode[g]=u[63:58];
        wire [7:0] rid[0:2];
        assign rid[0]=u[45:38];
        assign rid[1]=u[37:30];
        assign rid[2]=u[29:22];
        wire [31:0] value_in[0:2];
        for(genvar port=0;port<3;port++) begin: read_port
            wire [7:0] id=rid[port];
            reg [31:0] forwarded;
            always @* begin
                forwarded=temps[id[6:0]];
                if(bypass_valid && id==bypass_dest) forwarded=bypass_data;
                for(integer j=0;j<PE_COUNT;j++)
                    if(forward_valid[j] && forward_dest[j]==id[6:0]) forwarded=forward_data[j];
            end
            assign value_in[port]=id[7] ? inputs[id[5:0]] : forwarded;
        end
        assign src_a[g]=value_in[0];
        assign slot_valid[g]=bundle && selected[g];
        assign alu_valid[g]=slot_valid[g] && (opcode[g]<IMM || opcode[g]==MUL16);
        assign mem_valid[g]=slot_valid[g] && (opcode[g]==LD || opcode[g]==LD_NEXT || opcode[g]==ST);
        wire [31:0] wb=opcode[g]==IMM ? u[31:0] : opcode[g]==LD ? old[u[31:0]%PE_COUNT] :
            opcode[g]==LD_NEXT ? next_word[u[31:0]%PE_COUNT] :
            opcode[g]==OUT ? src_a[g] : results[g] & (32'hffffffff>>(31-u[57:53]));
        always @(posedge clock) begin
            forward_valid[g]<=reset_n && execute && bundle && !partial &&
                opcode[g]!=NOP && opcode[g]!=ST && opcode[g]!=OUT;
            forward_dest[g]<=u[52:46];
            forward_data[g]<=writeback[g];
        end
        reg [31:0] buffered;
        assign writeback[g]=selected[g] ? wb : buffered;
        always @(posedge clock) if(execute && partial && slot_valid[g]) buffered<=wb;
        reg [31:0] ram_a[0:ROWS-1],ram_b[0:ROWS-1],seeds[0:ROWS-1];
        wire [31:0] row=(busy ? bank_write[g] : state_addr)/PE_COUNT;
        wire [$clog2(ROWS)-1:0] idx=row;
        wire [$clog2(ROWS)-1:0] read_idx=!busy ? idx : repeat_group
            ? (vector_address+PE_COUNT*stride)/PE_COUNT : bank_read[g]/PE_COUNT;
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
        ple_pe alu(bundle ? opcode[g] : vector_op ? insn[46:41] : pair_op ? half_insn[28:23] : op,
                   bundle ? src_a[g] : vector_op ? old[g] : pair_op ? va : a,
                   bundle ? value_in[1] : vector_op ? feed : pair_op ? vb : b,
                   bundle ? value_in[2] : c,results[g]);
        wire enabled=cursor+g<count;
        wire [31:0] value=inputs[1][0] ? q_seed : results[g];
        assign lane_word[g]=!enabled ? 0 :
            (imm[24] && cursor+g==count-1 ? value & 32'hffff : value);
        wire store_scalar=bundle ? bank_we[g] : op==ST && imm%PE_COUNT==g;
        wire store_vector=vector_op && enabled;
        always @(posedge clock) begin
            if(host_state && state_addr%PE_COUNT==g) begin
                if(addr==52) begin
                    if(bank) ram_b[idx]<=wdata; else ram_a[idx]<=wdata;
                end
                seeds[idx]<=wdata;
            end else if(reset_n && execute && (store_scalar || store_vector)) begin
                if(bank) ram_a[idx]<=store_vector ? lane_word[g] : store_data[g];
                else ram_b[idx]<=store_vector ? lane_word[g] : store_data[g];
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
            36:rdata=outputs[output_addr[5:0]];
            52:rdata=host_word[state_addr%PE_COUNT];
            56:rdata=ticks;
            60:rdata=cycles;
            64:rdata=active;
            68:rdata=conflicts;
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
            132:rdata=1; // packet upload and 64 ports
            default:rdata=0;
        endcase
    end
    always @(posedge clock) begin
        if(!reset_n || (valid && ready && wr && addr==12)) begin
            consumed<=0;partial<=0;conflicts<=0;exec_wide<=0;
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
                28: if(input_addr<64) begin inputs[input_addr[5:0]]<=wdata;input_addr<=input_addr+1;end else error<=2;
                32: output_addr<=wdata;
                40: code_addr<=wdata;
                44: if(upload_pc>=CODE_DEPTH) error<=3;
                    else begin
                        if(!code_addr[0]) code_low<=wdata;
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
            bypass_valid<=execute && !bundle && (op<=LD || op==LD_NEXT || op==MUL16 || op==IN_PORT);
            if(busy) begin
                cycles<=cycles+1;
                if(fetch_valid) begin
                    pre_pc<=fetch_pc;
                    fetch_pc<=fetch_pc+1;
                    fetch_cycles<=fetch_cycles+1;
                end
                if(flush) begin
                    consumed<=0;
                    pre_valid<=0;
                    exec_valid<=0;
                    busy<=0;
                    flushes<=flushes+1;
                    if(fault) error<=6;
                end else if(collision) begin
                    exec_valid<=0;
                    memory_stalls<=memory_stalls+1;
                end else if(advance) begin
                    pre_valid<=fetch_valid || split;
                    consumed<=split ? consumed | grant : 0;
                    if(split) begin
                        conflicts<=conflicts+1;
                        memory_stalls<=memory_stalls+1;
                    end
                    exec_valid<=pre_valid;
                    if(pre_valid) begin
                        exec_wide<=pre_wide; selected<=grant; partial<=split;
                        pc<=pre_pc;
                        if(!split) issued<=issued+1;
                    end
                end
                if(hold_exec || collision || (advance && split)) stalls<=stalls+1;
                if(execute) begin
                    exec_cycles<=exec_cycles+1;
                    if(!hold_exec && !partial) retired<=retired+1;
                    if(vector_op) vector_cycles<=vector_cycles+1;
                    if(bundle) begin
                        active<=active+$countones(alu_valid);
                        accesses<=accesses+$countones(mem_valid);
                        if(!partial) for(integer i=0;i<PE_COUNT;i++) begin
                            if(opcode[i]==OUT) outputs[packet[i][51:46]]<=writeback[i];
                            else if(opcode[i]!=NOP && opcode[i]!=ST)
                                temps[packet[i][52:46]]<=writeback[i];
                        end
                    end else begin
                    bypass_dest<=dest;
                    case(op)
                        IN_PORT: bypass_data<=inputs[imm[5:0]];
                        IMM: bypass_data<=imm;
                        LD: bypass_data<=old[imm%PE_COUNT];
                        LD_NEXT: bypass_data<=next_word[imm%PE_COUNT];
                        default: bypass_data<=scalar_result;
                    endcase
                    case(op)
                        IN_PORT: temps[dest]<=inputs[imm[5:0]];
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
    end
endmodule
