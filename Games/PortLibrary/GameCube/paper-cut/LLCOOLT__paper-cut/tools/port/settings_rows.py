#!/usr/bin/env python3
"""Every settings row of the settings tabs, read from the sources (no game run): its tab, English label, the
settings.txt key it writes, its kind (toggle, choice, slider, choice-of, section, built-in), its values and its
notes (the full page's and the Start menu's, which can differ). The rows come from port/settings/settings_layout.cpp
(their place); the controls from every portSettingsAdd* call and settings_ui.cpp's built-in tables (kItems: the
full page; kPauseFields: the Start menu's copy of them), keys of built-in fields from settings_aurora.c's kFields.

Used by gen_presentation_matrix.py (the presentation gap scenarios) and for the settings-clarity read: every row
should say plainly what it does.

    python3 tools/port/settings_rows.py [--tabs Display,Graphics] [--json] [--notes]
"""
import argparse
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
PORT = os.path.join(ROOT, "port")
TABS = ["Display", "Graphics", "Audio", "Controls", "Interface", "Accessibility", "Language"]


def read(path):
    with open(path, encoding="utf-8", errors="replace") as f:
        return f.read()


def strip_comments(src):
    """comments blanked (strings kept)"""
    out, i, n = [], 0, len(src)
    while i < n:
        c = src[i]
        if c == '"' or c == "'":
            j = i + 1
            while j < n and src[j] != c:
                j += 2 if src[j] == "\\" else 1
            out.append(src[i:j + 1])
            i = j + 1
        elif src.startswith("//", i):
            j = src.find("\n", i)
            i = n if j < 0 else j
        elif src.startswith("/*", i):
            j = src.find("*/", i + 2)
            out.append(" ")
            i = n if j < 0 else j + 2
        else:
            out.append(c)
            i += 1
    return "".join(out)


def split_args(src, start, close):
    """the top-level comma-separated arguments from src[start] (just past the opening bracket) to its close"""
    depth, i, args, cur = 0, start, [], start
    pairs = {"(": ")", "{": "}", "[": "]"}
    n = len(src)
    while i < n:
        c = src[i]
        if c == '"' or c == "'":
            j = i + 1
            while j < n and src[j] != c:
                j += 2 if src[j] == "\\" else 1
            i = j + 1
            continue
        if c in pairs:
            depth += 1
        elif c in ")}]":
            if depth == 0:
                args.append(src[cur:i].strip())
                return args, i
            depth -= 1
        elif c == "," and depth == 0:
            args.append(src[cur:i].strip())
            cur = i + 1
        i += 1
    return args, n


STR = re.compile(r'"((?:[^"\\]|\\.)*)"')


def literal(arg):
    """an argument made only of string literals: their text joined; else None"""
    if arg is None:
        return None
    rest = STR.sub("", arg).strip()
    if rest or '"' not in arg:
        return None
    return "".join(m.group(1) for m in STR.finditer(arg)).replace('\\"', '"').replace("\\n", "\n")


def arrays(srcs):
    """const char* arrays' names -> their entries (string literals): {file: {name: entries}}, and under None every
    file's by name (the first found). A call's own file is looked in first: kModes and kFilters are names in more
    than one file (stereo.cpp's seven 3D modes were read as another file's three, Colour-blind filter's four as
    Texture filtering's two, so the matrix pressed too few times)"""
    out = {None: {}}
    pat = re.compile(r'(?:const\s+)?char\s*\*\s*(?:const\s+)?(k\w+)\s*\[[^\]]*\]\s*=\s*\{')
    for f, src in srcs.items():
        for m in pat.finditer(src):
            args, _ = split_args(src, m.end(), "}")
            vals = [v if v is not None else "?" for v in (literal(a) for a in args if a)]
            out.setdefault(f, {}).setdefault(m.group(1), vals)
            out[None].setdefault(m.group(1), vals)
    return out


def arr_of(arr, f, name):
    return arr.get(f, {}).get(name) or arr[None].get(name)


# a block of the sources built only for phones and tablets (#if defined(__ANDROID__) || TARGET_OS_IPHONE, #ifdef
# __ANDROID__): its rows are on no PC build, the touch one neither (the 15 Controls rows and Second screen the
# matrix ran on build-pc-us-aurora-touch were never there)
PHONE_IF = re.compile(r"__ANDROID__|TARGET_OS_IPHONE")


