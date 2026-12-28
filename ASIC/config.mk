export PLATFORM = asap7
export CORNER = TC
export ASAP7_USE_VT = RVT
export LIB_MODEL = NLDM
export DESIGN_NICKNAME = $(TARGET)
export SDC_FILE = /work/ASIC/constraint.sdc
export SYNTH_MEMORY_MAX_BITS = 1024
export CORE_UTILIZATION = 40
export CORE_MARGIN = 2
export PLACE_DENSITY = 0.54
export ABC_CLOCK_IN_PS = 1000
export SYNTH_HDL_FRONTEND = slang
RTL := /work/hardware/rtl

ifeq ($(TARGET),cpu)
export DESIGN_NAME = PSC_RV32_core
export VERILOG_TOP_PARAMS = ENABLE_PULP 0
cpu_src := $(RTL)/soc/cpu_v1/src
export VERILOG_FILES = $(cpu_src)/PSC_Types.sv $(filter-out $(cpu_src)/PSC_Types.sv,$(sort $(wildcard $(cpu_src)/*.sv)))
endif

ifneq ($(filter ple1 ple2 ple4 ple8,$(TARGET)),)
export DESIGN_NAME = ple_group
export VERILOG_TOP_PARAMS = LANES $(patsubst ple%,%,$(TARGET))
export VERILOG_FILES = $(RTL)/accelerator/ple/src/ple_pe.sv $(RTL)/accelerator/ple/src/ple_sdram.sv /work/ASIC/ple_group.sv
endif
