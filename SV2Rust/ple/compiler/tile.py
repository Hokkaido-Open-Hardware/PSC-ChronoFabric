"""Compile an explicit, stateless RTL tile interface."""

import json

from sv2rust import Model
from ple.compiler.backend import PleModel


def replicate(module, replicas, shared):
    """Replicate a work item; share only named input ports between replicas."""
    ports = module['ports']
    inputs = [name for name, port in ports.items() if port['direction'] == 'input']
    outputs = [name for name, port in ports.items() if port['direction'] == 'output']
    if not set(shared) <= set(inputs):
        raise ValueError('shared tile ports must be inputs')
    local = [name for name in inputs if name not in shared]
    if not 1 <= replicas <= 64 or not local or not outputs:
        raise ValueError('tile requires 1..64 replicas and local inputs and outputs')
    if max(len(shared) + replicas * len(local), replicas * len(outputs)) > 64:
        raise ValueError('tile exceeds 64 input or output words')
    if any(len(port['bits']) > 32 for port in ports.values()):
        raise ValueError('tile ports must fit in 32-bit words')

    def bits(signals, mapping):
        return [mapping[bit] if isinstance(bit, int) else bit for bit in signals]

    # Allocate distinct bits for the private nets, while preserving aliases
    # between ports and cells, including outputs wired straight to an input.
    cells = module['cells']
    groups = [port['bits'] for port in ports.values()]
    groups += [signal for cell in cells.values() for signal in cell['connections'].values()]
    signals = sorted({bit for group in groups for bit in group if isinstance(bit, int)})
    shared_bits = {bit for name in shared for bit in ports[name]['bits']}
    result = {'ports': {f's_{name}': ports[name] for name in shared},
              'cells': {}, 'netnames': {}}
    for lane in range(replicas):
        mapping = {bit: bit if bit in shared_bits else signals[-1] + 1 + lane * len(signals) + i
                   for i, bit in enumerate(signals)}
        for name in (*local, *outputs):
            port = ports[name]
            result['ports'][f'l{lane}_{name}'] = {**port, 'bits': bits(port['bits'], mapping)}
        for name, cell in cells.items():
            result['cells'][f'l{lane}_{name}'] = {
                **cell, 'connections': {pin: bits(wires, mapping)
                                        for pin, wires in cell['connections'].items()}}
    return result


class TileKernel:
    def __init__(self, module, replicas, shared, *, lanes=0, code_depth=1024, state_depth=512):
        model = Model(module)
        if model.regs or model.memories:
            raise ValueError('tile kernel must expose old and next state through combinational ports')
        if len(shared) != len(set(shared)):
            raise ValueError('duplicate shared tile input')
        tiled = replicate(module, replicas, shared)
        self.replicas = replicas
        self.lanes = lanes
        self.inputs = len(model.inputs) - len(shared)
        self.outputs = len(model.outputs)
        self.shared = len(shared)
        self.model = Model(tiled)
        self.code = []
        self.state_words = 0
        if lanes:
            ple = PleModel(tiled, min(code_depth, 1024), state_depth, lanes, eval_only=True)
            if ple.fallback or ple.scalar_reason or ple.lanes != lanes:
                raise ValueError(ple.scalar_reason or ple.fallback or 'tile requires VLIW code')
            self.code = ple.code
            self.state_words = ple.ram_words

    @property
    def rows(self):
        return len(self.code) // (self.lanes or 1)

    def rust(self):
        model = self.model
        lines = [
            '#![no_std]', '#![allow(unused_parens, non_snake_case)]',
            f'pub const REPLICAS: usize = {self.replicas};',
            f'pub const INPUT_WORDS: usize = {len(model.inputs)};',
            f'pub const OUTPUT_WORDS: usize = {len(model.outputs)};',
            f'pub const INPUT_PORTS: [&str; INPUT_WORDS] = {json.dumps(list(model.inputs))};',
            f'pub const OUTPUT_PORTS: [&str; OUTPUT_WORDS] = {json.dumps(list(model.outputs))};',
            f'pub const PLE_LANES: usize = {self.lanes};',
            f'pub const PLE_SCRATCH_WORDS: usize = {self.state_words};',
            f'pub const INPUT_MASKS: [u32; INPUT_WORDS] = {[2**len(bits)-1 for bits in model.inputs.values()]};',
            f'pub static CODE: &[u64] = &{self.code};',
        ]
        if not self.lanes:
            lines += [
                'struct Inputs {',
                *(f'    p_{name}: u32,' for name in model.inputs),
                '}',
                'struct Eval { inputs: Inputs }',
                'impl Eval {',
                '    #[inline(always)]',
                '    fn eval(&self) -> [u32; OUTPUT_WORDS] {',
                *model.body(model.outputs.values()),
                '        [',
                *(f'            {model.signal(bits)},' for bits in model.outputs.values()),
                '        ]',
                '    }',
                '}',
                '#[inline(always)]',
                'pub fn evaluate(input: &[u32; INPUT_WORDS]) -> [u32; OUTPUT_WORDS] {',
                '    Eval { inputs: Inputs {',
                *(f'        p_{name}: input[{i}] & {2**len(bits)-1},'
                  for i, (name, bits) in enumerate(model.inputs.items())),
                '    } }.eval()',
                '}',
            ]
        return '\n'.join(lines) + '\n'
