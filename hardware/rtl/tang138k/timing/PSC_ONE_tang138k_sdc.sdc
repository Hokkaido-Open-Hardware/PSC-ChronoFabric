# PSC-ONE
# Tang138K

# ===============================
# System clock (50MHz)
# ===============================
create_clock -name sys_clk -period 20.000 -waveform {0.000 10.000} [get_ports {sys_clk}]

# AE350 PLL CLKOUT0 = 800 MHz / 10. DDR PLL VCO = 80 MHz x 12 = 960 MHz.
# CLKOUT0 is VCO / 12 (80 MHz).
create_clock -name clk80 -period 12.500 -waveform {0 6.250} [get_nets {clock_100MHz}]
# DDR3 fabric CLKDIV divides CLKOUT2 by four (80 MHz).
create_clock -name clk_x1 -period 12.500 -waveform {0 6.250} [get_pins {u_ddr3/gw3_top/u_ddr_phy_top/fclkdiv/CLKOUT}]
# CLKOUT2 is VCO / 3 (320 MHz).
create_clock -name mem320 -period 3.125 -waveform {0 1.5625} [get_nets {memory_clk}]

set_clock_groups -asynchronous -group [get_clocks {clk80}] -group [get_clocks {clk_x1}]
set_clock_groups -asynchronous -group [get_clocks {clk_x1}] -group [get_clocks {mem320}]
set_clock_groups -asynchronous -group [get_clocks {clk80}] -group [get_clocks {mem320}]

# The scanout holds the line address and bank until the synchronized
# completion returns. The AXI side captures them after two request FFs.
# Bound the bundled data to one AXI cycle (capture is at least two cycles
# after launch). There is no phase-related hold edge across these PLLs.
set_max_delay -from [get_regs {u_dvi_tx_top/gen_vram.scanout/request_addr_* u_dvi_tx_top/gen_vram.scanout/request_bank_*}] -to [get_regs {u_dvi_tx_top/gen_vram.scanout/araddr_* u_dvi_tx_top/gen_vram.scanout/bank_*}] 12.500
set_false_path -hold -from [get_regs {u_dvi_tx_top/gen_vram.scanout/request_addr_* u_dvi_tx_top/gen_vram.scanout/request_bank_*}] -to [get_regs {u_dvi_tx_top/gen_vram.scanout/araddr_* u_dvi_tx_top/gen_vram.scanout/bank_*}]
# First-stage line handshake inputs only. Time the interstage paths normally.
set_false_path -to [get_pins {u_dvi_tx_top/gen_vram.scanout/request_sync_0_s0/D u_dvi_tx_top/gen_vram.scanout/completed_sync_0_s0/D}]
# Enable the following with PSC_ENABLE_HDMI_USER_LOGIC and double buffering.
# set_false_path -to [get_pins {u_dvi_tx_top/gen_vram.scanout/page_request_sync_0_s0/D u_dvi_tx_top/gen_vram.scanout/page_ack_sync_0_s0/D}]

# DDR PHY qualifies PLL lock through lock_syn[0:1] before its lock counter.
# Exclude only the reference-clock input to the first synchronizer D pin.
set_false_path -from [get_clocks {sys_clk}] -to [get_pins {u_ddr3/gw3_top/u_ddr_phy_top/ddr_sync/lock_syn_0_s0/D}]

# EXTS (50 MHz) <-> clk_x1 (80 MHz), PSC_AE350_MMIO.
# Hold address, control and data through the round trip. Each destination
# captures only after two toggle synchronizer stages. Bound the payload to
# one destination period and remove only the unrelated hold edge.
set_max_delay -from [get_regs {u_soc/u_ae350_mmio/offset_* u_soc/u_ae350_mmio/write_s* u_soc/u_ae350_mmio/payload_*}] -to [get_regs {u_soc/u_ae350_mmio/addr_* u_soc/u_ae350_mmio/rw_s* u_soc/u_ae350_mmio/wdata_*}] 12.500
set_false_path -hold -from [get_regs {u_soc/u_ae350_mmio/offset_* u_soc/u_ae350_mmio/write_s* u_soc/u_ae350_mmio/payload_*}] -to [get_regs {u_soc/u_ae350_mmio/addr_* u_soc/u_ae350_mmio/rw_s* u_soc/u_ae350_mmio/wdata_*}]
set_max_delay -from [get_regs {u_soc/u_ae350_mmio/result_* u_soc/u_ae350_mmio/fault_s*}] -to [get_regs {u_soc/u_ae350_mmio/hrdata_* u_soc/u_ae350_mmio/state_*}] 20.000
set_false_path -hold -from [get_regs {u_soc/u_ae350_mmio/result_* u_soc/u_ae350_mmio/fault_s*}] -to [get_regs {u_soc/u_ae350_mmio/hrdata_* u_soc/u_ae350_mmio/state_*}]
# Only the first-stage D pins are asynchronous. Time the interstage paths.
set_false_path -to [get_pins {u_soc/u_ae350_mmio/request_sync_0_s0/D u_soc/u_ae350_mmio/reply_sync_0_s0/D u_soc/ple_irq_sync_0_s0/D u_soc/timer_irq_sync_0_s0/D u_soc/uart_irq_sync_0_s0/D}]

set_clock_uncertainty 0.200 -setup -from [get_clocks {clk_x1}] -to [get_clocks {clk_x1}]
report_timing -setup -max_paths 600 -max_common_paths 1
report_timing -hold -max_paths 120 -max_common_paths 1