def platforms(src):
    """each line's platform under the preprocessor's blocks: "phone" (built for Android or iOS alone), "desktop"
    (never for them) or None (both)"""
    out, stack = [], []
    for line in src.splitlines():
        d = re.match(r"\s*#\s*(if|ifdef|ifndef|elif|else|endif)(?![A-Za-z0-9_])(.*)", line)
        if d:
            kw, cond = d.group(1), d.group(2).strip()
            p = None
            if kw in ("if", "ifdef", "ifndef", "elif") and PHONE_IF.search(cond):
                p = "desktop" if kw == "ifndef" or cond.startswith("!") else "phone"
            if kw in ("if", "ifdef", "ifndef"):
                stack.append([p, p])
            elif kw == "elif" and stack:
                stack[-1][1] = p
            elif kw == "else" and stack:
                stack[-1][1] = {"phone": "desktop", "desktop": "phone"}.get(stack[-1][0])
            elif kw == "endif" and stack:
                stack.pop()
        here = [b[1] for b in stack if b[1]]
        out.append("phone" if "phone" in here else "desktop" if here else None)
    return out


def platform_at(plat, src, pos):
    line = src.count(chr(10), 0, pos)
    return plat[line] if line < len(plat) else None


def num(arg, consts):
    try:
        return int(arg, 0)
    except (TypeError, ValueError):
        return consts.get(arg.strip()) if arg else None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--tabs", default=",".join(TABS))
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--notes", action="store_true")
    a = ap.parse_args()
    rows = collect()
    tabs = a.tabs.split(",")
    rows = [r for r in rows if r["tab"] in tabs]
    if a.json:
        json.dump(rows, sys.stdout, indent=1, ensure_ascii=False)
        print()
        return
    for r in rows:
        vals = r.get("values")
        span = f"{r.get('min')}..{r.get('max')}" if r["kind"] == "slider" else (f"{len(vals)}" if vals else "")
        print(f"{r['tab']:<13} {r['group'] or '':<20} {r['label']:<45} {r.get('key') or '-':<26} {r['kind']:<8} {span}"
              + ("  LAB " + r["lab"] if r.get("lab") else ""))
        if a.notes:
            for n in r.get("notes", []):
                print("      note:", n)


def layout():
    """settings_layout.cpp's rows for the settings tabs: (tab, group, label, from-tab, lab)"""
    src = strip_comments(read(os.path.join(PORT, "settings", "settings_layout.cpp")))
    body = src[src.find("kLayout[]"):]
    body = body[:body.find("};")]
    tab = group = None
    out = []
    for m in re.finditer(r'(TAB|PAGE|GROUP|ITEM|FROM|NEW|NEW_FROM|REMAKE|REMAKE_NEW)\(("(?:[^"\\]|\\.)*")(?:,\s*("[^"]*"))?\)'
                         r'((?:\.lab\([^)]*\))*)', body):
        kind, name = m.group(1), literal(m.group(2))
        if kind == "TAB":
            tab, group = name, None
        elif kind in ("PAGE", "GROUP"):
            group = name
        else:
            frm = literal(m.group(3)) if m.group(3) else ("Enhancements" if kind.startswith("REMAKE") else None)
            lab = re.search(r'\.lab\("([^"]+)"\)', m.group(4) or "")
            out.append({"tab": tab, "group": group, "label": name, "from": frm or tab,
                        "lab": lab.group(1) if lab else None})
    return out


