"""Run a single SV2Rust design on the CPU_V1 SoC and compare each tick with Icarus."""
import argparse
from contextlib import ExitStack
import fcntl
import os
import shutil
from pathlib import Path
import random
import re
import subprocess
import tempfile

from benchmark import BENCH, HERE, build_image
from sv2rust import DEFAULT_PLE_PROFILE, IDENT, compile_model

ROOT = HERE.parent
SIM = ROOT / 'hardware/sim'
CHIP = SIM / os.getenv('PSCONE_TOP_FILE', '../rtl/tang20k/top/PSC_ONE_Chip.v')
SOC = SIM / os.getenv('PSCONE_SOC_TOP_FILE', '../rtl/soc/soc_top/PSC_ONE_SOC.v')


def source_file(name):
    if not name:
        raise ValueError("Specify SV_FILE=counter or SV_FILE=path/to/design.sv")
    path = Path(name)
    for candidate in (path, Path(name + '.sv'), ROOT / path, ROOT / (name + '.sv')):
        if candidate.is_file():
            return candidate.resolve()
    if path.name == name:
        matches = sorted((ROOT / 'user_rtl').glob('*/*.sv'))
        matches = [p for p in matches if p.name == name or p.stem == name]
        if len(matches) == 1:
            return matches[0]
    raise ValueError(f"Cannot resolve {name!r}, specify an explicit .sv path")


def rtl_integer(path, name, *, last=False, fallback=None):
    code = re.sub(r'/\*.*?\*/|//[^\n]*', ' ', path.read_text(), flags=re.S)
    values = re.findall(rf'\b(?:parameter|localparam)\s+(?:(?:integer|int)\s+)?{name}\s*=\s*(\d+)\s*[,);]', code)
    if not values and fallback is not None:
        return rtl_integer(fallback, name, last=last)
    if not values:
        raise ValueError(f'{path}: expected an integer for {name}')
    return int(values[-1] if last else values[0])


def soc_ple_config(*, simulation=True):
    rtl = ROOT / 'hardware/rtl'
    lanes = rtl_integer(CHIP, 'PLE_PE_COUNT', last=not simulation, fallback=SOC)
    if lanes not in (1, 2, 4, 8):
        raise ValueError(f'{CHIP}: expected PLE_PE_COUNT to be 1, 2, 4, or 8')
    engine = 'ple_sdram.sv' if rtl_integer(SOC, 'PLE_SDRAM') else 'ple.sv'
    rows = rtl_integer(rtl / 'accelerator/ple/src' / engine, 'CODE_DEPTH')
    return lanes, rows


def board_ple_target(*, simulation=True):
    lanes, code_rows = soc_ple_config(simulation=simulation)
    return dict(ple_lanes=lanes,
                ple_cache_kib=rtl_integer(CHIP, 'PLE_CACHE_KIB', last=not simulation),
                ple_code_depth=code_rows,
                i_cache_kib=1 << (rtl_integer(CHIP, 'ICACHE_TAGLSB', fallback=SOC) - 10),
                d_cache_kib=1 << (rtl_integer(CHIP, 'DCACHE_TAGLSB', fallback=SOC) - 10))


def stimulus(model, ticks, *, continuous_count=False):
    rng = random.Random(473)
    for i in range(ticks):
        row = {}
        for name, bits in model.inputs.items():
            value = rng.getrandbits(len(bits))
            if name.lower() in ('rst', 'reset'):
                value = int(i == 0)
            elif name.lower() in ('rst_n', 'reset_n'):
                value = int(i != 0)
            elif continuous_count and name == 'en':
                value = 1
            row[name] = value
        yield row


