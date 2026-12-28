#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p tmp/asic
test_dir=$(mktemp -d tmp/asic/test.XXXXXXXX)
trap 'rm -f "$test_dir"/{sim,run.log}; rmdir "$test_dir"' EXIT
cpu=hardware/rtl/soc/cpu_v1/src
ple=hardware/rtl/accelerator/ple
cache=hardware/rtl/soc/cache/src
sources=("$cpu"/PSC_Types.sv)
for file in "$cpu"/*.sv; do
    if [[ $file != "$cpu/PSC_Types.sv" ]]; then sources+=("$file"); fi
done
verilator --lint-only --top-module PSC_RV32_core -GENABLE_PULP=0 -Wno-fatal "${sources[@]}"
for lanes in 1 2 4 8; do
    for ways in 0 1; do
        iverilog -g2012 -s ple_check -Pple_check.LANES="$lanes" -Pple_check.WAYS="$ways" \
            -o "$test_dir/sim" ASIC/ple_check.sv ASIC/ple_group.sv "$ple"/tb/sdram_test.sv \
            "$ple"/src/{ple_pe,ple_sdram}.sv "$cache"/cache_dma_controller_io.sv \
            "$cache"/dm_cache_{tag,data}.v
        vvp "$test_dir/sim" | tee "$test_dir/run.log"
        grep -q "^PASS SDRAM PE=$lanes ways=$((ways+1)) " "$test_dir/run.log"
    done
done
