"""Configure an extracted Tang Mega 138K project for PLE60 / DDR400."""
import argparse
from pathlib import Path
import re
import shutil


def replace(path, pairs):
    text = path.read_text()
    for old, new in pairs:
        if text.count(old) != 1:
            raise ValueError(f"{path}: expected exactly one {old!r}")
        text = text.replace(old, new)
    path.write_text(text)


def localize_ip_paths(src):
    # The vendor archive records absolute generator output directories.
    # Keep IP regeneration inside this project, including after relocation.
    for mod in src.rglob('*.mod'):
        text = mod.read_text()
        local = re.sub(r'^-path .+$', lambda _: f'-path {mod.parent.resolve()}/', text, flags=re.M)
        if text != local:
            mod.write_text(local)
    macro = src/'riscv_ae350_soc'/'riscv_ae350_soc.ipc'
    text = macro.read_text()
    local = re.sub(r'^createin_path=.+$', lambda _: f'createin_path={macro.parent.resolve()}', text, flags=re.M)
    if text != local:
        macro.write_text(local)


def prepare(src, ip):
    # Copy the matching vendor-generated IP, including its encrypted netlist.
    # Changing only the IPC file would leave the controller at 320 MHz.
    ddr = src / 'ddr3_memory_interface'
    name = ddr.name
    expected = (ddr / (name + '.ipc')).read_text().replace('MEMORY_CLK=320', 'MEMORY_CLK=400')
    if (ip / (name + '.ipc')).read_text() != expected or 'MEMORY_CLK=400' not in expected:
        raise ValueError('DDR3 IP must match the 138B controller settings at 400 MHz')
    for suffix in ('.ipc', '.v', '.vo', '_tmp.v'):
        shutil.copyfile(ip / (name + suffix), ddr / (name + suffix))

    # Keep the AE350 PLL untouched. Feed its 80 MHz reference into the
    # internal-feedback PLL at 80 * 15 = 1200 MHz. Use /12, /20 and /3.
    pll = src / 'gowin_pll'
    replace(pll/'gowin_pll.v', [('u_pll_init.MULTI_FAC = 12;', 'u_pll_init.MULTI_FAC = 15;')])
    replace(pll/'gowin_pll_mod.v', [('PLL_inst.MDIV_SEL = 12;', 'PLL_inst.MDIV_SEL = 15;'),
                                   ('PLL_inst.ODIV1_SEL = 12;', 'PLL_inst.ODIV1_SEL = 20;')])
    replace(pll/'gowin_pll.mod', [('-mdiv_sel 12', '-mdiv_sel 15'), ('-odiv1_sel 12', '-odiv1_sel 20')])
    localize_ip_paths(src)
    replace(pll/'gowin_pll.ipc', [
        ('ClkfboutVCODivideFactorStaticValue=12', 'ClkfboutVCODivideFactorStaticValue=15'),
        ('Clkout1VCODivideFactorStaticValue=12', 'Clkout1VCODivideFactorStaticValue=20'),
        ('Clkout0ExpectedFrequency=80', 'Clkout0ExpectedFrequency=100'),
        ('Clkout1ExpectedFrequency=80', 'Clkout1ExpectedFrequency=60'),
        ('Clkout2ExpectedFrequency=320', 'Clkout2ExpectedFrequency=400')])
    top = src/'tang138k/top/PSC_ONE_138K_Chip.v'
    replace(top, [('`timescale 1ns / 1ps', '`timescale 1ns / 1ps\n`define PSC_PLE_60_DDR_400')])

    path = src/'PSC_ONE_tang138k_sdc.sdc'
    text = path.read_text().replace('80 MHz x 12 = 960 MHz', '80 MHz x 15 = 1200 MHz')
    text = text.replace('clk80', 'ref100').replace('mem320','mem400')
    text = text.replace('(80 MHz)', '(100 MHz)').replace('(320 MHz)', '(400 MHz)')
    text = text.replace('12.500', '10.000').replace('6.250', '5.000')
    text = text.replace('3.125', '2.500').replace('1.5625', '1.250')
    # The two clocks have distinct trees (PLL vs PHY divider). Time the
    # bundled data explicitly. Only the first toggle FF is asynchronous.
    extra = [
        'create_clock -name ple60 -period 16.666 -waveform {0 8.333} [get_nets {ple_clock}]',
        'set_clock_uncertainty 0.200 -setup -from [get_clocks {ple60}] -to [get_clocks {ple60}]',
    ]
    for channel, req, ack in [('mmio', '16.666', '10.000'), ('line', '10.000', '16.666')]:
        hier = 'u_soc/split.' + channel + '_cdc/'
        extra.append('set_false_path -to [get_pins {' + hier + 'req_sync_0_s0/D ' + hier + 'ack_sync_0_s0/D}]')
        for launch, capture, delay in [('payload', 'dst_request', req), ('response', 'src_result', ack)]:
            endpoints = ('-from [get_regs {' + hier + launch + '_*}] -to [get_regs {' +
                         hier + capture + '_*}]')
            extra.extend(['set_max_delay ' + endpoints + ' ' + delay, 'set_false_path -hold ' + endpoints])
    path.write_text(text.replace('report_timing -setup', '\n'.join(extra) + '\nreport_timing -setup'))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('src', type=Path)
    parser.add_argument('ddr400', type=Path)
    args = parser.parse_args()
    prepare(args.src, args.ddr400)
