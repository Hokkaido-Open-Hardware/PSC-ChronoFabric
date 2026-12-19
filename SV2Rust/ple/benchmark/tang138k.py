"""Measure complete PLE/MMIO steps on the Tang Mega 138K RTL with the AE350 AHB driver."""
import argparse
import csv
import hashlib
import os
import re
import statistics
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / 'SV2Rust'))
import motor_control
from bench_user_rtl import frames
from ple.compiler.backend import PleModel
from simulate import reference, source_file, stimulus
from sv2rust import Model, elaborate

CASES = ('counter', 'alu', 'benchmark', 'comb', 'edge_detector', 'fsm', 'half_add',
         'image_processor', 'logic_gate', 'lut4', 'lut5', 'muldiv_pipe', 'mux',
         'parallel_counter', 'random_logic', 'sequence_fsm', 'shift_register',
         'neural_network', 'stream_signature', 'sha256', 'benchmark_880',
         'image_processor_full', 'motor_control_soc', 'neural_network_large')


def sha_vectors():
    # Exercise the existing SHA-256 core with standard padded messages.
    idle = dict(rst=0, new_message=0, word_valid=0, word_in=0)
    rows = [idle | dict(rst=1)]
    digests = []
    for message in (b'abc', b'', b'abc', bytes(range(55)), bytes(range(56)),
                    bytes(range(64)), bytes(range(129))):
        data = message + b'\x80' + bytes((55-len(message)) % 64) + (8*len(message)).to_bytes(8, 'big')
        for start in range(0, len(data), 64):
            for i in range(start, start+64, 4):
                rows.append(idle | dict(new_message=int(i == 0), word_valid=1,
                                        word_in=int.from_bytes(data[i:i+4], 'big')))
            rows.extend([idle] * 72)
        digests.append((len(rows)-9, hashlib.sha256(message).hexdigest()))
    return rows, digests


def prepare(work, name):
    directory = work / name
    directory.mkdir()
    top = {'benchmark_880': 'benchmark', 'image_processor_full': 'image_processor'}.get(name, name)
    source = source_file(top)
    params = {'LANES': 880} if name == 'benchmark_880' else {}
    motor = name == 'motor_control_soc'
    if motor:
        top = 'motor_ports'
        source = directory / 'motor_ports.sv'
        source.write_text(motor_control.RTL.read_text() + motor_control.WRAPPER)
    netlist = elaborate(source, top, params, directory, flatten=motor)
    base = Model(netlist)
    warmup = 64
    if name == 'sequence_fsm':
        rows = [row for row, _ in frames()]
    elif name == 'sha256':
        rows, digests = sha_vectors()
        warmup = 89
    elif motor:
        rows = [dict(zip(motor_control.PORTS, v)) for v in motor_control.vectors()][:1024]
        warmup = motor_control.WARMUP
    else:
        rows = list(stimulus(base, 1024, continuous_count=name == 'counter'))
        if name == 'image_processor_full':
            for row in rows:
                row.update(en=1, in_valid=15)
    outputs = reference(directory, source, top, base, rows, params=params)
    if len(outputs) != len(rows) or any(len(o) != len(base.outputs) for o in outputs):
        raise ValueError(f"Incomplete reference for {name}")
    if name == 'sha256':
        for pos, expected_digest in digests:
            valid = list(base.outputs).index('digest_valid')
            digest = list(base.outputs).index('digest_word')
            words = outputs[pos:pos+8]
            if not all(int(w[valid], 16) for w in words) or ''.join(w[digest] for w in words) != expected_digest:
                raise ValueError(f"Invalid reference at tick {pos}")
    expected = [int(v, 16) for row in outputs for v in row]
    return directory, netlist, base, rows, expected, warmup


def write_trace(path, model, rows, expected):
    """Replay the register accesses of Circuit::reset, set_inputs, tick and eval_comb."""
    state = model.output_state_rows()
    count = len(model.outputs)
    if len(expected) != count * len(rows):
        raise ValueError("Reference length mismatch")

    def write(addr, data):
        return f"1 {addr} {data & 0xffffffff:x} ffffffff\n"

    def read(addr, value, mask=0xffffffff):
        return f"0 {addr} {value:x} {mask:x}\n"

    def inputs(row):
        result = [write(24, 0)] + [write(28, row[k]) for k in model.input_order]
        if model.async_pc is not None and any(row[k] == pol for k, pol in model.async_resets):
            result.append(write(20, model.async_pc))
        return result

    install = [write(12, 1), write(40, int(bool(model.lanes)) << 31)]
    for word in model.code:
        install += [write(44, word), write(44, word >> 32)]
    install += [write(48, 0)] + [write(52, 0)] * model.words
    install += [write(48, 0)] + [write(80, x) for x in model.seeds]
    install += [read(72, 0)]
    if model.active_lanes != 8:
        install.append(write(136, model.active_lanes))
    install += [read(136, model.active_lanes)] + inputs(dict.fromkeys(model.input_order, 0))
    with path.open('w') as out:
        def emit(group):
            out.write(f"{len(group)}\n")
            out.writelines(group)
        out.write(f"{len(rows)}\n")
        emit(install)
        for tick, row in enumerate(rows):
            group = inputs(row) + [write(20, 0)]
            if model.eval_pc is not None and not state:
                group.append(write(20, model.eval_pc))
            for i, bits in enumerate(model.outputs.values()):
                value = expected[tick * count + i]
                if state:
                    group += [write(48, state[i]), read(52, value, (1 << len(bits)) - 1)]
                else:
                    if count > 1:
                        group.append(write(32, i))
                    group.append(read(36, value))
            emit(group + [read(16, 0)])


