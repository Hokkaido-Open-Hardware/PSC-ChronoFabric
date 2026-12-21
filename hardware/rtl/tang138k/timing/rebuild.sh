#!/usr/bin/env bash
# Run from the repository root. The archive and the GUI project stay intact.
set -eu
if [ "$#" -gt 1 ]; then
    echo "Usage: $0 [placement.p | --archive-seed]" >&2
    exit 2
fi
root=$(pwd)
name=PSC-ChronoFabric_TANG138K
board=$root/board/$name
timing=$root/hardware/rtl/tang138k/timing
mkdir -p tmp
work=$(mktemp -d "$root/tmp/tang138k-sta.XXXXXXXX")
echo "Gowin build directory $work"
export QT_QPA_PLATFORM=minimal
gw_sh=${GW_SH:-/opt/gowin/IDE/bin/gw_sh}

prepare_project() {
    unzip -q "$board/gar/v0.9.4/$name.gar" -d "$work/$1"
    # The archive clears Device.name. Restore the GUI project's device name.
    sed -i 's/<Device name="" pn="GW5AST-LV138PG484AC1\/I0"/<Device name="GW5AST-138B" pn="GW5AST-LV138PG484AC1\/I0"/' "$work/$1/$name/$name.gprj"
}

run_gowin() (
    cd "$work/$1/$name"
    export TMPDIR=$PWD
    if ! "$gw_sh" build.tcl >build.log 2>&1 || ! test -s "impl/pnr/$name.fs"; then
        tail -n 20 build.log
        exit 1
    fi
    python3 "$root/hardware/sim/python_tool/report_gowin_timing.py" "impl/pnr/${name}_tr_content.html" clk_x1
)

prepare_current() {
    prepare_project "$1"
    local project=$work/$1/$name
    cp "$timing/build.tcl" "$project/"
    cp "$timing"/PSC_ONE_tang138k_{cst.cst,sdc.sdc} "$project/src/"
    # Overlay all project RTL maintained in this repository. Only vendor IP
    # (DDR, PLLs, CLKDIV and the AE350 macro) comes from the board archive.
    while IFS= read -r f; do
        case "$f" in
            ddr3_memory_interface/*|gowin_*/*|pll_init.v|riscv_ae350_soc/*|soc/gowin_clkdiv/*) continue ;;
        esac
        cp "$root/hardware/rtl/$f" "$project/src/$f"
    done < <(sed -n 's/.*path="src\/\([^"]*\.s\?v\)".*/\1/p' "$project/$name.gprj")
    for f in accelerator/ple/src/ple_{pe,sdram}.sv soc/soc_tang138k_top/PSC_AE350_PLE.sv; do
        cmp "$root/hardware/rtl/$f" "$project/src/$f"
    done
}

if [ "${1:-}" = --archive-seed ]; then
    # The first pass supplies placement only. Its bitstream fails timing.
    prepare_project seed
    seed=$work/seed/$name
    # v0.9.4 only synchronizes the PLE interrupt. Use the same MMIO
    # constraints as the first placement, before adding the setup margin.
    sed -e 's/ u_soc\/timer_irq_sync_0_s0\/D u_soc\/uart_irq_sync_0_s0\/D//' \
        -e '/^set_clock_uncertainty /d' \
        -e 's/-setup -max_paths 600/-setup -max_paths 1200/' \
        "$timing/PSC_ONE_tang138k_sdc.sdc" >"$seed/src/PSC_ONE_tang138k_sdc.sdc"
    printf '%s\n' "open_project $name.gprj" 'set_option -map_option 4' 'run syn' 'run pnr' 'exit' >"$seed/build.tcl"
    run_gowin seed
    placement="$seed/impl/pnr/$name.p"
elif [ "$#" -eq 0 ]; then
    # First place the full design, then move the SPI input FF to fix hold.
    # Use the same clocks and uncertainty on both passes.
    prepare_current seed
    seed=$work/seed/$name
    sed -i '/^INS_LOC .*\/spi_in_r_1_s0" /d' "$seed/src/PSC_ONE_tang138k_cst.cst"
    echo "Placement seed only. Do not program this image."
    run_gowin seed
    placement="$seed/impl/pnr/$name.p"
else
    placement=$(realpath "$1")
fi
prepare_current final
out=$work/final/$name
cp "$placement" "$out/base.p"
run_gowin final
python3 "$timing/check_data.py" "$out/impl/pnr/${name}_tr_content.html" \
    --netlist "$out/impl/gwsynthesis/$name.vg"
sha256sum "$out/impl/pnr/$name".{fs,bin}
