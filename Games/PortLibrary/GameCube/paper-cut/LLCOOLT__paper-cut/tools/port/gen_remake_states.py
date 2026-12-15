"""Remake maps: the placed objects' load-time show/hide and resting clips from the remake's own room scripts.

The port makes the tables itself at run time from the player's remake files (port/src/common/remake_states_pc.cpp,
the same rules row for row). Our hand rules for those rows (story-window calls, phi splits, call words:
port/src/common/remake_3d_staterules.inc, kept by hand) name every remake name by a one-way key; this tool reads them
with the keys made names again against the dump's own names. The story-flag pairs are made on the player's machine
(the bridge table) and are never written here. With --tables DIR it writes the tables the old way
(remake_3d_states.inc / remake_3d_nodes.inc into DIR, never into the repo) for the offline compare against the
run-time builder; without it, it only checks that every key of the rules is a name in the dump.

usage: python -I tools/port/gen_remake_states.py [$PAPERCUT_DOCS/remake_tables/map] [--tables DIR]

Input: the game-data tables decoded from the player's dump (local, never committed): conditions/states.csv
(each load-time statement: room, target, action, args, condition, gc_seq), gswf_map.csv and gsw_map.csv (the remake's
flag names -> GameCube numbers: hand-checked rows and high-confidence order matches; flag_manual.csv and
flag_arrays.csv on top), mobj.csv/aobj.csv (a record's own flag, +0x38). A condition is split at its top-level
"||" into rows (gc_seq holds one story range set per such part); a row keeps when every term of its part is one the
port can test:
  always; seq ... (already folded into gc_seq, the GameCube story ranges); GSWF_X / !GSWF_X (mapped, up to 4);
  mobj::CheckFlag(mobj::GetHandle("me"|"name")) and its "!" (that record's +0x38 flag, mapped);
  N op GSW_X, GSW_X op N, (GSW_X + a) op N, ((GSW_X + a) % m) op N (mapped; op == != > >= < <=; up to 12; a
  CALL_WORDS call stands where GSW_X does);
  player::IsPeachSide() / player::IsKoopaSide() / player::IsMarioSide() and their "!" (the GameCube player's
  character: 1 Peach, 2 Bowser);
  gmap::GetEntryBeroName() ==/!= "x"; pouch::GetMapName() ==/!= "x", either way round, up to 4 each (a "==" makes
  the "!=" beside it moot);
  decided here: N op N, gmap::GetMapId() ==/!= "x" (the row's own room: the remake has one MapId per room);
  SEQ_HELPERS calls (and their "!"): story windows, cut into the row's
  window; SEQ_PHI: a phi(K | GSW_X) of one script function is K inside a story window, GSW_X outside it, so the row
  is cut at that window.
A part with a term that is never true makes no rows (the others still count). A record with any row the port can't
test keeps none (the port's old path stands for it). The run-time builder reads the same rules file.
"""
import csv
import os
import re
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import local_paths  # noqa: E402,F401  (this machine's paths: git-ignored local-docs/paths.env)

ARGS = [a for a in sys.argv[1:]]
TABLES = None
if "--tables" in ARGS:
    TABLES = ARGS[ARGS.index("--tables") + 1]
    del ARGS[ARGS.index("--tables"):ARGS.index("--tables") + 2]
SRC = ARGS[0] if ARGS else os.path.join(os.environ.get("PAPERCUT_DOCS", os.path.join(
    os.path.dirname(os.path.abspath(__file__)), "..", "..", "local-docs")), "remake_tables", "map")
