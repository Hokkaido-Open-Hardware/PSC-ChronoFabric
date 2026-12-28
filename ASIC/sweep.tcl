# Use the same routed database, extracted capacitances and propagated clock
# at every frequency. The SDC contains fixed (ps) external timing budgets.
source platforms/asap7/liberty_suppressions.tcl
set libs [glob platforms/asap7/lib/NLDM/asap7sc7p5t_*_RVT_TT_nldm_2*.lib*]
if {[llength $libs] != 5} {error "Unexpected ASAP7 TT library set: $libs"}
foreach lib [lsort $libs] {read_liberty $lib}
set dir $::env(WORK_HOME)/results/asap7/$::env(TARGET)/base
read_db $dir/6_final.odb
source platforms/asap7/setRC.tcl
read_spef $dir/6_final.spef
report_units
set fd [open /work/ASIC/constraint.sdc]
set constraints [read $fd]
close $fd

proc measure {period kind} {
    global constraints dir
    if {![regsub {set clk_period 1000} $constraints "set clk_period $period" sdc]} {
        error "No base period in constraint.sdc"
    }
    eval $sdc
    set_propagated_clock [all_clocks]
    set_power_activity -global -activity 0.1 -duty 0.5
    set setup [sta::worst_slack -max]
    set hold [sta::worst_slack -min]
    puts "POINT $kind $period $setup $hold [sta::total_negative_slack -max] [sta::total_negative_slack -min] [sta::endpoint_violation_count max] [sta::endpoint_violation_count min]"
    report_clock_min_period -include_port_paths
    report_power -digits 9
    if {$period == 1000} {
        check_setup -verbose
        report_checks -path_delay max -format full_clock_expanded -digits 4
        report_checks -path_delay min -format full_clock_expanded -digits 4
    }
    return $setup
}
set slack [measure 1000 grid]
foreach period {2000 666.667 500 400 333.333} { measure $period grid }
# Test both sides of the single-cycle limit on a 0.1 ps grid.
set ticks [expr {int(ceil((1000.0 - $slack)*10))}]
measure [format %.1f [expr {$ticks / 10.0}]] limit
measure [format %.1f [expr {($ticks - 1) / 10.0}]] limit
