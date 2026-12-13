"""CPU_V1 retirement-window measurements with a 4096-edge original RTL oracle."""
import argparse
import json
import re
import shutil
import statistics
import tempfile
import subprocess as sp
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from run import fixture, build_image
from sim import ROOT, simulator

CASES = '1 9 32 33 88 176 440 880 uart spi fifo cpu'.split()
PES = (1, 2, 4, 8)
TICKS = 4096


def samples(log, name):
    return [list(map(int, line.split())) for line in re.findall('^'+name+' (.+)$',log,re.M)]


def simulate(sim,d,extra=()):
    nm = sp.check_output(['riscv64-unknown-elf-nm','fw'],cwd=d,text=True)
    def symbol(name):
        return re.search(r'^(\w+) T '+name+'$',nm,re.M)[1]
    cmd = [sim,'+IMAGE=fw.mem','+BEGIN='+symbol('tick_begin'),'+END='+symbol('tick_end'),
           '+MAX_CYCLES=1000000000',*extra]
    return sp.check_output(cmd,cwd=d,text=True)


def verify_ports(sim,d,model):
    # Diagnostic firmware exposes every port before the checksum fold.
    oracle=d.parent/'expected-ports.hex'
    expected=[int(x,16) for x in oracle.read_text().split()]
    fw=(d/'firmware.rs').read_text()
    marker='let o=circuit.get_outputs();'
    assert fw.count(marker)==1
    stores=''.join(f'unsafe {{core::ptr::write_volatile(0x100000 as *mut u32,o.p_{p});}}'
                   for p in sorted(model.outputs))
    with tempfile.TemporaryDirectory(dir=d) as temp:
        check=Path(temp)
        shutil.copyfile(d/'circuit.rs',check/'circuit.rs')
        (check/'firmware.rs').write_text(fw.replace(marker,marker+stores))
        build_image(check,check/'firmware.rs')
        log=simulate(sim,check)
    # Each tick also emits the regular benchmark checksum after all port values.
    ports=len(model.outputs)
    values=[int(x,16) for x in re.findall(r'^OUT (\w+)',log,re.M)]
    assert len(values)==(ports+1)*TICKS
    if [v for i,v in enumerate(values) if i%(ports+1)!=ports]!=expected:
        raise ValueError(f'{d}: individual outputs differ')
    print(d.parent.name,d.name,'all ports PASS',flush=True)


def measure(sim, d, ref, case, mode, pes, model):
    log = simulate(sim,d)
    (d/f'trace{pes}.log').write_text(log)
    actual = [int(x,16) for x in re.findall(r'^OUT (\w+)',log,re.M)]
    if len(ref)!=TICKS or actual!=ref:
        raise ValueError(f'{case}/{mode}/{pes}: mismatched output or length {len(actual)}/{len(ref)}')
    windows, counters, profile = (samples(log,k) for k in ('TICK','PLE','PROFILE'))
    assert len(windows)==len(counters)==len(profile)==TICKS
    cycles, retired = zip(*windows[1:])
    busy = [b[1]-a[1] for a,b in zip(counters,counters[1:])]
    prof=list(zip(*profile[1:]))
    mean=statistics.mean
    row=dict(case=case,mode=mode,PE=pes if mode=='PLE' else 0,ticks=TICKS,
             cpu_min=min(cycles),cpu_avg=mean(cycles),cpu_max=max(cycles),cpu_instructions=mean(retired),
             cpu_issue_stall=mean(prof[6]),cpu_data_requests=mean(prof[7]),reset_cpu=windows[0][0])
    if mode=='PLE':
        assert all(sum(p[13:])==b[2]-a[2] for p,a,b in zip(profile[1:],counters,counters[1:]))
        row.update(ple_min=min(busy),ple_avg=mean(busy),ple_max=max(busy),ple_instructions=mean(prof[1]),
                   pe_util_percent='/'.join(f'{100*sum(c)/sum(busy):.3f}' for c in prof[13:]),
                   peak_parallel=max(prof[8]),bank_wait=mean(prof[9]),result_wait=mean(prof[10]),
                   command_to_result=mean(prof[11]),fetch_prefetch=mean(prof[12]),
                   vector_II=max(c[8] for c in counters[1:]) or None,
                   commands=mean(c[4] for c in counters[1:]),
                   boot_to_begin=counters[0][0]-windows[0][0],state_access=(counters[-1][3]-counters[0][3])/(TICKS-1),
                   mmio_cycles=mean(prof[2]),mmio_wait=mean(prof[3]),start_cycles=mean(prof[4]),
                   after_end_cycles=mean(prof[5]),host_overhead=mean(cycles)-mean(busy),
                   code_transfer_cycles=profile[0][0],code_bytes=len(model.code)*8,
                   state_bytes_2banks=model.words*8,spill_rows=0 if model.seeds else model.ram_words-model.words,
                   code_depth=8192 if case=='cpu' else 512)
    return row


def case_run(args):
    case, work = args
    folder=work/f'case_{case}'
    folder.mkdir(parents=True,exist_ok=True)
    factory,fw,ref=fixture(folder,case,TICKS,8192 if case=='cpu' else 512)
    rows=[]
    for mode in ('RV32IM','RV32_V1_ACCEL','PLE'):
        model=factory(mode)
        if getattr(model,'fallback',''):
            rows.extend(dict(case=case,mode=mode,PE=p,status=model.fallback) for p in PES)
            continue
        d=folder/mode
        d.mkdir(exist_ok=True)
        (d/'circuit.rs').write_text(model.rust())
        (d/'firmware.rs').write_text(fw.replace('Circuit::default()','unsafe { Circuit::attach() }') if mode=='PLE' else fw)
        build_image(d,d/'firmware.rs')
        if mode!='PLE' and not case.isdigit() and len(model.outputs)>1:
            verify_ports(work/'p1/obj/Vv1_tb',d,model)
        for p in PES if mode=='PLE' else (1,):
            simdir=f'wide{p}' if case=='cpu' and mode=='PLE' else f'p{p}'
            rows.append(measure(work/simdir/'obj/Vv1_tb',d,ref,case,mode,p,model))
            print(case,mode,p,rows[-1]['cpu_avg'],flush=True)
    (folder/'rows.json').write_text(json.dumps(rows))


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('work',type=Path)
    parser.add_argument('--case',choices=CASES,action='append')
    parser.add_argument('--reuse-sim',action='store_true')
    args=parser.parse_args()
    work=args.work.resolve()
    with ThreadPoolExecutor(4) as pool:
        if not args.reuse_sim:
            list(pool.map(lambda p: simulator(work/f'p{p}',p,True),PES))
        if not args.reuse_sim and ('cpu' in (args.case or CASES)):
            list(pool.map(lambda p: simulator(work/f'wide{p}',p,True,8192),PES))
        list(pool.map(case_run,[(case,work) for case in args.case or CASES]))
