"""Time full Ising cooling runs and MMIO replay of the first tiled sweep."""
import argparse
import csv
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from statistics import mean

import ising
import tang138k
import tile_ising
from ple.compiler.tile import replicate
from sv2rust import Model, elaborate


def cooling(work, exe, shape):
    height, width, dwell = shape
    (case, module, rows, expected, warmup), runs = ising.prepare(work, *shape)
    base = Model(module)
    energy_port = list(base.outputs).index('energy')
    fixture = case, module, base, rows, expected, warmup
    results = []
    for pe in (8, 1):
        times = []
        measurement = tang138k.run(fixture, exe, pe, collect_ns=times)
        info = dict(matrix=case.name, active_pe=pe, sweeps=8*dwell,
                    status=measurement['reason'] or 'PASS')
        if measurement['backend'] == 'unsupported':
            results.append(info)
            continue
        for kind, (start, enabled) in runs.items():
            intervals = [times[t] for t in enabled]
            energy = [expected[t*len(base.outputs) + energy_port] for t in (start, *enabled)]
            energy = [(v ^ 0x80000000) - 0x80000000 for v in energy]
            results.append(dict(info, coupling=kind, code_rows=measurement['code_rows'],
                                install_us=measurement['install_us'], half_sweeps=len(enabled),
                                min_us=min(intervals)/1000, mean_us=mean(intervals)/1000,
                                max_us=max(intervals)/1000, sweeps_per_s=round(5e8/mean(intervals), 6),
                                start_to_done_ms=sum(times[start:enabled[-1]+1])/1e6,
                                initial=energy[0], best=min(energy), final=energy[-1]))
    return results


def neighbors(state, n, r, c):
    i = n*r + c
    packed = 0
    # E, W, S, N. Bonds belong to the western or northern site.
    for bit, (present, j, owner, sign) in enumerate((
            (c+1 < n, i+1, i, 17), (c > 0, i-1, i-1, 17),
            (r+1 < n, i+n, i, 18), (r > 0, i-n, i-n, 18))):
        if present:
            packed |= (16 | ((state[j] ^ (state[owner] >> sign)) & 1)) << bit
    return packed


def tiled(work, exe, n):
    case = work / f'tile_{n}x{n}'
    case.mkdir()
    commands = tile_ising.stimulus(n, n, 64, 1, False)
    snapshots = list(ising.oracle(commands, n, n, 64, include_state=True))
    if n <= 64:
        expected = [word for out, state in snapshots for word in (*tile_ising.pack(out), *state)]
        tile_ising.check_sv(case, n, n, 64, commands, expected, 300)
    module = elaborate(ising.SOURCE.with_name('tile_site.sv'), 'tile_site', {}, case, flatten=True)
    netlist = replicate(module, 8, tile_ising.CONFIG)
    model = Model(netlist)
    rows, expected = [], []
    for phase in (0, 1):
        outputs, old = snapshots[phase+1]
        new = snapshots[phase+2][1]
        thresholds = ising.THRESHOLDS[outputs['temperature_level']]
        # Replay the 4x4 tile order of tile.rs. Each call updates exactly eight sites.
        for y in range(0, n, 4):
            for x in range(0, n, 4):
                row = dict(s_threshold_1_to_4=int.from_bytes(bytes(thresholds[:4]), 'little'),
                           s_threshold_5=thresholds[4])
                sites = [(r, c) for r in range(y, y+4) for c in range(x, x+4) if (r+c)%2 == phase]
                for lane, (r, c) in enumerate(sites):
                    row[f'l{lane}_old'] = old[r*n+c]
                    row[f'l{lane}_neighbors'] = neighbors(old, n, r, c)
                    expected.append(new[r*n+c])
                rows.append(row)
    if len(expected) != n*n or list(model.outputs) != [f'l{i}_next_state' for i in range(8)]:
        raise ValueError('Incomplete tiled sweep or unexpected output order')
    times = []
    result = tang138k.run((case, netlist, model, rows, expected, 0), exe, 8, collect_ns=times)
    if len(times) != len(rows):
        raise ValueError(f'Incomplete sweep: {result}')
    return dict(matrix=f'{n}x{n}', code_rows=result['code_rows'], calls=len(rows),
                verified_sites=len(expected), install_us=result['install_us'],
                phase_a_us=sum(times[:len(rows)//2])/1000, phase_b_us=sum(times[len(rows)//2:])/1000,
                replay_ms=sum(times)/1e6, reference='SV+Python' if n <= 64 else 'Python')


def save(path, rows):
    with path.open('x', newline='') as out:
        writer = csv.DictWriter(out, fieldnames=list(dict.fromkeys(k for r in rows for k in r)),
                                lineterminator='\n')
        writer.writeheader()
        writer.writerows(rows)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--work', type=Path, required=True)
    parser.add_argument('--exe', type=Path, required=True)
    parser.add_argument('--jobs', type=int, default=6)
    args = parser.parse_args()
    work, exe = args.work.resolve(), args.exe.resolve()
    work.mkdir(parents=True)
    with ThreadPoolExecutor(args.jobs) as pool:
        tiles = [pool.submit(tiled, work, exe, n) for n, _ in reversed(tile_ising.SIZES)]
        runs = [pool.submit(cooling, work, exe, s)
                for s in [(4, 4, 64), (3, 5, 4), (1, 1, 1), (8, 8, 64)]]
        save(work/'cooling.csv', [row for run in runs for row in run.result()])
        save(work/'tiles.csv', [tile.result() for tile in reversed(tiles)])
