#!/usr/bin/env bash
set -euo pipefail
export WORK_HOME=/work/tmp/fab QT_QPA_PLATFORM=offscreen
"$OPENROAD_EXE" -version
"$YOSYS_EXE" -V
export TARGET=$1
if [[ ${3:-} != sta ]]; then
    goals=(all)
    if [[ $TARGET == tile ]]; then goals+=(generate_abstract); fi
    make DESIGN_CONFIG=/work/ASIC/fpga/config.mk TARGET="$1" N="$2" NUM_CORES=8 "${goals[@]}"
fi
"$OPENROAD_EXE" -no_init -threads 8 -exit /work/ASIC/fpga/measure.tcl >"$WORK_HOME/$TARGET.sta" 2>&1 || {
    tail -12 "$WORK_HOME/$TARGET.sta" | cut -c1-200
    exit 1
}
