#!/usr/bin/env python3
"""Remake bridge generator: one table answering "what is the remake's equivalent of this GameCube thing?".

Reads (never writes) three kinds of input and writes one runtime table plus a coverage report:
  - the port's committed hand tables (remake_3d_rooms_*.inc, remake_3d_chars*.inc, remake_3d_anims_*.inc,
    remake_3d_objs.inc, remake_3d_fx.inc, remake_tracks_pc.c, remake_music_stems.inc, remake_sfx_pairs_pc.c,
    remake_icons_table.inc, remake_3d_stages.inc; collision keep lists from the colfit branch when present);
  - the remake tables read from the player's own dump ($PAPERCUT_DOCS/remake_tables: never committed);
  - the player's own remake RomFS (MSBT labels, .cam/.csb presence) when --romfs is given;
  - the decomp (rels/, src/, include/) for the GameCube key universe and how often the game uses each key.

Output (both local, never committed: they are derived from the dump):
  --out     remake_bridge.tsv: cat, scope, key, value, extra, conf, uses, source (one row per mapping; universe keys
            with no mapping are rows with conf "none" so the runtime can count and name its misses)
  --report  REMAKE_BRIDGE.md coverage section (between the BRIDGE-COVERAGE markers; the status block above is kept)

Confidence: exact (the remake's own table, or a hand row an owner verified), name (same or derived name),
position (aligned by order / place), guess, noequiv (decided: the remake has none; listed), none (a miss: a defect).

  python -I tools/port/gen_remake_bridge.py [--repo R] [--tables T] [--romfs D] [--out F] [--report F]
"""
import argparse
import collections
import csv
import math
import os
import re
import struct
import subprocess
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import local_paths  # noqa: E402,F401  (this machine's paths: git-ignored local-docs/paths.env)


def rhash(name):
    """a remake name's one-way key ("#h" + FNV-1a 64, port/remake_names.h)"""
    h = 0xCBF29CE484222325
    for c in name.encode("utf-8"):
        h = ((h ^ c) * 0x100000001B3) & 0xFFFFFFFFFFFFFFFF
    return "#h%016x" % h

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, "..", ".."))
# the local, never-committed folder of remake tables and reports ($PAPERCUT_DOCS, else the git-ignored local-docs/)
DOCS = os.environ.get("PAPERCUT_DOCS", os.path.join(REPO, "local-docs"))

CATS = ["room", "stage", "part", "mobj", "actor", "anim", "item", "icon", "effect", "bgm", "se", "flag", "gsw",
        "camera", "collision", "text"]
CONF_RANK = {"exact": 5, "name": 4, "position": 3, "guess": 2, "noequiv": 1, "none": 0}

rows = []          # (cat, scope, key, value, extra, conf, source)
universe = {c: collections.OrderedDict() for c in CATS}   # cat -> {(scope,key): uses}
needroom = {}      # (cat, scope, key) -> the GameCube room that must have a remake room for the key to count (keys)
howto = {}         # cat -> how to close the misses
notes = collections.defaultdict(list)
guesses = collections.defaultdict(list)   # cat -> [(uses, scope, key)] answered only by a guess: still to confirm
joins = []         # --keys: GameCube-side facts the on-device builder joins the remake's tables against

# MODE: "full" = every source (dev); "keys" = the committed layer (GameCube keys + use counts, our own hand rows, GameCube
# join facts) for port/src/common/remake_bridge_keys.inc: no story-flag pairs (made on the player's machine from our
# GameCube-side rules, port/src/common/remake_flag_rules.inc); "p1" = the rows the on-device
# builder (remake_bridge_build_pc.c) makes, from the dump's tables: its acceptance reference (no order/place parts,
# no AngelScript flag alignment, no clip loop/frames)
MODE = "full"


def add(cat, scope, key, value, extra="", conf="exact", source=""):
    if MODE != "keys":   # (the local tables name the remake's things; the committed layer keeps the hand tables' keys)
        value, extra = rname(value), rname(extra)
    rows.append((cat, scope or "", key, value or "", extra or "", conf, source))


_NAMES = None


def rname(s):
    """a committed key ("#h" + 16 hex, port/remake_names.h) as the remake's name again, from this PC's names cache
    (tools/port/remake_names.py --dict: local-docs, never committed); as it is without the cache or a key"""
    global _NAMES
    if not s or "#h" not in s:
        return s
    if _NAMES is None:
        import pickle
        try:
            import remake_names
            _NAMES = {remake_names.key(n): n for n in pickle.load(open(remake_names.CACHE, "rb"))}
        except (ImportError, OSError, EOFError, pickle.UnpicklingError):
            _NAMES = {}
    return re.sub(r"#h[0-9a-f]{16}", lambda m: _NAMES.get(m.group(0), m.group(0)), s)


# --keys reads two lists from this committed file, not from this PC's remake inputs, so the committed layer is the
# same on every machine (--check failed wherever $PAPERCUT_DOCS or $TTYD_REMAKE_ROMFS was missing):
#   icon <TAB> tex1_...   the GameCube icon textures port_icon_compare.csv names (GameCube texture keys: the icon
#                         universe the on-device builder counts)
#   msbt <TAB> #h...      the remake message files' one-way keys (port/remake_names.h), the files the on-device builder
#                         reads its text labels from (remake_bridge_build_pc.c genText); names only, as keys
# --keys --refresh-fixed rewrites it from this PC's inputs (both must be present).
FIXED_KEYS = os.path.join(os.path.dirname(os.path.abspath(__file__)), "remake_bridge_fixed_keys.txt")
_fixed = None


def fixed_keys(kind):
    global _fixed
    if _fixed is None:
        _fixed = collections.defaultdict(list)
        if os.path.exists(FIXED_KEYS):
            with open(FIXED_KEYS, encoding="utf-8") as f:
                for l in f:
                    p = l.rstrip("\r\n").split("\t")
                    if len(p) == 2 and not l.startswith("#"):
                        _fixed[p[0]].append(p[1])
    return _fixed[kind]


fixed_local = {}   # kind -> the list this PC's inputs give (for --refresh-fixed and the drift note)


def need(cat, key, uses, scope="", room=""):
    k = (scope or "", key)
    universe[cat][k] = universe[cat].get(k, 0) + uses
    if room:
        needroom[(cat,) + k] = room


def join(kind, *fields):
    joins.append((kind,) + tuple(str(f) for f in fields))


def remake():
    """1 when this mode reads the remake's tables"""
    return MODE != "keys"


def rd(path, enc="utf-8"):
    with open(path, encoding=enc, errors="replace") as f:
        return f.read()


def rcsv(path):
    with open(path, encoding="utf-8-sig", newline="") as f:
        return list(csv.DictReader(f))


def rtsv(path):
    with open(path, encoding="utf-8", newline="") as f:
        lines = [l for l in f if not l.startswith("#")]
    return list(csv.DictReader(lines, delimiter="\t"))


def strip_comments(s):
    s = re.sub(r"/\*.*?\*/", "", s, flags=re.S)
    return re.sub(r"//[^\n]*", "", s)


def split_args(s):
    out, cur, depth, q = [], "", 0, False
    i = 0
    while i < len(s):
        ch = s[i]
        if q:
            cur += ch
            if ch == "\\":
                cur += s[i + 1]
                i += 1
            elif ch == '"':
                q = False
        elif ch == '"':
            q = True
            cur += ch
        elif ch in "({":
            depth += 1
            cur += ch
        elif ch in ")}":
            depth -= 1
            cur += ch
        elif ch == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
        i += 1
    if cur.strip():
        out.append(cur.strip())
    return out


def unq(a):
    a = a.strip()
    if a in ("nullptr", "NULL", "0"):
        return ""
    m = re.fullmatch(r'"((?:[^"\\]|\\.)*)"(?:\s*"((?:[^"\\]|\\.)*)")*', a)
    if m:
        return "".join(re.findall(r'"((?:[^"\\]|\\.)*)"', a))
    return a


def fnum(a):
    try:
        return float(a.rstrip("f"))
    except ValueError:
        return 0.0


def macro_calls(text, name):
    """every NAME(...) call in text (balanced parens), as argument lists"""
    out = []
    for m in re.finditer(r"\b" + name + r"\(", text):
        i, depth, q = m.end(), 1, False
        j = i
        while j < len(text) and depth:
            ch = text[j]
            if q:
                if ch == "\\":
                    j += 1
                elif ch == '"':
                    q = False
            elif ch == '"':
                q = True
            elif ch == "(":
                depth += 1
            elif ch == ")":
                depth -= 1
            j += 1
        out.append(split_args(text[i:j - 1]))
    return out


# ---------------------------------------------------------------- decomp scan (usage counts)
class Src:
    def __init__(self, repo):
        self.files = {}
        for top in ("rels", "src"):
            for dp, dn, fn in os.walk(os.path.join(repo, top)):
                for f in fn:
                    if f.endswith(".c"):
                        p = os.path.join(dp, f)
                        self.files[os.path.relpath(p, repo).replace("\\", "/")] = rd(p)
        self.all = "\n".join(self.files.values())

    def count(self, regex, exclude=()):
        c = collections.Counter()
        r = re.compile(regex)
        for p, t in self.files.items():
            if any(e in p for e in exclude):
                continue
            for m in r.finditer(t):
                c[m.group(1)] += 1
        return c

    def room_src(self, room):
        base = re.sub(r"_[abc]$", "", room) if room.startswith("rsh_") else room
        return self.files.get("rels/%s/src/%s.c" % (room[:3], base), "")


