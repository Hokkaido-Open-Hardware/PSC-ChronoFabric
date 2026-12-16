"""Run the repository's official RV32UI/UM programs and check their tohost stores."""
import argparse
import subprocess as sp
import re
from pathlib import Path
from retirement import ROOT, simulator, table


def regression(work):
    source=ROOT/'hardware/sim'
    with (work/'isa-build.log').open('w') as log:
        sp.run(['make','-j4','-f','makefiles/Makefile.riscv','ISA=rv32ui rv32um','RISCV_BUILD_DIR='+str(work/'isa')],
               cwd=source,stdout=log,stderr=sp.STDOUT,check=True)
    images=sorted((work/'isa/rv32-ilp32-p').glob('*.elf'))
    if not images:
        raise ValueError('no ISA test images')
    rows=[]
    sim=simulator(work/'cpu_v1')
    for elf in images:
        nm=sp.check_output(['riscv64-unknown-elf-nm',elf],text=True)
        address=re.search(r'^(\w+) \w tohost$',nm,re.M)[1]
        align=elf.stem=='rv32ui-ma_data'
        extra=[]
        if align:
            base=int(re.search(r'^(\w+) \w data$',nm,re.M)[1],16)
            extra=[f'+ALIGN={base+1:x}']
        p=sp.run([sim,'+IMAGE='+str(elf.with_suffix('.mem')),'+TOHOST='+address,
                  '+BEGIN=fffffffc','+END=fffffff8',*extra],cwd=work,text=True,stdout=sp.PIPE,stderr=sp.STDOUT)
        marker='EXPECTED LOAD ALIGNMENT TRAP' if align else 'ISA PASS'
        passed=p.returncode==0 and marker in p.stdout
        rows.append(dict(cpu='cpu_v1',test=elf.stem,result=('expected alignment trap' if align else 'pass') if passed else 'fail'))
        if not passed:
            (work/(elf.stem+'.log')).write_text(p.stdout)
    table('isa',rows)
    if any(r['result']=='fail' for r in rows):
        raise ValueError([r for r in rows if r['result']=='fail'])
    print(f'{len(images)-1} ISA passes and one checked alignment trap on cpu_v1')


if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--build',required=True,type=Path)
    w=p.parse_args().build.resolve()
    w.mkdir(parents=True,exist_ok=True)
    regression(w)
