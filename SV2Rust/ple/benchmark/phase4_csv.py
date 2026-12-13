"""Combine the archived Phase 3 measurements with verified Phase 4A traces."""
import csv
import json
import sys
from pathlib import Path
from phase3 import samples, PES, TICKS
from sim import ROOT

CASES = 'image uart spi fifo cpu 88 176 440 880'.split()
COUNTERS = 'fetch exec issued retired stalls raw memory vector flush active'.split()


def metrics(folder, pe, start, busy, new):
    trace = (folder/f'PLE/trace{pe}.log').read_text()
    profiles = samples(trace, 'PROFILE')[start:]
    assert len(profiles) == TICKS-start
    lanes = list(zip(*profiles))[13:]
    active = [sum(values)/len(profiles) for values in lanes]
    issued = sum(row[1] for row in profiles)/len(profiles)
    if new:
        pipe = samples(trace, 'PIPE')
        assert len(pipe) == TICKS
        counts = [(b-a)/(TICKS-start) for a,b in zip(pipe[start-1],pipe[-1])]
        assert counts[2] == counts[3] == issued and counts[9] == sum(active)
        assert counts[1]+counts[6]+2*counts[8] == busy
    else:
        counts = serial(busy, issued, sum(active), False)
    return counts, '/'.join(f'{100*a/busy:.4f}' for a in active)


def serial(busy, issued, active, chain):
    execution = busy-2*issued
    return [issued,execution,issued,issued,execution-issued,0,0,
            execution-1 if chain else 0,0,active]


def collect(work):
    with (ROOT/'report/20261214_PSC_Logic_Engine_Benchmark.csv').open() as f:
        archive = {(r['case'],int(r['PE'])):r for r in csv.DictReader(f) if r['mode']=='PLE'}
    for case in CASES:
        image = case=='image'
        start = 256 if image else 1
        folder = work/'new'/f'case_{case}'
        rows = json.loads((folder/'rows.json').read_text())
        if image:
            old_folder = work/'before'/folder.name
            old_rows = json.loads((old_folder/'rows.json').read_text())
            assert old_rows[0]==rows[0]
        rv = rows[0]['mean_cycles' if image else 'cpu_avg']
        for pe in (0,*PES):
            if pe:
                verdict = (work/f'new/wave_{case}_{pe}/check.log').read_text()
                assert f'PASS {case} {pe} ' in verdict and '8195 snapshots' in verdict
            for mode in (['before','after'] if pe else ['RV32IM']):
                new = mode=='after'
                if mode=='before' and not image:
                    row = archive[case,pe]
                else:
                    source = old_rows if mode=='before' else rows
                    row = next(r for r in source if r['PE']==pe)
                keys = ['min_cycles','mean_cycles','max_cycles'] if image else ['cpu_min','cpu_avg','cpu_max']
                lo,avg,hi = [float(row[k]) for k in keys]
                if mode=='before':
                    baseline = avg
                result = dict(case=case,mode=mode,PE=pe,ticks=TICKS-start,
                              cpu_min=lo,cpu_avg=avg,cpu_max=hi,speedup_RV32IM=rv/avg,
                              speedup_before=baseline/avg if pe else '',MHz_1GHz=1000/avg,
                              Mpixel_s_1GHz=4000/avg if image else '')
                if pe:
                    busy = float(row['ple_busy_cycles' if image else 'ple_avg'])
                    if new or image:
                        counts,util = metrics(folder if new else old_folder,pe,start,busy,new)
                    else:
                        util = row['pe_util_percent']
                        active = sum(round(float(v)*busy/100) for v in util.split('/'))
                        counts = serial(busy,int(row['ple_instructions']),active,case.isdigit())
                    result.update(ple_cycles=busy,host_cycles=avg-busy,
                                  code_words=row['code_words'] if image else int(row['code_bytes'])//8,
                                  IPC=counts[2]/busy,PE_util_pct=util,**dict(zip(COUNTERS,counts)))
                    for key,value in [('raw',counts[5]),('memory',counts[6]),
                                      ('vector_hold',max(0,counts[7]-1)),
                                      ('pair_hold',counts[4]-counts[5]-counts[6]-max(0,counts[7]-1))]:
                        result[key+'_cycles']=value
                        result[key+'_pct_busy']=100*value/busy
                        result[key+'_pct_stalls']=100*value/counts[4] if counts[4] else 0
                yield result


if __name__=='__main__':
    records=list(collect(Path(sys.argv[1])))
    with Path(sys.argv[2]).open('x') as out:
        writer=csv.DictWriter(out,records[-1],lineterminator='\n')
        writer.writeheader()
        for record in records:
            writer.writerow({k:round(v,6) if isinstance(v,float) else v for k,v in record.items()})
