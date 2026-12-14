"""Run the whole PC/PS2 comparison pipeline (docs/development/pc-comparison.md).

    1. ghidra_export.py records   PC facts per function   -> build/pc-compare/pc-raw/records.jsonl
                                  (after seeding functions at the 716 script-interface entries and
                                  the PC addresses of overrides.tsv)
    2. ghidra_export.py decomp    Ghidra C per function   -> build/pc-compare/pc-raw/decomp.jsonl
    3. ps2_records.py             PS2 facts per function  -> build/pc-compare/ps2-records.jsonl, ps2-vtables.jsonl
    4. ps2_lines.py               PS2 line ranges         -> build/pc-compare/ps2-lines.json
    5. build_mapping.py           the mapping             -> mapping.tsv, unmatched_*.tsv, stats.txt, ...
    6. split_decomp.py            greppable PC C          -> build/pc-compare/pc-decomp/
    7. compare_pairs.py           what differs per pair   -> build/pc-compare/diffs.tsv, diffs-summary.txt
    8. score_verdicts.py          diffs.tsv against the hand-reviewed verdicts (precision, recall)

The Ghidra steps (1, 2) are skipped when their output exists; pass --ghidra to redo them
(a few minutes in parallel). Steps 3 to 8 take about two minutes.

usage: python -I tools/pccompare/run_all.py [--ghidra]
Needs: build/pc-recon/ghidra-proj (the analysed unpacked HitmanBloodMoney.exe),
build/pc-recon/unpacked/{HitmanBloodMoney.unpacked.exe,vtables.tsv}, extracted/HITMAN3.ELF,
Python with pyelftools and capstone (build/pc-recon/py/tools/python.exe has both), JDK 25 for
Ghidra 12.2.
"""
import pathlib
import subprocess
import sys

HERE = pathlib.Path(__file__).resolve().parent
OUT = HERE.parents[1] / "build" / "pc-compare"


def run(*args):
    print("==>", " ".join(str(a) for a in args), flush=True)
    r = subprocess.call([sys.executable, "-I"] + [str(a) for a in args])
    if r:
        sys.exit(r)


def main():
    force = "--ghidra" in sys.argv
    if force or not (OUT / "pc-raw" / "records.jsonl").exists():
        run(HERE / "ghidra_export.py", "records")
    if force or not (OUT / "pc-raw" / "decomp.jsonl").exists():
        if force and (OUT / "pc-raw" / "decomp.jsonl").exists():
            (OUT / "pc-raw" / "decomp.jsonl").unlink()  # the exporter resumes an existing file
        run(HERE / "ghidra_export.py", "decomp")
    run(HERE / "ps2_records.py")
    run(HERE / "ps2_lines.py")
    run(HERE / "build_mapping.py")
    run(HERE / "split_decomp.py")
    run(HERE / "compare_pairs.py")
    print(open(OUT / "stats.txt", encoding="utf-8").read())
    print(open(OUT / "diffs-summary.txt", encoding="utf-8").read())
    if (OUT / "review").exists():
        run(HERE / "score_verdicts.py")


if __name__ == "__main__":
    main()
