#!/usr/bin/env python3
"""The remake's names as one-way keys: nothing the remake names is kept in the tree in plain text.

Paper Cut's remake look reads the player's own copy of the remake on their device. The tables that pair the game's
things with the remake's (sounds, models, records, effects, clips, bones, text labels, script calls) keep each remake
name as a key, "#h" + the 64-bit FNV-1a of the name in hex; the game finds the name again among the identifiers in
the player's own files (port/remake_names.h, port/src/common/remake_names_pc.c). This tool:

  --dict            reads the remake files on this PC ($TTYD_REMAKE_ROMFS) the way the game does and keeps the names
                    the tree uses in a local cache (local-docs/remake_names_dict.pkl: never committed)
  --report          lists the plain remake names left in the tree, by file (needs --dict's cache)
  --hash FILE...    writes those names in FILE as keys (C, C++ and Python: in strings and comments only)
  --keys            writes port/src/common/remake_name_keys.inc: every key the tree holds (the game's wanted list)
  --lint-hashes     writes tools/port/remake_names_lint.txt: sha256[:16] of every name --report found (so the lint
                    knows them without repeating them)
  --resolve TEXT    prints TEXT with its keys made names again (this PC's cache)
  --prefix TEXT     prints the "#p" key of a name prefix (port/remake_names.h rtNamePrefixIs)

The lint (ctest remake_names_lint: tools/port/remake_names_lint.py) fails on any name of that list in plain text,
and on remake_name_keys.inc being out of date.

  python -I tools/port/remake_names.py --dict
  python -I tools/port/remake_names.py --hash port/src/common/remake_sfx_pairs_pc.c
"""
import argparse
import hashlib
import os
import pickle
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import local_paths  # noqa: E402,F401  (this machine's paths: git-ignored local-docs/paths.env)

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, "..", ".."))
CACHE = os.path.join(REPO, "local-docs", "remake_names_dict.pkl")
KEYS_INC = "port/src/common/remake_name_keys.inc"
LINT_TXT = "tools/port/remake_names_lint.txt"

TOKB = re.compile(rb"[A-Za-z_][A-Za-z0-9_]*")
TOK = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")
KEY = re.compile(r"#[hp][0-9a-f]{16}")
# the decomp (the GameCube game's own names): a name there is the game's, never hashed
GC_DIRS = ("src/", "include/", "rels/", "config/", "libs/")
# where the game reads names before play (remake_names_scan.inc: the same list) and where readers meet them in play
PREP = ("data/", "script/", "sound/data/", "effect/", "msg/US_English_Final/", "ui/")
PREP_SKIP = ("ui/gallery/", "ui/demo/")
SEEN = ("character/", "mobj/", "gobj/", "map/", "item/")
SAR = "sound/sound.bfsar"
TEXT_EXT = (".c", ".cc", ".cpp", ".h", ".hpp", ".inc", ".py", ".json", ".tsv", ".txt", ".md", ".csv", ".cmake", ".mm")


def fnv(b):
    h = 0xCBF29CE484222325
    for ch in b:
        h = ((h ^ ch) * 0x100000001B3) & 0xFFFFFFFFFFFFFFFF
    return h


def key(name):
    return "#h%016x" % fnv(name.encode("utf-8"))


def git_files():
    out = subprocess.run(["git", "-C", REPO, "ls-files", "-z"], capture_output=True, check=True).stdout
    return [p for p in out.decode("utf-8", "replace").split("\0") if p]


def runs(data):
    """the game's identifier runs (remake_names_pc.c scanBytes): each run of 2+ that doesn't start with a digit, and
    the run without its first byte when it is longer than 3"""
    for m in TOKB.finditer(data):
        t = m.group(0)
        if len(t) >= 2:
            yield t
            if len(t) > 3:
                yield t[1:]


def read(path):
    d = open(path, "rb").read()
    if d[:4] == b"\x28\xb5\x2f\xfd":
        from compression import zstd
        d = zstd.decompress(d)
    return d


