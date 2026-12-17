"""Compare every SNN output edge and measure full sweeps on CPU_V1 RTL."""
import argparse
import csv
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
SV2RUST = ROOT / 'SV2Rust'
sys.path.insert(0, str(SV2RUST))

from benchmark import build_image
from sv2rust import compile_model

TOP = 'spiking_neural_network'
SOURCE = HERE / f'{TOP}.sv'
NEURONS = 100_000
SWEEPS = [(180, 0x81), (90, 0x55), (110, 0x12), (0, 0xff),
          (255, 0xaa), (123, 0x55), (30, 0xff), (0, 0)]
READY, DONE, VALID = 1 << 27, 1 << 26, 1 << 25
HOST_CHECK = '''
use circuit::{Circuit, Inputs};
use std::fs::File;
use std::io::{BufRead, BufReader};

fn main() {
    let mut circuit = Circuit::new();
    let mut edges = 0;
    for line in BufReader::new(File::open("vectors.txt").unwrap()).lines() {
        let line = line.unwrap();
        let (input, expected) = line.split_once(' ').unwrap();
        let input = u32::from_str_radix(input, 16).unwrap();
        let expected = u32::from_str_radix(expected, 16).unwrap();
        circuit.set_inputs(Inputs {
            p_rst: input & 1, p_start: input >> 1 & 1,
            p_drive: input >> 2 & 255, p_drive_mask: input >> 10,
        });
        circuit.tick();
        let out = circuit.get_outputs();
        let actual = out.p_potential | out.p_spike << 7 | out.p_neuron_id << 8
            | out.p_valid << 25 | out.p_done << 26 | out.p_ready << 27;
        assert_eq!(actual, expected, "edge {edges}");
        edges += 1;
    }
    println!("PASS Rust: {edges} edges");
}
'''


def sweep(start_state, drive, mask):
    """Update a snapshot in bulk, using only spikes from that snapshot."""
    result = []
    for index, state in enumerate(start_state):
        old = state & 127
        total = old - old // 4 + (start_state[index - 1] >> 7) * 48
        if mask & (1 << (index % 8)):
            total += drive
        result.append(128 if total >= 128 else total)
    return result


def vector(input_word, output_word):
    return f'{input_word:x} {output_word:x}\n'


def write_vectors(path, neurons, exercise_reset):
    summaries = []
    with path.open('w') as out:
        state = [0] * neurons
        latched = 0
        if exercise_reset:
            # Restart the clear scan partway through. Busy commands are ignored.
            out.write(vector(3, 0))
            if neurons > 1:
                out.write(vector(2 | 255 << 2 | 255 << 10, 0))
        out.write(vector(1, 0))
        words = [0] * (neurons - 1) + [READY]
        for word in words:
            out.write(vector(0, word))
        summaries.append((digest(words), 0))
        if exercise_reset and neurons > 1:
            # Interrupt a sweep with already committed spikes, then clear it.
            out.write(vector(2 | 255 << 2 | 255 << 10, 0))
            out.write(vector(0, VALID | 128))
            out.write(vector(1, 0))
            for word in words:
                out.write(vector(0, word))
        for drive, mask in SWEEPS:
            out.write(vector(mask << 10 | drive << 2 | 2, latched))
            state = sweep(state, drive, mask)
            words = []
            for index, value in enumerate(state):
                latched = index << 8 | value
                word = VALID | latched
                if index == neurons - 1:
                    word |= READY | DONE
                words.append(word)
                # Exercise latched inputs and ignored start pulses while busy.
                out.write(vector(2 | 255 << 2 | 255 << 10 if exercise_reset else 0, word))
            summaries.append((digest(words), sum(value >> 7 for value in state)))
        if exercise_reset:
            out.write(vector(0, READY | latched))
    return summaries


def digest(words):
    result = 0x811c9dc5
    for word in words:
        result = ((result ^ word) * 0x01000193) & 0xffffffff
    return result


def check(work, neurons, *, exercise_reset):
    work.mkdir()
    summaries = write_vectors(work / 'vectors.txt', neurons, exercise_reset)
    model = compile_model(SOURCE, TOP, {'NEURONS': neurons})
    (work / 'circuit.rs').write_text(model.rust())
    (work / 'host.rs').write_text(HOST_CHECK)
    subprocess.run(['iverilog', '-g2012', '-s', 'check', f'-Pcheck.NEURONS={neurons}',
                    '-o', 'check_rtl', SOURCE, HERE / 'check.sv'], cwd=work, check=True)
    subprocess.run(['vvp', 'check_rtl'], cwd=work, check=True)
    subprocess.run(['rustc', '-O', '--crate-type=rlib', 'circuit.rs'], cwd=work, check=True)
    subprocess.run(['rustc', '-O', '--edition=2021', '--extern', 'circuit=libcircuit.rlib',
                    'host.rs'], cwd=work, check=True)
    subprocess.run(['./host'], cwd=work, check=True)
    return summaries