COMMON = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "port", "src", "common")
OUT_PAIRS = os.path.join(COMMON, "remake_3d_staterules.inc")
OUT = os.path.join(TABLES or COMMON, "remake_3d_states.inc")
OUT_NODES = os.path.join(os.path.dirname(OUT), "remake_3d_nodes.inc")
# the script calls, the remake's by their keys (port/remake_names.h): its system hide, and the room model's node
# hide and show
ACTS = {"chr::Show": "S", "chr::Hide": "H", "chr::#h7d54e8e433e2817c": "H", "chr::ChangeAnime": "C"}
NODE_HIDE, NODE_SHOW = "gmap::#hb014e2b272dd10d5", "gmap::#h80e67245f20d40b8"
OPS = {"==": 0, "!=": 1, ">": 2, ">=": 3, "<": 4, "<=": 5}
FLIP = {"==": "==", "!=": "!=", ">": "<", ">=": "<=", "<": ">", "<=": ">="}
OPRE = r"(==|!=|>=|<=|>|<)"
WNAME = r"(GSW_\w+|\w+::\w+\(\))"  # (a story word, or a CALL_WORDS call)
NFLAGS, NWORDS, NBERO, NMAP, NITEMS = 4, 12, 4, 4, 2
# our hand rules (port/src/common/remake_3d_staterules.inc, hand-kept: its header documents the rows), read with their
# one-way keys ("#h" + the 64-bit FNV-1a of a remake name) made names again against the dump's own names (load_rules)
CALL_WORDS = {}  # {call: GameCube GSW name}
SEQ_HELPERS = {}  # {call: (from step, add, to step, add)} ("" open; an add counts remake story steps)
SEQ_PHI = {}  # {(function, phi text): (from step, add, to step, add, inside, outside)}
SEQ_FLAGS = {}  # {remake GSWF name: (from step, add)}
FLAG_PHI = {}  # {(function, phi text): (the term "phi" becomes, the term "!phi" becomes)}
# {call: {1: the call's parts, 0: its "!" parts}}, each part a list of ('f', GSWF name, wanted value), ('p', "Peach" /
# "Koopa", wanted value), ('t', a term as written, 0, "", 0, 1) or ('s', from step, add, to step, add, 1 keep the
# window / 0 take it out)
CALL_OR = {}
ITEM_PAIRS = {}  # {remake item name: (GameCube item name, its number)}
ROOM_TERMS = {}  # {(room, term): (GameCube GSWF name ("seq:STEP" a story window, "" always true), value)}
TOK = re.compile(r"[A-Za-z_][A-Za-z0-9_]*(?:::[A-Za-z_][A-Za-z0-9_]*)*")
HKEY = re.compile(r"#h[0-9a-f]{16}")


def rkey(name):
    """a name's one-way key: "#h" + its 64-bit FNV-1a"""
    h = 0xCBF29CE484222325
    for c in name.encode():
        h = ((h ^ c) * 0x100000001B3) & 0xFFFFFFFFFFFFFFFF
    return "#h%016x" % h


def akey(action):
    """a script call with its name as its key, as ACTS has it ("chr::Show" stays: only the remake's own names are
    keys)"""
    ns, _, name = action.rpartition("::")
    k = ns + "::" + rkey(name)
    return k if k in ACTS or k in (NODE_HIDE, NODE_SHOW) else action


def load_rules(texts):
    """the rules file into the tables above, each key made the name among texts' tokens it stands for; -> (keys,
    found)"""
    names = {}
    for t in texts:
        for n in TOK.findall(t or ""):
            names[rkey(n)] = n
    seen = [0, 0]

    def res(x):
        def one(m):
            seen[0] += 1
            seen[1] += m.group(0) in names
            return names.get(m.group(0), m.group(0))
        return HKEY.sub(one, x.replace('\\"', '"'))

    lit = r'"((?:[^"\\]|\\.)*)"'
    num = r"(-?\d+)"
    pats = {
        "CALLWORD": [lit, lit], "SEQHELPER": [lit, lit, num, lit, num],
        "SEQPHI": [lit, lit, lit, num, lit, num, lit, lit],
        "CALLOR": [lit, num, num, r"'(.)'", lit, num, lit, num, num], "ROOMTERM": [lit, lit, lit, num, num],
        "ITEMPAIR": [lit, lit, num], "FLAGPHI": [lit, lit, lit, lit], "SEQFLAG": [lit, lit, num]}
    for ln in open(OUT_PAIRS, encoding="utf-8"):
        m = re.match(r"REMAKE_(\w+)\(", ln)
        if not m:
            continue
        g = re.fullmatch(r"REMAKE_%s\(%s\)\s*" % (m.group(1), ", ".join(pats[m.group(1)])), ln)
        v = [res(x) if p == lit else x if p == r"'(.)'" else int(x) for x, p in zip(g.groups(), pats[m.group(1)])]
        kind = m.group(1)
        if kind == "CALLWORD":
            CALL_WORDS[v[0]] = v[1]
        elif kind == "SEQHELPER":
            SEQ_HELPERS[v[0]] = tuple(v[1:])
        elif kind == "SEQPHI":
            SEQ_PHI[(v[0], v[1])] = tuple(v[2:])
        elif kind == "CALLOR":
            parts = CALL_OR.setdefault(v[0], {}).setdefault(v[1], [])
            while len(parts) <= v[2]:
                parts.append([])
            k, a, aa, b, ba, val = v[3:]
            parts[v[2]].append((k, a, val) if k in "fp" else (k, a, aa, b, ba, val))
        elif kind == "ROOMTERM":
            ROOM_TERMS[(v[0], v[1])] = (v[2], v[4])
        elif kind == "ITEMPAIR":
            ITEM_PAIRS[v[0]] = (v[1], v[2])
        elif kind == "FLAGPHI":
            FLAG_PHI[(v[0], v[1])] = (v[2], v[3])
        elif kind == "SEQFLAG":
            SEQ_FLAGS[v[0]] = (v[1], v[2])
    return seen[0], seen[1]