# ---------------------------------------------------------------- 1. rooms (+ stages)
def gen_rooms(a, src):
    inc = os.path.join(a.repo, "port/src/common")
    rooms_hand = {}
    defs = {}   # array name -> list of items (strings or tuples)
    for f in sorted(os.listdir(inc)):
        if not (f.startswith("remake_3d_rooms_") and f.endswith(".inc")):
            continue
        t = strip_comments(rd(os.path.join(inc, f)))
        p1, _, p2 = t.partition("#else")
        for m in re.finditer(r"static const (?:char\* const|Swap|HideLink) (\w+)\[\] = \{(.*?)\};", p1, re.S):
            defs[m.group(1)] = (m.group(2), f)
        for m in re.finditer(r'\{("[\w]+", "[\w]*", [^{}]*)\},', p2):
            args = split_args(m.group(1))
            if len(args) < 7:
                continue
            rooms_hand[unq(args[0])] = (args, f)

    def items(name):
        if name not in defs:
            return []
        body = defs[name][0]
        if "{" in body:
            return [split_args(x) for x in re.findall(r"\{([^{}]+)\}", body)]
        return [unq(x) for x in split_args(body) if unq(x)]

    noequiv = {}
    ne = os.path.join(a.repo, "tests/port/remake_score/gc_noequiv.txt")
    if os.path.exists(ne):
        for l in rd(ne).splitlines():
            p = l.split(None, 2)
            if len(p) >= 2 and not l.startswith("#"):
                noequiv[(p[0], p[1])] = p[2] if len(p) > 2 else ""
    a.noequiv = noequiv

    audit = rcsv(os.path.join(DOCS, "audit/REMAKE_MAPPING_AUDIT_rooms.csv"))
    mapid = {r["map"]: r for r in rcsv(os.path.join(a.tables, "map/mapid.csv"))} if remake() else {}
    uses = src.count(r'"([a-z]{3}_[0-9]{2}(?:_[abc])?)"')
    room_remake = {}
    a.maybe_rooms = set()   # --keys: rooms the on-device builder maps from MapId (their keys depend on it)
    for r in audit:
        g = r["gc_map"]
        need("room", g, uses.get(g, 0))
        if g in rooms_hand:
            args, f = rooms_hand[g]
            rem = unq(args[1])
            s, tx, ty, tz, ry = (fnum(x) for x in args[2:7])
            room_remake[g] = rem
            if s:
                a.fits[g] = (s, tx, ty, tz, ry)
            add("room", "", g, rem, "%g %g %g %g %g" % (s, tx, ty, tz, ry), "exact" if s else "name", "hand:" + f)
            parts = {"keep": args[7] if len(args) > 7 else "", "swaps": args[8] if len(args) > 8 else "",
                     "hide": args[9] if len(args) > 9 else "", "links": args[10] if len(args) > 10 else "",
                     "claims": args[11] if len(args) > 11 else "", "shows": args[12] if len(args) > 12 else ""}
            a.room_parts[g] = {k: items(v) for k, v in parts.items()}
            a.room_parts[g]["file"] = f
            continue
        base = re.sub(r"_[abc]$", "", g)
        if ("room", g) in noequiv:
            add("room", "", g, "", noequiv[("room", g)], "noequiv", "gc_noequiv.txt")
        elif base in mapid:
            fm = mapid[base]["field_model"] or base
            room_remake[g] = fm
            add("room", "", g, fm, "", "name", "table:mapid.csv")
        elif not remake():
            room_remake[g] = ""
            a.maybe_rooms.add(g)
    a.room_remake = room_remake
    howto["room"] = ("rooms without a fitted transform (conf name): fit with TTYD_REMAKE_MAP_BOTH/FIT; "
                     "rooms with no row: add the area row or a gc_noequiv line with the reason")

    # battle stages
    st = os.path.join(inc, "remake_3d_stages.inc")
    if os.path.exists(st):
        for m in re.finditer(r'REMAKE_STAGE\("(\w+)", (\d+), "([^:"]+):([^"]*)", "(\w+)", "(\w+)"\)', rd(st)):
            add("stage", m.group(1), m.group(3), "%s_%s" % (m.group(5), m.group(6)), m.group(4), "exact",
                "hand:remake_3d_stages.inc")
    for r in (rcsv(os.path.join(a.tables, "other/battle_stages.csv")) if remake() else []):
        gc = r["gc_path"].lstrip("/")
        need("stage", gc, 1, r["area"])
        add("stage", r["area"], gc, r["remake_stage"], "", "exact", "table:battle_stages.csv")
    # the areas whose battle stage tables (data/battle/dispos/<area>) the builder reads: the GameCube's areas
    for ar in sorted({r["gc_map"][:3] for r in audit} | {"bti"}):
        join("area", ar)
    howto["stage"] = "remake btlstage_tbl comment pairing; tik stg_00_3 open (GAME_DATA.md 'other')"


# ---------------------------------------------------------------- 2. parts + MOBJ kinds
EVT_BLOCK = re.compile(r"EVT_BEGIN\((\w+)\)(.*?)EVT_END\(\)", re.S)
MAPOBJ = re.compile(r'CALL\((evt_mapobj_\w+|evt_hit_\w+)\s*,([^;]*?)\)\s*$', re.M)


def gc_parts(text):
    """(evt name, [(call, part)]) in order"""
    out = []
    for m in EVT_BLOCK.finditer(text):
        lst = []
        for c in MAPOBJ.finditer(m.group(2)):
            args = c.group(2)
            if c.group(1) == "evt_mapobj_set_offscreen":
                # (flag, part, buffer): the last STRING is the off-screen buffer's name ("offscreen", "ofs"),
                # never a part; a part passed by variable leaves nothing to record
                parts = [x.strip() for x in args.split(",")]
                args = parts[2] if len(parts) > 2 else ""
            for s in re.findall(r'STRING\("([^"]+)"\)', args)[:1]:
                lst.append((c.group(1), s))
        out.append((m.group(1), lst))
    return out


_HAND_PARTS = None


def hand_part_pairs(a):
    """tests/port/remake_score/part_pairs/<area>.tsv: our own hand pairs, one file per area (parts writers):
    room <TAB> GameCube part <TAB> rec:<record> | bone:<bone> | @room | @hidden | noequiv <TAB> reason.
    -> {room: [(part, value, reason, source)]}"""
    global _HAND_PARTS
    if _HAND_PARTS is None:
        _HAND_PARTS = collections.defaultdict(list)
        d = os.path.join(a.repo, "tests/port/remake_score/part_pairs")
        for f in sorted(os.listdir(d)) if os.path.isdir(d) else []:
            if not f.endswith(".tsv"):
                continue
            for n, line in enumerate(open(os.path.join(d, f), encoding="utf-8"), 1):
                line = line.rstrip("\r\n")
                if not line or line.startswith("#"):
                    continue
                p = line.split("\t")
                ok = len(p) >= 3 and (p[2] in ("@room", "@hidden", "noequiv") or p[2].startswith(("rec:", "bone:")))
                if not ok or (p[2] == "noequiv" and (len(p) < 4 or not p[3].strip())):
                    sys.exit("part_pairs/%s:%d: want room, part, rec:|bone:|@room|@hidden|noequiv, reason "
                             "(noequiv needs one)" % (f, n))
                _HAND_PARTS[p[0]].append((p[1], p[2], p[3] if len(p) > 3 else "", "hand:part_pairs/" + f))
    return _HAND_PARTS


def gen_parts(a, src):
    cond = collections.defaultdict(list)   # (room, func) -> [record]
    cpath = os.path.join(a.tables, "map/conditions/conditions.csv")
    if MODE == "full" and os.path.exists(cpath):   # order alignment needs the AngelScript reader (P3)
        for r in rcsv(cpath):
            if r["target"].startswith("mobj:") or r["target"].startswith("aobj:"):
                fn = r["func"].split("::")[-1]
                lst = cond[(r["room"], fn)]
                rec = r["target"].split(":", 1)[1]
                if not lst or lst[-1] != rec:
                    lst.append(rec)
    mobj_state = {}
    for r in (rcsv(os.path.join(a.tables, "map/mobj.csv")) if MODE == "full" else []):
        mobj_state[(r["room"], r["name"])] = (r.get("model", ""), r.get("state", ""))
    for g, rem in sorted(a.room_remake.items()):
        dep = g if g in a.maybe_rooms else ""
        text = src.room_src(g)
        used = collections.Counter(s for _, l in gc_parts(text) for c, s in l if c.startswith("evt_mapobj"))
        for _, l in gc_parts(text):
            for c, s in l:
                if c.startswith("evt_hit"):
                    need("collision", s, 1, g, dep)
        rp = a.room_parts.get(g, {})
        src_f = "hand:" + rp.get("file", "")
        for p in rp.get("keep", []):
            used.setdefault(p, 0)
        for s in rp.get("swaps", []):
            used.setdefault(unq(s[0]), 0)
        links = {}
        for l in rp.get("links", []):
            if len(l) >= 2:
                links.setdefault(unq(l[0]).lstrip("!"), unq(l[1]))
                used.setdefault(unq(l[0]).lstrip("!"), 0)
        for p, n in used.items():
            if p.startswith("@"):
                continue
            need("part", p, n, g, dep)
        for s in rp.get("swaps", []):
            part, model = unq(s[0]), unq(s[1])
            extra = " ".join(x.rstrip("f") for x in s[2:]) if len(s) > 2 else ""
            add("part", g, part, model or "@hidden", extra, "exact", src_f)
        for p, b in links.items():
            add("part", g, p, "bone:" + b, "", "exact", src_f)
        for p, val, why, f in hand_part_pairs(a).get(g, []):
            if val == "noequiv":
                add("part", g, p, "", why, "noequiv", f)
            else:
                add("part", g, p, val, why, "exact", f)
        # order alignment: the remake keeps the GameCube evt names (gor_01::nancy_init = EVT nancy_init)
        for fn, lst in gc_parts(text):
            gl = []
            for c, p in lst:
                if c.startswith("evt_mapobj") and p not in gl:
                    gl.append(p)
            rl = cond.get((rem, fn)) or cond.get((g, fn)) or []
            if gl and len(gl) == len(rl):
                for p, rec in zip(gl, rl):
                    model, state = mobj_state.get((rem, rec), ("", ""))
                    add("part", g, p, "rec:" + rec, ("state=" + state) if state else "", "guess",
                        "align:%s::%s" % (rem, fn))
    howto["part"] = ("parts no placed record stands near: the room mesh's own bones by place (field bfres bone bounds, "
                     "audit/remake_tools/rmroom.py) in the bridge generator; doors: mapping's MapLink door rule at run "
                     "time (portRemake3dBeroDoorParts); room chunks (>300 units wide) stay with the room mesh; "
                     "script-only states: mapping's remake_3d_states.inc")

    # MOBJ kinds
    uses = src.count(r'"(MOBJ_\w+)"')
    for k, n in uses.items():
        need("mobj", k, n)
    t = strip_comments(rd(os.path.join(a.repo, "port/src/common/remake_3d_objs.inc")))
    p2 = t.split("REMAKE_OBJ_PASS == 2", 1)[1].split("REMAKE_OBJ_PASS == 3", 1)[0]
    for kind in ("ROW", "STILL", "IN", "STILL_IN"):
        for args in macro_calls(p2, "REMAKE_OBJ_" + kind):
            gc, model = unq(args[0]), unq(args[1])
            if kind in ("ROW", "STILL"):
                model = "mobj/common/" + model
            else:
                model = "mobj/" + model
            alias = args[2] if kind in ("ROW", "IN") and len(args) > 3 else ""
            add("mobj", "", gc, model, ("aliases=" + alias) if alias else "", "exact", "hand:remake_3d_objs.inc")
    # decided: MOBJ_ names with no remake model (gc_noequiv.txt "mobj" lines; remake_3d_objs.inc's header says why)
    for (kind, name), why in a.noequiv.items():
        if kind == "mobj":
            add("mobj", "", name, "", why, "noequiv", "gc_noequiv.txt")
    howto["mobj"] = "MOBJ kinds with no row: remake_tables/actors/models_mobj.json by kind"


# ---------------------------------------------------------------- 2b. parts by place (GameCube joints vs remake records)
def _mul(x, y):
    return [[sum(x[i][k] * y[k][j] for k in range(4)) for j in range(4)] for i in range(4)]


def _rot(ax, deg):
    r = math.radians(deg)
    c, s = math.cos(r), math.sin(r)
    if ax == "x":
        return [[1, 0, 0, 0], [0, c, -s, 0], [0, s, c, 0], [0, 0, 0, 1]]
    if ax == "y":
        return [[c, 0, s, 0], [0, 1, 0, 0], [-s, 0, c, 0], [0, 0, 0, 1]]
    return [[c, -s, 0, 0], [s, c, 0, 0], [0, 0, 1, 0], [0, 0, 0, 1]]


