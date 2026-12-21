"""Profile the chip with identical EXTS traffic generators before/after banking."""
import argparse
import csv
import hashlib
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from statistics import mean

from test_ae350_nn import (ROOT, Model, PleModel, elaborate, reference, source_file,
                           stimulus, write_program_trace)

sys.path.insert(0, str(ROOT / 'user_rtl/spiking_neural_network'))
from evaluate import SWEEPS, sweep

CASES = dict(CNTPLE='counter', ALUPLE='alu', SNNPLE='spiking_neural_network_ple',
             NNPLE='neural_network_large')
PES = (1, 2, 4, 8)
RTL = ROOT / 'hardware/rtl/soc/soc_tang138k_top/PSC_AE350_PLE_cache.sv'


def snn_vectors(d, src, model):
    """The eight wraparound inputs and eight representative tiles of build_pscos."""
    rows, expected = [], []
    state = [0] * 32
    for drive, mask in SWEEPS:
        state = sweep(state, drive, mask)
        expected.append([int.from_bytes(state[i:i + 4], 'little') for i in range(0, 32, 4)])
    for warmup in (True, False):
        old = [0] * 8
        for t, (drive, mask) in enumerate(SWEEPS):
            packed = sum(drive << (8 * i) for i in range(8) if mask & (1 << i))
            row = dict(predecessor=0 if warmup else old[-1] >> 31,
                       drive_even=packed & 0xffffffff, drive_odd=packed >> 32,
                       **{f'old{i}': v for i, v in enumerate(old)})
            rows.append(row)
            old = ([int(v, 16) for v in reference(d, src, src.stem, model, [row])[0]]
                   if warmup else expected[t])
    return rows, expected


def split_nn(path, model):
    """One PE cannot hold 1855 rows. Explicitly profile a separate two-load case.

    END 0 neither swaps state banks nor increments ticks. PE1 has no private
    TEMP. Uploading only code and tags between segments preserves live words.
    """
    words = model.code
    split = 1023
    assert split < model.eval_pc < len(words) <= split + 1024
    chunks = (words[:split] + [38 << 58], words[split:])

    def upload(chunk):
        return ['1 40 80000000 ffffffff'] + [
            f'1 44 {(word >> shift) & 0xffffffff:x} ffffffff'
            for word in chunk for shift in (0, 32)]

    lines = iter(path.read_text().splitlines())
    ticks = int(next(lines))
    install = [next(lines) for _ in range(int(next(lines)))]
    poll = '2 16 0 ffffffff'
    start = '1 20 0 ffffffff'
    with path.open('w') as f:
        print(ticks, file=f)

        def emit(group):
            print(len(group), *group, sep='\n', file=f)

        emit(install)
        for _ in range(ticks):
            tick = [next(lines) for _ in range(int(next(lines)))]
            pos = tick.index(start)
            assert tick[pos + 1] == f'1 20 {model.eval_pc:x} ffffffff'
            emit(tick[:pos] + upload(chunks[0]) + [start, poll] + upload(chunks[1])
                 + [start, f'1 20 {model.eval_pc - split:x} ffffffff'] + tick[pos + 2:])


def traces(work):
    for case, name in CASES.items():
        d = work / case
        d.mkdir(exist_ok=True)
        src = source_file(name)
        net = elaborate(src, src.stem, {}, d)
        model = Model(net)
        if case == 'SNNPLE':
            rows, expected = snn_vectors(d, src, model)
        else:
            rows = list(stimulus(model, 64 if case == 'NNPLE' else 32,
                                 continuous_count=case == 'CNTPLE'))
        golden = [[int(v, 16) for v in row] for row in reference(d, src, src.stem, model, rows)]
        if case == 'SNNPLE':
            assert golden[8:] == expected
        for pe in PES:
            # A larger compiler limit only exposes the over-capacity PE1
            # schedule for segmentation. The hardware still has 1024 rows.
            split = case == 'NNPLE' and pe == 1
            ple = PleModel(net, code_depth=2048 if split else 1024, lanes=pe, active_lanes=pe)
            assert ple.lanes == pe and not ple.seeds and ple.async_pc is None
            assert list(model.outputs) == list(ple.outputs)
            state = ple.output_state_rows()
            assert state in ([], [0])
            path = d / f'{pe}.txt'
            write_program_trace(path, [] if split else ple.code, ple.input_order, rows,
                                None if state else ple.eval_pc, [[]] * len(rows) if state else golden,
                                golden if state else None, lanes=pe)
            if split:
                split_nn(path, ple)
            print(case, pe, len(ple.code) // pe, 'split' if split else 'resident',
                  hashlib.sha256(path.read_bytes()).hexdigest(), flush=True)


def build(work, pe, mode, baseline):
    d = work / f'{pe}-{mode}'
    d.mkdir(exist_ok=True)
    rtl = baseline if mode == 'base' else RTL
    if mode.startswith('bank'):
        # Change only the parameter default on the simulation copy.
        rtl = d / RTL.name
        text = RTL.read_text()
        assert text.count('parameter integer WORD_BANKS = 8') == 1
        rtl.write_text(text.replace('parameter integer WORD_BANKS = 8',
                                    'parameter integer WORD_BANKS = ' + mode[4:]))
    with (d / 'build.log').open('w') as log:
        subprocess.run(['make', '-C', 'hardware/sim', '-f', 'makefiles/Makefile.tang138k.cpu',
                        'build_AE350_SV', f'TEST_BUILD_ROOT={d}', f'AE350_CACHE_RTL={rtl}',
                        f'AE350_BENCH_FLAGS=-DAE350_CACHE_PROFILE -GPES={pe}'],
                       stdout=log, stderr=subprocess.STDOUT, check=True)