CMP = {"==": lambda a, b: a == b, "!=": lambda a, b: a != b, ">": lambda a, b: a > b, ">=": lambda a, b: a >= b,
       "<": lambda a, b: a < b, "<=": lambda a, b: a <= b}
DEAD = "dead"  # (parse: a term that is never true)
GC_LAST = 406  # (the GameCube's last story step)


def gcnames():
    """the port's GSW/GSWF names -> numbers (include/evt/evt_story.h)"""
    p = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "include", "evt", "evt_story.h")
    m = {}
    for ln in open(p, encoding="utf-8", errors="replace"):
        g = re.match(r"\s*(GSWF?_\w+) = (\d+)", ln)
        if g:
            m[g.group(1)] = int(g.group(2))
    return m


_GCN = {}


def gcnames_cached():
    if not _GCN:
        _GCN.update(gcnames())
    return _GCN


def flagmap(path):
    """remake name -> GameCube number: hand-checked rows (evidence "manual:") and high-confidence order matches only
    (a medium order match is suspect: the remake reorders flags within a function)"""
    m = {}
    for r in csv.DictReader(open(path, encoding="utf-8-sig")):
        manual = r.get("evidence", "").startswith("manual:")
        if r["gc_number"] and (r["confidence"] == "high" or (manual and r["confidence"] == "medium")):
            m[r["remake_name"]] = int(r["gc_number"])
    return m


def flagextra(src, gswf, gsw):
    """game data's flag_manual.csv (hand-checked pairs: win over order matches; no-equivalent rows unmap; cross-type
    and guessed rows left out) and flag_arrays.csv (indexed families, the plain base+i ones)"""
    names = gcnames()
    p = os.path.join(src, "flag_manual.csv")
    if os.path.exists(p):
        for r in csv.DictReader(open(p, encoding="utf-8-sig")):
            n = names.get(r["gc_name"])
            m = gswf if r["gc_type"] == "gswf" else gsw
            if r["confidence"] == "noequiv":
                for k in [k for k, v in m.items() if v == n]:
                    del m[k]  # (no remake flag stands for it: nothing maps onto it)
                continue
            if r["confidence"] not in ("high", "medium") or r["gc_type"] != r["remake_type"] or n is None:
                continue
            for k in [k for k, v in m.items() if v == n and k != r["remake_name"]]:
                del m[k]  # (an order match that took its number)
            m[r["remake_name"]] = n
    p = os.path.join(src, "flag_arrays.csv")
    if os.path.exists(p):
        for r in csv.DictReader(open(p, encoding="utf-8-sig")):
            pat = r["remake_pattern"]
            plain = r["index_rule"].startswith("GC base+i ->") or "byte 652+i" in r["index_rule"]
            if not plain or r["gc_type"] != r["remake_type"] or "%s" in pat:
                continue  # (two bytes a value, or names built from another table)
            m = gswf if r["gc_type"] == "gswf" else gsw
            for i in range(int(r["count"])):
                m[pat % i] = int(r["gc_number"]) + i * int(r["gc_stride"] or 1)


def recflags(src):
    m = {}
    for f in ("mobj.csv", "aobj.csv"):
        p = os.path.join(src, f)
        if os.path.exists(p):
            for r in csv.DictReader(open(p, encoding="utf-8-sig")):
                m[(r["room"], r["name"])] = r.get("flag", "")
    return m


