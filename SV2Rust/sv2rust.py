"""Compile a two-state SystemVerilog module into a freestanding Rust library."""
import argparse
import json
import re
import subprocess
import sys
import tempfile
from graphlib import TopologicalSorter
from pathlib import Path

IDENT = r'[A-Za-z_][A-Za-z_0-9]*'
DEFAULT_PLE_PROFILE = Path(__file__).resolve().parent / 'ple/results/auto-sdram.json'


def validate_source(source, *, allow_hierarchy=False):
    # Reject simulation constructs before synthesis can erase them (even in dead logic).
    comments = re.findall(r'/\*.*?\*/|//[^\n]*', source, re.S)
    if any(re.search(r'\b(translate_off|translate_on|full_case|parallel_case)\b', c, re.I) for c in comments):
        raise ValueError('unsupported synthesis directive')
    code = re.sub(r'/\*.*?\*/|//[^\n]*', ' ', source, flags=re.S)
    uncommented = code
    if not allow_hierarchy and len(re.findall(r'\bmodule\b', code)) != 1:
        raise ValueError('expected one module per source file')
    edge = (r'\b(?:always_ff|always)\s*@\s*\(\s*posedge\s+(' + IDENT + r')'
            r'(?:\s+or\s+(?:pos|neg)edge\s+' + IDENT + r')?\s*\)')
    if len(set(re.findall(edge, code))) > 1:
        raise ValueError('multiple clock domains')
    # Yosys inlines value functions before word-cell lowering. Keep the
    # entire body in the timing and simulation checks, even for unused calls.
    for body in re.findall(r'\bfunction\b(.*?)\bendfunction\b', code, re.S):
        if re.search(r'\b(?:static|void|output|ref|inout)\b', body):
            raise ValueError('expected a value function with input arguments only')
    forbidden = (r'`|"|\(\*|\\|\b(initial|final|task|assert|assume|cover|'
                 r'casex|casez|unique|priority|always_latch|force|release|wait|'
                 r'fork|specify|real|time|realtime|shortreal|specparam|tri|inout|event|'
                 r'alias|bind|defparam|primitive|property|sequence)\b|'
                 r"'(?:s?[bodh][0-9a-f_xz?]*[xz?]|[xz])|"
                 r'\b\d[0-9_]*\.[0-9]|\b\d[0-9_]*e[+-]?[0-9]|'
                 r'\$(?!(?:signed|unsigned|clog2)\b)\w+')
    match = re.search(forbidden, code, re.I)
    if match:
        raise ValueError(f'unsupported source construct {match.group()!r}')
    code = re.sub(r'\bmodule\s+' + IDENT + r'\s*#\s*\(', 'module (', code)
    code = re.sub(edge, '', code)
    if re.search(r'[@#]|\balways(?:_ff)?\b', code):
        raise ValueError('unsupported timing or event control')
    return uncommented


def lower_returns(source):
    """Lower a single trailing return for Yosys versions without SV return."""
    def lower(match):
        body = match.group()
        if not re.search(r'\breturn\b', body):
            return body
        header = body.split(';', 1)[0].split('(', 1)[0]
        name = re.search(r'\b(' + IDENT + r')\s*$', header)
        tail = re.search(r'\breturn\s*([^;]+);\s*(?:end\s*)?endfunction$', body)
        if not name or not tail or re.search(r'\breturn\b', body[:tail.start()]):
            raise ValueError('expected a single trailing function return')
        prefix = body[:tail.start()]
        if not re.search(r'(?:;|\bbegin|\bend|\bendcase)\s*$', prefix):
            raise ValueError('conditional function return is unsupported')
        return prefix + name[1] + ' =' + body[tail.start()+len('return'):]
    return re.sub(r'\bfunction\b.*?\bendfunction\b', lower, source, flags=re.S)