def firmware(work, model, rows, mode, *, use_ple):
    (work / 'circuit.rs').write_text(model.pscos_rust() if mode and use_ple else model.rust())
    shutil.copyfile(BENCH / 'simulate_soc.rs', work / 'simulate.rs')
    code = [f'static VECTORS: [Inputs; {len(rows)}] = [']
    for row in rows:
        fields = ', '.join(f'p_{n}: {v}' for n, v in row.items())
        code.append('    Inputs { ' + fields + ' },')
    code.append('];')
    if mode:
        if use_ple:
            code += ['fn open_circuit() -> Result<Circuit, i32> { Circuit::open() }',
                     'fn step_circuit(circuit: &mut Circuit, input: Inputs) -> Result<Outputs, i32> {',
                     '    circuit.step(input)',
                     '}']
        else:
            code += ['fn open_circuit() -> Result<Circuit, i32> { Ok(Circuit::default()) }',
                     'fn step_circuit(circuit: &mut Circuit, input: Inputs) -> Result<Outputs, i32> {',
                     '    circuit.set_inputs(input);',
                     '    circuit.tick();',
                     '    Ok(circuit.get_outputs())',
                     '}']
        (work / 'vectors.rs').write_text('\n'.join(code))
        build_app(work, mode)
        return
    constructor = 'unsafe { Circuit::attach() }' if use_ple else 'Circuit::default()'
    code.append(f'fn open_circuit() -> Circuit {{ {constructor} }}')
    code.append('fn report(out: circuit::Outputs) {')
    for name, bits in model.outputs.items():
        code.append(f'    emit(out.p_{name} as u32);')
        if len(bits) > 32:
            code.append(f'    emit((out.p_{name} >> 32) as u32);')
    (work / 'vectors.rs').write_text('\n'.join(code + ['}']))
    build_image(work, 'simulate.rs')


def build_app(work, mode):
    name = os.getenv('APP_NAME') or work.name
    if not re.fullmatch('[a-zA-Z0-9_-]{1,8}', name):
        raise ValueError('Set APP_NAME to 1-8 ASCII letters, digits, _ or -')
    name = name.upper()
    os_dir = ROOT / 'software/os_rust'
    board = os_dir / 'src/board/psc_one'
    shutil.copyfile(os_dir / 'src/kernel/syscall.rs', work / 'syscall.rs')
    # Default to the PSC-ONE board parameter. PLL overrides must match the bitstream.
    top = CHIP.read_text()
    mhz = re.search(r'parameter\s+integer\s+CLK_FREQ\s*=\s*(\d+)', top)
    hz = int(os.environ['CPU_CLOCK_HZ']) if 'CPU_CLOCK_HZ' in os.environ else (
        int(mhz[1]) * 1_000_000 if mhz else 0)
    if not 0 < hz < 2**32:
        raise ValueError('Set CPU_CLOCK_HZ to the CPU clock in Hz')
    (work / 'clock.rs').write_text(f'const CPU_CLOCK_HZ: u32 = {hz};')
    shutil.copyfile(BENCH / 'timing.rs', work / 'timing.rs')
    shutil.copyfile(BENCH / 'pscos.rs', work / 'pscos.rs')
    flags = ['rustc', '--edition=2021', '--target=riscv32im-unknown-none-elf',
             '-Copt-level=s', '-Cpanic=abort', '-Ccodegen-units=1']
    subprocess.run([*flags, '--crate-type=rlib', 'circuit.rs'], cwd=work, check=True)
    subprocess.run([*flags, '-Clto=fat', '-Clink-arg=--nmagic', '-Cstrip=symbols', '-Clink-arg=-L' + str(board),
                    '-Clink-arg=-T' + str(BENCH / 'pscos.ld'), '--extern',
                    'circuit=libcircuit.rlib', 'pscos.rs', '-o', 'app.elf'], cwd=work, check=True)
    data = bytearray((work / 'app.elf').read_bytes())
    data[9:16] = b'PSCTIM1'  # ELF EI_PAD, checked before using the timing ABI
    (work / 'app.elf').write_bytes(data)
    loader = (os_dir / 'src/kernel/elf_loader.rs').read_text()
    limit_kib = int(re.search(r'\bFILE_MAX: usize = (\d+) \* 1024;', loader)[1])
    if len(data) > limit_kib * 1024:
        raise ValueError(f'PSC-OS ELF exceeds {limit_kib} KiB ({len(data)} bytes), reduce TICKS')
    dest = work.parents[1] / 'sd' / name
    dest.mkdir(parents=True, exist_ok=True)
    app = dest / (name + '.ELF')
    app.write_bytes(data)
    print(f'PSC-OS ELF: {app}')
    if mode == 'sd':
        import make_sdcard
        files = []
        for filename in ('kernel.mem', 'user.mem'):
            raw = (os_dir / 'build' / filename).read_bytes()
            (dest / filename.upper()).write_bytes(raw)
            files.append(raw)
        files.append(data)
        names = (*make_sdcard.NAMES, (name.ljust(8) + 'ELF').encode('ascii'))
        image = dest / 'sdcard.img'
        make_sdcard.build(image, files, names)
        make_sdcard.verify(image, files, names)
        subprocess.run(['cargo', 'run', '--offline', '--quiet', '--example', 'check_fpga_sd',
                        '--', image, app.name], cwd=os_dir, check=True)
        make_sdcard.export_hex(image)
    print(f'PSC_OS> fabric_run {name.lower()}')


