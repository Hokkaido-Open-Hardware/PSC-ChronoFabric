"""Build and execute the decoder/EX instruction-level testbench."""
import argparse
import os
from pathlib import Path
import subprocess as sp
from retirement import ROOT

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--build',required=True,type=Path)
    w=p.parse_args().build.resolve()
    w.mkdir(parents=True,exist_ok=True)
    rtl=ROOT/'hardware/rtl/soc'
    base=rtl/'cpu_v1/src'
    with (w/'build.log').open('w') as log:
        sp.run(['verilator','--binary','--timing','-Wno-fatal','-j','4','--top-module','instruction_tb',
                '--Mdir',w/'obj',base/'PSC_Types.sv',base/'Execute_Mul.sv',base/'Execute_Divider.sv',
                base/'Decoder.sv',base/'Execute.sv',base.parent/'instruction_tb.sv'],check=True,stdout=log,
               stderr=sp.STDOUT,env=dict(os.environ,CCACHE_DIR=str(w/'ccache')))
    sp.run([w/'obj/Vinstruction_tb'],check=True,cwd=w)
