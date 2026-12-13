"""Standalone Tang Nano 20K timing, seed 1, same pins as CPU timing wrapper."""
from collections import Counter
import csv,json
from sim import ROOT, SV
import subprocess as sp

def run(work, collect=False):
    area=[]
    rtl=ROOT/'hardware/rtl/accelerator/ple'
    for pes in (1,2,4,8):
        d=work/f'timing{pes}'
        d.mkdir(parents=True,exist_ok=True)
        files=[*sorted((rtl/'src').glob('*.sv')),rtl/'tb/timing_top.sv']
        script='read_verilog -sv '+' '.join(map(str,files))+f'; chparam -set PE_COUNT {pes} timing_top; synth_gowin -family gw2a -top timing_top -json ple.json'
        if not collect:
            sp.run(['yosys','-ql','synth.log','-p',script],cwd=d,check=True)
        cells=Counter(c['type'] for c in json.loads((d/'ple.json').read_text())['modules']['timing_top']['cells'].values())
        if collect:
            rc = 'Program finished normally' not in (d/'pnr.log').read_text()
        else:
            with (d/'pnr.log').open('w') as log:
                rc=sp.run(['nextpnr-himbaechel','--device','GW2AR-LV18QN88C8/I7','--vopt','family=GW2A-18C','--vopt',
                    'cst='+str(ROOT/'hardware/rtl/tang20k/timing/PSC_CPU_TimingTop.cst'),'--freq','81',
                    '--seed','1','--timing-allow-fail','--json','ple.json','--report','timing.json'],cwd=d,stdout=log,stderr=sp.STDOUT).returncode
        fmax='' if rc else min(v['achieved'] for v in json.loads((d/'timing.json').read_text())['fmax'].values())
        row=dict(PE=pes,LUT1_4=sum(cells[f'LUT{i}'] for i in range(1,5)),FF=sum(n for k,n in cells.items() if k.startswith('DFF')),
                 BRAM=sum(cells[k] for k in ('DP','SDP','SP','SDPX9','DPX9','SPX9','DPB','SDPB','SPB','SDPX9B','DPX9B','SPX9B')),RAM16SDP4=cells['RAM16SDP4'],ALU=cells['ALU'],Fmax_MHz=fmax,
                 placed='yes' if not rc else 'no')
        area.append(row)
        print(row,flush=True)
        with (SV/'ple/results/area.csv').open('w') as out:
            table=csv.DictWriter(out,fieldnames=row,lineterminator='\n');table.writeheader();table.writerows(area)
if __name__=='__main__':
    import argparse
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--collect',action='store_true',help='re-read completed synth and route outputs')
    run(ROOT/'tmp/ple3',parser.parse_args().collect)
