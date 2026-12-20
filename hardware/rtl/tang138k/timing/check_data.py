"""Check Tang 138K data timing in a Gowin V1.9.12.03 post-route report."""
import re
import sys
from pathlib import Path


def rows(html):
    for row in re.findall(r"<tr[^>]*>(.*?)</tr>", html, re.S):
        yield re.findall(r"<td[^>]*>([^<]*)</td>", row)


def check(html):
    header, body = html.split('name="All_Path_Slack_Table"', 1)
    summary = {r[0]: r[1] for r in rows(header) if len(r) == 2}
    clock = next(r for r in rows(header) if len(r) == 6 and r[1] == "clk_x1" and "(MHz)" in r[3])
    if clock[2] != "80.000(MHz)" or float(clock[3].split("(")[0]) < 80:
        raise ValueError(f"clk_x1 requires 80 MHz, got {clock[2:4]}")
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
        if any(not r[5].startswith("Gowin_HDMI_PLL_inst/") for r in widths):
            raise ValueError("New minimum pulse width violation outside HDMI")


if __name__ == "__main__":
    check(Path(sys.argv[1]).read_text())
