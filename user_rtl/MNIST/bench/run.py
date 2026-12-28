"""Replay the Tang Mega 138K MNIST experiment. All generated files stay in work."""
import argparse
import csv
import struct
import hashlib
import os
from pathlib import Path
import shlex
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
SIM = ROOT / "hardware/sim"
SRC = ROOT / "user_rtl/MNIST"
sys.path.insert(0, str(ROOT / "SV2Rust"))
from benchmark import build_image


def run(args, cwd, **kwargs):
    return subprocess.run(args, cwd=cwd, check=True, **kwargs)


def build(work):
    # Use the existing AE350 chip testbench and board source list. Substitute
    # a CPU_V1 instruction driver for the trace reader only in this build.
    tb = (SIM/"testbench/ae350_bus_tb.sv").read_text()
    old = '`include "testbench/ae350_sv_bench.svh"'
    assert tb.count(old) == 1
    tb = tb.replace(old, (HERE/"driver.svh").read_text())
    (work/"tb.sv").write_text(tb.replace("repeat (400000000)", "repeat (2000000000)"))
    recipe = subprocess.check_output([
        "make", "-n", "-f", "makefiles/Makefile.tang138k.cpu",
        "build_AE350_SV", "PSC_PLE_60_DDR_400=1"], cwd=SIM, text=True)
    cmd = shlex.split(recipe[recipe.index("verilator --binary"):].split(";")[0].replace("\\\n", " "))
    cmd[cmd.index("$build_dir")] = str(work/"chip")
    cmd[cmd.index("testbench/ae350_bus_tb.sv")] = str(work/"tb.sv")
    cpu = SIM.parent/"rtl/soc/cpu_v1/src"
    pkg = cpu/"PSC_Types.sv"
    with (work/"build.log").open("w") as f:
        run([*cmd, "-DPSC_DISABLE_HDMI", pkg, *sorted(set(cpu.glob("*.sv"))-{pkg})],
            SIM, stdout=f, stderr=subprocess.STDOUT)


def data(work, dataset):
    import numpy as np
    assert hashlib.sha256(dataset.read_bytes()).hexdigest() == (
        "731c5ac602752760c8e48fbffcf8c3b850d9dc2a2aedcf2cc48468fc17b673d1")
    with np.load(dataset, allow_pickle=False) as mnist:
        mnist["x_test"].tofile(work/"images.bin")
        mnist["y_test"].tofile(work/"labels.bin")
    model = b"".join(int(w, 16).to_bytes(4, "little") for w in (SRC/"model.hex").read_text().split())
    assert len(model) == 110128
    assert hashlib.sha256(model).hexdigest() == (
        "6080a9c5b7522654f0aa9b0ea6ad3444b06b19395e4642bebabf3f32c8b87482")
    (work/"model.bin").write_bytes(model)
    run(["rustc", "--edition=2021", "-O", HERE/"reference.rs"], work)
    run(["./reference"], work)
    for name, raw in [("model", model), ("image", (work/"images.bin").read_bytes()[:784])]:
        # The DDR3 application model stores 256-bit little-endian lines.
        (work/(name+".hex")).write_text("".join(
            raw[j:j+32].ljust(32, b"\x00")[::-1].hex()+"\n" for j in range(0, len(raw), 32)))


def prepare(work, name, lanes, *, nano=False):
    from sv2rust import elaborate
    from ple.compiler.backend import PleModel, OP
    d = work/name
    d.mkdir(exist_ok=True)
    rust = "#![no_std]\n"
    if lanes:
        src = d/"tile.sv"
        src.write_text((SRC/"mnist.sv").read_text() + (SRC/"mnist_tile.sv").read_text())
        m = PleModel(elaborate(src, "mnist_tile", {}, d, flatten=True),
                     code_depth=1024, lanes=8, active_lanes=lanes, eval_only=True)
        assert not m.fallback and m.lanes == 8 and m.active_lanes == lanes
        assert m.ram_words == m.words == m.eval_pc == 0
        assert m.input_order == "x0 x1 w0 w1 w2 w3 w4 w5".split()
        assert list(m.outputs) == "s0 s1 s2 s3 pad0 pad1 pad2 pad3".split()
        ops = [v >> 58 for v in m.code]
        assert ops.count(OP["mul16"]) == 24 and ops.count(OP["st"]) == 0
        (d/"code.hex").write_text("".join(f"{v:016x}\n" for v in m.code))
        rust = m.rust()
    (d/"circuit.rs").write_text(rust)
    flags = [] if name.startswith("direct") else ["--cfg", "stream" if lanes else "native"]
    if nano:
        flags += ["--cfg", "nano"]
    if name.endswith("_dense"):
        flags += ["--cfg", "include_zeros"]
    build_image(d, HERE/"fw.rs", linker=HERE/"bare.ld", firmware_flags=flags)
    for file in ("image.hex", "model.hex"):
        shutil.copy(work/file, d)


def simulate(work, name):
    d = work/name
    with (d/"measure.log").open("w") as out:
        run([work/"chip/Vae350_bus_tb"], d, stdout=out, stderr=subprocess.STDOUT)
    print("Completed", name, flush=True)


