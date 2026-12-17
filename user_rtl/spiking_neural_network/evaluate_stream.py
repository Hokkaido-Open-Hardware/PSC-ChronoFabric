"""Evaluate repeated ordinary VLIW tiles on CPU_V1 and the SDRAM PLE."""
import argparse
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass
from pathlib import Path
import re
from shutil import copyfile
import subprocess
import tempfile

from evaluate import HERE, NEURONS, ROOT, SOURCE, SWEEPS, build_chip, build_image, check, digest, run_chip, sweep
from evaluate_ple import HARDWARE_PE, PROFILE_FIELDS, TILE, build_firmware, compile_model, measure, write_csv

REPLAY, ZERO_INPUT, PHASES, FORWARD, ALLOCATE, ZERO_DESTINATION, PREFETCH = (1 << i for i in range(7))
BUFFERED = REPLAY | PHASES | FORWARD | ALLOCATE
FAST = BUFFERED | PREFETCH
CPU_REFERENCE = 10_773_744


@dataclass(frozen=True)
class Case:
    name: str
    batch: int = 4096
    options: int = 0
    percent: int = 0
    dispersed: bool = False
    dense: bool = False
    readback: bool = False
    poll: bool = False
    dma: bool = False


def cases(group):
    if group == 'tile-dma':
        return [Case('tile-dma', dma=True), Case('tile-dma-readback', dma=True, readback=True)]
    if group == 'batch':
        return [Case(f'batch-{32 * n}', n) for n in (1, 2, 4, 8, 16, 32)] + [Case('resident')]
    if group == 'memory':
        return [Case('resident-replay', options=REPLAY), Case('resident-phases', options=PHASES),
                Case('resident-forward', options=FORWARD), Case('resident-allocate', options=ALLOCATE),
                Case('resident-prefetch', options=REPLAY | PREFETCH),
                Case('combined-unprefetched', options=BUFFERED),
                Case('combined', options=FAST), Case('combined-readback', options=FAST, readback=True)]
    if group == 'prefetch':
        return [case for case in cases('memory') if case.options & PREFETCH]
    if group == 'completion':
        return [Case('combined-poll', options=FAST, poll=True)]
    if group == 'sparse':
        return [Case(f'{name}-{rate:03}', options=options, percent=rate)
                for rate in (1, 5, 10, 25, 50, 100)
                for name, options in (('dense-execution', FAST), ('zero-tile', FAST | ZERO_INPUT | ZERO_DESTINATION))]
    if group == 'distribution':
        return [Case('dispersed-005', options=FAST | ZERO_INPUT | ZERO_DESTINATION, percent=5, dispersed=True),
                Case('nonzero-membrane-005', options=FAST | ZERO_INPUT | ZERO_DESTINATION, percent=5, dense=True)]
    return [Case('pilot-plain', 2), Case('pilot-combined', 4, FAST, readback=True),
            Case('pilot-sparse', 2, FAST | ZERO_INPUT | ZERO_DESTINATION, 5)]


def seed(neurons, case):
    initial = bytearray([32 if case.dense else 0] * neurons)
    count = neurons * case.percent // 100
    pairs = neurons // 2
    if 0 < case.percent <= 50:
        for pair in range(pairs):
            chosen = ((pair + 1) * count // pairs != pair * count // pairs
                      if case.dispersed else pair < count)
            if chosen:
                initial[2 * pair:2 * pair + 2] = bytes((128, 127))
    return initial


def state_summary(state):
    words = [value | i << 8 | 1 << 25 for i, value in enumerate(state)]
    words[-1] |= (1 << 26) | (1 << 27)
    return digest(words), sum(value >> 7 for value in state)


def prepare_reference(work, neurons, case, sweeps):
    initial = seed(neurons, case)
    drives = [(255, 255) if case.percent == 100 else (0, 0)] if case.percent else SWEEPS[:sweeps]
    state = initial
    reference = []
    with (work / 'expected.hex').open('w') as out:
        for drive, mask in drives:
            state = sweep(state, drive, mask)
            reference.append(state_summary(state))
            out.write(''.join(f'{byte:02x}\n' for byte in state))
    if case.percent:
        (work / 'initial.hex').write_text(''.join(f'{byte:02x}\n' for byte in initial))
        subprocess.run(['iverilog', '-g2012', '-s', 'check_seed', f'-Pcheck_seed.NEURONS={neurons}',
                        '-o', 'reference', SOURCE, HERE / 'check_seed.sv'], cwd=work, check=True)
        drive, mask = drives[0]
        subprocess.run(['vvp', 'reference', f'+DRIVE={drive}', f'+MASK={mask}'], cwd=work, check=True)
    return drives, reference


