"""Measure identical SV2Rust tiles on CPU_V1, CPU-managed PLE and autonomous PLE."""

import argparse
from concurrent.futures import ThreadPoolExecutor
import csv
from pathlib import Path
import re
import shutil
import subprocess as sp
import tempfile

from tune import HERE, SV, build_image, build_simulator, parse_target, profile_tile_testbench, samples
from sv2rust import compile_model

ROOT = SV.parent
REPLICAS = 8
WORD = 0xffff_ffff
WORKLOADS = {
    'alu': ('user_rtl/alu/alu.sv', ('a', 'b', 'op'), (WORD, WORD, 15)),
    'comb': ('user_rtl/phase2/comb.sv', ('a', 'b'), (WORD, WORD)),
    'logic_gate': ('user_rtl/logic_gate/logic_gate.sv', ('a', 'b'), (255, 255)),
    'half_add': ('user_rtl/phase2/half_add.sv', ('a', 'b'), (WORD, WORD)),
    'lut4': ('user_rtl/phase2/lut4.sv', ('truth', 'idx'), (65535, 15)),
    'lut5': ('user_rtl/phase2/lut5.sv', ('truth', 'idx'), (WORD, 31)),
    'mux': ('user_rtl/phase2/mux.sv', ('data', 'sel'), (WORD, 7)),
    'tile_life': ('SV2Rust/ple/benchmark/tile_life.sv',
                  ('center', 'north', 'south', 'west', 'east'), (1,)),
}
MODES = ('cpu', *(f'{mode}{pe}' for pe in (1, 2, 4, 8) for mode in ('ple', 'dma')))


def mappings(name, ports):
    if name == 'tile_life':
        return [(0, dy, dx) for dy, dx in ((0, 0), (-1, 0), (1, 0), (0, -1), (0, 1))]
    return [(i, 0, 0) for i, _ in enumerate(ports)]


def sample(plane, row, col, cols, mask):
    n = row * cols + col
    word = (n * 0x9e37_79b9) & WORD
    shift = plane * 9 + 3
    bits = (word >> shift) | ((word << (32 - shift)) & WORD)
    return (bits ^ ((plane + 1) * 0x0101_0101) ^ (n >> (plane + 1))) & mask


def reference(directory, name, source, ports, masks, offsets, model, rows, cols):
    circuit = model.model
    input_widths = [len(circuit.inputs[f'l0_{port}']) for port in ports]
    outputs = [name[3:] for name in circuit.outputs if name.startswith('l0_')]
    declarations = [f'reg [{width - 1}:0] {port};' for port, width in zip(ports, input_widths)]
    declarations += [f'wire [{len(circuit.outputs["l0_" + port]) - 1}:0] {port};'
                     for port in outputs]
    connections = ', '.join(f'.{port}({port})' for port in (*ports, *outputs))
    input_format = ' '.join(['%h'] * len(ports))
    output_format = ' '.join(['%h'] * len(outputs))
    (directory / 'reference.sv').write_text(f"""
module tile_reference;
    {' '.join(declarations)}
    {name} dut({connections});
    integer f, i;
    initial begin
        f = $fopen("inputs", "r");
        for (i = 0; i < {rows * cols}; i = i + 1) begin
            if ($fscanf(f, "{input_format}", {', '.join(ports)}) != {len(ports)})
                $fatal(1, "missing input");
            #1;
            $display("{output_format}", {', '.join(outputs)});
        end
    end
endmodule
""")
    with (directory / 'inputs').open('w') as stream:
        for row in range(rows):
            for col in range(cols):
                words = [sample(plane, row + dy, col + dx, cols, masks[plane])
                         if 0 <= row + dy < rows and 0 <= col + dx < cols else 0
                         for plane, dy, dx in offsets]
                stream.write(' '.join(f'{word:08x}' for word in words) + '\n')
    sp.run(['iverilog', '-g2012', '-s', 'tile_reference', '-o', 'reference', source, 'reference.sv'],
           cwd=directory, check=True)
    text = sp.check_output(['vvp', 'reference'], cwd=directory, text=True)
    values = [tuple(int(word, 16) for word in line.split()) for line in text.splitlines()]
    assert len(values) == rows * cols
    sums = [sum(line[port] for line in values) & WORD if port < len(outputs) else 0 for port in range(2)]
    return sums + [line[0] for line in values]