def simulate(work, pe, mode):
    d = work / f'{pe}-{mode}'
    exe = re.search(r'^BENCH_EXE=(.+)$', (d / 'build.log').read_text(), re.M)[1]
    for case in CASES:
        trace = work / case / f'{pe}.txt'
        with (d / f'{case}.log').open('w') as out:
            subprocess.run([exe, '+audit', f'+trace={trace}'], cwd=d, stdout=out,
                           stderr=subprocess.STDOUT, check=True, timeout=1200)
        print('PASS', pe, mode, case, flush=True)


PROFILE = ('stall lookups misses dirty_misses requests peak_lanes peak_words '
           'bank_deferred line_deferred active_cycles read_axi_wait write_axi_wait '
           'fetch_stall state_stall temp_stall io_stall mixed_stall other_stall').split()
SAMPLE = 'ns busy fetch refills writebacks'.split()


def parse(path, n):
    rows = [dict(tick=t) for t in range(n)]
    text = path.read_text().splitlines()
    assert text.count(f'PASS ticks={n}') == 1, path
    for key, columns in [('CACHE', PROFILE), ('SAMPLE', SAMPLE), ('UPLOAD', ['upload_ns'])]:
        ticks = []
        for line in text:
            if not line.startswith(key + ' '):
                continue
            tick, *values = map(int, line.split()[1:])
            if tick < 0:
                continue
            ticks.append(tick)
            rows[tick].update(zip(columns, values, strict=True))
        assert ticks == list(range(n)), path
    for row in rows:
        assert row['stall'] == sum(row[k] for k in PROFILE if k.endswith('_stall'))
        assert row['misses'] == row['refills'] and row['dirty_misses'] == row['writebacks']
        assert row['busy'] > 0 and row['lookups'] > 0 and row['ns'] % 20 == 0
    return rows


def save(path, rows):
    with path.open('w', newline='') as out:
        writer = csv.DictWriter(out, fieldnames=list(rows[0]), lineterminator='\n')
        writer.writeheader()
        writer.writerows(rows)


def summarize(work, configs):
    results, raw = [], []
    for case in CASES:
        old = {}
        for pe, mode in configs:
            trace = work / case / f'{pe}.txt'
            with trace.open() as f:
                n = int(next(f))
            data = parse(work / f'{pe}-{mode}' / f'{case}.log', n)
            if mode == 'base':
                old[pe] = data
            elif mode == 'bank1':
                assert data == old[pe], 'One bank must match the original cycle for cycle'
            banks = {'base': 1, 'new': 8}.get(mode) or int(mode[4:])
            assert max(row['peak_words'] for row in data) <= min(pe, banks)
            config = dict(case=case, pe=pe, mode=mode, banks=banks,
                          split=int(case == 'NNPLE' and pe == 1))
            raw.extend(config | row for row in data)
            avg = {k: mean(r[k] for r in data) for k in data[0] if k != 'tick'}
            for k in ('peak_words', 'peak_lanes'):
                avg[k] = max(r[k] for r in data)
            summary = dict(ticks=n, cycles=avg['ns'] / 12.5, us=avg['ns'] / 1000,
                           speedup=mean(r['ns'] for r in old[pe]) / avg['ns'],
                           hit_pct=100 * (1 - avg['misses'] / avg['lookups']),
                           requests_per_cycle=avg['requests'] * 12.5 / avg['ns'],
                           requests_per_active_cycle=avg['requests'] / avg['active_cycles'])
            results.append(config | {k: round(v, 7) for k, v in (summary | avg).items()})
    save(work / 'summary.csv', results)
    save(work / 'ticks.csv', raw)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--work', type=Path, required=True)
    parser.add_argument('--baseline', type=Path, help='Original PSC_AE350_PLE_cache.sv')
    parser.add_argument('--jobs', type=int, default=3)
    parser.add_argument('--summary-only', action='store_true')
    args = parser.parse_args()
    work = args.work.resolve()
    if args.baseline:
        args.baseline = args.baseline.resolve()
    os.chdir(ROOT)
    configs = [(pe, m) for pe in PES for m in ('base', 'new')]
    configs += [(8, f'bank{b}') for b in (1, 2, 4)]
    if not args.summary_only:
        work.mkdir(parents=True, exist_ok=True)
        if any(work.iterdir()):
            parser.error('Choose an empty work directory')
        os.environ.update(CCACHE_DIR=str(work / 'ccache'), CCACHE_TEMPDIR=str(work), TMPDIR=str(work))
        baseline = args.baseline
        if baseline is None:
            baseline = work / RTL.name
            baseline.write_bytes(subprocess.check_output(
                ['git', 'show', '93a752702662a9916cd4e551bbc34eae0bc9ae5f:' + str(RTL.relative_to(ROOT))],
                cwd=ROOT))
        if hashlib.sha256(baseline.read_bytes()).hexdigest() != (
                '091f4b93645869329880f9c906b2dc3663b4461961bc2fda3e81b672963a5e16'):
            raise ValueError('Unexpected baseline cache')
        traces(work)

        def run(pair):
            pe, mode = pair
            build(work, pe, mode, baseline.resolve())
            simulate(work, pe, mode)

        with ThreadPoolExecutor(args.jobs) as pool:
            list(pool.map(run, configs))
    summarize(work, configs)


if __name__ == '__main__':
    main()
