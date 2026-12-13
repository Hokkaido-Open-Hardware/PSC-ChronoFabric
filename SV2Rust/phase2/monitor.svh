// Optional passive profiling and ISA test completion for the shared CPU bench.
int unsigned tohost, fault_address, window_number;
bit isa_test, check_alignment, profile_active, profile_requested;
initial begin
    isa_test = $value$plusargs("TOHOST=%h", tohost);
    check_alignment = $value$plusargs("ALIGN=%h", fault_address);
    profile_requested = $test$plusargs("PROFILE");
end
wire unexpected_data_fault = dut.d_pf_event && !check_alignment;

task automatic observe_write;
    if (isa_test && wa == tohost) begin
        if (wd != 1) $fatal(1, "ISA failure %x", wd);
        $display("ISA PASS");
        $finish;
    end
endtask

task automatic observe_cycle;
    if (check_alignment && dut.d_pf_event) begin
        if (dut.trap_stval != fault_address || dut.trap_scause != 4)
            $fatal(1, "unexpected alignment trap payload");
        $display("EXPECTED LOAD ALIGNMENT TRAP");
        $finish;
    end
    if (profile_requested) begin
        if (dut.u_inst_engine.u_inst_unit.commit.valid) begin
            if (dut.u_inst_engine.u_inst_unit.commit.pc == begin_pc) begin
                window_number++;
                profile_active = (window_number == 2);
            end
            if (dut.u_inst_engine.u_inst_unit.commit.pc == end_pc)
                profile_active = 0;
        end
        if (profile_active)
            $display("P %0d %x %b %b %b %b", cycle,
                dut.u_inst_engine.u_inst_unit.commit.pc,
                dut.u_inst_engine.u_inst_unit.commit.valid,
                dut.u_inst_engine.u_inst_unit.id_issue.valid && !dut.u_inst_engine.u_inst_unit.issue_fire,
                dut.u_inst_engine.u_inst_unit.id_issue.valid && dut.u_inst_engine.u_inst_unit.raw_hazard,
                dut.u_inst_engine.u_inst_unit.ex_mem.valid && !dut.u_inst_engine.u_inst_unit.memory_complete);
    end
endtask
