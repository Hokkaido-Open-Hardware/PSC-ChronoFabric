"""Choose an execution backend from measurements for the elaborated design."""
from dataclasses import asdict, dataclass
from hashlib import sha256
import json
from math import isfinite
from pathlib import Path

from ple.compiler.backend import PleModel
from sv2rust import Model


@dataclass(frozen=True)
class Target:
    physical_pe: int
    ple_cache_kib: int
    code_rows: int
    state_words: int
    i_cache_kib: int = 8
    d_cache_kib: int = 4


def design_key(module):
    data = json.dumps(module, sort_keys=True, separators=(',', ':')).encode()
    return sha256(data).hexdigest()


def measured_cycles(value):
    if type(value) not in (int, float) or not isfinite(value) or value <= 0:
        raise ValueError('profile cycle counts must be positive finite numbers')
    return value


def choose(module, target, profile):
    cpu = Model(module)
    cpu.selection = 'RV32IM (no measurement for this circuit and target)'
    if profile is None:
        return cpu
    data = json.loads(Path(profile).read_text())
    if not isinstance(data, dict) or data.get('version') != 1 or not isinstance(data.get('designs'), dict):
        raise ValueError('unsupported SV2Rust profile version')
    variants = data['designs'].get(design_key(module), [])
    row = next((variant for variant in variants if variant['target'] == asdict(target)), None)
    if row is None:
        return cpu

    timings = row['cycles']
    if not isinstance(timings, dict) or '0' not in timings:
        raise ValueError('profile is missing the RV32IM measurement')
    cpu_cycles = measured_cycles(timings['0'])
    candidates = []
    for key, value in timings.items():
        if key not in ('0', '1', '2', '4', '8') or int(key) > target.physical_pe:
            raise ValueError('profile contains an invalid active PE count')
        if key != '0' and (cycles := measured_cycles(value)) < cpu_cycles:
            candidates.append((cycles, int(key)))
    for cycles, active in sorted(candidates):
        model = PleModel(module, target.code_rows, target.state_words,
                         target.physical_pe, active_lanes=active)
        if not model.fallback and not model.scalar_reason:
            model.selection = (f'PLE ({active}/{target.physical_pe} PE, '
                               f'{cycles:.2f} CPU clocks/tick; RV32IM {cpu_cycles:.2f})')
            return model
    cpu.selection = f'RV32IM ({cpu_cycles:.2f} CPU clocks/tick)'
    return cpu
