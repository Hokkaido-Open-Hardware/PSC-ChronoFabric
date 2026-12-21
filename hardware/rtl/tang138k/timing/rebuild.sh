#!/usr/bin/env bash
# Run from the repository root. The archive and the GUI project stay intact.
set -eu
if [ "$#" -gt 1 ]; then
    echo "Usage: $0 [placement.p | --archive-seed | --fresh | --split[-headless][-timing]]" >&2
    exit 2
fi
split=0
opt_timing=0
case "${1:-}" in
    --split|--split-headless|--split-timing|--split-headless-timing)
        split=1
        AE350_CORE_MHZ=800 PLE_PES=8 PLE_L1_ROWS=256 PLE_L2_KIB=256
        case "$1" in *-headless*) PSC_DISABLE_HDMI=1 ;; esac
        case "$1" in *-timing) opt_timing=1 ;; esac
        set -- --fresh
        ;;
esac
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
    if [ "$split" = 1 ]; then
        python3 "$root/hardware/sim/python_tool/report_gowin_timing.py" "impl/pnr/${name}_tr_content.html" ple60
    fi
    python3 "$root/hardware/sim/python_tool/report_gowin_timing.py" "impl/pnr/${name}_tr_content.html" clk_x1
)

prepare_current() {
    prepare_project "$1"
    local project=$work/$1/$name
    cp "$timing/build.tcl" "$project/"
    if [ "$opt_timing" = 1 ]; then
        sed -i 's/-opt_goal area/-opt_goal timing/' "$project/build.tcl"
    fi
    case "${PLE_PLACE:-3}" in
        0|1|2|3) sed -i "s/-place_option 3/-place_option ${PLE_PLACE:-3}/" "$project/build.tcl" ;;
        *) return 2 ;;
    esac
    cp "$timing"/PSC_ONE_tang138k_{cst.cst,sdc.sdc} "$project/src/"
    # Only OUT1 feeds CORE_CLK. Keep the 800 MHz VCO, DDR reference,
    # AHB/APB, RTC and the independent DDR PLL unchanged.
    local core=${AE350_CORE_MHZ:-800}
    case "$core" in 80|800) ;; *) echo "AE350_CORE_MHZ must be 80 or 800" >&2; return 2 ;; esac
    local div=$((800 / core))
    local pll=$project/src/gowin_pll_ae350/gowin_pll_ae350
    sed -i -E "s/^Clkout1ExpectedFrequency=[0-9]+/Clkout1ExpectedFrequency=$core/;s/^Clkout1VCODivideFactorStaticValue=[0-9]+/Clkout1VCODivideFactorStaticValue=$div/" "$pll.ipc"
    sed -i -E "s/^-odiv1_sel [0-9]+/-odiv1_sel $div/" "$pll.mod"
    sed -i -E "s/^defparam PLL_inst.ODIV1_SEL = [0-9]+;/defparam PLL_inst.ODIV1_SEL = $div;/" "${pll}_mod.v"
    grep -q "^defparam PLL_inst.ODIV1_SEL = $div;" "${pll}_mod.v"
    # Overlay all project RTL maintained in this repository. Only vendor IP
    # (DDR, PLLs, CLKDIV and the AE350 macro) comes from the board archive.
    while IFS= read -r f; do
        case "$f" in
            ddr3_memory_interface/*|gowin_*/*|pll_init.v|riscv_ae350_soc/*|soc/gowin_clkdiv/*) continue ;;
        esac
        cp "$root/hardware/rtl/$f" "$project/src/$f"
    done < <(sed -n 's/.*path="src\/\([^"]*\.s\?v\)".*/\1/p' "$project/$name.gprj")
    # Select hierarchy only on the isolated build. The default remains the
    # pre-hierarchy 64 KiB cache and stream-only instruction replay.
    local rows=${PLE_L1_ROWS:-0} kib=${PLE_L2_KIB:-64} pes=${PLE_PES:-8}
    case "$rows" in 0|128|256|512) ;; *) return 2 ;; esac
    case "$kib" in 64|128|256) ;; *) return 2 ;; esac
    case "$pes" in 1|2|4|8) ;; *) return 2 ;; esac
    local top=$project/src/tang138k/top/PSC_ONE_138K_Chip.v
    # Omit only the pins and scanout paths that disappear in a headless build.
    case "${PSC_DISABLE_HDMI:-0}" in
        0) ;;
        1)
            sed -i '/^`timescale /a`define PSC_DISABLE_HDMI' "$top"
            sed -i '/^# ==== HDMI /d; /"tmds_/d' "$project/src/PSC_ONE_tang138k_cst.cst"
            sed -i '/^# The scanout /,/^$/d' "$project/src/PSC_ONE_tang138k_sdc.sdc"
            echo "HDMI scanout disabled"
            ;;
        *) echo "PSC_DISABLE_HDMI must be 0 or 1" >&2; return 2 ;;
    esac
    sed -i -E "s/(parameter integer PLE_L1_ROWS + = )0,/\1$rows,/;s/(parameter integer PLE_CACHE_KIB + = )64,/\1$kib,/;s/(parameter integer PLE_PE_COUNT + = )8$/\1$pes/" "$top"
    for pair in L1_ROWS:$rows CACHE_KIB:$kib PE_COUNT:$pes; do
        grep -Eq "parameter integer PLE_${pair%:*} += ${pair#*:}(,|$)" "$top"
    done
    if [ "$split" = 1 ]; then
        python3 "$timing/prepare_split.py" "$project/src" \
            "${DDR400_IP_DIR:-$root/../Gowin/PSC-ONE_TANG138K/src/ddr3_memory_interface}"
        echo "PLE 60 MHz, DDR3 400 MHz, user clock 100 MHz"
    fi
    echo "PLE build $pes PE, L1 $rows rows, L2 $kib KiB"
    echo "AE350 CORE_CLK $core MHz"
    for f in accelerator/ple/src/ple_{pe,sdram}.sv soc/soc_tang138k_top/PSC_AE350_PLE.sv; do
        cmp "$root/hardware/rtl/$f" "$project/src/$f"
    done
}

if [ "${1:-}" = --fresh ]; then
    # Place the current RTL with the final pin constraints from the outset.
    placement=
elif [ "${1:-}" = --archive-seed ]; then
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
if [ -n "$placement" ]; then
    cp "$placement" "$out/base.p"
fi
run_gowin final
# Only the 8 PE configuration instantiates the eight synchronous TEMP banks.
check=()
if [ "$split" = 1 ]; then check+=(--split); fi
if [ "${PLE_PES:-8}" = 8 ]; then check+=(--netlist "$out/impl/gwsynthesis/$name.vg"); fi
python3 "$timing/check_data.py" "$out/impl/pnr/${name}_tr_content.html" "${check[@]}"
sha256sum "$out/impl/pnr/$name".{fs,bin}
