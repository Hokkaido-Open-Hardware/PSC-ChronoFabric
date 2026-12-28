include /work/ASIC/config.mk
F := /work/ASIC/fpga
P := /work/tmp/fab/n$(N)
export SDC_FILE = $(F)/fabric.sdc
ifeq ($(TARGET),tile)
export DESIGN_NAME = LUT4AB
export VERILOG_FILES = $(P)/Fabric/models_pack.v $(sort $(wildcard $(P)/Tile/LUT4AB/*.v))
export MAX_ROUTING_LAYER = M5
export PDN_TCL = $(PLATFORM_DIR)/openRoad/pdn/BLOCK_grid_strategy.tcl
export FOOTPRINT_TCL = $(F)/pins.tcl
else
export DESIGN_NAME = eFPGA_top
export SYNTH_HDL_FRONTEND =
T := $(WORK_HOME)/results/asap7/tile/base
export ADDITIONAL_LEFS = $(T)/LUT4AB.lef
export ADDITIONAL_LIBS = $(T)/fabric.lib
export SYNTH_MACRO_LIBS = $(ADDITIONAL_LIBS)
export ADDITIONAL_GDS = $(T)/6_final.gds
EDGES := W_IO RAM_IO N_term_single S_term_single N_term_RAM_IO S_term_RAM_IO
export VERILOG_FILES = $(filter-out $(P)/Fabric/BlockRAM_1KB.v $(P)/Tile/RAM_IO/Config_access.v,$(sort $(wildcard $(P)/Fabric/*.v) $(foreach edge,$(EDGES),$(wildcard $(P)/Tile/$(edge)/*.v))))
export CORE_UTILIZATION =
extent = $(if $(1),$(shell awk 'BEGIN{print 40.32*$(N)+$(1)}'))
export DIE_AREA = 0 0 $(call extent,48) $(call extent,28)
export CORE_AREA = 2 2 $(call extent,46) $(call extent,26)
export MACRO_PLACEMENT_TCL = $(F)/array.tcl
export PDN_TCL = $(PLATFORM_DIR)/openRoad/pdn/BLOCKS_grid_strategy.tcl
endif
