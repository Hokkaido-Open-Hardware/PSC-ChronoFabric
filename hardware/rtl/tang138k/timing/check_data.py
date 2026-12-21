"""Check Tang 138K data timing in a Gowin V1.9.12.03 post-route report."""
import argparse
import re
from pathlib import Path


def rows(html):
    for row in re.findall(r"<tr[^>]*>(.*?)</tr>", html, re.S):
        yield re.findall(r"<td[^>]*>([^<]*)</td>", row)


def check_temp(netlist):
    temp = re.search(r"^module PSC_AE350_PLE_temp\b(.*?)^endmodule", netlist, re.M | re.S)
    if not temp:
        raise ValueError("Missing PSC_AE350_PLE_temp in synthesized netlist")
    cells = re.findall(r"^\s*(SDPB|RAM16SDP4)\s+", temp[1], re.M)
    if cells != ["SDPB"] * 8:
        raise ValueError(f"Expected eight synchronous TEMP banks, found {cells}")
    print("TEMP mapped to eight SDPB blocks.")


def check_margin(body):
    setup = body.split('name="Setup_Analysis"', 1)[1].split('name="Hold_Analysis"', 1)[0]
    for path in setup.split("<h3>Path")[1:]:
        info = dict(r for r in rows(path.split("</table>", 1)[0]) if len(r) == 2)
        if info.get("Launch Clk") == info.get("Latch Clk") == "clk_x1:[R]":
            if any(r[1:3] == ["-0.200", "tUnc"] for r in rows(path)):
                return
            raise ValueError("Missing 0.200 ns setup uncertainty on clk_x1")
    raise ValueError("No clk_x1 setup path available to verify uncertainty")


def check(html):
    header, body = html.split('name="All_Path_Slack_Table"', 1)
    summary = {r[0]: r[1] for r in rows(header) if len(r) == 2}
    clock = next(r for r in rows(header) if len(r) == 6 and r[1] == "clk_x1" and "(MHz)" in r[3])
    if clock[2] != "80.000(MHz)" or float(clock[3].split("(")[0]) < 80:
        raise ValueError(f"clk_x1 requires 80 MHz, got {clock[2:4]}")
    check_margin(body)
    recovery = set()
    for kind in ("Setup", "Hold", "Recovery", "Removal"):
        table = body.split(f'name="{kind}_Slack_Table"', 1)[1]
        paths = [r for r in rows(table.split("</table>", 1)[0]) if len(r) == 9]
        if not paths:
            raise ValueError(f"Missing {kind} paths")
        for path in paths:
            if float(path[1]) >= 0:
                continue
            end = path[3]
            if kind == "Recovery" and re.fullmatch(
                r"u_soc/reset_pipe_\d+_s\d+/CLEAR|"
                r"u_dvi_tx_top/gen_enc\[[0-2]\]\.dvi_tx_tmds_phy_inst/tmds_serdes_inst0/RESET", end
            ):
                recovery.add(end)
            else:
                raise ValueError(f"{kind} {path[1]} ns {path[2]} -> {end}")
    if (int(summary["Numbers of Setup Violated Endpoints"]) != len(recovery)
            or int(summary["Numbers of Hold Violated Endpoints"]) != 0):
        raise ValueError("Violation totals include unaccounted endpoints")
    print(f"Data paths pass. Deferred reset recovery endpoints: {len(recovery)}")
    pulse = body.split('name="MIN_PULSE_WIDTH_TABLE"', 1)[1].split("</table>", 1)[0]
    widths = [r for r in rows(pulse) if len(r) == 7 and float(r[1]) < 0]
    if widths:
        print(f"WARNING: minimum pulse width slack {min(float(r[1]) for r in widths)} ns")
        for path in widths:
            if not (path[5].startswith("Gowin_HDMI_PLL_inst/") and re.fullmatch(
                    r"u_dvi_tx_top/gen_vram\.scanout/lines_lines_0_[0-7]_s", path[6])):
                raise ValueError(f"Unexpected minimum pulse width violation at {path[6]}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("report", type=Path)
    parser.add_argument("--netlist", type=Path)
    args = parser.parse_args()
    if args.netlist:
        check_temp(args.netlist.read_text())
    check(args.report.read_text())