def gc_joints(d):
    """m/<room>/d: {joint name: (world bbox min, max) or None} in GameCube game units (the map is drawn x10)"""
    fsz, dsz, nrel, ntab, ntab2 = struct.unpack_from(">5I", d, 0)
    base = 0x20
    tabs = base + dsz + nrel * 4
    strs = tabs + (ntab + ntab2) * 8
    tables = {}
    for i in range(ntab + ntab2):
        off, no = struct.unpack_from(">II", d, tabs + i * 8)
        e = d.index(b"\0", strs + no)
        tables[d[strs + no:e].decode("latin-1")] = off
    p = lambda o: struct.unpack_from(">I", d, base + o)[0]

    def s(o):
        if not o:
            return ""
        e = d.index(b"\0", base + o)
        return d[base + o:e].decode("shift_jis", "replace")
    out = {}

    def walk(j, M, one=False):
        while j:
            name = s(p(j))
            sc = struct.unpack_from(">3f", d, base + j + 0x18)
            r = struct.unpack_from(">3f", d, base + j + 0x24)
            t = struct.unpack_from(">3f", d, base + j + 0x30)
            bmin = struct.unpack_from(">3f", d, base + j + 0x3C)
            bmax = struct.unpack_from(">3f", d, base + j + 0x48)
            parts = struct.unpack_from(">i", d, base + j + 0x5C)[0]
            T = [[1, 0, 0, t[0]], [0, 1, 0, t[1]], [0, 0, 1, t[2]], [0, 0, 0, 1]]
            S = [[sc[0], 0, 0, 0], [0, sc[1], 0, 0], [0, 0, sc[2], 0], [0, 0, 0, 1]]
            W = _mul(M, _mul(_mul(_mul(_mul(T, _rot("z", r[2])), _rot("y", r[1])), _rot("x", r[0])), S))
            wb = None
            if parts:
                xs = [[W[i][0] * cx + W[i][1] * cy + W[i][2] * cz + W[i][3] for i in range(3)]
                      for cx in (bmin[0], bmax[0]) for cy in (bmin[1], bmax[1]) for cz in (bmin[2], bmax[2])]
                wb = ([min(v[i] for v in xs) for i in range(3)], [max(v[i] for v in xs) for i in range(3)])
            out.setdefault(name, (wb, (W[0][3], W[1][3], W[2][3])))
            c = p(j + 0xC)
            if c:
                walk(c, W)
            if one:
                return
            j = p(j + 0x10)

    def find(j, want):
        while j:
            if s(p(j)) == want:
                return j
            c = p(j + 0xC)
            if c:
                r = find(c, want)
                if r:
                    return r
            j = p(j + 0x10)
        return 0
    info = tables["information"]
    S10 = [[10, 0, 0, 0], [0, 10, 0, 0], [0, 0, 10, 0], [0, 0, 0, 1]]
    for rn in (s(p(info + 8)), s(p(info + 12))):
        walk(find(p(info + 4), rn), S10, True)
    return out


def gen_place(a):
    if MODE != "full":
        return   # pairing by place runs per room at load on device (P2)
    if not a.iso:
        notes["part"].append("no --iso: GameCube joints not read, no pairing by place")
        return
    sys.path.insert(0, HERE)
    from gcdisc import Disc
    disc = Disc(a.iso)
    recs = collections.defaultdict(list)   # remake room -> [(name, model, x, y, z)]
    for f in ("map/mobj.csv", "map/aobj.csv"):
        for r in rcsv(os.path.join(a.tables, f)):
            if r.get("attach"):
                continue   # locator-relative: no world place in the table
            try:
                recs[r["room"]].append((r["name"], r["model"], float(r["pos_x"]), float(r["pos_y"]),
                                        float(r["pos_z"])))
            except ValueError:
                pass
    have = {(s, k) for c, s, k, v, e, conf, srcn in rows if c == "part"}
    paired = 0
    for g, fit in sorted(a.fits.items()):
        rem = a.room_remake.get(g, g)
        want = [k for (s, k) in universe["part"] if s == g and (g, k) not in have]
        if not want or not recs.get(rem):
            continue
        try:
            js = gc_joints(disc.read("m/%s/d" % g))
        except Exception:   # a room the disc names differently: no pairing
            continue
        sc, tx, ty, tz, ry = fit
        ca, sa = math.cos(math.radians(ry)), math.sin(math.radians(ry))
        cand = []
        for name, model, x, y, z in recs[rem]:
            X, Z = x * sc, z * sc   # remake -> GameCube (as remake_bridge_pc.c's RoomToGc)
            cand.append((name, model, tx + ca * X + sa * Z, ty + y * sc, tz - sa * X + ca * Z))
        for k in want:
            j = js.get(k)
            if j is None:
                continue
            wb, pos = j
            if wb:
                lo, hi = wb
                cx, cy, cz = [(lo[i] + hi[i]) / 2 for i in range(3)]
                half = max(hi[0] - lo[0], hi[2] - lo[2]) / 2
            else:
                cx, cy, cz = pos
                half = 0.0
            if half > 150.0:
                continue   # a room chunk (backdrop, sea, whole floor), not one object: no single record stands for it
            best = None
            for name, model, x, y, z in cand:
                dxz = math.hypot(x - cx, z - cz)
                if dxz <= 20.0 and abs(y - cy) <= max(40.0, half):
                    if best is None or dxz < best[0]:
                        best = (dxz, name, model)
            if best:
                add("part", g, k, "rec:" + best[1], "model=%s dist=%.0f" % (best[2], best[0]), "position",
                    "place:m/%s/d" % g)
                paired += 1
    notes["part"].append("paired by place: %d (GC joint bbox centre vs data_Mobj/Aobj positions through the fit; "
                         "locator-attached records skipped)" % paired)


# ---------------------------------------------------------------- 3. actors + 4. anims
def gen_actors(a, src):
    inc = os.path.join(a.repo, "port/src/common")
    arrays = {}   # alias array -> inc file
    texts = {}
    for f in sorted(os.listdir(inc)):
        if f.startswith("remake_3d_chars") or f in ("remake_3d_paper.inc", "remake_3d_objs.inc"):
            texts[f] = rd(os.path.join(inc, f))
    for f, t in texts.items():
        for m in re.finditer(r'static const AnimAlias (\w+)\[\] = \{[^\n]*\n\s*#include "(remake_3d_anims[^"]*\.inc)"', t):
            arrays[m.group(1)] = m.group(2)
    # hand rows
    charrows = []   # (gc, model, back, anims array, fit, flags, prefix, tex, also, file)
    for f, t in texts.items():
        t2 = strip_comments(t).replace("\\\n", "\n")
        for mac, form in (("REMAKE_CHAR", "c"), ("REMAKE_CHAR_BACK", "b"), ("REMAKE_CHAR_AS", "as"),
                          ("REMAKE_CHAR_PRE", "pre"), ("REMAKE_CHAR_PRE_BACK", "preb"), ("REMAKE_PAPER_ROW", "paper")):
            for args in macro_calls(t2, mac):
                if not args or not args[0].startswith('"'):
                    continue   # the #define itself
                gc = unq(args[0])
                if form == "c":
                    charrows.append((gc, "character/pera/" + unq(args[1]), "", args[2], args[3], "", "", "", f))
                elif form == "b":
                    charrows.append((gc, "character/pera/" + unq(args[1]), "character/pera/" + unq(args[2]), args[3],
                                     args[4], "", "", "", f))
                elif form == "as":
                    back = unq(args[2].replace("REMAKE_PC(", "").rstrip(")"))
                    charrows.append((gc, "character/pera/" + unq(args[1]), ("character/pera/" + back) if back else "",
                                     args[3], args[4], "", "", unq(args[5]), f))
                elif form == "pre":
                    charrows.append((gc, "character/pera/" + unq(args[2]), "", args[3], args[4], unq(args[1]), "",
                                     "", f))
                elif form == "preb":
                    charrows.append((gc, "character/pera/" + unq(args[2]), "character/pera/" + unq(args[3]), args[4],
                                     args[5], unq(args[1]), "", "", f))
                elif form == "paper":
                    charrows.append((gc, "character/pera/" + unq(args[1]), "", args[2], "1.3", "", unq(args[3]), "", f))
        for args in macro_calls(t2, "REMAKE_DOT_ROWS"):
            if args and args[0].isdigit():
                for k in ("Z", "W", "R"):
                    code = unq(args[1])  # (a plain code's model name is the remake's: kept as its key, as the rest)
                    dot = code + "_Dot" if code.startswith("#h") or MODE != "keys" else rhash(code + "_Dot")
                    charrows.append(("d_mario", "character/pera/" + dot, "", "kAnimsDot", "1.0",
                                     "%s_%s" % (k, args[0]), "", "", f))
        # plain initialisers {"gc", REMAKE_PC("X") | "path", back, sizeOf, h, fit, flags, REMAKE_ANIMS(a)|REMAKE_NO_ANIMS, ...}
        for m in re.finditer(r'\{("[#\w]+", (?:REMAKE_PC\("[#\w]+"\)|"[#\w/.]+"), [^{}\n]*?(?:REMAKE_ANIMS\(\w+\)|REMAKE_NO_ANIMS|anims)[^{}\n]*)\}', t2):
            args = split_args(m.group(1))
            if len(args) < 8:
                continue

            def pc(x):
                x = x.strip()
                mm = re.match(r'REMAKE_PC\("([#\w]+)"\)', x)
                return "character/pera/" + mm.group(1) if mm else unq(x)
            am = re.match(r"REMAKE_ANIMS\((\w+)\)", args[7])
            charrows.append((unq(args[0]), pc(args[1]), pc(args[2]), am.group(1) if am else "", args[5], "",
                             unq(args[11]) if len(args) > 11 else "", unq(args[9]) if len(args) > 9 else "", f))
    objs = strip_comments(texts.get("remake_3d_objs.inc", ""))
    if "REMAKE_OBJ_PASS == 2" in objs:
        p2 = objs.split("REMAKE_OBJ_PASS == 2", 1)[1].split("REMAKE_OBJ_PASS == 3", 1)[0]
        for kind in ("ROW", "STILL", "IN", "STILL_IN"):
            for args in macro_calls(p2, "REMAKE_OBJ_" + kind):
                if args and args[0].startswith('"'):
                    path = ("mobj/common/" if kind in ("ROW", "STILL") else "mobj/") + unq(args[1])
                    charrows.append((unq(args[0]), path, "", args[2] if kind in ("ROW", "IN") and len(args) > 3 else "",
                                     args[-1], "", "", "", "remake_3d_objs.inc"))
    for args in macro_calls(strip_comments(texts.get("remake_3d_chars_c3.inc", "")), "REMAKE_OBJ"):
        if args and args[0].startswith('"'):
            charrows.append((unq(args[0]), unq(args[1]), "", "", args[2], "", "", "", "remake_3d_chars_c3.inc"))

    # universe: GameCube model files
    gcset = set()
    npcd = rd(os.path.join(a.repo, "src/data/npc_data.c"))
    tribes = set()
    for m in re.finditer(r'^\s*\{"([^"]*)", "([a-z]_[a-z0-9_-]+)"', npcd, re.M):
        if "-" not in m.group(2):
            gcset.add(m.group(2))
        if m.group(1) not in tribes:   # the remake's character_npc names its tribes by the same JP name
            tribes.add(m.group(1))
            join("tribe", m.group(1), m.group(2))
    parts = set()
    for m in re.finditer(r'\{(\d+), "(btl_un_\w+)", "(\w+)",', src.all):
        gcset.add(m.group(3))
        if (m.group(2), m.group(1)) not in parts:   # the remake's BattleUnitParts keep the unit name + part number
            parts.add((m.group(2), m.group(1)))
            join("unitpart", m.group(2), m.group(1), m.group(3))
    pd = os.path.join(a.repo, "src/data/party_data.c")
    if os.path.exists(pd):
        gcset.update(re.findall(r'\{"(c_\w+)",', rd(pd)))
    gcset.update(["a_mario", "a_mario_r", "e_mario", "b_mario"])
    uses = src.count(r'"([abcdep]_[a-z0-9_]+)"')
    for g in sorted(gcset):
        need("actor", g, uses.get(g, 0))
    seen = set()
    a.actor_anims = collections.defaultdict(list)   # alias array -> [gc models]
    for gc, model, back, anims, fit, prefix, tex, also, f in charrows:
        scope = prefix
        extra = "back=%s fit=%s%s%s" % (back, fnum(fit) if fit else "", (" tex=" + tex) if tex else "",
                                        (" also=" + also) if also else "")
        add("actor", scope, gc, model, extra, "exact", "hand:" + f)
        seen.add(gc)
        if anims:
            a.actor_anims[anims].append((gc, model))
    for r in (rcsv(os.path.join(a.tables, "actors/npc_actors.csv")) if remake() else []):
        g = r["gc_model"]
        if g and g not in seen and r["remake_front"]:
            add("actor", "", g, "character/pera/" + r["remake_front"].split()[0],
                "back=" + (("character/pera/" + r["remake_back"]) if r["remake_back"] else ""), "name",
                "table:npc_actors.csv")
            seen.add(g)
    for r in (rcsv(os.path.join(a.tables, "actors/battle_parts.csv")) if remake() else []):
        g = r["gc_model"] or r["model_key"]
        if g and g not in seen and r["remake_front"]:
            add("actor", "", g, "character/pera/" + r["remake_front"].split()[0], "", "name", "table:battle_parts.csv")
            seen.add(g)
    for (kind, name), why in a.noequiv.items():
        if kind == "char" and name not in seen:
            add("actor", "", name, "", why, "noequiv", "gc_noequiv.txt")
    howto["actor"] = ("GameCube files with no row: remake_tables/actors/models_index.csv by code, or the "
                      "chars packets; files used only by unused/debug tribes go to gc_noequiv.txt")

    # anims
    clips = {}
    ct = os.path.join(a.tables, "anim_clips.tsv")
    if MODE == "full" and os.path.exists(ct):   # loop/frames: the anim system reads them from the model on device
        for r in rtsv(ct):
            clips[(r["model"], r["clip"])] = (r["loop"], r["frames"])
    # the remake's own alias lists, by the model file they belong to: (file, GC anim) -> clips. A hand row that only
    # repeats one of them for every model using it is a copy of the remake's data: not committed; the builder makes
    # it from the player's files (the per-file rows below)
    mal = os.path.join(a.tables, "actors/model_anim_aliases.csv")
    gcanim = re.compile(r"^[A-Z][A-Z0-9]*_[A-Z0-9]+(?:_[A-Za-z0-9]+)*$")
    byfile = collections.defaultdict(list)   # (file, from) -> [(to, family)]
    if os.path.exists(mal):
        for r in rcsv(mal):
            if gcanim.match(r["from"]) and (r["to"], r["family"]) not in byfile[(r["file"], r["from"])]:
                byfile[(r["file"], r["from"])].append((r["to"], r["family"]))

    def copied(users, gcn, rem):
        return bool(users) and all(rem in [t for t, fam in byfile.get((model.rsplit("/", 1)[-1], gcn), [])]
                                   for gc, model in users)
    dropped = 0
    for arr, f in arrays.items():
        users = a.actor_anims.get(arr, [])
        if users:
            join("animusers", arr, " ".join(gc for gc, model in users))
        p = os.path.join(inc, f)
        if not os.path.exists(p):
            continue
        for m in re.finditer(r'^\{"([^"]+)", "([^"]+)"\},?\s*(/\*.*?\*/)?', rd(p), re.M):
            gcn, rem, cm = m.group(1), m.group(2), m.group(3) or ""
            battle = gcn.endswith("@b")
            gcn = gcn[:-2] if battle else gcn
            conf = "guess" if "?" in cm else "exact"
            if MODE != "full" and not battle and conf == "exact" and copied(users, gcn, rem):
                dropped += 1
                continue
            if MODE == "keys" and users:   # one row per alias; the builder copies it to each user model
                add("anim", "@" + arr, gcn, rem, "battle" if battle else "", conf, "hand:" + f)
                continue
            for gc, model in (users or [("", "")]):
                lp = clips.get((model.replace("character/", ""), rem))
                extra = ("battle " if battle else "") + (("loop=%s frames=%s" % lp) if lp else "")
                add("anim", gc, gcn, rem, extra.strip(), conf, "hand:" + f)
    if dropped:
        notes["anim"].append("hand rows that repeat the remake's own aliases (left to the per-file rows): %d" % dropped)
    # per GameCube model: the remake's aliases of its remake file (every actor row's model file)
    if remake():
        seen_fa = set()
        perfile = collections.defaultdict(list)
        for (file, fr), tos in byfile.items():
            perfile[file].append((fr, tos))
        for c, s, k, v, e, conf, srcn in list(rows):
            if c != "actor" or not v:
                continue
            file = v.rsplit("/", 1)[-1]
            for fr, tos in perfile.get(file, []):
                for to, fam in tos:
                    if (k, fr, to) not in seen_fa:
                        seen_fa.add((k, fr, to))
                        add("anim", k, fr, to, "remake:%s/%s" % (fam, file), "exact", "table:model_anim_aliases.csv:file")
    # the remake's own alias lists: GameCube anim name -> clip, keyed by the remake model key
    if remake() and os.path.exists(mal):
        done = set()
        for r in rcsv(mal):
            fr = r["from"]
            if gcanim.match(fr) and (fr, r["to"]) not in done:
                done.add((fr, r["to"]))
                add("anim", "", fr, r["to"], "remake:%s/%s" % (r["family"], r["file"]), "exact",
                    "table:model_anim_aliases.csv")
    # universe: anim names the game names (npc tribe anims, battle pose tables, script strings) for known codes
    codes = set()
    for arr, f in arrays.items():
        for m in re.finditer(r'^\{"([A-Z][A-Z0-9]*)_', rd(os.path.join(inc, f)), re.M):
            codes.add(m.group(1))
    codes |= set(re.findall(r'"([A-Z][A-Z0-9]*)_[A-Z]_\d', npcd))
    au = src.count(r'"([A-Z][A-Z0-9]{0,7}_[A-Z0-9]{1,3}(?:_[A-Za-z0-9]{1,4})?)"')
    bad = ("SFX", "BGM", "GSWF", "GSW", "ITEM", "EVT", "BTL", "ENV", "MOBJ", "STG", "MSG", "SE", "ICON", "TOU", "SND")
    for n, c in au.items():
        pre = n.split("_", 1)[0]
        if pre in codes and pre not in bad:
            need("anim", n, c)
    # the rest: remake_3d.cpp's stand-in (kindStandIn + pickAnimFor, anim #7): the letter after the first '_' picks
    # the kind; the caller still checks the clip is in its model (else N_WaitA1, then C1). conf guess: a defect to
    # close with an explicit row (to do)
    have = {k for c, s, k, v, e, conf, srcn in rows if c == "anim"}
    kinds = {"W": "#h83f8958fca94a795", "R": "#h7e2726eb49dfb9fd", "J": "N_JumpA1", "H": "#hfe9e1404c0ac6500",
             "D": "#h4beebfd0860d9b79", "I": "#h6d2446296d90eb43", "N": "#h7bffb49cf9be6499"}   # (clips: add() names them)
    for (s, k) in (list(universe["anim"]) if remake() else []):   # (on device: after the alias rows)
        if k not in have:
            letter = k.split("_", 1)[1][:1] if "_" in k else ""
            add("anim", "", k, kinds.get(letter, "N_WaitA1"), "stand-in by kind; else N_WaitA1, then C1", "guess",
                "rule:kindStandIn")
    howto["anim"] = ("anims answered by the stand-in rule (conf guess) and any left: explicit rows in the anims .inc "
                     "(to do); blend: the scripts' cross-fade 30 / chara 4")