def split_top(s, sep):
    """s split at sep where no parenthesis or string is open"""
    out, depth, q, cur, i = [], 0, False, "", 0
    while i < len(s):
        ch = s[i]
        if ch == '"':
            q = not q
        elif not q and ch == "(":
            depth += 1
        elif not q and ch == ")":
            depth -= 1
        if not q and depth == 0 and s.startswith(sep, i):
            out.append(cur)
            cur, i = "", i + len(sep)
            continue
        cur += ch
        i += 1
    out.append(cur)
    return [p.strip() for p in out]


def unwrap(s):
    """s without parentheses around the whole of it"""
    s = s.strip()
    while s.startswith("(") and s.endswith(")"):
        depth, whole = 0, True
        for i, ch in enumerate(s):
            depth += ch == "("
            depth -= ch == ")"
            if depth == 0 and i < len(s) - 1:
                whole = False
                break
        if not whole:
            break
        s = s[1:-1].strip()
    return s


class Steps(dict):
    """the remake's story step names -> GameCube story values (eventflg.csv: the remake's EventFlg); .at(name, add):
    the GameCube value of the step `add` remake steps on from it (sw::ConvertNo(name, add)), None when unknown"""

    def __init__(self):
        super().__init__()
        self.index, self.bygc = {}, []

    def at(self, name, add=0):
        if name not in self.index:
            return None
        i = self.index[name] + add
        return self.bygc[i] if 0 <= i < len(self.bygc) else None


def seqgc_load(src):
    m = Steps()
    p = os.path.join(src, "eventflg.csv")
    for r in csv.DictReader(open(p, encoding="utf-8-sig")):
        m[r["name"]] = int(r["gc_sequence"])
        m.index[r["name"]] = len(m.bygc)
        m.bygc.append(int(r["gc_sequence"]))
    return m


def step_window(a, aa, b, ba, seqgc):
    """from step + add .. to step + add ("" open) -> (lo, hi) GameCube story values, or None when a step isn't known"""
    lo = seqgc.at(a, aa) if a else 0
    hi = seqgc.at(b, ba) if b else GC_LAST
    return None if lo is None or hi is None else (lo, hi)


def helper_window(h, seqgc):
    """a SEQ_HELPERS entry -> (lo, hi) GameCube story values, or None when a step isn't known"""
    return step_window(*h, seqgc)


