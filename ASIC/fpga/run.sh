#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
fpga=ASIC/fpga
launcher=ASIC/OpenROAD-flow-scripts/flow/util/docker_shell
if (( $# == 0 )); then
    for n in 4 8 16; do
        if [[ ! -s tmp/fab/n$n/Fabric/eFPGA_top.v ]]; then
            bash "$fpga/generate.sh" "$n"
        elif [[ $n == 4 ]]; then
            python3 "$fpga/check_config.py"
        fi
        if [[ $n == 4 ]]; then bash "$fpga/run.sh" tile; fi
        bash "$fpga/run.sh" "n$n"
        if [[ $n == 4 ]]; then bash "$fpga/run.sh" test; fi
    done
    exec bash "$fpga/run.sh" collect
fi
case "$1" in
    test)
        "$launcher" -- yosys -q /work/ASIC/fpga/cells.ys >tmp/fab/cells.log 2>&1
        python3 "$fpga/check_config.py" --gates
        exit ;;
    collect)
        python3 "$fpga/collect.py"
        exit ;;
    tile) n=4 ;;
    n4|n8|n16) n=${1#n} ;;
    *) exit 2 ;;
esac
target=$1
mode=${2:-build}
case "$mode" in
    build|sta)
        log=tmp/fab/$target.$mode.log
        "$launcher" -- bash /work/ASIC/fpga/flow.sh "$target" "$n" "$mode" >"$log" 2>&1 || {
            tail -20 "$log" | cut -c1-200
            exit 1
        }
        if [[ $target == tile && $mode == build ]]; then
            python3 "$fpga/abstract.py"
            exit
        fi ;;
    layout) ;;
    *) exit 2 ;;
esac
if [[ $mode != sta ]]; then
    "$launcher" -- python3 -B /work/ASIC/fpga/layout.py "$n" >"tmp/fab/view$n.log" 2>&1
    tail -2 "tmp/fab/view$n.log"
    python3 "$fpga/collect.py" "$n"
fi
