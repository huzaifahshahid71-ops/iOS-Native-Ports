"""Source line ranges of every PS2 function, from the $LM line labels in the ELF's .mdebug.

Writes build/pc-compare/ps2-lines.json: {"<addr hex>": {"<normalised source path>": [min, max]}}.
A path other than the unit's own .cpp is a header the function inlined code from (or the header
that defines it). Each range is the cluster of lines (gaps of at most 30) around the function's
lowest-addressed label in that file, so code inlined from far parts of the same file is left out. The comparison uses the unit's own range to place PC `new`/assert
__FILE__/__LINE__ pairs inside PS2 functions.

It also writes build/pc-compare/ps2-linesets.json: {"<addr hex>": {"<path>": [every line]}}, the
full line set of each function per source file, and under "@entry" the file of its
lowest-addressed line label (where the function itself is defined). compare_pairs.py uses it to see which callees GCC
inlined (their own lines appear inside the caller).

usage: python -I tools/pccompare/ps2_lines.py
"""
import bisect
import json
import pathlib
import sys

REPO = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(REPO / "tools"))
import debug_context as dc  # noqa: E402
from matching.scope import normalize_origin  # noqa: E402


def main():
    elf = dc.ELF(dc.REFERENCE)
    tables = dc.mdebug_tables(elf)
    tree = json.load(open(REPO / "tools/config/source-tree.json"))
    funcs = sorted((r["address"], r["size"]) for r in tree["ranges"] if r["kind"] == "function")
    starts = [a for a, _ in funcs]
    labels = {}
    for index in range(tables["file_count"]):
        unit = dc.file_descriptor(elf, tables, index)
        cur = unit["name"]
        for s in dc.read_symbols(elf, tables, unit):
            if s["stab"] == dc.N_SOL:
                cur = s["name"]
            elif s["stab"] == dc.N_SO and s["name"]:
                cur = s["name"]
            elif dc.is_line_label(s):
                i = bisect.bisect_right(starts, s["value"]) - 1
                if i < 0 or s["value"] >= funcs[i][0] + funcs[i][1]:
                    continue
                labels.setdefault(funcs[i][0], []).append((s["value"], normalize_origin(cur), s["index"]))
    out = {}
    full = {}
    for addr, labs in labels.items():
        rec = {}
        full[f"{addr:08x}"] = {p: sorted({line for _, pp, line in labs if pp == p})
                               for p in {pp for _, pp, _ in labs}}
        full[f"{addr:08x}"]["@entry"] = min(labs)[1]
        bypath = {}
        for a, path, line in labs:
            bypath.setdefault(path, []).append((a, line))
        for path, al in bypath.items():
            lines = sorted({line for _, line in al})
            # the function's own lines: the cluster (gaps <= 30 lines) around the line of its
            # lowest-addressed label; far-away lines come from functions of the same file that
            # GCC inlined into it
            entry = min(al)[1]
            lo = hi = entry
            k = lines.index(entry)
            j = k
            while j > 0 and lines[j] - lines[j - 1] <= 30:
                j -= 1
            lo = lines[j]
            j = k
            while j + 1 < len(lines) and lines[j + 1] - lines[j] <= 30:
                j += 1
            hi = lines[j]
            rec[path] = [lo, hi]
        out[f"{addr:08x}"] = rec
    dest = REPO / "build" / "pc-compare" / "ps2-lines.json"
    dest.parent.mkdir(parents=True, exist_ok=True)
    json.dump(out, open(dest, "w"))
    json.dump(full, open(dest.with_name("ps2-linesets.json"), "w"))
    print(f"line ranges for {len(out)} functions -> {dest}")


if __name__ == "__main__":
    main()
