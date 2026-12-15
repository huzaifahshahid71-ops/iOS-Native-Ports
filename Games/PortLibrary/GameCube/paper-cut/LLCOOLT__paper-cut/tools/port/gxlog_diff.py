#!/usr/bin/env python3
"""Two builds' per-draw lighting logs compared, value by value (port/gxlog.h: $TTYD_GXLOG, Aurora's aurora/gxlog.h).

Each log is one frame's draws, a JSON line each. Draws are matched by identity: first by camera, name, sampled
textures and vertex count (two of the same, by the nearest bounds centre), then what is left by textures and
vertex count alone. Every value of a matched pair that differs beyond the tolerance is printed, grouped by field
(a vector as one: "chan.c0.amb new [..] vs old [..]") and sorted by the size of the error, the draws by their worst.

  gxlog_diff.py OLD.jsonl NEW.jsonl                 every differing draw, worst first
  gxlog_diff.py OLD.jsonl NEW.jsonl --summary       per field kind: draws that differ, mean and worst error;
                                                    the worst ten draws; matched and unmatched counts
      [--tol 0.002]      an error counts above tol x max(1, |old|, |new|)
      [--label NAME]     the frame logged at capture NAME (both logs; default: each log's first frame)
      [--skip REGEX]     fields left out (default: none; e.g. "^u\\.(pnmtx|nrmmtx|texmtx|proj)")
      [--only REGEX]     only these fields
      [--top N]          at most N draws printed (default 50; 0 all)
      [--json OUT]       the per-draw differences as JSON too

Fields: chan.<c0|c1|a0|a1>.<amb|mat|mask|light|amb_src|mat_src|diff_fn|attn_fn>, lights.<id>.<col|pos|dir|cos_att|
dist_att> (lights.set: which lights are selected), fog.<type|a|b|c|col|range>, tevreg.<n>, kcolor.<n>, ntev,
nchan, and u.<part> (the uniform buffer as the GPU got it, by the part its float is in: u.lights, u.c0.amb, u.fog,
u.pnmtx...). Custom draws (screen passes) match by type and order; their pushed uniform blocks compare as u.push<n>. Lights pair by place and colour, not slot: lights.<old>~<new>.<field>; one with no partner
is lights.<slot>.<field> on one side only (lights.count: how many each selects).
"""
import argparse
import json
import math
import re
import sys
from collections import defaultdict


def load(path, label):
    frames = []
    cur = None
    with open(path, encoding="utf-8", errors="replace") as f:
        for ln, line in enumerate(f, 1):
            line = line.strip()
            if not line:
                continue
            try:
                r = json.loads(line)
            except json.JSONDecodeError:
                print(f"{path}:{ln}: not JSON (cut off?)", file=sys.stderr)
                continue
            k = r.get("k")
            if k == "frame":
                cur = {"frame": r.get("frame"), "label": r.get("label", ""), "draws": [], "custom": [], "ended": False}
                frames.append(cur)
            elif cur is None:
                continue
            elif k == "gx":
                cur["draws"].append(r)
            elif k == "custom":
                cur["custom"].append(r)
            elif k == "end":
                cur["ended"] = True
    if not frames:
        sys.exit(f"{path}: no logged frame")
    if label is not None:
        pick = [fr for fr in frames if fr["label"] == label]
        if not pick:
            sys.exit(f"{path}: no frame labelled {label!r} (has: {', '.join(repr(f['label']) for f in frames)})")
        fr = pick[0]
    else:
        fr = frames[0]
    if not fr["ended"]:
        print(f"{path}: frame {fr['frame']} has no end line (the run stopped while writing it?)", file=sys.stderr)
    return fr


def centre(d):
    return d.get("c") or d.get("vc") or [0.0, 0.0, 0.0]


def dist(a, b):
    ca, cb = centre(a), centre(b)
    return math.sqrt(sum((x - y) ** 2 for x, y in zip(ca, cb) if x is not None and y is not None))


def key_strict(d):
    return (d.get("cam"), d.get("name", ""), tuple(d.get("tex", [])), d.get("vtx"))


def key_loose(d):
    return (tuple(d.get("tex", [])), d.get("vtx"))


