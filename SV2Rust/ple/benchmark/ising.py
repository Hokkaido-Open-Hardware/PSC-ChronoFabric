"""Verify and benchmark full Ising cooling sequences on CPU_V1."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from itertools import product
from math import exp
from pathlib import Path
from statistics import mean

from tune import ROOT, Model, build_simulator, elaborate, measure, parse_target, reference, samples

TOP = 'ising_anneal_matrix'
SOURCE = ROOT / 'user_rtl' / TOP / (TOP + '.sv')
TEMPERATURES = (0, 0.5, 0.75, 1, 1.5, 2, 3, 5)
THRESHOLDS = [[int(256 * exp(-2 * margin / t)) if t else 0 for margin in range(1, 6)]
              for t in TEMPERATURES]
TARGETS = tuple(map(parse_target, ('1:8', '8:64')))


def vectors(sites, dwell, ferromagnetic):
    rows = []
    runs = {}

    def add(**inputs):
        addr = len(rows) % (sites + 1)
        row = dict(rst=0, start=0, step_en=0, cfg_we=0, cfg_index=0, cfg_data=0,
                   read_index=0xffffffff if addr == sites else addr)
        rows.append(row | inputs)

    add(rst=1, start=1, cfg_we=1, cfg_data=15)
    for name in ('default', 'programmed'):
        if name == 'programmed':
            for site in range(sites):
                data = 0 if ferromagnetic else (((site + 1) % 4) << 2) | ((site // 2) % 4)
                add(cfg_we=1, cfg_index=site, cfg_data=data)
        add(cfg_we=1, cfg_index=sites, cfg_data=15, read_index=sites)
        add(cfg_we=1, cfg_index=0xffffffff, cfg_data=15)
        start = len(rows)
        add(start=1, step_en=1, cfg_we=1, cfg_data=6)
        enabled_ticks = []
        for enabled in range(16 * dwell):
            if enabled == 1 or enabled % 128 == 0:
                add(start=1, cfg_we=1, cfg_data=6)
            enabled_ticks.append(len(rows))
            add(step_en=1, cfg_we=int(enabled % 129 == 0), cfg_data=6)
        runs[name] = (start, enabled_ticks)
        for site in range(sites):
            add(step_en=1, read_index=site)
    if ferromagnetic:
        add(rst=1)
    else:
        # Also reset with a run in progress, after checking a fresh start.
        add(start=1)
        add(step_en=1)
        add(rst=1, step_en=1)
    return rows, runs


def initial_spin(state):
    return 1 if (state ^ (state >> 7) ^ (state >> 12)) & 1 else -1


def advance(state):
    feedback = ((state >> 15) ^ (state >> 13) ^ (state >> 12) ^ (state >> 10)) & 1
    return ((state << 1) | feedback) & 0xffff


def oracle(rows, height, width, dwell, *, include_state=False):
    """Evaluate the signed Hamiltonian on a graph of undirected bonds."""
    sites = height * width
    coords = list(product(range(height), range(width)))
    colors = [(r + c) % 2 for r, c in coords]
    bonds = [(i, i + offset, bit) for i, (r, c) in enumerate(coords)
             for exists, offset, bit in ((c + 1 < width, 1, 0), (r + 1 < height, width, 1))
             if exists]
    neighbors = [[] for _ in coords]
    for a, b, bit in bonds:
        neighbors[a].append((b, a, bit))
        neighbors[b].append((a, a, bit))
    limit = 16 * dwell
    steps = None
    for row in rows:
        if row['rst']:
            states = [((0xace1 ^ ((i + 1) * 0x9e37)) & 0xffff) or 1 for i in range(sites)]
            spins = list(map(initial_spin, states))
            cfg = [int((r + c) % 4 == 0) | (int((r + 2*c) % 5 == 0) << 1)
                   for r, c in coords]
            steps = None
        elif steps is None or steps == limit:
            if row['start']:
                spins = list(map(initial_spin, states))
                states = list(map(advance, states))
                steps = 0
            elif row['cfg_we'] and row['cfg_index'] < sites:
                cfg[row['cfg_index']] = row['cfg_data']
        elif row['step_en']:
            old = spins.copy()
            thresholds = THRESHOLDS[7 - steps // (2 * dwell)]
            for i, color in enumerate(colors):
                if color != steps % 2:
                    continue
                local = (0, 1, -1, 0)[cfg[i] >> 2]
                local += sum(old[j] * (-1 if cfg[a] & (1 << bit) else 1)
                             for j, a, bit in neighbors[i])
                margin = old[i] * local
                if margin <= 0 or (states[i] >> 8) < thresholds[margin - 1]:
                    spins[i] = -old[i]
                states[i] = advance(states[i])
            steps += 1
        energy = -sum(spins[a] * spins[b] * (-1 if cfg[a] & (1 << bit) else 1)
                      for a, b, bit in bonds)
        energy -= sum(spin * (0, 1, -1, 0)[data >> 2] for spin, data in zip(spins, cfg))
        address = row['read_index']
        result = dict(busy=int(steps is not None and steps < limit), done=int(steps == limit),
                      temperature_level=max(0, 7 - (steps or 0) // (2 * dwell)),
                      color_phase=(steps or 0) % 2, sweep_count=(steps or 0) // 2,
                      energy=energy & 0xffffffff, spin_up_count=spins.count(1),
                      spin_read=int(address < sites and spins[address] == 1))
        if include_state:
            yield result, tuple((config << 17) | (state << 1) | (spin == 1)
                                for config, state, spin in zip(cfg, states, spins))
        else:
            yield result


def default_ground_energy(height, width):
    # For each row assignment, minimize over the previous row's assignments.
    states = range(1 << width)
    popcounts = [bin(state).count('1') for state in states]
    east_mask = (1 << (width - 1)) - 1
    best = [0] * len(states)
    for r in range(height):
        if r:
            above = sum(1 << c for c in range(width) if (r - 1 + 2*c) % 5 == 0)
            best = [min(cost + popcounts[prev ^ curr ^ above] for prev, cost in enumerate(best))
                    for curr in states]
        east = sum(1 << c for c in range(width - 1) if (r + c) % 4 == 0)
        best = [cost + popcounts[(state ^ (state >> 1) ^ east) & east_mask]
                for state, cost in enumerate(best)]
    bonds = height * (width - 1) + (height - 1) * width
    return 2 * min(best) - bonds


def prepare(work, height, width, dwell):
    case = work / f'{height}x{width}'
    case.mkdir()
    params = dict(ROWS=height, COLS=width, SWEEPS_PER_TEMP=dwell)
    module = elaborate(SOURCE, TOP, params, case)
    model = Model(module)
    rows, runs = vectors(height * width, dwell, ferromagnetic=dwell == 64)
    rtl = reference(case, SOURCE, TOP, model, rows, params=params)
    values = [[int(word, 16) for word in row] for row in rtl]
    expected = list(oracle(rows, height, width, dwell))
    if len(values) != len(expected):
        raise ValueError(f'{case.name}: missing Icarus snapshots')
    for tick, actual in enumerate(values):
        if actual != [expected[tick][port] for port in model.outputs]:
            raise ValueError(f'{case.name} tick {tick}: {dict(zip(model.outputs, actual))} '
                             f'!= {expected[tick]} for {rows[tick]}')
    print(f'PASS {case.name}: {len(values)} ticks against Hamiltonian oracle', flush=True)
    for name, (start, enabled) in runs.items():
        energy = [((expected[tick]['energy'] ^ 0x80000000) - 0x80000000)
                  for tick in (start, *enabled)]
        print(f'{case.name} {name}: initial/best/final energy '
              f'{energy[0]}/{min(energy)}/{energy[-1]}', flush=True)
    if dwell == 64:
        ferro_ground = -(height * (width - 1) + (height - 1) * width)
        print(f'{case.name}: exact default/ferromagnetic ground energies '
              f'{default_ground_energy(height, width)}/{ferro_ground}', flush=True)
    return (case, module, rows, [word for row in values for word in row], 0), runs


def benchmark(fixture, runs, target, sim, active):
    if measure(fixture, target, sim, active) is None:
        return
    case = fixture[0]
    path = case / f'pe{target.physical_pe}-cache{target.ple_cache_kib}-active{active}'
    times = [row[0] for row in samples((path / 'trace.log').read_text(), 'TICK')]
    for name, (start, enabled) in runs.items():
        clocks = [times[tick] for tick in enabled]
        total = sum(clocks)
        complete = sum(times[start:enabled[-1]+1])
        sweep_rate = 1e9 / (2 * mean(clocks))
        print(f'{case.name} {active}/{target.physical_pe} PE {name}: '
              f'min/mean/max {min(clocks)}/{mean(clocks):.3f}/{max(clocks)} clocks per half-sweep, '
              f'{total} active / {complete} including start and pauses, '
              f'{sweep_rate:.1f} sweeps/s at 1 GHz', flush=True)


def run(work, simulators):
    with ThreadPoolExecutor(4) as pool:
        cases = [(pool.submit(prepare, work, height, width, dwell), dwell)
                 for height, width, dwell in ((1, 1, 1), (3, 5, 4), (4, 4, 64), (8, 8, 64))]
        jobs = []
        for case, dwell in cases:
            fixture, runs = case.result()
            for target, active in ((TARGETS[1], 0), (TARGETS[0], 1), (TARGETS[1], 8)):
                if dwell == 64 or active == 0:
                    jobs.append(pool.submit(benchmark, fixture, runs, target,
                                            simulators[target].result(), active))
        for job in jobs:
            job.result()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--work', type=Path, required=True, help='new build directory')
    work = parser.parse_args().work.resolve()
    work.mkdir(parents=True)
    with ThreadPoolExecutor(len(TARGETS)) as pool:
        run(work, {target: pool.submit(build_simulator, work, target) for target in TARGETS})


if __name__ == '__main__':
    main()
