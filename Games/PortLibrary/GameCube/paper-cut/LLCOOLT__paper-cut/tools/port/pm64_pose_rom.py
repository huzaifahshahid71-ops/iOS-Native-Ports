#!/usr/bin/env python3
"""The PM64 partners' poses (port/assets/luigi/pm64_<name>_poses.json, pm64_poses.py) hold our numbers only: every
time and drawing that comes from the ROM's sprite animations is written as a reference the player's own ROM fills in
(on the device: port/src/common/pm64_poses_pc.cpp; in our tools: here, from $TTYD_PM64_ROM).

The references (the file's "version": 2):
  a key's "f" (and an event's, a "tex" / "vis" / keyed "tint" key's, a recolour rule's "f" [from, to]):
      a whole number          our own frame (an in-between of ours);
      "eN"                    the frame of the row's Nth change of the sprite (e0: its first frame; a change: any
                              component's drawing, palette, place, turn or size differing from the frame before),
                              as the ROM's animation plays (HORIZON frames looked at, or the row's frames if more);
      "eN+K"                  K frames after it;
      "end"                   the row's last frame (its "frames").
  a row's "frames": a whole number (ours), "rom": the sprite animation's own loop (pm64_sprite.period), or "eN" /
      "eN+K" as above (a loop longer than period finds, a one-shot's end).
  a sprite part key's "raster": "cN": the raster sprite component N shows at the key's frame (else as before: a
      raster number of ours, "frame", -1 or null).
  "pm64": the row's sprite animation's name only (decomp names: tools/splat_ext/npc_sprite_names.yaml).

  pm64_pose_rom.py refs [NAME ...]    rewrite the poses files with references (from numbers written by hand: run it
                                      after an edit; the ROM must be there); prints what it changed
  pm64_pose_rom.py fmt [NAME ...]     the files' layout only (a key a line)
Nothing of the ROM is written anywhere: the references are filled in memory.
"""
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)

import pm64_sprite  # noqa: E402

SPRITE_OF = {"goombario": 0, "kooper": 1, "bombette": 2, "parakarry": 3, "bow": 4, "watt": 5, "sushie": 6,
             "lakilester": 7}  # (the ROM's NPC sprite numbers of the field sprites; battle: 8 on)
NAMES = ["goombario", "kooper", "bombette", "parakarry", "watt", "sushie", "lakilester", "bow"]
FORMAT = 2
PERIOD_TICKS = 420  # (pm64_sprite.period's: 420 ticks played, the loop looked for from tick 90)
HORIZON = 1100  # (the frames the changes are counted over: more than any row's)
FRAMES_AFTER = 8  # (a row's frames written "eN+K" up to K this many after its last change)


def poses_path(name):
    return os.path.join(REPO, "port", "assets", "luigi", "pm64_%s_poses.json" % name)


class Timing:
    """the ROM's side of a partner's rows: per row its states as the port plays them"""

    def __init__(self, name, rom=None):
        path = pm64_sprite.find_rom(rom)
        if path is None:
            raise SystemExit("the PM64 poses need the ROM to fill their references: set $TTYD_PM64_ROM (or --rom)")
        self.rom = path
        self.base = SPRITE_OF[name]
        self.sprites = {}
        self.cache = {}

    def states(self, battle, row, n):
        si = self.base + (8 if battle else 0)
        if si not in self.sprites:
            self.sprites[si] = pm64_sprite.Sprite(si, self.rom)
        k = (battle, row)
        have = self.cache.get(k)
        if have is None or len(have) < n:
            have = pm64_sprite.play(self.sprites[si], row, max(n, PERIOD_TICKS))
            self.cache[k] = have
        return have

    def period(self, battle, row):
        return pm64_sprite.period(self.states(battle, row, PERIOD_TICKS)[:PERIOD_TICKS])

    def events(self, battle, row, frames=0):
        """the frames the sprite changes at (0 the first) over HORIZON frames (or frames, if more)"""
        n = max(HORIZON, int(frames) + 1)
        st = self.states(battle, row, n)
        return [0] + [f for f in range(1, n) if st[f] != st[f - 1]]

    def frames_of(self, battle, row, v, where):
        if v == "rom":
            per = self.period(battle, row)
            if per < 1:
                raise SystemExit("%s: \"frames\": \"rom\", but the sprite's animation has no loop" % where)
            return per
        if isinstance(v, str):
            return _frame_of(v, self.events(battle, row), None, where)
        return int(v)


