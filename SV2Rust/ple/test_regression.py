"""PLE compiler and CPU_V1 MMIO regression tests.

Run with python3 -B SV2Rust/ple/test_regression.py. PLE_TEST_SIMULATOR can
name an existing 1 PE Vv1_tb built by ple/benchmark/sim.py.
"""
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile
import unittest
from dataclasses import asdict

SV = Path(__file__).resolve().parents[1]
ROOT = SV.parent
sys.path.insert(0, str(SV))

from benchmark import build_image
from ple.benchmark.sim import simulator
from sv2rust import compile_model, elaborate
from ple.compiler.backend import PleModel
from ple.compiler.schedule import NOP
from ple.compiler.selection import Target, choose, design_key


class Workspace(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        scratch = ROOT / 'tmp'
        scratch.mkdir(exist_ok=True)
        workspace = tempfile.TemporaryDirectory(prefix='ple-test-', dir=scratch)
        cls.addClassCleanup(workspace.cleanup)
        cls.work = Path(workspace.name)


class CompilerTests(Workspace):
    def test_explicit_tile_ports(self):
        source = self.work / 'explicit_tile.sv'
        source.write_text('''module explicit_tile(input [3:0] old, delta,
            output [3:0] next_value, output [3:0] observed);
            assign next_value = old + delta;
            assign observed = old;
        endmodule
''')
        kwargs = dict(tile_replicas=2, tile_shared=('delta',))
        cpu = compile_model(source, 'explicit_tile', {}, **kwargs)
        self.assertEqual(list(cpu.model.inputs), ['s_delta', 'l0_old', 'l1_old'])
        self.assertEqual(list(cpu.model.outputs),
                         ['l0_next_value', 'l0_observed', 'l1_next_value', 'l1_observed'])
        (self.work / 'tile_probe.rs').write_text(cpu.rust().replace('#![no_std]', '') + '''
fn main() {
    assert_eq!(evaluate(&[0x13, 14, 0x28]), [1, 14, 11, 8]);
}
''')
        subprocess.run(['rustc', '--edition=2021', 'tile_probe.rs'], cwd=self.work, check=True)
        subprocess.run(['./tile_probe'], cwd=self.work, check=True)
        for pe in (1, 2, 4, 8):
            ple = compile_model(source, 'explicit_tile', {}, 'PLE', ple_lanes=pe, **kwargs)
            self.assertGreater(ple.rows, 0)
            self.assertLessEqual(ple.rows, 1024)
        with self.assertRaisesRegex(ValueError, 'combinational ports'):
            compile_model(ROOT / 'user_rtl/counter/counter.sv', 'counter', {}, tile_replicas=1)
        with self.assertRaisesRegex(ValueError, 'exceeds 64'):
            compile_model(source, 'explicit_tile', {}, tile_replicas=33)
        with self.assertRaisesRegex(ValueError, 'shared tile ports must be inputs'):
            compile_model(source, 'explicit_tile', {}, tile_replicas=1, tile_shared=('next_value',))

    def test_auto_selects_measured_active_width(self):
        source = ROOT / 'user_rtl/counter/counter.sv'
        module = elaborate(source, 'counter', {}, self.work)
        target = Target(8, 64, 1024, 512)
        profile = self.work / 'profile.json'
        profile.write_text(json.dumps({'version': 1, 'designs': {
            design_key(module): [{'target': asdict(target),
                                  'cycles': {'0': 150, '1': 100, '2': 80, '4': 80, '8': 90}}]}}))
        result = choose(module, target, profile)
        self.assertEqual((result.lanes, result.active_lanes), (8, 2))
        self.assertIn('write(136,2)', result.rust())
        self.assertTrue(all(word == NOP for index, word in enumerate(result.code) if index % 8 >= 2))
        self.assertTrue(choose(module, Target(8, 16, 1024, 512), profile).selection.startswith('RV32IM'))

    def test_long_dependency_chain(self):
        source = self.work / 'serial_chain.sv'
        depth = 1200
        lines = ['module serial_chain(input [15:0] a, b, output [15:0] result);',
                 'wire [15:0] step_0 = a;']
        for i in range(depth):
            operator = '+' if i % 2 else '^'
            lines.append(f'wire [15:0] step_{i+1} = step_{i} {operator} b;')
        source.write_text('\n'.join([*lines, f'assign result = step_{depth};', 'endmodule']))
        module = elaborate(source, 'serial_chain', {}, self.work)
        for lanes in (0, 1, 2, 4, 8):
            with self.subTest(lanes=lanes):
                model = PleModel(module, code_depth=2048, lanes=lanes)
                self.assertEqual((model.lanes, model.fallback), (lanes, ''))
                self.assertGreaterEqual(len(model.code) // (lanes or 1), depth)
                if lanes:
                    self.assertGreaterEqual(model.critical_path, depth)
                default_target = PleModel(module, lanes=lanes)
                self.assertEqual(default_target.fallback, 'program/state capacity exceeded')

    def test_common_finish(self):
        source = ROOT / 'user_rtl/benchmark/benchmark.sv'
        consumer = self.work / 'consumer.rs'
        consumer.write_text('''#![no_std]
use circuit::{Circuit, Inputs, Outputs};
pub fn run(c: &mut Circuit, inputs: Inputs) -> Outputs {
    c.set_inputs(inputs);
    c.tick();
    c.finish();
    c.get_outputs()
}
''')
        for mode in ('RV32IM', 'RV32_V1_ACCEL', 'PLE'):
            with self.subTest(mode=mode):
                model = compile_model(source, 'benchmark', {'LANES': 9}, mode)
                rust = model.rust()
                if mode == 'RV32_V1_ACCEL':
                    self.assertIn('result: u32', rust)  # optimized recurrence
                circuit = self.work / 'circuit.rs'
                circuit.write_text(rust)
                flags = ['rustc', '--edition=2021', '--target=riscv32im-unknown-none-elf', '--crate-type=rlib']
                subprocess.run([*flags, circuit], cwd=self.work, check=True)
                result = subprocess.run([*flags, consumer, '--extern', 'circuit=libcircuit.rlib'],
                                        cwd=self.work, capture_output=True, text=True)
                self.assertEqual(result.returncode, 0, result.stderr)


class RuntimeTests(Workspace):
    @classmethod
    def setUpClass(cls):
        super().setUpClass()
        reuse = os.getenv('PLE_TEST_SIMULATOR')
        cls.sim = Path(reuse).resolve() if reuse else simulator(cls.work / 'sim', 1)

    def check_fault(self, lanes, corruption, call, error):
        source = ROOT / 'user_rtl/counter/counter.sv'
        model = compile_model(source, 'counter', {}, 'PLE', ple_lanes=lanes)
        self.assertEqual((model.lanes, model.fallback), (lanes, ''))
        folder = self.work / self._testMethodName
        folder.mkdir()
        (folder / 'circuit.rs').write_text(model.rust())
        firmware = folder / 'firmware.rs'
        firmware.write_text(f'''#![no_std]
#![no_main]
use circuit::{{Circuit, Inputs, error_code}};
use core::ptr::write_volatile;

core::arch::global_asm!(".section .text.start,\\\"ax\\\"", ".global _start",
    "_start:", "lui sp, 0x100", "call run", "1: j 1b");

fn mmio(reg: usize, value: u32) {{
    unsafe {{ write_volatile((0x1000_b000 + reg) as *mut u32, value) }}
}}

fn report(value: u32) {{ unsafe {{ write_volatile(0x100000 as *mut u32, value) }} }}
fn done() -> ! {{
    unsafe {{ write_volatile(0x100004 as *mut u32, 1) }}
    loop {{ core::hint::spin_loop(); }}
}}

#[no_mangle]
extern "C" fn run() -> ! {{
    let mut c = unsafe {{ Circuit::attach() }};
    c.set_inputs(Inputs {{ p_rst: 0, p_en: 1 }});
    c.tick();
    c.finish();
    report(c.get_outputs().p_count);
    {corruption.format(eval_pc=model.eval_pc)}
    {call}
    report(0xbad);
    done();
}}

#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! {{
    report(0x100 + error_code());
    done();
}}
''')
        build_image(folder, firmware)
        result = subprocess.run([self.sim, '+IMAGE=fw.mem', '+BEGIN=fffffffc', '+END=fffffff8',
                                 '+MAX_CYCLES=50000'], cwd=folder, text=True, capture_output=True)
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        output = [int(word, 16) for word in re.findall(r'^OUT (\w+)', result.stdout, re.M)]
        self.assertEqual(output, [1, 0x100 + error])

    def test_finish_rejects_state_overflow(self):
        self.check_fault(0, 'mmio(48, 0xffff_ffff); mmio(52, 0);', 'c.finish();', 4)

    def test_output_rejects_state_read_overflow(self):
        corruption = ('mmio(48, 512); '
                      'unsafe {{ core::ptr::read_volatile(0x1000_b034 as *const u32); }}')
        self.check_fault(1, corruption, 'report(c.get_outputs().p_count);', 4)

    def test_output_rejects_invalid_eval_instruction(self):
        self.check_fault(0, 'mmio(40, 2 * {eval_pc}); mmio(44, 0); mmio(44, 60 << 26);',
                         'report(c.get_outputs().p_count);', 6)

    def test_state_output_rejects_invalid_tick_instruction(self):
        self.check_fault(1, 'mmio(40, 0x8000_0000); mmio(44, 0); mmio(44, 60 << 26); c.tick();',
                         'report(c.get_outputs().p_count);', 6)


if __name__ == '__main__':
    unittest.main()
