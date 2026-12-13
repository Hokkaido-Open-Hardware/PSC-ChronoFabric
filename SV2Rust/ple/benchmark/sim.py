import os
from pathlib import Path
import subprocess as sp
import sys

ROOT = Path(__file__).resolve().parents[3]
SV = ROOT/'SV2Rust'
sys.path[:0] = [str(SV/'phase2'), str(SV)]
from retirement import rtl_sources, BENCH

def simulator(work, pes, profile=False, code_depth=512, rtl_dir=None, vliw=False):
    work.mkdir(parents=True, exist_ok=True)
    rtl = sorted((rtl_dir or ROOT/'hardware/rtl/accelerator/ple/src').glob('*.sv'))
    with (work/'compile.log').open('w') as log:
        sp.run(['verilator','--binary','--timing','-Wno-fatal','-j','4',
                '--Mdir',work/'obj','--top-module','v1_tb',f'-DPSC_PLE_BENCH={pes}',
                *(['-DPSC_PLE_PROFILE','-I'+str(Path(__file__).parent)] if profile else []),
                *(['-DPSC_PIPE_COUNTERS'] if profile and rtl_dir is None else []),
                *(['-DPSC_VLIW'] if vliw else []),
                f'-DPSC_PLE_CODE_DEPTH={code_depth}',*rtl_sources(),*rtl,BENCH/'v1_tb.sv'], env=dict(os.environ,CCACHE_DIR=str(work/"ccache")),stdout=log,stderr=sp.STDOUT,check=True)
    return work/'obj/Vv1_tb'
