#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../../tmp/fab"
export FAB_PDK=asap7 FAB_PDK_ROOT=$PWD/../../ASIC/OpenROAD-flow-scripts/flow/platforms
export HOME=$PWD/home UV_CACHE_DIR=$PWD/cache PYTHONDONTWRITEBYTECODE=1 PYTHONPATH=$PWD/../../ASIC/fpga
runfab() { bootstrap/bin/uv run --project src --no-sync FABulous "$@"; }
case "$1" in 4|8|16) n=$1 ;; *) exit 2 ;; esac
runfab create-project n$n
python3 ../../ASIC/fpga/grid.py n$n "$n"
runfab -p n$n run --plugin no_bram 'load_fabric; gen_fabric; gen_top_wrapper' >n$n.log 2>&1
test -s n$n/Fabric/eFPGA_top.v
if [[ $n == 4 ]]; then
    python3 ../../ASIC/fpga/check_config.py
else
    for file in n4/Tile/LUT4AB/*.v; do cmp "$file" "n$n/${file#n4/}"; done
fi
