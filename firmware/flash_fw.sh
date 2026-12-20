#!/usr/bin/env bash
# Preview by default. Check the external flash layout before using --program.
set -euo pipefail
root=$(cd -- "$(dirname -- "$0")" && pwd)
fw=${FW:-"$root/build/ae350_fw.bin"}
cli=${GOWIN_PATH:-/opt/gowin}/Programmer/bin/programmer_cli
device=${DEVICE:-GW5AST-138B}
offset=0x600000
[[ -s "$fw" ]] || { echo "Build the firmware first: make -C $root" >&2; exit 1; }

size=$(stat -c %s "$fw")
(( size <= 0x200000 )) ||
    { echo "Firmware exceeds the 2 MiB XIP region" >&2; exit 1; }
cmd=("$cli" --device "$device" --run 55 --mcuFile "$fw" --spiaddr "$offset")
case "${1:-}" in
    "") printf '%q ' "${cmd[@]}"; printf '\n' ;;
    --program) exec "${cmd[@]}" ;;
    *) echo "Usage: $0 [--program]" >&2; exit 2 ;;
esac