def gc_names():
    names = set()
    for rel in git_files():
        if rel.startswith(GC_DIRS) and rel.endswith(TEXT_EXT + (".s",)):
            try:
                names |= set(TOK.findall(open(os.path.join(REPO, rel), encoding="utf-8", errors="replace").read()))
            except OSError:
                pass
    disc = os.path.join(REPO, "orig", "G8ME01", "files")  # (the disc's files: their names and the names in them)
    for r, ds, fs in os.walk(disc):
        for x in ds + fs:
            names |= set(TOK.findall(x))
        for x in fs:
            try:
                names |= set(t.decode("latin-1") for t in runs(open(os.path.join(r, x), "rb").read()))
            except OSError:
                pass
    iso = os.environ.get("TTYD_ISO")  # (the disc image itself: every name in the GameCube game's files)
    if iso and os.path.isfile(iso):
        with open(iso, "rb") as f:
            tail = b""
            while True:
                chunk = f.read(64 << 20)
                if not chunk:
                    break
                buf = tail + chunk
                names |= set(t.decode("latin-1") for t in runs(buf))
                tail = buf[-256:]
    for t in list(names):  # (and every tail after an underscore: btlgrp_tou_tou_rank_1 names tou_rank_1)
        i = t.find("_", 1)
        while 0 < i < len(t) - 2:
            names.add(t[i + 1:])
            i = t.find("_", i + 1)
    return names | ALLOW


# kept plain on purpose: format and library words (AngelScript's operators and opcodes, the MSBT magic, Tegra's
# GOBs, locale codes), the reader's own file paths it must open before any name is known (the release check), our
# own shot and set picture names, and English words the tables use as words; also BFRES's texture-matrix shader
# parameter (texsrt0) and BFFNT's kerning section (KRNG), C enum suffixes our generator skips (_MAX, _END), English
# words our material classifier and music report use as words (Decal, Puddle, Liquid, Seam)
ALLOW = set("""
texsrt0 KRNG _MAX _END Decal Puddle Liquid Seam
MsgStdBn GOBs Hans Hant opMul opAdd opSub opNeg opDiv opAssign opImplConv opEquals ttOut ttOr beh0 SetV4 SetV8 fTOu
dTOu dTOi dTOf SUBi SUBd ADDf ADDi ADDSi POWu ObjInfo sbTOi swTOi ubTOi uwTOi TYPEID
US_English_Final data_ui data_Item data_Aobj data_sndSystem data_model_npc data_character_item data_character_npc
data_MapLink data_BattleUnitParts
map_open hammer_hit tab_4 party_change e2e2e Guest Hotel River Pond Fountain Slit rot_y hide_list stage_global
""".split())


def ours():
    """words of the port's own text (the English lines of the language files): never remake names"""
    words = set()
    lang = os.path.join(REPO, "port", "assets", "lang")
    for r, ds, fs in os.walk(lang):
        for x in fs:
            if x.endswith(".txt"):
                words |= set(TOK.findall(open(os.path.join(r, x), encoding="utf-8", errors="replace").read()))
    return words


def build_dict(romfs):
    """name -> 'prep' (found by the game's scan before play) or 'seen' (found when a reader loads the file)"""
    want = set()
    for rel in git_files():
        if rel.endswith(TEXT_EXT) and not rel.startswith(GC_DIRS):
            try:
                want |= set(TOKB.findall(open(os.path.join(REPO, rel), "rb").read()))
            except OSError:
                pass
    found = {}
    for r, ds, fs in os.walk(romfs):
        relr = os.path.relpath(r, romfs).replace(os.sep, "/")
        relr = "" if relr == "." else relr + "/"
        for x in fs:
            rel = relr + x
            prep = rel.startswith(PREP) and not rel.startswith(PREP_SKIP)
            seen = rel.startswith(SEEN) or rel == SAR
            for t in runs(rel.encode("utf-8")):  # every file's path: its folders' and its own names
                if t in want:
                    found[t] = "prep"
            if not (prep or seen) or rel.startswith(("movie/", "sound/stream/")):
                continue
            tag = "prep" if prep else "seen"
            try:
                data = read(os.path.join(r, x))
            except Exception:  # noqa: BLE001  (a file the game can't read either)
                continue
            for t in set(runs(data)):
                if t in want and found.get(t) != "prep":
                    found[t] = tag
    return {t.decode(): v for t, v in found.items()}