def build_chip(work, *, enable_ple=False, tile_dma=False):
    sim = ROOT / 'hardware/sim'
    # Reuse the board simulator's CPU_V1 source list and build flags.
    make_target = 'snn_sim_inputs: ; @printf "%s\\n" "$(INPUT_FILE_PSCONE)" "$(TOP_COMPILE_ARGS)"'
    sources, flags = subprocess.check_output(
        ['make', '-s', '-f', 'makefiles/Makefile.cpu', '--eval=' + make_target, 'snn_sim_inputs',
         'CPU_VERSION=v1', f'ENABLE_PLE={int(enable_ple)}', 'SIM_FAST=1'], cwd=sim, text=True).splitlines()
    with (work / 'verilator.log').open('w') as log:
        subprocess.run(['verilator', '--binary', '--timing', '--autoflush', '-Wno-fatal', '-j', '4',
                        '--Mdir', work / 'obj', '--top-module', 'chip_tb', *flags.split(),
                        *(['-GTILE_DMA=1'] if tile_dma else []),
                        '-DPSC_SIM_ROM_WORDS=4096', *sources.split(), HERE / 'chip_tb.sv'],
                       cwd=sim, stdout=log, stderr=subprocess.STDOUT,
                       env=dict(os.environ, CCACHE_DISABLE='1'), check=True)
    return work / 'obj/Vchip_tb'


def run_chip(sim, work, report_words, *, extra=()):
    symbols = subprocess.check_output(['riscv64-unknown-elf-nm', 'fw'], cwd=work, text=True)
    marker = {label: re.search(rf'^(\w+) T tick_{label}$', symbols, re.M)[1] for label in ('begin', 'end')}
    with (work / 'cpu.log').open('w') as trace:
        subprocess.run([sim, f'+IMAGE={work / "fw.mem"}', '+BEGIN=' + marker['begin'],
                        '+END=' + marker['end'], '+MAX_CYCLES=1000000000',
                        f'+REPORT_WORDS={report_words}', *extra], cwd=ROOT / 'hardware/sim', stdout=trace,
                       stderr=subprocess.STDOUT, check=True)
    log = (work / 'cpu.log').read_text()
    observed = [int(word, 16) for word in re.findall(r'^OUT (\w+)$', log, re.M)]
    timing = [tuple(map(int, match)) for match in re.findall(r'^TICK (\d+) (\d+)$', log, re.M)]
    return log, observed, timing


def benchmark(work, summaries, sweeps):
    work.mkdir()
    (work / 'circuit.rs').write_bytes((work.parent / 'circuit.rs').read_bytes())
    sim = build_chip(work)
    cases = ['    Inputs { p_rst: 1, p_start: 0, p_drive: 0, p_drive_mask: 0 },']
    cases += [f'    Inputs {{ p_rst: 0, p_start: 1, p_drive: {drive}, p_drive_mask: {mask} }},'
              for drive, mask in SWEEPS[:sweeps]]
    (work / 'sweeps.rs').write_text(f'const NEURONS: u32 = {NEURONS};\n'
                                    f'static COMMANDS: [Inputs; {len(cases)}] = [\n'
                                    + '\n'.join(cases) + '\n];\n')
    (work / 'benchmark.rs').write_text((HERE / 'benchmark.rs').read_text())
    (work / 'measure.s').write_bytes((HERE / 'measure.s').read_bytes())
    image_bytes = build_image(work, 'benchmark.rs')
    print(f'Measuring {sweeps} sweeps of {NEURONS} neurons on PSC_ONE_Chip_sim')
    _, observed, timing = run_chip(sim, work, 3 * len(summaries))
    expected = [word for i, summary in enumerate(summaries) for word in (int(i == 0), *summary)]
    if observed != expected or len(timing) != len(summaries):
        raise ValueError(f'CPU_V1 output or timing differs, see {work / "cpu.log"}')
    print(f'PASS {work.name}: {len(timing) - 1} sweeps of {NEURONS} neurons, image {image_bytes} bytes')
    rows = []
    for i, ((cycles, retired), (checksum, spikes)) in enumerate(zip(timing, summaries)):
        drive, mask = SWEEPS[i - 1] if i else (0, 0)
        rows.append(dict(sweep=i, neurons=NEURONS, drive=drive, mask=f'{mask:02x}',
                         rtl_edges=NEURONS + 1, cpu_cycles=cycles, retired=retired,
                         spikes=spikes, checksum=f'{checksum:08x}'))
        print(rows[-1])
    with (work / 'results.csv').open('w', newline='') as out:
        writer = csv.DictWriter(out, fieldnames=rows[0].keys(), lineterminator='\n')
        writer.writeheader()
        writer.writerows(rows)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--work', type=Path, required=True)
    parser.add_argument('--check-only', action='store_true')
    parser.add_argument('--sweeps', type=int, choices=range(1, len(SWEEPS) + 1), default=3)
    args = parser.parse_args()
    work = args.work.resolve()
    work.mkdir(parents=True, exist_ok=True)
    tempfile.tempdir = str(work)
    for neurons in (1, 13):
        check(work / str(neurons), neurons, exercise_reset=True)
    full = work / str(NEURONS)
    summaries = check(full, NEURONS, exercise_reset=False)
    if not args.check_only:
        benchmark(full / 'chip', summaries[:args.sweeps + 1], args.sweeps)


if __name__ == '__main__':
    main()
