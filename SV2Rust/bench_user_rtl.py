"""Check directed vectors against Icarus and measure generated Rust on CPU_V1."""
import random
import re
import statistics
import subprocess
import tempfile
from pathlib import Path

from benchmark import BENCH, HERE, build_image, simulator
from simulate import reference
from sv2rust import compile_model


def pipeline():
    rng = random.Random(473)
    words = [0, 0x81ffffff, 0x80010203, 0, 0xffffffff, 0x81000001]
    words += [rng.getrandbits(31) | (1 << 31) for _ in range(256)] + [0] * 4
    pending = [0] * 4
    for i, word in enumerate(words):
        rst = int(i in (0, 128))
        a, b, bias, d = word.to_bytes(4, 'little')
        d &= 127
        value = 0
        if word >> 31:
            value = 0x20000 | ((a*b + bias)//d if d else 0x10000)
        if rst:
            pending = [0] * 4
            value = 0
        pending.append(value)
        yield dict(stimulus=word, rst=rst), pending.pop(0)


def crc8(data):
    # Polynomial long division, independent of the RTL byte update.
    residue = int.from_bytes(data, 'big') << 8
    while residue.bit_length() > 8:
        residue ^= 0x107 << (residue.bit_length() - 9)
    return residue


def frames():
    sync = bytes.fromhex('AA 55 AA 7E')
    yield dict(stimulus=0, rst=1), 0
    for length in range(1, 17):
        body = bytes([1 + length % 2, length, *range(length)])
        packet = sync + body + bytes([crc8(body)]) + b'\r\n'
        # Expected status on the final byte of each stream segment.
        for stream, status in [
            (b'\xaa\x55' + packet, 1), (sync + b'\x03', 2),
            (sync + b'\x01\x00', 4), (sync + b'\x02\x11', 4),
            (packet[:-3] + bytes([crc8(body) ^ 1]), 6),
            (packet[:-2] + b'!', 8), (packet[:-1] + b'!', 8),
            (packet, 1),
        ]:
            for i, byte in enumerate(stream):
                yield dict(stimulus=byte, rst=0), status if i == len(stream)-1 else 0


def measure(work, sim, top, vectors, shift):
    source = HERE.parent / 'user_rtl' / top / (top + '.sv')
    model = compile_model(source, top, {})
    rows, expected = zip(*vectors)
    rtl = [int(v, 16) for v, in reference(work, source, top, model, rows)]
    if [v >> shift for v in rtl] != list(expected):
        raise ValueError(f'{top}: directed check failed')
    (work/'circuit.rs').write_text(model.rust())
    # Reuse the measurement assembly and step function with a vector table.
    template = (BENCH/'firmware.rs').read_text()
    start = template.index('    let mut stimulus')
    end = template.index('            core::ptr::write_volatile(0x100000', start)
    table = ',\n'.join(f"({r['stimulus']}, {r['rst']})" for r in rows)
    code = template[:start] + f'''
    static INPUTS: &[(u32,u32)] = &[{table}];
    unsafe {{
        for &(stimulus, rst) in INPUTS {{
            let result = measure((&mut circuit as *mut Circuit).cast(), stimulus, rst);
''' + template[end:]
    (work/'directed.rs').write_text(code)
    build_image(work, 'directed.rs')
    symbols = subprocess.check_output(['riscv64-unknown-elf-nm', 'fw'], cwd=work, text=True)
    addresses = dict((name, addr) for addr, name in
                     re.findall(r'^(\w+) T tick_(begin|end)$', symbols, re.M))
    trace = subprocess.check_output([sim, '+IMAGE=fw.mem', '+BEGIN='+addresses['begin'],
                                     '+END='+addresses['end']], cwd=work, text=True)
    values = [int(v, 16) for v in re.findall(r'^OUT (\w+)$', trace, re.M)]
    samples = list(map(int, re.findall(r'^TICK (\d+) ', trace, re.M)))
    if values != rtl or len(samples) != len(rows):
        raise ValueError(f'{top}: V1 trace mismatch')
    cycles = [n for n, row in zip(samples, rows) if not row['rst']]
    avg = statistics.mean(cycles)
    print(f'{top}: PASS {len(rows)} ticks, {len(cycles)} measured, '
          f'cycles min/mean/max {min(cycles)}/{avg:.3f}/{max(cycles)}, '
          f'{1e9/avg:.0f} ticks/s at 1 GHz')


if __name__ == '__main__':
    base = HERE.parent/'tmp'
    base.mkdir(exist_ok=True)
    tempfile.tempdir = str(base)
    with tempfile.TemporaryDirectory() as directory:
        work = Path(directory)
        sim = simulator(work)
        measure(work, sim, 'muldiv_pipe', pipeline(), 0)
        measure(work, sim, 'sequence_fsm', frames(), 20)
