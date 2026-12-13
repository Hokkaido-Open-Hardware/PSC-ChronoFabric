"""Compare every output and every active state word with original RTL at each tick."""
from concurrent.futures import ThreadPoolExecutor
import argparse
import json
import os
from pathlib import Path
import subprocess as sp
from run import ROOT, sources, convert, practical as pr, PleModel
from sv2rust import compile_model

CASES = '1 9 32 33 88 176 440 880 uart spi fifo cpu'.split()


def check(base, case, pes, vliw=False):
    d=base/f'wave_{case}_{pes}'
    d.mkdir(parents=True,exist_ok=True)
    if case.isdigit():
        n=int(case)
        original=[ROOT/'user_rtl/benchmark/benchmark.sv']
        m=compile_model(original[0],'benchmark',{'LANES':n},'PLE','D')
        decl=f"""
        bit clk, rst; reg [31:0] stimulus=1; wire [15:0] result;
        benchmark #(.LANES({n})) ref_dut(.clk,.rst,.stimulus(stimulus[15:0]),.result);
        wire [15:0] q[0:{2*m.words-1}];
        for(genvar g=0;g<{n};g++) assign q[g]=ref_dut.lane[g].q;
        if ({n}%2) assign q[{n}]=0;
        for(genvar j=0;j<{m.words};j++) assign expected[j]={{q[2*j+1],q[2*j]}};
        """
        initial=''
        prepare='clk=0;rst=i%4096==0;stimulus=stimulus*1664525+1013904223;#1;'
        edge='clk=1;'
    else:
        if case=='image':
            from image_processor import RTL, WRAPPER, vectors
            top='image_ports'
            (d/'ports.v').write_text(WRAPPER)
            original=[RTL,d/'ports.v']
            with (d/'design.v').open('w') as out:
                sp.run(['sv2v','--top=image_ports',*original],stdout=out,check=True)
        elif case=='wide_arithmetic':
            top=case
            source=Path(__file__).with_name('wide_arithmetic.sv')
            original=[source]
            (d/'design.v').write_text(source.read_text())
        else:
            top,_,original=sources(case,d)
        convert(d,top)
        module=json.loads((d/'net.json').read_text())['modules'][top]
        m=PleModel(module,lanes=pes if vliw else 0,code_depth=16384 if vliw else 8192 if case=='cpu' else 1024 if case=='image' else 512)
        assert not m.fallback
        names=module['netnames']
        public={k:v for k,v in names.items() if '$' not in k}
        bit_names={}
        for k,v in sorted(public.items(),key=lambda kv:(len(kv[1]['bits']),len(kv[0]))):
            for idx,bit in enumerate(v['bits']):
                offset=v.get('offset',0)
                select=offset+(len(v['bits'])-1-idx if v.get('upto',0) else idx)
                bit_names.setdefault(bit, f'ref_dut.{k}' + (f'[{select}]' if len(v['bits'])>1 else ''))
        decl=f"bit clock, reset_n; reg [31:0] stim, vector[0:4095]; wire [31:0] {','.join(m.outputs)}; {top} ref_dut(.*);\n"
        if case=='image':
            decl="bit clk; reg [319:0] vector[0:4095];\n"
            for name,port in module['ports'].items():
                if name!='clk':
                    kind='reg' if port['direction']=='input' else 'wire'
                    decl+=f"{kind} [{len(port['bits'])-1}:0] {name};\n"
            decl+="image_ports ref_dut(.*);\n"
        for j,(q,_) in enumerate(m.regs.values()):
            exact=next((k for k,v in public.items() if v['bits']==q),None)
            bits='ref_dut.'+exact if exact else '{'+','.join(bit_names[b] for b in reversed(q))+'}'
            decl+=f'assign expected[{j}]={bits};\n'
        if case=='image':
            from image_processor import PORTS
            (d/'stim.hex').write_text(''.join(''.join(f'{v:08x}' for v in reversed(row))+'\n' for row in vectors()))
            initial='$readmemh("stim.hex",vector);'
            prepare='clk=0;'+''.join(f'{name}=vector[i%4096][{32*k}+:32];' for k,name in enumerate(PORTS))+'#1;'
            edge='clk=1;'
        else:
            (d/'stim.hex').write_text(''.join(f'{v:08x}\n' for v in pr['stimuli'](case)))
            initial='$readmemh("stim.hex",vector); reset_n=1;'
            prepare='clock=0;reset_n=i%4096!=0;stim=vector[i%4096];#1;'
            edge='clock=1;'
    assert not m.fallback
    inputs=' '.join(f'write_reg(28,{v});' for v in m.input_order)
    async_cmd='' if m.async_pc is None else f'if(!reset_n) write_reg(20,{m.async_pc});'
    eval_cmd='' if m.eval_pc is None else f'write_reg(20,{m.eval_pc});'
    outputs='\n'.join(f'write_reg(32,{j});compare(36,{name},{j});' for j,name in enumerate(m.outputs))
    (d/'program.hex').write_text(''.join(f'{w:016x}\n' for w in m.code))
    (d/'seed.hex').write_text(''.join(f'{w:08x}\n' for w in (m.seeds or [0]*m.words)))
    sv=f"""module wave;
    bit pclk, preset, valid,wr; always #1 pclk=!pclk;
    reg [7:0] addr; reg [31:0] wdata; wire ready; wire [31:0] rdata;
    ple #(.PE_COUNT({pes}),.CODE_DEPTH({16384 if vliw else 8192 if case=="cpu" else 1024 if case=="image" else 512})) engine(.clock(pclk),.reset_n(preset),.*);
    wire [31:0] expected[0:{m.words-1}];
    {decl}
    reg [63:0] code[0:{len(m.code)-1}]; reg [31:0] seeds[0:{m.words-1}];
    integer i;
    task write_reg(input [7:0] off,input [31:0] value);
        @(negedge pclk);addr=off;wdata=value;valid=1;wr=1;
        @(posedge pclk);while(!ready) @(posedge pclk);
        @(negedge pclk);valid=0;wr=0;
    endtask
    task compare(input [7:0] off,input [31:0] value,input integer idx);
        @(negedge pclk);addr=off;valid=1;wr=0;
        @(posedge pclk);while(!ready) @(posedge pclk);
        if(rdata!==value) $fatal(1,"tick=%d addr=%d index=%d PLE=%h original=%h",i,off,idx,rdata,value);
        @(negedge pclk);valid=0;
    endtask
    task observe;
        {eval_cmd} {outputs}
        for(int j=0;j<{m.words};j++) begin write_reg(48,j);compare(52,expected[j],j);end
    endtask
    initial begin
        {initial}
        $readmemh("program.hex",code);$readmemh("seed.hex",seeds);
        repeat(2) @(negedge pclk);preset=1;
        write_reg(12,1);write_reg(40,{2147483648 if m.lanes else 0});
        for(int j=0;j<{len(m.code)};j++) begin write_reg(44,code[j][31:0]);write_reg(44,code[j][63:32]);end
        write_reg(48,0);for(int j=0;j<{m.words};j++) write_reg(52,0);
        write_reg(48,0);for(int j=0;j<{m.words};j++) write_reg(80,seeds[j]);
        for(i=0;i<4098;i++) begin
            {prepare}
            write_reg(24,0);{inputs} {async_cmd}
            if(i!=0) observe();
            {edge} #1;write_reg(20,0);observe();
        end
        if(engine.error!=0 || engine.ticks!=4098) $fatal;
        $display("PASS {case} {pes} {m.words} words 8195 snapshots");$finish;
    end endmodule"""
    (d/'wave.sv').write_text(sv)
    files=sorted((ROOT/'hardware/rtl/accelerator/ple/src').glob('*.sv'))
    with (d/'compile.log').open('w') as log:
        sp.run(['verilator','--binary','--timing','-j','2','-Wno-fatal','--top-module','wave',
                *original,*files,'wave.sv'],cwd=d,env=dict(os.environ,CCACHE_DIR=str(d/'ccache')),
               stdout=log,stderr=sp.STDOUT,check=True)
    with (d/'check.log').open('w') as out:
        sp.run(['obj_dir/Vwave'],cwd=d,stdout=out,stderr=sp.STDOUT,check=True)
    print((d/'check.log').read_text().splitlines()[0],flush=True)


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('work',type=Path)
    parser.add_argument('--vliw',action='store_true')
    parser.add_argument('--case',action='append',choices=[*CASES,'wide_arithmetic','image'])
    args=parser.parse_args()
    with ThreadPoolExecutor(6) as pool:
        jobs=[pool.submit(check,args.work.resolve(),case,p,args.vliw) for case in args.case or CASES for p in (1,2,4,8)]
        for job in jobs:
            job.result()