def run(fixture, exe, pe):
    directory, netlist, base, rows, expected, warmup = fixture
    name = directory.name
    directory = directory / f'pe{pe}'
    directory.mkdir()
    model = PleModel(netlist, code_depth=1024, lanes=8, active_lanes=pe)
    if model.fallback or model.active_lanes != pe:
        print(name, model.fallback, flush=True)
        return dict(sv_file=name, active_pe=pe, backend='unsupported', reason=model.fallback or model.scalar_reason)
    if list(base.outputs) != list(model.outputs) or set(base.inputs) != set(model.input_order):
        raise ValueError(f"Port mismatch in {name}")
    trace = directory / 'mmio.txt'
    write_trace(trace, model, rows, expected)
    log = directory / 'simulation.log'
    with log.open('w') as out:
        subprocess.run([exe, f'+trace={trace}'], cwd=directory, stdout=out,
                       stderr=subprocess.STDOUT, check=True, timeout=600)
    text = log.read_text()
    samples = [list(map(int, line.split()[1:])) for line in text.splitlines()
               if line.startswith('SAMPLE ')]
    if [s[0] for s in samples] != list(range(-1, len(rows))) or f'PASS ticks={len(rows)}' not in text:
        raise ValueError(f"Incomplete run in {log}")
    _, ns, busy, fetch, reads, writes = zip(*samples[1+warmup:])
    mean_ns = statistics.mean(ns)
    if min(busy) <= 0 or not all(t % 20 == 0 for t in ns):
        raise ValueError(f'Invalid clocks for {name}')
    result = dict(sv_file=name, active_pe=pe, backend='VECTOR' if model.seeds else 'VLIW' if model.lanes else 'scalar',
                  reason='', code_rows=len(model.code)//(model.lanes or 1),
                  verified_ticks=len(rows), verified_output_words=len(expected), warmup=warmup,
                  measured_ticks=len(ns), install_us=samples[0][1]/1000, first_us=samples[1][1]/1000,
                  mean_us=mean_ns/1000, min_us=min(ns)/1000, max_us=max(ns)/1000,
                  ticks_per_second=1e9/mean_ns, mean_ahb_cycles=mean_ns/20,
                  mean_ple_busy_cycles=statistics.mean(busy), mean_fetch_cycles=statistics.mean(fetch),
                  ple_busy_pct=100*sum(busy)*12.5/sum(ns), axi_line_reads=sum(reads),
                  axi_line_writes=sum(writes))
    print(f'PASS {name} active={pe} {len(rows)} ticks, {mean_ns/1000:.4f} us/tick', flush=True)
    return {k:round(v,6) if isinstance(v,float) else v for k,v in result.items()}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--csv', type=Path, required=True)
    parser.add_argument('--work', type=Path, required=True)
    parser.add_argument('--jobs', type=int, default=4)
    parser.add_argument('--exe', type=Path, help='Existing build_AE350_SV executable')
    parser.add_argument('--cases', choices=CASES, nargs='+', default=CASES)
    args = parser.parse_args()
    csv_path = args.csv.resolve()
    if csv_path.exists():
        parser.error('Choose a new CSV path')
    work = args.work.resolve()
    work.mkdir(parents=True, exist_ok=True)
    os.chdir(ROOT)
    tempfile.tempdir = str(work)
    os.environ.update(TMPDIR=str(work), CCACHE_DIR=str(work/'ccache'), CCACHE_TEMPDIR=str(work))
    exe = args.exe
    if not exe:
        build = work/'build.log'
        with build.open('w') as out:
            subprocess.run(['make', '-C', 'hardware/sim', '-f', 'makefiles/Makefile.tang138k.cpu',
                            'build_AE350_SV', f'TEST_BUILD_ROOT={work}'],
                           stdout=out, stderr=subprocess.STDOUT, check=True)
        exe = Path(re.search(r'^BENCH_EXE=(.+)$', build.read_text(), re.M)[1])
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        def both(name):
            fixture = prepare(work, name)
            return [run(fixture, exe.resolve(), pe) for pe in (8, 1)]
        results = [row for pair in pool.map(both, args.cases) for row in pair]
    with csv_path.open('x', newline='') as out:
        writer = csv.DictWriter(out, fieldnames=list(dict.fromkeys(k for r in results for k in r)),
                                lineterminator='\n')
        writer.writeheader()
        writer.writerows(results)


if __name__ == '__main__':
    main()
