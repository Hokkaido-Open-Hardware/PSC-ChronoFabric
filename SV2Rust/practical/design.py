"""Elaborate the fixed benchmark designs, exposing read-only observation ports."""
from pathlib import Path
import json
import re
import time
import struct
import subprocess
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
RTL = ROOT / 'hardware/rtl/soc'
sys.path.insert(0, str(HERE.parent))
from sv2rust import Model


def probe(source, module, expression, port, width, child=None):
    pattern = rf'(module {module}\s*(?:#\(.*?\)\s*)?\()(.*?)(\);)(.*?)(endmodule)'
    def edit(match):
        start, ports, end, body, tail = match.groups()
        if child:
            body, count = re.subn(rf'\b{child}\s*\(', rf'{child}(.{port}({port}), ', body)
            if count != 1:
                raise ValueError(f'missing {child} in {module}')
        else:
            body += f'\nassign {port} = {expression};\n'
        return start + ports + f', output wire [{width-1}:0] {port}' + end + body + tail
    result, count = re.subn(pattern, edit, source, flags=re.S)
    if count != 1:
        raise ValueError(f'missing {module}')
    return result


def sources(case, work):
    top = 'cpu' if case == 'system' else case
    uart = RTL/'mmio/UART/PSC_RV32IS_UART.v'
    spi = RTL/'mmio/PSC_SDCARD/src/PSC_SDCard_SPI.sv'
    if top != 'cpu':
        src = uart.read_text()
        for name in ('UART_TX','UART_RX'):
            src = probe(src, name, 'state', 'bench_state', 2)
        uart = work/'uart_probe.v'
        uart.write_text(src)
        src = probe(spi.read_text(), 'PSC_SDCard_SPI', '{spi_active,bitcnt}', 'bench_state', 4)
        spi = work/'spi_probe.sv'
        spi.write_text(src)
    files = [uart, spi,
             RTL/'cpu_v1/src/Fetch_Fifo.sv', HERE/'peripherals.sv']
    flags = ['-DSYSTEM'] if case == 'system' else []
    if top == 'cpu':
        subprocess.run(['riscv64-unknown-elf-gcc', '-march=rv32i', '-mabi=ilp32',
                        '-nostdlib', '-Wl,-Ttext=0,--no-relax', *flags, '-x','assembler-with-cpp', HERE/'workload.s',
                        '-o', 'program.elf'], cwd=work, check=True)
        subprocess.run(['riscv64-unknown-elf-objcopy', '-O', 'binary', '-j', '.text',
                        'program.elf', 'program.bin'], cwd=work, check=True)
        words = struct.iter_unpack('<I', (work/'program.bin').read_bytes())
        cases = '\n'.join(f"{i}: insn = 32'h{w:08x};" for i,(w,) in enumerate(words))
        (work/'rom.v').write_text('module program_rom(input [31:0] addr, output reg [31:0] insn);'
                                   +'always @* case(addr)\n'+cases+"\ndefault: insn=32'h13; endcase endmodule")
        folder = RTL/'cpu_v1/src'
        pkg = folder/'PSC_Types.sv'
        files = [pkg]
        chain = {'PSC_Register': None, 'PSC_InstructionUnit': 'u_regfile',
                 'PSC_RV32_InstructionEngine': 'u_inst_unit', 'PSC_RV32_core': 'u_inst_engine'}
        for path in sorted(set(folder.glob('*.sv')) - {pkg}):
            if path.stem in chain:
                copy = work/path.name
                copy.write_text(probe(path.read_text(), path.stem,
                    "register_wenb && rf_wen && w_addr != 0 ? {1'b1,w_addr,w_data} : 38'b0",
                    'bench_wb', 38, chain[path.stem]))
                path = copy
            files.append(path)
        files += [uart, work/'rom.v', HERE/'cpu.sv']
    started = time.perf_counter()
    with (work/'design.v').open('w') as out:
        subprocess.run(['sv2v','-E','Assert','-E','SeverityTask','--top='+top, *flags, *files], stdout=out, check=True)
    return top, time.perf_counter() - started, [*flags, *files]


def convert(work, top):
    # sv2v inserts a constant initialization to implement always_comb time-zero evaluation.
    # Reject simulation constructs before Yosys can discard active behavior.
    source = (work/'design.v').read_text()
    code = re.sub(r'//[^\n]*|/\*.*?\*/', '', source, flags=re.S)
    code = code.replace('initial _sv2v_0 = 0;', '')
    if re.search(r'\binitial\b|\b(?:force|release|wait|task|assert|assume|cover|casex|casez)\b|'
                 r'\$(?!signed\b|unsigned\b|clog2\b)\w+|#\s*\d|'
                 r"'(?:s?[bodh][0-9a-f_xz?]*[xz?]|[xz])", code, re.I):
        raise ValueError('unsupported construct in elaborated benchmark')
    script = (f'read_verilog -noautowire design.v; hierarchy -check -top {top}; '
              'proc -norom; flatten; opt -nodffe -nosdff; memory_map; '
              'opt -nodffe -nosdff; wreduce t:$mul; opt_clean; check -assert; write_json net.json')
    subprocess.run(['yosys','-ql','yosys.log','-p',script], cwd=work, check=True)
    return Model(json.loads((work/'net.json').read_text())['modules'][top])
