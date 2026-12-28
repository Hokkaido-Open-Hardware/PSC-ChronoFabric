"""Resize the FABulous sample, retaining its logic, IO and termination tiles."""
import sys
from pathlib import Path

project = Path(sys.argv[1])
n = int(sys.argv[2])
if n not in (4, 8, 16):
    raise ValueError(n)
csv = project / "fabric.csv"
sample = csv.read_text().splitlines()
grid = [["NULL", *(["N_term_single"] * n), "N_term_RAM_IO"],
        *([["W_IO", *(["LUT4AB"] * n), "RAM_IO"]] * n),
        ["NULL", *(["S_term_single"] * n), "S_term_RAM_IO"]]
used = {tile for row in grid for tile in row}
lines = ["FabricBegin", *[",".join(row) for row in grid], "FabricEnd"]
start = next(i for i, s in enumerate(sample) if s.startswith("ParametersBegin"))
for line in sample[start:]:
    if line.startswith("Supertile,"):
        continue
    if line.startswith("Tile,") and Path(line.split(",")[1]).stem not in used:
        continue
    lines.append(line)
csv.write_text("\n".join(lines) + "\n")
