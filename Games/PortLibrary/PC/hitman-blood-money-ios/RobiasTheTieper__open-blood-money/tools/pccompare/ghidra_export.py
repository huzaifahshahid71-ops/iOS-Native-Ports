"""Step 1 of the PC/PS2 comparison: export Ghidra's view of every PC function.

Runs Ghidra headless (read-only) with tools/pccompare/ghidra/ExportPcFunctions.java against a
copy of the recon project build/pc-recon/ghidra-proj (the unpacked HitmanBloodMoney.exe,
already analysed), and writes into build/pc-compare/pc-raw/:

    records.jsonl   per-function facts (see ExportPcFunctions.java for the fields)
    decomp.jsonl    per-function Ghidra C, resumable

Before the export the script seeds functions at code that only a data table reaches: the 716
script-interface entries of the PC table at 0x7f1d20 and the PC addresses of tools/pccompare/
overrides.tsv. The seed list is written to build/pc-compare/pc-raw/seeds.txt.

Then tools/pccompare/split_decomp.py turns decomp.jsonl into the greppable
build/pc-compare/pc-decomp/ tree.

usage: python -I tools/pccompare/ghidra_export.py [records|decomp|all]

Environment: GHIDRA (default build/pc-recon/ghidra_12.2_PUBLIC) and JAVA_HOME
(optional; uses the system Java if unset).
"""
import os
import pathlib
import shutil
import subprocess
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from common import load_overrides, load_pc_si_table  # noqa: E402

REPO = pathlib.Path(__file__).resolve().parents[2]
OUT = REPO / "build" / "pc-compare"
SRC_PROJ = REPO / "build" / "pc-recon" / "ghidra-proj"
PROJ = OUT / "ghidra-proj"
GHIDRA = pathlib.Path(os.environ.get("GHIDRA", REPO / "build" / "pc-recon" / "ghidra_12.2_PUBLIC"))
JAVA = os.environ.get("JAVA_HOME")


def main():
    what = sys.argv[1] if len(sys.argv) > 1 else "all"
    if not PROJ.exists():
        shutil.copytree(SRC_PROJ, PROJ)
    raw = OUT / "pc-raw"
    raw.mkdir(parents=True, exist_ok=True)
    seeds = raw / "seeds.txt"
    with open(seeds, "w") as fo:
        fo.write("# script-interface table entries (PC 0x7f1d20)\n")
        for a in sorted(set(load_pc_si_table())):
            fo.write(f"{a:08x}\n")
        fo.write("# PC addresses of tools/pccompare/overrides.tsv\n")
        for a in sorted({p for _, p, _, _, _, _ in load_overrides() if p is not None}):
            fo.write(f"{a:08x}\n")
    env = dict(os.environ)
    if JAVA:
        env["JAVA_HOME"] = JAVA
    headless = GHIDRA / "support" / ("analyzeHeadless.bat" if os.name == "nt" else "analyzeHeadless")
    cmd = [str(headless), str(PROJ), "hbm", "-process", "HitmanBloodMoney.unpacked.exe", "-noanalysis",
           "-readOnly", "-scriptPath", str(REPO / "tools" / "pccompare" / "ghidra"),
           "-postScript", "ExportPcFunctions.java", str(raw), what, str(seeds), "-max-cpu", str(os.cpu_count() or 8)]
    log = open(OUT / f"ghidra-export-{what}.log", "w")
    sys.exit(subprocess.call(cmd, env=env, stdout=log, stderr=subprocess.STDOUT))


if __name__ == "__main__":
    main()
