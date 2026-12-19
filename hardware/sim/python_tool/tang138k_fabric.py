"""Prepare the mapped PSC_ONE_138K_Chip fabric for nextpnr on GW5AST-138C.

Keep the existing fabric cells and connectivity. End paths at registers at
unsupported IP boundaries. This is a timing experiment, never a board image.
"""
import argparse
from collections import Counter
import json
from pathlib import Path
import re


TOP = "PSC_ONE_138K_Chip"
BOUNDARIES = {"RiscV_AE350_SOC_Top", "DDR3_Memory_Interface_Top",
              "Gowin_PLL_AE350", "Gowin_PLL", "Gowin_HDMI_PLL", "Gowin_CLKDIV",
              "OSER10", "ELVDS_OBUF", "$_TBUF_", "$print", "$scopeinfo"}


def bits(cells, direction):
    return {b for cell in cells.values() for pin, pins in cell["connections"].items()
            if cell["port_directions"][pin] == direction
            for b in pins if isinstance(b, int)}


def prepare(design, cst, freq):
    module = design["modules"][TOP]
    cells = module["cells"]
    nets = module["netnames"]
    ports = module["ports"]
    pads = dict(re.findall(r'^IO_LOC\s+"([^"]+)"\s+(\w+);', cst, re.M))
    locations, constraints = [], []
    ip = {name: cells.pop(name) for name in list(cells) if cells[name]["type"] in BOUNDARIES}
    for kind in ("DDR3_Memory_Interface_Top", "RiscV_AE350_SOC_Top", "Gowin_HDMI_PLL"):
        if sum(c["type"] == kind for c in ip.values()) != 1:
            raise ValueError(f"Expected one {kind} in {TOP}")
    fabric = Counter(c["type"] for c in cells.values())
    new_bit = max(b for n in nets.values() for b in n["bits"] if isinstance(b, int))

    def allocate():
        nonlocal new_bit
        new_bit += 1
        return new_bit

    def add(name, kind, outpin, **pins):
        if name in cells:
            raise ValueError(name)
        cells[name] = dict(hide_name=0, type=kind, parameters={}, attributes={},
                           port_directions={p: "output" if p == outpin else "input" for p in pins},
                           connections={p: [b] for p, b in pins.items()})

    def pad(name, board_pin, bit, direction="input"):
        ext = allocate()
        ports[name] = {"direction": direction, "bits": [ext]}
        nets[name] = {"hide_name": 0, "bits": [ext], "attributes": {}}
        locations.append(f'IO_LOC "{name}" {pads[board_pin]};')
        if direction == "input":
            add(name + "_ibuf", "IBUF", "O", I=ext, O=bit)
        else:
            add(name + "_obuf", "OBUF", "O", I=bit, O=ext)

    # The DDR AHB port uses the DDR user clock. The EXTS AHB port has
    # its own 50 MHz clock. Preserve that crossing and the video/LCD clocks.
    user, = nets["clk_x1"]["bits"]
    ddr, = nets["u_soc.DDR_HCLK"]["bits"]
    exts, = nets["u_soc.EXTS_HCLK"]["bits"]
    video, = nets["clk_p"]["bits"]
    lcd, = nets["u_soc.u_lcd.div_clk"]["bits"]
    if ddr != user:
        for c in cells.values():
            for p, pins in c["connections"].items():
                if ddr in pins:
                    c["connections"][p] = [user if b == ddr else b for b in pins]
        for net in nets.values():
            net["bits"] = [user if b == ddr else b for b in net["bits"]]

    inputs, outputs = bits(cells, "input"), bits(cells, "output")
    original = ports.copy()
    ports.clear()
    # Keep one unambiguous net name per clock for nextpnr's CST/SDC.
    # PG484 in this database provides just one BUFG. The three auxiliary
    # clocks use general routing, so this is only a comparison harness.
    for name, pin, bit, mhz in [("clk_x1", "sys_clk", user, freq),
                                ("exts_clk", "UART_RXD", exts, 50),
                                ("clk_p", "UART_TXD", video, 150),
                                ("lcd_clk", "led[7]", lcd, 20)]:
        for alias in [k for k, net in nets.items() if net["bits"] == [bit]]:
            del nets[alias]
        nets[name] = {"hide_name": 0, "bits": [bit], "attributes": {}}
        pad(name + "_pin", pin, bit)
        constraints.append(f"create_clock -period {1000/mhz:.6f} [get_nets {name}]")
    locations.append('CLOCK_LOC "clk_x1" BUFG;')
    for name in ("sys_reset", "gpio_uart_rx", "SD_D0", "gpio_uart_tx", "SD_D3", "SD_CLK", "SD_CMD", "led"):
        port = original[name]
        for i, bit in enumerate(port["bits"]):
            if name == "led" and i >= 6:  # two tied-off outputs
                continue
            pin = f"led[{i}]" if name == "led" else name
            pad("pad_" + pin.replace("[", "_").replace("]", ""), pin, bit, port["direction"])

    # Each IP output bit used in the fabric gets an independent FF.
    # Shift data through the source FFs, separately in each clock domain.
    stimulus = allocate()
    pad("serial_in", "led[6]", stimulus)
    previous = {}
    driven = bits(cells, "output")
    constants = bits({k: c for k, c in cells.items() if c["type"] in ("VCC", "GND")}, "output")
    for instance, cell in ip.items():
        for pin, pins in cell["connections"].items():
            clock = video if cell["type"] == "OSER10" else exts if pin.startswith("EXTS_") else user
            for i, bit in enumerate(pins):
                if not isinstance(bit, int) or bit in constants:
                    continue
                name = f"boundary.{instance}.{pin}_{i}"
                direction = cell["port_directions"][pin]
                if direction == "output" and bit in inputs and bit not in driven:
                    add(name, "DFF", "Q", CLK=clock, D=previous.get(clock, stimulus), Q=bit)
                    previous[clock] = bit
                    driven.add(bit)
                elif direction == "input" and bit in outputs and cell["type"] != "$print":
                    add(name, "DFF", "Q", CLK=clock, D=bit, Q=allocate())

    floating = bits(cells, "input") - bits(cells, "output")
    floating -= {port["bits"][0] for port in ports.values() if port["direction"] == "input"}
    if floating:
        raise ValueError(f"Undriven fabric connections: {sorted(floating)[:20]}")
    print(f"{TOP}: retained {sum(fabric.values())} mapped fabric cells, "
          f"added {sum(k.startswith('boundary.') for k in cells)} boundary FFs")
    print("Timing estimate only. Excludes hard IP, clock generators, PHY and I/O timing.")
    return "\n".join(locations) + "\n", "\n".join(constraints) + "\n"


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("directory", type=Path)
    parser.add_argument("cst", type=Path)
    parser.add_argument("freq", type=float)
    args = parser.parse_args()
    with (args.directory / "chip.json").open() as stream:
        design = json.load(stream)
    pins, clocks = prepare(design, args.cst.read_text(), args.freq)
    (args.directory / "chip_fabric.cst").write_text(pins)
    (args.directory / "chip_fabric.sdc").write_text(clocks)
    with (args.directory / "chip_fabric.json").open("w") as stream:
        json.dump(design, stream)
