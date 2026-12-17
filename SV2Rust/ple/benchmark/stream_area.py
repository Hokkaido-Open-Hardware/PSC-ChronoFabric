"""Map the SDRAM PLE and stream options for the Tang Nano 20K device."""
import argparse
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
import csv
import json
from pathlib import Path
import subprocess

ROOT = Path(__file__).resolve().parents[3]
RTL = ROOT / 'hardware/rtl/accelerator/ple'
PINS = ROOT / 'hardware/rtl/tang20k/timing/PSC_CPU_TimingTop.cst'
CASES = (
    ('engine-8-original', 8, 0, 0, 0), ('engine-8-stream', 8, 1, 0, 0),
    ('engine-8-replay', 8, 1, 1, 0), ('engine-8-phases', 8, 1, 4, 0),
    ('engine-8-forward', 8, 1, 8, 0), ('engine-8-allocate', 8, 1, 16, 0),
    ('engine-8-sparse', 8, 1, 34, 0), ('engine-8-prefetch', 8, 1, 65, 0),
    ('engine-8-combined', 8, 1, 127, 0),
    ('cache-8-original', 8, 0, 0, 64), ('cache-8-combined', 8, 1, 127, 64),
    ('cache-1-board', 1, 0, 0, 8),
)
BRAM_TYPES = ('DP', 'SDP', 'SP', 'SDPX9', 'DPX9', 'SPX9', 'DPB', 'SDPB', 'SPB',
              'SDPX9B', 'DPX9B', 'SPX9B', 'pROM', 'pROMX9')


def run_command(command, work, log, timeout):
    with (work / log).open('w') as out:
        try:
            return subprocess.run(command, cwd=work, stdout=out, stderr=subprocess.STDOUT,
                                  timeout=timeout).returncode
        except subprocess.TimeoutExpired:
            return 'timeout'


def measure(work, case):
    name, pe, stream, features, cache = case
    out = work / name
    out.mkdir()
    sources = [RTL / 'src' / file for file in ('ple_cache.sv', 'ple_sdram.sv', 'ple_pe.sv')]
    sources += [RTL / 'tb/stream_timing.sv']
    yosys = 'read_verilog -sv ' + ' '.join(f'"{path}"' for path in sources)
    yosys += (f'; chparam -set PE_COUNT {pe} -set STREAMING {stream} -set FEATURES {features}'
              f' -set CACHE_KIB {cache} stream_timing; '
              'synth_gowin -family gw2a -noabc9 -top stream_timing -json area.json; stat')
    synth = run_command(['yosys', '-Q', '-T', '-p', yosys], out, 'synth.log', 240)
    result = dict(case=name, pe=pe, stream=stream, features=features, cache_kib=cache,
                  synth=synth, lut='', ff='', bsram='', ram16='', cascade_mux='', pnr='', fmax_mhz='')
    if synth == 0:
        cells = Counter(cell['type'] for cell in json.loads((out / 'area.json').read_text())
                        ['modules']['stream_timing']['cells'].values())
        result.update(lut=sum(cells[f'LUT{i}'] for i in range(1, 5)),
                      ff=sum(num for kind, num in cells.items() if kind.startswith('DFF')),
                      bsram=sum(cells[kind] for kind in BRAM_TYPES), ram16=cells['RAM16SDP4'],
                      cascade_mux=sum(num for kind, num in cells.items() if kind.startswith('MUX2_LUT')))
        result['pnr'] = run_command(
            ['nextpnr-himbaechel', '--device', 'GW2AR-LV18QN88C8/I7', '--vopt', 'family=GW2A-18C',
             '--vopt', f'cst={PINS}', '--freq', '60', '--seed', '1', '--timing-allow-fail',
             '--json', 'area.json', '--report', 'timing.json'], out, 'pnr.log', 120)
        if result['pnr'] == 0:
            clocks = json.loads((out / 'timing.json').read_text())['fmax']
            result['fmax_mhz'] = round(min(clock['achieved'] for clock in clocks.values()), 3)
    print(result, flush=True)
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--work', type=Path, required=True)
    parser.add_argument('--jobs', type=int, default=4)
    args = parser.parse_args()
    work = args.work.resolve()
    work.mkdir(parents=True)
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        results = list(pool.map(lambda case: measure(work, case), CASES))
    with (work / 'area.csv').open('w', newline='') as out:
        writer = csv.DictWriter(out, results[0].keys(), lineterminator='\n')
        writer.writeheader()
        writer.writerows(results)


if __name__ == '__main__':
    main()
