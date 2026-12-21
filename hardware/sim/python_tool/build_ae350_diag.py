"""Build the three PSC-OS diagnostics and verify their MMIO sequences on the EXTS bench."""
import argparse
import os
from pathlib import Path
import shutil
import struct
import subprocess

from test_ae350_nn import (ROOT, Model, PleModel, elaborate, reference, source_file,
                           state_reference, stimulus, write_program_trace, write_trace)
from simulate import firmware
from ple.compiler.backend import OP
from ple.compiler.schedule import NOP


def temp_probe(base, invert):
    # Fill all TEMP words, then read 64 through different lanes, with no intervening stores.
    values = [(0x913ace57 + i * 0x9e3779b9) & 0xffffffff for i in range(128)]
    if invert:
        values = [v ^ 0xffffffff for v in values]
    code = [(OP['imm'] << 58) | (31 << 53) | (i << 46) | v for i, v in enumerate(values)]
    indices = [(base + i) ^ 7 for i in range(64)]
    code += [(OP['out'] << 58) | (31 << 53) | (i << 46) | (idx << 38)
             for i, idx in enumerate(indices)]
    code += [(OP['end'] << 58) | 1] + [NOP]*7
    return code, [values[idx] for idx in indices]


def build(work, elf):
    source = source_file('neural_network_large')
    net = elaborate(source, source.stem, {}, work)
    model = Model(net)
    ple = PleModel(net, code_depth=1024, lanes=8, active_lanes=8)
    rows = list(stimulus(model, 64))
    outputs = [[int(x, 16) for x in row]
               for row in reference(work, source, source.stem, model, rows)]
    states = state_reference(work, source, net, ple)
    if (len(states) != 64 or list(ple.outputs) != ['out_valid', 'score0', 'score1', 'class1']
            or any(len(s) != 100 or s[:2] != [o[2], o[1]] or max(s[2:]) > 255
                   for s, o in zip(states, outputs))):
        raise ValueError('NN state layout changed')
    names = [s.split('dut.')[1].split('[')[0].strip('}') for s in
             (work/'state-map.txt').read_text().splitlines()]
    if names != ['score1', 'score0'] + ['hidden3']*16 + ['hidden2']*64 + ['hidden1']*16 + ['out_valid', 'valid']:
        raise ValueError('Unexpected state row mapping')
    binary = b''.join(struct.pack('<Q', x) for x in ple.code)
    if binary not in elf.read_bytes():
        raise ValueError('NNPLE program mismatch')
    write_trace(work/'normal.txt', ple, rows, outputs)
    for start, end in [(0, 64), (64, 100)]:
        write_program_trace(work/f'rows{start}.txt', ple.code, ple.input_order, rows, None,
                            [[]]*64, [s[start:end] for s in states], start)
    with (work/'fixture.rs').open('w') as f:
        def table(name, ty, data):
            print(f'static {name}: [{ty}; {len(data)}] = {data};', file=f)
        table('CODE', 'u64', ple.code)
        print(f'const EVAL: u32 = {ple.eval_pc};', file=f)
        table('INPUT', '[u32; 4]', [[r[k] for k in ple.input_order] for r in rows])
        table('OUTPUT', '[u32; 4]', outputs)
        table('STATE', '[u8; 98]', [s[2:] for s in states])
        for i, base in enumerate((0, 64, 0, 64)):
            label = 'inv' if i >= 2 else 'temp'
            code, values = temp_probe(base, i >= 2)
            table('TEMP'+str(i), 'u64', code)
            write_program_trace(work/f'{label}{base}.txt', code, ple.input_order, rows[:1], None, [values])

    os_src = ROOT/'software/os_rust/src'
    shutil.copyfile(os_src/'kernel/syscall.rs', work/'syscall.rs')
    shutil.copyfile(ROOT/'SV2Rust/ple/runtime/pscos.rs', work/'transport.rs')
    shutil.copyfile(Path(__file__).with_name('ae350_nn_diag.rs'), work/'main.rs')
    subprocess.run(['rustc', '--edition=2021', '--target=riscv32im-unknown-none-elf',
                    '-Copt-level=s', '-Cpanic=abort', '-Ccodegen-units=1', '-Clto=fat',
                    '-Clink-arg=--nmagic', '-Cstrip=symbols',
                    '-Clink-arg=-L'+str(os_src/'board/psc_one'),
                    '-Clink-arg=-T'+str(ROOT/'SV2Rust/bench/pscos.ld'),
                    'main.rs', '-o', 'app.elf'], cwd=work, check=True)
    image = bytearray((work/'app.elf').read_bytes())
    if len(image) > 48*1024 or binary not in image:
        raise ValueError('Check loader limit and embedded VLIW program')
    image[9:16] = b'PSCTIM1'
    (work/'NNDIAG2.ELF').write_bytes(image)
    print('NNDIAG2.ELF', len(image), 'bytes')


def control(work, name, app):
    d = work/'control'/name
    d.mkdir(parents=True)
    source = source_file(name)
    net = elaborate(source, name, {}, d)
    model = Model(net)
    ple = PleModel(net, code_depth=1024, lanes=8, active_lanes=8)
    rows = list(stimulus(model, 32, continuous_count=name == 'counter'))
    outputs = [[int(x, 16) for x in row] for row in reference(d, source, name, model, rows)]
    state = ple.output_state_rows()
    if state not in ([], [0]) or ple.seeds or ple.async_pc is not None:
        raise ValueError('Unexpected control program')
    write_program_trace(work/(app+'.txt'), ple.code, ple.input_order, rows,
                        None if state else ple.eval_pc, [[]]*32 if state else outputs,
                        outputs if state else None)
    os.environ['APP_NAME'] = app
    os.environ.setdefault('CPU_CLOCK_HZ', '800000000')
    firmware(d, ple, rows, 'elf', use_ple=True)
    shutil.copyfile(d/'app.elf', work/(app+'.ELF'))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--work', type=Path, required=True)
    parser.add_argument('--elf', type=Path, required=True)
    parser.add_argument('--exe', type=Path, required=True)
    args = parser.parse_args()
    work = args.work.resolve()
    work.mkdir(parents=True)
    build(work, args.elf)
    control(work, 'counter', 'CNTPLE')
    control(work, 'alu', 'ALUPLE')
    for case in ['normal', 'rows0', 'rows64', 'temp0', 'temp64', 'inv0', 'inv64', 'CNTPLE', 'ALUPLE']:
        log = work/(case+'.log')
        trace = work/(case+'.txt')
        ticks = int(trace.read_text().splitlines()[0])
        with log.open('w') as out:
            subprocess.run([args.exe.resolve(), f'+trace={trace}', '+runs=2', '+audit'],
                           stdout=out, stderr=subprocess.STDOUT, check=True, cwd=work, timeout=180)
        if log.read_text().splitlines().count(f'PASS ticks={ticks}') != 2:
            raise ValueError(f'Incomplete run in {log}')
        print('PASS', case, '2 x', ticks)


if __name__ == '__main__':
    main()
