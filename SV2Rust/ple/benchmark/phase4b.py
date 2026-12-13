"""CPU_V1 retirement and full trace comparison for Phase 4B."""
import argparse
import csv
import json
import re
import statistics
import subprocess as sp
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import motor_control as motor
import image_processor as image
from phase3 import samples, simulate, PES, TICKS
from run import BENCH, ROOT, PleModel, build_image, convert, simulator, fixture

DEPTH = 16384
MASK = (1<<32)-1


def chunks(value, bits):
    return [(value>>j)&MASK for j in range(0,bits,32)]


def motor_design(n):
    if n==4:
        return motor.WRAPPER, motor.PORTS, list(motor.vectors()), 6
    count = (1+4*n+31)//32
    inputs = count+3*n//2
    outputs = (46*n+31)//32
    names = [f'x{i}' for i in range(inputs)]
    def cat(prefix,num):
        return '{'+','.join(f'{prefix}{j}' for j in reversed(range(num)))+'}'
    wrapper = f"""
module motor_ports(input clk,input [31:0] {','.join(names)},
 output [31:0] {','.join(f'y{i}' for i in range(outputs))});
 wire [{32*inputs-1}:0] v={cat('x',inputs)};
 wire [{n-1}:0] pwm,fault;
 wire [{12*n-1}:0] duty;
 wire [{32*n-1}:0] status;
 motor_control_soc #(.AXES({n})) dut(clk,v[0],
 {','.join(f'v[{1+j*n} +: {n}]' for j in range(4))},
 {','.join(f'v[{32*count+16*j*n} +: {16*n}]' for j in range(3))},
 pwm,fault,duty,status);
 assign {cat('y',outputs)}={{status,fault,pwm,duty}};
endmodule
"""
    rows=[]
    seed=473
    full=(1<<n)-1
    for i in range(TICKS):
        data=[]
        for j in range(3*n//2):
            seed=(1664525*seed+1013904223)&MASK
            data.append(seed if j<n or i<252 else seed&0x7fff7fff)
        if i<252:
            flags=[]
            for _ in range(4):
                seed=(1664525*seed+1013904223)&MASK
                flags.append(seed&full)
        else:
            flags=[full if (i-252)%32==0 else 0,full,full,full if i==252 else 0]
        ctrl=int(i not in (0,109))+sum(x<<(1+j*n) for j,x in enumerate(flags))
        rows.append(chunks(ctrl,4*n+1)+data)
    return wrapper,names,rows,outputs


def prepare(d,n):
    wrapper,ports,rows,out=motor_design(n)
    (d/'ports.sv').write_text(wrapper)
    start=time.perf_counter()
    with (d/'design.v').open('w') as f:
        sp.run(['sv2v','--top=motor_ports',motor.RTL,d/'ports.sv'],stdout=f,check=True)
    scalar=convert(d,'motor_ports')
    elapsed=time.perf_counter()-start
    mod=json.loads((d/'net.json').read_text())['modules']['motor_ports']
    names={tuple(v['bits']):k for k,v in mod['netnames'].items() if '$' not in k}
    states=[names[tuple(q)] for q,_ in scalar.regs.values()]
    assert len(states)==8*n
    ins=','.join(reversed(ports))
    outs=','.join(f'y{i}' for i in reversed(range(out)))
    values=[f'y{i}' for i in range(out)]+['u.'+x for x in states]
    tb=f"""module tb;
 bit clk;
 reg [{32*len(ports)-1}:0] vectors[0:4095];
 wire [31:0] {ins},{outs};
 integer i;
 assign {{{ins}}}=vectors[i];
 motor_ports u(.*);
 initial begin
   $readmemh("in.hex",vectors);
   for(i=0;i<4096;i++) begin
     #1 clk=1; #1;
     $display("{' '.join(['%h']*len(values))}",{','.join(values)});
     clk=0;
   end
 end
endmodule"""
    if n==4:
        tb=tb.replace('motor_ports u(.*);','motor_ports u(.ctrl(ctrl[16:0]),.*);')
    (d/'in.hex').write_text(''.join(''.join(f'{x:08x}' for x in reversed(row))+'\n' for row in rows))
    (d/'tb.sv').write_text(tb)
    sp.run(['iverilog','-g2012','-s','tb','-o','ref',motor.RTL,'ports.sv','tb.sv'],cwd=d,check=True)
    reference=sp.check_output(['vvp','ref'],cwd=d,text=True)
    expected=[[int(v,16) for v in line.split()] for line in reference.splitlines()]
    assert len(expected)==TICKS and all(len(row)==len(values) for row in expected)
    return scalar,mod,ports,rows,out,expected,elapsed


def firmware(ports,rows,out,ple):
    src=(BENCH/'firmware.rs').read_text()
    fields=','.join(f'p_{name}:v[{i}]' for i,name in enumerate(ports))
    src=src.replace('stimulus: u32, rst: u32',f'v: &[u32;{len(ports)}], out: &mut [u32;{out}]')
    src=src.replace('p_stimulus: stimulus, p_rst: rst',fields)
    src=src.replace('circuit.get_outputs().p_result',
        'let o=circuit.get_outputs(); *out=['+','.join(f'o.p_y{i}' for i in range(out))+']; 0')
    if ple:
        src=src.replace('Circuit::default()', 'unsafe {Circuit::attach()}')
    start=src.index('        for i in 0..33')
    end=src.index('        core::ptr::write_volatile(0x100004',start)
    src=src[:start]+f"""
        for v in VECTORS.iter() {{
            let mut out=[0;{out}];
            measure((&mut circuit as *mut Circuit).cast(),v,&mut out);
            for word in out {{core::ptr::write_volatile(0x100000 as *mut u32,word);}}
            {'' if ple else 'circuit.dump();'}
        }}
"""+src[end:]
    return src.replace('let mut stimulus = 1u32;',f'static VECTORS:[[u32;{len(ports)}];{TICKS}]={rows};')


def run_motor(base,n,data,mode,p):
    scalar,mod,ports,rows,out,expected,elapsed=data
    d=base/f'{mode}{p}'
    d.mkdir(exist_ok=True)
    start=time.perf_counter()
    m=PleModel(mod,DEPTH,lanes=p if mode=='B' else 0) if p else scalar
    if p:
        assert not m.fallback and not m.scalar_reason and [q for q,_ in m.regs.values()]==[q for q,_ in scalar.regs.values()]
    src=m.rust()
    if not p:
        src+='\nimpl Circuit {pub unsafe fn dump(&self){'+''.join(
            f'core::ptr::write_volatile(0x100000 as *mut u32,self.{r});' for r in m.regs)+'}}'
    (d/'circuit.rs').write_text(src)
    (d/'firmware.rs').write_text(firmware(ports,rows,out,bool(p)))
    linker=d/'link.ld'
    linker.write_text((BENCH/'link.ld').read_text().replace('0xc0000','0xf0000'))
    build_image(d,d/'firmware.rs',linker)
    compile_time=elapsed+time.perf_counter()-start
    sim=base.parent/f'p{p or 1}/obj/Vv1_tb'
    print('start',n,mode,p,len(getattr(m,'code',[])),flush=True)
    log=simulate(sim,d,[f'+STATE_WORDS={len(m.regs) if p else 0}'])
    state={}
    words=[]
    tick=0
    for line in log.splitlines():
        if line.startswith('STATE '):
            _,idx,value=line.split()
            if int(idx)<len(m.regs):
                assert int(idx) not in state
                state[int(idx)]=int(value,16)
        if line.startswith('OUT '):
            words.append(int(line.split()[1],16))
            if len(words)==(out if p else out+len(m.regs)):
                actual=words+[state[j] for j in range(len(m.regs))] if p else words
                if actual!=expected[tick]:
                    i=next(i for i,v in enumerate(actual) if v!=expected[tick][i])
                    raise ValueError((n,mode,p,tick,i,actual[i],expected[tick][i]))
                tick+=1
                words=[]
                state={}
    assert tick==TICKS and not words and not state
    save(d,n,mode,p,m,log,256,compile_time)


def save(d,case,mode,p,m,log,start,compile_time):
    windows,counters,profile,pipe,pack=(samples(log,k) for k in ('TICK','PLE','PROFILE','PIPE','PACK'))
    assert all(len(a)==TICKS for a in (windows,counters,profile,pipe,pack))
    mean=statistics.mean
    cycles=[r[0] for r in windows[start:]]
    avg=mean(cycles)
    record=dict(case=case,mode=mode,PE=p,verified_ticks=TICKS,measured_ticks=len(cycles),
        minimum=min(cycles),mean=avg,maximum=max(cycles),compile_s=compile_time,
        Hz_1GHz=1e9/avg,Maxis_s_1GHz=case*1000/avg if isinstance(case,int) else '')
    if p:
        def delta(series,i):
            return (series[-1][i]-series[start-1][i])/len(cycles)
        busy=delta(counters,1)
        prof=list(zip(*profile[start:]))
        lanes=[mean(x) for x in prof[13:]]
        assert sum(lanes)==delta(pipe,9)
        packets,filled,io,_,ops,inp,out=[mean(x) for x in zip(*pack[start:])]
        assert delta(pipe,2)==delta(pipe,3)
        record.update(busy=busy,host=avg-busy,alu_util_pct=100*sum(lanes)/busy/p,
            lane_pct='/'.join(f'{100*x/busy:.3f}' for x in lanes),peak=max(prof[8]),
            avg_active=sum(lanes)/busy,packets=packets,packet_rate=packets/busy,
            useful_ops_per_clock=ops/busy,
            fill_pct=100*filled/(packets*p) if packets else '',raw=delta(pipe,5),
            memory=delta(pipe,6),bank_conflicts=delta(pack,3),spills=m.spills,
            code_bytes=len(m.code)*8,ram_bytes_two_banks=(m.words if m.seeds else m.ram_words)*8,
            code_transfer=profile[0][0],io_accepted=io,input_span=inp,output_span=out,output_wait=mean(prof[10]),
            vector_II=max(c[8] for c in counters[start:]) or '',critical_path=m.critical_path,
            peak_regs=m.peak_regs,backend='vector' if m.seeds else 'vliw' if m.lanes else 'scalar',
            fallback=m.scalar_reason)
    (d/'result.json').write_text(json.dumps(record))
    print('PASS',case,mode,p,avg,flush=True)


CASES='image uart spi fifo cpu 88 176 440 880'.split()


def regression(base,case,pool):
    root=base/case
    root.mkdir(exist_ok=True)
    if case=='image':
        (root/'ports.v').write_text(image.WRAPPER)
        with (root/'design.v').open('w') as f:
            sp.run(['sv2v','--top=image_ports',image.RTL,root/'ports.v'],stdout=f,check=True)
        convert(root,'image_ports')
        fw=image.firmware(list(image.vectors()),True)
        with (root/'vectors.hex').open('w') as f:
            for row in image.vectors():
                rgb=sum(v<<(24*i) for i,v in enumerate(row[6:]))
                print(*(f'{v:x}' for v in [*row[:6],rgb]),file=f)
        (root/'tb.sv').write_text(image.ORACLE)
        sp.run(['iverilog','-g2012','-s','tb','-o','ref',image.RTL,'tb.sv'],cwd=root,check=True)
        ref=[int(x,16) for x in sp.check_output(['vvp','ref'],cwd=root,text=True).split()]
    else:
        factory,fw,ref=fixture(root,case,TICKS,DEPTH)
        fw=fw.replace('Circuit::default()','unsafe { Circuit::attach() }')
    if not case.isdigit():
        mod=next(iter(json.loads((root/'net.json').read_text())['modules'].values()))
    def evaluate(mode,p):
        d=root/f'{mode}{p}'
        d.mkdir(exist_ok=True)
        start=time.perf_counter()
        m=factory('PLE') if case.isdigit() else PleModel(mod,DEPTH,lanes=p if mode=='B' else 0)
        assert not m.fallback
        (d/'circuit.rs').write_text(m.rust())
        (d/'firmware.rs').write_text(fw)
        build_image(d,d/'firmware.rs')
        elapsed=time.perf_counter()-start
        log=simulate(base/f'p{p}/obj/Vv1_tb',d)
        actual=[int(x,16) for x in re.findall(r'^OUT (\w+)',log,re.M)]
        if actual!=ref:
            raise ValueError((case,mode,p,'output mismatch',len(actual)))
        save(d,case,mode,p,m,log,256 if case=='image' else 1,elapsed)

    return [pool.submit(evaluate,mode,p) for p in reversed(PES) for mode in 'AB']


AXES=(4,8,16,32)


def measure(base):
    base.mkdir(parents=True,exist_ok=False)
    with ThreadPoolExecutor(4) as pool:
        list(pool.map(lambda p: simulator(base/f'p{p}',p,True,DEPTH,vliw=True),PES))
    with ThreadPoolExecutor(12) as pool:
        jobs=[]
        for n in reversed(AXES):
            d=base/str(n)
            d.mkdir()
            data=prepare(d,n)
            for mode,p in [('RV',0)]+[(mode,p) for p in reversed(PES) for mode in 'AB']:
                jobs.append(pool.submit(run_motor,d,n,data,mode,p))
        for case in ['cpu',*(c for c in CASES if c!='cpu')]:
            jobs.extend(regression(base,case,pool))
        for job in jobs:
            job.result()


def gates(folder,case):
    if (folder/'stats.json').exists():
        return gate_counts(folder)
    if case in AXES:
        top='motor_ports'
    elif case in CASES and case.isdigit():
        from benchmark import synthesis
        return synthesis(folder,int(case),False)
    else:
        top='image_ports' if case=='image' else case
    script=(f'read_verilog design.v; synth -flatten -top {top}; '
            'tee -o stats.json stat -json')
    sp.run(['yosys','-ql','gates.log','-p',script],cwd=folder,check=True)
    return gate_counts(folder)


def gate_counts(folder):
    cells=json.loads((folder/'stats.json').read_text())['design']['num_cells_by_type']
    ff=sum(v for k,v in cells.items() if 'DFF' in k)
    return sum(v for k,v in cells.items() if k.startswith('$_'))-ff,ff


def collect(base):
    # The regression RV reference is the archived CPU_V1 retirement run.
    with (ROOT/'report/20261214_PLE_Pipeline_Phase4A.csv').open() as f:
        archive={r['case']:float(r['cpu_avg']) for r in csv.DictReader(f) if r['mode']=='RV32IM'}
    for case in (*AXES,*CASES):
        d=base/str(case)
        logic,ff=gates(d,case)
        assert logic>0
        rows={}
        for key in (['RV0'] if case in AXES else [])+[f'{m}{p}' for m in 'AB' for p in PES]:
            row=json.loads((d/key/'result.json').read_text())
            assert row['case']==case and row['verified_ticks']==4096
            rows[key]=row
        rv=rows['RV0']['mean'] if case in AXES else archive[case]
        for r in rows.values():
            p=r['PE']
            r.update(logic_gates=logic,FF=ff,RV_mean=rv,speed_RV=rv/r['mean'])
            r['workload']='motor_control_soc' if case in AXES else 'chain' if case.isdigit() else case
            r['AXES']=case if case in AXES else ''
            if p:
                r['code_rows']=r['code_bytes']//(8*(p if r['backend']=='vliw' else 1))
                old=rows[f'A{p}']
                one=rows[r['mode']+'1']
                for label,metric in [('E2E','mean'),('PLE','busy')]:
                    r[label+'_vs_A']=old[metric]/r[metric]
                    scale=one[metric]/r[metric]
                    r[label+'_vs_1']=scale
                    r[label+'_eff_pct']=100*scale/p
                if case in CASES and case.isdigit():
                    assert r['vector_II']==1 and r['mean']==old['mean']
            yield r


def export(base,dest):
    rows=list(collect(base))
    assert len(rows)==108
    fields=list(dict.fromkeys(key for row in rows for key in row))
    dest.mkdir(exist_ok=True,parents=True)
    for name,records in [('PLE_VLIW_Phase4B',rows),('Motor_Control_Scaling',rows[:36])]:
        with (dest/f'20261214_{name}.csv').open('x') as f:
            writer=csv.DictWriter(f,fields,lineterminator='\n')
            writer.writeheader()
            for r in records:
                writer.writerow({k:round(v,6) if isinstance(v,float) else v for k,v in r.items()})


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('work',type=Path)
    parser.add_argument('--collect-only',action='store_true')
    args=parser.parse_args()
    work=args.work.resolve()
    if not args.collect_only:
        measure(work)
    export(work,work)