def elaborate(path, top, params, work, *, timeout=None, flatten=False):
    if not re.fullmatch(IDENT, top) or any(not re.fullmatch(IDENT, k) for k in params):
        raise ValueError('invalid top or parameter name')
    source = Path(path).read_text()
    code = validate_source(source, allow_hierarchy=flatten)
    if re.search(r'\breturn\b', code):
        source = lower_returns(code)
    (work / 'source.sv').write_text(source)
    overrides = ' '.join(f'-chparam {k} {int(v)}' for k, v in params.items())
    # Inlined function temporaries may have unused X-valued D inputs.
    # Check drivers first, then discard dead cells before two-state lowering.
    cleanup = 'opt_clean;' if re.search(r'\bfunction\b', code) else ''
    # The frontend generates don't-care address/data mux arms for disabled
    # writes. Fold those muxes in the write cone, leaving other logic alone.
    hierarchy = 'flatten -noscopeinfo; ' if flatten else ''
    script = (f'read_verilog -sv -noautowire source.sv; hierarchy -check -top {top} {overrides}; '
              f'{hierarchy}proc -norom; check -assert; {cleanup} '
              'opt_expr -mux_undef -mux_bool -fine t:$memwr_v2 %ci*; '
              'memory_collect; opt_clean t:$mem_v2 %m; write_json model.json')
    run = subprocess.run(['yosys', '-Qq', '-p', script], cwd=work, capture_output=True,
                         text=True, timeout=timeout)
    if run.returncode or run.stderr.strip():
        raise ValueError(run.stderr.strip() or 'Yosys failed')
    return json.loads((work / 'model.json').read_text())['modules'][top]


def word(width):
    if not 1 <= width <= 64:
        raise ValueError(f'unsupported word width {width} (supported 1..64)')
    return 'u32' if width <= 32 else 'u64'


def mask(width):
    return hex((1 << width) - 1)


OPS = set('add sub mul div mod and or xor xnor not pos neg logic_not logic_and logic_or '
          'lt le gt ge eq ne shl shr sshl sshr shift shiftx mux pmux reduce_bool reduce_and '
          'reduce_or reduce_xor reduce_xnor'.split())


def word_cells(cells):
    """Split wide packed registers and multiplexers along independent bit lanes."""
    for cell in cells:
        op, pins = cell['type'], cell['connections']
        if op == '$scopeinfo':
            continue
        if op not in ('$dff', '$adff', '$mux', '$pmux'):
            yield cell
            continue
        width = len(pins['Q'] if 'Q' in pins else pins['Y'])
        if width <= 64:
            yield cell
            continue
        for offset in range(0, width, 32):
            end = min(offset + 32, width)
            part = dict(pins)
            for key in ('Q', 'D', 'A', 'Y'):
                if key in pins:
                    part[key] = pins[key][offset:end]
            if 'B' in pins:
                part['B'] = [bit for base in range(0, len(pins['B']), width)
                             for bit in pins['B'][base+offset:base+end]]
            params = dict(cell['parameters'])
            if 'ARST_VALUE' in params:
                value = int(params['ARST_VALUE'], 2) >> offset
                params['ARST_VALUE'] = bin(value & ((1 << (end-offset))-1))[2:]
            yield dict(cell, parameters=params, connections=part)