def match(old, new):
    """[(o, n)], unmatched old, unmatched new"""
    pairs = []
    left_o, left_n = list(range(len(old))), list(range(len(new)))
    for keyf in (key_strict, key_loose):
        go, gn = defaultdict(list), defaultdict(list)
        for i in left_o:
            go[keyf(old[i])].append(i)
        for j in left_n:
            gn[keyf(new[j])].append(j)
        used_o, used_n = set(), set()
        for k, lo in go.items():
            ln = gn.get(k)
            if not ln:
                continue
            if len(lo) == 1 and len(ln) == 1:
                cand = [(0.0, lo[0], ln[0])]
            else:
                cand = sorted((dist(old[i], new[j]), i, j) for i in lo for j in ln)
            for _, i, j in cand:
                if i in used_o or j in used_n:
                    continue
                used_o.add(i)
                used_n.add(j)
                pairs.append((i, j))
        left_o = [i for i in left_o if i not in used_o]
        left_n = [j for j in left_n if j not in used_n]
    return pairs, left_o, left_n


def uniform_part(marks, idx):
    best, start = "head", 0
    for name, off in marks.items():
        if off <= idx and off >= start:
            best, start = name, off
    return best, idx - start


def flatten(d):
    """{field: [values]} (a vector field's components in order); numbers only"""
    out = {}

    def put(field, v):
        if isinstance(v, bool):
            v = int(v)
        if isinstance(v, (int, float)) or v is None:
            out.setdefault(field, []).append(v)
        elif isinstance(v, list):
            for x in v:
                put(field, x)

    for c, ch in (d.get("chan") or {}).items():
        for k, v in ch.items():
            put(f"chan.{c}.{k}", v)
    lights = d.get("lights") or {}
    for k, v in (d.get("fog") or {}).items():
        put(f"fog.{k}", v)
    for i, v in enumerate(d.get("tevreg") or []):
        put(f"tevreg.{i}", v)
    for i, v in enumerate(d.get("kcolor") or []):
        put(f"kcolor.{i}", v)
    for k in ("ntev", "nchan"):
        if k in d:
            put(k, d[k])
    u = d.get("u")
    if isinstance(u, dict) and "f" in u:
        marks = u.get("marks") or {}
        for i, v in enumerate(u["f"]):
            part, _ = uniform_part(marks, i)
            put(f"u.{part}", v)
    elif isinstance(u, list):  # a custom draw's pushed blocks
        for b in u:
            for v in b.get("f", []):
                put(f"u.{b.get('slot', 'push')}", v)
    return out, set(lights.keys())


def pair_lights(a, b):
    """[(old slot, new slot)], None for a light the other has no partner for"""
    def cost(x, y):
        px, py = x.get("pos", [0, 0, 0]), y.get("pos", [0, 0, 0])
        cx, cy = x.get("col", [0, 0, 0, 0]), y.get("col", [0, 0, 0, 0])
        far = lambda p: max(abs(v or 0) for v in p) > 1e5  # a sun or a sky light: placed far away
        if far(px) != far(py):
            return 1e9
        dp = 0.0 if far(px) else math.dist([v or 0 for v in px], [v or 0 for v in py]) / 100.0
        return dp + 2.0 * math.dist([v or 0 for v in cx[:3]], [v or 0 for v in cy[:3]])
    cand = sorted((cost(a[i], b[j]), i, j) for i in a for j in b)
    used_a, used_b, out = set(), set(), []
    for c, i, j in cand:
        if c >= 1e9 or i in used_a or j in used_b:
            continue
        used_a.add(i)
        used_b.add(j)
        out.append((i, j))
    out += [(i, None) for i in a if i not in used_a] + [(None, j) for j in b if j not in used_b]
    return out


def kind_of(field):
    # lights.3.col -> lights.col; tevreg.2 -> tevreg; chan.c0.amb stays
    f = re.sub(r"^lights\.\d+(~\d+)?\.", "lights.", field)
    f = re.sub(r"^(tevreg|kcolor)\.\d+$", r"\1", f)
    return f


