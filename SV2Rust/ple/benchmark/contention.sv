// A one-cycle CPU request arrives while the PLE owns the state RAM.
module contention #(parameter PE_COUNT=4);
    bit clock, reset_n, valid, wr;
    reg [7:0] addr;
    reg [31:0] wdata;
    wire [31:0] rdata;
    wire ready, response_write;
    ple_bus #(.PE_COUNT(PE_COUNT)) bus(.*);
    always #1 clock=!clock;

    task automatic put(input [7:0] offset,input [31:0] data);
        @(negedge clock); addr=offset; wdata=data; wr=1; valid=1;
        @(posedge clock); if (!ready) $fatal;
        @(negedge clock); valid=0;
    endtask
    task automatic check(input [7:0] offset,input [31:0] expected);
        @(negedge clock); addr=offset; wr=0; valid=1;
        @(posedge clock);
        for (int clocks=0; !ready; clocks++) begin
            if (clocks==64) $fatal(1,"read at %0d did not complete",offset);
            @(posedge clock);
        end
        if (response_write || rdata!==expected)
            $fatal(1,"read at %0d got %h expected %h",offset,rdata,expected);
        @(negedge clock); valid=0;
    endtask
    task automatic emit(input [63:0] instruction);
        put(44,instruction[31:0]); put(44,instruction[63:32]);
    endtask
    task automatic program_vector(input integer stride);
        put(40,0);
        // VECTOR NOT, then publish the new state bank.
        emit((64'd39<<58)|(64'd4<<41)|(stride<<16)|16);
        emit((64'd38<<58)|1);
    endtask

    integer wait_clocks;
    initial begin
        repeat(3) @(negedge clock);reset_n=1;
        put(12,1); put(24,0); put(28,0); put(28,0);
        put(48,0);
        for(int j=0;j<32;j++) put(52,j+1);
        program_vector(1);
        put(48,0);put(20,0);
        @(negedge clock); addr=52; valid=1; wr=0;
        @(posedge clock); if(ready) $fatal(1,"expected state port contention");
        @(negedge clock); valid=0;
        wait_clocks=1;
        @(posedge clock);
        while(!ready) begin
            wait_clocks++;
            if(wait_clocks>64) $fatal(1,"state read timed out");
            @(posedge clock);
        end
        if(response_write || rdata!==~32'd1 || bus.core.ticks!=1) $fatal;
        program_vector(2);put(20,0);
        repeat(32) @(posedge clock);
        if(PE_COUNT>1) begin
            if(bus.core.error!=6 || bus.core.ticks!=1) $fatal(1,"illegal bank stride accepted");
        end else if(bus.core.error!=0 || bus.core.ticks!=2) $fatal;
        put(12,1);
        put(48,0); put(52,32'h1122_3344);
        put(48,511); put(52,32'h5566_7788);
        check(52,0); // The last write advanced the cursor to 512.
        check(72,4);
        put(12,1);
        put(48,32'hffff_ffff);
        check(52,0);
        check(72,4);
        put(48,511); check(52,32'h5566_7788);
        put(48,0); check(52,32'h1122_3344);
        $display("PASS PE=%0d pending state read wait=%0d and state bounds",PE_COUNT,wait_clocks);
        $finish;
    end
endmodule
