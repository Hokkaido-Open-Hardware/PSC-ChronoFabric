"""Build and check the CPU and SYS_PLE versions of the existing LIF ring."""
import argparse
from pathlib import Path
import shutil
import subprocess
import sys

from evaluate import HERE, NEURONS, ROOT, SWEEPS, check, sweep
from simulate import reference
from sv2rust import elaborate, Model
from ple.compiler.backend import PleModel

sys.path.insert(0, str(ROOT/'hardware/sim/python_tool'))
from test_ae350_nn import write_program_trace


def build(work, name, model, drives, expected):
    src = ROOT/'software/os_rust/src'
    ple = name in ('SNNPLE', 'SNNTIME')
    d = work/name
    d.mkdir()
    shutil.copyfile(src/'kernel/syscall.rs', d/'syscall.rs')
    shutil.copyfile(HERE/'pscos.rs', d/'main.rs')
    (d/'circuit.rs').write_text(model.pscos_rust() if ple else model.rust())
    (d/'vectors.rs').write_text(f'''
const NAME: &str = "{name}";
const STEPS: usize = {len(drives)};
const TILES: usize = {NEURONS // 32};
static DRIVES: [[u32;2];STEPS] = {drives};
static EXPECTED: [[u32;8];STEPS] = {expected};
''')
    flags = ['rustc','--edition=2021','--target=riscv32im-unknown-none-elf',
             '-Copt-level=s','-Cpanic=abort','-Ccodegen-units=1']
    subprocess.run([*flags, '--crate-type=rlib', 'circuit.rs'], cwd=d, check=True)
    cfg = ['--cfg','ple'] if ple else []
    if name == 'SNNTIME':
        cfg += ['--cfg','timed']
    subprocess.run([*flags, *cfg, '-Clto=fat',
                    '-Clink-arg=--nmagic','-Cstrip=symbols','-Clink-arg=-L'+str(src/'board/psc_one'),
                    '-Clink-arg=-T'+str(ROOT/'SV2Rust/bench/pscos.ld'), '--extern',
                    'circuit=libcircuit.rlib','main.rs','-o','app.elf'],cwd=d,check=True)
    data = bytearray((d/'app.elf').read_bytes())
    if len(data) > 48*1024:
        raise ValueError('ELF exceeds PSC-OS limit')
    data[9:16] = b'PSCTIM1'
    (work/(name+'.ELF')).write_bytes(data)
    print(name, len(data), 'bytes')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--work', required=True, type=Path)
    parser.add_argument('--exe', type=Path, required=True)
    args = parser.parse_args()
    d = args.work.resolve()
    d.mkdir(parents=True)
    if NEURONS % 32 or not 1 <= len(SWEEPS) <= 32:
        raise ValueError('Requires whole tiles and 1..32 sweeps')
    # Check all original clock edges, including ready, valid, done and ID.
    check(d/'reference', NEURONS, exercise_reset=False)
    src = HERE/'spiking_neural_network_ple.sv'
    net = elaborate(src, src.stem, {}, d)
    cpu = Model(net)
    ple = PleModel(net, lanes=8, active_lanes=8, code_depth=1024)
    if ple.lanes != 8 or ple.words or ple.seeds or ple.async_pc is not None:
        raise ValueError('Unexpected tile program')
    drives, expected, rows = [], [], []
    state = [0]*NEURONS
    for drive, mask in SWEEPS:
        packed = sum(drive << (8*i) for i in range(8) if mask & (1<<i))
        drives.append([packed & 0xffffffff, packed >> 32])
        state = sweep(state, drive, mask)
        # The existing reset and drive masks are periodic. Prove that all
        # tiles share this reference before compressing the comparison table.
        if state != state[:32] * (NEURONS//32):
            raise ValueError('Need non-periodic expected state')
        expected.append([int.from_bytes(state[i:i+4], 'little') for i in range(0,32,4)])
    for warmup in (True, False):
        old = [0]*8
        for t, (even, odd) in enumerate(drives):
            rows.append(dict(predecessor=0 if warmup else old[-1] >> 31, drive_even=even,
                             drive_odd=odd, **{f'old{i}':v for i,v in enumerate(old)}))
            if warmup:
                old = list(map(lambda v: int(v, 16), reference(d, src, src.stem, cpu, rows[-1:])[0]))
            else:
                old = expected[t]
    out = [[int(v,16) for v in x] for x in reference(d,src,src.stem,cpu,rows)]
    if out[len(SWEEPS):] != expected:
        raise ValueError('Tile and ring differ')
    write_program_trace(d/'SNNPLE.txt', ple.code, ple.input_order, rows, ple.eval_pc, out)
    with (d/'SNNPLE.log').open('w') as log:
        subprocess.run([args.exe.resolve(), '+trace='+str(d/'SNNPLE.txt'), '+audit', '+runs=2'],
                       stdout=log,stderr=subprocess.STDOUT,cwd=d,check=True)
    if (d/'SNNPLE.log').read_text().splitlines().count(f'PASS ticks={len(rows)}') != 2:
        raise ValueError('Missing RTL PASS')
    build(d,'SNNCPU',cpu,drives,expected)
    build(d,'SNNPLE',ple,drives,expected)
    build(d,'SNNTIME',ple,drives,expected)


if __name__ == '__main__':
    main()