def in_scope(rel):
    """the files that hold remake names: the remake look's code, tables, tools, rows and docs"""
    low = rel.lower()
    return ("remake" in low or low.startswith(("tests/port/remake_score/", "tests/port/testpass/rm")) or
            "/rm_" in low or "_rm." in low or "_rm_" in low)


def path_names(romfs):
    names = set()
    for r, ds, fs in os.walk(romfs):
        for x in ds + fs:
            names |= set(TOK.findall(x))
    return names


CODE_ID = re.compile(r'"(?:[^"\\\n]|\\.)*"|//[^\n]*|/\*.*?\*/|#[^\n]*', re.S)


def code_identifiers():
    """identifiers the port's own code uses (outside strings and comments): ours, never remake names"""
    ids = set()
    for rel in git_files():
        if rel.endswith((".c", ".cc", ".cpp", ".h", ".hpp", ".mm", ".py")) and not rel.startswith(GC_DIRS):
            try:
                text = open(os.path.join(REPO, rel), encoding="utf-8", errors="replace").read()
            except OSError:
                continue
            ids |= set(TOK.findall(CODE_ID.sub(" ", text)))
    return ids


def name_like(t):
    """a name by its shape: parts joined by "_", digits, or a capital inside; not one plain word"""
    return "_" in t.strip("_") or any(c.isdigit() for c in t) or any(c.isupper() for c in t[1:])


def remake_names():
    """name -> 'data' (a remake name wherever it is) or 'name' (only where it reads as a name: comments)"""
    if not os.path.exists(CACHE):
        sys.exit("no %s: run --dict first (needs TTYD_REMAKE_ROMFS)" % CACHE)
    sel = CACHE.replace(".pkl", "_sel.pkl")
    if os.path.exists(sel) and os.path.getmtime(sel) > os.path.getmtime(CACHE):
        return pickle.load(open(sel, "rb"))  # (the first pick, made before any name was written as a key)
    romfs = os.environ.get("TTYD_REMAKE_ROMFS")
    d = pickle.load(open(CACHE, "rb"))
    stop = gc_names() | ours() | code_identifiers()
    paths = path_names(romfs) if romfs and os.path.isdir(romfs) else set()
    out = {}
    for t in d:
        if len(t) < 3 or t in stop or (t.isalpha() and t.islower()) or t.endswith("_"):
            continue
        caps = t.upper() == t and "_" not in t
        if caps and t not in paths:
            continue  # (BNTX, AAC: words of formats and tools, not the remake's names; its model codes are paths)
        out[t] = "name" if name_like(t) or caps else "data"
    pickle.dump(out, open(sel, "wb"))
    return out


# ---------------------------------------------------------------- where names are written as keys
STR_C = re.compile(r'(?P<s>"(?:[^"\\\n]|\\.)*")|(?P<c>//[^\n]*|/\*.*?\*/)', re.S)
STR_PY = re.compile(r'(?P<s>"""(?:.|\n)*?"""|' + r"'''(?:.|\n)*?'''" + r'|"(?:[^"\\\n]|\\.)*"|' +
                    r"'(?:[^'\\\n]|\\.)*')|(?P<c>#[^\n]*)")


def spans(rel, text):
    """(start, end, is_comment) of the parts names are written in"""
    if rel.endswith((".c", ".cc", ".cpp", ".h", ".hpp", ".inc", ".mm")):
        rx = STR_C
    elif rel.endswith(".py"):
        rx = STR_PY
    else:
        return [(0, len(text), rel.endswith(".md"))]
    return [(m.start(), m.end(), m.group("c") is not None) for m in rx.finditer(text)]


def wanted(t, comment, names):
    k = names.get(t)
    return k is not None and (k == "name" or not comment)


def hash_text(rel, text, names):
    out, at, n = [], 0, 0
    for a, b, comment in spans(rel, text):
        out.append(text[at:a])

        def sub(m):
            nonlocal n
            if wanted(m.group(0), comment, names):
                n += 1
                return key(m.group(0))
            return m.group(0)
        out.append(TOK.sub(sub, text[a:b]))
        at = b
    out.append(text[at:])
    return "".join(out), n