def compare(o, n, tol, skip, only):
    fo, lo = flatten(o)
    fn, ln = flatten(n)
    diffs = []
    # lights: paired by place and colour, not by slot (the same lamps may be loaded in another order); a pair's
    # fields compare as lights.<old slot>~<new slot>.<field>, an unpaired light as lights.<slot>.<field> alone
    # Only what the draw's lighting reads is compared: with every lit channel's attenuation off (GX_AF_NONE) a
    # light's direction and attenuation are unused; with its angle term off (cos_att 1/0/0) its direction is (the
    # GPU still gets the stale floats, and u.lights compares them raw)
    LO, LN = o.get("lights") or {}, n.get("lights") or {}
    def attn_used(d):
        fns = [c.get("attn_fn") for c in (d.get("chan") or {}).values() if c.get("light")]
        return any(f != 2 for f in fns)
    use_attn = attn_used(o) or attn_used(n)
    def angle_off(l):
        return (l.get("cos_att") or [1, 0, 0])[:3] == [1, 0, 0]
    for (i, j) in pair_lights(LO, LN):
        tag = f"lights.{i}~{j}" if i is not None and j is not None else f"lights.{i if i is not None else j}"
        a_l, b_l = LO.get(i, {}) if i is not None else {}, LN.get(j, {}) if j is not None else {}
        unused = set()
        if not use_attn:
            unused = {"dir", "cos_att", "dist_att"}
        elif (not a_l or angle_off(a_l)) and (not b_l or angle_off(b_l)):
            unused = {"dir"}
        for k in sorted((set(a_l) | set(b_l)) - unused):
            fo[f"{tag}.{k}"] = a_l.get(k) if i is not None else None
            fn[f"{tag}.{k}"] = b_l.get(k) if j is not None else None
    for k in [k for k in fo if fo[k] is None]:
        del fo[k]
    for k in [k for k in fn if fn[k] is None]:
        del fn[k]
    if len(lo) != len(ln):
        diffs.append({"field": "lights.count", "old": [len(lo)], "new": [len(ln)], "err": float(abs(len(lo) - len(ln)))})
    for field in sorted(set(fo) | set(fn)):
        if skip and skip.search(field):
            continue
        if only and not only.search(field):
            continue
        a, b = fo.get(field), fn.get(field)
        if a is None or b is None:
            vals = a if a is not None else b
            mag = max((abs(x) for x in vals if x is not None), default=0.0)
            diffs.append({"field": field, "old": a, "new": b, "err": max(mag, tol * 2)})
            continue
        if len(a) != len(b):
            diffs.append({"field": field, "old": a, "new": b, "err": 1.0, "note": f"{len(a)} vs {len(b)} values"})
            continue
        err = 0.0
        for x, y in zip(a, b):
            if x is None or y is None:
                if x != y:
                    err = max(err, 1.0)
                continue
            e = abs(x - y)
            if e > tol * max(1.0, abs(x), abs(y)):
                err = max(err, e)
        if err > 0:
            diffs.append({"field": field, "old": a, "new": b, "err": err})
    diffs.sort(key=lambda d: -d["err"])
    return diffs


def fmt_vals(v, limit=8):
    if v is None:
        return "(none)"
    if isinstance(v, list) and v and isinstance(v[0], str):
        return "[" + " ".join(v) + "]"
    if isinstance(v, list):
        s = " ".join("null" if x is None else f"{x:.4g}" for x in v[:limit])
        return f"[{s}{' ...' if len(v) > limit else ''}]"
    return str(v)


def short_tex(t):
    # tex1_64x64_ab12cd34ef56_5 -> 64x64 ab12cd34
    m = re.match(r"tex1_(\d+x\d+)_(?:m_)?([0-9a-f]{8})", t or "")
    return f"{m.group(1)} {m.group(2)}" if m else (t or "-")


