# Rank paths at the original 1 GHz constraint, one worst path per capture pin.
source platforms/asap7/liberty_suppressions.tcl
set libs [glob platforms/asap7/lib/NLDM/asap7sc7p5t_*_RVT_TT_nldm_2*.lib*]
if {[llength $libs] != 5} {error "Unexpected ASAP7 TT library set: $libs"}
foreach lib [lsort $libs] {read_liberty $lib}
set dir /work/tmp/asic/results/asap7/cpu/base
read_db $dir/6_final.odb
source platforms/asap7/setRC.tcl
read_spef $dir/6_final.spef
source /work/ASIC/constraint.sdc
set_propagated_clock [all_clocks]
report_units
report_worst_slack -max -digits 5
report_checks -path_group core -path_delay max -sort_by_slack \
    -group_path_count 10 -endpoint_path_count 1 -format full_clock_expanded \
    -digits 5 > /work/tmp/asic/cpu_top10.rpt
