"""Write Ghidra's decompiled C of every PC function into greppable files.

Reads build/pc-compare/pc-raw/decomp.jsonl (ghidra_export.py) and, when present, mapping.tsv,
pc-classes.tsv and unmatched_pc.tsv (build_mapping.py). Writes build/pc-compare/pc-decomp/:

    <bucket>.c    one file per 64 KiB of PC address space (00420000.c holds 0x00420000-0x0042ffff),
                  functions in address order, each preceded by a header:
                      // ==== 0x00427390 FUN_00427390 (311 bytes) category=game
                      // ps2: 0x0012500c ZRunParamAnim::LoadSave | src/... | vtable/high/same
                      // file: engine/zstdlib/chunk.cpp (anchor)
                      // callees: FUN_004465e0=ZAlloc ...   (callees with a PS2 partner)
    index.tsv     pc_addr, bucket file, line, size, category, ps2 partners, file guess

`grep -n "==== 0x00427390" build/pc-compare/pc-decomp/*.c` finds a function.

usage: python -I tools/pccompare/split_decomp.py
"""
import collections
import csv
import json
import pathlib
import re

REPO = pathlib.Path(__file__).resolve().parents[2]
OUT = REPO / "build" / "pc-compare"


def read_tsv(name):
    p = OUT / name
    if not p.exists():
        return []
    return list(csv.DictReader(open(p, encoding="utf-8"), delimiter="\t"))


def main():
    recs = {}
    for line in open(OUT / "pc-raw" / "records.jsonl", encoding="utf-8"):
        r = json.loads(line)
        recs[int(r["addr"], 16)] = r
    mapping = collections.defaultdict(list)
    for r in read_tsv("mapping.tsv"):
        mapping[int(r["pc_addr"], 16)].append(r)
    cats = {int(r["pc_addr"], 16): r["category"] for r in read_tsv("pc-classes.tsv")}
    files = {int(r["pc_addr"], 16): (r["file_guess"], r["file_evidence"], r["class_guess"])
             for r in read_tsv("unmatched_pc.tsv")}
    names = {a: rows[0]["ps2_name"] for a, rows in mapping.items()}
    dest = OUT / "pc-decomp"
    dest.mkdir(parents=True, exist_ok=True)
    for old in dest.glob("*.c"):
        old.unlink()
    decomp = {}
    for line in open(OUT / "pc-raw" / "decomp.jsonl", encoding="utf-8"):
        r = json.loads(line)
        decomp[int(r["addr"], 16)] = r["c"].replace("\r\n", "\n")
    buckets = collections.defaultdict(list)
    for a in sorted(set(decomp) | set(recs)):
        buckets[a & ~0xffff].append(a)
    index = []
    for b, addrs in sorted(buckets.items()):
        name = f"{b:08x}.c"
        out = []
        lineno = 1
        for a in addrs:
            r = recs.get(a, {})
            hdr = [f"// ==== 0x{a:08x} {r.get('name', '?')} ({r.get('size', '?')} bytes) "
                   f"category={cats.get(a, '?')}"]
            for m in mapping.get(a, []):
                hdr.append(f"// ps2: 0x{m['ps2_addr']} {m['ps2_name']} | {m['src_file']} | "
                           f"{m['method']}/{m['confidence']}/{m.get('relation', '')}")
            if a in files and files[a][0]:
                hdr.append(f"// file: {files[a][0]} ({files[a][1]})")
            if a in files and files[a][2]:
                hdr.append(f"// vtable classes: {files[a][2]}")
            known = []
            for c in r.get("calls", []):
                t = c.split("@")[0].replace("tail:", "")
                if re.fullmatch(r"[0-9a-f]{8}", t) and int(t, 16) in names:
                    k = f"FUN_{t}={names[int(t, 16)]}"
                    if k not in known:
                        known.append(k)
            if known:
                hdr.append("// callees: " + " ".join(known))
            body = decomp.get(a, "/* no decompilation (thunk or external) */\n").strip("\n")
            index.append((a, name, lineno, r.get("size", ""), cats.get(a, "?"),
                          ",".join(m["ps2_addr"] for m in mapping.get(a, [])),
                          files.get(a, ("",))[0] or (mapping[a][0]["src_file"] if a in mapping else "")))
            text = "\n".join(hdr) + "\n" + body + "\n\n"
            out.append(text)
            lineno += text.count("\n")
        (dest / name).write_text("".join(out), encoding="utf-8")
    with open(dest / "index.tsv", "w", encoding="utf-8") as fo:
        fo.write("pc_addr\tfile\tline\tsize\tcategory\tps2_addrs\tsrc_file\n")
        for a, n, l, s, c, q, f in index:
            fo.write(f"{a:08x}\t{n}\t{l}\t{s}\t{c}\t{q}\t{f}\n")
    print(f"wrote {len(index)} functions into {len(buckets)} files under {dest}")


if __name__ == "__main__":
    main()
