"""Check routed fabric structure and publish hierarchical PPA and GDSII."""
import csv
import gzip
import json
import re
import shutil
import sys
from collections import Counter
from pathlib import Path

ASIC = Path(__file__).resolve().parents[1]
WORK = ASIC.parent / "tmp/fab"
OUT = ASIC / "results/fpga"


def require(ok, message):
    if not ok:
        raise ValueError(message)


def resources(logs):
    # Read the final ORFS time(1) entry for each physical implementation stage.
    elapsed = 0
    peak = 0
    stages = sorted(logs.glob("[2-5]_[0-9]*.log"))
    require(len(stages) == 13, stages)
    for stage in stages:
        times = re.findall(r"Elapsed time: ([\d:.]+)\[.*?Peak memory: (\d+)KB", stage.read_text())
        duration, rss = times[-1]
        elapsed += sum(float(v)*60**i for i, v in enumerate(reversed(duration.split(":"))))
        peak = max(peak, int(rss))
    # Include extraction, IR analysis and GDS generation in the full-flow peak.
    flow_peak = max(int(rss) for log in logs.glob("*.log")
                    for rss in re.findall(rb"Peak memory: (\d+)KB", log.read_bytes()))
    return elapsed, peak / 1024, flow_peak / 1024


def block(target, bits):
    logs = WORK / "logs/asap7" / target / "base"
    results = WORK / "results/asap7" / target / "base"
    finish = json.loads((logs / "6_report.json").read_text())
    design = {k.removeprefix("finish__design__"): v for k, v in finish.items()}
    route = json.loads((logs / "5_2_route.json").read_text())
    net = (results / "6_final.v").read_text()
    flops = re.findall(r"^\s*DFF\w+_ASAP7_75t_R\s+(\S+)", net, re.M)
    outputs = re.findall(r"^ DHL[^;]*?\.Q\(\s*([^\s)]+)", net, re.M)
    pins = Counter(re.findall(r"\.\w+\(\s*([^\s(){}]+)\s*\)", net))
    require(len(set(outputs)) == len(outputs) == bits and all(pins[q] >= 2 for q in outputs),
            f"{target} config latch count or fanout")
    require(len(flops)+bits == design["instance__count__class:sequential_cell"], target)
    sta = (WORK / f"{target}.sta").read_text()
    require(float(re.search(r"^Macro\s+.*?\s+(\S+)\s+\S+%", sta, re.M)[1]) == 0, "Macro power")
    watts = re.search(r"^Total\s+(.+?)\s+100.0%", sta, re.M)
    power = [float(num)*1000 for num in watts[1].split()]
    seconds, rss, flow_rss = resources(logs)
    limits = {key: finish["finish__timing__drv__" + key]
              for key in ("max_slew", "max_cap", "max_fanout")}
    return dict(limits=limits, net=net, ff=flops, design=design, power=power, sta=sta, seconds=seconds,
                rss=rss, flow_rss=flow_rss, drc=route["detailedroute__route__drc_errors"])


