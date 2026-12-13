// Independent decode and integer-EX checks. Issue one R-type per CPU clock.
module instruction_tb;
    import PSC_Types::*;
    bit clk, rst_n;
    always #5 clk = !clk;
    logic [31:0] a,b,ir,y;
    dec_ctrl_t ctrl;
    logic done, busy, decoded;
    Decoder decoder(.clock(clk),.reset_n(rst_n),.decode_enb(1'b1),.opcode(ir),
        .in_pc(32'd0),.current_priv(2'd3),.tvm(1'b0),.decode_done(decoded),.decoder_ctrl(ctrl));
    Execute ex(.clock(clk),.reset_n(rst_n),.execute_enb(1'b1),.reg_data_addr1(a),
        .reg_data_addr2(b),.decoder_ctrl(ctrl),.alu_data(y),.r_data1(),.r_data2(),
        .out_pc(),.busy,.done);
    function automatic bit [15:0] rot(input bit [15:0] x);
        return (x << 1) | (x >> 15);
    endfunction
    task automatic check(input int op, input bit [31:0] x,z);
        logic [31:0] expected;
        logic [15:0] low,high_lane;
        @(negedge clk);
        a=x;
        b=z;
        ir = {7'd0,(op==0 ? 5'd0 : 5'd3),5'd7,op[2:0],5'd19,7'h0b};
        case(op)
            0: expected = {rot(x[31:16]),rot(x[15:0])};
            1,2: begin
                low = op==1 ? x[15:0]+z[15:0] : rot(x[15:0])+z[31:16];
                high_lane = op==1 ? x[31:16]+z[31:16] : rot(x[31:16])+x[15:0];
                expected = {high_lane,low};
            end
            3: expected = (x >> (z & 15)) & 1;
            4: begin
                ir = {7'h24,5'd3,5'd7,3'd5,5'd19,7'h33};
                expected = (x >> (z & 31)) & 1;
            end
        endcase
        #1;
        if (y!==expected || !done || busy || !decoded || ctrl.raise_illegal_instruction
            || !ctrl.rf_wen || !ctrl.use_rs1 || !ctrl.use_rs2 || ctrl.op2sel ||
            ctrl.w_addr!=19 || ctrl.r_addr1!=7 || ctrl.r_addr2!=(op==0?0:3))
            $fatal(1,"op=%d a=%x b=%x result=%x expected=%x",op,x,z,y,expected);
    endtask
    logic [31:0] seeds[0:7];
    initial begin
        seeds='{0,1,32'hffffffff,32'h80008000,32'h7fff7fff,32'hffff,32'hffff0000,31};
        repeat (2) @(negedge clk);
        rst_n=1;
        for (int op=0;op<5;op++) begin
            foreach(seeds[i]) foreach(seeds[j]) check(op,seeds[i],seeds[j]);
            repeat (256) check(op,$urandom,$urandom);
        end
        foreach(seeds[i]) begin
            @(negedge clk);
            ir={7'd1,5'd1,5'd2,i[2:0],5'd3,7'h0b};
            #1;
            if (!ctrl.raise_illegal_instruction || ctrl.rf_wen) $fatal;
        end
        ir=32'h0010000b; #1;
        if (!ctrl.raise_illegal_instruction || ctrl.rf_wen) $fatal;
        $display("PASS 1600 arithmetic/bit vectors, 9 reserved encodings");
        $finish;
    end
endmodule
