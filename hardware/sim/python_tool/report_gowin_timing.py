"""Summarize the clock and whole-design tables in a Gowin timing report."""
import argparse
from pathlib import Path
import re


# Project selection only. Full timing checks live in timing/check_data.py.
PLE_FMAX_MHZ = 60.0


def summarize(html, clock):
    rows = [re.findall(r"<td[^>]*>([^<]*)</td>", row)
            for row in re.findall(r"<tr[^>]*>(.*?)</tr>", html, re.S)]
    summary = {r[0]: r[1] for r in rows if len(r) == 2}
    frequency = [r for r in rows if len(r) == 6 and r[1] == clock and "(MHz)" in r[3]]
    if not frequency:
        raise ValueError(f"Missing Fmax for {clock}")
    row = frequency[0]
    print(f"{summary['Part Number']} rev {summary['Device Version']}, {clock}")
    print(f"Constraint {row[2]}, post-route Fmax {row[3]}, logic levels {row[4]}")
    passed = None
    split = any(len(r) == 6 and r[1] == "ple60" and "(MHz)" in r[3] for r in rows)
    if clock in ("clk_x1", "ple60"):
        ddr = split and clock == "clk_x1"
        target = 100.0 if ddr else PLE_FMAX_MHZ
        label = "DDR user" if ddr else "PLE"
        match = re.fullmatch(r"(\d+(?:\.\d+)?)\(MHz\)", row[3])
        if not match:
            raise ValueError(f"Invalid Fmax for {clock}: {row[3]}")
        margin = float(match[1]) - target
        passed = margin >= 0
        print(f"{label} Fmax criterion only (>= {target:g} MHz): "
              f"{'PASS' if passed else 'FAIL'} ({margin:+.3f} MHz)")
        print("Board timing must be checked separately at the configured clock.")
    for check in ("Setup", "Hold"):
        local = next(r for r in rows if len(r) == 4 and r[:2] == [clock, check])
        total = int(summary[f"Numbers of {check} Violated Endpoints"])
        print(f"{check} violations within {clock} = {local[3]}, whole device = {total}")
        if total:
            print(f"WARNING: {check.lower()} timing violations remain in the design.")
    return passed


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("report", type=Path)
    parser.add_argument("clock")
    parser.add_argument("--check-fmax", action="store_true",
                        help="exit on a failed clock design criterion, independent of board timing")
    args = parser.parse_args()
    if args.check_fmax and args.clock not in ("clk_x1", "ple60"):
        parser.error("--check-fmax requires clk_x1 or ple60")
    passed = summarize(args.report.read_text(), args.clock)
    if args.check_fmax and not passed:
        raise SystemExit(1)
