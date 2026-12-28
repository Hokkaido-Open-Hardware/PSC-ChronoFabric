"""Validate final ORFS metrics, then publish the five layouts and STA tables."""
import csv
import gzip
import json
import math
import re
import shutil
from pathlib import Path

import klayout.db as db

ROOT = Path(__file__).resolve().parent
WORK = ROOT.parent / "tmp/asic"
OUT = ROOT / "results"
GRID = {2000: 500, 1000: 1000, 666.667: 1500, 500: 2000, 400: 2500, 333.333: 3000}


def require(condition, message):
    if not condition:
        raise ValueError(message)


def sweep(target, metrics):
    report = (WORK / f"{target}.sta").read_text()
    require("time 1ps" in report and "capacitance 1fF" in report, "Unexpected STA units")
    rows = []
    for point in report.split("\nPOINT ")[1:]:
        header, body = point.split("\n", 1)
        kind, period, ws, wh, ts, th, ns, nh = header.split()
        period = float(period)
        watts = re.search(r"^Total\s+(.+?)\s+100\.0%", body, re.M)
        internal, switching, leakage, total = (float(x) * 1000 for x in watts[1].split())
        require(math.isclose(total, internal + switching + leakage, rel_tol=1e-5), "Power sum")
        setup, hold = float(ws), float(wh)
        rows.append(dict(
            target=target, test=kind, target_MHz=GRID[period] if kind == "grid" else "",
            period_ps=period, frequency_MHz=1e6 / period,
            timing_pass=int(setup >= 0 and hold >= 0 and not (int(ns) or int(nh))),
            setup_WNS_ps=min(0., setup), setup_WS_ps=setup, setup_TNS_ps=float(ts),
            setup_violations=int(ns), hold_WNS_ps=min(0., hold), hold_WS_ps=hold,
            hold_TNS_ps=float(th), hold_violations=int(nh),
            internal_mW=internal, switching_mW=switching, leakage_mW=leakage, total_mW=total))
    require(len(rows) == 8 and {r["period_ps"] for r in rows[:6]} == GRID.keys(), "STA grid")
    for check in ("setup", "hold"):
        require(abs(rows[0][check + "_WS_ps"] - metrics[f"finish__timing__{check}__ws"]) < 0.01,
                f"{target} 1 GHz {check} does not match ORFS")
    require(rows[-2]["setup_WS_ps"] >= 0 > rows[-1]["setup_WS_ps"], "Check frequency boundary")
    return rows


def collect(target, lanes, previous):
    logs = WORK / "logs/asap7" / target / "base"
    layout = WORK / "results/asap7" / target / "base"
    reports = WORK / "reports/asap7" / target / "base"
    finish = json.loads((logs / "6_report.json").read_text())
    route = json.loads((logs / "5_2_route.json").read_text())
    require(finish["finish__flow__errors__count"] == 0, "ORFS error")
    drc = route["detailedroute__route__drc_errors"]
    design = {k.removeprefix("finish__design__"): v for k, v in finish.items()
              if k.startswith("finish__design__")}
    require(design["instance__area__macros"] == 0, "Unexpected macro")
    netlist = (layout / "6_final.v").read_text()
    flops = len(re.findall(r"^\s*DFF\w+_ASAP7_75t_R\s", netlist, re.M))
    require(flops == design["instance__count__class:sequential_cell"], "Unexpected sequential cells")
    require({int(x) for x in re.findall(r"engine\.pe\[(\d+)\]\.alu\.", netlist)}
            == set(range(lanes)), "PE count mismatch")
    rows = sweep(target, finish)
    core = design["core__area"]
    area = design["instance__area__stdcell"]
    base = rows[0]
    passed = [r for r in rows if r["timing_pass"]]
    summary = dict(
        target=target, PE=lanes, setup_limit_MHz=1e6 / (1000 - base["setup_WS_ps"]),
        max_verified_MHz=max((r["frequency_MHz"] for r in passed), default=None),
        max_grid_MHz=max((r["target_MHz"] for r in passed if r["test"] == "grid"), default=None),
        stdcells=design["instance__count__stdcell"], FF=flops, stdcell_um2=area,
        SRAM_macro_um2=design["instance__area__macros"], core_um2=core, core_mm2=core / 1e6,
        die_mm2=design["die__area"] / 1e6, utilization_pct=100 * design["instance__utilization"],
        routing_DRC=drc, core_um2_per_PE=core / lanes if lanes else None,
        delta_core_um2=core - previous["core_um2"] if previous else None,
        delta_um2_per_added_PE=(core - previous["core_um2"]) / (lanes - previous["PE"]) if previous else None,
        PE_per_mm2=lanes * 1e6 / core if lanes else None,
        code_KiB=8 * lanes if lanes else None, shared_KiB=11 if lanes else None,
        external_FakeRAM_est_um2=(8 * lanes + 11) * 8.36 * 42 if lanes else None)
    summary.update({k + "_1GHz": v for k, v in base.items()
                    if k not in ("target", "test", "target_MHz", "period_ps", "frequency_MHz")})

    gds = layout / "6_final.gds"
    chip = db.Layout()
    chip.read(str(gds))
    top = chip.top_cell()
    require(top.name == ("ple_group" if lanes else "PSC_RV32_core"), "Unexpected GDS top")
    require(not top.is_empty() and chip.cells() > 1, "Empty GDS")
    require(math.isclose(top.dbbox().area(), design["die__area"], rel_tol=1e-5), "Die area mismatch")
    print(target, top.name, chip.cells(), top.dbbox(), "DRC", drc)
    with gds.open("rb") as src, gzip.GzipFile(str(OUT / f"{target}.gds.gz"), "wb", mtime=0) as dst:
        shutil.copyfileobj(src, dst)
    shutil.copyfile(reports / "final_all.webp", OUT / f"{target}.webp")
    shutil.copyfile(WORK / f"{target}.sta", OUT / f"{target}.sta")
    return summary, sorted(rows, key=lambda r: r["frequency_MHz"])


def write_csv(name, rows):
    with (OUT / name).open("w", newline="") as stream:
        writer = csv.DictWriter(stream, fieldnames=rows[0].keys(), lineterminator="\n")
        writer.writeheader()
        for row in rows:
            writer.writerow({k: round(v, 9) if isinstance(v, float) else v for k, v in row.items()})


if __name__ == "__main__":
    summaries, points = [], []
    for count in (0, 1, 2, 4, 8):
        target = f"ple{count}" if count else "cpu"
        summary, sweep_rows = collect(target, count, summaries[-1] if count > 1 else None)
        summaries.append(summary)
        points.extend(sweep_rows)
    write_csv("summary.csv", summaries)
    write_csv("sweep.csv", points)