class Model:
    operations = OPS

    def __init__(self, module):
        self.inputs, self.outputs, self.regs = {}, {}, {}
        self.cells, self.drivers = {}, {}
        self.memories = {}
        self.clock = None
        self.async_resets = {}
        if any('init' in n['attributes'] for n in module['netnames'].values()):
            raise ValueError('register initializers are unsupported')
        for name, p in module['ports'].items():
            if not re.fullmatch(IDENT, name) or p['direction'] not in ('input', 'output'):
                raise ValueError(f'unsupported port {name}')
            word(len(p['bits']))
            (self.inputs if p['direction'] == 'input' else self.outputs)[name] = p['bits']
        for i, cell in enumerate(word_cells(module['cells'].values())):
            op, pins = cell['type'], cell['connections']
            if op in ('$dff', '$adff'):
                if op == '$adff':
                    reset = next((n for n, b in self.inputs.items() if b == pins['ARST']), None)
                    if reset is None:
                        raise ValueError('expected direct asynchronous reset input')
                    active = int(cell['parameters']['ARST_POLARITY'], 2)
                    value = int(cell['parameters']['ARST_VALUE'], 2)
                    self.async_resets.setdefault((reset, active), {})[f'r{i}'] = value
                self.bind_clock(pins['CLK'], cell['parameters']['CLK_POLARITY'])
                self.regs[f'r{i}'] = (pins['Q'], pins['D'])
                self.drive(pins['Q'], f'self.r{i}')
            elif op == '$mem_v2':
                self.add_memory(f'm{i}', cell)
            elif op.removeprefix('$') in self.operations and op.startswith('$'):
                name = f'v{i}'
                self.cells[name] = cell
                self.drive(pins['Y'], name)
            else:
                raise ValueError(f'unsupported cell {op} at {cell["attributes"].get("src")}')
        self.inputs.pop(self.clock, None)
        for n, b in self.inputs.items():
            self.drive(b, f'self.inputs.p_{n}')
        # Resolve dependency order once, independently of Yosys object order.
        deps = {n: {self.driver(b)[0] for k, bits in c['connections'].items()
                    if k != 'Y' for b in bits if isinstance(b, int)} & self.cells.keys()
                for n, c in self.cells.items()}
        graph = TopologicalSorter({n: sorted(d) for n, d in deps.items()})
        graph.prepare()
        self.layers = []
        while graph.is_active():
            ready = graph.get_ready()
            self.layers.append(ready)
            graph.done(*ready)
        self.order = [name for layer in self.layers for name in layer]

    def bind_clock(self, bits, polarity):
        if self.clock is None:
            self.clock = next((n for n, pin in self.inputs.items() if pin == bits), None)
        if self.clock is None or bits != self.inputs[self.clock] or int(polarity, 2) != 1:
            raise ValueError('expected a single positive-edge input clock')

    def add_memory(self, name, cell):
        params, pins = cell['parameters'], cell['connections']
        # Keep synchronous read registers as ordinary DFFs so their loads
        # sample the old array, even when a write targets the same address.
        required = dict(OFFSET=0, RD_PORTS=1, WR_PORTS=1, RD_CLK_ENABLE=0,
                        WR_CLK_ENABLE=1, RD_WIDE_CONTINUATION=0, WR_WIDE_CONTINUATION=0)
        if (any(int(params[k], 2) != value for k, value in required.items())
                or pins['RD_EN'] != ['1'] or pins['RD_ARST'] != ['0'] or pins['RD_SRST'] != ['0']
                or set(params['INIT']) != {'x'} or not 1 <= len(pins['RD_ADDR']) <= 32):
            raise ValueError('expected an uninitialized zero-based memory with one read and one clocked write port')
        self.bind_clock(pins['WR_CLK'], params['WR_CLK_POLARITY'])
        width = len(pins['RD_DATA'])
        word(width)
        storage = next(f'u{n}' for n in (8, 16, 32, 64) if width <= n)
        self.memories[name] = (int(params['SIZE'], 2), storage, pins)
        read = f'{name}_read'
        self.cells[read] = dict(type='$memrd', memory=name, parameters={},
                                connections=dict(A=pins['RD_ADDR'], Y=pins['RD_DATA']))
        self.drive(pins['RD_DATA'], read)

    def drive(self, bits, name):
        width = len(bits)
        word(width)
        for i, bit in enumerate(bits):
            if bit in self.drivers:
                raise ValueError('multiple drivers')
            self.drivers[bit] = (name, i, width)

    def driver(self, bit):
        if bit not in self.drivers:
            raise ValueError(f'undriven bit, or clock used as data: {bit}')
        return self.drivers[bit]

    def signal(self, bits, ty=None):
        """Group adjacent slices from the same producer into native word operations."""
        ty = ty or word(len(bits))
        parts = []
        i = 0
        while i < len(bits):
            start = i
            if isinstance(bits[i], str):
                val = 0
                while i < len(bits) and isinstance(bits[i], str):
                    if bits[i] not in ('0', '1'):
                        raise ValueError('undefined value in two-state design')
                    val |= int(bits[i]) << (i-start)
                    i += 1
                if not val:
                    continue
                expr = hex(val) + ty
            else:
                name, offset, width = self.driver(bits[i])
                i += 1
                while i < len(bits) and self.drivers.get(bits[i]) == (name, offset+i-start, width):
                    i += 1
                expr = name
                if offset:
                    expr = f'({expr} >> {offset})'
                if i-start < width-offset:
                    expr = f'({expr} & {mask(i-start)})'
                if word(width) != ty:
                    expr = f'({expr} as {ty})'
            parts.append(f'({expr} << {start})' if start else expr)
        return '(' + ' | '.join(parts) + ')' if parts else '0'+ty

    def expression(self, cell):
        op = cell['type'][1:]
        p = cell['connections']
        flags = cell['parameters']
        width = len(p['Y'])
        if op == 'memrd':
            address = self.signal(p['A'])
            return (f'self.{cell["memory"]}.get({address} as usize)'
                    f'.copied().unwrap_or(0) as {word(width)}')
        if op in ('mux', 'pmux'):
            # pmux B is an array of words, not a single machine integer.
            default = p['A']
            if 'full_case' in cell['attributes']:
                # proc marks the unused fallback of an exhaustive case with X.
                default = ['0' if b == 'x' else b for b in default]
            out = self.signal(default)
            for i, select in enumerate(p['S']):
                val = self.signal(p['B'][i*width:(i+1)*width])
                out = f'if {self.signal([select])} != 0 {{ {val} }} else {{ {out} }}'
            return out
        ty = word(max(len(v) for v in p.values()))
        size = int(ty[1:])
        signed = 'i'+str(size)

        def operand(k):
            bits = p[k]
            expr = self.signal(bits, ty)
            if int(flags.get(k+'_SIGNED', '0'), 2):
                shift = size-len(bits)
                if shift == 0:
                    return expr
                return f'((({expr} << {shift}) as {signed} >> {shift}) as {ty})'
            return expr

        a = operand('A')
        b = operand('B') if 'B' in p else None
        sign = int(flags.get('A_SIGNED', '0'), 2)
        if op in ('lt', 'le', 'gt', 'ge', 'div', 'mod') and sign:
            a, b = f'({a} as {signed})', f'({b} as {signed})'
        binary = dict(and_='&', or_='|', xor='^', xnor='^', eq='==', ne='!=',
                      lt='<', le='<=', gt='>', ge='>=')
        if op in ('add', 'sub', 'mul', 'div', 'mod'):
            method = 'rem' if op == 'mod' else op
            expr = f'{a}.wrapping_{method}({b})'
            if op in ('div', 'mod'):
                expr = f'(if {b} == 0 {{ 0 }} else {{ {expr} }})'
        elif op in ('and', 'or', 'xor', 'xnor', 'eq', 'ne', 'lt', 'le', 'gt', 'ge'):
            symbol = binary.get(op) or binary[op+'_']
            expr = ('!' if op == 'xnor' else '') + f'({a} {symbol} {b})'
        elif op in ('shl', 'sshl', 'shr', 'sshr', 'shift', 'shiftx'):
            arithmetic = op == 'sshr' and sign
            source = f'({a} as {signed})' if arithmetic else a
            # SV sizes the shifted operand using A and Y. The shift count
            # and the rounded-up Rust carrier cannot widen a logical shift.
            logical_width = len(p['A']) if op == 'shiftx' else max(width, len(p['A']))
            if sign and not arithmetic and logical_width < size:
                source = f'({a} & {mask(logical_width)})'
            symbol = '<<' if op in ('shl', 'sshl') else '>>'
            fill = f'{source} >> {size-1}' if arithmetic else '0'
            expr = f'(if {b} >= {size} {{ {fill} }} else {{ {source} {symbol} {b} }})'
            if op in ('shift', 'shiftx') and int(flags['B_SIGNED'], 2):
                distance = f'{b}.wrapping_neg()'
                left = f'if {distance} >= {size} {{ 0 }} else {{ {source} << {distance} }}'
                expr = f'(if ({b} as {signed}) < 0 {{ {left} }} else {{ {expr} }})'
        elif op == 'reduce_and':
            expr = f'({self.signal(p["A"])} == {mask(len(p["A"]))})'
        elif op in ('reduce_xor', 'reduce_xnor'):
            expr = f'(({self.signal(p["A"])}.count_ones() & 1) ^ {int(op == "reduce_xnor")})'
        elif op in ('logic_and', 'logic_or'):
            symbol = '&&' if op == 'logic_and' else '||'
            expr = f'({a} != 0 {symbol} {b} != 0)'
        else:
            expr = {'pos': a, 'neg': f'{a}.wrapping_neg()', 'not': f'!{a}',
                    'logic_not': f'({a} == 0)', 'reduce_or': f'({a} != 0)',
                    'reduce_bool': f'({a} != 0)'}[op]
        return f'(({expr}) as {word(width)} & {mask(width)})'

    def body(self, targets):
        needed = set()
        def collect(bits):
            needed.update(self.driver(b)[0] for b in bits if isinstance(b, int))
        for bits in targets:
            collect(bits)
        lines = []
        for name in reversed(self.order):
            if name in needed:
                cell = self.cells[name]
                lines.append(f'        let {name} = {self.expression(cell)};')
                for k, bits in cell['connections'].items():
                    if k != 'Y':
                        collect(bits)
        return list(reversed(lines))

    def port_declarations(self):
        lines = ['#![no_std]', '#![allow(unused_parens, non_snake_case)]', '']
        for name, ports in [('Inputs', self.inputs), ('Outputs', self.outputs)]:
            lines += ['#[derive(Clone, Copy, Default, Debug, PartialEq, Eq)]', f'pub struct {name} {{']
            lines += [f'    pub p_{k}: {word(len(v))},' for k, v in ports.items()]
            lines += ['}', '']
        return lines

    def final(self):
        return []

    def memory_code(self):
        """Extra state fields, write operands, staged writes, and their commits."""
        fields, operands, prepare, commit = [], [], [], []
        for name, (size, storage, pins) in self.memories.items():
            fields.append(f'    {name}: [{storage}; {size}],')
            for port in ('WR_ADDR', 'WR_DATA', 'WR_EN'):
                operands.append(pins[port])
                value = self.signal(pins[port])
                prepare.append(f'        let {name}_{port[3:].lower()} = {value};')
            commit += [f'        if {name}_en != 0 {{',
                       f'            if let Some(value) = self.{name}.get_mut({name}_addr as usize) {{',
                       f'                let mask = {name}_en as {storage};',
                       f'                *value = (*value & !mask) | ({name}_data as {storage} & mask);',
                       '            }', '        }']
        return fields, operands, prepare, commit

    def rust(self):
        fields, operands, prepare, commit = self.memory_code()
        lines = self.port_declarations()
        if not self.memories:
            lines += ['#[derive(Default)]']
        lines += ['pub struct Circuit {', '    inputs: Inputs,']
        lines += [f'    {k}: {word(len(q))},' for k, (q, _) in self.regs.items()]
        lines += fields + ['}']
        if self.memories:
            lines += ['impl Default for Circuit { fn default() -> Self { Self::new() } }']
        lines += ['impl Circuit {']
        if self.memories:
            inputs = ', '.join(f'p_{name}: 0' for name in self.inputs)
            lines += ['    pub const fn new() -> Self {', '        Self {',
                      f'            inputs: Inputs {{ {inputs} }},']
            lines += [f'            {reg}: 0,' for reg in self.regs]
            lines += [f'            {name}: [0; {size}],' for name, (size, _, _) in self.memories.items()]
            lines += ['        }', '    }']
        lines += ['    pub fn reset(&mut self) { *self = Self::default(); }',
                  '    pub fn set_inputs(&mut self, inputs: Inputs) {', '        self.inputs = Inputs {']
        lines += [f'            p_{k}: inputs.p_{k} & {mask(len(v))},' for k, v in self.inputs.items()]
        lines += ['        };']
        for (reset, active), registers in self.async_resets.items():
            lines.append(f'        if self.inputs.p_{reset} == {active} {{')
            lines.extend(f'            self.{reg} = {val};' for reg, val in registers.items())
            lines.append('        }')
        lines += ['    }', '    pub fn tick(&mut self) {']
        lines += self.body([d for _, d in self.regs.values()] + operands)
        lines += [f'        let next_{k} = {self.signal(d)};' for k, (_, d) in self.regs.items()]
        lines += prepare
        reset_values = {reg: (rst, active, val) for (rst, active), group in self.async_resets.items()
                        for reg, val in group.items()}
        for reg in self.regs:
            result = f'next_{reg}'
            if reg in reset_values:
                rst, active, value = reset_values[reg]
                result = f'if self.inputs.p_{rst} == {active} {{ {value} }} else {{ {result} }}'
            lines.append(f'        self.{reg} = {result};')
        lines += commit
        lines += ['    }', '    pub fn finish(&mut self) {']
        lines += self.final()
        lines += ['    }', '    pub fn eval_comb(&self) -> Outputs {']
        lines += self.body(self.outputs.values())
        lines += ['        Outputs {'] + [f'            p_{k}: {self.signal(bits)},' for k, bits in self.outputs.items()]
        lines += ['        }', '    }', '    pub fn get_outputs(&self) -> Outputs { self.eval_comb() }', '}']
        return '\n'.join(lines)+'\n'


