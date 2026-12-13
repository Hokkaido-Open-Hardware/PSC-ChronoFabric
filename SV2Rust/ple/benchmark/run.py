"""CPU_V1 and reference RTL, same retirement window for all six configurations."""
import argparse,csv,json,os,re,runpy,statistics,subprocess as sp
from sim import ROOT, SV, BENCH, simulator
import sys
sys.path.insert(0,str(SV/'practical'))
from design import sources, convert
from benchmark import build_image
from retirement import trace
from sv2rust import compile_model
from v1_accel import AcceleratedModel
from ple.compiler.backend import PleModel
practical=runpy.run_path(str(SV/'practical/run.py'))

def fixture(d,case,ticks=33,code_depth=512):
    if case.isdigit():
        n=int(case)
        src=ROOT/'user_rtl/benchmark/benchmark.sv'
        reference=BENCH/'reference.sv'
        if ticks > 33 and n >= 176:
            with (d/'reference-build.log').open('w') as log:
                sp.run(['verilator','--binary','--timing','-Wno-fatal','-j','2',
                        '--top-module','reference',f'-GLANES={n}',f'-GTICKS={ticks}',src,reference],
                       env=dict(os.environ,CCACHE_DIR=str(d/'ccache')),cwd=d,stdout=log,stderr=sp.STDOUT,check=True)
            out=sp.check_output([d/'obj_dir/Vreference'],cwd=d,text=True)
            ref=[int(s,16) for s in out.splitlines() if re.fullmatch(r'[0-9a-fA-F]{4}',s)]
        else:
            sp.run(['iverilog','-g2012','-s','reference',f'-Preference.LANES={n}',f'-Preference.TICKS={ticks}','-o','ref',src,reference],cwd=d,check=True)
            ref=[int(x,16) for x in sp.check_output(['vvp','ref'],cwd=d,text=True).splitlines()]
        def model(mode):
            return compile_model(src,'benchmark',{'LANES':n},mode,'D')
        return model,(BENCH/'firmware.rs').read_text().replace('0..33',f'0..{ticks}'),ref
    top,_,_=sources(case,d)
    scalar=convert(d,top)
    module=json.loads((d/'net.json').read_text())['modules'][top]
    ports=sorted(scalar.outputs)
    practical['drivers'](d,top,ports)
    (d/'ref.v').write_text((d/'driver.v').read_text().replace('$wall_time()','0.0'))
    sp.run(['iverilog','-g2012','-s','tb','-o','ref','design.v','ref.v'],cwd=d,check=True)
    rows=sp.check_output(['vvp','ref',f'+cycles={ticks}','+trace'],cwd=d,text=True)
    snapshots=[s for s in rows.splitlines() if re.fullmatch(r'[\da-fA-F]+(?: [\da-fA-F]+)*',s)]
    if len(snapshots)!=2*ticks-1 or any(len(s.split())!=len(ports) for s in snapshots):
        raise ValueError(f'{case}: incomplete or undefined reference trace')
    rows=snapshots[::2]
    (d/'expected-ports.hex').write_text('\n'.join(rows)+'\n')
    ref=[]
    for row in rows:
        h=0
        for v in row.split():
            rotated=((h<<5)|(h>>27)) & 0xffffffff
            h=((rotated+int(v,16)) & 0xffffffff)^0x9e3779b9
        ref.append(h)
    fw=(BENCH/'firmware.rs').read_text().replace('p_stimulus: stimulus, p_rst: rst','p_stim:stimulus,p_reset_n:1-rst')
    fw=fw.replace('circuit.get_outputs().p_result','let o=circuit.get_outputs();let mut h=0u32;\n'+'\n'.join(
        f'h=h.rotate_left(5).wrapping_add(o.p_{p})^0x9e3779b9;' for p in ports)+'\nh')
    stim=list(practical['stimuli'](top))[:ticks]
    fw=fw.replace('let mut stimulus = 1u32;', '').replace('stimulus = stimulus.wrapping_mul(1664525).wrapping_add(1013904223);',f'const VECTORS:[u32;{ticks}]={stim}; let stimulus=VECTORS[i];')
    fw=fw.replace('for i in 0..33','circuit.set_inputs(Inputs {p_reset_n:1,p_stim:0}); for i in 0..33')
    def model(mode):
        if mode=='PLE':
            return PleModel(module,code_depth=code_depth)
        return scalar if mode=='RV32IM' else AcceleratedModel(module,'D')
    return model,fw.replace('0..33',f'0..{ticks}'),ref

