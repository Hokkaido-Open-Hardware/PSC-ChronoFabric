SHELL := /bin/bash
# The system Yosys 0.52 has incompatible GW5A BSRAM definitions.
YOSYS_BUILD := ../../tmp/yosys-tang138k
YOSYS ?= $(or $(firstword $(wildcard $(YOSYS_BUILD)/yosys ./yosys/build/yosys)),yosys)
# Prefer LUT4 mapping for this design. Set YOSYS_FLAGS= to compare wide LUTs.
YOSYS_FLAGS ?= -nowidelut
JOBS ?= 8
SV2V ?= sv2v
NEXTPNR ?= nextpnr-himbaechel
NEXTPNR_FLAGS ?= --router router1
PYTHON ?= python3
FREQ ?= 80
RTL_DIR ?= ../rtl

# Optional overrides for both Yosys tops. Without overrides the RTL defaults
# are preserved. Use the same units and option names as timing/rebuild.sh.
PLE_PARAMS := $(strip $(if $(PLE_PES),-set PLE_PE_COUNT $(PLE_PES)) \
                     $(if $(PLE_L1_ROWS),-set PLE_L1_ROWS $(PLE_L1_ROWS)) \
                     $(if $(PLE_L2_KIB),-set PLE_CACHE_KIB $(PLE_L2_KIB)))

TIMING_DIR ?= ../rtl/tang138k/timing
# nextpnr's installed database is for 138C. The board is 138B.
DEVICE ?= GW5AST-LV138PG484AC1/I0
FAMILY ?= GW5AST-138C
PLE_FILES := $(addprefix $(RTL_DIR)/, \
	accelerator/ple/src/ple_pe.sv \
	accelerator/ple/src/ple_sdram.sv \
	soc/soc_tang138k_top/PSC_AE350_PLE.sv \
	soc/soc_tang138k_top/PSC_AE350_PLE_cache.sv)

.PHONY: all build-yosys check-tools check-files synth report pack place pnr timing clean
all: synth

build-yosys:
	cmake -S yosys -B $(YOSYS_BUILD) -DCMAKE_BUILD_TYPE=Release \
		-DYOSYS_ENABLE_UNIT_TESTS=OFF -DYOSYS_WITHOUT_SLANG=ON \
		-DCMAKE_CXX_FLAGS_RELEASE="-O2 -DNDEBUG" -DYOSYS_ABC_EXECUTABLE=""
	cmake --build $(YOSYS_BUILD) --parallel $(JOBS)

check-tools:
	@case "$(PLE_PES)" in ''|1|2|4|8) ;; *) echo "Invalid PLE_PES"; exit 2;; esac
	@case "$(PLE_L1_ROWS)" in ''|0|128|256|512) ;; *) echo "Invalid PLE_L1_ROWS"; exit 2;; esac
	@case "$(PLE_L2_KIB)" in ''|64|128|256) ;; *) echo "Invalid PLE_L2_KIB"; exit 2;; esac
	@command -v $(SV2V) && command -v $(YOSYS) && command -v $(PYTHON)
	@$(YOSYS) -V
	@$(YOSYS) -Q -T -p 'read_verilog -lib +/gowin/cells_xtra_gw5a.v' >/dev/null || \
		{ echo "Use the build-yosys target, or set YOSYS to a compatible executable."; exit 1; }

# Always rebuild so changing RTL_DIR or YOSYS cannot reuse an old netlist.
# Arguments: design name, top, source files, additional library, mapping options.
define synthesize
	@mkdir -p $(BUILD_DIR)
	$(SV2V) -DYOSYS -DSYNTHESIS $(3) > $(BUILD_DIR)/$(1)_converted.v
	$(YOSYS) -ql $(BUILD_DIR)/yosys_$(1).log -p " \
		$(4) \
		read_verilog -sv $(BUILD_DIR)/$(1)_converted.v; \
		$(if $(PLE_PARAMS),chparam $(PLE_PARAMS) $(2);) \
		synth_gowin -top $(2) -family gw5a $(5) $(YOSYS_FLAGS) -json $(BUILD_DIR)/$(1).json; \
		check -assert; stat"
	@if grep -E '^ABC: (\*\* cmd error|.*unknown option|Networks are NOT EQUIVALENT)' $(BUILD_DIR)/yosys_$(1).log; then \
		echo "ABC failed. Rebuild Yosys and its matching ABC with build-yosys."; exit 1; \
	fi
endef

define depth_report
	@set -o pipefail; $(PYTHON) python_tool/report_tang138k.py \
		$(BUILD_DIR)/$(1).json $(2) $(3) | tee $(BUILD_DIR)/depth_$(1).txt
endef


report:
	$(call depth_report,$(DESIGN),$(TOP),$(CLOCK))

pack: NEXTPNR_STAGE = --pack-only
place: NEXTPNR_STAGE = --no-route
pnr: NEXTPNR_STAGE = --report $(BUILD_DIR)/timing_$(DESIGN).json --write $(BUILD_DIR)/$(DESIGN)_pnr.json
pack place pnr: $(PNR_INPUT)
	@echo "$(SCOPE) | $(FAMILY) | $(FREQ) MHz | timing estimate only"
	@set -o pipefail; $(NEXTPNR) --device $(DEVICE) --vopt family=$(FAMILY) \
		--json $(BUILD_DIR)/$(NETLIST).json --freq $(FREQ) $(CONSTRAINTS) \
		$(NEXTPNR_FLAGS) $(NEXTPNR_STAGE) 2>&1 | tee $(BUILD_DIR)/nextpnr_$(DESIGN)_$@.log

timing: pnr

clean:
	@test -n "$(BUILD_DIR)" && test "$(abspath $(BUILD_DIR))" != /
	$(RM) $(addprefix $(BUILD_DIR)/,$(DESIGN)_converted.v $(DESIGN).json yosys_$(DESIGN).log \
		depth_$(DESIGN).txt timing_$(DESIGN).json $(DESIGN)_pnr.json \
		$(addprefix nextpnr_$(DESIGN)_,pack.log place.log pnr.log) $(EXTRA_OUTPUTS))
