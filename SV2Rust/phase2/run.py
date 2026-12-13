"""Measure staged binaries against the original SV, in the Phase 1 CPU timing window."""
import argparse
import json
import re
import statistics
import subprocess as sp
import sys
from pathlib import Path
from retirement import BENCH, HERE, ROOT, OUT, profile, simulator, table, trace
sys.path.insert(0,str(HERE.parent))
from benchmark import build_image, SCALES
from sv2rust import compile_model

RTL=ROOT/'user_rtl'
STAGES=['RV32IM','PACK','A','PA','B','C','D']


def fixture(work, src, top, params, model):
    """Generate pin binding only. Original DUT, tick boundary and startup are unchanged."""
    firmware=(BENCH/'firmware.rs').read_text()
    if top=='benchmark':
        ref=(BENCH/'reference.sv').read_text()
    else:
        binds=[]
        fields=[]
        for i,(name,bits) in enumerate(model.inputs.items()):
            rotation=i*9%32
            value = 'rst' if name=='rst' else f'stimulus.rotate_right({rotation})'
            sv = 'rst' if name=='rst' else f'(stimulus >> {rotation}) | (stimulus << {32-rotation})'
            binds.append(f'.{name}({sv})')
            fields.append(f'p_{name}: {value}')
        if model.clock:
            binds.append(f'.{model.clock}(clk)')
        out,width=next(iter(model.outputs.items()))
        assert len(model.outputs)==1 and len(width)<=32
        binds.append(f'.{out}(result)')
        firmware=firmware.replace('p_stimulus: stimulus, p_rst: rst',', '.join(fields)).replace('.p_result','.p_'+out)
        ref=(BENCH/'reference.sv').read_text().replace('wire [15:0] result;',f'wire [{len(width)-1}:0] result;')
        ref=re.sub(r'    benchmark #.*?;',f'    {top} dut('+', '.join(binds)+');',ref)
    (work/'firmware.rs').write_text(firmware)
    (work/'ref.sv').write_text(ref)
    cmd=['iverilog','-g2012','-s','reference','-o','reference']
    if top=='benchmark':
        cmd.append(f'-Preference.LANES={params["LANES"]}')
    sp.run([*cmd,src,'ref.sv'],cwd=work,check=True)
    return [int(x,16) for x in sp.check_output(['vvp','reference'],cwd=work,text=True).splitlines()]


def scale(work,src,top,params):
    counts=[]
    for opt in ('','-lut 4'):
        override=' '.join(f'-chparam {k} {v}' for k,v in params.items())
        cmd=f'read_verilog -sv "{src}"; hierarchy -top {top} {override}; synth -top {top} {opt}; tee -o stats.json stat -json'
        sp.run(['yosys','-Qq','-p',cmd],cwd=work,check=True)
        cells=json.loads((work/'stats.json').read_text())['design']['num_cells_by_type']
        ff=sum(n for k,n in cells.items() if 'DFF' in k)
        counts.append((sum(cells.values())-ff,ff,cells.get('$lut',0)))
    return dict(gates=counts[0][0],LUT4=counts[1][2],FF=counts[0][1])


def measure(work,sim,model,expected,firmware):
    work.mkdir(exist_ok=True)
    (work/'circuit.rs').write_text(model.rust())
    image=build_image(work,firmware)
    log=trace(sim,work)
    (work/'trace.log').write_text(log)
    values=[int(s,16) for s in re.findall(r'^OUT (\w+)$',log,re.M)]
    samples=[tuple(map(int,s)) for s in re.findall(r'^TICK (\d+) (\d+)$',log,re.M)]
    if len(expected)!=33 or values!=expected or len(samples)!=33:
        raise ValueError(f'{work}: RTL trace mismatch {values} != {expected}')
    cycles,ins=zip(*samples[1:])
    return dict(inst_avg=statistics.mean(ins),cycles_min=min(cycles),cycles_avg=statistics.mean(cycles),
                cycles_max=max(cycles),virtual_Hz=round(1e9/statistics.mean(cycles)),image_B=image,
                state_B=getattr(model,'state_bytes',sum(4 if len(q)<=32 else 8 for q,d in model.regs.values())),
                circuit_B=int(re.search(r'^SIZE (\d+)',log,re.M)[1]))


def main(work):
    sim=simulator(work/'cpu_v1')
    cases=[(f'chain{n}',RTL/'benchmark/benchmark.sv','benchmark',dict(LANES=n)) for _,n in SCALES]
    cases.append(('chain176',RTL/'benchmark/benchmark.sv','benchmark',dict(LANES=176)))
    for name in ('comb','mux','parallel_counter','shift_register','edge_detector','fsm','alu','random_logic','lut4','lut5','half_add'):
        src=RTL/name/(name+'.sv')
        cases.append((name,src if src.is_file() else RTL/'phase2'/(name+'.sv'),name,{}))
    rows=[]
    focused=[]
    for label,src,top,params in cases:
        case=work/label
        case.mkdir(exist_ok=True)
        model=compile_model(src,top,params)
        expected=fixture(case,src,top,params,model)
        size=scale(case,src,top,params)
        if top=='benchmark':
            assert size['FF']==16*params['LANES']
        for stage in STAGES:
            if stage!='RV32IM':
                model=compile_model(src,top,params,'RV32_V1_ACCEL',stage)
            data=measure(case/stage,sim,model,expected,case/'firmware.rs')
            if stage=='RV32IM':
                baseline=data['cycles_avg']
            rows.append(dict(circuit=label,stage=stage,**size,**data,speedup=round(baseline/data['cycles_avg'],3)))
        print(label,[(r['stage'],r['cycles_max']) for r in rows[-len(STAGES):]],flush=True)
        if label in ('chain88','chain880'):
            focused.append((size['gates'],case/'RV32IM'))
    profile(sim,focused)
    profile(sim,[(f'{label}-{stage}',work/label/stage)
                        for label,stage in [('chain88','PA'),('chain88','B'),('chain88','D'),('chain880','D')]],'accel_')
    table('performance',rows)


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--build',required=True,type=Path)
    main(p.parse_args().build.resolve())
