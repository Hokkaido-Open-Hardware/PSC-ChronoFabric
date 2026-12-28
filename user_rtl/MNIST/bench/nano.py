"""Measure MNIST on the Tang Nano 20K CPU_V1/SDRAM chip simulation."""
import argparse
import csv
import hashlib
import os
import re
import shlex
import shutil
import subprocess
from pathlib import Path

from run import HERE, SIM, SRC, prepare, run


def build(work):
    # Use the board build's CPU_V1, cache, AXI, SDRAM and device source list.
    # Only expand the source definitions. The cocotb targets below them
    # require a separate Python environment and aren't used by --binary.
    makefile = (SIM/"makefiles/Makefile.cpu").read_text().split("COCOTB_CFG", 1)[0]
    recipe = ("nano_sources:\n\t@echo $(TOP_COMPILE_ARGS) $(EXTRA_ARGS) "
              "$(filter-out $(PSCONE_SIM_TOP_FILE),$(INPUT_FILE_PSCONE))\n")
    flags = shlex.split(subprocess.check_output([
        "make", "--no-print-directory", "-s", "-f", "-", "CPU_VERSION=v1",
        "ENABLE_PLE=1", "SIM_FAST=1", "nano_sources"],
        input=makefile+"\n"+recipe, cwd=SIM, text=True))
    assert "-DPSC_ENABLE_PLE" in flags
    with (work/"build.log").open("w") as log:
        run(["verilator", "--binary", "--timing", "-j", "6", "--Mdir", work/"obj",
             "--top-module", "nano_tb", "-Wno-fatal", "-Wno-PINMISSING", "-DCOCOTB_SIM",
             *flags, HERE/"nano_tb.sv"], SIM, stdout=log, stderr=subprocess.STDOUT)


def inputs(work):
    # Use test image 0 (digit 7) and independent Rust scores from the SV test.
    source = (SRC/"tb_mnist.sv").read_text().split("7: begin // MNIST test index 0")[1]
    vector = source.split("end", 1)[0]
    image = "".join(re.findall("448'h([0-9a-f]{112})", vector))
    scores = re.search("320'h([0-9a-f]{80})", vector)[1]
    assert len(image) == 1568
    words = re.findall(".{8}", image)[::-1]
    (work/"image.hex").write_text("\n".join(words)+"\n")
    assert hashlib.sha256((SRC/"model.hex").read_bytes()).hexdigest() == (
        "a5c508878be6660b860cb7463dbdfad64721cc1c77d7fde7e36e6c9297017ae3")
    shutil.copy(SRC/"model.hex", work)
    return [int(w, 16) for w in re.findall(".{8}", scores)[::-1]] + [7]


def measure(work, name):
    d = work/name
    lanes = 8 if name == "stream8" else 0
    prepare(work, name, lanes, nano=True)
    assert (d/"fw.bin").stat().st_size <= 4096 * 4
    with (d/"measure.log").open("w") as log:
        run([work/"obj/Vnano_tb", "+WORK="+str(d)], SIM, stdout=log, stderr=subprocess.STDOUT)


FIELDS = ("cycles ple_busy alu ple_stalls mmio mmio_wait launches completion_wait "
          "sdram_read sdram_write refresh axi_read axi_write axi_wait line_wait ple_lines "
          "image_lines model_lines outstanding image_words model_words").split()


def summarize(work, expected):
    results = []
    for name in ("native", "stream8"):
        markers, scores = {}, []
        for line in (work/name/"measure.log").read_text().splitlines():
            if line.startswith("STAT "):
                tag, *values = map(int, line.split()[1:])
                assert tag not in markers
                markers[tag] = dict(zip(FIELDS, values, strict=True))
            if line.startswith("OUT "):
                scores.append(int(line.split()[1], 16))
        assert list(markers) == [1, 2, 4, 3]
        assert scores == expected, (name, scores, expected)
        assert markers[2]["image_words"] == 196 and markers[2]["model_words"] == 0
        assert markers[4]["image_words"] == 196
        assert markers[4]["model_words"] == (27532 if name == "native" else 4366)
        for phase, a, b in (("input", 1, 2), ("inference", 2, 4), ("total", 1, 4)):
            r = {k: markers[b][k]-markers[a][k] for k in FIELDS if k != "outstanding"}
            if phase == "input":
                assert r["image_words"] == 196 and r["image_lines"] == 25
            if phase == "total":
                if name == "native":
                    native = r["cycles"]
                    assert r["ple_busy"] == r["mmio"] == 0
                else:
                    assert r["launches"] == 3 and r["mmio"] == 12
                    assert r["alu"] == 716 * 270
                assert 0 < r["axi_wait"] <= r["line_wait"] <= r["cycles"]
            busy, cycles = r["ple_busy"], r["cycles"]
            results.append(dict(config=name, phase=phase, **r,
                                outstanding_end=markers[b]["outstanding"], ms=cycles/60000,
                                images_s=60e6/cycles if phase == "total" else "",
                                vs_native=native/cycles if phase == "total" else "",
                                busy_pct=100*busy/cycles,
                                slot_pct=100*r["alu"]/(8*busy) if busy else "",
                                elapsed_slot_pct=100*r["alu"]/(8*cycles)))
    with (work/"measurements.csv").open("w", newline="") as out:
        writer = csv.DictWriter(out, fieldnames=results[0].keys())
        writer.writeheader()
        writer.writerows(results)
    print("PASS all 10 scores and digit", expected[-1])
    for r in results:
        print(r["config"], r["phase"], r["cycles"], "clk", r["ms"], "ms")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("work", type=Path)
    work = parser.parse_args().work.resolve()
    if work.exists() and any(work.iterdir()):
        parser.error("use a new or empty working directory")
    work.mkdir(parents=True, exist_ok=True)
    os.environ.update(CCACHE_DIR=str(work/"ccache"), TMPDIR=str(work))
    expected = inputs(work)
    build(work)
    for name in ("native", "stream8"):
        measure(work, name)
    summarize(work, expected)


if __name__ == "__main__":
    main()
