"""Compare a DMA-streamed cellular automaton with Icarus on CPU_V1."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import shutil
import subprocess
import tempfile

from tune import HERE, SV, build_image, build_simulator, parse_target
from sv2rust import compile_model


def truth_table(work, source):
    (work / 'truth.sv').write_text("""
module truth;
    reg [4:0] cells;
    wire next_state;
    wire [3:0] score;
    tile_life dut(cells[4], cells[3], cells[2], cells[1], cells[0], next_state, score);
    initial begin
        for (integer i = 0; i < 32; i++) begin
            cells = i; #1;
            $display("%d %d", next_state, score);
        end
    end
endmodule
""")
    subprocess.run(['iverilog', '-g2012', '-s', 'truth', '-o', 'truth', source, 'truth.sv'],
                   cwd=work, check=True)
    return [tuple(map(int, line.split())) for line in
            subprocess.check_output(['vvp', 'truth'], cwd=work, text=True).splitlines()]


def cases(table):
    lines = ['type Case = (usize, usize, &\'static [u8], &\'static [([u8; 70], [u8; 70])]);',
             'const CASES: &[Case] = &[']
    for rows, cols in ((5, 7), (1, 9)):
        grid = [int((r * 7 + c * 5 + (r + c) ** 2) % 11 < 7)
                for r in range(rows) for c in range(cols)]
        lines.append(f'({rows}, {cols}, &{grid}, &[')
        for _ in range(6):
            updated, scores = [], []
            for row in range(rows):
                for col in range(cols):
                    index = 0
                    for dy, dx in ((0, 0), (-1, 0), (1, 0), (0, -1), (0, 1)):
                        y, x = row + dy, col + dx
                        index = index * 2 + (grid[y * cols + x] if 0 <= y < rows and 0 <= x < cols else 0)
                    next_state, score = table[index]
                    updated.append(next_state)
                    scores.append(score)
            grid = updated
            zeros = [0] * (70 - rows * cols)
            lines.append(f'({updated + zeros}, {scores + zeros}),')
        lines.append(']),')
    return '\n'.join([*lines, '];', ''])


def check(work, source, experiment, sim_dir, pe):
    case = work / f'pe{pe}'
    case.mkdir()
    model = compile_model(source, 'tile_life', {}, mode='PLE', ple_lanes=pe, ple_code_depth=1024,
                          tile_replicas=4)
    (case / 'circuit.rs').write_text(model.rust())
    (case / 'experiment.rs').write_text(experiment)
    for file in ('tile_dma.rs', 'mmio.rs'):
        shutil.copyfile(SV / 'ple/runtime' / file, case / file)
    shutil.copyfile(HERE / 'tile_dma_test.rs', case / 'firmware.rs')
    with (case / 'build.log').open('w') as log:
        build_image(case, 'firmware.rs', log=log)
    sim = sim_dir / f'pe{pe}-cache64' / 'obj/Vv1_tb'
    if not sim.exists():
        sim = build_simulator(sim_dir, parse_target(f'{pe}:64'), tile_dma=True)
    with (case / 'trace.log').open('w') as trace:
        subprocess.run([sim, '+IMAGE=fw.mem', '+MAX_CYCLES=10000000',
                        '+BEGIN=fffffffc', '+END=fffffff8'],
                       cwd=case, stdout=trace, stderr=subprocess.STDOUT, timeout=180, check=True)
    log = (case / 'trace.log').read_text()
    assert 'OUT 54494c45\n' in log, (pe, log)
    print(f'PASS {pe} PE: cellular automaton, reductions, bounds and recovery', flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--work', required=True, type=Path)
    parser.add_argument('--sim-dir', type=Path)
    parser.add_argument('--pe', type=int, choices=(1, 2, 4, 8), nargs='+', default=(1, 2, 4, 8))
    args = parser.parse_args()
    work = args.work.resolve()
    work.mkdir(parents=True)
    tempfile.tempdir = str(work)
    sim_dir = args.sim_dir.resolve() if args.sim_dir else work / 'sim'
    sim_dir.mkdir(exist_ok=True)
    source = HERE / 'tile_life.sv'
    experiment = cases(truth_table(work, source))
    with ThreadPoolExecutor(max_workers=len(args.pe)) as pool:
        jobs = [pool.submit(check, work, source, experiment, sim_dir, pe) for pe in args.pe]
        for job in jobs:
            job.result()


if __name__ == '__main__':
    main()
