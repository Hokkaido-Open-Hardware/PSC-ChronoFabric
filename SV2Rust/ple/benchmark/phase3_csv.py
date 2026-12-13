"""Publish measured rows only after checking each native PLE state verdict."""
import argparse
import csv
import json
from pathlib import Path
from phase3 import CASES, PES, TICKS

NAMES = dict(zip(CASES, ['98','1,010','3,632','3,746','10,016','約20,000','約50,000','100,304',
                          'UART TX/RX','SPI','FIFO','SV2Rust/practical/cpu.sv (RV32I)']))


def collect(work):
    result=[]
    for case in CASES:
        rows=json.loads((work/f'case_{case}/rows.json').read_text())
        assert [(r['mode'],r['PE']) for r in rows]==[
            ('RV32IM',0),('RV32_V1_ACCEL',0),*(('PLE',p) for p in PES)]
        rv,mode_d=[r['cpu_avg'] for r in rows[:2]]
        for r in rows:
            r['circuit']=NAMES[case]
            if r['mode']=='RV32_V1_ACCEL':
                r['mode']='Mode D'
            if 'cpu_avg' in r:
                assert r['ticks']==TICKS
                if r['mode']=='PLE':
                    verdict=(work/f"wave_{case}_{r['PE']}/check.log").read_text()
                    assert f"PASS {case} {r['PE']} " in verdict and '8195 snapshots' in verdict
                    r['state_snapshots']=8195
                r.update(status='合格',virtual_kHz_1GHz=1e6/r['cpu_avg'],
                         speedup_RV32IM=rv/r['cpu_avg'],speedup_Mode_D=mode_d/r['cpu_avg'])
            else:
                r['status']='未測定（'+r['status']+'）'
            result.append(r)
    return result


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('work',type=Path)
    parser.add_argument('csv',type=Path)
    args=parser.parse_args()
    rows=collect(args.work)
    keys=list(dict.fromkeys(k for r in rows for k in r))
    order=['circuit','case','mode','PE','status']
    fields=order+[k for k in keys if k not in order]
    with args.csv.open('w',newline='') as out:
        writer=csv.DictWriter(out,fieldnames=fields,lineterminator='\n')
        writer.writeheader()
        for row in rows:
            writer.writerow({k:(round(row[k],6) if isinstance(row.get(k),float) else row[k])
                              if row.get(k) is not None else ('未測定' if row['status']!='合格' else '対象外')
                              for k in fields})
