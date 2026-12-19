"""Time complete LIF ring sweeps on the Tang138K chip using the AHB bus model."""
import argparse
import subprocess
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from evaluate import NEURONS, check, compile_model
from evaluate_ple import HARDWARE_PE, TILE, write_csv
from evaluate_stream import Case, FAST, ZERO_INPUT, cases, prepare_reference, seed


def write_traces(work, model, neurons, case, drives):
    # The stream engine consumes whole 32-neuron lines, one byte per neuron.
    tiles, tail = divmod(neurons, 32)
    if tail or not 1 <= tiles <= 4096:
        raise ValueError('Expected 1..4096 whole tiles')
    initial = seed(neurons, case)
    expected = bytes.fromhex((work / 'expected.hex').read_text())
    if len(expected) != neurons * len(drives):
        raise ValueError('Incomplete state reference')
    with (work / 'states.txt').open('w') as out:
        print(tiles, file=out)
        for data in (initial, expected):
            for start in range(0, len(data), 32):
                print(data[start:start+32][::-1].hex(), file=out)

    # Match the line-streaming register protocol in SV2Rust/ple/runtime/stream.rs.
    def write(offset, value):
        return f'1 {offset} {value & 0xffffffff:x} ffffffff'

    install = [write(12, 1), write(40, 1 << 31)]
    for slot in model.code:
        install.extend([write(44, slot), write(44, slot >> 32)])
    first = model.input_order.index('old0')
    carry = model.input_order.index('predecessor')
    if (model.input_order[first:first+8] != [f'old{i}' for i in range(8)] or
            list(model.outputs) != [f'next{i}' for i in range(8)]):
        raise ValueError('Unexpected PLE tile layout')
    install.extend([write(152, (tiles-1) | 7 << 12 | 31 << 15 | 31 << 20),
                    write(156, first | carry << 6), '0 72 0 ffffffff'])
    groups = [install]
    flags = []
    for index, (drive, mask) in enumerate(drives):
        packed = sum(drive << (8*i) for i in range(8) if mask & (1 << i))
        ports = dict.fromkeys(model.input_order, 0)
        ports.update(drive_even=packed & 0xffffffff, drive_odd=packed >> 32)
        # A nonzero drive can fire neurons even on an all-zero input line.
        options = case.options if not packed else case.options & ~ZERO_INPUT
        flags.append(options)
        groups.append([write(24, 0), *(write(28, ports[key]) for key in model.input_order),
                       write(168, index % 2), write(148, options), write(160, (tiles-1) << 12),
                       write(164, model.eval_pc), '0 180 0 ffffffff'])
    with (work / 'mmio.txt').open('w') as out:
        print(len(drives), file=out)
        for group in groups:
            print(len(group), *group, sep='\n', file=out)
    return flags


def measure(work, exe, model, neurons, case):
    path = work / f'{neurons}-{case.name}'
    path.mkdir()
    drives, reference = prepare_reference(path, neurons, case, sweeps=3)
    flags = write_traces(path, model, neurons, case, drives)
    cmd = [exe, '+trace=mmio.txt', '+stream=states.txt']
    if case.readback:
        cmd.append('+readback')
    log = path / 'simulation.log'
    with log.open('w') as out:
        subprocess.run(cmd, cwd=path, stdout=out, stderr=subprocess.STDOUT, timeout=1800, check=True)
    return collect(log, model, neurons, case, drives, reference, flags)


def collect(log, model, neurons, case, drives, reference, flags):
    lines = log.read_text().splitlines()

    def entries(prefix):
        return [list(map(int, line.split()[1:])) for line in lines if line.startswith(prefix + ' ')]

    samples, streams = entries('SAMPLE'), entries('STREAM')
    readback = dict(entries('READBACK'))
    count = len(drives)
    if (f'PASS ticks={count}' not in lines or [s[0] for s in samples] != list(range(-1, count))
            or [s[0] for s in streams] != list(range(count))
            or set(readback) != (set(range(count)) if case.readback else {count-1})):
        raise ValueError(f'Incomplete run in {log}')
    rows = []
    for i, (drive, mask) in enumerate(drives):
        _, ns, busy, fetch, reads, writes = samples[i+1]
        _, skipped, retired = streams[i]
        code_rows = len(model.code) // model.lanes - model.eval_pc
        if retired != (neurons // 32 - skipped) * code_rows or not 0 < busy * 12.5 <= ns:
            raise ValueError(f'Unexpected PLE counters in {log}, sweep {i+1}')
        checksum, spikes = reference[i]
        rows.append(dict(case=case.name, neurons=neurons, sweep=i+1, drive=drive, mask=hex(mask),
                         options=hex(flags[i]), spikes=spikes, checksum=f'{checksum:08x}',
                         tiles=neurons//32, skipped=skipped, retired_rows=retired,
                         init_us=samples[0][1]/1000, update_us=ns/1000,
                         readback_us=readback[i]/1000 if i in readback else '',
                         update_hz=round(1e9/ns, 6), neurons_per_s=round(neurons*1e9/ns, 3),
                         busy_cycles=busy, fetch_cycles=fetch, axi_reads=reads, axi_writes=writes))
    print(f'PASS {log.parent.name}', [r['update_us'] for r in rows], flush=True)
    return rows


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--work', type=Path, required=True)
    parser.add_argument('--exe', type=Path, required=True, help='build_AE350_SV executable')
    parser.add_argument('--jobs', type=int, default=6)
    args = parser.parse_args()
    work = args.work.resolve()
    work.mkdir(parents=True)
    tempfile.tempdir = str(work)
    model = compile_model(TILE, TILE.stem, {}, mode='PLE', ple_lanes=HARDWARE_PE, ple_code_depth=1024)
    if model.fallback or model.lanes != HARDWARE_PE or model.eval_pc is None or model.words:
        raise ValueError('Expected stateless 8-PE VLIW kernel')
    sizes = (1024, 8192, 32768, 65536, NEURONS)
    jobs = [(n, Case('combined', options=FAST)) for n in sizes]
    jobs += [(NEURONS, c) for c in [Case('plain'), Case('readback', options=FAST, readback=True),
                                    *cases('sparse'), *cases('distribution')]]
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        refs = {n: pool.submit(check, work / f'ref-{n}', n, exercise_reset=False) for n in sizes}
        runs = [pool.submit(measure, work, args.exe.resolve(), model, n, c) for n, c in jobs]
        results = []
        for (n, case), run in zip(jobs, runs, strict=True):
            rows = run.result()
            # Seeded cases already run check_seed.sv in prepare_reference.
            if not case.percent:
                summary = [(int(r['checksum'], 16), r['spikes']) for r in rows]
                if summary != refs[n].result()[1:1+len(rows)]:
                    raise ValueError(f'SNN reference mismatch for {n} {case.name}')
            results.extend(rows)
    write_csv(work / 'results.csv', results)


if __name__ == '__main__':
    main()
