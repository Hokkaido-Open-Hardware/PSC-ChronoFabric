"""Measure validated CPU_V1 and SDRAM PLE plans and write an SV2Rust profile."""
import argparse
from concurrent.futures import ThreadPoolExecutor
from dataclasses import asdict
import json
import os
from pathlib import Path
import re
from statistics import mean
import subprocess as sp
import sys

HERE = Path(__file__).resolve().parent
SV = HERE.parents[1]
sys.path.insert(0, str(SV))

from bench_user_rtl import frames
from benchmark import BENCH, build_image
from ple.compiler.backend import PleModel
from ple.compiler.selection import Target, design_key
from simulate import reference, source_file, stimulus
from sv2rust import Model, elaborate
from phase3 import samples, simulate
from sim import ROOT, rtl_sources


def profile_tile_testbench(directory):
    testbench = directory / 'profile_tb.sv'
    testbench.write_text((HERE / 'cache_tb.sv').read_text().replace(
        '\nendmodule', '\n' + (HERE / 'tile_profile.svh').read_text() + '\nendmodule'))
    return testbench


def build_simulator(work, target, testbench=None, *, tile_dma=False):
    directory = work / f'pe{target.physical_pe}-cache{target.ple_cache_kib}'
    directory.mkdir()
    rtl = ROOT / 'hardware/rtl'
    cache = rtl / 'soc/cache/src'
    sources = [*rtl_sources(), rtl / 'soc/cpu_v1/src/PSC_ONE_RV32_core.v',
               rtl / 'soc/cpu_v1/src/PSC_RV32_Monitor.v', rtl / 'soc/axi/PSC_RV32_CacheAXI.v',
               *sorted(cache.glob('cache_dma_controller*.sv')), *sorted(cache.glob('dm*.v')),
               *sorted((rtl / 'accelerator/ple/src').glob('*.sv')),
               *sorted((rtl / 'soc/npu/src').glob('*.sv')), *sorted((rtl / 'soc/npu/src').glob('*.v')),
               testbench or (HERE / 'cache_tb.sv')]
    with (directory / 'compile.log').open('w') as log:
        sp.run(['verilator', '--binary', '--timing', '-Wno-fatal', '-j', '3',
                '--top-module', 'v1_tb', '--Mdir', directory / 'obj',
                f'-GI_TAG={target.i_cache_kib.bit_length() + 9}',
                f'-GD_TAG={target.d_cache_kib.bit_length() + 9}',
                f'-GPLE_KIB={target.ple_cache_kib}', f'-GPE_COUNT={target.physical_pe}',
                *(['-GTILE_DMA=1'] if tile_dma else []), *sources],
               stdout=log, stderr=sp.STDOUT, check=True,
               env=dict(os.environ, CCACHE_DIR=str(work / 'ccache')))
    return directory / 'obj/Vv1_tb'


def prepare_case(work, source, top, params, ticks, warmup, vectors):
    directory = work / top
    directory.mkdir()
    module = elaborate(source, top, params, directory)
    model = Model(module)
    if vectors:
        rows = json.loads(vectors.read_text())
    elif top == 'sequence_fsm' and source == ROOT / 'user_rtl/sequence_fsm/sequence_fsm.sv':
        rows = [inputs for inputs, _ in frames()]
    else:
        rows = list(stimulus(model, ticks, continuous_count=top == 'counter'))
    if len(rows) <= warmup:
        raise ValueError(f'{top}: not enough input ticks after warm-up')
    expected = reference(directory, source, top, model, rows, params=params)
    widths = [len(bits) for bits in model.outputs.values()]
    if len(expected) != len(rows) or any(len(row) != len(widths) for row in expected):
        raise ValueError(f'{top}: incomplete reference trace')
    words = [int(value, 16) >> bit & 0xffffffff
             for row in expected for value, width in zip(row, widths) for bit in range(0, width, 32)]
    return directory, module, rows, words, warmup


def prepare_motor(work, axes, ticks):
    from phase4b import prepare

    directory = work / f'motor-{axes}'
    directory.mkdir()
    _, module, ports, rows, outputs, expected, _ = prepare(directory, axes)
    inputs = [dict(zip(ports, row)) for row in rows[:ticks]]
    words = [word for row in expected[:ticks] for word in row[:outputs]]
    return directory, module, inputs, words, 256


def vectors_source(model, rows, use_ple):
    constructor = 'unsafe { Circuit::attach() }' if use_ple else 'Circuit::default()'
    code = [f'fn open_circuit() -> Circuit {{ {constructor} }}',
            f'static VECTORS: [Inputs; {len(rows)}] = [']
    for row in rows:
        fields = ', '.join(f'p_{name}: {value}' for name, value in row.items())
        code.append(f'    Inputs {{ {fields} }},')
    code.extend(['];', 'fn report(output: Outputs) {'])
    for name, bits in model.outputs.items():
        code.append(f'    emit(output.p_{name} as u32);')
        if len(bits) > 32:
            code.append(f'    emit((output.p_{name} >> 32) as u32);')
    code.append('}')
    return '\n'.join(code) + '\n'


