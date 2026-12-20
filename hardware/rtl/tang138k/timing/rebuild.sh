#!/usr/bin/env bash
# Run from the repository root. The archive and the GUI project stay intact.
set -eu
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
    "$gw_sh" build.tcl >build.log 2>&1 || { tail -n 20 build.log; exit 1; }
    test -s "impl/pnr/$name.fs"
    python3 "$root/hardware/sim/python_tool/report_gowin_timing.py" "impl/pnr/${name}_tr_content.html" clk_x1
)

if [ "$#" -eq 0 ]; then
    # The first pass supplies placement only. Its bitstream fails timing.
    prepare_project seed
    seed=$work/seed/$name
    # v0.9.4 only synchronizes the PLE interrupt. Use the same MMIO
    # constraints as the first placement, before adding the setup margin.
    sed -e 's/ u_soc\/timer_irq_sync_0_s0\/D u_soc\/uart_irq_sync_0_s0\/D//' \
        -e '/^set_clock_uncertainty /d' \
        -e 's/-setup -max_paths 600/-setup -max_paths 1200/' \
        "$timing/PSC_ONE_tang138k_sdc.sdc" >"$seed/src/PSC_ONE_tang138k_sdc.sdc"
    printf '%s\n' "open_project $name.gprj" 'set_option -map_option 4' 'run pnr' 'exit' >"$seed/build.tcl"
    run_gowin seed
    placement="$seed/impl/pnr/$name.p"
else
    placement=$(realpath "$1")
fi
prepare_project final
out=$work/final/$name
cp "$placement" "$out/base.p"
cp "$timing/build.tcl" "$out/"
cp "$timing"/PSC_ONE_tang138k_{cst.cst,sdc.sdc} "$out/src/"
for f in soc/soc_tang138k_top/{PSC_ONE_138K_SOC.v,PSC_AE350_PLE.sv} tang138k/top/PSC_ONE_138K_Chip.v tang138k/hdmi/dvi_tx_{top,tmds_phy}.v; do
    cp "hardware/rtl/$f" "$out/src/$f"
done
run_gowin final
python3 "$timing/check_data.py" "$out/impl/pnr/${name}_tr_content.html"
sha256sum "$out/impl/pnr/$name.bin"