def parse(cond, gswf, gsw, room="", me="", rflags=None, seqgc=None):
    """-> dict of tests, None when a term can't be tested, or DEAD when a term is never true. t["seq"]: the
    SEQ_HELPERS windows the row must be in (pos 1) or out of (pos 0), (lo, hi, pos)"""
    t = {"flags": [], "words": [], "peach": -1, "koopa": -1, "bero": [], "map": [], "seq": [], "items": []}
    cond = unwrap(cond)
    if "||" in cond and len(split_top(cond, "||")) > 1 or "<complex>" in cond:
        return None
    untestable = False

    def side(k, v):
        if t[k] >= 0 and t[k] != v:
            return False  # (never true)
        t[k] = v
        return True

    for term in split_top(cond, "&&"):
        term = unwrap(term)
        if (room, term) in ROOM_TERMS:
            name, v = ROOM_TERMS[(room, term)]
            if name.startswith("seq:"):  # (a story window from that step on)
                w = step_window(name[4:], 0, "", 0, seqgc or Steps())
                if w is None:
                    untestable = True
                    continue
                t["seq"].append((w[0], w[1], v))
            elif name:
                t["flags"].append((gcnames_cached()[name], v))
            continue
        if term == "always" or re.fullmatch(r"seq (?:[<>=!]=?|) ?STG\w+(?:\.\.STG\w+)?", term) or \
                re.fullmatch(r"seq STG\w+\.\.STG\w+", term):
            continue
        m = re.fullmatch(r"(-?\d+) " + OPRE + r" (-?\d+)", term)
        if m:
            if not CMP[m.group(2)](int(m.group(1)), int(m.group(3))):
                return DEAD
            continue
        m = re.fullmatch(r'gmap::GetMapId\(\) (==|!=) "([^"]*)"', term) or \
            re.fullmatch(r'"([^"]*)" (==|!=) gmap::GetMapId\(\)', term)
        if m:
            op, name = (m.group(1), m.group(2)) if term.startswith("gmap") else (m.group(2), m.group(1))
            if (name == room) != (op == "=="):
                return DEAD
            continue
        m = re.fullmatch(r'(!?)item::CheckPouch\("(\w+)"\)', term)
        if m:  # (the GameCube player carries that key item)
            if m.group(2) not in ITEM_PAIRS:
                untestable = True
                continue
            t["items"].append((ITEM_PAIRS[m.group(2)][1], 0 if m.group(1) else 1))
            continue
        m = re.fullmatch(r'(!?)mobj::GetHandle\("([^"]+)"\)\.IsValid\(\)', term)
        if m and m.group(2) == me:  # (the row's own record: there in its room)
            if m.group(1):
                return DEAD
            continue
        m = re.fullmatch(r'seq ' + OPRE + r' sw::ConvertNo\("(\w+)"(?:, (-?\d+))?\)', term)
        if m:  # (the step `offset` remake steps on: a window)
            op, step, add = m.group(1), m.group(2), int(m.group(3) or 0)
            win = {"==": (step, add, step, add, 1), "!=": (step, add, step, add, 0), "<=": ("", 0, step, add, 1),
                   "<": ("", 0, step, add - 1, 1), ">=": (step, add, "", 0, 1), ">": (step, add + 1, "", 0, 1)}[op]
            w = step_window(*win[:4], seqgc or Steps())
            if w is None:
                untestable = True
                continue
            t["seq"].append((w[0], w[1], win[4]))
            continue
        m = re.fullmatch(r"(!?)(\w+::\w+\(\))", term)
        if m and m.group(2) in SEQ_HELPERS:
            win = helper_window(SEQ_HELPERS[m.group(2)], seqgc or Steps())
            if win is None:
                untestable = True
                continue
            t["seq"].append((win[0], win[1], 0 if m.group(1) else 1))
            continue
        m = re.fullmatch(r"(!?)(GSWF_\w+)", term)
        if m and m.group(2) in SEQ_FLAGS:
            w = step_window(SEQ_FLAGS[m.group(2)][0], SEQ_FLAGS[m.group(2)][1], "", 0, seqgc or Steps())
            if w is None:
                untestable = True
                continue
            t["seq"].append((w[0], w[1], 0 if m.group(1) else 1))
            continue
        if m:
            if m.group(2) not in gswf:
                untestable = True
                continue
            t["flags"].append((gswf[m.group(2)], 0 if m.group(1) else 1))
            continue
        m = re.fullmatch(r'(!?)mobj::CheckFlag\(mobj::GetHandle\("([^"]+)"\)\)', term)
        if m:
            f = (rflags or {}).get((room, me if m.group(2) == "me" else m.group(2)), "")
            if f in SEQ_FLAGS:
                w = step_window(SEQ_FLAGS[f][0], SEQ_FLAGS[f][1], "", 0, seqgc or Steps())
                if w is None:
                    untestable = True
                    continue
                t["seq"].append((w[0], w[1], 0 if m.group(1) else 1))
                continue
            if f not in gswf:
                untestable = True
                continue
            t["flags"].append((gswf[f], 0 if m.group(1) else 1))
            continue
        m = re.fullmatch(r"(!?)player::Is(Peach|Koopa|Mario)Side\(\)", term)
        if m:
            k = m.group(2).lower()
            v = 0 if m.group(1) else 1
            if k == "mario":
                if v == 1:  # (neither Peach nor Bowser)
                    if not side("peach", 0) or not side("koopa", 0):
                        return DEAD
                    continue
                untestable = True  # (Peach or Bowser: not one AND)
                continue
            if not side(k, v):
                return DEAD
            continue
        w = None
        m = re.fullmatch(r"(-?\d+) " + OPRE + " " + WNAME, term)
        if m:
            w = (m.group(3), 0, 0, FLIP[m.group(2)], int(m.group(1)))
        m = m or re.fullmatch(WNAME + " " + OPRE + r" (-?\d+)", term)
        if m and w is None:
            w = (m.group(1), 0, 0, m.group(2), int(m.group(3)))
        m2 = re.fullmatch(r"\(\(" + WNAME + r" \+ (-?\d+)\) % (\d+)\) " + OPRE + r" (-?\d+)", term) or \
            re.fullmatch(r"\(" + WNAME + r" \+ (-?\d+)\) % (\d+) " + OPRE + r" (-?\d+)", term)
        if m2:
            w = (m2.group(1), int(m2.group(2)), int(m2.group(3)), m2.group(4), int(m2.group(5)))
        m3 = re.fullmatch(r"\(" + WNAME + r" \+ (-?\d+)\) " + OPRE + r" (-?\d+)", term)
        if m3:
            w = (m3.group(1), int(m3.group(2)), 0, m3.group(3), int(m3.group(4)))
        if w is not None:
            if w[0] not in gsw:
                untestable = True
                continue
            t["words"].append((gsw[w[0]], w[1], w[2], OPS[w[3]], w[4]))
            continue
        m = re.fullmatch(r'(gmap::GetEntryBeroName|pouch::GetMapName)\(\) (==|!=) "([^"]*)"', term)
        m = m and (m.group(1), m.group(2), m.group(3))
        m2 = re.fullmatch(r'"([^"]*)" (==|!=) (gmap::GetEntryBeroName|pouch::GetMapName)\(\)', term)
        m = m or (m2 and (m2.group(3), m2.group(2), m2.group(1)))
        if m:
            t["bero" if m[0] == "gmap::GetEntryBeroName" else "map"].append(("=" if m[1] == "==" else "!") + m[2])
            continue
        untestable = True
    for k in ("bero", "map"):  # (an "==" decides alone)
        eq = [x for x in t[k] if x[0] == "="]
        if eq:
            if len(set(eq)) > 1 or any(x[1:] == eq[0][1:] for x in t[k] if x[0] == "!"):
                return DEAD  # (never true)
            t[k] = eq[:1]
    if untestable:
        return None
    if len(t["bero"]) > NBERO or len(t["map"]) > NMAP or len(t["flags"]) > NFLAGS or len(t["words"]) > NWORDS or \
            len(t["items"]) > NITEMS:
        return None
    return t