def dma_kernel(work):
    source = work / 'dma_kernel.sv'
    source.write_text(TILE.read_text() + '\n' + (HERE / 'dma_tile.sv').read_text())
    tile, probe = (compile_model(source, top, {}, mode='PLE', ple_lanes=HARDWARE_PE,
                                 ple_code_depth=1024, tile_replicas=1)
                   for top in ('snn_dma_tile', 'dma_read_word'))
    assert list(tile.model.inputs) == ['l0_predecessor_word', 'l0_drive_even', 'l0_drive_odd',
                                      *[f'l0_old{i}' for i in range(8)]]
    assert list(tile.model.outputs) == [f'l0_next{i}' for i in range(8)]
    rows, probe_rows = tile.rows, probe.rows
    assert rows + probe_rows <= 1024 and not tile.state_words and not probe.state_words
    tile.code = [*tile.code, *probe.code]
    return tile, rows, probe_rows


def build_stream(work, model, neurons, case, drives, *, probe_pc=0):
    if not case.dma:
        assert not model.fallback and model.lanes == HARDWARE_PE and model.eval_pc is not None
        first = model.input_order.index('old0')
        carry = model.input_order.index('predecessor')
        assert model.input_order[first:first + 8] == [f'old{i}' for i in range(8)]
        assert list(model.outputs) == [f'next{i}' for i in range(8)]
        entry = model.eval_pc
    command_lines = ['Command { reset: 1, drive: 0, mask: 0 },']
    command_lines += [f'Command {{ reset: 0, drive: {d}, mask: {mask} }},' for d, mask in drives]
    settings = dict(NEURONS=neurons, SEED_PERCENT=case.percent, DISPERSED=case.dispersed,
                    DENSE_BACKGROUND=case.dense, VERIFY_IN_WINDOW=case.readback)
    if case.dma:
        settings.update(PROBE_PC=probe_pc)
    else:
        settings.update(BATCH_TILES=case.batch, OPTIONS=case.options, ENTRY=entry,
                        FIRST_PORT=first, CARRY_PORT=carry, POLL_COMPLETION=case.poll)
    types = dict(NEURONS='usize', BATCH_TILES='usize', SEED_PERCENT='usize')
    lines = [f'const {key}: {types.get(key, "bool" if isinstance(value, bool) else "u32")} = '
             f'{str(value).lower()};' for key, value in settings.items()]
    lines += ['static COMMANDS: &[Command] = &[', *command_lines, '];']
    (work / 'experiment.rs').write_text('\n'.join(lines) + '\n')
    (work / 'circuit.rs').write_text(model.rust())
    for filename in ('benchmark_stream.rs', 'measure.s'):
        copyfile(HERE / filename, work / filename)
    flags = ()
    if case.dma:
        for name in ('mmio.rs', 'tile_dma.rs'):
            copyfile(ROOT / 'SV2Rust/ple/runtime' / name, work / name)
        flags = ('--cfg', 'tile_dma')
    else:
        copyfile(ROOT / 'SV2Rust/ple/runtime/stream.rs', work / 'stream.rs')
    return build_image(work, 'benchmark_stream.rs', firmware_flags=flags)


def detail_rows(log):
    return [list(map(int, row.split())) for row in re.findall(r'^DETAIL (.+)$', log, re.M)]


def metrics(cycles, neurons, active, profile, detail):
    requests, hits, slots, skipped = detail
    lines = profile['cache_read_lines'] + profile['cache_write_lines']
    return dict(cpu_cycles=cycles, cycles_per_neuron=round(cycles / neurons, 5),
                speedup_vs_baseline_cpu=round(CPU_REFERENCE / cycles, 6),
                hz_at_60mhz=round(60e6 / cycles, 6), hz_at_1ghz=round(1e9 / cycles, 6),
                pe_utilization_pct=round(100 * slots / (active * cycles), 6) if active else '',
                pe_exec_lane_utilization_pct=round(100 * slots / (active * profile['exec_cycles']), 6)
                    if active and profile['exec_cycles'] else '',
                pe_alu_slots=slots, skipped_tiles=skipped, ple_cache_requests=requests,
                ple_cache_first_hit_pct=round(100 * hits / requests, 6) if requests else '',
                ple_sdram_lines=lines, ple_sdram_bytes=32 * lines, **profile)