# ---------------------------------------------------------------- 5. items + icons
def us_branch(text):
    """text with only the US build's #if branches (VERSION tests; other conditions taken as true)"""
    stack, keep = [], []
    ev = lambda c: not ("VERSION <= VERSION_DEMO_JP" in c or "VERSION < VERSION_US" in c)
    for l in text.split("\n"):
        s = l.strip()
        if s.startswith("#if"):
            v = ev(s)
            stack.append([v, v])
        elif s.startswith("#elif"):
            top = stack[-1]
            v = (not top[1]) and ev(s)
            top[0], top[1] = v, top[1] or v
        elif s.startswith("#else"):
            stack[-1][0] = not stack[-1][1]
        elif s.startswith("#endif"):
            stack.pop()
        elif all(x[0] for x in stack):
            keep.append(l)
    return "\n".join(keep)


def gen_items(a, src):
    body = us_branch(rd(os.path.join(a.repo, "src/data/item_data.c")))
    body = body.split("itemDataTable[ITEM_TABLE_LENGTH] = {", 1)[1]
    a.gc_item_jp = [m.group(1) for m in re.finditer(r'^\s*\{"([^"]*)", "[^"]*"', body, re.M)]
    ph = rd(os.path.join(a.repo, "include/mario/mario_pouch.h"))
    body = ph.split("typedef enum ItemType", 1)[1].split("}", 1)[0]
    names, idx = [], 0
    for m in re.finditer(r"^\s*(ITEM_\w+)\s*(?:=\s*(0x[0-9A-Fa-f]+|\d+))?\s*,", body, re.M):
        if m.group(2):
            idx = int(m.group(2), 0)
        names.append((idx, m.group(1)))
        idx += 1
    uses = src.count(r"\b(ITEM_[A-Z0-9_]+)\b")
    byidx = {}
    for i, n in names:
        byidx[i] = n
        if n not in ("ITEM_NULL",) and not n.endswith(("_MAX", "_COUNT", "_START", "_END", "_BEGIN", "_MIN")):
            need("item", n, uses.get(n, 0))
    for i, n in names:   # the remake's items join by the GameCube item table's JP name (US table)
        if i < len(a.gc_item_jp):
            join("item", n, a.gc_item_jp[i])
    for r in (rcsv(os.path.join(a.tables, "items/items.csv")) if remake() else []):
        if r["gc_id"]:
            n = byidx.get(int(r["gc_id"]))
            if n:
                add("item", "", n, r["id"], "icon=%s model=%s" % (r["icon_tex"], r["model_files"].split()[0]),
                    "exact", "table:items.csv")
    t = os.path.join(a.repo, "port/settings/hd/remake_icons_table.inc")
    for m in re.finditer(r'^\{"(tex1_[^"]+)", "([^"]*)", "([^"]*)", (\d)\},', rd(t), re.M):
        need("icon", m.group(1), 1)
        if m.group(2):
            add("icon", "", m.group(1), m.group(2), "items=" + m.group(3).replace(" ", ""), "exact",
                "hand:remake_icons_table.inc")
        for it in m.group(3).replace(" ", "").split(","):   # per-item picks: the remake item "in_<item>"'s icon
            if it:
                join("icon", m.group(1), it, m.group(2))
    pc = os.path.join(a.tables, "items/port_icon_compare.csv")
    if os.path.exists(pc):
        fixed_local["icon"] = list(collections.OrderedDict.fromkeys(r["gc_tex"] for r in rcsv(pc)))
    if MODE == "keys":
        for k in fixed_keys("icon"):
            need("icon", k, 0)   # (GameCube texture keys: committed)
    elif os.path.exists(pc):
        for r in rcsv(pc):
            need("icon", r["gc_tex"], 0)   # (GameCube texture keys: committed)
            if remake() and r["status"] == "DIFF" and r["remake_table_icon"]:
                add("icon", r["item"], r["gc_tex"], r["remake_table_icon"], "per-item pick", "exact",
                    "table:port_icon_compare.csv")
    # our hand answers for GC items items.csv gives no gc_id to (the extra key ids, renamed items, unused ones):
    # tests/port/remake_score/item_pairs.tsv  gc <TAB> remake item | noequiv <TAB> high|medium|guess <TAB> reason
    ip = os.path.join(a.repo, "tests/port/remake_score/item_pairs.tsv")
    if os.path.exists(ip):
        for l in rd(ip).splitlines():
            p = l.split("\t")
            if len(p) < 4 or l.startswith("#"):
                continue
            if p[1] == "noequiv":
                add("item", "", p[0], "", p[3], "noequiv", "hand:item_pairs.tsv")
            else:
                add("item", "", p[0], p[1], p[3], {"high": "exact", "medium": "position"}.get(p[2], "guess"),
                    "hand:item_pairs.tsv")
    howto["item"] = "remake-only items need no key; GC items with no gc_id join: items.csv by JP name (game data)"
    howto["icon"] = ("GC icon textures with no remake icon: per-item pick from items.csv icon_tex (2D owner); "
                     "pictures the remake does not draw go to gc_noequiv.txt")