def row_key(key):
    m = re.fullmatch(r"(F|B)(\d+)", key)
    if not m:
        raise SystemExit("%r: rows are F<n> or B<n>" % key)
    return (1 if m.group(1) == "B" else 0), int(m.group(2))


# every "f" a row has: (container getter) -> lists of dicts with "f"
def _f_lists(a):
    for ks in (a.get("keys") or {}).values():
        yield ks
    for tr in (a.get("sprite_parts") or {}).values():
        yield tr.get("keys") or []
    for ks in (a.get("parts") or {}).values():
        yield ks
    yield a.get("events") or []
    for ks in (a.get("tex") or {}).values():
        yield ks
    for ks in (a.get("vis") or {}).values():
        yield ks
    t = a.get("tint")
    if isinstance(t, list) and t and isinstance(t[0], dict):
        yield t


def _sprite_keys(a):
    for tr in (a.get("sprite_parts") or {}).values():
        for k in tr.get("keys") or []:
            yield k
    for ks in (a.get("parts") or {}).values():
        for k in ks:
            yield k


def _rules(a):
    for rules in (a.get("recolor") or {}).values():
        for r in rules:
            yield r


def _ref_of(f, ev, frames):
    if isinstance(f, (int, float)) and not isinstance(f, bool) and float(f) == int(f):
        f = int(f)
        if f in ev:
            return "e%d" % ev.index(f)
        if f == frames:
            return "end"
        before = [e for e in ev if e < f]
        if before:
            return "e%d+%d" % (len(before) - 1, f - before[-1])
    return f


def _frame_of(v, ev, frames, where):
    if isinstance(v, str):
        if v == "end" and frames is not None:
            return frames
        m = re.fullmatch(r"e(\d+)(?:\+(\d+))?", v)
        if not m or int(m.group(1)) >= len(ev):
            raise SystemExit("%s: %r isn't one of the row's %d sprite changes (e0..e%d, eN+K) or \"end\"" % (
                where, v, len(ev), len(ev) - 1))
        return ev[int(m.group(1))] + int(m.group(2) or 0)
    return v


def frames_ref(fr, ev, per):
    """a row's frames as written: "rom", "eN", "eN+K" or ours"""
    if fr == per:
        return "rom"
    if fr in ev and fr > 0:
        return "e%d" % ev.index(fr)
    before = [e for e in ev if e < fr]
    if before and before[-1] > 0 and fr - before[-1] <= FRAMES_AFTER:
        return "e%d+%d" % (len(before) - 1, fr - before[-1])
    return fr


# the row's sprite animation's name from the old free-form notes (the timings they spelled out dropped)
_NAME_PATS = [
    (r"^(?:ANIM_)?(World|Battle)([A-Za-z]+)_(\w+) \(anim (\d+)\)", lambda g: (g[0] + g[1], g[3], g[2])),
    (r"^(World|Battle)(\w+) anim (\d+) \((\w+)\)", lambda g: (g[0] + g[1], g[2], g[3])),
    (r"^(World|Battle)(\w+) \(NPC sprite \d+\) anim (\d+) (\w+)", lambda g: (g[0] + g[1], g[2], g[3])),
    (r"^(World|Battle)(\w+) anim (\d+) (\w+)", lambda g: (g[0] + g[1], g[2], g[3])),
    (r"^(World|Battle)(\w+) (\w+) \(anim (\d+)\)", lambda g: (g[0] + g[1], g[3], g[2])),
    (r"^(World|Battle)(\w+) anim (\d+)(?: \(([^)]*)\))?", lambda g: (g[0] + g[1], g[2], "(%s)" % g[3] if g[3] else "")),
]


def pm64_name(s, key):
    for p, f in _NAME_PATS:
        m = re.match(p, s or "")
        if m:
            spr, n, nm = f(m.groups())
            if int(n) == row_key(key)[1]:
                return ("%s anim %s %s" % (spr, n, nm)).strip()
    return None


