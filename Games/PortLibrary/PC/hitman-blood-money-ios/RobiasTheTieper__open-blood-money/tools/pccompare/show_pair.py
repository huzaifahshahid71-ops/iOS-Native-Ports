"""Print one mapped PC/PS2 pair side by side: the mapping row, Ghidra's C for the PC function
(with known callees renamed to their PS2 names) and the recovered PS2 source from src/.

usage: python -I tools/pccompare/show_pair.py <pc or ps2 address, hex> [--pc-only|--ps2-only]
       python -I tools/pccompare/show_pair.py --sample METHOD CONF N [SEED]
           prints N random pairs of one method/confidence band (for precision checks)
"""
import csv
import json
import pathlib
import random
import re
import sys

REPO = pathlib.Path(__file__).resolve().parents[2]
OUT = REPO / "build" / "pc-compare"


def load_mapping():
    rows = list(csv.DictReader(open(OUT / "mapping.tsv", encoding="utf-8"), delimiter="\t"))
    return rows


_DECOMP = {}


def pc_c(addr, names):
    if not _DECOMP:
        for line in open(OUT / "pc-raw" / "decomp.jsonl", encoding="utf-8"):
            r = json.loads(line)
            _DECOMP[int(r["addr"], 16)] = r["c"].replace("\r\n", "\n")
    c = _DECOMP.get(addr)
    if c is None:
        return "(no decompilation)"
    return re.sub(r"\bFUN_([0-9a-f]{8})\b", lambda m: names.get(int(m.group(1), 16), m.group(0)), c)


_TREE = {}


def ps2_src(addr):
    if not _TREE:
        for r in json.load(open(REPO / "tools/config/source-tree.json"))["ranges"]:
            if r["kind"] == "function":
                _TREE[r["address"]] = r
    row = _TREE.get(addr)
    if not row:
        return "(no PS2 function)"
    text = (REPO / row["source"]).read_text(encoding="latin1")
    m = re.search(rf"^// 0x{addr:08x}:.*$", text, re.M)
    if not m:
        return f"(no source header for {addr:08x} in {row['source']})"
    nxt = re.search(r"^// 0x[0-9a-f]{8}:", text[m.end():], re.M)
    end = m.end() + nxt.start() if nxt else len(text)
    return row["source"] + "\n" + text[m.start():end].rstrip()


def show(row, names, which="both"):
    print("=" * 100)
    print("\t".join(f"{k}={v}" for k, v in row.items()))
    if which in ("both", "pc"):
        print("-" * 40, "PC", row["pc_addr"])
        print(pc_c(int(row["pc_addr"], 16), names))
    if which in ("both", "ps2"):
        print("-" * 40, "PS2", row["ps2_addr"])
        print(ps2_src(int(row["ps2_addr"], 16)))


def main():
    rows = load_mapping()
    names = {}
    for r in rows:
        names.setdefault(int(r["pc_addr"], 16), "PS2_" + re.sub(r"\W+", "_", r["ps2_name"]))
    if sys.argv[1] == "--sample":
        method, conf, n = sys.argv[2], sys.argv[3], int(sys.argv[4])
        rnd = random.Random(int(sys.argv[5]) if len(sys.argv) > 5 else 1)
        sel = [r for r in rows if r["method"] == method and r["confidence"] == conf]
        for r in rnd.sample(sel, min(n, len(sel))):
            show(r, names)
        return
    a = int(sys.argv[1], 16)
    which = "pc" if "--pc-only" in sys.argv else "ps2" if "--ps2-only" in sys.argv else "both"
    hit = [r for r in rows if int(r["pc_addr"], 16) == a or int(r["ps2_addr"], 16) == a]
    if not hit:
        print("unmatched; PC C follows" if a >= 0x400000 and a < 0x800000 else "unmatched")
        if a >= 0x401000:
            print(pc_c(a, names))
        else:
            print(ps2_src(a))
    for r in hit:
        show(r, names, which)


if __name__ == "__main__":
    main()
