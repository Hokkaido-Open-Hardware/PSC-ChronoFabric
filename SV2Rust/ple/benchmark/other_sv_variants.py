"""Measure existing stateful SV parameters on CPU_V1 and an 8 PE SDRAM PLE."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import csv
import json
import re
from pathlib import Path
import tempfile

from tune import ROOT, build_simulator, measure, parse_target, prepare_case
from simulate import reference
from sv2rust import Model, elaborate


TARGET = parse_target('8:64')
TICKS = 1024
WARMUP = 64
CASES = [('image_processor', 'LANES', count) for count in (1, 2, 4, 8)]
CASES += [('stream_signature', 'STAGES', count) for count in (64, 256, 512, 880, 1024)]


def image_inputs(path, lanes):
    mask = (1 << (lanes * 8)) - 1
    samples = []
    state = 0xcafe_8569_2b71_4321
    for tick in range(TICKS):
        state = (state * 6_364_136_223_846_793_005 + 1) & ((1 << 64) - 1)
        samples.append(dict(rst=int(tick == 0), en=1, in_valid=(1 << lanes) - 1,
                            rgb_in=(state ^ (state >> 31)) & mask, threshold=(tick * 11) & 255,
                            gain=(16, 24, 32, 12)[(tick // 7) % 4], mode=(tick // 16) % 4))
    path.write_text(json.dumps(samples))


def prepare(work, name, parameter, value):
    case = work / f'{name}-{value}'
    case.mkdir()
    vectors = case / 'input.json' if name == 'image_processor' else None
    if vectors:
        image_inputs(vectors, value)
    source = ROOT / 'user_rtl' / name / f'{name}.sv'
    fixture = prepare_case(case, source, name, {parameter: value}, TICKS, WARMUP, vectors)
    if name == 'image_processor':
        # Every measured tick carries one output pixel per lane. This is
        # checked via the Icarus out_valid word before reporting per-pixel cost.
        _, module, inputs, outputs, warmup = fixture
        ports = module['ports']
        result_ports = [port for port, spec in ports.items() if spec['direction'] == 'output']
        width = sum((len(ports[port]['bits']) + 31) // 32 for port in result_ports)
        valid = sum((len(ports[port]['bits']) + 31) // 32
                    for port in result_ports[:result_ports.index('out_valid')])
        expected = (1 << value) - 1
        assert all(outputs[i * width + valid] == expected for i in range(warmup, len(inputs)))
    return fixture


IMAGE_SPLIT_PORTS = """
module image_processor_split (
    input wire clk, rst, en,
    input wire [7:0] in_valid,
    input wire [31:0] rgb_in_lo, rgb_in_hi,
    input wire [7:0] threshold, gain,
    input wire [1:0] mode,
    output wire [7:0] out_valid,
    output wire [31:0] rgb_out_lo, rgb_out_hi
);
    image_processor image (
        .clk, .rst, .en, .in_valid, .rgb_in({rgb_in_hi, rgb_in_lo}),
        .threshold, .gain, .mode, .out_valid, .rgb_out({rgb_out_hi, rgb_out_lo})
    );
endmodule
"""


def prepare_split(work, original):
    case = work / 'image_processor-split_io-8'
    case.mkdir()
    source = case / 'image_processor_split.sv'
    image = ROOT / 'user_rtl/image_processor/image_processor.sv'
    body, count = re.subn(r'(parameter integer LANES = )4\b', r'\g<1>8', image.read_text())
    assert count == 1, 'expected the original four-lane default'
    source.write_text(body + IMAGE_SPLIT_PORTS)
    _, _, inputs, expected, warmup = original
    split_inputs = []
    for item in inputs:
        split = dict(item)
        pixels = split.pop('rgb_in')
        split['rgb_in_lo'] = pixels & 0xffff_ffff
        split['rgb_in_hi'] = pixels >> 32
        split_inputs.append(split)
    module = elaborate(source, 'image_processor_split', {}, case, flatten=True)
    model = Model(module)
    assert list(model.outputs) == ['out_valid', 'rgb_out_lo', 'rgb_out_hi']
    split_expected = [int(value, 16)
                      for tick in reference(case, source, 'image_processor_split', model, split_inputs)
                      for value in tick]
    assert split_expected == expected, 'port wrapper changed the original eight-lane output'
    return case, module, split_inputs, split_expected, warmup


def result(name, parameter, value, interface, cpu_cycles, ple_cycles):
    if ple_cycles:
        status = 'verified'
    elif name == 'image_processor' and value == 8 and interface == 'original':
        status = 'port exceeds 32 bits'
    else:
        status = 'capacity or backend limit (see benchmark log)'
    return dict(sv_file=name + '.sv', parameter=parameter, value=value, interface=interface,
                verified_ticks=TICKS, measured_ticks=TICKS-WARMUP,
                cpu_cycles_per_tick=cpu_cycles, ple8_cycles_per_tick=ple_cycles,
                speedup=round(cpu_cycles/ple_cycles, 6) if ple_cycles else '',
                cpu_cycles_per_pixel=round(cpu_cycles/value, 6) if name=='image_processor' else '',
                ple8_cycles_per_pixel=round(ple_cycles/value, 6)
                if ple_cycles and name=='image_processor' else '',
                ple_status=status)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--work', type=Path, required=True)
    parser.add_argument('--csv', type=Path)
    args = parser.parse_args()
    work = args.work.resolve()
    work.mkdir(parents=True)
    tempfile.tempdir = str(work)
    sim_dir = work / 'simulation'
    sim_dir.mkdir()
    with ThreadPoolExecutor(max_workers=6) as pool:
        simulator = pool.submit(build_simulator, sim_dir, TARGET)
        fixtures = [(case, pool.submit(prepare, work, *case)) for case in CASES]
        image8 = next(fixture for case, fixture in fixtures if case == ('image_processor', 'LANES', 8))
        runs = []
        for case, fixture in fixtures:
            data = fixture.result()
            sim = simulator.result()
            runs.append((case, 'original', pool.submit(measure, data, TARGET, sim, 0),
                         pool.submit(measure, data, TARGET, sim, 8)))
        split = prepare_split(work, image8.result())
        runs.append((('image_processor', 'LANES', 8), 'split_io',
                     pool.submit(measure, split, TARGET, sim, 0),
                     pool.submit(measure, split, TARGET, sim, 8)))
        results = [result(*case, interface, cpu.result(), ple.result())
                   for case, interface, cpu, ple in runs]
    with (args.csv or work/'results.csv').open('w', newline='') as out:
        writer = csv.DictWriter(out, results[0].keys(), lineterminator='\n')
        writer.writeheader()
        writer.writerows(results)


if __name__ == '__main__':
    main()