def reference(work, source, top, model, rows, *, params=None):
    ports = {**model.inputs, **model.outputs}
    tb = ['module sv2rust_tb;']
    for name, bits in ports.items():
        kind = 'reg' if name in model.inputs else 'wire'
        tb.append(f'{kind} [{len(bits)-1}:0] {name};')
    if model.clock:
        tb.append(f'reg {model.clock} = 0;')
    overrides = ', '.join(f'.{name}({int(value)})' for name, value in (params or {}).items())
    instance = f'{top} #({overrides}) dut(.*);' if overrides else f'{top} dut(.*);'
    tb.extend([instance, 'initial begin'])
    fmt = ' '.join('%h' for _ in model.outputs)
    for row in rows:
        tb.extend(f"{n} = {len(ports[n])}'h{v:x};" for n, v in row.items())
        tb.append('#1;')
        if model.clock:
            tb.append(f'{model.clock}=1; #1;')
        tb.append(f'$display("REF {fmt}", {", ".join(model.outputs)});')
        if model.clock:
            tb.append(f'{model.clock}=0; #1;')
    (work / 'reference.sv').write_text('\n'.join(tb + ['end', 'endmodule']))
    subprocess.run(['iverilog', '-g2012', '-s', 'sv2rust_tb', '-o', 'ref',
                    source, 'reference.sv'], cwd=work, check=True)
    output = subprocess.check_output(['vvp', 'ref'], cwd=work, text=True)
    (work / 'reference.log').write_text(output)
    return [line.split()[1:] for line in output.splitlines() if line.startswith('REF ')]


def publish_simulation_artifacts(work, top):
    rust_source = SIM / 'sv-model' / f'{top}.rs'
    image = SIM / 'sv-bin' / f'{top}.mem'
    with ExitStack() as staging:
        copies = []
        for filename, destination in (('circuit.rs', rust_source), ('fw.mem', image)):
            destination.parent.mkdir(exist_ok=True)
            directory = staging.enter_context(tempfile.TemporaryDirectory(dir=destination.parent))
            copy = Path(directory) / destination.name
            shutil.copyfile(work / filename, copy)
            copies.append((copy, destination))
        for copy, destination in copies:
            copy.replace(destination)
    print(f'Generated Rust: {rust_source}')
    return image


