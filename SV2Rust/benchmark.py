"""Run gate/LUT mapping and retire-to-retire V1 measurements for four scales."""
import argparse
import csv
import json
import os
import re
import statistics
import struct
import subprocess
from pathlib import Path
from sv2rust import compile_model

HERE = Path(__file__).resolve().parent
RTL = HERE.parent / 'user_rtl/benchmark/benchmark.sv'
BENCH = HERE / 'bench'
SCALES = [(100, 1), (1000, 9), (None, 32), (None, 33), (10000, 88), (100000, 880)]


def run(args, **kwargs):
    return subprocess.run(args, check=True, **kwargs)


def simulator(work, wave_file=None):
    src = HERE.parent / 'hardware/rtl/soc/cpu_v1/src'
    pkg = src / 'PSC_Types.sv'
    trace_args = ['--trace-fst', '-DPSC_CAPTURE_WAVE'] if wave_file else []
    with (work / 'verilator.log').open('w') as log:
        run(['verilator', '--binary', '--timing', '-Wno-fatal', '-j', '4', *trace_args, '--Mdir', work/'obj',
             '--top-module', 'v1_tb', pkg, *sorted(set(src.glob('*.sv'))-{pkg}), BENCH/'v1_tb.sv'],
            stdout=log, stderr=subprocess.STDOUT, env=dict(os.environ, CCACHE_DIR=str(work/'ccache')))
    return work/'obj/Vv1_tb'


def synthesis(work, lanes, lut):
    script = (f'read_verilog -sv "{RTL}"; hierarchy -top benchmark -chparam LANES {lanes}; '
              f'synth -top benchmark {"-lut 4" if lut else ""}; tee -o stats.json stat -json')
    run(['yosys', '-Qq', '-p', script], cwd=work)
    cells = json.loads((work/'stats.json').read_text())['design']['num_cells_by_type']
    ff = sum(n for k, n in cells.items() if 'DFF' in k)
    assert ff == 16*lanes, cells
    return (cells['$lut'] if lut else sum(cells.values())-ff), ff


def build_image(work, firmware, linker=BENCH/"link.ld", *, firmware_flags=(), timeout=None, log=None):
    flags = ['--edition=2021', '--target=riscv32im-unknown-none-elf', '-Copt-level=3',
             '-Cpanic=abort', '-Ccodegen-units=1']
    output = {'stdout': log, 'stderr': subprocess.STDOUT} if log is not None else {}
    run(['rustc', *flags, '--crate-type=rlib', 'circuit.rs'], cwd=work, timeout=timeout, **output)
    run(['rustc', *flags, '-Clto=fat', '-Clink-arg=-T'+str(linker),
         '--extern', 'circuit=libcircuit.rlib', *firmware_flags, firmware, '-o', 'fw'],
        cwd=work, timeout=timeout, **output)
    run(['riscv64-unknown-elf-objcopy', '-O', 'binary', 'fw', 'fw.bin'], cwd=work)
    binary = (work/'fw.bin').read_bytes()
    padded = binary + bytes(-len(binary) % 4)
    (work/'fw.mem').write_text(''.join(f'{w:08x}\n' for w, in struct.iter_unpack('<I', padded)))
    return len(binary)


def measure(work, sim, lanes):
    model = compile_model(RTL, 'benchmark', {'LANES': lanes})
    (work/'circuit.rs').write_text(model.rust())
    image_bytes = build_image(work, BENCH/'firmware.rs')
    nm = subprocess.check_output(['riscv64-unknown-elf-nm', 'fw'], cwd=work, text=True)
    def address(name):
        return re.search(r'^(\w+) T '+name+'$', nm, re.M)[1]
    output = subprocess.check_output([sim, '+IMAGE=fw.mem', '+BEGIN='+address('tick_begin'),
                                      '+END='+address('tick_end')], cwd=work, text=True)
    (work/'trace.log').write_text(output)
    samples = [tuple(map(int, pair)) for pair in re.findall(r'^TICK (\d+) (\d+)$', output, re.M)]
    values = [int(n, 16) for n in re.findall(r'^OUT (\w+)$', output, re.M)]
    run(['iverilog', '-g2012', '-s', 'reference', f'-Preference.LANES={lanes}',
         '-o', 'reference', RTL, BENCH/'reference.sv'], cwd=work)
    trace = subprocess.check_output(['vvp', 'reference'], cwd=work, text=True)
    expected = [int(line, 16) for line in trace.splitlines()]
    if len(samples) != 33 or len(expected) != 33 or expected != values:
        raise ValueError(f'V1 trace differs from RTL for LANES={lanes}')
    cycles, instructions = zip(*samples[1:])
    return dict(state_B=4*len(model.regs), circuit_B=int(re.search(r'^SIZE (\d+)', output, re.M)[1]),
                image_B=image_bytes, inst_avg=statistics.mean(instructions), cycles_min=min(cycles),
                cycles_avg=statistics.mean(cycles), cycles_max=max(cycles),
                virtual_Hz=round(1e9/statistics.mean(cycles)))


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--build', type=Path, required=True)
    args = p.parse_args()
    work = args.build.resolve()
    work.mkdir(parents=True, exist_ok=True)
    sim = simulator(work)
    rows = []
    for target, lanes in SCALES:
        case = work/(str(target) if target else f'boundary-{lanes}')
        case.mkdir(exist_ok=True)
        gates, ff = synthesis(case, lanes, False)
        lut, _ = synthesis(case, lanes, True)
        row = dict(target=target or '', lanes=lanes, gates=gates, LUT4=lut, FF=ff)
        row.update(measure(case, sim, lanes))
        print(row, flush=True)
        rows.append(row)
    results = HERE/'results'
    with (results/'benchmark.csv').open('w') as f:
        writer = csv.DictWriter(f, fieldnames=rows[0])
        writer.writeheader()
        writer.writerows(rows)
    table = [' | '.join(rows[0]), ' | '.join(['---']*len(rows[0]))]
    table += [' | '.join((str(v) if v != '' else '—' for v in row.values())) for row in rows]
    (results/'benchmark.md').write_text('# PSC-RV32 V1, 32 ticks per scale\n\n'+'\n'.join(table)+'\n')


if __name__ == '__main__':
    main()
