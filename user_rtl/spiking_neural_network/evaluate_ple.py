"""Run the same SNN tile on CPU_V1 and on the SDRAM PLE in PSC_ONE_Chip_sim."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import csv
from pathlib import Path
import re
from shutil import copyfile
import subprocess
import tempfile

from evaluate import HERE, NEURONS, SWEEPS, build_chip, build_image, check, compile_model, run_chip

TILE = HERE / 'spiking_neural_network_ple.sv'
HARDWARE_PE = 8
PROFILE_FIELDS = ('input_cycles', 'output_cycles', 'between_tiles_cycles', 'fetch_cycles',
                  'operand_cycles', 'store_cycles', 'exec_cycles', 'control_cycles',
                  'cache_read_lines', 'cache_write_lines', 'cache_service_cycles', 'bank_retry_cycles',
                  'mmio_input_words', 'mmio_output_words', 'mmio_starts')

SCHEDULE_SELECTOR = '''
// The comparison runner patches this one ROM word between simulations.
#[no_mangle]
pub static SNN_PIPELINED: u32 = 0;

fn sweep(circuit: &mut Circuit, states: &mut [Tile; TILES],
         drive: [u32; 2], prev: u32, digest: &mut SweepDigest) {
    if unsafe { read_volatile(&SNN_PIPELINED) } == 0 {
        serial_sweep(circuit, states, drive, prev, digest);
    } else {
        pipelined_sweep(circuit, states, drive, prev, digest);
    }
}
'''


def build_firmware(work, neurons, summaries, active, *, compare_pipeline=False, verify_in_window=True):
    work.mkdir()
    model = compile_model(TILE, TILE.stem, {}, mode='PLE' if active else 'RV32IM',
                          ple_lanes=HARDWARE_PE if active else 0, ple_active_lanes=active or None,
                          ple_code_depth=1024)
    code_rows = 0
    if active:
        if (model.fallback or model.scalar_reason or model.lanes != HARDWARE_PE
                or model.eval_pc is None or model.output_state_rows()):
            raise ValueError(f'VLIW unavailable: {model.fallback or model.scalar_reason}')
        code_rows = len(model.code) // model.lanes - model.eval_pc
    (work / 'circuit.rs').write_text(model.rust())
    constructor = 'unsafe { Circuit::attach() }' if active else 'Circuit::default()'
    backend = f'fn open_tile() -> Circuit {{ {constructor} }}\n'
    backend += f'const VERIFY_IN_WINDOW: bool = {str(verify_in_window).lower()};\n'
    if active:
        copyfile(HERE / 'pipeline.rs', work / 'pipeline.rs')
        backend += 'include!("pipeline.rs");\n'
        backend += SCHEDULE_SELECTOR if compare_pipeline else 'use pipelined_sweep as sweep;\n'
    else:
        backend += 'use serial_sweep as sweep;\n'
    (work / 'backend.rs').write_text(backend)
    commands = ['    Command { reset: 1, drive: 0, mask: 0 },']
    commands += [f'    Command {{ reset: 0, drive: {drive}, mask: {mask} }},'
                 for drive, mask in SWEEPS[:len(summaries) - 1]]
    (work / 'sweeps.rs').write_text(f'const NEURONS: usize = {neurons};\n'
                                   'static COMMANDS: &[Command] = &[\n'
                                   + '\n'.join(commands) + '\n];\n')
    for filename in ('benchmark_ple.rs', 'measure.s'):
        copyfile(HERE / filename, work / filename)
    return build_image(work, 'benchmark_ple.rs'), code_rows


def enable_pipeline(serial, pipelined):
    """Keep the same firmware layout and change only the scheduling selector in ROM."""
    symbols = subprocess.check_output(['riscv64-unknown-elf-nm', 'fw'], cwd=serial, text=True)
    symbol = re.search(r'^([\da-f]+) R SNN_PIPELINED$', symbols, re.M)
    if symbol is None:
        raise ValueError('missing PLE scheduling selector in ROM')
    offset = int(symbol[1], 16)
    words = (serial / 'fw.mem').read_text().splitlines()
    if offset % 4 or offset // 4 >= len(words) or words[offset // 4] != '00000000':
        raise ValueError('unexpected PLE scheduling selector in ROM')
    words[offset // 4] = '00000001'
    pipelined.mkdir()
    copyfile(serial / 'fw', pipelined / 'fw')
    (pipelined / 'fw.mem').write_text('\n'.join(words) + '\n')


def measure(work, sim, neurons, summaries, active, image_bytes, code_rows):
    print(f'Measuring {work.name}: {neurons} neurons, {len(summaries) - 1} sweeps, {code_rows} PLE rows/tile')
    trace, actual, timing = run_chip(sim, work, 3 * len(summaries))
    expected = [word for i, result in enumerate(summaries) for word in (int(i == 0), *result)]
    ple = [tuple(map(int, row)) for row in re.findall(r'^PLE (\d+) (\d+) (\d+)$', trace, re.M)]
    profiles = [list(map(int, row.split())) for row in re.findall(r'^PROFILE (.+)$', trace, re.M)]
    if actual != expected or len(ple) != len(timing) or len(timing) != len(summaries) or len(profiles) != len(timing):
        raise ValueError(f'CPU/PLE measurement differs from reference, see {work / "cpu.log"}')
    results = []
    tiles = (neurons + 31) // 32
    for i, ((cycles, retired), (pe, ple_cycles, ple_rows), (checksum, spikes)) in enumerate(
            zip(timing, ple, summaries)):
        expected_rows = tiles * code_rows if i else 0
        if ple_rows != expected_rows or bool(ple_cycles) != bool(expected_rows) or (active and pe != active):
            raise ValueError(f'unexpected PLE activity in sweep {i}, see {work / "cpu.log"}')
        launches = tiles if i and active else 0
        if profiles[i][-3:] != [11 * launches, 8 * launches, launches]:
            raise ValueError(f'unexpected PLE MMIO traffic in sweep {i}, see {work / "cpu.log"}')
        drive, mask = SWEEPS[i - 1] if i else (0, 0)
        results.append(dict(backend=work.name, sweep=i, neurons=neurons, drive=drive, mask=f'{mask:02x}',
                            tiles=tiles if i else 0, cpu_cycles=cycles, cpu_retired=retired,
                            active_pe=active if i else 0, ple_cycles=ple_cycles, ple_rows=ple_rows,
                            spikes=spikes, checksum=f'{checksum:08x}'))
    print(f'PASS {work.name}, {image_bytes} firmware bytes')
    for row in results:
        print(row)
    breakdown = [dict(backend=work.name, sweep=i, cpu_cycles=timing[i][0],
                      **dict(zip(PROFILE_FIELDS, values, strict=True)))
                 for i, values in enumerate(profiles)]
    return results, breakdown


def write_csv(path, rows):
    with path.open('w', newline='') as out:
        writer = csv.DictWriter(out, rows[0].keys(), lineterminator='\n')
        writer.writeheader()
        writer.writerows(rows)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--work', required=True, type=Path)
    parser.add_argument('--neurons', default=NEURONS, type=int)
    parser.add_argument('--sweeps', choices=range(1, len(SWEEPS) + 1), default=3, type=int)
    parser.add_argument('--compare-pipeline', action='store_true',
                        help='measure both PLE schedules using the same firmware layout')
    args = parser.parse_args()
    if not 1 <= args.neurons <= NEURONS:
        parser.error(f'--neurons must be between 1 and {NEURONS}')
    work = args.work.resolve()
    work.mkdir(parents=True, exist_ok=True)
    tempfile.tempdir = str(work)
    summaries = check(work / 'reference', args.neurons, exercise_reset=False)[:args.sweeps + 1]
    platform = work / 'sim'
    platform.mkdir()
    sim = build_chip(platform, enable_ple=True)
    cpu = work / 'cpu'
    ple = work / (f'ple{HARDWARE_PE}-serial' if args.compare_pipeline else f'ple{HARDWARE_PE}')
    cpu_firmware = build_firmware(cpu, args.neurons, summaries, 0)
    ple_firmware = build_firmware(ple, args.neurons, summaries, HARDWARE_PE,
                                  compare_pipeline=args.compare_pipeline)
    targets = [(cpu, 0, cpu_firmware), (ple, HARDWARE_PE, ple_firmware)]
    if args.compare_pipeline:
        pipelined = work / f'ple{HARDWARE_PE}-pipelined'
        enable_pipeline(ple, pipelined)
        targets.append((pipelined, HARDWARE_PE, ple_firmware))
    with ThreadPoolExecutor(max_workers=len(targets)) as pool:
        jobs = [pool.submit(measure, image, sim, args.neurons, summaries, active, *firmware)
                for image, active, firmware in targets]
        results = [job.result() for job in jobs]
    write_csv(work / 'results.csv', [row for result, _ in results for row in result])
    write_csv(work / 'profile.csv', [row for _, profile in results for row in profile])


if __name__ == '__main__':
    main()
