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


def check_split_netlist(netlist):
    """Check the actual PLL divisors and the two toggle chains per bridge."""
    def module(name):
        match = re.search(r"^module " + name + r"\b(.*?)^endmodule", netlist, re.M | re.S)
        if not match:
            raise ValueError(f"Missing {name}")
        return match[1]

    for name, divisors in [("Gowin_PLL_AE350_MOD", (1, 1, 16, 10, 1, 16)),
                           ("Gowin_PLL_MOD", (1, 1, 15, 12, 20, 3))]:
        cfg = dict(re.findall(r"defparam PLL_inst\.(\w+)_SEL=(\d+);", module(name)))
        keys = ("IDIV", "FBDIV", "MDIV", "ODIV0", "ODIV1", "ODIV2")
        if tuple(int(cfg[k]) for k in keys) != divisors:
            raise ValueError(f"Unexpected {name} divisors")
    for port, src, dst in [("mmio", "clk_x1", "ple_clock"), ("line", "ple_clock", "clk_x1")]:
        inst = re.search(r"(PSC_AE350_PLE_cdc\w*)\s+\\split\." + port + r"_cdc\s", netlist)
        if not inst:
            raise ValueError(f"Missing {port} CDC")
        block = module(inst[1])
        for sync, toggle, clock in [("req_sync", "request", dst), ("ack_sync", "reply", src)]:
            for i, data in enumerate((toggle, sync + "[0]")):
                ff = re.search(r"DFF\w* " + sync + f"_{i}_s0 " + r"\((.*?)\);", block, re.S)
                if not ff or any(x not in ff[1] for x in
                                 (f".Q({sync}[{i}])", f".D({data})", f".CLK({clock})")):
                    raise ValueError(f"Check {port} {sync} stage {i} and its timing constraints")
    print("AE350 and DDR/PLE PLL divisors and four two-stage CDC chains verified.")


def check_margin(body, clock="clk_x1"):
    setup = body.split('name="Setup_Analysis"', 1)[1].split('name="Hold_Analysis"', 1)[0]
    for path in setup.split("<h3>Path")[1:]:
        info = dict(r for r in rows(path.split("</table>", 1)[0]) if len(r) == 2)
        if info.get("Launch Clk") == info.get("Latch Clk") == clock + ":[R]":
            if any(r[1:3] == ["-0.200", "tUnc"] for r in rows(path)):
                return
            raise ValueError(f"Missing 0.200 ns setup uncertainty on {clock}")
    raise ValueError(f"No {clock} setup path available to verify uncertainty")


def check(html, split=False):
    header, body = html.split('name="All_Path_Slack_Table"', 1)
    summary = {r[0]: r[1] for r in rows(header) if len(r) == 2}
    clocks = {"ple60": 60, "clk_x1": 100, "mem400": 400} if split else {"clk_x1": 80}
    for name, target in clocks.items():
        row = next((r for r in rows(header) if len(r) == 6 and r[1] == name and "(MHz)" in r[3]), None)
        if not row:
            raise ValueError(f"Missing clock {name}")
        # The 16.666 ns PLE constraint rounds to 60.002 MHz.
        constraint, fmax = (float(value.split("(")[0]) for value in row[2:4])
        if not (target <= constraint < target + 0.01 and fmax >= constraint):
            raise ValueError(f"{name} requires {target} MHz, got {row[2:4]}")
        if name != "mem400":
            check_margin(body, name)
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
            if not split and kind == "Recovery" and re.fullmatch(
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
            if split or not (path[5].startswith("Gowin_HDMI_PLL_inst/") and re.fullmatch(
                    r"u_dvi_tx_top/gen_vram\.scanout/lines_lines_0_[0-7]_s", path[6])):
                raise ValueError(f"Unexpected minimum pulse width violation at {path[6]}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("report", type=Path)
    parser.add_argument("--netlist", type=Path)
    parser.add_argument("--split", action="store_true", help="require both 60 MHz PLE and 100 MHz DDR user timing")
    args = parser.parse_args()
    if args.netlist:
        netlist = args.netlist.read_text()
        check_temp(netlist)
        if args.split:
            check_split_netlist(netlist)
    check(args.report.read_text(), args.split)
