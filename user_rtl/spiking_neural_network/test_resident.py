"""Replay the resident SNNPLE kernel transactions on the Tang chip bus bench."""
import argparse
import csv
from pathlib import Path
import subprocess
import evaluate_tang138k as a
from evaluate_stream import Case


def generate(work, installed):
    work.mkdir(parents=True, exist_ok=True)
    model = a.compile_model(a.TILE, a.TILE.stem, {}, mode='PLE', ple_lanes=8, ple_code_depth=1024)
    case = Case('resident', options=0x5d)
    drives, _ = a.prepare_reference(work, 100_000, case, sweeps=8)
    a.write_traces(work, model, 100_000, case, drives)
    lines = (work/'mmio.txt').read_text().splitlines()
    boot = installed.read_text().splitlines()
    setup = boot[2:2+int(boot[1])]
    code = lines[4:int(lines[1])-1]
    assert code and code == [op for op in setup if op.startswith('1 44 ')][-len(code):]
    launch = iter(lines[2+int(lines[1]):])
    with (work/'resident.txt').open('w') as f:
        print(len(drives), len(setup), *setup, sep='\n', file=f)
        for _ in drives:
            count = int(next(launch))
            print(count+1, '0 184 534e4e31 ffffffff', *(next(launch) for _ in range(count)),
                  sep='\n', file=f)


def measurements(text):
    lines = text.splitlines()
    if 'PASS ticks=8' not in lines:
        raise ValueError('Incomplete sweep test')

    def entries(label):
        return [list(map(int, line.split()[1:])) for line in lines if line.startswith(label + ' ')]

    fields = ('busy active fetch retired stalls l1_hit l1_miss alu_clk l2_hit l2_miss '
              'ddr_rd ddr_wr defer mmio_clk mmio_ops').split()
    stats = {(t, stage): data for t, stage, *data in entries('STATS')}
    samples = {t: values for t, *values in entries('SAMPLE')}
    complete = {t: (rd, wr) for t, rd, wr in entries('WINDOW_DDR')}
    mhz = 800 if entries('CORE800') else 80
    updates = dict(entries(f'CORE{mhz}'))
    reads = dict(entries(f'READ{mhz}'))
    for t in range(8):
        ns, busy, fetch, fills, writes = samples[t]
        start, stop = stats[t-1, 1], stats[t, 0]
        assert stop[-1] == start[-1] == stats[t, 1][-1]
        delta = [(b-a) & 0xffffffff for a, b in zip(start[:-1], stop[:-1], strict=True)]
        row = dict(zip(fields, delta, strict=True))
        assert busy == row['busy'] and fetch == row['fetch']
        assert row['retired'] == 3125*97
        assert (row['ddr_rd'], row['ddr_wr']) == (fills, writes)
        assert tuple((stats[t, 1][i]-start[i]) & 0xffffffff for i in (10, 11)) == complete[t]
        assert updates and reads, 'Missing CORE_CLK edge counts'
        assert abs(updates[t]*1000 - ns*mhz) < 1000
        assert abs(reads[t]*1000 - dict(entries('READBACK'))[t]*mhz) < 1000
        yield dict(core_mhz=mhz, rows=stop[-1] >> 16, kib=stop[-1] & 65535, sweep=t+1,
                   core_update=updates[t], core_readback=reads[t], **row,
                   e2e_rd=complete[t][0], e2e_wr=complete[t][1])


def save(path, data):
    with path.open('w', newline='') as f:
        writer = csv.DictWriter(f, fieldnames=list(data[0]), lineterminator='\n')
        writer.writeheader()
        writer.writerows(data)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--work', type=Path, required=True)
    parser.add_argument('--installed', type=Path, required=True, help='SNNPLE.txt from build_pscos.py')
    parser.add_argument('--exe', type=Path, required=True)
    args = parser.parse_args()
    generate(args.work, args.installed)
    result = subprocess.run([args.exe.resolve(), '+trace=resident.txt', '+stream=states.txt',
                    '+window', '+kernel', '+audit'], cwd=args.work, text=True, stdout=subprocess.PIPE)
    print(result.stdout, end='')
    result.check_returncode()
    save(args.work/'resident.csv', list(measurements(result.stdout)))