def measure(args, root, name, model, mode, sim, rows, cols, masks, offsets, expected):
    case = root / mode
    case.mkdir()
    pe = int(mode[-1]) if mode != 'cpu' else 0
    dma = mode.startswith('dma')
    (case / 'circuit.rs').write_text(model.rust())
    (case / 'experiment.rs').write_text(
        f'const ROWS: usize = {rows};\nconst COLS: usize = {cols};\nconst STRIDE: usize = {cols + 3};\n'
        f'const INPUTS: &[(u8, i16, i16)] = &{offsets};\n'
        f'const SOURCE_MASKS: [u32; {len(masks)}] = {list(masks)};\n')
    for file in ('tile_dma.rs', 'tile_ple.rs', 'mmio.rs'):
        shutil.copyfile(SV / 'ple/runtime' / file, case / file)
    shutil.copyfile(HERE / 'tile_workload_firmware.rs', case / 'firmware.rs')
    with (case / 'build.log').open('w') as log:
        image = build_image(case, 'firmware.rs', firmware_flags=['--cfg', 'dma' if dma else 'ple'] if pe else (),
                            log=log, timeout=args.timeout)
    symbols = dict((name, addr) for addr, name in re.findall(r'^(\w+) T (\w+)$',
        sp.check_output(['riscv64-unknown-elf-nm', 'fw'], cwd=case, text=True), re.M))
    command = [sim, '+IMAGE=fw.mem', '+MAX_CYCLES=500000000',
               '+BEGIN=' + symbols['tick_begin'], '+END=' + symbols['tick_end']]
    if pe == 0:
        command += ['+KERNEL_BEGIN=' + symbols['kernel_begin'], '+KERNEL_END=' + symbols['kernel_end']]
    with (case / 'trace.log').open('w') as log:
        sp.run(command, cwd=case, stdout=log, stderr=sp.STDOUT, check=True, timeout=args.timeout)
    text = (case / 'trace.log').read_text()
    observed = [int(word, 16) for word in re.findall(r'^OUT (\w+)$', text, re.M)]
    if observed != expected:
        mismatch = next((i for i, (a, b) in enumerate(zip(observed, expected)) if a != b), len(observed))
        raise ValueError(f'{case}: verification failed at word {mismatch}: {observed[mismatch:mismatch+1]} '
                         f'!= {expected[mismatch:mismatch+1]}')
    (clocks, _), = samples(text, 'TICK')
    ((launches, uploads, ple_clocks, kernel, _, _, _, _, hits, misses, mmio, dram, ple_dram, conflicts,
      active, internal),) = samples(text, 'TILE')
    tiles = (rows + 1) // 2 * ((cols + 3) // 4)
    assert uploads == 2 * len(model.code)
    assert launches == (1 if dma else tiles if pe else 0)
    assert internal == (tiles if dma else 0)
    print(f'PASS {name} {rows}x{cols} {mode}: {rows * cols} outputs, {clocks} clocks', flush=True)
    return dict(sv_file=name, rows=rows, cols=cols, mode=mode, pe=pe, tiles=tiles, clocks=clocks,
                clocks_per_element=round(clocks / (rows * cols), 4), cpu_management_clocks=clocks-ple_clocks-kernel,
                ple_launches=launches, mmio_bytes=4 * mmio, sdram_bytes=4 * dram, ple_sdram_bytes=32 * ple_dram,
                ple_hit_pct=round(100 * hits / (hits + misses), 4) if hits + misses else '',
                bank_conflict_clocks=conflicts, pe_busy_pct=round(100 * active / (clocks * pe), 4) if pe else '',
                ple_rows=model.rows, firmware_bytes=image, verified_output_words=len(observed))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--work', required=True, type=Path)
    parser.add_argument('--sim-dir', type=Path)
    parser.add_argument('--output', type=Path)
    parser.add_argument('--sizes', type=int, nargs='+', default=(16, 64, 128))
    parser.add_argument('--sv', choices=WORKLOADS, nargs='+',
                        default=('alu', 'comb', 'logic_gate', 'tile_life'))
    parser.add_argument('--modes', choices=MODES, nargs='+', default=MODES)
    parser.add_argument('--jobs', type=int, default=8)
    parser.add_argument('--timeout', type=int, default=240)
    args = parser.parse_args()
    if any(not 1 <= n <= 192 for n in args.sizes):
        parser.error('each square grid must have 1 to 192 rows')
    work = args.work.resolve()
    work.mkdir(parents=True)
    tempfile.tempdir = str(work)
    pes = {int(mode[-1]) if mode != 'cpu' else 0 for mode in args.modes}
    sim_dir = args.sim_dir.resolve() if args.sim_dir else work / 'sim'
    sim_dir.mkdir(exist_ok=True)
    sim_targets = {pe or 8 for pe in pes}
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        if args.sim_dir is None:
            tb = profile_tile_testbench(sim_dir)
            builds = {pe: pool.submit(build_simulator, sim_dir, parse_target(f'{pe}:64'), tb, tile_dma=True)
                      for pe in sim_targets}
            sims = {pe: f.result() for pe, f in builds.items()}
        else:
            sims = {pe: sim_dir / f'pe{pe}-cache64' / 'obj/Vv1_tb' for pe in sim_targets}
        jobs = []
        for name in args.sv:
            path, ports, masks = WORKLOADS[name]
            offsets = mappings(name, ports)
            source = ROOT / path
            models = {pe: compile_model(source, name, {}, mode='PLE' if pe else 'RV32IM', ple_lanes=pe,
                                        ple_code_depth=1024, tile_replicas=REPLICAS) for pe in pes | {0}}
            for side in args.sizes:
                case = work / name / str(side)
                case.mkdir(parents=True)
                expected = reference(case, name, source, ports, masks, offsets, models[0], side, side)
                for mode in args.modes:
                    pe = int(mode[-1]) if mode != 'cpu' else 0
                    jobs.append(pool.submit(measure, args, case, name, models[pe], mode, sims[pe or 8],
                                            side, side, masks, offsets, expected))
        results = [job.result() for job in jobs]
    clocks = {(r['sv_file'], r['rows'], r['mode']): r['clocks'] for r in results}
    for row in results:
        for mode, key in (('cpu', 'speedup_vs_cpu'), (f"ple{row['pe']}", 'speedup_vs_managed')):
            reference_clocks = clocks.get((row['sv_file'], row['rows'], mode))
            row[key] = round(reference_clocks / row['clocks'], 5) if reference_clocks else ''
    with (args.output or work / 'results.csv').open('w') as out:
        writer = csv.DictWriter(out, results[0].keys(), lineterminator='\n')
        writer.writeheader()
        writer.writerows(results)


if __name__ == '__main__':
    main()
