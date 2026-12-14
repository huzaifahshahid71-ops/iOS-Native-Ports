#!/usr/bin/env python3
"""Remake rooms: cut the gallery panels named in remake_gallery_map.json out of the player's own dump.

  gallery_refs.py --dump DUMP --rtex DIR --out OUT [--map MAP.json] [--min medium|high] [--all]

Reads DUMP/ui/gallery/<gallery>.bntx.zst with rtex.py (a scratch texture tool, loaded from --rtex),
crops each entry's panel and writes OUT/<room>__<state>.jpg plus OUT/gallery_map.json in the format
refscore.py --gallery reads ({"room": {"image": ...}}): a room's "default" entry, else its first, at or above --min
confidence (default high). --all also lists every entry in OUT/gallery_all.json. Local only: OUT holds the dump's
pixels and is never committed.
"""
import argparse
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
RANK = {"medium": 1, "high": 2}


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--dump", required=True)
    ap.add_argument("--rtex", required=True, help="folder holding rtex.py")
    ap.add_argument("--out", required=True)
    ap.add_argument("--map", default=os.path.join(HERE, "remake_gallery_map.json"))
    ap.add_argument("--min", default="high", choices=sorted(RANK))
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--width", type=int, default=1280)
    a = ap.parse_args(argv)
    sys.path.insert(0, a.rtex)
    import rtex  # noqa: E402 (a local scratch tool)

    with open(a.map, encoding="utf-8") as f:
        entries = json.load(f)["entries"]
    os.makedirs(a.out, exist_ok=True)
    by_gallery = {}
    for e in entries:
        by_gallery.setdefault(e["gallery"], []).append(e)
    pics = {}
    for gallery, es in by_gallery.items():
        d = rtex.rd(os.path.join(a.dump, "ui", "gallery", gallery + ".bntx.zst"))
        want = {e["art"] for e in es}
        for b in rtex.find_bntx(d):
            t = rtex.bntx_textures(d, b)
            for n in want:
                if n in t and n not in pics:
                    pics[n] = rtex.decode(d, t[n]).convert("RGB")
        del d
    chosen, every = {}, {}
    for e in entries:
        im = pics.get(e["art"])
        if im is None:
            print("not found:", e["gallery"], e["art"])
            continue
        x0, y0, x1, y1 = e["crop"]
        c = im.crop((round(x0 * im.width), round(y0 * im.height), round(x1 * im.width), round(y1 * im.height)))
        c = c.resize((a.width, max(1, round(c.height * a.width / c.width))))
        state = re.sub(r"[^a-z0-9]+", "_", e.get("state", "").lower()).strip("_") or "any"
        name = "%s__%s.jpg" % (e["room"], state)
        c.save(os.path.join(a.out, name), quality=90)
        rec = {"image": name, "state": e.get("state", ""), "art": e["art"], "confidence": e["confidence"]}
        every.setdefault(e["room"], []).append(rec)
        if RANK[e["confidence"]] >= RANK[a.min] and (e["room"] not in chosen or e.get("default")):
            if e["room"] not in chosen or not chosen[e["room"]].get("_default"):
                chosen[e["room"]] = dict(rec, _default=bool(e.get("default")))
        print("%-10s %-28s %s %s" % (e["room"], state, e["art"], e["confidence"]))
    for v in chosen.values():
        v.pop("_default", None)
    with open(os.path.join(a.out, "gallery_map.json"), "w", encoding="utf-8") as f:
        json.dump(chosen, f, indent=1)
    if a.all:
        with open(os.path.join(a.out, "gallery_all.json"), "w", encoding="utf-8") as f:
            json.dump(every, f, indent=1)
    print("%d rooms in %s" % (len(chosen), os.path.join(a.out, "gallery_map.json")))


if __name__ == "__main__":
    main(sys.argv[1:])
