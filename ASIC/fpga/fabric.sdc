set clk_period 1000
set clk [get_ports -quiet CLK]
set tile [expr {![llength $clk]}]
if {$tile} {set clk [get_ports UserCLK]}
create_clock -name core -period $clk_period $clk
set_input_delay -clock core 50 [all_inputs -no_clocks]
set_input_transition 20 [all_inputs -no_clocks]
set_output_delay -clock core -max 50 [all_outputs]
set_output_delay -clock core -min 0 [all_outputs]
set_load 4 [all_outputs]
# Unconfigured user interconnect contains cycles. Optimize configuration logic only.
if {$tile} {
    set_false_path -to [all_registers -data_pins]
    set_false_path -to [all_outputs]
}
