"""Emit a no_std GPIO snapshot adapter for one generated circuit."""
import argparse
import json
from pathlib import Path
from sv2rust import compile_model, mask


def adapter(model, config):
    used = set()

    def reserve(pin, width):
        if type(pin) is not int or pin < 0 or pin + width > 32:
            raise ValueError('GPIO field exceeds the 32-bit snapshot')
        pins = set(range(pin, pin+width))
        if used & pins:
            raise ValueError('overlapping GPIO fields')
        used.update(pins)

    clk = config['clock']
    reserve(clk, 1)
    lines = ['use circuit::{Circuit, Inputs};', '', '#[derive(Default)]',
             'pub struct Gpio { circuit: Circuit, high: bool, output: u32 }',
             'impl Gpio {', '    pub fn sample(&mut self, pins: u32) -> u32 {',
             f'        let high = pins & (1 << {clk}) != 0;', '        if high && !self.high {',
             '            self.circuit.set_inputs(Inputs {']
    packed = []
    for key, ports in [('inputs', model.inputs), ('outputs', model.outputs)]:
        mapping = config[key]
        if set(mapping) != set(ports):
            raise ValueError(f'{key} mapping must cover {list(ports)}')
        for name, bits in ports.items():
            width = len(bits)
            pin = mapping[name]
            reserve(pin, width)
            if key == 'inputs':
                lines.append(f'                p_{name}: (pins >> {pin}) & {mask(width)},')
            else:
                packed.append(f'out.p_{name} << {pin}')
    lines += ['            });', '            self.circuit.tick();',
              '            let out = self.circuit.get_outputs();',
              '            self.output = '+(' | '.join(packed) or '0')+';', '        }',
              '        self.high = high;', '        self.output', '    }', '}']
    return '\n'.join(lines)+'\n'


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('source', type=Path)
    p.add_argument('--top', required=True)
    p.add_argument('-P', action='append', default=[])
    p.add_argument('--config', required=True, type=Path)
    p.add_argument('-o', required=True, type=Path)
    args = p.parse_args()
    try:
        model = compile_model(args.source, args.top, dict(x.split('=') for x in args.P))
        args.o.write_text(adapter(model, json.loads(args.config.read_text())))
    except (ValueError, KeyError) as e:
        p.exit(1, f'gpio: {e}\n')
