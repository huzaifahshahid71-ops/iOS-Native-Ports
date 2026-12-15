#!/usr/bin/env python3
"""pm64_sfx_lint: no Paper Mario 64 partner move starts a looping TTYD sound and leaves it on.

A PM64 move names its sounds "SOUND_X|SFX_Y": PM64's sound with a TTYD stand-in (port/include/port/pm64_sfx.h); the
stand-in plays (silently under PM64's, or heard when no ROM's sounds play) and its life is the sound's. A stand-in
that loops in TTYD (the game keeps its id and stops it: SFX_BTL_STAGE_FALL_WATER1, eff_fall.c's) started with no id
kept never stops: Water Block's water played on through the battle (0.6.0 playtest).

It reads the sources, no build or game:
  - the loops: every TTYD sound the decompiled game keeps the id of (evt_snd_sfxon / evt_snd_sfxon_3d /
    btlevtcmd_snd_se with a variable for the id, `x = psndSFXOn...("SFX_Y"...)`), and KNOWN_LOOPS;
  - the moves (port/src/common/pm64_moves/*.inc, pm64_partner_pc.c): each sound started without its id kept (evt_snd_sfxon ..., 0 / EVT_NULLPTR; psndSFXOn(...) as a statement), its stand-in (a #define resolved).
A started loop whose id isn't kept is a mismatch. In game, the move sweep's watch says the same at run time
("[movesweep] <move>: a sound left playing: <name>", story_test_aurora.c; the partner_moves_all rows forbid it).
Exit 1 on a mismatch, 0 when none.

  python tools/port/pm64_sfx_lint.py [-v]
"""
import glob
import os
import re
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
COMMON = os.path.join(ROOT, "port", "src", "common")

# loops the scan can't see (a name held in a variable first)
KNOWN_LOOPS = {
    "SFX_BTL_STAGE_FALL_WATER1": "eff_fall.c keeps it (e->sfx) and stops it",
}

SOUND_CALL = re.compile(
    r"CALL\(\s*(evt_snd_sfxon(?:_3d)?|btlevtcmd_snd_se)\s*,(.*?)\)\s*$", re.M)
KEPT_C = re.compile(r"[\w\]\)>.-]+\s*=\s*psndSFXOn(?:_3D|Vol)?\(\s*(?:\(const char\*\))?\s*(?:SFX_NAME_WORD\()?\s*\"(SFX_\w+)\"")
CALL_C = re.compile(r"\bpsndSFXOn(?:_3D|Vol)?\(")
STR = re.compile(r"\"([^\"]*)\"")


def args_of(text):
    """the top-level comma-separated arguments of a call's inside"""
    out, depth, cur = [], 0, ""
    for ch in text:
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


def is_kept(arg):
    a = arg.strip()
    return not (a in ("0", "EVT_NULLPTR", "NULL", "") or a.startswith("EVT_NULLPTR"))


def defines(text):
    return {m.group(1): m.group(2) for m in re.finditer(r"^#define\s+(\w+)\s+(\"[^\"]*\")", text, re.M)}


def names_in(expr, defs):
    """the string an expression spells ("SOUND_X|" PM64_WATER_SFX, a ? b : c gives both)"""
    for k, v in defs.items():
        expr = re.sub(r"\b%s\b" % k, v, expr)
    out = []
    for part in re.split(r"[?:]", expr):
        s = "".join(STR.findall(part))
        if s:
            out.append(s)
    return out


def stand_in(name):
    return name.split("|", 1)[1] if "|" in name else name


def loops():
    found = dict(KNOWN_LOOPS)
    for path in glob.glob(os.path.join(ROOT, "src", "**", "*.c"), recursive=True):
        text = open(path, encoding="utf-8", errors="replace").read()
        for m in SOUND_CALL.finditer(text):
            a = args_of(m.group(2))
            if m.group(1) == "btlevtcmd_snd_se":
                name, kept = (a[1] if len(a) > 1 else ""), (a[-1] if len(a) > 4 else "0")
            else:
                name, kept = a[0], a[-1]
            n = STR.findall(name)
            if n and n[0].startswith("SFX_") and is_kept(kept):
                found.setdefault(n[0], os.path.relpath(path, ROOT).replace("\\", "/") + " keeps it")
        for m in KEPT_C.finditer(text):
            found.setdefault(m.group(1), os.path.relpath(path, ROOT).replace("\\", "/") + " keeps it")
    return found


def main():
    verbose = "-v" in sys.argv
    loop = loops()
    files = sorted(glob.glob(os.path.join(COMMON, "pm64_moves", "*.inc"))) + [os.path.join(COMMON, "pm64_partner_pc.c")]
    defs = {}
    for f in files:
        defs.update(defines(open(f, encoding="utf-8").read()))
    bad, seen = [], 0
    for f in files:
        text = open(f, encoding="utf-8").read()
        rel = os.path.relpath(f, ROOT).replace("\\", "/")
        for m in SOUND_CALL.finditer(text):
            a = args_of(m.group(2))
            if m.group(1) == "btlevtcmd_snd_se":
                expr, kept = (a[1] if len(a) > 1 else ""), (a[-1] if len(a) > 4 else "0")
            else:
                expr, kept = a[0], a[-1]
            line = text.count("\n", 0, m.start()) + 1
            for name in names_in(expr, defs):
                seen += 1
                y = stand_in(name)
                if y in loop and not is_kept(kept):
                    bad.append("%s:%d: %s: %s loops (%s) and its id isn't kept" % (rel, line, name, y, loop[y]))
                elif verbose:
                    print("%s:%d: %s ok" % (rel, line, name))
        for m in CALL_C.finditer(text):
            line = text.count("\n", 0, m.start()) + 1
            before = text[text.rfind("\n", 0, m.start()) + 1:m.start()]
            if re.search(r"[^=!<>]=[^=]", before) or "return" in before:
                continue
            depth, k = 1, m.end()
            while k < len(text) and depth:
                depth += {"(": 1, ")": -1}.get(text[k], 0)
                k += 1
            inner = args_of(text[m.end():k - 1])
            for name in names_in(inner[0] if inner else "", defs):
                seen += 1
                y = stand_in(name)
                if y in loop:
                    bad.append("%s:%d: %s: %s loops (%s), started from C and never stopped" % (rel, line, name, y, loop[y]))
                elif verbose:
                    print("%s:%d: %s ok" % (rel, line, name))
    for b in bad:
        print("MISMATCH " + b)
    print("pm64_sfx_lint: %d sound starts checked, %d looping TTYD sounds known, %d left on" % (seen, len(loop), len(bad)))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
