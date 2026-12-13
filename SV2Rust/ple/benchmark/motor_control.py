"""Measure the default four-axis motor_control_soc on CPU_V1 and PLE."""
import argparse
import csv
import json
import re
import statistics
import subprocess as sp
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from phase3 import samples, simulate
from run import BENCH, ROOT, PleModel, build_image, convert, simulator

RTL = ROOT / 'user_rtl/motor_control/motor_control_soc.sv'
TICKS = 4096
WARMUP = 256
PES = (1, 2, 4, 8)
PORTS = ['ctrl','t0','t1','s0','s1','c0','c1']
WRAPPER = """
module motor_ports(input clk, input [16:0] ctrl,
 input [31:0] t0,t1,s0,s1,c0,c1, output [31:0] y0,y1,y2,y3,y4,y5);
 wire [3:0] pwm,fault;
 wire [47:0] duty;
 motor_control_soc dut(clk,ctrl[0],ctrl[4:1],ctrl[8:5],ctrl[12:9],ctrl[16:13],
 {t1,t0},{s1,s0},{c1,c0},pwm,fault,duty,{y5,y4,y3,y2});
 assign {y1,y0}={8'b0,fault,pwm,duty};
endmodule
"""
ORACLE = """
module tb;
 reg clk=0; reg [16:0] ctrl;
 reg [63:0] t,s,c;
 wire [3:0] pwm,fault;
 wire [47:0] duty;
 wire [127:0] status;
 motor_control_soc dut(clk,ctrl[0],ctrl[4:1],ctrl[8:5],ctrl[12:9],ctrl[16:13],
 t,s,c,pwm,fault,duty,status);
 integer f;
 initial begin
   f=$fopen("vectors.hex","r");
   while ($fscanf(f,"%h %h %h %h",ctrl,t,s,c)==4) begin
     #1 clk=1; #1;
     $display("%h %h %h %h %h %h",duty[31:0],{fault,pwm,duty[47:32]},
       status[31:0],status[63:32],status[95:64],status[127:96]);
     clk=0;
   end
 end
endmodule
"""


def vectors():
    state = 473
    for i in range(TICKS):
        words = []
        for j in range(6):
            state = (1664525 * state + 1013904223) & 0xffffffff
            words.append(state if j < 4 or i < WARMUP-4 else state & 0x7fff7fff)
        if i < WARMUP-4:
            ctrl = ((state >> 15) & 0x1fffe) | int(i not in (0,109))
        else:
            cmd = 15 if (i-WARMUP+4) % 32 == 0 else 0
            ctrl = 1 | cmd << 1 | 15 << 5 | 15 << 9 | int(i==WARMUP-4)*15 << 13
        yield [ctrl,*words]


def firmware(rows, ple):
    source = (BENCH / 'firmware.rs').read_text()
    source = source.replace('stimulus: u32, rst: u32', 'v: &[u32;7], out: &mut [u32;6]')
    fields = ','.join(f'p_{name}:v[{i}]' for i, name in enumerate(PORTS))
    source = source.replace('p_stimulus: stimulus, p_rst: rst', fields)
    source = source.replace('circuit.get_outputs().p_result',
        'let o=circuit.get_outputs(); *out=[o.p_y0,o.p_y1,o.p_y2,o.p_y3,o.p_y4,o.p_y5]; 0')
    if ple:
        source = source.replace('Circuit::default()', 'unsafe {Circuit::attach()}')
    start = source.index('        for i in 0..33')
    end = source.index('        core::ptr::write_volatile(0x100004', start)
    source = source[:start] + """
        for v in VECTORS.iter() {
            let mut out=[0;6];
            measure((&mut circuit as *mut Circuit).cast(),v,&mut out);
            for word in out {core::ptr::write_volatile(0x100000 as *mut u32,word);}
        }
""" + source[end:]
    return source.replace('let mut stimulus = 1u32;',
                          f'static VECTORS:[[u32;7];{len(rows)}]={rows};')


def benchmark(work, rtl_dir=None):
    (work/'ports.v').write_text(WRAPPER)
    with (work/'design.v').open('w') as out:
        sp.run(['sv2v', '--top=motor_ports', RTL, work/'ports.v'], stdout=out, check=True)
    scalar = convert(work, 'motor_ports')
    module = json.loads((work/'net.json').read_text())['modules']['motor_ports']
    ple = PleModel(module, code_depth=8192)
    if ple.fallback:
        raise ValueError(ple.fallback)
    depth = max(512, 1 << (len(ple.code)-1).bit_length())
    rows = list(vectors())
    with (work/'vectors.hex').open('w') as f:
        for row in rows:
            pairs = [row[j] | row[j+1]<<32 for j in (1,3,5)]
            print(*(f'{v:x}' for v in [row[0], *pairs]), file=f)
    (work/'tb.sv').write_text(ORACLE)
    sp.run(['iverilog','-g2012','-s','tb','-o','ref',RTL,'tb.sv'], cwd=work, check=True)
    expected = [int(w,16) for w in sp.check_output(['vvp','ref'],cwd=work,text=True).split()]
    assert len(expected) == 6*TICKS
    for name,model in [('RV32IM',scalar),('PLE',ple)]:
        d = work/name
        d.mkdir()
        (d/'circuit.rs').write_text(model.rust())
        (d/'firmware.rs').write_text(firmware(rows,name=='PLE'))
        build_image(d,d/'firmware.rs')

    def measure(p):
        sim = simulator(work/f'p{p}',p,True,depth,rtl_dir)
        results = []
        for mode in (['RV32IM','PLE'] if p==1 else ['PLE']):
            log = simulate(sim,work/mode)
            (work/mode/f"trace{p}.log").write_text(log)
            actual = [int(x,16) for x in re.findall(r'^OUT (\w+)',log,re.M)]
            if actual != expected:
                first = next((i//6 for i,(a,b) in enumerate(zip(actual,expected)) if a!=b),len(actual)//6)
                raise ValueError(f'{mode}/{p}: trace differs at tick {first}, {len(actual)} words')
            windows, counters, profile = (samples(log,k) for k in ('TICK','PLE','PROFILE'))
            assert len(windows)==len(counters)==len(profile)==TICKS
            cycles = [w[0] for w in windows[WARMUP:]]
            mean = statistics.mean(cycles)
            busy = (counters[-1][1]-counters[WARMUP-1][1])/len(cycles)
            peak = max(r[8] for r in profile[WARMUP:])
            if mode=='PLE' and (busy<=0 or peak<=0):
                raise ValueError('no PE activity measured')
            results.append(dict(mode=mode,PE=p if mode=='PLE' else 0,
                verified_ticks=TICKS,measured_ticks=len(cycles),min_cycles=min(cycles),
                mean_cycles=mean,max_cycles=max(cycles),ple_busy_cycles=busy,peak_active_PE=peak,
                Maxis_updates_s_at_1GHz=4000/mean,code_words=len(ple.code) if mode=='PLE' else 0,
                code_RAM_depth=depth if mode=='PLE' else 0))
            print(mode,p,mean,flush=True)
        return results
    with ThreadPoolExecutor(2) as pool:
        return [r for group in pool.map(measure,PES) for r in group]


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('output',type=Path)
    args=parser.parse_args()
    (ROOT/'tmp').mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(dir=ROOT/'tmp') as d:
        results=benchmark(Path(d))
    with args.output.open('w') as f:
        writer=csv.DictWriter(f,results[0].keys(),lineterminator='\n')
        writer.writeheader()
        writer.writerows(results)