def plain_left(rel, text, names):
    return [m.group(0) for a, b, comment in spans(rel, text) for m in TOK.finditer(text, a, b)
            if wanted(m.group(0), comment, names)]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--dict", action="store_true")
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--hash", nargs="+")
    ap.add_argument("--keys", action="store_true")
    ap.add_argument("--lint-hashes", action="store_true")
    ap.add_argument("--resolve")
    ap.add_argument("--prefix")
    a = ap.parse_args()
    if a.prefix:
        print("#p%016x" % fnv(a.prefix.encode()))
    if a.dict:
        romfs = os.environ.get("TTYD_REMAKE_ROMFS")
        if not romfs or not os.path.isdir(romfs):
            sys.exit("set TTYD_REMAKE_ROMFS (local-docs/paths.env) to the remake's RomFS folder")
        d = build_dict(romfs)
        os.makedirs(os.path.dirname(CACHE), exist_ok=True)
        pickle.dump(d, open(CACHE, "wb"))
        print("%d names the tree uses (%d found only when a reader loads the file)" %
              (len(d), sum(1 for v in d.values() if v == "seen")))
    if a.resolve:
        d = pickle.load(open(CACHE, "rb"))
        back = {key(t): t for t in d}
        print(KEY.sub(lambda m: back.get(m.group(0), m.group(0)), a.resolve))
    if a.report or a.hash or a.lint_hashes:
        names = remake_names()
        if a.hash:
            for rel in a.hash:
                rel = rel.replace("\\", "/")
                p = os.path.join(REPO, rel)
                text = open(p, encoding="utf-8", newline="").read()
                new, n = hash_text(rel, text, names)
                if n:
                    open(p, "w", encoding="utf-8", newline="").write(new)
                print("%6d %s" % (n, rel))
        if a.report:
            tot = 0
            for rel in git_files():
                if not rel.endswith(TEXT_EXT) or rel.startswith(GC_DIRS) or rel == LINT_TXT or not in_scope(rel):
                    continue
                try:
                    text = open(os.path.join(REPO, rel), encoding="utf-8", errors="replace").read()
                except OSError:
                    continue
                hits = plain_left(rel, text, names)
                if hits:
                    tot += len(hits)
                    print("%6d %s  %s" % (len(hits), rel, " ".join(sorted(set(hits))[:6])))
            print("total", tot)
        if a.lint_hashes:
            hs = sorted("%s %s" % (names[t][0], hashlib.sha256(t.encode()).hexdigest()[:16]) for t in names)
            with open(os.path.join(REPO, LINT_TXT), "w", encoding="utf-8", newline="\n") as f:
                f.write("# sha256[:16] of the remake's names the tree once held in plain text (tools/port/remake_names.py "
                        "--lint-hashes): remake_names_lint.py fails on any of them. n: a name anywhere; d: a plain "
                        "word that is a remake name in data (strings, table fields), not in comments\n")
                f.write("\n".join(hs) + "\n")
            print("%d hashes -> %s" % (len(hs), LINT_TXT))
    if a.keys:
        keys = set()
        for rel in git_files():
            if rel.endswith(TEXT_EXT) and rel != KEYS_INC and rel.startswith(("port/", "tests/")):
                try:
                    keys |= set(k for k in KEY.findall(open(os.path.join(REPO, rel), encoding="utf-8",
                                                            errors="replace").read()) if k[1] == "h")
                except OSError:
                    pass
        with open(os.path.join(REPO, KEYS_INC), "w", encoding="utf-8", newline="\n") as f:
            f.write("/* GENERATED by tools/port/remake_names.py --keys: every remake-name key the tree holds (the names "
                    "the game\n * looks for in the player's own remake files: port/src/common/remake_names_pc.c). "
                    "Never edit by hand. */\n")
            for k in sorted(keys):
                f.write("RN_KEY(0x%sull)\n" % k[2:])
        print("%d keys -> %s" % (len(keys), KEYS_INC))
    return 0


if __name__ == "__main__":
    sys.exit(main())
