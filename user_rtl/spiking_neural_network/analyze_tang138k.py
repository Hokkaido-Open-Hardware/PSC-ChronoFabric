"""Reduce SNN chip logs into exclusive costs, AXI timing statistics and a tile waveform."""
import argparse
from collections import Counter, defaultdict
import csv
from pathlib import Path
from statistics import mean

from evaluate_ple import write_csv

PHASES = {
    'fetch': (8, 9, 32, 43), 'decode': (35, 42, 45, 36, 11),
    'operands': (24, 25, 26, 27), 'alu': (37, 23, 38, 39, 17),
    'bundle_store': (28,), 'state_read': (29, 30), 'state_write': (33, 34),
    'control': (19, 31, 40, 41, 44), 'eight_tiles': (46,),
}
SERVICE = ['engine', 'first', 'conflict', 'miss_local', 'external_read', 'external_write',
           'temp', 'temp_copy']


class Bus:
    """Restrict app traffic to the PLE's accepted burst. The controller serializes ports."""
    def __init__(self, ddr):
        self.ddr = ddr
        self.req = None
        self.pending = []
        self.last_start = None
        self.metrics = defaultdict(list)
        self.extra_reads = 0
        self.time = [0, 0]
        self.peak = 0

    def event(self, n, phase, events, write):
        # Cache request/ready bracket the entire transfer, including arbitration.
        if events & 128:
            assert self.req is None
            self.req = n
        if self.req is None:
            return
        self.pending.append((n, events))
        if not events & 256:
            return
        first = self.req
        self.req = None
        self.time[write] += n-first+1
        if not write and phase == 33:
            self.extra_reads += 1
        # The SDRAM bridge can complete a CPU transaction before granting the PLE.
        # Its last accepted address before ple_ready belongs to the PLE.
        starts = [t for t,e in self.pending if e & 9]
        start = starts[-1]
        accepted = [(t,e) for t,e in self.pending if t >= start]
        self.pending = []
        def times(bit):
            return [t for t,e in accepted if e & (1 << bit)]
        assert times(3 if write else 0) == [start]
        data = times(4 if write else 1)
        assert len(data)==8 and times(5 if write else 2)==[data[-1]]
        end, = times(6 if write else 2)
        assert end < n
        outstanding = 0
        for _, bits in accepted:
            outstanding += bool(bits & 9)
            self.peak = max(self.peak, outstanding)
            outstanding -= bool(bits & 68)
        assert outstanding == 0
        if self.last_start is not None:
            self.metrics['address_gap'].append(start-self.last_start)
        self.last_start = start
        kind = 'write' if write else 'read'
        def add(name, value):
            self.metrics[kind+'_'+name].append(value)
        add('line_service', n-first+1)
        add('request_to_address', start-first)
        add('address_to_data', data[0]-start)
        add('address_to_completion', end-start)
        add('completion_to_ready', n-end)
        for a,b in zip(data, data[1:]):
            add('beat_gap', b-a)
        if self.ddr:
            assert len(starts)==1
            cmd, = times(10 if write else 9)
            add('address_to_app', cmd-start)
            add('app_blocked', len(times(13 if write else 12)))
            if write:
                add('last_beat_to_app', cmd-data[-1])
                add('app_to_b', end-cmd)
            else:
                response, = times(11)
                add('app_response', response-cmd)
                add('response_to_data', data[0]-response)


