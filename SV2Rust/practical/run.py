"""Cross-check each half cycle before timing the host simulators."""
import argparse
import csv
import os
from pathlib import Path
import random
import statistics
import subprocess
import tempfile
import time

from design import HERE, ROOT, sources, convert

CASES = ('uart', 'spi', 'fifo', 'cpu', 'system')


def stimuli(top):
    rng = random.Random(473)
    for i in range(4096):
        v = rng.getrandbits(32)
        if top == 'spi':
            # Keep the divider stable during each complete transaction.
            v = (v & ~0x500) | ((i % 96 == 1) << 8) | (((i // 96) & 1) << 10)
        yield v


def drivers(work, top, ports):
    (work/'stim.hex').write_text(''.join(f'{v:08x}\n' for v in stimuli(top)))
    for lang, prefix in [('v',''), ('cpp','dut.'), ('rs','o.p_')]:
        template = (HERE/f'driver.{lang}.in').read_text()
        args = ', '.join(prefix+p for p in ports)
        fmt = ' '.join(['{:08x}' if lang == 'rs' else '%08x']*len(ports))
        printer = {'rs': f'println!("{fmt}", {args});', 'cpp': f'printf("{fmt}\\n", {args});',
                   'v': f'$display("{fmt}", {args});'}[lang]
        rotate = {'cpp': '((digest << 5) | (digest >> 27))', 'rs': 'digest.rotate_left(5)',
                  'v': '{digest[26:0], digest[31:27]}'}[lang]
        # Addition carries break the XOR cancellation of identical stimulus periods.
        def mix_port(port):
            value = prefix + port
            if lang == 'rs':
                return f'digest = {rotate}.wrapping_add({value}) ^ 0x9e3779b9;'
            salt = "32'h9e3779b9" if lang == 'v' else '0x9e3779b9u'
            return f'digest = ({rotate} + {value}) ^ {salt};'
        mix = '\n        '.join(map(mix_port, ports))
        (work/f'driver.{lang}').write_text(template.replace('TOP',top).replace('PRINT',printer)
            .replace('MIX',mix)
            .replace('PORTS','wire [31:0] '+', '.join(ports)+';'))
    (work/'Cargo.toml').write_text("""[package]
name = "practical"
version = "0.1.0"
edition = "2021"
[lib]
name = "circuit"
path = "lib.rs"
[[bin]]
name = "simulate"
path = "driver.rs"
""")


def semantic(case, ports, snapshots):
    post = [dict(zip(ports, (int(x, 16) for x in line.split()))) for line in snapshots[::2]]
    if case == 'fifo':
        queue = []
        rng = random.Random(473)
        for i, row in enumerate(post):
            v = rng.getrandbits(32)
            if i % 4096 == 0 or (v >> 10) & 63 == 0:
                queue.clear()
            else:
                pop = bool(v & 512 and queue)
                push = bool(v & 256 and len(queue) < 8)
                if pop:
                    queue.pop(0)
                if push:
                    queue.append(v)
            assert len(queue) == row['pins'] & 15
            if queue:
                assert (row['data'], row['pc']) == (queue[0], queue[0] ^ 0xffffffff)
    elif case == 'uart':
        rng = random.Random(473)
        sent, received = [], []
        tx_state = 0
        for i,row in enumerate(post):
            v = rng.getrandbits(32)
            pins = row['pins']
            if i and tx_state == 0 and (pins >> 13) & 3 == 1:
                sent.append(v & 255)
            tx_state = (pins >> 13) & 3
            if pins & 256:
                received.append(pins & 255)
        assert len(received) > 10 and len(sent) - len(received) <= 1
        assert received == sent[:len(received)]
    elif case == 'spi':
        pins = [r['pins'] for r in post]
        received = 0
        shift = 0
        # The SPI engine detects an SCK transition using a delayed copy.
        # MISO at this system-clock edge is sampled at the previous SCK rise.
        for i, v in enumerate(stimuli(case)):
            if i < 2:
                continue
            prev, old = pins[i-1], pins[i-2]
            if prev & 256 and prev & 1024 and not old & 1024:
                shift = ((shift << 1) | ((v >> 9) & 1)) & 255
            if prev & 256 and not pins[i] & 256:
                assert pins[i] & 255 == shift
                received += 1
        assert received >= 40
    else:
        assert {r['wb_addr'] for r in post} >= {32+5, 32+28}
        # Each loop writes its increment, then its masked result, back to x5.
        counter = [r['wb_data'] for r in post if r['wb_addr'] == 37]
        assert counter[0] == 64 and len(counter) > 10
        value = 64
        for increment, masked in zip(counter[1::2], counter[2::2]):
            assert increment == value+1 and masked == increment & 127
            value = masked
        if case == 'system':
            sent = [r['store_data'] for r in post if r['pins'] & 8192 and r['store_addr'] == 256]
            received = [(r['pins'] >> 1) & 255 for r in post if r['pins'] & 512]
            assert len(received) > 3 and len(sent) - len(received) <= 1
            assert received == sent[:len(received)]
            ram = {}
            for row in post:
                if row['pins'] & 8192 and row['store_addr'] < 64:
                    ram[row['store_addr']] = row['store_data']
                if row['pins'] & 4096:
                    assert ram[row['load_addr']] == row['load_data']
            assert len(ram) == 16
            assert sent == [(65+i) & 127 for i in range(len(sent))]


def compare_original(work, top, sources, reference):
    """Check sv2v against the instrumented SystemVerilog before timing."""
    with (work/'build.log').open('a') as log:
        subprocess.run(['verilator','-Wno-fatal','--cc','--exe','--build','-j','4',
                        '--Mdir','original','--top-module',top,*sources,work/'driver.cpp'],
                       env=dict(os.environ, CCACHE_DISABLE='1'), cwd=work,
                       stdout=log, stderr=subprocess.STDOUT, check=True)
    with (work/'stim.hex').open() as vectors:
        lines = subprocess.check_output([f'original/V{top}','4098','trace'],
                                        stdin=vectors, cwd=work, text=True).splitlines()
    if lines[:-1] != reference:
        raise ValueError(f'{top}: original SystemVerilog trace differs after sv2v')


def measure(case, work, cycles, repeats, profile):
    def build(args, env=None):
        start = time.perf_counter()
        with (work/'build.log').open('a') as log:
            subprocess.run(args, cwd=work, env=env, stdout=log, stderr=subprocess.STDOUT, check=True)
        return time.perf_counter()-start

    transforms, frontends = [], []
    for _ in range(repeats):
        top, frontend, original = sources(case, work)
        frontends.append(frontend)
        start = time.perf_counter()
        model = convert(work, top)
        (work/'lib.rs').write_text(model.rust())
        transforms.append(frontend + time.perf_counter()-start)
    ports = list(model.outputs)
    drivers(work, top, ports)
    engines = {}
    for engine in ['Icarus', 'Verilator', 'Rust', 'Rust-native']:
        builds = []
        for rep in range(repeats):
            dest = f'{engine}-{rep}'
            if engine == 'Icarus':
                elapsed = build(['cc','-shared','-fPIC','-O2','-I/usr/include/iverilog','-o','clock.vpi', HERE/'clock.c'])
                elapsed += build(['iverilog','-L.','-mclock','-g2012','-s','tb','-o','sim','design.v','driver.v'])
                cmd = ['vvp','-M.','sim']
            elif engine == 'Verilator':
                elapsed = build(['verilator','-Wno-fatal','--cc','--exe','--build','-j','4',
                                 '-MAKEFLAGS','OPT_FAST=-O3','--Mdir',dest,'--top-module',top,'-CFLAGS','-O3',
                                 'design.v',work/'driver.cpp'], dict(os.environ, CCACHE_DISABLE='1'))
                cmd = [f'./{dest}/V{top}']
            else:
                env = dict(os.environ, RUSTFLAGS='-C target-cpu=native' if engine == 'Rust-native' else '')
                elapsed = build(['cargo','build','--offline','--release','--target-dir',dest], env)
                cmd = [f'./{dest}/release/simulate']
            builds.append(elapsed)
        engines[engine] = (cmd, statistics.median(builds))

    def simulate(engine, count, trace):
        cmd = engines[engine][0]
        args = [f'+cycles={count}'] if engine == 'Icarus' else [str(count)]
        if trace:
            args.append('+trace' if engine == 'Icarus' else 'trace')
        with (work/'stim.hex').open() as vectors:
            out = subprocess.check_output(['/usr/bin/time','-f','%M','-o','rss',*cmd,*args],
                                          stdin=vectors,cwd=work,text=True)
        lines = out.splitlines()
        checksum, elapsed = lines.pop().split()[1:]
        return lines, checksum, float(elapsed), int((work/'rss').read_text())

    for engine in engines:
        snapshots, _, _, _ = simulate(engine,4098,True)
        if engine == 'Icarus':
            reference = snapshots
            assert len(reference) == 8195
            semantic(case, ports, reference[:8191])
        elif snapshots != reference:
            if len(snapshots) != len(reference):
                raise ValueError(f'{case} {engine}: {len(snapshots)} snapshots')
            index = next(i for i,(a,b) in enumerate(zip(reference,snapshots)) if a != b)
            raise ValueError((case,engine,index,reference[index],snapshots[index]))
    compare_original(work, top, original, reference)
    print(f'{case}: 8195 snapshots matched, {len(model.order)} combinational cells, '
          f'{len(model.layers)} layers, widest layer {max(map(len, model.layers))}, '
          f'{len(model.regs)} state words', flush=True)
    rows = []
    for engine, (_, compile_s) in engines.items():
        times, rss = [], []
        for _ in range(repeats):
            _, digest, seconds, peak = simulate(engine,cycles,False)
            if not rows and not times:
                expected = digest
            assert digest == expected
            times.append(seconds)
            rss.append(peak)
        sim_s = statistics.median(times)
        if engine == 'Verilator':
            folder = (work/engines[engine][0][0]).parent
            generated = sum(f.stat().st_size for f in folder.iterdir()
                            if f.suffix in ('.cpp','.h') and '__ALL' not in f.name)
        elif engine == 'Icarus':
            generated = (work/'sim').stat().st_size
        else:
            generated = (work/'lib.rs').stat().st_size
        rows.append(dict(case=case,engine=engine,cycles=cycles,seconds=sim_s,
                         cycles_s=round(cycles/sim_s),rss_KiB=statistics.median(rss),
                         compile_s=round(compile_s,4),checksum=digest,
                         convert_s=round(statistics.median(transforms),4) if engine.startswith('Rust') else '',
                         sv2v_s=round(statistics.median(frontends),4),generated_bytes=generated))
    for row in rows:
        row['vs_verilator'] = round(row['cycles_s']/rows[1]['cycles_s'],3)
    if profile and case == 'system':
        build(['cargo','rustc','--offline','--release','--bin','simulate','--target-dir','profile',
               '--','-C','link-arg=-pg'], dict(os.environ, RUSTFLAGS=''))
        exe = 'profile/release/simulate'
        with (work/'stim.hex').open() as vectors:
            subprocess.run([exe, str(1 << 23)], stdin=vectors, cwd=work, check=True)
        subprocess.run(['gprof','-bp',exe,'gmon.out'], cwd=work, check=True)
    return rows


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--case', choices=CASES, action='append')
    p.add_argument('--cycles',type=int,default=262144)
    p.add_argument('--repeats',type=int,default=3)
    p.add_argument('--profile',action='store_true',help='sample the system release build with gprof')
    p.add_argument('--output',type=Path,required=True)
    args = p.parse_args()
    if not __debug__:
        p.error('run without python -O to enable correctness checks')
    if args.cycles < 1 or args.repeats < 1:
        p.error('positive cycles and repeats required')
    (ROOT/'tmp').mkdir(exist_ok=True)
    rows = []
    for case in args.case or CASES:
        with tempfile.TemporaryDirectory(dir=ROOT/'tmp',prefix=case+'-') as directory:
            work = Path(directory)
            try:
                rows.extend(measure(case,work,args.cycles,args.repeats,args.profile))
            except subprocess.CalledProcessError:
                if (work/'build.log').exists():
                    print((work/'build.log').read_text()[-4000:])
                raise
    with args.output.open('w') as f:
        writer = csv.DictWriter(f,fieldnames=rows[0],lineterminator='\n')
        writer.writeheader()
        writer.writerows(rows)


if __name__ == '__main__':
    main()
