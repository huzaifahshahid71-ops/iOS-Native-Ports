#!/usr/bin/env python3
"""Fails when pose data taken from the PM64 ROM's sprite animations comes back into the tree.

The PM64 partners' poses (port/assets/luigi/pm64_<name>_poses.json) hold our numbers only: every time and drawing
of the ROM's sprite animations is a reference the player's own ROM fills in on the device
(port/src/common/pm64_poses_pc.cpp; tools/port/pm64_pose_rom.py). This check is run by ctest (pm64_pose_lint) and
can be run by hand:

    python tools/port/pm64_pose_lint.py [repo root] [--rom ROM]

It fails on:
  1. the made tables committed: a pm64_<name>_poses.inc (or .bin) anywhere, or C tables of posed rows
     (Pm64PoseRow / Pm64PosePart arrays) in a source file;
  2. a poses file not in the references' format ("version": 2), or with a key's "f" (or an event's, a rule's
     "f") that is a frame number instead of a reference ("eN", "eN+K", "end"), or a sprite key's "raster" that is
     a raster number instead of "cN" (component N's, filled from the ROM);
  3. the ROM's timings spelled out in the files' notes: "r3@24" commands, "raster:ticks" or "frame:raster" lists,
     "drawings by frame", "N ticks each" / "N frames each";
  4. with the ROM there ($TTYD_PM64_ROM, --rom, or a *.z64 beside the checkout): a row's literal "frames" that is
     the sprite's own loop or one of its changes (it must be "rom" / "eN").
Fix a hand edit in numbers with: python tools/port/pm64_pose_rom.py refs NAME
"""
import json
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOTS = ("port", "src", "rels", "tools", "tests", "include", "cmake")
SRC_EXT = (".c", ".cc", ".cpp", ".h", ".hpp", ".inc")
SELF = "tools/port/pm64_pose_lint.py"
NAMES = ["goombario", "kooper", "bombette", "parakarry", "watt", "sushie", "lakilester", "bow"]

MADE = re.compile(r"pm64_\w+_poses\.(inc|bin)$")
TABLES = re.compile(r"\bstatic\s+const\s+Pm64Pose(Row|Part)\s+\w+\s*\[\s*\]\s*=")
REF = re.compile(r"e\d+(\+\d+)?|end")
TRANSCRIPT = [
    (re.compile(r"\br\d+@\d+"), "a sprite command transcript (rN@tick)"),
    (re.compile(r"raster\s*:\s*ticks|frame\s*:\s*raster", re.I), "a raster/tick list"),
    (re.compile(r"drawings by frame", re.I), "the sprite's drawings frame by frame"),
    (re.compile(r"\b\d+\s+(ticks|frames)\s+each\b", re.I), "the sprite's frame timings"),
]


def tracked(root):
    try:
        out = subprocess.run(["git", "-C", root, "ls-files", "-z", "--cached", "--others", "--exclude-standard"],
                             capture_output=True, check=True).stdout
        return [p for p in out.decode("utf-8", "replace").split("\0") if p]
    except (OSError, subprocess.CalledProcessError):
        files = []
        for top in ROOTS:
            for d, _subs, names in os.walk(os.path.join(root, top)):
                files += [os.path.relpath(os.path.join(d, n), root).replace(os.sep, "/") for n in names]
        return files


def texts(v, path=""):
    if isinstance(v, dict):
        for k, x in v.items():
            yield from texts(x, path + "." + k)
    elif isinstance(v, list):
        for x in v:
            yield from texts(x, path)
    elif isinstance(v, str):
        yield path, v


def check_doc(name, doc, errs, tm):
    where = "port/assets/luigi/pm64_%s_poses.json" % name
    if doc.get("version") != 2:
        errs.append("%s: \"version\" must be 2 (the references' format: pm64_pose_rom.py refs %s)" % (where, name))
        return
    sys.path.insert(0, HERE)
    import pm64_pose_rom as R
    for key, a in (doc.get("anims") or {}).items():
        w = "%s %s" % (where, key)
        for ks in R._f_lists(a):
            for k in ks:
                f = k.get("f")
                if f is not None and not (isinstance(f, str) and REF.fullmatch(f)):
                    errs.append("%s: \"f\": %r is a frame number, not a reference (pm64_pose_rom.py refs %s)" % (w, f, name))
        for r in R._rules(a):
            for f in r.get("f") or []:
                if not (isinstance(f, str) and REF.fullmatch(f)):
                    errs.append("%s: a rule's \"f\": %r is a frame number, not a reference" % (w, f))
        for k in R._sprite_keys(a):
            r = k.get("raster")
            if isinstance(r, (int, float)) and not isinstance(r, bool) and r >= 0:
                errs.append("%s: \"raster\": %r is the ROM's raster number, not \"cN\" (pm64_pose_rom.py refs %s)" % (
                    w, r, name))
        fr = a.get("frames")
        if tm is not None and isinstance(fr, int):
            battle, row = R.row_key(key)
            if fr == tm.period(battle, row) or (fr > 0 and fr in tm.events(battle, row, fr)):
                errs.append("%s: \"frames\": %d is the sprite's own loop or change (pm64_pose_rom.py refs %s)" % (w, fr, name))
    for path, s in texts(doc):
        for pat, what in TRANSCRIPT:
            if pat.search(s):
                errs.append("%s%s: %s in a note: %r" % (where, path, what, s[:80]))


def main(argv):
    root = os.path.dirname(os.path.dirname(HERE))
    rom = None
    args = list(argv)
    if "--rom" in args:
        i = args.index("--rom")
        rom = args[i + 1]
        del args[i:i + 2]
    if args:
        root = args[0]
    errs = []
    for rel in tracked(root):
        if rel == SELF or not rel.startswith(ROOTS):
            continue
        if MADE.search(rel) and os.path.isfile(os.path.join(root, rel)):
            errs.append("%s: the PM64 poses' made tables are made on the device, never committed" % rel)
            continue
        if rel.endswith(SRC_EXT) and os.path.isfile(os.path.join(root, rel)):
            with open(os.path.join(root, rel), encoding="utf-8", errors="replace") as f:
                if TABLES.search(f.read()):
                    errs.append("%s: C tables of posed rows (made on the device: pm64_poses_pc.cpp)" % rel)
    sys.path.insert(0, HERE)
    import pm64_sprite
    have_rom = pm64_sprite.find_rom(rom) is not None
    for name in NAMES:
        path = os.path.join(root, "port", "assets", "luigi", "pm64_%s_poses.json" % name)
        if not os.path.isfile(path):
            continue
        with open(path, encoding="utf-8") as f:
            doc = json.load(f)
        tm = None
        if have_rom:
            import pm64_pose_rom as R
            tm = R.Timing(name, rom)
        check_doc(name, doc, errs, tm)
    for e in errs:
        print("pm64_pose_lint: " + e)
    if errs:
        print("pm64_pose_lint: %d problem(s)" % len(errs))
        return 1
    print("pm64_pose_lint: ok (%s)" % ("the ROM's frames checked too" if have_rom else "no ROM here: the format only"))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