def parse(path, variant):
    windows, costs, wave = {}, defaultdict(Counter), []
    ddr = variant in ('ddr3', 'allocate', 'temp', 'optimized')
    grouped = variant == 'optimized'
    group = []
    buses = {s: Bus(ddr) for s in range(1,4)}
    with path.open() as log:
        for line in log:
            if line.startswith('BUS '):
                _, s, n, phase, bits, addr, wr = line.split()
                buses[int(s)].event(int(n), int(phase), int(bits,16), int(wr))
            elif line.startswith('WAVE '):
                _, n, pc, p, svc, state, lanes, ack, events, valid, done = line.split()
                wave.append(tuple(map(int,(n,pc,p,svc,state))) +
                            tuple(int(x,16) for x in (lanes,ack,events)) + (int(valid),int(done)))
            elif line.startswith('GROUP '):
                group.append(tuple(map(int, line.split()[1:])))
            elif line.startswith('CONFIG '):
                assert line.split()[2:]==['93','3124','8']
            elif line.startswith('WINDOW '):
                s, *data = map(int,line.split()[1:])
                windows[s] = data
            elif line.startswith('COST '):
                s, p, k, count = map(int,line.split()[1:])
                costs[s][p,k] += count
    assert len(windows)==3
    assert wave[-1][0]-wave[0][0]+1 == len(wave)
    if grouped:
        assert len(group) == len(wave) and all(r[2] == 46 for r in wave)
        assert [sum(g[k] for g in group) for k in (4,5,6)] == [768,96,1]
    else:
        assert wave[0][2]==30 and wave[-1][2]==33
    stages, totals, stats = [], [], defaultdict(list)
    for s, (n, grants, lanes, hits, misses) in windows.items():
        bus = buses[s]
        c = costs[s]
        # Grouped replay keeps the first and last four tiles on the normal path.
        assert sum(c.values())==n and bus.req is None and lanes==(10170 if grouped else 6356250)
        assert all(p in set().union(*PHASES.values()) for p,k in c)
        for name, phases in PHASES.items():
            t = {key:sum(c[p,k] for p in phases) for k,key in enumerate(SERVICE)}
            stages.append(dict(variant=variant,step=s,phase=name,cycles=sum(t.values()),**t))
        total = {key:sum(v for (p,i),v in c.items() if i==k) for k,key in enumerate(SERVICE)}
        assert [total['external_read'],total['external_write']]==bus.time
        totals.append(dict(variant=variant,step=s,busy=n,**total,grants=grants,lane_acks=lanes,
                           first_lookup_hits=hits if ddr else '',misses=misses,
                           reads=len(bus.metrics['read_line_service']),writes=len(bus.metrics['write_line_service']),
                           state_write_reads=bus.extra_reads,peak_outstanding=bus.peak))
        for key, samples in bus.metrics.items():
            stats[key].extend(samples)
    timing = [dict(variant=variant,metric=k,count=len(v),minimum=min(v),mean=round(mean(v),6),
                   maximum=max(v),total=sum(v)) for k,v in sorted(stats.items())]
    return stages, totals, timing, wave, group


def save_wave(path, waves):
    # Run-length encoded samples on rising edges. The local origin is tile 1.
    rows = []
    for name, wave in waves.items():
        first = wave[0][0]
        for n, pc, p, svc, state, lanes, ack, events, valid, done in wave:
            signal = dict(pc=pc,phase=p,service=SERVICE[svc],cache_state=state,
                          lane_valid=f'{lanes:02x}',lane_done=f'{ack:02x}',bus=f'{events:04x}',
                          mem_valid=valid,mem_done=done)
            if n!=first and all(rows[-1][k]==v for k,v in signal.items()):
                rows[-1]['duration'] += 1
            else:
                rows.append(dict(variant=name,cycle=n-first,duration=1,**signal))
    write_csv(path,rows)


