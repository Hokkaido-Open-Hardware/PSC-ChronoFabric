"""Retirement and overlapping stall counters for the Phase 1 measurement window."""
import csv
import os
import re
import subprocess as sp
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
BENCH = HERE.parent/'bench'
OUT = HERE/'results'


def rtl_sources():
    src = ROOT/'hardware/rtl/soc/cpu_v1/src'
    files = [src/'PSC_Types.sv', *sorted(set(src.glob('*.sv'))-{src/'PSC_Types.sv'})]
    return files


def simulator(build):
    build.mkdir(parents=True, exist_ok=True)
    with (build/'compile.log').open('w') as log:
        sp.run(['verilator','--binary','--timing','-Wno-fatal','-j','4','--Mdir',build/'obj',
                '--top-module','v1_tb','-DPSC_PHASE2_OBSERVE','-I'+str(HERE),*rtl_sources(),BENCH/'v1_tb.sv'],check=True,stdout=log,stderr=sp.STDOUT,
               env=dict(os.environ,CCACHE_DIR=str(build/'ccache')))
    return build/'obj/Vv1_tb'


def trace(sim, work, profiling=False):
    nm = sp.check_output(['riscv64-unknown-elf-nm', 'fw'],cwd=work,text=True)
    def addr(n):
        return re.search(r'^(\w+) T '+n+'$',nm,re.M)[1]
    return sp.check_output([sim,'+IMAGE=fw.mem','+BEGIN='+addr('tick_begin'),'+END='+addr('tick_end'),
                            *(['+PROFILE'] if profiling else [])],cwd=work,text=True)


def table(name, rows):
    with (OUT/(name+'.csv')).open('w') as f:
        w = csv.DictWriter(f,fieldnames=rows[0],lineterminator='\n')
        w.writeheader()
        w.writerows(rows)
    header = list(rows[0])
    lines = [header,['---']*len(header),*[list(r.values()) for r in rows]]
    (OUT/(name+'.md')).write_text('\n'.join('| '+' | '.join(map(str,r))+' |' for r in lines)+'\n')


def profile(sim, cases, prefix=""):
    counts, totals, patterns = [], [], []
    for label, work in cases:
        asm = sp.check_output(['riscv64-unknown-elf-objdump','-d','-M','no-aliases','fw'],cwd=work,text=True)
        (work/'disassembly.txt').write_text(asm)
        op = {}
        for pc,raw,m in re.findall(r'^\s*([0-9a-f]+):\s+([0-9a-f]{8})\s+(\S+)',asm,re.M):
            encoding=int(raw,16) & 0xfe00707f
            op[int(pc,16)]={0xb:'rol16x2.1',0x100b:'add16x2',0x200b:'roladd16.chain',
                            0x300b:'lut4',0x48005033:'bext'}.get(encoding,m)
        lines = trace(sim,work,True)
        (work/'profile.log').write_text(lines)
        samples = [x.split()[1:] for x in lines.splitlines() if x.startswith('P ')]
        retired = [(int(c),op[int(pc,16)]) for c,pc,valid,*_ in samples if valid=='1']
        names = [m for _,m in retired]
        tick = re.findall(r'^TICK (\d+) (\d+)',lines,re.M)[1]
        assert (len(samples),len(names)) == tuple(map(int,tick))
        gaps = Counter()
        for (c,m),nxt in zip(retired,[*[c for c,_ in retired[1:]],int(samples[-1][0])+1]):
            gaps[m] += nxt-c
        kinds = {}
        for m,n in Counter(names).most_common():
            group = next((g for g,ops in (
                ('shift','slli srli srai sll srl sra'),('logical','or and xor ori andi xori'),
                ('load','lb lbu lh lhu lw'),('store','sw sh sb'),
                ('branch_jump','jal jalr beq bne blt bge bltu bgeu'),
                ('arithmetic','add addi sub mul'),('custom','rol16x2.1 add16x2 roladd16.chain lut4 bext')) if m in ops.split()),'other')
            kinds[group] = kinds.get(group,0)+n
            counts.append(dict(circuit=label,opcode=m,group=group,count=n,commit_interval_cycles=gaps[m]))
        totals.append(dict(circuit=label,cycles=len(samples),instructions=len(names),
            no_commit=len(samples)-len(names),issue_stall=sum(int(x[3]) for x in samples),
            raw=sum(int(x[4]) for x in samples),memory_wait=sum(int(x[5]) for x in samples),
            **{k:kinds.get(k,0) for k in ('arithmetic','logical','shift','load','store','branch_jump','custom','other')}))
        for ops,n in Counter(zip(names,names[1:],names[2:])).most_common(12):
            patterns.append(dict(circuit=label,sequence=' '.join(ops),count=n))
    table(prefix+'profile',totals)
    table(prefix+'opcodes',counts)
    table(prefix+'patterns',patterns)