def compile_model(path, top, params, mode='RV32IM', stage='D', *, ple_code_depth=512,
                  ple_state_depth=512, ple_lanes=0, ple_active_lanes=None,
                  ple_cache_kib=0, i_cache_kib=8, d_cache_kib=4, profile=None,
                  tile_replicas=None, tile_shared=()):
    with tempfile.TemporaryDirectory() as tmp:
        module = elaborate(path, top, params, Path(tmp), flatten=tile_replicas is not None)
        if tile_replicas is not None:
            from ple.compiler.tile import TileKernel
            if (mode not in ('RV32IM', 'PLE') or ple_active_lanes is not None
                    or (mode == 'PLE' and not ple_lanes)):
                raise ValueError('tile requires RV32IM or PLE with an explicit PE count')
            return TileKernel(module, tile_replicas, tile_shared,
                              lanes=ple_lanes if mode == 'PLE' else 0,
                              code_depth=ple_code_depth, state_depth=ple_state_depth)
        if tile_shared:
            raise ValueError('shared tile inputs require --tile-replicas')
        if mode == 'PLE':
            from ple.compiler.backend import PleModel
            return PleModel(module, code_depth=ple_code_depth, state_depth=ple_state_depth,
                            lanes=ple_lanes, active_lanes=ple_active_lanes)
        if mode == 'AUTO':
            from ple.compiler.selection import Target, choose
            if ple_active_lanes is not None or ple_lanes not in (0, 1, 2, 4, 8):
                raise ValueError('AUTO requires the physical PE count and chooses the active count itself')
            target = Target(ple_lanes, ple_cache_kib, ple_code_depth, ple_state_depth,
                            i_cache_kib, d_cache_kib)
            return choose(module, target, profile)
        if mode == 'RV32IM':
            return Model(module)
        if mode != 'RV32_V1_ACCEL' or stage not in ('A','B','C','D','PACK','PA'):
            raise ValueError('unknown code generation mode or stage')
        from v1_accel import AcceleratedModel
        return AcceleratedModel(module, stage)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path)
    parser.add_argument('--top', required=True)
    parser.add_argument('-P', action='append', default=[], metavar='NAME=INT')
    parser.add_argument('--mode', choices=['RV32IM','RV32_V1_ACCEL','PLE','AUTO'], default='RV32IM')
    parser.add_argument('--stage', choices=['A','B','C','D','PACK','PA'], default='D')
    parser.add_argument('--ple-lanes', type=int, choices=[1,2,4,8], default=0, help='enable VLIW for this PE count')
    parser.add_argument('--ple-active-lanes', type=int, choices=[1,2,4,8],
                        help='active PE count for an SDRAM PLE program')
    parser.add_argument('--ple-cache-kib', type=int, default=0, help='target PLE cache for AUTO')
    parser.add_argument('--i-cache-kib', type=int, default=8)
    parser.add_argument('--d-cache-kib', type=int, default=4)
    parser.add_argument('--profile', type=Path, help='measured SV2Rust profile for AUTO')
    parser.add_argument('--ple-code-depth', type=int, help='instruction rows in target PLE')
    parser.add_argument('--ple-state-depth', type=int, default=512, help='32-bit words per target PLE state bank')
    parser.add_argument('--tile-replicas', type=int, metavar='N',
                        help='generate one reusable entry from N copies of a combinational work item')
    parser.add_argument('--tile-shared-input', action='append', default=[], metavar='PORT',
                        help='place a shared input word before the per-replica ports')
    parser.add_argument('-o', required=True, type=Path)
    args = parser.parse_args()
    if args.ple_active_lanes is not None and args.mode != 'PLE':
        parser.error('--ple-active-lanes requires --mode PLE')
    if args.ple_code_depth is None:
        args.ple_code_depth = 1024 if args.mode == 'AUTO' or args.tile_replicas is not None else 512
    try:
        model = compile_model(args.source, args.top, dict(x.split('=') for x in args.P),
                              args.mode, args.stage, ple_code_depth=args.ple_code_depth,
                              ple_state_depth=args.ple_state_depth, ple_lanes=args.ple_lanes,
                              ple_active_lanes=args.ple_active_lanes, ple_cache_kib=args.ple_cache_kib,
                              i_cache_kib=args.i_cache_kib, d_cache_kib=args.d_cache_kib,
                              profile=args.profile or (DEFAULT_PLE_PROFILE if args.mode == 'AUTO' else None),
                              tile_replicas=args.tile_replicas, tile_shared=args.tile_shared_input)
        if args.mode == 'AUTO':
            print('SV2Rust backend: ' + model.selection, file=sys.stderr)
        args.o.write_text(model.rust())
    except (ValueError, OSError) as e:
        parser.exit(1, f'sv2rust: {e}\n')