# ---------------------------------------------------------------- 6. effects
def gen_effects(a, src):
    ents = set()
    for p, t in src.files.items():
        if p.startswith("src/effect/") or p.endswith("battle_status_effect.c"):
            ents.update(re.findall(r"^[A-Za-z_]+\* *(eff[A-Za-z0-9]+Entry)\(", t, re.M))
    direct = src.count(r"\b(eff[A-Z][A-Za-z0-9]*Entry)\b")
    ee = src.files.get("src/event/evt_eff.c", "")
    idmap = dict(re.findall(r"case (\d+):\s*\n\s*entry = (eff\w+Entry)\(", ee))
    ed = src.files.get("src/driver/effdrv.c", "")
    name2id = {n: i for i, n in re.findall(r'^\s*\{ *(\d+), *"([a-z0-9_]+)", *"', ed, re.M)}
    script = src.count(r'CALL\(evt_eff, *[^,]*, *STRING\("([a-z0-9_]+)"\)')
    for e in sorted(ents):
        need("effect", e, max(0, direct.get(e, 0) - 1))
    for n, c in script.items():
        e = idmap.get(name2id.get(n, ""), "")
        if e:
            need("effect", e, c)
    t = rd(os.path.join(a.repo, "port/src/common/remake_3d_fx.inc"))
    conf_of = {"FX_SURE": "exact", "FX_LIKELY": "name", "FX_SCRIPT": "name", "FX_GUESS": "guess",
               "FX_UNREACH": "noequiv", "FX_PORTONLY": "noequiv"}
    general = {}
    for mac in ("REMAKE_FX", "REMAKE_FX_MODEL", "REMAKE_FX_NONE", "REMAKE_FX_PROP", "REMAKE_FX_BACKDROP",
                "REMAKE_FX_HIDE"):
        for args in macro_calls(re.sub(r"//[^\n]*", "", t), mac):
            if not args or not args[0].startswith('"'):
                continue
            e, typ = unq(args[0]), args[1]
            if mac == "REMAKE_FX":
                where, area, val, how = args[2], unq(args[3]), "%s:%s" % (unq(args[4]), unq(args[5])), args[6]
            elif mac == "REMAKE_FX_MODEL":
                where, area, val, how = args[2], "", "model:" + unq(args[3]), args[4]
            elif mac == "REMAKE_FX_NONE":
                where, area, val, how = "FX_ANY", "", "", "NONE"
            elif mac == "REMAKE_FX_PROP":
                where, area, val, how = args[2], unq(args[3]), "prop:%s#%s" % (unq(args[4]), unq(args[6])), args[7]
            elif mac == "REMAKE_FX_BACKDROP":
                where, area, val, how = args[2], unq(args[3]), "backdrop:%s#%s" % (unq(args[4]), unq(args[6])), args[7]
            else:
                where, area, val, how = args[2], unq(args[3]), "@hide", args[4]
            conf = "noequiv" if how == "NONE" else conf_of.get(how.strip(), "guess")
            extra = unq(args[2]) if how == "NONE" else ""
            scope = "%s|%s|%s" % (typ.strip(), where.replace("FX_", "").lower(), area)
            add("effect", scope, e, val, extra or how.replace("FX_", "").lower(), conf, "hand:remake_3d_fx.inc")
            if e not in general or (typ.strip() == "-1" and not area):
                general[e] = (val, how, conf)
    for e, (val, how, conf) in general.items():
        add("effect", "", e, val, "any type (first row)", conf, "hand:remake_3d_fx.inc")
    howto["effect"] = ("entries with no row: eft_sets.csv by name + effect_signals (anim-driven) and the remake's scripts' "
                       "effect calls (rendering owner); per-type rows for the types the game uses")


