"""Reproduce the SNN busy windows with passive probes and unchanged product RTL."""
import argparse
import hashlib
import os
from pathlib import Path
import re
import subprocess
import tempfile

from evaluate import ROOT, HERE, NEURONS, compile_model
from evaluate_ple import TILE, write_csv
from evaluate_stream import Case, FAST, measure_stream, prepare_reference
from evaluate_tang138k import measure, write_traces

OLD = '8b0c063ec1daa8d530a31162d06980e4aedd20d6'
BASELINE = 'e15b985c4554112b5c5d4264875ac93402e33e77'
SOC = ROOT / 'hardware/rtl/soc/soc_tang138k_top'
SIM = ROOT / 'hardware/sim'
PROBE = SIM / 'testbench/snn_profile.sv'
CASE = Case('combined', options=FAST)


def snapshot(work, source, revision=OLD):
    # Only read tracked files. Never switch the checkout or overwrite a product file.
    rel = source.resolve().relative_to(ROOT)
    copy = work / revision / rel
    copy.parent.mkdir(parents=True, exist_ok=True)
    copy.write_bytes(subprocess.check_output(['git', 'show', f'{revision}:{rel}'], cwd=ROOT))
    return copy


def build(work, args):
    with (work/'build.log').open('w') as log:
        subprocess.run(args, cwd=SIM, stdout=log, stderr=subprocess.STDOUT, check=True)


def sdram(work, old):
    target = 'sources: ; @printf "%s\\n" "$(INPUT_FILE_PSCONE)" "$(TOP_COMPILE_ARGS)"'
    files, flags = subprocess.check_output(
        ['make', '-s', '-f', 'makefiles/Makefile.cpu', '--eval='+target, 'sources',
         'CPU_VERSION=v1', 'ENABLE_PLE=1', 'SIM_FAST=1'], cwd=SIM, text=True).splitlines()
    sources = files.split()
    if old:
        changed = subprocess.check_output(['git', 'diff', '--name-only', OLD, '--', 'hardware/rtl'],
                                          cwd=ROOT, text=True).splitlines()
        sources = [snapshot(work, SIM / f) if (SIM / f).resolve().relative_to(ROOT).as_posix() in changed
                   else f for f in sources]
    build(work, ['verilator', '--binary', '--timing', '--autoflush', '-Wno-fatal', '-j', '4',
                 '--Mdir', work/'obj', '--top-module', 'chip_tb', *flags.split(),
                 '-DPSC_SIM_ROM_WORDS=4096', '-DSNN_SDRAM', *sources, HERE/'chip_tb.sv', PROBE])
    return work/'obj/Vchip_tb'


def ddr3(work, variant):
    # Isolate the pre-optimization DDR3 endpoint from the working tree.
    soc_dir = SOC
    flags = '-DAE350_SV_BENCH testbench/snn_profile.sv'
    if variant == 'optimized':
        flags = '-DSNN_GROUP -DSNN_TEMP ' + flags
    else:
        soc_dir = snapshot(work, SOC / 'PSC_ONE_138K_SOC.v', BASELINE).parent
        for name in ('PSC_AE350_DDR.v', 'PSC_AE350_MMIO.v', 'PSC_AE350_PLE.sv'):
            snapshot(work, SOC / name, BASELINE)
        cache = SOC / 'PSC_AE350_PLE_cache.sv'
        if variant == 'allocate':
            # Isolate write allocation on the original line-wide lane port.
            copy = snapshot(work, cache, BASELINE)
            text = copy.read_text()
            for old, new in (
                ('whole <= line_write;', 'whole <= valid && write && line_write;'),
                ('LOOKUP: if (hit)', 'LOOKUP: if (hit || (whole && !dirty))'),
                ('sweeping ? INVALIDATE : READ_REQ;', 'sweeping ? INVALIDATE : whole ? MERGE : READ_REQ;'),
            ):
                assert text.count(old) == 1
                text = text.replace(old, new)
            copy.write_text(text)
        elif variant == 'temp':
            (soc_dir / cache.name).write_bytes(cache.read_bytes())
        else:
            snapshot(work, cache, BASELINE)
        if variant == 'temp':
            # Disable only the grouped pipeline for the intermediate experiment.
            endpoint = SOC / 'PSC_AE350_PLE.sv'
            text = endpoint.read_text()
            assert text.count(".STREAM_GROUP(1'b1)") == 1
            (soc_dir / endpoint.name).write_text(text.replace(".STREAM_GROUP(1'b1)", ".STREAM_GROUP(1'b0)"))
            flags = '-DSNN_TEMP ' + flags
    build(work, ['make', '-f', 'makefiles/Makefile.tang138k.cpu', 'build_AE350_SV',
                 f'SOC_TOP_SRC_DIR={soc_dir}',
                 f'TEST_BUILD_ROOT={work}', f'AE350_COUNTER_FLAGS={flags}'])
    return Path(re.search(r'^BENCH_EXE=(.+)$', (work/'build.log').read_text(), re.M)[1])


def ideal(work, model, variant):
    _, generation, cache = variant.split('-')
    rtl = ROOT / 'hardware/rtl'
    ple = rtl/'accelerator/ple/src'
    sources = [ple/'ple_sdram.sv', ple/'ple_pe.sv']
    if generation == 'old':
        sources = ['-DSNN_PRE_L1', *(snapshot(work, f) for f in sources)]
    if cache == 'banked':
        sources.extend(['-DBANKED', ple/'ple_cache.sv'])
    else:
        sources.append(snapshot(work, SOC/'PSC_AE350_PLE_cache.sv', BASELINE))
    build(work, ['verilator', '--binary', '--timing', '-Wno-fatal', '-j', '3',
                 '--Mdir', work/'obj', '--top-module', 'snn_line_tb', *sources,
                 SIM/'testbench/snn_line_tb.sv'])
    drives, _ = prepare_reference(work, NEURONS, CASE, 3)
    write_traces(work, model, NEURONS, CASE, drives)
    with (work/'sim.log').open('w') as log:
        subprocess.run([work/'obj/Vsnn_line_tb'], cwd=work, stdout=log, stderr=subprocess.STDOUT,
                       timeout=900, check=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    variants = [f'ideal-{e}-{c}' for e in ('old','new') for c in ('banked','serial')]
    parser.add_argument('variant', choices=['old', 'banked', 'ddr3', 'allocate', 'temp', 'optimized', *variants])
    parser.add_argument('--work', type=Path, required=True)
    args = parser.parse_args()
    work = args.work.resolve() / args.variant
    work.mkdir(parents=True)
    tempfile.tempdir = str(work)
    os.environ.update(TMPDIR=str(work), CCACHE_DIR=str(work/'ccache'))
    model = compile_model(TILE, TILE.stem, {}, mode='PLE', ple_lanes=8, ple_code_depth=1024)
    image = b''.join(int(word).to_bytes(8, 'little') for word in model.code)
    print('VLIW', len(image), hashlib.sha256(image).hexdigest(), flush=True)
    (work/'code.bin').write_bytes(image)
    if args.variant in variants:
        return ideal(work, model, args.variant)
    if args.variant in ('ddr3', 'allocate', 'temp', 'optimized'):
        rows = measure(work, ddr3(work, args.variant), model, NEURONS, CASE)
    else:
        exe = sdram(work, args.variant == 'old')
        rows = measure_stream(CASE, work, exe, model, NEURONS, 3)
    write_csv(work/'results.csv', rows)


if __name__ == '__main__':
    main()
