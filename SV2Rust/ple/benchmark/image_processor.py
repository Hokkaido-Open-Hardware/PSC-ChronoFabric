"""Measure the default four-lane image_processor on CPU_V1 and PLE."""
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

RTL = ROOT / 'user_rtl/image_processor/image_processor.sv'
TICKS = 4096
WARMUP = 256
PES = (1, 2, 4, 8)
PORTS = ['rst', 'en', 'in_valid', 'threshold', 'gain', 'mode',
         'x0', 'x1', 'x2', 'x3']
WRAPPER = """
module image_ports(input clk, rst, en, input [3:0] in_valid,
 input [7:0] threshold, gain, input [1:0] mode,
 input [23:0] x0,x1,x2,x3, output [3:0] out_valid,
 output [23:0] y0,y1,y2,y3);
 image_processor dut(.clk(clk),.rst(rst),.en(en),.in_valid(in_valid),
 .threshold(threshold),.gain(gain),.mode(mode),.rgb_in({x3,x2,x1,x0}),
 .out_valid(out_valid),.rgb_out({y3,y2,y1,y0}));
endmodule
"""
ORACLE = """
module tb;
 reg clk=0,rst,en; reg [3:0] valid; reg [7:0] threshold,gain;
 reg [1:0] mode; reg [95:0] rgb; wire [3:0] ov; wire [95:0] result;
 image_processor dut(clk,rst,en,valid,rgb,threshold,gain,mode,ov,result);
 integer f,n;
 initial begin
   f=$fopen("vectors.hex","r");
   while ($fscanf(f,"%h %h %h %h %h %h %h",rst,en,valid,threshold,gain,mode,rgb)==7) begin
     #1 clk=1; #1;
     $display("%h %h %h %h %h",ov,result[23:0],result[47:24],result[71:48],result[95:72]);
     clk=0;
   end
 end
endmodule
"""


def vectors():
    state = 473
    for i in range(TICKS):
        pixels = []
        for _ in range(4):
            state = (1664525 * state + 1013904223) & 0xffffffff
            pixels.append(state >> 8)
        testing = i < WARMUP - 4
        yield [int(i in (0, 109)), int(not testing or i % 7 != 4),
               state >> 28 if testing else 15, (state >> 8) & 255,
               (state >> 16) & 255, i % 4, *pixels]


def firmware(rows, ple):
    source = (BENCH / 'firmware.rs').read_text()
    source = source.replace('stimulus: u32, rst: u32', 'v: &[u32;10], out: &mut [u32;5]')
    fields = ','.join(f'p_{name}:v[{i}]' for i, name in enumerate(PORTS))
    source = source.replace('p_stimulus: stimulus, p_rst: rst', fields)
    source = source.replace('circuit.get_outputs().p_result',
        'let o=circuit.get_outputs(); *out=[o.p_out_valid,o.p_y0,o.p_y1,o.p_y2,o.p_y3]; 0')
    if ple:
        source = source.replace('Circuit::default()', 'unsafe {Circuit::attach()}')
    start = source.index('        for i in 0..33')
    end = source.index('        core::ptr::write_volatile(0x100004', start)
    source = source[:start] + """
        for v in VECTORS.iter() {
            let mut out=[0;5];
            measure((&mut circuit as *mut Circuit).cast(),v,&mut out);
            for word in out {core::ptr::write_volatile(0x100000 as *mut u32,word);}
        }
""" + source[end:]
    return source.replace('let mut stimulus = 1u32;',
                          f'static VECTORS:[[u32;10];{len(rows)}]={rows};')


def benchmark(work, rtl_dir=None):
    (work/'ports.v').write_text(WRAPPER)
    with (work/'design.v').open('w') as out:
        sp.run(['sv2v', '--top=image_ports', RTL, work/'ports.v'], stdout=out, check=True)
    scalar = convert(work, 'image_ports')
    module = json.loads((work/'net.json').read_text())['modules']['image_ports']
    ple = PleModel(module, code_depth=8192)
    if ple.fallback:
        raise ValueError(ple.fallback)
    depth = max(512, 1 << (len(ple.code)-1).bit_length())
    rows = list(vectors())
    with (work/'vectors.hex').open('w') as f:
        for row in rows:
            rgb = sum(v << (24*i) for i,v in enumerate(row[6:]))
            print(*(f'{v:x}' for v in [*row[:6], rgb]), file=f)
    (work/'tb.sv').write_text(ORACLE)
    sp.run(['iverilog','-g2012','-s','tb','-o','ref',RTL,'tb.sv'], cwd=work, check=True)
    expected = [int(w,16) for w in sp.check_output(['vvp','ref'],cwd=work,text=True).split()]
    assert len(expected) == 5*TICKS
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
                first = next((i//5 for i,(a,b) in enumerate(zip(actual,expected)) if a!=b),len(actual)//5)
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
                Mpixel_s_at_1GHz=4000/mean,code_words=len(ple.code) if mode=='PLE' else 0,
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