def cut(ranges, lo, hi, keep):
    """ranges (sorted, apart) with lo..hi kept (keep) or taken out"""
    out = []
    for a, b in ranges:
        if keep:
            if max(a, lo) <= min(b, hi):
                out.append((max(a, lo), min(b, hi)))
        else:
            if a < lo:
                out.append((a, min(b, lo - 1)))
            if b > hi:
                out.append((max(a, hi + 1), b))
    return out


def call_or_parts(call, pos, seqgc):
    """a CALL_OR call's parts as (AND terms, window cuts), None when a step isn't known"""
    out = []
    for part in CALL_OR[call].get(pos, []):
        terms, cuts = [], []
        for lit in part:
            if lit[0] == "f":
                terms.append(("" if lit[2] else "!") + lit[1])
            elif lit[0] == "p":
                terms.append(("" if lit[2] else "!") + "player::Is%sSide()" % lit[1])
            elif lit[0] == "t":
                terms.append(lit[1])  # (a term as written)
            else:
                w = step_window(lit[1], lit[2], lit[3], lit[4], seqgc)
                if w is None:
                    return None
                cuts.append((w[0], w[1], lit[5]))
        out.append((terms, cuts))
    return out


def variants(part, func, seqgc):
    """the part as (text, extra window cuts): a SEQ_PHI phi of its function is split at its window; a CALL_OR call
    (or its "!") among the part's AND terms becomes one variant per part of it; None when a step isn't known"""
    for (fn, phi), (pos, neg) in sorted(FLAG_PHI.items()):  # (the .inc's order)
        if fn == func:
            part = part.replace("!" + phi, neg).replace(phi, pos)
    out = [(part, [])]
    for (fn, phi), (a, aa, b, ba, inside, outside) in sorted(SEQ_PHI.items()):  # (the .inc's order)
        if fn != func or phi not in part:
            continue
        w = step_window(a, aa, b, ba, seqgc)
        if w is None:
            return None
        lo, hi = w
        out = [(txt.replace(phi, inside), cuts + [(lo, hi, 1)]) for txt, cuts in out] + \
              [(txt.replace(phi, outside), cuts + [(lo, hi, 0)]) for txt, cuts in out]
    for call in sorted(CALL_OR):  # (the .inc's order)
        nxt = []
        while out:
            txt, cuts = out.pop(0)
            terms = split_top(unwrap(txt), "&&")
            at = [i for i, x in enumerate(terms) if unwrap(x) in (call, "!" + call) and
                  (0 if unwrap(x).startswith("!") else 1) in CALL_OR[call]]
            if not at:
                nxt.append((txt, cuts))
                continue
            i = at[0]
            ors = call_or_parts(call, 0 if unwrap(terms[i]).startswith("!") else 1, seqgc)
            if ors is None:
                return None
            out = [(" && ".join(terms[:i] + ands + terms[i + 1:]) or "always", cuts + more) for ands, more in ors] + out
        out = nxt
    return out


