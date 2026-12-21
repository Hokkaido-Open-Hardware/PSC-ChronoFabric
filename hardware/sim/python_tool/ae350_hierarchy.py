"""Compare the legacy and split instruction/L2 paths on identical chip traces."""
import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import os
import re
import subprocess
from statistics import mean
import ae350_cache_bench as b

def simulate(work, cfg):
    pe, rows, kib = cfg
    d = work / f'{pe}-{rows}-{kib}'
    d.mkdir(exist_ok=True)
    flags = f'-DAE350_CACHE_PROFILE -DAE350_HIERARCHY -GPES={pe} -GL1={rows} -GKIB={kib}'
    with (d/'build.log').open('w') as log:
        subprocess.run(['make','-C','hardware/sim','-f','makefiles/Makefile.tang138k.cpu',
                        'build_AE350_SV',f'TEST_BUILD_ROOT={d}',f'AE350_BENCH_FLAGS={flags}'],
                       stdout=log, stderr=subprocess.STDOUT, check=True)
    exe = re.search(r'^BENCH_EXE=(.+)$',(d/'build.log').read_text(),re.M)[1]
    for case in b.CASES:
        trace = work/case/f'{pe}.txt'
        with (d/(case+'.log')).open('w') as log:
            subprocess.run([exe,'+audit',f'+trace={trace}'],cwd=d,stdout=log,stderr=subprocess.STDOUT,check=True)
    print('PASS',cfg,flush=True)

def summarize(work,configs):
    raw, totals, host = [], [], []
    fields = ('hits fills temp_serial peak_alu forwarding active'.split() +
              [f'phase{i}' for i in range(47)] + [f'{n}{i}' for n in ('alu','used') for i in range(8)])
    for pe,rows,kib in configs:
        for case in b.CASES:
            path = work/f'{pe}-{rows}-{kib}'/(case+'.log')
            config = dict(pe=pe,rows=rows,kib=kib,case=case)
            n=int((work/case/f'{pe}.txt').read_text().splitlines()[0])
            data=b.parse(path,n)
            for line in path.read_text().splitlines():
                if line.startswith(('CORE80 ', 'CORE800 ')):
                    mhz = int(line.split()[0][4:])
                    i, edges = map(int, line.split()[1:])
                    if i >= 0:
                        data[i]['core_edges'] = edges
                if line.startswith('DETAIL '):
                    i,*values=map(int,line.split()[1:])
                    data[i].update(zip(fields,values,strict=True))
                if line.startswith('HOST '):
                    host.append(config|dict(zip(('tick','offset','count','ns'),map(int,line.split()[1:]),strict=True)))
            for row in data:
                assert abs(row['core_edges']*1000 - row['ns']*mhz) < 1000
                row['core_mhz'] = mhz
                assert row['busy']==sum(row[f'phase{i}'] for i in range(47))
                assert row['active']==sum(row[f'alu{i}'] for i in range(8))
                raw.append(config|row)
            if case=='SNNPLE':
                data=data[8:]  # wrap prepass excluded
            avg={k:mean(r[k] for r in data) for k in data[0] if k!='tick'}
            totals.append(config | dict(samples=len(data),hz=1e9/avg['ns']) | avg)
    for name,table in [('summary',totals),('ticks',raw),('host',host)]:
        b.save(work/(name+'.csv'),table)

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--work',type=Path,required=True)
    p.add_argument('--jobs',type=int,default=3)
    p.add_argument('--summary-only',action='store_true')
    args=p.parse_args()
    work=args.work.resolve()
    os.chdir(b.ROOT)
    configs=[(pe,l,k) for pe in (8,4,2,1) for l,k in ((512,256),(256,256),(128,256),(0,64),(128,64),(0,256),(128,128))]
    if not args.summary_only:
        work.mkdir(parents=True,exist_ok=True)
        b.traces(work)
        with ThreadPoolExecutor(args.jobs) as pool:
            list(pool.map(lambda c:simulate(work,c),configs))
    summarize(work,configs)
