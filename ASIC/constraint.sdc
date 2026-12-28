set clk_period 1000
create_clock -name core -period $clk_period [get_ports clock]
set_input_delay -clock core 50 [all_inputs -no_clocks]
set_input_transition 20 [all_inputs -no_clocks]
set_output_delay -clock core -max 50 [all_outputs]
set_output_delay -clock core -min 0 [all_outputs]
set_load 4 [all_outputs]
