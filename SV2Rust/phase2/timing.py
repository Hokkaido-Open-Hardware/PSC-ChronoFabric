"""Map and route the V1 core in the repository's Tang Nano 20K timing wrapper."""
import argparse
import json
import subprocess as sp
from collections import Counter
from retirement import ROOT, rtl_sources, table

from pathlib import Path


def timing(work):
    work.mkdir(parents=True,exist_ok=True)
    wrapper = ROOT/'hardware/rtl/tang20k/timing/PSC_CPU_TimingTop'
    with (work/'cpu.v').open('w') as v:
        sp.run(['sv2v',*rtl_sources(),wrapper.with_suffix('.sv')],stdout=v,check=True)
    with (work/'yosys.log').open('w') as log:
        sp.run(['yosys','-p','read_verilog cpu.v; hierarchy -check -top PSC_CPU_TimingTop; flatten; synth_gowin -family gw2a -top PSC_CPU_TimingTop -json cpu.json'],cwd=work,stdout=log,stderr=sp.STDOUT,check=True)
    cells = Counter(c['type'] for c in json.loads((work/'cpu.json').read_text())['modules']['PSC_CPU_TimingTop']['cells'].values())
    with (work/'pnr.log').open('w') as log:
        sp.run(['nextpnr-himbaechel','--device','GW2AR-LV18QN88C8/I7','--vopt','family=GW2A-18C','--vopt',
                'cst='+str(wrapper.with_suffix('.cst')),'--freq','81','--seed','1','--timing-allow-fail',
                '--json','cpu.json','--report','timing.json'],cwd=work,stdout=log,stderr=sp.STDOUT,check=True)
    report=json.loads((work/'timing.json').read_text())
    f=min(x['achieved'] for x in report['fmax'].values())
    return dict(cpu='cpu_v1',LUT1_4=sum(cells[f'LUT{i}'] for i in range(1,5)),FF=sum(n for k,n in cells.items() if k.startswith('DFF')),
                ALU=cells['ALU'],Fmax_MHz=round(f,3),critical_ns=round(1000/f,3))


if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--build',required=True,type=Path)
    w=p.parse_args().build.resolve()
    table('cpu',[timing(w)])