def ident(d):
    name = d.get("name") or ""
    tex = d.get("tex") or []
    c = d.get("c")
    cs = "" if not c else " at (" + ", ".join(f"{x:.0f}" if x is not None else "?" for x in c) + ")"
    return (f"#{d.get('i')} cam {d.get('cam')} {name or '(unnamed)'} tex [{', '.join(short_tex(t) for t in tex)}] "
            f"{d.get('vtx')} vtx{cs}")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("old")
    ap.add_argument("new")
    ap.add_argument("--tol", type=float, default=0.002)
    ap.add_argument("--summary", action="store_true")
    ap.add_argument("--label")
    ap.add_argument("--skip")
    ap.add_argument("--only")
    ap.add_argument("--top", type=int, default=50)
    ap.add_argument("--json")
    a = ap.parse_args()
    skip = re.compile(a.skip) if a.skip else None
    only = re.compile(a.only) if a.only else None

    fo, fn = load(a.old, a.label), load(a.new, a.label)
    old, new = fo["draws"], fn["draws"]
    pairs, lone_o, lone_n = match(old, new)
    results = []
    for i, j in pairs:
        ds = compare(old[i], new[j], a.tol, skip, only)
        if ds:
            results.append({"old": old[i], "new": new[j], "diffs": ds, "worst": ds[0]["err"]})
    # custom draws: by type, in order
    co, cn = defaultdict(list), defaultdict(list)
    for r in fo["custom"]:
        co[r.get("type")].append(r)
    for r in fn["custom"]:
        cn[r.get("type")].append(r)
    custom_lone = 0
    for t in set(co) | set(cn):
        lo_, ln_ = co.get(t, []), cn.get(t, [])
        custom_lone += abs(len(lo_) - len(ln_))
        for x, y in zip(lo_, ln_):
            ds = compare(x, y, a.tol, skip, only)
            if ds:
                x2, y2 = dict(x), dict(y)
                x2.setdefault("name", f"custom type {t}")
                y2.setdefault("name", f"custom type {t}")
                results.append({"old": x2, "new": y2, "diffs": ds, "worst": ds[0]["err"], "custom": True})
    results.sort(key=lambda r: -r["worst"])

    print(f"old {a.old}: frame {fo['frame']} {fo['label']!r}, {len(old)} draws, {len(fo['custom'])} custom")
    print(f"new {a.new}: frame {fn['frame']} {fn['label']!r}, {len(new)} draws, {len(fn['custom'])} custom")
    print(f"matched {len(pairs)}; only in old {len(lone_o)}; only in new {len(lone_n)}; custom unmatched "
          f"{custom_lone}; {len(results)} matched draws differ (tol {a.tol})")

    if a.summary:
        kinds = defaultdict(lambda: [0, 0.0, 0.0])
        for r in results:
            seen = {}
            for d in r["diffs"]:
                k = kind_of(d["field"])
                seen[k] = max(seen.get(k, 0.0), d["err"])
            for k, e in seen.items():
                kinds[k][0] += 1
                kinds[k][1] += e
                kinds[k][2] = max(kinds[k][2], e)
        print("\nper field kind: draws that differ, mean error, worst error")
        for k, (cnt, tot, worst) in sorted(kinds.items(), key=lambda kv: (-kv[1][0], -kv[1][2])):
            print(f"  {k:<22} {cnt:>5}  {tot / cnt:>9.4g}  {worst:>9.4g}")
        print("\nworst ten draws")
        for r in results[:10]:
            top = r["diffs"][0]
            print(f"  {r['worst']:>9.4g}  {ident(r['new'])}")
            print(f"             {top['field']}: new {fmt_vals(top['new'])} vs old {fmt_vals(top['old'])}")
        if lone_o or lone_n:
            print("\nunmatched (first ten each)")
            for i in lone_o[:10]:
                print(f"  old only: {ident(old[i])}")
            for j in lone_n[:10]:
                print(f"  new only: {ident(new[j])}")
    else:
        shown = results if a.top == 0 else results[: a.top]
        for r in shown:
            print(f"\n{ident(r['new'])}  (old #{r['old'].get('i')}; worst {r['worst']:.4g})")
            for d in r["diffs"]:
                note = f"  ({d['note']})" if d.get("note") else ""
                print(f"  {d['field']:<20} new {fmt_vals(d['new'])} vs old {fmt_vals(d['old'])}  err {d['err']:.4g}{note}")
        if len(shown) < len(results):
            print(f"\n... {len(results) - len(shown)} more draws differ (--top 0 for all)")
    if a.json:
        with open(a.json, "w", encoding="utf-8") as f:
            json.dump([{"old": r["old"].get("i"), "new": r["new"].get("i"), "ident": ident(r["new"]),
                        "diffs": r["diffs"]} for r in results], f, indent=1)
    return 0


if __name__ == "__main__":
    sys.exit(main())
