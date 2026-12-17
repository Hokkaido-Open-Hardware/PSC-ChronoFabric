"""Measure standalone SDRAM PLE area and routed timing with Gowin."""

import argparse
from concurrent.futures import ThreadPoolExecutor
import csv
import html
import json
import os
from pathlib import Path
import re
import shutil
import subprocess

from stream_area import PINS, RTL

DEVICE = 'GW2AR-18C'
PART = 'GW2AR-LV18QN88C8/I7'
DEVICE_KEY = 'gw2ar18c-000'


def prepare(directory, dma, reduce, *, synthesis_only=False):
    directory.mkdir()
    sources = [f'{name}.sv' for name in ('ple_sdram', 'ple_cache', 'ple_pe')]
    for name in sources:
        shutil.copyfile(RTL / 'src' / name, directory / name)
    source = (RTL / 'tb/stream_timing.sv').read_text()
    for parameter, value in (
        ('PE_COUNT', 1), ('STREAMING', 0), ('CACHE_KIB', 8),
        ('TILE_DMA', dma), ('TILE_REDUCE', reduce),
    ):
        source = re.sub(rf'\b{parameter} = \d+', f'{parameter} = {value}', source, count=1)
    (directory / 'stream_timing.sv').write_text(source)
    (directory / 'timing.sdc').write_text('create_clock -name clock -period 16.667 [get_ports {clock}]\n')
    files = {name: 'verilog' for name in [*sources, 'stream_timing.sv']}
    files['timing.sdc'] = 'sdc'
    shutil.copyfile(PINS, directory / 'pins.cst')
    files['pins.cst'] = 'cst'
    entries = '\n'.join(f'<File path="{name}" type="file.{kind}" enable="1"/>' for name, kind in files.items())
    (directory / 'ple.gprj').write_text(f'''<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE gowin-fpga-project>
<Project><Template>FPGA</Template><Version>5</Version>
<Device name="{DEVICE}" pn="{PART}">{DEVICE_KEY}</Device>
<FileList>{entries}</FileList></Project>
''')
    config = directory / 'impl'
    config.mkdir()
    (config / 'ple_process_config.json').write_text(json.dumps({
        'VCC': '1.0', 'GwSyn_Loop_Limit': 2017, 'MSPI': False, 'Multi_Boot': False,
    }))
    commands = ['open_project ple.gprj', 'set_option -verilog_std sysv2017',
                'set_option -top_module stream_timing', 'run syn']
    if not synthesis_only:
        commands.append('run pnr')
    (directory / 'build.tcl').write_text('\n'.join([*commands, 'exit', '']))


def reports(directory, log, dma, reduce, status):
    result = dict(scope='PLE', part=PART, pe=1, cache_kib=8, dma=dma, reduce=reduce,
                  status=status, logic='', lut='', ff='', bsram='', dsp='', fmax_mhz='')
    pnr = directory / 'impl/pnr'
    rpt = next(pnr.glob('*.rpt.txt'), None)
    synth = next((directory / 'impl/gwsynthesis').glob('*_syn.rpt.html'), None)
    patterns = dict(logic=r'^\s*Logic\s*\|\s*(\d+)',
                    lut=r'\((\d+) LUT,',
                    ff=r'^\s*Register\s*\|\s*(\d+)',
                    bsram=r'^\s*BSRAM\s*\|\s*(\d+)',
                    dsp=r'^\s*DSP\s*\|\s*([\d.]+)')
    if rpt:
        data = rpt.read_text()
    elif synth:
        # Preserve synthesis use figures even when placement fails.
        source = synth.read_text()
        data = html.unescape(re.sub(r'<[^>]+>', '', source))
        patterns.update(logic=r'\bLogic\s+(\d+)\(', ff=r'\bRegister\s+(\d+)\s*/',
                        bsram=r'\bBSRAM\s+(\d+)\s*/', dsp=r'\bDSP\s+([\d.]+)\s*')
    else:
        data = ''
    for key, pattern in patterns.items():
        match = re.search(pattern, data, re.M)
        if match:
            result[key] = match[1]
    timing = next(pnr.glob('*_tr_content.html'), None)
    if timing:
        fmax = re.search(r'<td>clock</td>\s*<td[^>]*>[^<]+\(MHz\)</td>\s*'
                         r'<td[^>]*>([\d.]+)\(MHz\)</td>', timing.read_text())
        if fmax:
            result['fmax_mhz'] = fmax[1]
    elif status != 'timeout':
        errors = re.findall(r'^ERROR\s+\([^)]*\)\s*:\s*(.+)', log.read_text(), re.M)
        if errors:
            result['status'] = errors[-1].split('("/')[0]
            usage = re.search(r'The number\((\d+)\((\d+) LUTs', result['status'])
            if usage:
                result.update(logic=usage[1], lut=usage[2])
            registers = re.search(r'The number\((\d+)\) of DFF', result['status'])
            if registers:
                result['ff'] = registers[1]
    return result


def measure(work, gowin, env, case, synthesis_only):
    dma, reduce = case
    directory = work / f'20k-pe1-cache8-dma{dma}-reduce{reduce}'
    prepare(directory, *case, synthesis_only=synthesis_only)
    log = directory / 'gowin.log'
    with log.open('w') as out:
        try:
            run = subprocess.run([gowin, 'build.tcl'], cwd=directory, env=env,
                                 stdout=out, stderr=subprocess.STDOUT, timeout=900, check=False)
            status = 'synthesized' if synthesis_only else 'routed'
            if run.returncode != 0:
                status = f'Gowin exit {run.returncode}'
        except subprocess.TimeoutExpired:
            status = 'timeout'
    result = reports(directory, log, *case, status)
    print(result, flush=True)
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--work', required=True, type=Path)
    parser.add_argument('--output', type=Path)
    parser.add_argument('--synthesis-only', action='store_true')
    parser.add_argument('--jobs', type=int, default=2)
    parser.add_argument('--gowin', type=Path, default=Path('/opt/gowin/IDE/bin/gw_sh'))
    args = parser.parse_args()
    work = args.work.resolve()
    work.mkdir(parents=True)
    gowin = args.gowin.resolve()
    ide = gowin.parent.parent
    env = os.environ.copy()
    for key in ('DISPLAY', 'WAYLAND_DISPLAY', 'QT_QPA_PLATFORMTHEME', 'QT_STYLE_OVERRIDE'):
        env.pop(key, None)
    env.update(QT_QPA_PLATFORM='minimal', QT_PLUGIN_PATH=str(ide / 'plugins/qt'),
               QT_QPA_PLATFORM_PLUGIN_PATH=str(ide / 'plugins/qt/platforms'),
               LD_LIBRARY_PATH=str(ide / 'lib'))
    cases = ((0, 0), (1, 0), (1, 1))
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        results = list(pool.map(lambda case: measure(work, gowin, env, case, args.synthesis_only), cases))
    with (args.output or work / 'results.csv').open('w', newline='') as file:
        writer = csv.DictWriter(file, results[0].keys(), lineterminator='\n')
        writer.writeheader()
        writer.writerows(results)


if __name__ == '__main__':
    main()
