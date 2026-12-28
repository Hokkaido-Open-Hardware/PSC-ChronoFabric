"""Restrict macro timing to physical configuration and clock connections.

Unprogrammed mux choices are mutually exclusive. Paths through all possible
choices in the abstract would introduce cycles and fictitious user delays.
Leave every pin and its loading, and the physical LEF and GDS, unchanged.
"""
from pathlib import Path

tile = Path(__file__).resolve().parents[2] / "tmp/fab/results/asap7/tile/base"
result = []
depth = kept = omitted = pins = 0
for line in (tile / "LUT4AB_typ.lib").read_text().splitlines(keepends=True):
    if line.startswith('    pin("'):
        pin = line.split('"')[1]
        pins += 1
    if line.strip() == "timing() {":
        if pin.startswith(("UserCLK", "FrameData", "FrameStrobe")):
            kept += 1
        else:
            depth = 1
            omitted += 1
            continue
    if depth:
        depth += line.count("{") - line.count("}")
    else:
        result.append(line)
if depth or pins != 510 or kept != 56 or not omitted:
    raise ValueError((depth, pins, kept, omitted))
(tile / "fabric.lib").write_text("".join(result))