def measure(fixture, target, sim, active):
    case, module, rows, expected, warmup = fixture
    if active:
        model = PleModel(module, target.code_rows, target.state_words, target.physical_pe,
                         active_lanes=active)
        if model.fallback or model.scalar_reason:
            print(f'SKIP {case.name} {active}/{target.physical_pe} PE: '
                  f'{model.fallback or model.scalar_reason}', flush=True)
            return None
    else:
        model = Model(module)
    directory = case / f'pe{target.physical_pe}-cache{target.ple_cache_kib}-active{active}'
    directory.mkdir()
    (directory / 'circuit.rs').write_text(model.rust())
    (directory / 'vectors.rs').write_text(vectors_source(model, rows, active != 0))
    (directory / 'firmware.rs').write_text((BENCH / 'tune.rs').read_text())
    linker = directory / 'link.ld'
    linker.write_text((BENCH / 'link.ld').read_text().replace('0xc0000', '0xf0000'))
    build_image(directory, 'firmware.rs', linker)
    log = simulate(sim, directory)
    (directory / 'trace.log').write_text(log)
    actual = [int(word, 16) for word in re.findall(r'^OUT (\w+)$', log, re.M)]
    windows = samples(log, 'TICK')
    busy = samples(log, 'PLE_CYCLES')
    if actual != expected or len(windows) != len(rows) or len(busy) != len(rows):
        raise ValueError(f'{directory}: output or tick count mismatch')
    if (busy[-1][0] > 0) != bool(active):
        raise ValueError(f'{directory}: unexpected PLE activity')
    cycles = round(mean(row[0] for row in windows[warmup:]), 6)
    print(f'PASS {case.name} {active}/{target.physical_pe} PE, '
          f'{len(rows)} ticks, {cycles:.2f} clocks/tick', flush=True)
    return cycles


def parse_target(value):
    try:
        count, capacity = map(int, value.split(':'))
    except ValueError as error:
        raise argparse.ArgumentTypeError('expected PHYSICAL_PE:CACHE_KIB') from error
    if count not in (1, 2, 4, 8) or capacity not in (8, 16, 64):
        raise argparse.ArgumentTypeError('expected 1, 2, 4, or 8 PE and 8, 16, or 64 KiB')
    return Target(count, capacity, 1024, 512)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('sources', nargs='*', help='SV files or SV_FILE names')
    parser.add_argument('--motor-axes', action='append', type=int, choices=(4, 8, 16, 32), default=[])
    parser.add_argument('--target', action='append', type=parse_target, required=True)
    parser.add_argument('--work', type=Path, required=True)
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--ticks', type=int, default=1024)
    parser.add_argument('--warmup', type=int, default=64)
    parser.add_argument('--top', help='top module for a single input file')
    parser.add_argument('-P', action='append', default=[], metavar='NAME=INT')
    parser.add_argument('--vectors', type=Path, help='JSON array of input maps for a single source')
    args = parser.parse_args()
    if not 0 <= args.warmup < args.ticks <= 4096:
        parser.error('expected 0 <= warmup < ticks <= 4096')
    if args.motor_axes and args.ticks <= 256:
        parser.error('motor warm-up requires more than 256 ticks')
    if not args.sources and not args.motor_axes:
        parser.error('specify at least one SV source or --motor-axes')
    if (args.top or args.P or args.vectors) and len(args.sources) != 1:
        parser.error('--top, -P, and --vectors apply to a single SV source')
    if len(set(args.target)) != len(args.target):
        parser.error('duplicate target')

    work = args.work.resolve()
    work.mkdir(parents=True)
    profile = {'version': 1, 'designs': {}}
    with ThreadPoolExecutor(8) as pool:
        simulators = {target: pool.submit(build_simulator, work, target) for target in args.target}
        jobs = []
        for name in args.sources:
            source = source_file(name)
            jobs.append(pool.submit(prepare_case, work, source, args.top or source.stem,
                                    dict(item.split('=') for item in args.P), args.ticks,
                                    args.warmup, args.vectors))
        jobs.extend(pool.submit(prepare_motor, work, axes, args.ticks) for axes in args.motor_axes)
        measured = []
        for job in jobs:
            fixture = job.result()
            for target, simulator in simulators.items():
                result = {}
                for active in (0, 1, 2, 4, 8):
                    if active <= target.physical_pe:
                        result[str(active)] = pool.submit(measure, fixture, target, simulator.result(), active)
                measured.append((fixture, target, result))
        for (case, module, rows, _, warmup), target, result in measured:
            cycles = {key: value for key, task in result.items() if (value := task.result()) is not None}
            profile['designs'].setdefault(design_key(module), []).append(
                dict(name=case.name, target=asdict(target), verified_ticks=len(rows),
                     warmup_ticks=warmup, cycles=cycles))
    args.output.write_text(json.dumps(profile, indent=2) + '\n')


if __name__ == '__main__':
    main()
