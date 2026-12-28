#!/usr/bin/env bash
set -euo pipefail
export WORK_HOME=/work/tmp/asic
export QT_QPA_PLATFORM=offscreen
export TARGET=$1
"$OPENROAD_EXE" -version
"$YOSYS_EXE" -V
if [[ $2 == build ]]; then
    make DESIGN_CONFIG=/work/ASIC/config.mk TARGET="$TARGET" NUM_CORES=8 all
fi
"$OPENROAD_EXE" -no_init -threads 8 -exit /work/ASIC/sweep.tcl >"$WORK_HOME/$TARGET.sta" 2>&1 || {
    tail -40 "$WORK_HOME/$TARGET.sta"
    exit 1
}
