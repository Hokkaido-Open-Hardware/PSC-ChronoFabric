"""Check grouped VLIW replay and loop-carried TEMP dependencies on the chip bench."""
import argparse
from pathlib import Path
import random
import subprocess


def slot(op, dst=0, a=0, b=0, c=0, width=32):
    return op << 58 | (width-1) << 53 | dst << 46 | a << 38 | b << 30 | c << 22


def run(exe, path, count, dependent, replay, length=None, mixed=None):
    path.mkdir(parents=True)
    rand = random.Random(350)
    old = [[rand.getrandbits(32) for _ in range(8)] for _ in range(count)]
    drive = 0xa55af00f
    first, carry = 44, 7
    if mixed is not None:
        # Compare short-issue operations after a last-slot -> first-slot RAW,
        # while a later slot still needs the old value from the same bundle.
        import sys
        sys.path.insert(0, str(Path(__file__).resolve().parents[3]/'SV2Rust/ple/tests'))
        from pe import expected as reference
        ports = [128+first+i for i in range(8)]
        ops = [(mixed*8+i)%34 for i in range(8)]
        rows = [[slot(0,120+i,ports[i]) for i in range(8)],
                [slot(8,120+i,120+(i-1)%8,ports[i]) for i in range(8)],
                [slot(op,120+i,120+(i-1)%8,ports[7-i],128) for i,op in enumerate(ops)]]
        expected = []
        for line in old:
            summed = [(x+line[i-1])&0xffffffff for i,x in enumerate(line)]
            expected.append([reference(op,summed[i-1],line[7-i],drive) for i,op in enumerate(ops)])
    elif length:
        # PC 127 is the last legal END for grouped replay. Exercise the
        # complete code RAM, including a different operation in each slot.
        ops = [8, 9, 13, 17, 3, 23, 41, 33]
        ports = [128+first+i for i in range(8)]
        rows = [[slot(op, 120+i, ports[i], ports[7-i], 128)
                 for i, op in enumerate(ops)]]
        rows += [[slot(8, 120+i, 120+i, ports[i]) for i in range(8)]] * (length-3)
        expected = []
        mask = 0xffffffff
        pos = drive & 31
        field = (((1 << (1 + ((drive >> 5) & 31))) - 1) << pos) & mask
        for line in old:
            a, b, c, d, e, f, g, h = line
            shift = f & 31
            mixed = [a+h, b-g, (c << shift) | (c >> (32-shift)),
                     int((d ^ (1 << 31)) < (e ^ (1 << 31))), e ^ d,
                     (f & ~field) | ((c << pos) & field),
                     (g & 65535)*(b & 65535), h.bit_count() & 1]
            expected.append([(x+(length-3)*y) & mask for x, y in zip(mixed, line)])
    elif dependent:
        # Read register 120 before its first store in every tile. The
        # store and read are in the same row. TEMP starts at zero here.
        rows = [[slot(8, 120, 120, 128+first+i) if i == 0 else
                 slot(0, 120+i, 128+first+i) for i in range(8)]]
        expected = []
        acc = 0
        for line in old:
            acc = (line[0]+acc) & 0xffffffff
            expected.append([acc, *line[1:]])
    else:
        # Rotate sources, including last-slot to first-slot RAW.
        # Every destination is overwritten within the following row.
        rows = [[slot(8, 120+i, 128+first+i, 128+carry) for i in range(8)],
                [slot(20, 120+i, 120+(i-1)%8, 120+i, 128, 13) for i in range(8)],
                [slot(34, 16+i) | (i+10) for i in range(8)],
                [slot(41, 120+i, 120+i, 16+i) for i in range(8)]]
        expected = []
        for t, line in enumerate(old):
            prev = (old[t-1][7] >> 17) & 1
            v = [x+prev for x in line]
            expected.append([(((v[i-1] & ~drive) | (v[i] & drive)) & 8191)*(i+10)
                             for i in range(8)])
    rows.extend([[slot(37, i, 120+i) for i in range(8)], [slot(38)]+[slot(63)]*7])

    def put(addr, word):
        return f'1 {addr} {word & 0xffffffff:x} ffffffff'

    setup = [put(12, 1), put(40, 1 << 31)]
    for row in rows:
        for op in row:
            setup.extend([put(44, op), put(44, op >> 32)])
    setup.extend([put(152, (count-1) | 7 << 12 | 17 << 15 | 17 << 20),
                  put(156, first | carry << 6), put(24, 0), put(28, drive)])
    launch = [put(148, 0x5c | replay), put(160, (count-1)<<12), put(164, 0), '0 180 0 ffffffff']
    with (path/'mmio.txt').open('w') as f:
        print(1, len(setup), *setup, len(launch), *launch, sep='\n', file=f)
    with (path/'states.txt').open('w') as f:
        print(count, file=f)
        for line in old+expected:
            print(''.join(f'{x:08x}' for x in line[::-1]), file=f)
    log = path/'simulation.log'
    with log.open('w') as f:
        subprocess.run([exe, '+trace=mmio.txt', '+stream=states.txt'], cwd=path,
                       stdout=f, stderr=subprocess.STDOUT, check=True, timeout=120)
    results = log.read_text().splitlines()
    assert 'PASS ticks=1' in results and f'STREAM 0 0 {count*len(rows)}' in results
    # With snn_profile.sv bound, also check that the fast path was really used.
    if any(r.startswith('CONFIG ') for r in results):
        grouped = any(r.startswith('GROUP ') for r in results)
        assert grouped == (replay and count >= 10 and not dependent and len(rows) <= 128)
    return next(int(r.split()[3]) for r in results if r.startswith('SAMPLE 0 '))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--exe', type=Path, required=True)
    parser.add_argument('--work', type=Path, required=True)
    args = parser.parse_args()
    for dep, n in [(False, 9), (False, 10), (False, 19), (True, 19)]:
        times = [run(args.exe.resolve(), args.work/f'{dep}-{n}-{r}', n, dep, r) for r in (0,1)]
        print('PASS dependent', dep, 'tiles', n, 'cycles without/with replay', times)
    for length in (128, 129):
        times = [run(args.exe.resolve(), args.work/f'mixed-{length}-{r}', 18, False, r, length)
                 for r in (0, 1)]
        print('PASS mixed slots, rows', length, 'cycles without/with replay', times)

    for case in range(5):
        cycles = run(args.exe.resolve(), args.work/f'short-{case}', 18, False, 1, mixed=case)
        print('PASS mixed RAW/WAR', case, cycles)
