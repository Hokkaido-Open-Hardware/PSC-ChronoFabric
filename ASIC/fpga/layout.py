"""Read the merged GDS and plot metal layers, expanding all instances."""
from pathlib import Path
import json
import math
import sys

import klayout.lay as lay

n = int(sys.argv[1])
work = Path("/work/tmp/fab")
gds = work / f"results/asap7/n{n}/base/6_final.gds"
view = lay.LayoutView()
view.load_layout(str(gds), 0)
chip = view.active_cellview().layout()
top = chip.top_cell()
tile = chip.cell("LUT4AB")
if top.name != "eFPGA_top" or not tile or tile.is_empty():
    raise ValueError("Incomplete GDS hierarchy")
tiles = sum(inst.size() for inst in top.each_inst() if inst.cell == tile)
if tiles != n*n:
    raise ValueError(f"Found {tiles} tiles")
for cell, tag in [(top, f"n{n}"), (tile, "tile")]:
    report = work / f"logs/asap7/{tag}/base/6_report.json"
    area = json.loads(report.read_text())["finish__design__die__area"]
    if not math.isclose(cell.dbbox().area(), area, rel_tol=1e-5):
        raise ValueError(f"Die area mismatch for {tag}")
print(top.name, tiles, top.dbbox(), tile.dbbox(), flush=True)
view.set_config("background-color", "#091427")
view.set_config("grid-visible", "false")
view.set_config("text-visible", "false")
colors = {20: 0x153055, 30: 0x205384, 40: 0x229CA1, 50: 0xF1BA65}
for layer in view.each_layer():
    number = layer.source_layer
    layer.visible = number in colors and layer.source_datatype == 0
    if layer.visible:
        layer.fill_color = colors[number]
        layer.frame_color = colors[number]
        layer.dither_pattern = 0
view.max_hier()
view.zoom_fit()
width = 1800
height = round(width * top.dbbox().height() / top.dbbox().width())
view.save_image(str(work / f"n{n}.png"), width, height)
