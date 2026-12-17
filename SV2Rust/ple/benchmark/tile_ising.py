"""Compare explicit Ising tiles with Python and the original RTL on CPU_V1."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import csv
from itertools import chain
from pathlib import Path
import re
from shutil import copyfile
import subprocess as sp
import tempfile

from ising import SOURCE, TOP, oracle, vectors
from tune import BENCH, HERE, SV, Model, build_image, build_simulator, elaborate, parse_target, profile_tile_testbench, samples
from sv2rust import compile_model

SIZES = [(n, n) for n in (4, 8, 16, 32, 64, 128, 256)]
VERIFY_SIZES = [(1, 1), (3, 5), (5, 7), (4, 4), (8, 8)]
PLE_MODES = ('ple1', 'ple2', 'ple4', 'ple8')
DMA_MODES = ('dma1', 'dma2', 'dma4', 'dma8', 'dma8-cpu-reduce', 'dma8-no-replay')
MODES = ('conventional', 'cpu-tile', *PLE_MODES, *DMA_MODES)
CONFIG = ('threshold_1_to_4', 'threshold_5')
REPLICAS = 8


def stimulus(rows, cols, dwell, sweeps, verify):
    if verify:
        commands, _ = vectors(rows * cols, dwell, ferromagnetic=False)
        return commands
    common = dict(rst=0, start=0, step_en=0, cfg_we=0, cfg_index=0, cfg_data=0, read_index=0)
    return [common | dict(rst=1), common | dict(start=1), *[common | dict(step_en=1)] * (2 * sweeps)]


def pack(outputs):
    busy, done, temp, color, sweeps, energy, count = (
        outputs[key] for key in ('busy', 'done', 'temperature_level', 'color_phase',
                                 'sweep_count', 'energy', 'spin_up_count'))
    return (busy | done << 1 | temp << 2 | color << 5, sweeps, energy, count)


def compare(expected, actual, stride, label):
    if len(expected) != len(actual):
        raise ValueError(f'{label}: {len(actual)} words, expected {len(expected)}')
    for i, (want, seen) in enumerate(zip(expected, actual)):
        if want != seen:
            raise ValueError(f'{label}: snapshot {i // stride} word {i % stride}: {seen:08x} != {want:08x}')


def check_sv(work, rows, cols, dwell, commands, expected, timeout):
    (work / 'vectors').write_text(''.join(
        f"{v['rst']} {v['start']} {v['step_en']} {v['cfg_we']} {v['cfg_index']} {v['cfg_data']}\n"
        for v in commands))
    site = 'dut.row[r].col[c]'
    tb = rf"""