def measure_stream(job, work, sim, model, neurons, sweeps, *, dma_rows=None):
    case = job
    directory = work / case.name
    directory.mkdir()
    drives, reference = prepare_reference(directory, neurons, case, sweeps)
    image_size = build_stream(directory, model, neurons, case, drives,
                              probe_pc=dma_rows[0] if case.dma else 0)
    extra = (f'+STATE_EXPECTED={directory / "expected.hex"}', f'+NEURONS={neurons}')
    log, actual, timing = run_chip(sim, directory, 3 * (len(drives) + 2), extra=extra)
    expected = [1, 0, 0]
    for expected_hash, expected_spikes in reference:
        expected += [0, expected_hash, expected_spikes] if case.readback else [0, 0, 0]
    expected += [2, *reference[-1]]
    if actual != expected:
        raise ValueError(f'{directory}: firmware readback differs: {actual} != {expected}')
    profiles = [list(map(int, row.split())) for row in re.findall(r'^PROFILE (.+)$', log, re.M)]
    ple = [list(map(int, row.split())) for row in re.findall(r'^PLE (.+)$', log, re.M)]
    tiles = (neurons + 31) // 32
    if case.dma:
        code_rows, probe_rows = dma_rows
        launches = 1 + int(not case.readback)
        probe_rows = 0 if case.readback else probe_rows
    else:
        launches = (tiles + case.batch - 1) // case.batch
        code_rows = len(model.code) // model.lanes - model.eval_pc
        probe_rows = 0
    result = []
    for index, ((cycles, retired), values, detail, (pe, ple_cycles, rows)) in enumerate(
            zip(timing, profiles, detail_rows(log), ple, strict=True)):
        if index == 0:
            continue
        profile = dict(zip(PROFILE_FIELDS, values, strict=True))
        if profile['mmio_starts'] != launches or rows != (tiles - detail[3]) * code_rows + probe_rows or pe != HARDWARE_PE:
            raise ValueError(f'{directory}: launch or retired-row count mismatch')
        result.append(dict(case=case.name, sweep=index, neurons=neurons, batch_tiles=case.batch,
                           options=case.options, seed_rate_pct=case.percent,
                           spikes=reference[index-1][1], checksum=f'{reference[index-1][0]:08x}',
                           ple_cycles=ple_cycles, ple_rows=rows, cpu_retired=retired, firmware_bytes=image_size,
                           **metrics(cycles, neurons, pe, profile, detail)))
    if len(result) != len(reference):
        raise ValueError(f'{directory}: incomplete measurement')
    print(f'PASS {case.name}: ' + ', '.join(str(row['cpu_cycles']) for row in result), flush=True)
    return result


def measure_baseline(work, sim, neurons, sweeps, *, verify_in_window):
    summaries = check(work / 'reference', neurons, exercise_reset=False)[:sweeps + 1]
    results = []
    for name, pe in (('cpu', 0), ('ple8', 8)):
        image = work / name
        size, code_rows = build_firmware(image, neurons, summaries, pe, verify_in_window=verify_in_window)
        rows, profiles = measure(image, sim, neurons, summaries, pe, size, code_rows)
        for row, profile, detail in zip(rows, profiles, detail_rows((image / 'cpu.log').read_text()), strict=True):
            if row['sweep']:
                kind = name if verify_in_window else f'{name}-kernel'
                results.append(dict(case=kind, sweep=row['sweep'], neurons=neurons, batch_tiles=int(bool(pe)),
                                    options=0, seed_rate_pct=0,
                                    spikes=row['spikes'], checksum=row['checksum'],
                                    ple_cycles=row['ple_cycles'], ple_rows=row['ple_rows'], cpu_retired=row['cpu_retired'],
                                    firmware_bytes=size, **metrics(row['cpu_cycles'], neurons, pe,
                                    {k: profile[k] for k in PROFILE_FIELDS}, detail)))
    return results


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--work', type=Path, required=True)
    parser.add_argument('--sim', type=Path, help='reuse the simulator built from the same RTL')
    parser.add_argument('--neurons', type=int, choices=range(1, NEURONS + 1), metavar='N', default=NEURONS)
    parser.add_argument('--sweeps', type=int, choices=range(1, len(SWEEPS) + 1), default=3)
    parser.add_argument('--group', choices=('baseline', 'kernel-baseline', 'batch', 'memory',
                                            'prefetch', 'completion', 'sparse', 'distribution', 'pilot', 'tile-dma'),
                        default='memory')
    parser.add_argument('--jobs', type=int, default=4)
    args = parser.parse_args()
    work = args.work.resolve()
    work.mkdir(parents=True)
    tempfile.tempdir = str(work)
    if args.sim:
        sim = args.sim.resolve()
    else:
        (work / 'sim').mkdir()
        sim = build_chip(work / 'sim', enable_ple=True, tile_dma=args.group == 'tile-dma')
    if args.group in ('baseline', 'kernel-baseline'):
        results = measure_baseline(work, sim, args.neurons, args.sweeps,
                                   verify_in_window=args.group == 'baseline')
    else:
        if args.group == 'tile-dma':
            model, rows, probe_rows = dma_kernel(work)
            dma_rows = (rows, probe_rows)
        else:
            model = compile_model(TILE, TILE.stem, {}, mode='PLE', ple_lanes=HARDWARE_PE, ple_code_depth=1024)
            dma_rows = None
        with ThreadPoolExecutor(max_workers=args.jobs) as pool:
            jobs = [pool.submit(measure_stream, case, work, sim, model, args.neurons, args.sweeps, dma_rows=dma_rows)
                    for case in cases(args.group)]
            results = [row for job in jobs for row in job.result()]
    write_csv(work / 'results.csv', results)


if __name__ == '__main__':
    main()
