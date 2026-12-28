#!/usr/bin/env bash
# Run from the repository root so docker_shell can mount both hardware and ASIC.
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p tmp/asic ASIC/results
launcher=ASIC/OpenROAD-flow-scripts/flow/util/docker_shell
mode=build
case ${1:-} in
    --sta) mode=sta; shift ;;
    --collect) mode=collect; shift ;;
esac
if [[ $mode == collect && $# != 0 ]]; then echo '--collect takes no targets' >&2; exit 2; fi
publish=false
if (( $# == 0 )); then
    publish=true
    if [[ $mode != collect ]]; then set -- cpu ple1 ple2 ple4 ple8; fi
fi
for target in "$@"; do
    case $target in
        cpu|ple1|ple2|ple4|ple8) ;;
        *) echo "usage: $0 [--sta] [cpu ple1 ple2 ple4 ple8] | --collect" >&2; exit 2 ;;
    esac
    log="tmp/asic/$target.$mode.log"
    echo "$target $mode -> $log"
    "$launcher" -- bash /work/ASIC/flow.sh "$target" "$mode" >"$log" 2>&1 || {
        tail -50 "$log"
        exit 1
    }
done
if $publish; then
    "$launcher" -- python3 -B /work/ASIC/collect.py >tmp/asic/collect.log 2>&1 || {
        tail -30 tmp/asic/collect.log
        exit 1
    }
    tail -6 tmp/asic/collect.log
    echo "Results in ASIC/results"
fi