def clip_layer(args):
    """a record's chr::ChangeAnime clip's layer (its 3rd argument), None when the args aren't "clip | layer ..." """
    m = re.match(r'"[^"]*" \| (-?\d+)(?: |$)', args)
    return int(m.group(1)) if m else None


def build(rows, pick, gswf, gsw, rflags, seqgc):
    """rows -> (table lines, kept, skipped): pick(row) gives (room, name, act, arg) or None"""
    per, bad = {}, set()
    for r in rows:
        got = pick(r)
        if got is None:
            continue
        room, rec, act, arg = got
        lay = (clip_layer(r["args"]) or 0) if act == "C" else 0  # (each layer keeps its own last clip)
        m = re.match(r"(?:mobj|aobj):([^.]+)\.", r.get("entry", ""))
        me = m.group(1) if m else rec  # ("me": the record whose script runs it)
        key = (room, rec)
        parts = split_top(unwrap(r["condition"]), "||")
        seqs = r["gc_seq"].split()
        if len(parts) > 1 and len(seqs) != len(parts):
            bad.add(key)  # (can't tell which story window is which part's)
            continue
        out = []
        for i, part in enumerate(parts):
            ranges = []
            for g in ([seqs[i]] if len(parts) > 1 else seqs):
                lo, _, hi = g.partition("-")
                ranges.append((int(lo), int(hi or lo)))
            vs = variants(part, r.get("func", ""), seqgc)
            if vs is None or not ranges:
                out = None
                break
            lo, hi = min(a for a, _ in ranges), max(b for _, b in ranges)
            if len(ranges) > 1 and any(b + 1 < a for (_, b), (a, _) in zip(sorted(ranges), sorted(ranges)[1:])):
                out = None  # (two windows apart)
                break
            for txt, cuts in vs:
                t = parse(txt, gswf, gsw, room, me, rflags, seqgc)
                if t is None:
                    out = None
                    break
                if t is DEAD:
                    continue  # (never true: no rows)
                win = [(lo, hi)]
                for a, b, keep in cuts + t["seq"]:
                    win = cut(win, a, b, keep)
                out.extend((act, arg, lay, a, b, t) for a, b in win)
            if out is None:
                break
        if out is None:
            bad.add(key)
            continue
        if out:
            per.setdefault(key, []).extend(out)
    lines = []
    kept = 0
    for (room, rec), lst in sorted(per.items()):
        if (room, rec) in bad:
            continue
        kept += 1
        for act, arg, lay, lo, hi, t in lst:
            b = (t["bero"] + [""] * NBERO)[:NBERO]
            mp = (t["map"] + [""] * NMAP)[:NMAP]
            fl = (t["flags"] + [(-1, 1)] * NFLAGS)[:NFLAGS]
            wd = (t["words"] + [(-1, 0, 0, 0, 0)] * NWORDS)[:NWORDS]
            it = (t["items"] + [(-1, 1)] * NITEMS)[:NITEMS]
            lines.append('    {"%s", "%s", \'%s\', "%s", %d, %d, %d, {%s}, {%s}, %d, %d, {%s}, {%s}, {%s}},' % (
                room, rec, act, arg, lay, lo, hi, ", ".join("{%d, %d}" % f for f in fl),
                ", ".join("{%d, %d, %d, %d, %d}" % w for w in wd), t["peach"], t["koopa"],
                ", ".join('"%s"' % x for x in b), ", ".join('"%s"' % x for x in mp),
                ", ".join("{%d, %d}" % x for x in it)))
    return lines, kept, len(bad)


