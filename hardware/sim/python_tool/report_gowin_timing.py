"""Summarize the clock and whole-design tables in a Gowin timing report."""
import argparse
from pathlib import Path
import re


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
    for check in ("Setup", "Hold"):
        local = next(r for r in rows if len(r) == 4 and r[:2] == [clock, check])
        total = int(summary[f"Numbers of {check} Violated Endpoints"])
        print(f"{check} violations within {clock} = {local[3]}, whole device = {total}")
        if total:
            print(f"WARNING: {check.lower()} timing violations remain in the design.")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("report", type=Path)
    parser.add_argument("clock")
    args = parser.parse_args()
    summarize(args.report.read_text(), args.clock)
