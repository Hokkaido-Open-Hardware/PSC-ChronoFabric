# Use the same libraries, parasitic extraction, port budgets and activity as ASIC/sweep.tcl.
source platforms/asap7/liberty_suppressions.tcl
set libs [glob platforms/asap7/lib/NLDM/asap7sc7p5t_*_RVT_TT_nldm_2*.lib*]
if {[llength $libs] != 5} {error "Unexpected ASAP7 TT library set: $libs"}
foreach lib [lsort $libs] {read_liberty $lib}
set root $::env(WORK_HOME)/results/asap7
set target $::env(TARGET)
if {$target ne "tile"} {read_liberty $root/tile/base/fabric.lib}
set dir $root/$target/base
read_db $dir/6_final.odb
source platforms/asap7/setRC.tcl
read_spef $dir/6_final.spef
report_units
set fd [open /work/ASIC/fpga/fabric.sdc]
set constraints [read $fd]
close $fd
proc set_period {period} {
    global constraints
    if {![regsub {set clk_period 1000} $constraints "set clk_period $period" sdc]} {
        error "No base period in fabric.sdc"
    }
    eval $sdc
    set_propagated_clock [all_clocks]
}

foreach period {1000 2000} {
    set_period $period
    set_power_activity -global -activity 0.1 -duty 0.5
    if {$target ne "tile"} {
        if {$period == 1000} {set slack [sta::worst_slack -max]}
        puts "SLACK $period [sta::worst_slack -max] [sta::worst_slack -min]"
        report_checks -path_delay max -digits 4
        report_checks -path_delay min -digits 4
    }
    if {$period == 2000} {report_power -digits 9}
}

# Bracket the constrained top-level limit to 0.1 ps as in ASIC/sweep.tcl.
if {$target ne "tile"} {
    set ticks [expr {int(ceil((1000.0 - $slack) * 10.0))}]
    foreach tick [list $ticks [expr {$ticks-1}]] {
        set period [format %.1f [expr {$tick / 10.0}]]
        set_period $period
        puts "LIMIT $period [sta::worst_slack -max] [sta::worst_slack -min] [sta::endpoint_violation_count max] [sta::endpoint_violation_count min]"
        report_checks -path_group core -path_delay max -digits 5
    }
}