def pick_record(r):
    kind, _, rec = r["target"].partition(":")
    if kind not in ("mobj", "aobj") or akey(r["action"]) not in ACTS:
        return None
    act, arg = ACTS[akey(r["action"])], ""
    if act == "C":
        m = re.match(r'"(C\d+)"', r["args"])
        if not m:
            return None  # (a move or another clip: not a resting state)
        arg = m.group(1)
    return r["room"], rec, act, arg


def pick_node(r):
    """the room model's node hide / show "Node" | 1: its own bones; and chr::ChangeAnime on the room model itself
    (gmap::GetHandle() or chr::GetHandle("<room>")): its resting clip, as the record "@map" ('C', the clip)"""
    if not r["target"] and r["action"] == "chr::ChangeAnime":
        m = re.match(r'(?:gmap::GetHandle\(\)|chr::GetHandle\("%s"\))\s*\|\s*"([^"]+)"' % re.escape(r["room"]), r["args"])
        return (r["room"], "@map", "C", m.group(1)) if m else None
    if r["target"] or akey(r["action"]) not in (NODE_HIDE, NODE_SHOW):
        return None
    m = re.match(r'"([^"]+)"', r["args"])
    if not m:
        return None
    return r["room"], m.group(1), "H" if akey(r["action"]) == NODE_HIDE else "S", ""


ROWDOC = (" * Each row: {remake room, %s, 'S' show / 'H' hide%s, %s, its layer (chr::ChangeAnime's 3rd argument;\n"
          " * each layer keeps its own last clip), GameCube story lo, hi, {GSWF (-1 none), its\n"
          " * wanted value} x4, {GSW (-1 none), add, mod (0 none), op (== != > >= < <=), value} x12 ((GSW + add) %% mod\n"
          " * op value), Peach's turn (-1 any, 0 not, 1 yes), Bowser's turn (the same), entry bero tests (\"=name\" /\n"
          " * \"!name\", empty none) x4, GameCube map tests x4, {GameCube item (-1 none), carried 1 / not 0} x2}, in script order (a condition's \"||\" parts are rows of\n"
          " * their own; a SEQ_HELPERS / SEQ_PHI window can cut one into more).\n")


def main():
    gswf, gsw = flagmap(os.path.join(SRC, "gswf_map.csv")), flagmap(os.path.join(SRC, "gsw_map.csv"))
    flagextra(SRC, gswf, gsw)
    rflags = recflags(SRC)
    seqgc = seqgc_load(SRC)
    rows = list(csv.DictReader(open(os.path.join(SRC, "conditions", "states.csv"), encoding="utf-8-sig")))
    texts = [v for r in rows for v in r.values()] + list(gswf) + list(gsw) + list(rflags.values()) + list(seqgc)
    for f in ("gswf_map.csv", "gsw_map.csv"):
        texts += [r["remake_name"] for r in csv.DictReader(open(os.path.join(SRC, f), encoding="utf-8-sig"))]
    keys, found = load_rules(texts)
    print(f"{found} of the rules' {keys} keys are names in the dump ({os.path.normpath(OUT_PAIRS)})")
    names = gcnames()
    for call, word in CALL_WORDS.items():
        gsw[call] = names[word]
    if TABLES is None:
        return
    for out, pick, what in ((OUT, pick_record, "records"), (OUT_NODES, pick_node, "nodes")):
        lines, kept, bad = build(rows, pick, gswf, gsw, rflags, seqgc)
        doc = ROWDOC % (("record", " / 'C' resting clip", "clip") if what == "records" else
                        ("the room model's bone (its node hide / show)", "", "\"\""))
        hdr = ("/* GENERATED by tools/port/gen_remake_states.py from the remake's room scripts (decoded by the game-data\n"
               " * owner from the player's dump; names and numbers only).\n" + doc +
               " * %d %s (%d rows); %d %s left to the old path (a row the port can't test). */\n"
               % (kept, what, len(lines), bad, what))
        with open(out, "w", newline="\n") as f:
            f.write(hdr + "\n".join(lines) + "\n")
        print(f"{kept} {what}, {len(lines)} rows, {bad} {what} skipped -> {os.path.normpath(out)}")


if __name__ == "__main__":
    main()