def fabric(n, tile):
    tag = f"n{n}"
    count = n*n
    lut = 8*count
    top = block(tag, 442*n)
    d = top["design"]
    t = tile["design"]
    require(d["instance__count__macros"] == count, tag)
    src = (WORK / tag / "Fabric/eFPGA.v").read_text()
    for name, number in [("LUT4AB", count), ("W_IO", n), ("RAM_IO", n),
                         ("N_term_single", n), ("S_term_single", n),
                         ("N_term_RAM_IO", 1), ("S_term_RAM_IO", 1)]:
        require(len(re.findall(rf"Tile_X\d+Y\d+_{name}\s*\(", src)) == number, name)
    instances = re.findall(r"^ LUT4AB (.*?)\);", top["net"], re.S | re.M)
    require(len(instances) == count and all(len(re.findall(r"\.\w+\(", i)) == 48
            and "1'b" not in i for i in instances), "Missing macro connections")
    io_ff = sum("eFPGA_inst.Tile_" in name for name in top["ff"])
    require(io_ff == 46*n and len(top["ff"]) == 322 + 78*n, "I/O or control FF")
    require("Inst_W_IO_switch_matrix" in top["net"] and "Inst_RAM_IO_switch_matrix" in top["net"],
            "Missing edge matrix")
    core = d["core__area"]
    area = d["instance__area__stdcell"] + count*t["instance__area__stdcell"]
    cells = d["instance__count__stdcell"] + count*t["instance__count__stdcell"]
    row = dict(LUT4=lut, LUT_inputs=4, tiles=count, IO_tiles=2*n, term_tiles=2*(n+1),
               LUT_FF=lut, IO_FF=io_ff, control_FF=len(top["ff"])-io_ff,
               FF_total=lut+len(top["ff"]), config_bits=616*count+442*n,
               stdcells=cells, stdcell_um2=area, core_mm2=core/1e6, die_mm2=d["die__area"]/1e6,
               cell_util_pct=100*area/core, top_util_pct=100*d["instance__utilization"],
               core_um2_per_LUT=core/lut, LUT_per_mm2=lut*1e6/core,
               routing_DRC=top["drc"]+count*tile["drc"], top_PnR_s=top["seconds"],
               tile_PnR_s=tile["seconds"], PnR_s=top["seconds"]+tile["seconds"],
               peak_PnR_RSS_MiB=max(tile["rss"], top["rss"]),
               peak_ORFS_RSS_MiB=max(tile["flow_rss"], top["flow_rss"]))
    for key, value in top["limits"].items():
        row[key + "_violations"] = value + count * tile["limits"][key]
    for period, setup, hold in re.findall(r"^SLACK (\d+) (\S+) (\S+)", top["sta"], re.M):
        mhz = 1000000 // int(period)
        row[f"top_setup_WS_ps_{mhz}MHz"] = float(setup)
        row[f"top_hold_WS_ps_{mhz}MHz"] = float(hold)
    require("top_setup_WS_ps_500MHz" in row
            and "top_setup_WS_ps_1000MHz" in row, "Missing timing")
    limits = [line.split()[1:] for line in top["sta"].splitlines() if line.startswith("LIMIT ")]
    require(len(limits) == 2 and float(limits[0][1]) >= 0 > float(limits[1][1])
            and round(float(limits[0][0]) - float(limits[1][0]), 3) == 0.1,
            "Setup boundary not bracketed")
    period = float(limits[0][0])
    passed = limits[0][3:] == ["0", "0"] and float(limits[0][2]) >= 0
    row.update(top_setup_limit_MHz=1e6/(1000-row["top_setup_WS_ps_1000MHz"]),
               top_min_setup_period_ps=period,
               top_verified_MHz=1e6/period if passed else None,
               top_hold_violations_at_limit=int(limits[0][4]))
    row.update(top_mW_500MHz=top["power"][-1], tile_mW_500MHz=tile["power"][-1])
    for i, part in enumerate(["internal", "switching", "leakage", "total"]):
        row[f"{part}_mW_500MHz"] = top["power"][i]+count*tile["power"][i]
    print(f"{tag}: {lut} LUTs, {cells} cells, {core} um^2, DRC {row['routing_DRC']}")
    return row


def write_csv(name, rows):
    with (OUT / name).open("w", newline="") as f:
        writer = csv.DictWriter(f, fieldnames=rows[0], lineterminator="\n")
        writer.writeheader()
        for row in rows:
            writer.writerow({k: round(v, 9) if isinstance(v, float) else v for k,v in row.items()})


def main():
    tile = block("tile", 616)
    require(len(tile["ff"]) == 8 and all("LUT_flop" in name for name in tile["ff"])
            and "Inst_LUT4AB_switch_matrix" in tile["net"], "LUT tile")
    if len(sys.argv) > 1:
        fabric(int(sys.argv[1]), tile)
        return
    rows = [fabric(n, tile) for n in (4, 8, 16)]
    with (ASIC / "results/summary.csv").open() as f:
        areas = [dict(target=p["target"], core_mm2=float(p["core_mm2"]),
                      **{f'LUT_at_{r["LUT4"]}_density': float(p["core_mm2"])*r["LUT_per_mm2"]
                         for r in rows}) for p in csv.DictReader(f)]
    pair = [a for a in areas if a["target"] in ("cpu", "ple8")]
    require(len(pair) == 2, "CPU and PLE8 comparison")
    areas.append(dict(target="cpu_plus_ple8_sum",
                      **{key: sum(a[key] for a in pair) for key in pair[0] if key != "target"}))
    OUT.mkdir(parents=True, exist_ok=True)
    for n, row in zip((4, 8, 16), rows):
        name = f'fpga{row["LUT4"]}'
        gds = WORK / f"results/asap7/n{n}/base/6_final.gds"
        image = WORK / f"n{n}.png"
        require(image.stat().st_mtime >= gds.stat().st_mtime, "Re-render GDS")
        with gds.open("rb") as src, gzip.GzipFile(str(OUT / f"{name}.gds.gz"), "wb",
                                                compresslevel=6, mtime=0) as dst:
            shutil.copyfileobj(src, dst)
        shutil.copyfile(image, OUT / f"{name}.png")
        shutil.copyfile(WORK / f"n{n}.sta", OUT / f"{name}.sta")
    shutil.copyfile(WORK / "tile.sta", OUT / "tile.sta")
    write_csv("summary.csv", rows)
    write_csv("equivalent.csv", areas)


if __name__ == "__main__":
    main()