def run_simulation(work, source, top, model, rows, backend):
    expected = reference(work, source, top, model, rows)
    image = publish_simulation_artifacts(work, top)
    print(f'Running {CHIP.stem}_sim (CPU_V1, Verilator): {image}')
    ticks = len(rows)
    stride = sum((len(bits)+31)//32 for bits in model.outputs.values())
    # The simulation boot loader copies pairs of words. Size its test ROM
    # for the firmware, including the SDRAM PLE program embedded in it.
    rom_words = max(4096, ((work / 'fw.bin').stat().st_size + 7) // 8 * 2)
    subprocess.run(['make', '-f', os.getenv('FPGA_MAKEFILE', 'Makefile.psc_fpga'), 'run_chip',
                    f'TICKS={ticks}', f'OUTPUT_WORDS={stride}',
                    f'FPGA_ROM_WORDS={rom_words}',
                    f'FPGA_WORK={work}', f'FPGA_IMAGE={image}'], cwd=SIM, check=True)
    words = (work / 'trace.log').read_text().splitlines()
    if len(expected) != ticks or len(words) != ticks * stride:
        raise ValueError('Incomplete trace, see reference.log and trace.log')
    stream = iter(int(w, 16) for w in words)
    for i, ref in enumerate(expected):
        values = {}
        for name, bits in model.outputs.items():
            value = next(stream)
            if len(bits) > 32:
                value |= next(stream) << 32
            values[name] = value
        print(f'tick {i}: {rows[i]} -> {values}')
        if any(re.search('[xz]', v, re.I) for v in ref):
            raise ValueError(f'RTL output contains X/Z at tick {i}: {ref}')
        if list(values.values()) != [int(v, 16) for v in ref]:
            raise ValueError(f'Mismatch at tick {i}, RTL (hex): {ref}')
    print(f'PASS: {backend} == SystemVerilog ({ticks} ticks)')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    modes = parser.add_mutually_exclusive_group()
    modes.add_argument('--elf', dest='mode', action='store_const', const='elf')
    modes.add_argument('--sd', dest='mode', action='store_const', const='sd')
    mode = parser.parse_args().mode
    source = source_file(os.getenv('SV_FILE', ''))
    code = re.sub(r'/\*.*?\*/|//[^\n]*', ' ', source.read_text(), flags=re.S)
    module = re.search(r'\bmodule\s+(' + IDENT + ')', code)
    top = os.getenv('TOP') or (module[1] if module else source.stem)
    ticks = int(os.getenv('TICKS', '32'))
    if ticks < 1:
        raise ValueError('TICKS must be positive')
    base = ROOT / 'tmp/psc_fpga'
    base.mkdir(parents=True, exist_ok=True)
    tempfile.tempdir = str(base)
    print(f'SV2Rust: {source} (top={top})')
    ple_enabled = os.getenv('ENABLE_PLE', '1') == '1' and os.getenv('CPU_VERSION', 'v1') == 'v1'
    if mode is not None:
        backend = os.getenv('SV_BACKEND') or 'auto'
        target_name = os.getenv('SV_PLE_TARGET') or 'board'
        if backend not in ('auto', 'ple', 'cpu') or target_name not in ('board', 'sim'):
            raise ValueError('PSC-OS expects SV_BACKEND=auto|ple|cpu and SV_PLE_TARGET=board|sim')
        if ple_enabled and backend != 'cpu':
            target = board_ple_target(simulation=target_name == 'sim')
            profile = Path(os.getenv('SV_PROFILE') or DEFAULT_PLE_PROFILE)
            model = compile_model(source, top, {}, mode=backend.upper(), profile=profile, **target)
            use_ple = getattr(model, 'fallback', None) == '' and not model.scalar_reason
            if backend == 'ple' and not use_ple:
                raise ValueError(f'PSC-OS PLE target cannot run this design: {model.fallback or model.scalar_reason}')
            if use_ple:
                model.selection = (f'PLE ({model.active_lanes}/{model.hardware_lanes} PE, '
                                   'PSC-OS kernel syscall)')
        else:
            model = compile_model(source, top, {})
            model.selection = 'RV32IM (PSC-OS user ELF)'
    elif ple_enabled and os.getenv('SV_BACKEND') == 'auto':
        target = board_ple_target()
        profile = Path(os.getenv('SV_PROFILE') or DEFAULT_PLE_PROFILE)
        model = compile_model(source, top, {}, mode='AUTO', profile=profile, **target)
    elif ple_enabled:
        lanes, code_rows = soc_ple_config()
        print(f'SV2Rust target: {CHIP.stem}.PLE_PE_COUNT={lanes}, code depth={code_rows}')
        model = compile_model(source, top, {}, mode='PLE', ple_lanes=lanes, ple_code_depth=code_rows)
    else:
        model = compile_model(source, top, {})
    use_ple = getattr(model, 'fallback', None) == ''
    backend = getattr(model, 'selection', 'CPU_V1 Rust')
    if use_ple and not hasattr(model, 'selection'):
        instruction_format = 'VECTOR' if model.seeds else 'VLIW' if model.lanes else 'legacy format'
        backend = f'PLE ({lanes} PE, {instruction_format})'
        if model.scalar_reason:
            print(f'SV2Rust PLE format: {model.scalar_reason}')
    print(f'SV2Rust backend: {backend}')
    if not model.outputs:
        raise ValueError('No output ports to compare')
    work = base / "designs" / top
    continuous_count = source == ROOT / "user_rtl/counter/counter.sv" and top == "counter"
    rows = list(stimulus(model, ticks, continuous_count=continuous_count))
    # The firmware work directories, simulator build, and waveform path are shared.
    with (base / '.lock').open('a') as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        work.mkdir(parents=True, exist_ok=True)
        print(f'Build: {work}')
        firmware(work, model, rows, mode, use_ple=use_ple)
        if mode is None:
            run_simulation(work, source, top, model, rows, backend)


if __name__ == '__main__':
    try:
        main()
    except (ValueError, OSError, subprocess.CalledProcessError) as error:
        raise SystemExit(str(error))
