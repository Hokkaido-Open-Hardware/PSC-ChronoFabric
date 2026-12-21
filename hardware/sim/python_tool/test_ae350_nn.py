"""Replay PSC-OS NNPLE installs on the EXTS bench and check optional UART captures."""
import argparse
import csv
import hashlib
from pathlib import Path
import re
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / 'SV2Rust'))
from ple.compiler.backend import PleModel
from simulate import reference, source_file, stimulus
from sv2rust import Model, elaborate


def state_reference(work, source, net, ple):
    # Map each PLE state row to the matching original DFF bits, including
    # the 3-bit valid pipeline. Do not assume Yosys keeps declaration order.
    names = ('score0', 'score1', 'out_valid', 'valid', 'hidden1', 'hidden2', 'hidden3')
    bits = {bit: f'dut.{name}[{i}]' if len(net['netnames'][name]['bits']) > 1 else f'dut.{name}'
            for name in names for i, bit in enumerate(net['netnames'][name]['bits'])}
    fields = ['{' + ','.join(bits[bit] for bit in reversed(q)) + '}'
              for q, _ in ple.regs.values()]
    (work / 'state-map.txt').write_text('\n'.join(f'{i} {s}' for i, s in enumerate(fields)))
    tb = (work / 'reference.sv').read_text()
    display = '$display("STATE' + ' %h'*len(fields) + '", ' + ','.join(fields) + ');'
    (work / 'states.sv').write_text(tb.replace('initial begin', 'always @(negedge clk) ' +
                                               display + '\ninitial begin'))
    subprocess.run(['iverilog', '-g2012', '-s', 'sv2rust_tb', '-o', 'states',
                    source, 'states.sv'], cwd=work, check=True)
    log = subprocess.check_output(['vvp', 'states'], cwd=work, text=True)
    return [[int(x, 16) for x in row.split()[1:]]
            for row in log.splitlines() if row.startswith('STATE ')]


def write_trace(path, ple, rows, outputs, states=None):
    if (ple.lanes != 8 or ple.seeds or ple.async_pc is not None or
            ple.output_state_rows() or ple.eval_pc is None or len(ple.code) != 2064):
        raise ValueError('Unexpected NNPLE program format')
    write_program_trace(path, ple.code, ple.input_order, rows, ple.eval_pc, outputs, states)


def write_program_trace(path, code, inputs, rows, eval_pc, outputs, states=None, start_row=0, *, lanes=8):
    # Mirrors software/os_rust/src/drivers/ple.rs clear(), install(), step().
    # The clear program swaps banks without incrementing the tick counter.
    clear = [(op << 58) | (31 << 53) | (i << 46)
             for op, count in [(34, 128), (37, 64)] for i in range(count)]
    clear += [(38 << 58) | 2] + [0]*(lanes-1)

    def upload(code):
        return [(1, 44, (word >> shift) & 0xffffffff) for word in code for shift in (0, 32)]

    zero = [(1, 48, 0)] + [(1, 52, 0)]*512
    poll = (2, 16, 0)
    install = [(0, 4, 1), (0, 132, 1), (0, 140, 1), (0, 16, 0), (1, 12, 1)]
    install += zero + [(1, 24, 0)] + [(1, 28, 0)]*64 + [(1, 40, 1 << 31)]
    install += upload(clear) + [(1, 20, 0), poll] + zero
    install += [(1, 12, 1), (1, 136, lanes), (1, 40, 1 << 31)] + upload(code)
    install += [(1, 48, 0), poll]
    with path.open('w') as out:
        def emit(commands):
            print(len(commands), file=out)
            for op, offset, value in commands:
                print(f'{op} {offset} {value:x} ffffffff', file=out)
        print(len(rows), file=out)
        emit(install)
        for tick, row in enumerate(rows):
            group = [(1, 24, 0)] + [(1, 28, row[k]) for k in inputs]
            group += [(1, 20, 0)]
            if eval_pc is not None:
                group += [(1, 20, eval_pc)]
            group.append(poll)
            for i, value in enumerate(outputs[tick]):
                group += [(1, 32, i), (0, 36, value)]
            if states is not None:
                for i, value in enumerate(states[tick], start_row):
                    group += [(1, 48, i), (0, 52, value)]
            emit(group + [poll])


def check_uart(path, outputs):
    lines = [line for line in path.read_text().splitlines() if re.search(r'\btick \d+:', line)]
    if len(lines) != len(outputs):
        raise ValueError(f'{path}: expected one complete run, got {len(lines)} ticks')
    errors = []
    for tick, (line, expected) in enumerate(zip(lines, outputs)):
        fields = re.findall(r'p_(\w+): (\d+)', line)
        if (int(re.search(r'\btick (\d+):', line)[1]) != tick or
                [k for k, _ in fields] != ['out_valid', 'score0', 'score1', 'class1']):
            raise ValueError(f'{path}: malformed tick {tick}: {line}')
        got = [int(v) for _, v in fields]
        if got != expected:
            errors.append((tick, got, expected))
    print(path, f'{len(errors)} differing ticks', *errors)
    return not errors


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--work', type=Path, required=True)
    parser.add_argument('--exe', type=Path, help='build_AE350_SV executable')
    parser.add_argument('--elf', type=Path, help='verify VLIW bytes in NNPLE.ELF')
    parser.add_argument('--uart', type=Path, nargs='+', help='one unpaced run per file')
    args = parser.parse_args()
    work = args.work.resolve()
    work.mkdir(parents=True)
    source = source_file('neural_network_large')
    net = elaborate(source, source.stem, {}, work)
    base = Model(net)
    ple = PleModel(net, code_depth=1024, lanes=8, active_lanes=8)
    rows = list(stimulus(base, 64))
    outputs = [[int(x, 16) for x in row]
               for row in reference(work, source, source.stem, base, rows)]
    states = state_reference(work, source, net, ple)
    if (list(base.outputs) != ['out_valid', 'score0', 'score1', 'class1'] or
            list(base.outputs) != list(ple.outputs) or len(outputs) != 64 or len(states) != 64 or
            sum(x[0] for x in outputs) != 34 or ple.words != 100):
        raise ValueError('NN fixture changed')
    with (work / 'golden.csv').open('w') as f:
        writer = csv.writer(f, lineterminator='\n')
        writer.writerow(['tick', *base.inputs, *base.outputs])
        for i, row in enumerate(rows):
            writer.writerow([i, *row.values(), *outputs[i]])
    if args.elf:
        data = args.elf.read_bytes()
        if b''.join(struct.pack('<Q', x) for x in ple.code) not in data:
            raise ValueError('ELF does not contain the expected NNPLE code')
        print(args.elf, hashlib.sha256(data).hexdigest())
    for mode, gap, extra in [('normal', 0, None), ('state', 7, states)]:
        trace = work / (mode + '.txt')
        write_trace(trace, ple, rows, outputs, extra)
        if args.exe:
            log = work / (mode + '.log')
            with log.open('w') as out:
                flags = ['+ddr_traffic'] if extra is not None else []
                subprocess.run([args.exe.resolve(), f'+trace={trace}', '+runs=2', '+audit',
                                f'+gap={gap}', *flags], cwd=work, stdout=out, stderr=subprocess.STDOUT,
                               check=True, timeout=180)
            if log.read_text().splitlines().count('PASS ticks=64') != 2:
                raise ValueError(f'Incomplete run in {log}')
            print('PASS', mode, '2 x 64 ticks')
    if args.uart and not all([check_uart(path, outputs) for path in args.uart]):
        sys.exit(1)


if __name__ == '__main__':
    main()
