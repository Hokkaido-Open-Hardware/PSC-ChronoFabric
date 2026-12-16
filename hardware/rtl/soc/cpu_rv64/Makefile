# Convenience entry point; all outputs stay in the RV64-specific build directory.
.DEFAULT_GOAL := simulate_RV64_CORE
RV64_DESIGN_DIR := $(dir $(abspath $(lastword $(MAKEFILE_LIST))))
RV64_SIM_DIR := $(abspath $(RV64_DESIGN_DIR)/../../../sim)
.PHONY: simulate_RV64_CORE lint_RV64_CORE lint_RV64_ALL
simulate_RV64_CORE lint_RV64_CORE lint_RV64_ALL:
	+$(MAKE) -C "$(RV64_SIM_DIR)" -f makefiles/Makefile.cpu.rv64.core $@