FIELDS = ("cpu ple busy stalls fetch alu hits misses fills victims reads writes "
          "host_wait ddr_wait mmio loads temp_conflict refill l2_cycles ticks "
          "line_defers launches grouped single").split()


def summarize(work, configs):
    expected = list(struct.unpack("<10i", (work/"rust.bin").read_bytes()[:40]))
    expected.append(expected.index(max(expected)))
    records = []
    for name, lanes in configs.items():
        d = work/name
        markers, scores = {}, []
        for line in (d/"measure.log").read_text().splitlines():
            if line.startswith("STAT "):
                tag, *values = map(int, line.split()[1:])
                markers[tag] = dict(zip(FIELDS, values, strict=True))
            elif line.startswith("OUT "):
                scores.append(struct.unpack(">i", bytes.fromhex(line.split()[1]))[0])
        assert scores == expected, (name, scores, expected)
        assert markers[2]["loads"] - markers[1]["loads"] == 196
        code = [] if not lanes else [int(w, 16) >> 58 for w in (d/"code.hex").read_text().split()]
        arithmetic = sum(op < 34 or op == 41 for op in code)
        for phase, a, b in (("input", 1, 2), ("inference", 2, 4), ("total", 1, 4)):
            r = {k: markers[b][k]-markers[a][k] for k in FIELDS}
            tiles = r["single"] + r["grouped"]
            assert r["ticks"] == 0 and r["alu"] == tiles * arithmetic
            if phase == "total":
                if not lanes or name.endswith("_dense"):
                    assert r["loads"] == 196 + 27532
                if lanes:
                    assert r["loads"] == 196 + 204 + (27328 if name.endswith("_dense") else 4162)
                    assert tiles == (4577 if name.endswith("_dense") else 716)
                    if name.startswith("direct"):
                        assert r["launches"] == tiles and r["mmio"] == 19*tiles
                    else:
                        assert r["launches"] == (4 if name.endswith("_dense") else 3)
                        assert r["mmio"] == 13*tiles + 5*r["launches"]
            records.append(dict(config=name, phase=phase, active_pe=lanes,
                                fw_bytes=(d/"fw.bin").stat().st_size, code_rows=len(code)//8,
                                state_words=0, state_stores=0, tiles=tiles,
                                ms=r["cpu"]/800000, images_s=800e6/r["cpu"] if phase=="total" else "",
                                busy_slot_pct=100*r["alu"]/(lanes*r["busy"]) if r["busy"] else "",
                                cpu_ddr_ms=r["ddr_wait"]/800000, l2_refill_ms=r["refill"]/60000,
                                **r))
    totals = {r["config"]: r["cpu"] for r in records if r["phase"] == "total"}
    for r in records:
        if r["phase"] == "total":
            r["vs_native"] = totals["native"]/r["cpu"]
            r["vs_one"] = totals["stream1"]/r["cpu"] if "stream1" in totals else ""
            print(r["config"], r["cpu"], r["ms"], "ms", r["images_s"], "images/s",
                  r["vs_native"], "x native")
    with (work/"measurements.csv").open("w", newline="") as out:
        writer = csv.DictWriter(out, fieldnames=[*records[0], "vs_native", "vs_one"])
        writer.writeheader()
        writer.writerows(records)


def accuracy(work, jobs, configs):
    run(["verilator", "--cc", "--exe", "--build", "-j", str(jobs), "--top-module",
         "mnist", SRC/"mnist.sv", HERE/"all.cpp", "-CFLAGS", "-fopenmp -O3",
         "-LDFLAGS", "-fopenmp"], work)
    with (work/"accuracy.log").open("w") as log:
        run(["./obj_dir/Vmnist"], work, stdout=log, env=dict(os.environ, OMP_NUM_THREADS=str(jobs)))
    run(["rustc", "--edition=2021", "-O", "--cfg", "stream", HERE/"verify.rs"], work)

    def verify(name):
        with (work/name/"verify.log").open("w") as log:
            run(["./verify", name], work, stdout=log)

    with ThreadPoolExecutor(jobs) as pool:
        list(pool.map(verify, [key for key in configs if key[-1].isdigit()]))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("dataset", type=Path)
    parser.add_argument("work", type=Path)
    parser.add_argument("--jobs", type=int, default=4)
    parser.add_argument("--full", action="store_true",
                        help="Include individual launches, dense controls, and 1/2/4 PE")
    args = parser.parse_args()
    work = args.work.resolve()
    if work == SRC or (work/"model.hex").exists():
        parser.error("use a fresh build directory to avoid overwriting model.hex")
    work.mkdir(parents=True, exist_ok=True)
    os.environ.update(CCACHE_DIR=str(work/"ccache"), TMPDIR=str(work))
    configs = {"native": 0, "stream8": 8}
    if args.full:
        configs.update(direct_dense=8, stream_dense=8, direct=8, stream1=1, stream2=2, stream4=4)
    data(work, args.dataset)
    for name, lanes in configs.items():
        prepare(work, name, lanes)
    accuracy(work, args.jobs, configs)
    build(work)
    with ThreadPoolExecutor(args.jobs) as pool:
        list(pool.map(lambda name: simulate(work, name), configs))
    summarize(work, configs)


if __name__ == "__main__":
    main()