def to_refs(name, doc, tm):
    """doc (numbers or references) with every ROM time and drawing a reference; (doc, changes)"""
    import pm64_poses as P
    doc = json.loads(json.dumps(doc))
    n = 0
    for key, a in doc["anims"].items():
        battle, row = row_key(key)
        fr = tm.frames_of(battle, row, a["frames"], "%s %s" % (name, key))
        ev = tm.events(battle, row, fr)
        ref = frames_ref(fr, ev, tm.period(battle, row))
        if ref != a["frames"]:
            a["frames"] = ref
            n += 1
        st = tm.states(battle, row, fr + 2)
        # (sprite rasters first: their frame as written)
        for k in _sprite_keys(a):
            f = _frame_of(k.get("f"), ev, fr, key)
            r = k.get("raster")
            if isinstance(r, int) and not isinstance(r, bool) and r >= 0 and isinstance(f, int) and 0 <= f < len(st):
                comps = [c for c, s in enumerate(st[f]) if s[0] == r]
                if comps:
                    own = int(k.get("component", 0))
                    k["raster"] = "c%d" % (own if own in comps else comps[0])
                    n += 1
        for ks in _f_lists(a):
            for k in ks:
                f = _frame_of(k.get("f"), ev, fr, key)
                ref = _ref_of(f, ev, fr)
                if ref != k.get("f"):
                    k["f"] = ref
                    n += 1
        for r in _rules(a):
            if "f" in r:
                v = [_ref_of(_frame_of(x, ev, fr, key), ev, fr) for x in r["f"]]
                if v != r["f"]:
                    r["f"] = v
                    n += 1
        if "pm64" in a:
            nm = pm64_name(a["pm64"], key)
            if nm is None:
                raise SystemExit("%s %s: the \"pm64\" note isn't \"<Sprite> anim <n> <Name>\": %r" % (name, key, a["pm64"]))
            if nm != a["pm64"]:
                was = P.is_stride(a)
                a["pm64"] = nm
                if "stride" not in a and P.is_stride(a) != was:
                    a["stride"] = was
                n += 1
    doc["version"] = FORMAT
    return doc, n


def resolve(name, doc, tm):
    """the references filled in from the ROM: the numbers the tools and the C tables work from (a copy)"""
    doc = json.loads(json.dumps(doc))
    if doc.get("version") != FORMAT:
        return doc
    for key, a in doc["anims"].items():
        battle, row = row_key(key)
        fr = tm.frames_of(battle, row, a["frames"], "%s %s" % (name, key))
        a["frames"] = fr
        ev = tm.events(battle, row, fr)
        for ks in _f_lists(a):
            for k in ks:
                if "f" in k:
                    k["f"] = _frame_of(k["f"], ev, fr, "%s %s" % (name, key))
        for r in _rules(a):
            if "f" in r:
                r["f"] = [_frame_of(x, ev, fr, "%s %s" % (name, key)) for x in r["f"]]
        for k in _sprite_keys(a):
            r = k.get("raster")
            if isinstance(r, str) and re.fullmatch(r"c\d+", r):
                f = int(k["f"])
                st = tm.states(battle, row, f + 2)
                c = int(r[1:])
                if c >= len(st[f]):
                    raise SystemExit("%s %s: %s: the sprite has %d components" % (name, key, r, len(st[f])))
                k["raster"] = st[f][c][0]
    return doc


def dumps(doc):
    """the files' layout: containers open a line each down to a key, which (and any short list) stays on one line"""
    def one(v):
        return json.dumps(v, ensure_ascii=False)

    def go(v, ind):
        s = one(v)
        if len(s) <= 120 or not isinstance(v, (dict, list)) or not v:
            return s
        pad = " " * (ind + 1)
        if isinstance(v, dict):
            items = ["%s%s: %s" % (pad, one(k), go(x, ind + 1)) for k, x in v.items()]
            return "{\n" + ",\n".join(items) + "\n" + " " * ind + "}"
        if all(isinstance(x, dict) and "f" in x for x in v) or all(not isinstance(x, (dict, list)) for x in v):
            items = [pad + one(x) for x in v]  # (a track's keys: one a line)
        else:
            items = [pad + go(x, ind + 1) for x in v]
        return "[\n" + ",\n".join(items) + "\n" + " " * ind + "]"
    return go(doc, 0) + "\n"


def main(argv):
    if not argv or argv[0] not in ("refs", "fmt"):
        print(__doc__)
        return 2
    names = argv[1:] or NAMES
    for name in names:
        path = poses_path(name)
        with open(path, encoding="utf-8") as f:
            doc = json.load(f)
        n = 0
        if argv[0] == "refs":
            tm = Timing(name)
            doc, n = to_refs(name, doc, tm)
        text = dumps(doc)
        with open(path, encoding="utf-8") as f:
            old = f.read()
        if text != old:
            with open(path, "w", encoding="utf-8", newline="\n") as f:
                f.write(text)
            print("%s: %d references written, %d -> %d bytes" % (name, n, len(old.encode()), len(text.encode())))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