def draw_wave(path, waves):
    """Render sampled phases and lane acknowledgements without rescaling individual rows."""
    colors = dict(decode='#718096', operands='#2277ba', alu='#15805f',
                  bundle_store='#c46012', other='#9fadd0')
    names = dict(old='v0.9.2  /  SDRAM', banked='Baseline  /  SDRAM', ddr3='Baseline  /  DDR3',
                 temp='TEMP  /  DDR3')
    groups = {p: key if key in colors else 'other' for key, phases in PHASES.items() for p in phases}
    svg = ['<svg xmlns="http://www.w3.org/2000/svg" width="1150" height="664" viewBox="0 0 1150 664">',
           '<rect width="1150" height="664" fill="white"/>',
           '<g font-family="sans-serif" fill="#1d2c40">']

    def text(x, y, label, size=14, bold=400):
        svg.append(f'<text x="{x}" y="{y}" font-size="{size}" font-weight="{bold}">{label}</text>')

    def rect(x, y, w, h, color):
        svg.append(f'<rect x="{x:.2f}" y="{y}" width="{w:.2f}" height="{h}" fill="{color}"/>')

    text(22, 32, 'SNN   /   32 neurons per tile', 22, 700)
    for x, k, label in zip((23, 155, 322, 438, 610), colors,
                           ('Decode', 'Operand A/B', 'ALU', 'Bundle store', 'Stream / fetch')):
        rect(x, 51, 15, 12, colors[k])
        text(x+22, 62, label)
    text(22, 98, 'Step 1, tile index 1   ·   PLE cycles from the first input request phase', 16, 600)
    text(22, 351, 'Same tile, PC 42   ·   PLE cycles from entry into this instruction', 16, 600)
    text(22, 645, 'Black pulses mark cycles in which one or more lanes receive an acknowledgement.', 14)
    for zoom, y0, xmax, spacing in [(False, 133, 10500, 1500), (True, 387, 120, 20)]:
        dx = 830 / xmax
        for t in range(0, xmax+1, spacing):
            x = 185 + dx*t
            rect(x, y0-5, 1, 219 if zoom else 175, '#d8dee8')
            text(x-5, y0-11, f'{t:,}', 12)
        for i, (name, samples) in enumerate(waves.items()):
            y = y0 + i*(58 if zoom else 48)
            data = [r for r in samples if not zoom or r[1]==42]
            text(22, y+17, names[name])
            text(1050, y+17, f'{len(data):,} clk', 15, 600)
            last = 0
            for j, row in enumerate(data):
                key = groups[row[2]]
                if j+1 == len(data) or groups[data[j+1][2]] != key:
                    rect(185+dx*last, y, dx*(j+1-last), 23, colors[key])
                    last = j+1
                if zoom and row[6]:
                    rect(185+dx*(j+0.2), y+26, dx*0.6, 11, '#152331')
    svg.append('</g></svg>')
    path.write_text('\n'.join(svg)+'\n')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('work',type=Path)
    parser.add_argument('out',type=Path)
    args = parser.parse_args()
    args.out.mkdir(parents=True,exist_ok=True)
    stages, totals, timing, ideal, waves = [], [], [], [], {}
    ddr = args.work/'ddr3/100000-combined'
    image = b''.join(int(l.split()[2],16).to_bytes(4,'little')
                     for l in (ddr/'mmio.txt').read_text().splitlines() if l.startswith('1 44 '))
    assert len(image)==6272
    for name in ('old','banked','ddr3','allocate','temp','optimized'):
        root = args.work/name
        if name in ('old', 'banked'):
            assert image in (root/'combined/fw.bin').read_bytes()
            assert (root/'combined/expected.hex').read_bytes()==(ddr/'expected.hex').read_bytes()
            log = root/'combined/cpu.log'
        else:
            run = root/'100000-combined'
            for trace in ('mmio.txt','states.txt','expected.hex'):
                assert (run/trace).read_bytes()==(ddr/trace).read_bytes()
            log = run/'simulation.log'
        a,b,c,wave,group = parse(log,name)
        if group:
            rows = []
            for signals, (n,state,ptr,tile,fire,commit,done) in zip(wave, group, strict=True):
                assert signals[0] == n
                rows.append(dict(cycle=n-group[0][0],state=state,slot_pointer=ptr,tile=tile,
                                 issue=fire,commit=commit,done=done,service=SERVICE[signals[3]],
                                 bus=f'{signals[7]:04x}'))
            write_csv(args.out/'group.csv',rows)
        else:
            waves[name] = wave
        with (root/'results.csv').open() as f:
            for r,t in zip(csv.DictReader(f),b,strict=True):
                assert int(r.get('ple_cycles',r.get('busy_cycles')))==t['busy']
                assert int(r.get('ple_rows',r.get('retired_rows')))==303125
                # The host's MMIO port setup can also evict lines before busy.
                t['outside_reads'] = int(r.get('cache_read_lines',r.get('axi_reads')))-t['reads']
                t['outside_writes'] = int(r.get('cache_write_lines',r.get('axi_writes')))-t['writes']
                assert min(t['outside_reads'],t['outside_writes'])>=0
                t['cpu_window'] = r.get('cpu_cycles','')
                t['mmio_us'] = r.get('update_us','')
        stages.extend(a)
        totals.extend(b)
        timing.extend(c)
    for root in sorted(p for p in args.work.glob('ideal-*') if p.is_dir()):
        for trace in ('mmio.txt','states.txt'):
            assert (root/trace).read_bytes()==(ddr/trace).read_bytes()
        for line in (root/'sim.log').read_text().splitlines():
            if line.startswith('IDEAL '):
                _,s,n,r,w=line.split()
                ideal.append(dict(variant=root.name,step=s,busy=n,reads=r,writes=w))
    assert len(ideal)==12
    for name,rows in [('stages',stages),('totals',totals),('timing',timing),('ideal',ideal)]:
        write_csv(args.out/f'{name}.csv',rows)
    save_wave(args.out/'tile.csv', waves)
    draw_wave(args.out/'tile.svg', {k:v for k,v in waves.items() if k!='allocate'})


if __name__=='__main__':
    main()