# ---------------------------------------------------------------- 7. music + SE
def gen_audio(a, src):
    ps = src.files.get("src/pmario_sound.c", "")
    i = ps.find("SoundBGMEntry psbgmlist[]", len(ps) // 3)
    j = ps.find("pssfxlist[]", i)
    bgm = re.findall(r'\{ *"(BGM_[A-Z0-9_]+)"', ps[i:j] if i > 0 else "")
    sfx = re.findall(r'\{ *"(SFX_[A-Z0-9_]+)"', ps[j:] if j > 0 else "")
    bu = src.count(r'"(BGM_[A-Z0-9_]+)"', exclude=("pmario_sound.c",))
    for b in dict.fromkeys(bgm):
        need("bgm", b, bu.get(b, 0))
    sp0 = os.path.join(a.repo, "port/src/common/remake_music_stems.inc")   # (gone: the stems are read on device)
    stems = dict(re.findall(r'\{"(BGM_[A-Za-z0-9_]+)", *"([A-Z]+)"\}', rd(sp0))) if os.path.exists(sp0) else {}
    tr = rd(os.path.join(a.repo, "port/src/common/remake_tracks_pc.c"))
    for m in re.finditer(r'^\s*T\("([A-Z0-9_]+)", *"([^"]+)", *(NULL|"[^"]*"), *(NULL|"[^"]*")\)', tr, re.M):
        areas = unq(m.group(4)) if m.group(4) != "NULL" else ""
        st = stems.get(m.group(2), "")
        add("bgm", areas, m.group(1), m.group(2), ("stems=" + st) if st else "", "exact", "hand:remake_tracks_pc.c")
    for r in (rtsv(os.path.join(a.tables, "music_bgm.tsv")) if remake() else []):
        g = r.get("gc_original", "")
        if g.startswith("BGM_O_"):
            g = "BGM_" + g[6:]
            g = re.sub(r"_NotJP$", "", g)
            add("bgm", "#original", g, r["name"], "the original-soundtrack voice", "exact", "table:music_bgm.tsv")
    howto["bgm"] = ("GC BGM with no track: music_script_refs.tsv (area scripts pick the room music) + music_bgm.tsv "
                    "(music owner)")
    su = src.count(r'"(SFX_[A-Z0-9_]+)"', exclude=("pmario_sound.c",))
    for s in dict.fromkeys(sfx):
        need("se", s, su.get(s, 0))
    pairs = rd(os.path.join(a.repo, "port/src/common/remake_sfx_pairs_pc.c"))
    paired = set()
    for m in re.finditer(r'^\s*\{"(SFX_[A-Z0-9_]+)", *"(SE_[A-Za-z0-9_]+|#h[0-9a-f]{16})"\}', pairs, re.M):
        add("se", "", m.group(1), m.group(2), "", "exact", "hand:remake_sfx_pairs_pc.c")
        paired.add(m.group(1))
    # a scene the remake plays as one sound (remake_sfx_pc.c kSceneSounds): the scene's first call plays the remake's
    # sound, so that key is paired (in its room); its later parts ("-") play nothing and stay decided (gc_noequiv.txt)
    sfxpc = rd(os.path.join(a.repo, "port/src/common/remake_sfx_pc.c"))
    for m in re.finditer(r'^\s*\{"([a-z0-9_]*)", *"(SFX_[A-Z0-9_]+)", *"(SE_[A-Za-z0-9_]+|#h[0-9a-f]{16})"', sfxpc, re.M):
        add("se", "", m.group(2), m.group(3), "a scene's one remake sound (%s)" % (m.group(1) or "any room"),
            "position", "hand:remake_sfx_pc.c kSceneSounds")
    se_names = set()
    sp = os.path.join(a.tables, "sound_se.tsv")
    if remake() and os.path.exists(sp):
        with open(sp, encoding="utf-8") as f:
            for l in f:
                if not l.startswith("#"):
                    p = l.split("\t")
                    if len(p) > 3:
                        se_names.add(p[3])   # the voice name
                    if len(p) > 7 and p[7]:
                        se_names.add(p[7])   # the sound it plays (bfsar sounds behind V_* voices: portNxSarFind)
    for s in sfx:
        if s not in paired and ("SE_" + s[4:]) in se_names:
            add("se", "", s, "SE_" + s[4:], "same name", "name", "rule:SFX_X->SE_X")
    # decided: GameCube sounds and tracks the remake has no equivalent for (gc_noequiv.txt "se"/"bgm" lines)
    for (kind, name), why in sorted(a.noequiv.items()):
        if kind in ("se", "bgm"):
            add(kind, "", name, "", why, "noequiv", "gc_noequiv.txt")
    # decided: sounds in the game's list that no code or script names (nothing plays them, so nothing to pair; a
    # sound found paired above keeps its pair)
    for s in dict.fromkeys(sfx):
        if su.get(s, 0) == 0:
            add("se", "", s, "", "never named by the game's code or scripts (pssfxlist only)", "noequiv",
                "rule:unused")
    for b in dict.fromkeys(bgm):   # the same for tracks (psbgmlist only)
        if bu.get(b, 0) == 0:
            add("bgm", "", b, "", "never named by the game's code or scripts (psbgmlist only)", "noequiv",
                "rule:unused")
    howto["se"] = ("GC SFX with no pair: sound_signals (anim-timed, by GC model+anim), character_npc/party SEs by "
                   "tribe, the scripts' snd calls by usage (music/SE owner)")


# ---------------------------------------------------------------- 8. flags
ITEM_ENTRY = re.compile(r'CALL\(evt_item_entry, STRING\("([^"]+)"\), (\w+), (-?\d+), (-?\d+), (-?\d+), \w+, '
                        r'GSWF\((GSWF_\w+)\)')


def gc_item_entries(a):
    """[(room, [item entry], [GSWF named, first-seen order])] per GameCube room source (tableflags.py's gc_rooms)"""
    out = []
    for p, t in sorted(a.src.files.items()):
        m = re.fullmatch(r"rels/[a-z]+/src/([a-z]{3}_\d\d\w*)\.c", p)
        if not m:
            continue
        ents = [dict(name=e.group(1), item=e.group(2), x=int(e.group(3)), y=int(e.group(4)), z=int(e.group(5)),
                     flag=e.group(6)) for e in ITEM_ENTRY.finditer(t)]
        flags = list(dict.fromkeys(re.findall(r"GSWF\((GSWF_\w+)\)", t)))
        if ents or flags:
            out.append((m.group(1), ents, flags))
    return out


# GameCube unit file stem -> the remake's UNITKIND name (matched at dev time): our own name matches
TATTLE_ALIAS = {'majolyne': 'MAJOLYNE1', 'marilyn': 'MARILYN1', 'vivian': 'VIVIAN1', 'majolyne_las': 'MAJOLYNE4',
                'marilyn_las': 'MARILYN4', 'shadow_hand_1': 'SHADOW_HAND_BIG1', 'shadow_hand_2': 'SHADOW_HAND_BIG2',
                'barriern_z_satellite': 'BARRIERN_SATELLITE_Z', 'magnum_battender_mkII': 'MAGNUM_BATTENDER_MKII',
                'rocket_punch_mkII': 'ROCKET_PUNCH_MKII'}
TATTLE_ENUM_ALIAS = {'UNIT_MARIO': 'UNITKIND_MARIO', 'UNIT_SHELL_SHIELD': 'UNITKIND_MARIO_KOURA',
                     'UNIT_GOOMBELLA': 'UNITKIND_PARTY_CHRISTINE', 'UNIT_KOOPS': 'UNITKIND_PARTY_NOKOTAROU',
                     'UNIT_YOSHI': 'UNITKIND_PARTY_YOSHI', 'UNIT_FLURRIE': 'UNITKIND_PARTY_CLAUDA',
                     'UNIT_VIVIAN': 'UNITKIND_PARTY_VIVIAN', 'UNIT_BOBBERY': 'UNITKIND_PARTY_BARREL',
                     'UNIT_MS_MOWZ': 'UNITKIND_PARTY_CHUCHURINA', 'UNIT_BOMB_SQUAD_BOMB': 'UNITKIND_NPC_BOMZOU',
                     'UNIT_SYSTEM': 'UNITKIND_NPC_SYSTEM', 'UNIT_PROLOGUE_GOOMBELLA': 'UNITKIND_NPC_CHRISTINE'}


def tattle_candidates(a):
    """per GameCube unit type: the remake UNITKIND names to try in order (the first the remake has wins)"""
    h = rd(os.path.join(a.repo, "include/battle/battle_unit.h"))
    enum = re.findall(r'^\s*(UNIT_[A-Z0-9_]+),', h.split('BattleUnitType PORT_ENUM_BASE', 1)[1].split('}', 1)[0], re.M)
    byid = collections.defaultdict(set)
    for p, t in a.src.files.items():
        if not re.search(r"(^|/)unit_\w+\.c$", p):
            continue
        for m in re.finditer(r'^BattleUnitKind (unit_\w+) = \{\s*(\w+),', t, re.M):
            v = m.group(2)
            i = int(v, 0) if v[0].isdigit() else (enum.index(v) if v in enum else None)
            if i is not None:
                byid[i].add(m.group(1)[5:])
    for i, e in enumerate(enum):
        c = [TATTLE_ENUM_ALIAS[e]] if e in TATTLE_ENUM_ALIAS else []
        for s0 in sorted(byid.get(i, ())):
            s = s0[5:] if s0.startswith('boss_') else s0
            s = TATTLE_ALIAS.get(s, s)
            for pre in ('UNITKIND_ENEMY_', 'UNITKIND_PARTY_', 'UNITKIND_NPC_', 'UNITKIND_MAPOBJ_', 'UNITKIND_'):
                c.append(pre + s.upper())
        if c:
            join("unitkind", i, " ".join(c))


# the GameCube side of the flag alignment (P3): what every
# EVT function names, for the builder's function pairs (same room file + evt name, or >= 2 shared message labels) and
# usage features (message labels + story steps)
ALIGN_MSG = re.compile(r"^[a-z]{3}_\d\d[a-z]?_\d{2,3}(?:_\d\d)*$|^[a-z]{3}_[a-z0-9_]+_\d{2,3}(?:_\d\d)?$")


def gc_evt_funcs(src):
    """{(area, file stem, evt name): {GSWF: [...], GSW: [...], set, msg, stg}} in gswfmap2's way, files sorted"""
    out = {}
    for p in sorted(src.files):
        m = re.fullmatch(r"rels/([^/]+)/src/(?:.*/)?([^/]+)\.c", p)
        if not m:
            continue
        for e in re.finditer(r"EVT_BEGIN\((\w+)\)(.*?)EVT_END\(\)", src.files[p], re.S):
            body = e.group(2)
            d = {"GSWF": [], "GSW": [], "set": set(), "msg": set(), "stg": set()}
            for k in re.finditer(r"\b(GSWF|GSW)\((\w+)\)", body):
                if not k.group(2).startswith("GSW_STORY") and k.group(2) not in d[k.group(1)]:
                    d[k.group(1)].append(k.group(2))
            d["set"] = set(re.findall(r"SET_VALUE\(GSWF?\((\w+)\)", body))
            d["msg"] = {s for s in re.findall(r'STRING\("([^"]+)"\)', body) if ALIGN_MSG.match(s)}
            d["stg"] = set(re.findall(r"STORY_(STG\d_\d+(?:_\d+)?)", body))
            out[(m.group(1), m.group(2), e.group(1))] = d
    return out


def gen_align_facts(a, src, gcflag):
    """joins "evtf": area, stem, evt name, 1 when it is the one gswfmap2 pairs by (stem, name), the ordered GSWF and
    GSW lists, the stores among them, message labels, story steps (space lists). Functions naming no flag are left
    out: they give no vote and no feature. Joins "gcnum": the GameCube numbers gswfmap2's gc_enum() gives that the
    "gcflag" joins don't (the GSW words, aliases)"""
    vals = {}
    for m in re.finditer(r"^\s*(GSWF?_\w+)\s*=\s*(-?\w+)\s*,", rd(os.path.join(a.repo, "include/evt/evt_story.h")), re.M):
        try:
            vals[m.group(1)] = int(m.group(2), 0)
        except ValueError:
            if m.group(2) in vals:
                vals[m.group(1)] = vals[m.group(2)]
    for n, v in vals.items():
        if n not in gcflag or int(gcflag[n], 0) != v:
            join("gcnum", n, v)
    funcs = gc_evt_funcs(src)
    byname = {(k[1], k[2]): k for k in funcs}   # (the last one wins, as there)
    for k, d in funcs.items():
        if not d["GSWF"] and not d["GSW"]:
            continue
        named = set(d["GSWF"]) | set(d["GSW"])
        join("evtf", k[0], k[1], k[2], 1 if byname[(k[1], k[2])] == k else 0, " ".join(d["GSWF"]),
             " ".join(d["GSW"]), " ".join(sorted(d["set"] & named)), " ".join(sorted(d["msg"])),
             " ".join(sorted(d["stg"])))


def hand_value(v):
    """a hand row's remake name (never written by --keys)"""
    return v


def gen_flags(a, src):
    st = rd(os.path.join(a.repo, "include/evt/evt_story.h"))
    gswf = re.findall(r"^\s*(GSWF_[A-Z0-9_]+) *= *(0x[0-9A-Fa-f]+|\d+)", st, re.M)
    gw = st.split("GswId", 1)[1] if "GswId" in st else ""
    gsw = re.findall(r"^\s*(GSW_[A-Z0-9_]+)\s*(?:= *(0x[0-9A-Fa-f]+|\d+))?,", gw.split("}", 1)[0], re.M)
    u = src.count(r"\b(GSWF?_[A-Z0-9_]+)\b")
    for n, v in gswf:
        need("flag", n, u.get(n, 0))
    for n, v in gsw:
        need("gsw", n, u.get(n, 0))
    conf = {"high": "position", "medium": "guess", "low": "guess"}
    gcnum = {}
    for n, v in gswf:
        gcnum.setdefault(n, v)
        join("gcflag", n, int(v, 0))
    if MODE == "keys":
        # the story-flag pairs are not committed: our GameCube-side rules (port/src/common/remake_flag_rules.inc)
        # are answered on the player's machine from their own files (remake_bridge_build_pc.c flagRules). Only the
        # tattle array's size (the GameCube's 232 unit types) is a join
        join("tattle", "flag", "GSWF_TATTLE_BASE", 232)
    else:
        manual_remake = set()
        for cat, f in (("flag", "map/gswf_map.csv"), ("gsw", "map/gsw_map.csv")):
            for r in rcsv(os.path.join(a.tables, f)):
                if r["gc_number"] and r["port_name"] and r["confidence"] in conf:
                    ev = r["evidence"]
                    if MODE != "full" and not ev.startswith("manual:"):
                        continue   # the AngelScript alignment and the table pairs: made on device (the "evtf" joins
                        # below + remake_bridge_align_pc.c; p1 below). The declaration-order rows (gswfinterp) are not
                    if ev.startswith("manual:"):
                        manual_remake.add(r["remake_name"])
                    # game data #4: a remake data_Item row paired with the GC evt_item_entry of the same name in the same
                    # room (or an alignment that pairing confirms) is exact; other table: kinds keep their confidence
                    c = "exact" if ev.startswith("table:item-name") or "+table:item-name" in ev else conf[r["confidence"]]
                    if ev.startswith("manual:") and r["confidence"] == "high":
                        c = "exact"   # game data #5: hand-checked against the remake's scripts
                    add(cat, "", r["port_name"], hand_value(r["remake_name"]),
                        "gc=%s %s" % (r["gc_number"], "hand" if MODE == "keys" else ev), c, "table:" + os.path.basename(f))
        # game data #5's hand rows (cross-type pairs, decided no-equivalents): only in flag_manual.csv
        fm = os.path.join(a.tables, "map/flag_manual.csv")
        mconf = {"high": "exact", "medium": "position", "low": "guess", "guess": "guess", "noequiv": "noequiv"}
        if os.path.exists(fm):
            for r in rcsv(fm):
                cat = "flag" if r["gc_type"] == "gswf" else "gsw"
                cross = r["remake_type"] and r["remake_type"] != r["gc_type"]
                add(cat, "", r["gc_name"], hand_value(r["remake_name"]), ("cross-type; " if cross else "") +
                    ("hand" if MODE == "keys" else r["evidence"]), mconf.get(r["confidence"], "guess"),
                    "table:flag_manual.csv")
        # arrays: GC base + index -> a remake name pattern. Keys "<BASE>+<i>" (portRemakeBridgeFlagIndexed); the base
        # key itself answers with the pattern
        fa = os.path.join(a.tables, "map/flag_arrays.csv")
        if os.path.exists(fa):
            units = {}
            tu = os.path.join(a.tables, "map/tattle_units.csv")
            if remake() and os.path.exists(tu):
                units = {int(r["gc_unit_id"]): r["remake_flag"] for r in rcsv(tu) if r["remake_flag"]}
            for r in rcsv(fa):
                base, cat = r["gc_base"], ("flag" if r["gc_type"] == "gswf" else "gsw")
                n, pat = int(r["count"]), r["remake_pattern"]
                add(cat, "", base, hand_value(pat), "array of %d" % n if MODE == "keys" else
                    "array of %d: %s" % (n, r["index_rule"]), "exact", "table:flag_arrays.csv")
                if base == "GSWF_TATTLE_BASE":
                    join("tattle", cat, base, n)
                for i in range(n):
                    if base == "GSWF_TATTLE_BASE":
                        v = units.get(i, "")
                    elif base == "GSW_TOU_FIGHTER_POINTS_BASE":
                        v = pat % (i // 2, 1 - (i % 2))   # byte 2k+j: j=0 the GC high byte -> R(k)_1
                    elif "%" in pat:
                        v = pat % i
                    else:
                        v = ""
                    if v:
                        add(cat, "#array", "%s+%d" % (base, i), hand_value(v), "", "exact", "table:flag_arrays.csv")
    tattle_candidates(a)
    if MODE == "keys":
        gen_align_facts(a, src, gcnum)   # the builder aligns the remake's AngelScript functions against these (P3)
    # story steps: GC sequence <-> remake EventFlg index (exact by name; a remake step the GameCube lacks takes the
    # number after the previous step's)
    seen_seq = set()
    for m in re.finditer(r'\{\s*-?\d+,\s*-?\d+,\s*-?\d+,\s*(\d+),\s*"(STG[^"]*)"', rd(os.path.join(a.repo, "src/event.c"))):
        if m.group(2) not in seen_seq:
            seen_seq.add(m.group(2))
            join("seq", m.group(2), m.group(1))
    for r in (rcsv(os.path.join(a.tables, "map/eventflg.csv")) if remake() else []):
        add("gsw", "#sequence", r["gc_sequence"], r["name"], "remake index " + r["index"], "exact", "table:eventflg.csv")
    # table flags (remake data_Item/data_Mobj +0x38 vs the GameCube rel item entries)
    for room, ents, flags in gc_item_entries(a):
        for e in ents:
            join("gcitem", room, e["name"], e["item"], e["x"], e["y"], e["z"], e["flag"])
        join("gcflags", room, " ".join(flags))
    tp = os.path.join(a.tables, "map/table_flag_pairs.csv")
    if MODE == "p1" and os.path.exists(tp):
        order = ["item-name", "position", "room-star-piece", "suffix"]
        best_p = {}
        for p in rcsv(tp):
            if p["remake_name"] not in best_p or order.index(p["evidence"]) < order.index(best_p[p["remake_name"]]["evidence"]):
                best_p[p["remake_name"]] = p
        tconf = {"item-name": "exact", "position": "guess", "room-star-piece": "guess", "suffix": "guess"}
        for rn, p in best_p.items():
            if rn in manual_remake or p["gc_name"] not in gcnum:
                continue
            add("flag", "", p["gc_name"], rn, "gc=%d table:%s" % (int(gcnum[p["gc_name"]], 0), p["evidence"]),
                tconf[p["evidence"]], "table:table_flags")
    howto["flag"] = ("unaligned flags: table flags (data_Item/Mobj +0x38) vs GC rel item/mobj entries by position, "
                     "message-label anchors, and the remake's AngelScript functions with GC evt names (game data #3)")
    howto["gsw"] = howto["flag"]


# ---------------------------------------------------------------- 9/10. cameras + collision (room level + named nodes)
def gen_cam_col(a, src):
    field = os.path.join(a.romfs, "map/field") if a.romfs else ""
    have = set(os.listdir(field)) if field and os.path.isdir(field) else set()
    for g, rem in a.room_remake.items():
        dep = g if g in a.maybe_rooms else ""
        need("camera", g, 1, "", dep)
        need("collision", g, 1, "", dep)
        if not remake():
            continue   # on device: <room>.cam / .csb presence
        if not have or (rem + ".cam.zst") in have:
            add("camera", "", g, rem + ".cam", "the remake's whole road runs; GC curve names stay GC",
                "name", "romfs:map/field")
        else:
            add("camera", "", g, "", "the remake room has no .cam: the GameCube road", "noequiv",
                "romfs:map/field")
        if not have or (rem + ".csb.zst") in have:
            add("collision", "", g, rem + ".csb", "hybrid per triangle: script-named, animated, attribute joints GC",
                "name", "romfs:map/field")
        else:
            add("collision", "", g, "", "the remake room has no .csb: GameCube collision",
                "noequiv", "romfs:map/field")
    howto["camera"] = ("curve-level: GC camRoad curves (m/<room>/d) vs remake CamCrv_* by geometry; no names survive "
                       "(cameras + bridge)")
    # named hits: the colfit keep lists ($PAPERCUT_COLFIT_REF: a git ref to read them from; else the tree's own)
    colfit_ref = os.environ.get("PAPERCUT_COLFIT_REF", "")
    try:
        inc = subprocess.run(["git", "-C", a.repo, "show", colfit_ref + ":port/src/common/remake_collision_rooms.inc"],
                             capture_output=True, text=True, encoding="utf-8", errors="replace").stdout if colfit_ref else ""
    except OSError:
        inc = ""
    if not inc:
        p = os.path.join(a.repo, "port/src/common/remake_collision_rooms.inc")
        inc = rd(p) if os.path.exists(p) else ""
    links = collections.defaultdict(dict)
    for r in (rcsv(os.path.join(a.tables, "map/maplink.csv")) if remake() else []):
        links[r["room"]][r["name"]] = r["model"]
    for m in re.finditer(r"kRcol_(\w+)\[\] = \{(.*?), nullptr\};", inc):
        room = m.group(1)
        rem = a.room_remake.get(room, room)
        for h in re.findall(r'"([^"]+)"', m.group(2)):
            need("collision", h, 1, room)
            if not remake():
                join("colkeep", room, h)   # on device: a MapLink node of that name, else the kept GameCube hit
                continue
            if h in links.get(rem, {}):
                add("collision", room, h, "link:%s" % links[rem][h], "exit area (the remake's link table keeps the GC name)",
                    "name", "table:maplink.csv")
            else:
                add("collision", room, h, "@gc", "kept GameCube hit (hybrid design: scripted/animated/attributed)",
                    "noequiv", "hand:remake_collision_rooms.inc")
    # decided by hand: named hits outside the keep lists (gc_noequiv.txt "colhit <room>:<hit> <reason>")
    for (kind, name), why in a.noequiv.items():
        if kind == "colhit" and ":" in name:
            room, h = name.split(":", 1)
            add("collision", room, h, "@gc", why, "noequiv", "gc_noequiv.txt")
    howto["collision"] = ("rooms: .csb by room; named GC hits stay GameCube by design (hybrid); the rest by geometry "
                          "(geo2.py)")


# ---------------------------------------------------------------- 11. text
def msbt_labels(path):
    d = open(path, "rb").read()
    if d[:8] != b"MsgStdBn":
        return []
    le = d[8:10] == b"\xff\xfe"
    e = "<" if le else ">"
    nsec = struct.unpack(e + "H", d[0x0E:0x10])[0]
    off, out = 0x20, []
    for _ in range(nsec):
        mag, size = d[off:off + 4], struct.unpack(e + "I", d[off + 4:off + 8])[0]
        b = off + 0x10
        if mag == b"LBL1":
            ng = struct.unpack(e + "I", d[b:b + 4])[0]
            for gi in range(ng):
                cnt, lo = struct.unpack(e + "II", d[b + 4 + gi * 8:b + 12 + gi * 8])
                p = b + lo
                for _ in range(cnt):
                    n = d[p]
                    out.append(d[p + 1:p + 1 + n].decode("ascii", "replace"))
                    p += 1 + n + 4
        off = b + size
        off = (off + 15) & ~15
    return out


def gen_text(a, src):
    labels = {}
    md = os.path.join(a.romfs, "msg/US_English_Final") if a.romfs else ""
    if remake() and md and os.path.isdir(md):
        for f in sorted(os.listdir(md)):
            if f.endswith(".msbt"):
                for l in msbt_labels(os.path.join(md, f)):
                    labels.setdefault(l, f[:-5])
    u = collections.Counter()
    per_room = collections.defaultdict(collections.Counter)
    r = re.compile(r'CALL\(evt_(?:msg|win)_\w+, *(?:[^,()]*, *)?STRING\("([^"]+)"\)')
    for p, t in src.files.items():
        for m in r.finditer(t):
            u[m.group(1)] += 1
            if p.startswith("rels/"):
                per_room[os.path.basename(p)[:-2]][m.group(1)] += 1
    for k, n in u.items():
        need("text", k, n)
    if md and os.path.isdir(md):
        fixed_local["msbt"] = [rhash(f[:-5]) for f in sorted(os.listdir(md)) if f.endswith(".msbt")]
    if MODE == "keys":   # the message files the builder reads (names only)
        for k in fixed_keys("msbt"):
            join("msbt", k)   # (as keys: the builder makes them names, port/remake_names.h)
    for room in sorted(per_room):
        if per_room[room].get("msg_kuri_map"):
            join("kurimap", room)
    byprefix = collections.defaultdict(list)
    for l in labels:
        mm = re.match(r"(.+)_\d\d$", l)
        if mm:
            byprefix[mm.group(1)].append(l)
    for k in u:
        if k in labels:
            add("text", "", k, "%s#%s" % (labels[k], k), "", "exact", "romfs:msg/US_English_Final")
        elif k == "msg_kuri_map":
            for room in per_room:
                if per_room[room].get(k) and ("msg_kuri_map_" + room) in labels:
                    add("text", room, k, "hint#msg_kuri_map_" + room, "per room", "exact", "rule:hint.msbt")
        elif k in byprefix:
            add("text", "", k, "%s#%s" % (labels[min(byprefix[k])], min(byprefix[k])),
                "split into %d" % len(byprefix[k]), "name", "rule:label_NN")
    # tests/port/remake_score/text_pairs.tsv  gc <TAB> remake label | noequiv <TAB> high|medium|name|guess <TAB> reason
    # (names and ids only; a label the player's files lack is skipped, so the key stays a miss)
    tp = os.path.join(a.repo, "tests/port/remake_score/text_pairs.tsv")
    if os.path.exists(tp):
        bykey = {rhash(l): l for l in labels}   # (the table's remake labels are keys: port/remake_names.h)
        for l in rd(tp).splitlines():
            p = l.split("\t")
            if len(p) < 4 or l.startswith("#") or p[0] not in u:
                continue
            lab = p[1] if p[1] in labels else bykey.get(p[1], "")
            if p[1] == "noequiv":
                add("text", "", p[0], "", p[3], "noequiv", "hand:text_pairs.tsv")
            elif lab:
                add("text", "", p[0], "%s#%s" % (labels[lab], lab), p[3],
                    {"high": "exact", "name": "name", "medium": "position"}.get(p[2], "guess"), "hand:text_pairs.tsv")
    if not labels and remake():
        notes["text"].append("no --romfs: MSBT labels not read, every text key counts as a miss")
    howto["text"] = ("GC labels the remake renamed: the NPC hints msg_kuri_npc_NNN and the enemy hints renumber by text "
                     "(game data #3 / 2D owner); GC-only lines need the GC text (noequiv)")


# ---------------------------------------------------------------- output
def best(cat):
    """(scope,key) -> best conf over rows (scope-specific first, then the key's global row)"""
    b = {}
    for c, s, k, v, e, conf, srcn in rows:
        if c != cat:
            continue
        for kk in ((s, k), ("", k)) if s else (("", k),):
            if CONF_RANK[conf] > CONF_RANK.get(b.get(kk, "none"), 0):
                b[kk] = conf
    return b


def coverage():
    out = {}
    for cat in CATS:
        b = best(cat)
        anyscope = {}
        for (s, k), conf in b.items():
            if CONF_RANK[conf] > CONF_RANK.get(anyscope.get(k, "none"), 0):
                anyscope[k] = conf
        tally = collections.Counter()
        wtally = collections.Counter()
        misses = []
        for (s, k), n in universe[cat].items():
            conf = b.get((s, k)) or (anyscope.get(k) if cat not in ("part",) else None) or "none"
            tally[conf] += 1
            wtally[conf] += max(n, 1)
            if conf == "none":
                misses.append((n, s, k))
            elif conf == "guess":
                guesses[cat].append((n, s, k))
        misses.sort(key=lambda x: (-x[0], x[1], x[2]))
        guesses[cat].sort(key=lambda x: (-x[0], x[1], x[2]))
        out[cat] = (tally, wtally, misses)
    return out


def write_tsv(path, cov):
    os.makedirs(os.path.dirname(os.path.abspath(path)), exist_ok=True)
    mapped = set()
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write("# remake bridge (tools/port/gen_remake_bridge.py): derived from the player's dump; never commit\n")
        f.write("cat\tscope\tkey\tvalue\textra\tconf\tuses\tsource\n")
        for c in CATS:   # the coverage the runtime prints: cat, keys, exact, name, position, guess, noequiv, none, used
            t, w, m = cov[c]
            f.write("#cov\t%s\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n" % (
                c, sum(t.values()), t["exact"], t["name"], t["position"], t["guess"], t["noequiv"], t["none"],
                sum(1 for x in m if x[0] > 0)))
        uses = {c: universe[c] for c in CATS}
        for c, s, k, v, e, conf, srcn in rows:
            n = uses[c].get((s, k), uses[c].get(("", k), 0))
            f.write("\t".join(x.replace("\t", " ").replace("\n", " ") for x in
                              (c, s, k, v, e, conf, str(n), srcn)) + "\n")
            mapped.add((c, s, k))
        for c in CATS:
            for n, s, k in cov[c][2]:
                f.write("\t".join((c, s, k, "", "", "none", str(n), "miss")) + "\n")


def cstr(s):
    out = []
    for ch in s.encode("utf-8"):
        if ch in (0x22, 0x5C):
            out.append("\\" + chr(ch))
        elif 0x20 <= ch < 0x7F and ch != 0x3F:   # (no '?': trigraphs)
            out.append(chr(ch))
        else:
            out.append("\\%03o" % ch)
    return '"' + "".join(out) + '"'


def keys_text():
    """port/src/common/remake_bridge_keys.inc: the committed layer (dump-free)"""
    L = ["/* GENERATED by tools/port/gen_remake_bridge.py --keys from the GameCube game's code and the port's own hand tables: never edit",
         " * by hand; --check verifies it. GameCube keys + how often the game names them, our own matches (hand rows), and",
         " * GameCube facts the on-device builder (remake_bridge_build_pc.c) joins the remake's tables against. The remake's",
         " * own names that some rows need (part records, sound cues, model paths, message labels) are identifiers for finding",
         " * things in the player's files. No story-flag pairs: those are made on the player's machine from their own files",
         " * (our GameCube-side rules: remake_flag_rules.inc). RB_KEY(cat, scope, key, uses, room): a key in the",
         " * category's universe (room: it counts only when that GameCube room has a remake room). RB_ROW(cat, scope, key,",
         " * value, extra, conf, source). RB_JOIN(kind, fields joined by tabs). */"]
    L.append("#ifdef RB_KEY")
    for ci, c in enumerate(CATS):
        for (s, k), n in universe[c].items():
            L.append("RB_KEY(%d, %s, %s, %d, %s)" % (ci, cstr(s), cstr(k), n, cstr(needroom.get((c, s, k), ""))))
    L.append("#endif")
    L.append("#ifdef RB_ROW")
    for c, s, k, v, e, conf, srcn in rows:
        L.append("RB_ROW(%d, %s, %s, %s, %s, %d, %s)" % (CATS.index(c), cstr(s), cstr(k), cstr(v), cstr(e),
                                                       CONF_RANK[conf], cstr(srcn)))
    L.append("#endif")
    L.append("#ifdef RB_JOIN")
    for j in joins:
        L.append("RB_JOIN(%s, %s)" % (cstr(j[0]), cstr("\t".join(j[1:]))))
    # the content's hash: the built table's stamp carries it, so any change here rebuilds the players' tables
    import hashlib
    L.append("RB_JOIN(\"hash\", \"%s\")" % hashlib.sha1("\n".join(L).encode("utf-8")).hexdigest()[:16])
    L.append("#endif")
    return "\n".join(L) + "\n"


def pct(a, b):
    return "%.1f%%" % (100.0 * a / b) if b else "n/a"


def write_report(path, cov, a):
    lines = ["<!-- BRIDGE-COVERAGE (generated by tools/port/gen_remake_bridge.py; do not edit by hand) -->", "",
             "## Coverage", "",
             "Mapped = exact+name+position+guess. Decided = noequiv (a reason is recorded). Miss = a defect. "
             "Use-weighted = each key weighted by how often the game names it.", "",
             "| category | keys | exact | name | position | guess | decided | miss | miss (used by the game) | mapped % | mapped+decided % | use-weighted mapped % | use-weighted mapped+decided % |",
             "|---|---|---|---|---|---|---|---|---|---|---|---|---|"]
    for cat in CATS:
        t, w, m = cov[cat]
        n = sum(t.values())
        mp = t["exact"] + t["name"] + t["position"] + t["guess"]
        wn = sum(w.values())
        wmp = w["exact"] + w["name"] + w["position"] + w["guess"]
        lines.append("| %s | %d | %d | %d | %d | %d | %d | %d | %d | %s | %s | %s | %s |" % (
            cat, n, t["exact"], t["name"], t["position"], t["guess"], t["noequiv"], t["none"],
            sum(1 for x in m if x[0] > 0), pct(mp, n),
            pct(mp + t["noequiv"], n), pct(wmp, wn), pct(wmp + w["noequiv"], wn)))
    lines += ["", "## Top misses per category (uses, scope, key) and how to close them", ""]
    for cat in CATS:
        t, w, m = cov[cat]
        lines.append("### %s (%d misses)" % (cat, len(m)))
        lines.append("Close: " + howto.get(cat, "-"))
        for x in notes.get(cat, []):
            lines.append("Note: " + x)
        if m:
            lines.append("")
            lines.append("    " + "; ".join("%d %s%s" % (n, (s + ":") if s else "", k) for n, s, k in m[:25]))
        if guesses[cat]:
            lines.append("")
            lines.append("Guesses to confirm (%d), most used: " % len(guesses[cat]) +
                         "; ".join("%d %s%s" % (n, (s + ":") if s else "", k) for n, s, k in guesses[cat][:15]))
        lines.append("")
    lines.append("<!-- /BRIDGE-COVERAGE -->")
    body = "\n".join(lines) + "\n"
    old = rd(path) if os.path.exists(path) else "# Remake bridge (local, never committed)\n\n"
    if "<!-- BRIDGE-COVERAGE" in old:
        head = old.split("<!-- BRIDGE-COVERAGE", 1)[0]
        tail = old.split("<!-- /BRIDGE-COVERAGE -->", 1)[1] if "<!-- /BRIDGE-COVERAGE -->" in old else ""
        new = head + body + tail.lstrip("\n")
    else:
        new = old.rstrip("\n") + "\n\n" + body
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(new)


# the ref the shared table and report follow ($PAPERCUT_BRIDGE_REF, set in paths.env; HEAD when unset): a tree behind it (an old worktree, a `git archive` copy, a branch
# that hasn't merged it) once overwrote the good table and lost a tik_03 decision. Writing the shared
# files needs the tree at or after this ref; --out/--report elsewhere are a private table and need nothing.
SHARED_REF = os.environ.get("PAPERCUT_BRIDGE_REF", "HEAD")


def shared_tree_ok(repo):
    """None when `repo` may write the shared table (its HEAD contains SHARED_REF), else why not"""
    def git(*args):
        return subprocess.run(["git", "-C", repo] + list(args), capture_output=True, text=True)
    if git("rev-parse", "--is-inside-work-tree").returncode != 0:
        return f"{repo} is not a git worktree (a copy can't show it holds {SHARED_REF})"
    ref = git("rev-parse", "--verify", "--quiet", SHARED_REF + "^{commit}")
    if ref.returncode != 0:
        return f"{SHARED_REF} not found from {repo}"
    if git("merge-base", "--is-ancestor", ref.stdout.strip(), "HEAD").returncode != 0:
        return f"{repo}'s HEAD is behind {SHARED_REF} ({ref.stdout.strip()[:9]}): merge it first"
    return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--repo", default=REPO)
    ap.add_argument("--tables", default=os.path.join(DOCS, "remake_tables"))
    ap.add_argument("--iso", default=os.environ.get(
        "TTYD_ISO", os.path.join(REPO, "orig/G8ME01/Paper Mario - The Thousand-Year Door.iso")))
    ap.add_argument("--romfs", default=os.environ.get("TTYD_REMAKE_ROMFS", ""),
                    help="your remake folder (its RomFS; default $TTYD_REMAKE_ROMFS)")
    ap.add_argument("--out", default=os.path.join(DOCS, "remake_tables/bridge/remake_bridge.tsv"))
    ap.add_argument("--report", default=os.path.join(DOCS, "audit/REMAKE_BRIDGE.md"))
    ap.add_argument("--keys", action="store_true",
                    help="write the committed layer port/src/common/remake_bridge_keys.inc (no remake table is read)")
    ap.add_argument("--check", action="store_true", help="with --keys: fail when the committed file differs")
    ap.add_argument("--refresh-fixed", action="store_true",
                    help="with --keys: first rewrite tools/port/remake_bridge_fixed_keys.txt from this PC's inputs")
    ap.add_argument("--p1", action="store_true",
                    help="the on-device builder's reference: only the rows it makes (acceptance diff); no report")
    a = ap.parse_args()
    if a.check and not a.keys:  # (once ran the full table and overwrote the shared one: --check alone writes)
        ap.error("--check is only for --keys (the full table has no check; it writes)")
    global MODE
    MODE = "keys" if a.keys else "p1" if a.p1 else "full"
    if MODE != "full":
        a.report = ""
    if MODE != "keys":
        shared = [p for p in (a.out, a.report) if p and os.path.normcase(os.path.abspath(p)) in (
            os.path.normcase(os.path.abspath(os.path.join(DOCS, "remake_tables/bridge/remake_bridge.tsv"))),
            os.path.normcase(os.path.abspath(os.path.join(DOCS, "audit/REMAKE_BRIDGE.md"))))]
        why = shared_tree_ok(a.repo) if shared else None
        if why:
            print("gen_remake_bridge: REFUSED to write the shared " + ", ".join(shared) + ": " + why +
                  ". (Run it from a tree at or after the ref, or give --out/--report a private path.)",
                  file=sys.stderr)
            sys.exit(2)
    if a.romfs and not os.path.isdir(a.romfs):
        a.romfs = ""
    a.room_parts = {}
    a.fits = {}
    if a.iso and not os.path.isfile(a.iso):
        a.iso = ""
    src = Src(a.repo)
    a.src = src
    if a.refresh_fixed:
        if not a.keys or a.check:
            ap.error("--refresh-fixed is only for --keys (without --check)")
        global _fixed
        _fixed = collections.defaultdict(list)   # (filled after the inputs are read, below)
    gen_rooms(a, src)
    gen_parts(a, src)
    gen_place(a)
    gen_actors(a, src)
    gen_items(a, src)
    gen_effects(a, src)
    gen_audio(a, src)
    gen_flags(a, src)
    gen_cam_col(a, src)
    gen_text(a, src)
    if MODE == "keys":
        if a.refresh_fixed:
            if set(fixed_local) != {"icon", "msbt"}:
                print("gen_remake_bridge: --refresh-fixed needs port_icon_compare.csv ($PAPERCUT_DOCS) and the remake "
                      "folder ($TTYD_REMAKE_ROMFS)", file=sys.stderr)
                sys.exit(2)
            with open(FIXED_KEYS, "w", encoding="utf-8", newline="\n") as f:
                f.write("# GENERATED by tools/port/gen_remake_bridge.py --keys --refresh-fixed: the lists --keys reads "
                        "(see FIXED_KEYS there)\n")
                for kind in ("icon", "msbt"):
                    for k in fixed_local[kind]:
                        f.write("%s\t%s\n" % (kind, k))
            print("wrote %s; rerun --keys" % FIXED_KEYS)
            return
        for kind, got in sorted(fixed_local.items()):
            if got != fixed_keys(kind):
                print("note: this PC's inputs give a different %s list than %s (%d vs %d): --keys --refresh-fixed "
                      "updates it" % (kind, os.path.basename(FIXED_KEYS), len(got), len(fixed_keys(kind))),
                      file=sys.stderr)
        path = os.path.join(a.repo, "port/src/common/remake_bridge_keys.inc")
        text = keys_text()
        if a.check:
            old = rd(path) if os.path.exists(path) else ""
            if old != text:
                print("remake_bridge_keys.inc is stale: rerun tools/port/gen_remake_bridge.py --keys")
                sys.exit(1)
            print("remake_bridge_keys.inc is current")
            return
        with open(path, "w", encoding="utf-8", newline="\n") as f:
            f.write(text)
        print("keys %d, rows %d, joins %d -> %s (%d bytes)" % (sum(len(universe[c]) for c in CATS), len(rows),
                                                            len(joins), path, len(text)))
        return
    cov = coverage()
    write_tsv(a.out, cov)
    if a.report:
        write_report(a.report, cov, a)
    for cat in CATS:
        t, w, m = cov[cat]
        n = sum(t.values())
        mp = n - t["none"] - t["noequiv"]
        print("%-10s %5d keys  mapped %-6s decided %-5d miss %-5d used-miss %d" % (
            cat, n, pct(mp, n), t["noequiv"], t["none"], sum(1 for x in m if x[0] > 0)))
    print("rows %d -> %s" % (len(rows), a.out))


if __name__ == "__main__":
    main()