def collect():
    files = []
    for d, _, names in os.walk(PORT):
        for n in names:
            if n.endswith((".c", ".cpp", ".h", ".inc")) and n != "lang_tables.inc":
                files.append(os.path.join(d, n))
    srcs = {f: strip_comments(read(f)) for f in files}
    arr = arrays(srcs)
    consts = {}
    for src in srcs.values():
        for m in re.finditer(r'(?:constexpr\s+int|#define)\s+(k\w+|[A-Z_]+COUNT)\s*=?\s*(\d+)\b', src):
            consts.setdefault(m.group(1), int(m.group(2)))
    # (a file's count of its own array: constexpr int kModeCount = sizeof(kModes) / sizeof(kModes[0]))
    fconsts = {}
    for f, src in srcs.items():
        for m in re.finditer(r'constexpr\s+int\s+(k\w+)\s*=\s*sizeof\s*\(\s*(k\w+)\s*\)\s*/', src):
            if arr_of(arr, f, m.group(2)):
                fconsts.setdefault(f, {})[m.group(1)] = len(arr_of(arr, f, m.group(2)))
    plats = {f: platforms(src) for f, src in srcs.items()}
    # notes held in string constants (constexpr const char* kTouchSizeHelp = "..." "...";)
    strs = {}
    for src in srcs.values():
        for m in re.finditer(r'char\s*\*\s*(?:const\s+)?(k\w+)\s*=\s*((?:"(?:[^"\\]|\\.)*"\s*)+);', src):
            strs.setdefault(m.group(1), literal(m.group(2)))

    def note_of(arg):
        n = literal(arg)
        return n if n is not None or arg is None else strs.get(arg.strip())
    # built-in fields' keys
    sa = srcs[os.path.join(PORT, "src", "aurora", "settings_aurora.c")]
    fieldkey = {m.group(2): m.group(1) for m in re.finditer(r'\{"(\w+)",\s*&sSettings\.(\w+)', sa)}
    fieldkey["framerate"] = "framerate"
    controls = {}  # (tab, label) -> control

    def add(tab, label, **c):
        k = (tab, label)
        if k in controls:
            controls[k].setdefault("notes", [])
            for n in c.get("notes", []):
                if n not in controls[k]["notes"]:
                    controls[k]["notes"].append(n)
            for kk, vv in c.items():
                if kk != "notes" and controls[k].get(kk) is None:
                    controls[k][kk] = vv
        else:
            controls[k] = dict(c, file=c.get("file"))

    call = re.compile(r'portSettingsAdd(Toggle|Choice|Slider|ChoiceOf|Section)\s*\(')
    tables = []  # files' {label, note, key, ...} entries: rows added in a loop over a table (rules.cpp)
    for f, src in srcs.items():
        rel = os.path.relpath(f, ROOT).replace("\\", "/")
        names = {m.group(1): m.group(2) for m in re.finditer(
            r'(k\w+)(?:\[\])?\s*=\s*"([^"]*)"\s*;', src)}  # (kTab = "Enhancements")
        for m in re.finditer(r'\{\s*("(?:[^"\\]|\\.)*"(?:\s*"(?:[^"\\]|\\.)*")*)\s*,\s*((?:"(?:[^"\\]|\\.)*"\s*)+),\s*'
                             r'"([a-z0-9_]+)"', src):
            tables.append((literal(m.group(1)), literal(m.group(2)), m.group(3), rel))
        for m in call.finditer(src):
            args, _ = split_args(src, m.end(), ")")
            if len(args) < 4:
                continue
            tab = literal(args[0]) if literal(args[0]) is not None else names.get(args[0].strip())
            label = literal(args[1])
            if label is None and "Battle music: " in src and "sLabels" in args[1]:
                label = "Battle music: *"
            if tab is None or label is None:
                continue
            kind = m.group(1).lower()
            note = note_of(args[2])
            fc = dict(consts, **fconsts.get(f, {}))
            if label == "Battle music: *":
                c = {"kind": "choice", "notes": [note], "file": rel, "key": "pg_battle_theme_*"}
                add(tab, label, **c)
                continue
            c = {"kind": {"choiceof": "choice-of"}.get(kind, kind), "notes": [note] if note else [], "file": rel}
            if platform_at(plats[f], src, m.start()):
                c["platform"] = platform_at(plats[f], src, m.start())
            if kind in ("toggle", "choice", "slider"):
                c["key"] = literal(args[4]) if len(args) > 4 else None
            if kind == "toggle":
                c["values"] = ["Off", "On"]
            elif kind == "choice" and len(args) > 6:
                c["values"] = arr_of(arr, f, args[5].strip())
                c["count"] = num(args[6], fc)
            elif kind == "slider" and len(args) > 7:
                c["min"], c["max"] = num(args[5], fc), num(args[6], fc)
                c["format"] = literal(args[7])
            elif kind == "choiceof" and len(args) > 8:
                c["id"] = literal(args[4])
                c["values"] = arr_of(arr, f, args[7].strip())
                c["count"] = num(args[8], fc)
            add(tab, label, **c)
    # settings_ui.cpp's built-in tables
    uif = os.path.join(PORT, "settings", "settings_ui.cpp")
    ui = srcs[uif]
    for table, full in (("Item kItems[]", True), ("const PauseField kPauseFields[]", False)):
        start = ui.find(table)
        if start < 0:
            continue
        start = ui.find("{", start) + 1
        body = re.sub(r'(?m)^[ \t]*#.*$', lambda m: " " * len(m.group(0)), ui)  # (#if lines blanked, same length)
        entries, _ = split_args(body, start, "}")
        at = start
        for e in entries:
            e = e.strip()
            if not e.startswith("{"):
                continue
            found = body.find(e, at)  # (the entry's place: the #if block it is in)
            plat = platform_at(plats[uif], ui, found) if found >= 0 else None
            at = max(found, at)
            args, _ = split_args(e, 1, "}")
            if len(args) < 5 or literal(args[0]) is None or literal(args[1]) is None:
                continue
            tab, label, note = literal(args[0]), literal(args[1]), note_of(args[2])
            c = {"notes": [note] if note else [], "file": "port/settings/settings_ui.cpp"}
            if plat:
                c["platform"] = plat
            if any(a.strip() == "isEurope" for a in args):
                c["only"] = "eu"  # (shown on the European release alone: Run at 50 Hz)
            if full:
                spec = args[4]
                mm = re.match(r'(TOGGLE|CHOICE|PERCENT)\((\w+)(?:,\s*(\w+),\s*(\w+))?\)', spec)
                if mm:
                    c["key"] = fieldkey.get(mm.group(2))
                    c["kind"] = {"TOGGLE": "toggle", "CHOICE": "choice", "PERCENT": "slider"}[mm.group(1)]
                    if mm.group(1) == "TOGGLE":
                        c["values"] = ["Off", "On"]
                    elif mm.group(1) == "CHOICE":
                        c["values"] = arr_of(arr, uif, mm.group(3))
                        c["count"] = num(mm.group(4), consts)
                    else:
                        c["min"], c["max"] = num(mm.group(3), consts), num(mm.group(4), consts)
                else:
                    c["kind"] = "built-in"
                    c["key"] = {"videoRate": "framerate", "resolution": "resolution", "overlay": "fps"}.get(spec.strip())
            else:
                fm = re.match(r'&PortSettings::(\w+)', args[5].strip()) if len(args) > 5 else None
                if fm:
                    c["key"] = fieldkey.get(fm.group(1))
                elif len(args) > 6:
                    c["key"] = literal(args[6])
                c["kind"] = {"0": "toggle", "1": "choice", "2": "slider"}.get(args[4].strip(), "built-in")
                if c["kind"] == "choice" and len(args) > 8:
                    c["values"] = arr_of(arr, uif, args[7].strip())
                    c["count"] = num(args[8], consts)
            if c.get("only") and (tab, label) in controls and controls[(tab, label)].get("key") != c.get("key"):
                continue  # (another release's row of the same name: Text language, text_language on the US one)
            add(tab, label, **c)
    out = []
    for r in layout():
        c = controls.get((r["from"], r["label"])) or next((v for (t, l), v in controls.items() if l == r["label"]), None)
        if c is None and r["label"].startswith("Battle music: "):
            c = dict(controls.get(("Audio", "Battle music: *"), {}))
            if c:
                c["key"] = "pg_battle_theme_%d" % sum(1 for x in out if x["label"].startswith("Battle music: "))
        if c is None:
            t = next((t for t in tables if t[0] == r["label"]), None)
            if t:
                c = {"kind": "toggle", "notes": [t[1]], "key": t[2], "file": t[3], "values": ["Off", "On"]}
        row = dict(r)
        if c:
            row.update({k: v for k, v in c.items()})
        else:
            row["kind"] = "missing"
        if row.get("values") and row.get("count") and len(row["values"]) > row["count"]:
            row["values"] = row["values"][:row["count"]]
        out.append(row)
    return out


if __name__ == "__main__":
    main()