def measure(sim,d,m,fw,ref,case,mode,pes):
    ple=mode=='PLE' and not m.fallback
    if mode=='PLE':
        fw=fw.replace('Circuit::default()', 'unsafe { Circuit::attach() }')
    (d/'firmware.rs').write_text(fw)
    (d/'circuit.rs').write_text(m.rust())
    size=build_image(d,d/'firmware.rs')
    log=trace(sim,d)
    (d/'simulation.log').write_text(log)
    outputs=[int(x,16) for x in re.findall(r'^OUT (\w+)',log,re.M)]
    if len(ref)!=33 or outputs!=ref:
        raise ValueError(f'{case}/{mode}/{pes}: expected {ref}, got {outputs}')
    ticks=[tuple(map(int,x)) for x in re.findall(r'^TICK (\d+) (\d+)',log,re.M)]
    counters=[tuple(map(int,x)) for x in [line.split() for line in re.findall(r'^PLE (.+)$',log,re.M)]]
    assert len(ticks)==len(counters)==33
    clk,ins=zip(*ticks[1:])
    _,cycles,active,ram=[(y-x)/32 for x,y in zip(counters[0][:4],counters[-1][:4])]
    avg=statistics.mean(clk)
    vector=ple and bool(m.seeds)
    return dict(case=case,mode=mode,PE=pes if mode=='PLE' else 0,
                backend='RV32IM fallback' if mode=='PLE' and m.fallback else mode,
                reason=getattr(m,'fallback',''),cpu_avg=avg,cpu_max=max(clk),retired=statistics.mean(ins),
                init_to_first_tick=counters[0][0]-ticks[0][0],reset_tick=ticks[0][0],
                ple_cycles=cycles,active_PE_cycles=active,util=round(active/(cycles*pes),4) if cycles else '',
                state_access=ram,bank_conflicts=0 if ple else '',memory_stall=0 if ple else '',
                vector_II=max(c[8] for c in counters[1:]) if vector and m.words>pes else '',
                commands=statistics.mean(c[4] for c in counters[1:]),
                mmio_wait=statistics.mean(c[5] for c in counters[1:]),
                first_command_clk=statistics.mean(c[6] for c in counters[1:]) if ple else '',
                host_overhead=avg-cycles if ple else '',
                code_bytes=len(m.code)*8 if ple else 0,image_bytes=size,state_one_bank_bytes=m.words*4 if ple else 0,
                MHz_at_1GHz=round(1000/avg,5))

def run(work,cases,pelist):
    work.mkdir(parents=True,exist_ok=True)
    sims={p:simulator(work/f'p{p}',p) for p in pelist}
    results=[]
    for case in cases:
        folder=work/f'case_{case}'
        folder.mkdir(exist_ok=True)
        model,fw,ref=fixture(folder,case)
        for mode in ('RV32IM','RV32_V1_ACCEL','PLE'):
            m=model(mode)
            for pes in pelist if mode=='PLE' else pelist[:1]:
                d=folder/f'{mode}_{pes}'
                d.mkdir(exist_ok=True)
                row=measure(sims[pes],d,m,fw,ref,case,mode,pes)
                results.append(row)
                print(case,mode,pes,row['cpu_avg'],row['ple_cycles'],flush=True)
    return results

CASES=['1','9','32','33','88','880','uart','spi','fifo','cpu','system']
if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--case',action='append',choices=CASES)
    parser.add_argument('--pe',type=int,action='append',choices=[1,2,4,8])
    parser.add_argument('--output',default=SV/'ple/results/performance.csv')
    args=parser.parse_args()
    rows=run(ROOT/'tmp/ple3',args.case or CASES,args.pe or [1,2,4,8])
    with open(args.output,'w') as f:
        w=csv.DictWriter(f,fieldnames=list(rows[0]),lineterminator='\n')
        w.writeheader();w.writerows(rows)
