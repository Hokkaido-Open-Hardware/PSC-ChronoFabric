open_project PSC-ChronoFabric_TANG138K.gprj
set_option -opt_goal area
set_option -max_fanout 20
set_option -replicate_resources 1
set_option -route_option 0
set_option -place_option 3
set_option -map_option 4
set_option -enable_dsrm 1
set_option -convert_sdp32_36_to_sdp16_18 0
set_option -route_maxfan 80
if {[file exists base.p]} {
    set_option -inc_place [file normalize base.p]
}
run syn
run pnr
exit