module tb;
    reg clk = 0, rst, start, step_en, cfg_we;
    reg [31:0] cfg_index;
    reg [3:0] cfg_data;
    wire busy, done, color_phase;
    wire [2:0] temperature_level;
    wire [31:0] sweep_count, energy, spin_up_count;
    wire [31:0] state[0:{rows * cols - 1}];
    {TOP} #(.ROWS({rows}), .COLS({cols}), .SWEEPS_PER_TEMP({dwell}))
        dut(.read_index(32'd0), .spin_read(), .*);
    for (genvar r = 0; r < {rows}; r++) begin : observe_row
        for (genvar c = 0; c < {cols}; c++) begin : observe_col
            assign state[r * {cols} + c] =
                {{11'd0, {site}.h, {site}.j_s, {site}.j_e, {site}.prng, {site}.q}};
        end
    end
    integer fd, tick, i;
    initial begin
        fd = $fopen("vectors", "r");
        for (tick = 0; tick < {len(commands)}; tick++) begin
            if ($fscanf(fd, "%d %d %d %d %d %d", rst, start, step_en, cfg_we, cfg_index, cfg_data) != 6)
                $fatal(1, "missing vector %d", tick);
            #1; clk = 1; #1;
            $display("%08x\n%08x\n%08x\n%08x",
                {{26'd0, color_phase, temperature_level, done, busy}}, sweep_count, energy, spin_up_count);
            for (i = 0; i < {rows * cols}; i++) $display("%08x", state[i]);
            clk = 0;
        end
        $finish(0);
    end
endmodule
"""
    (work / 'tb.sv').write_text(tb)
    sp.run(['iverilog', '-g2012', '-s', 'tb', '-o', 'reference', SOURCE, 'tb.sv'],
           cwd=work, timeout=timeout, check=True)
    trace = sp.check_output(['vvp', 'reference'], cwd=work, text=True, timeout=timeout)
    compare(expected, [int(word, 16) for word in trace.split()], rows * cols + 4, str(work))
    print(f'PASS SV {rows}x{cols}: {len(commands)} full snapshots', flush=True)


def baseline(work, rows, cols, dwell, timeout):
    params = dict(ROWS=rows, COLS=cols, SWEEPS_PER_TEMP=dwell)
    module = elaborate(SOURCE, TOP, params, work, timeout=timeout)
    model = Model(module)
    lines = [f'impl Circuit {{ pub fn debug_grid(&self, out: &mut [u32; {rows * cols}]) {{']
    for r in range(rows):
        for c in range(cols):
            ports = [module['netnames'][f'row[{r}].col[{c}].{name}']['bits']
                     for name in ('q', 'prng')]
            lines.append(f'out[{r * cols + c}] = {model.signal(list(chain.from_iterable(ports)))};')
    return model.rust() + '\n'.join(lines) + '\n} }\n', 4 * len(model.regs)


def inputs_source(commands, rows, cols, dwell, tile_rows, tile_cols):
    text = [f'const {key}: {"u32" if key == "DWELL" else "usize"} = {value};'
            for key, value in dict(ROWS=rows, COLS=cols, TILE_ROWS=tile_rows,
                                   TILE_COLS=tile_cols, DWELL=dwell).items()]
    text.append('static COMMANDS: &[Command] = &[')
    for cmd in commands:
        flags = sum(cmd[key] << bit for bit, key in enumerate(('rst', 'start', 'step_en', 'cfg_we')))
        text.append(f'Command {{ flags: {flags}, index: {cmd["cfg_index"]}, '
                    f'config: {cmd["cfg_data"]}, sample: true }},')
    return '\n'.join([*text, '];', ''])


def transfers(rows, cols, tile_rows, tile_cols):
    # Each internal edge is read in both directions across the two phases.
    words = 2 * (rows * ((cols - 1) // tile_cols) + cols * ((rows - 1) // tile_rows))
    launches = [0, 0]
    for r in range(0, rows, tile_rows):
        for c in range(0, cols, tile_cols):
            sites = min(rows-r, tile_rows) * min(cols-c, tile_cols)
            odd = (r + c) % 2
            launches[odd] += ((sites + 1) // 2 + REPLICAS - 1) // REPLICAS
            launches[odd ^ 1] += (sites // 2 + REPLICAS - 1) // REPLICAS
    return words * 4, launches


def run_backend(args, mode, pe, sim, directory, experiment, shape, commands, expected, measured):
    rows, cols = shape
    directory.mkdir()
    baseline_mode = mode == 'conventional'
    dma = mode in DMA_MODES
    cfg = 'conventional' if baseline_mode else 'tile_dma' if dma else 'ple' if pe else None
    model = None
    if baseline_mode:
        rust, state = baseline(directory, rows, cols, args.dwell, args.timeout)
    else:
        model = args.kernels[pe, dma]
        rust, state = model.rust(), 4 * rows * cols
    (directory / 'circuit.rs').write_text(rust)
    (directory / 'experiment.rs').write_text(experiment + (
        f"const DMA_REDUCE: bool = {str(mode != 'dma8-cpu-reduce').lower()};\n"
        f"const DMA_REPLAY: bool = {str(mode == 'dma8').lower()};\n" if dma else ''))
    for file in ('tile.rs', 'tile_ple.rs', 'tile_dma.rs', 'mmio.rs'):
        copyfile(SV / 'ple/runtime' / file, directory / file)
    copyfile(SOURCE.with_name('tile.rs'), directory / 'ising_tile.rs')
    copyfile(HERE / 'tile_firmware.rs', directory / 'firmware.rs')
    linker = directory / 'link.ld'
    image_end = '0xf0000' if baseline_mode else '0x80000'
    linker.write_text((BENCH / 'link.ld').read_text().replace('0xc0000', image_end))
    with (directory / 'build.log').open('w') as log:
        image = build_image(directory, 'firmware.rs', linker, firmware_flags=['--cfg', cfg] if cfg else (),
                            timeout=args.timeout, log=log)
    symbols = dict((name, addr) for addr, name in re.findall(r'^(\w+) T (\w+)$',
        sp.check_output(['riscv64-unknown-elf-nm', 'fw'], cwd=directory, text=True), re.M))
    cmd = [sim, '+IMAGE=fw.mem', '+BEGIN=' + symbols['tick_begin'], '+END=' + symbols['tick_end'],
           f'+MAX_CYCLES={args.max_cycles}']
    if mode == 'cpu-tile':
        cmd += ['+KERNEL_BEGIN=' + symbols['kernel_begin'], '+KERNEL_END=' + symbols['kernel_end']]
    with (directory / 'trace.log').open('w') as log:
        sp.run(cmd, cwd=directory, stdout=log, stderr=sp.STDOUT, timeout=args.timeout, check=True)
    log = (directory / 'trace.log').read_text()
    observed = [int(word, 16) for word in re.findall(r'^OUT (\w+)$', log, re.M)]
    stride = rows * cols + 4
    if baseline_mode:
        # Yosys can discard an outward-facing coupling on a boundary.
        # The conventional model exports its entire spin and PRNG state.
        expected = [word if i % stride < 4 else word & 0x1ffff for i, word in enumerate(expected)]
    compare(expected, observed, stride, str(directory))
    windows, counters = samples(log, 'TICK'), samples(log, 'TILE')
    if len(windows) != len(commands) or len(counters) != len(commands):
        raise ValueError(f'{directory}: incomplete timing')
    halo, launches = transfers(rows, cols, *args.tile)
    code_words = len(model.code) if model else 0
    if any(writes != code_words * 2 for _, writes, *_ in counters):
        raise ValueError(f'{directory}: PLE upload was missing or repeated')
    expected_launches = [1, 1] if dma else launches if pe else [0, 0]
    if any(counters[i][0] != expected_launches[color] for i, color in measured):
        raise ValueError(f'{directory}: incorrect launch count')
    totals = [sum(values) for values in zip(*(counters[i] for i, _ in measured))]
    (starts, _, ple_clocks, cpu_kernel, ihit, imiss, dhit, dmiss, phit, pmiss,
     mmio, dram, ple_dram, conflicts, alu, tile_runs) = totals
    if dma and tile_runs != len(measured) * (((rows + 3) // 4) * ((cols + 3) // 4)):
        raise ValueError(f'{directory}: incorrect internal tile count')
    total_cycles = sum(windows[i][0] for i, _ in measured)
    sweeps = len(measured) / 2
    if not sweeps:
        raise ValueError('no enabled half-sweeps')
    cycles = total_cycles / sweeps
    ratio = lambda hit, miss: round(100 * hit / (hit + miss), 4) if hit + miss else ''
    print(f'PASS {rows}x{cols} {mode}: {len(windows)} full snapshots, {cycles:.1f} clocks/sweep', flush=True)
    return dict(rows=rows, cols=cols, mode=mode, status='measured', snapshots=len(commands),
                measured_sweeps=sweeps, cycles_per_sweep=round(cycles, 3),
                cycles_per_site=round(cycles / (rows * cols), 4),
                sweeps_s_60mhz=round(60e6 / cycles, 3), sweeps_s_1ghz=round(1e9 / cycles, 3),
                ple_rows=model.rows if model else 0, ple_code_bytes=8 * code_words,
                state_bytes=state, ple_scratch_bytes=8 * model.state_words if pe else 0,
                ple_launches_per_sweep=starts / sweeps, halo_bytes_per_sweep=0 if baseline_mode else halo,
                ple_io_bytes_per_sweep=(starts / sweeps) * 4 * (model.inputs * REPLICAS + model.shared +
                                                               model.outputs * REPLICAS) if pe and not dma else 0,
                cpu_management_cycles_per_sweep=round((total_cycles - ple_clocks - cpu_kernel) / sweeps, 3)
                if not baseline_mode else '',
                icache_hit_pct=ratio(ihit, imiss), dcache_hit_pct=ratio(dhit, dmiss),
                ple_cache_hit_pct=ratio(phit, pmiss), firmware_bytes=image,
                ple_tiles_per_sweep=tile_runs / sweeps if dma else starts / sweeps,
                ple_mmio_bytes_per_sweep=4 * mmio / sweeps,
                sdram_bytes_per_sweep=4 * dram / sweeps,
                ple_sdram_bytes_per_sweep=32 * ple_dram / sweeps,
                ple_bank_conflict_cycles_per_sweep=conflicts / sweeps,
                pe_busy_pct=round(100 * alu / (pe * total_cycles), 4) if pe else '')


def dimension(text):
    try:
        parts = tuple(map(int, text.lower().split('x')))
        if len(parts) == 1:
            parts *= 2
        if len(parts) == 2 and min(parts) > 0:
            return parts
    except ValueError:
        pass
    raise argparse.ArgumentTypeError('expected N or RxC with positive dimensions')


def run(args):
    work = args.work.resolve()
    work.mkdir(parents=True)
    tempfile.tempdir = str(work)
    if any(mode in DMA_MODES for mode in args.modes):
        if args.tile != (4, 4):
            raise ValueError('the Ising DMA workload uses 4x4 checkerboard tiles')
        if any(max(shape) > 65535 for shape in args.sizes):
            raise ValueError('DMA grid dimensions must fit in 16 bits')
    modes = [(mode, int(mode[3]) if mode in DMA_MODES else
              int(mode[-1]) if mode in PLE_MODES else 0) for mode in args.modes]
    args.kernels = {
        (pe, dma): compile_model(
            SOURCE.with_name('tile_site.sv'), 'dma_site' if dma else 'tile_site', {},
            mode='PLE' if pe else 'RV32IM', ple_lanes=pe, ple_code_depth=1024,
            tile_replicas=REPLICAS, tile_shared=CONFIG)
        for pe, dma in sorted({(pe, mode in DMA_MODES) for mode, pe in modes
                               if mode != 'conventional'})
    }
    targets = {pe or 8 for _, pe in modes}
    sim_dir = args.sim_dir.resolve() if args.sim_dir else work / 'sim'
    if not args.sim_dir:
        sim_dir.mkdir()
        tb = profile_tile_testbench(sim_dir)
    rows_csv = []
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        sims = {pe: pool.submit(build_simulator, sim_dir, parse_target(f'{pe}:64'), tb,
                                tile_dma=any(mode in DMA_MODES for mode, _ in modes))
                for pe in targets} if not args.sim_dir else {}
        jobs = []
        for rows, cols in args.sizes:
            case = work / f'{rows}x{cols}'
            case.mkdir()
            commands = stimulus(rows, cols, args.dwell, args.sweeps, args.verify)
            previous = (0, 0, 0, 0)
            expected = []
            measured = []
            for i, (out, words) in enumerate(oracle(commands, rows, cols, args.dwell, include_state=True)):
                cmd = commands[i]
                if previous[0] & 1 and cmd['step_en'] and not cmd['rst']:
                    measured.append((i, previous[0] >> 5 & 1))
                previous = pack(out)
                expected.extend(previous)
                expected.extend(words)
            if rows * cols <= args.sv_max:
                check_sv(case, rows, cols, args.dwell, commands, expected, args.timeout)
            experiment = inputs_source(commands, rows, cols, args.dwell, *args.tile)
            for mode, pe in modes:
                if mode == 'conventional' and rows * cols > args.baseline_max:
                    rows_csv.append(dict(rows=rows, cols=cols, mode=mode, status='baseline budget'))
                    continue
                physical = pe or 8
                sim = sims[physical].result() if sims else sim_dir / f'pe{physical}-cache64/obj/Vv1_tb'
                directory = case / mode
                job = pool.submit(run_backend, args, mode, pe, sim, directory, experiment,
                                  (rows, cols), commands, expected, measured)
                jobs.append((rows, cols, mode, directory, job))
        for rows, cols, mode, directory, job in jobs:
            try:
                rows_csv.append(job.result())
            except sp.TimeoutExpired as error:
                rows_csv.append(dict(rows=rows, cols=cols, mode=mode, status='time limit'))
                print(f'TIMEOUT {rows}x{cols} {mode}: {error.cmd[0]}', flush=True)
            except sp.CalledProcessError:
                build_log = directory / 'build.log'
                if mode != 'conventional' or not build_log.exists() or 'firmware overlaps stack' not in build_log.read_text():
                    raise
                rows_csv.append(dict(rows=rows, cols=cols, mode=mode, status='firmware size limit'))
                print(f'CAPACITY {rows}x{cols} {mode}: exceeds firmware region', flush=True)
    baselines = {(r['rows'], r['cols'], r['mode']): r['cycles_per_sweep']
                 for r in rows_csv if r['status'] == 'measured'}
    for row in rows_csv:
        if row['status'] == 'measured':
            comparisons = ['conventional', 'cpu-tile']
            if row['mode'] in DMA_MODES:
                comparisons.append('ple' + row['mode'][3])
            for name in comparisons:
                baseline_cycles = baselines.get((row['rows'], row['cols'], name))
                row['speedup_vs_' + name] = round(baseline_cycles / row['cycles_per_sweep'], 5) if baseline_cycles else ''
    fields = list(dict.fromkeys(chain.from_iterable(row.keys() for row in rows_csv if row['status'] == 'measured')))
    if not fields:
        fields = ['rows', 'cols', 'mode', 'status']
    output = args.output or work / 'results.csv'
    with output.open('w') as file:
        csv_rows = csv.DictWriter(file, fieldnames=fields, lineterminator='\n')
        csv_rows.writeheader()
        csv_rows.writerows(sorted(rows_csv, key=lambda r: (r['rows'], r['cols'], MODES.index(r['mode']))))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--work', required=True, type=Path)
    parser.add_argument('--sim-dir', type=Path)
    parser.add_argument('--output', type=Path)
    parser.add_argument('--sizes', type=dimension, nargs='+',
                        help='matrix sizes (defaults to 4..256, or small cases with --verify)')
    parser.add_argument('--tile', type=dimension, default=(4, 4))
    parser.add_argument('--modes', nargs='+', choices=MODES, default=('conventional', 'cpu-tile', *PLE_MODES))
    parser.add_argument('--verify', action='store_true', help='exercise complete cooling, restart and configuration')
    parser.add_argument('--dwell', type=int, default=1)
    parser.add_argument('--sweeps', type=int, default=1)
    parser.add_argument('--sv-max', type=int, default=4096, help='maximum sites for Icarus RTL checks')
    parser.add_argument('--baseline-max', type=int, default=1024, help='maximum sites for unrolled CPU compilation')
    parser.add_argument('--max-cycles', type=int, default=500_000_000)
    parser.add_argument('--timeout', type=int, default=180, help='seconds per tool invocation')
    parser.add_argument('--jobs', type=int, default=6)
    args = parser.parse_args()
    if not args.sizes:
        args.sizes = VERIFY_SIZES if args.verify else SIZES
    if (args.dwell < 1 or not 1 <= args.sweeps <= 8 * args.dwell or args.jobs < 1
            or any(r * c > 65536 for r, c in args.sizes)):
        parser.error('require positive dwell/jobs, 1..8*dwell sweeps and at most 65536 sites')
    run(args)


if __name__ == '__main__':
    main()
