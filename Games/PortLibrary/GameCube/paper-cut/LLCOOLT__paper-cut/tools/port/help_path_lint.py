#!/usr/bin/env python3
"""Settings paths named in Paper Cut's own texts ("Games and mods > Your games", "(Settings > Audio > Soundtrack)"):
every one must name a tab, page and row that exist today, in every language.

The settings regroup (layout B: 13 tabs of pages, plus the Start menu's Modes, Journal and Wardrobe) and its merges
left help lines naming tabs that are gone ("(Enhancements > Your games)", a tester 11-24). The places are read from
port/settings/settings_layout.cpp's kLayout: TAB = a tab, GROUP = a page (sub-tab) of it, the rest its rows.

A path is two or more names joined by " > " (or " › "). Its first name is the longest run of words before the
first arrow that names something (Settings, the Start menu, a tab, a page, a row); each next one is the longest
run of words after its arrow that the one before holds:
  Settings > one of its 13 tabs (the Start menu > any tab);  a tab > its page or any row on it;
  a page > a row on it;  a row > anything but another place (its choices and buttons).
A capitalised first name that is none of those, or a next one its parent doesn't hold, fails (a tab of before the
regroup, kOldTabs, says so). A few paths are other programs' menus (EXTERNAL, EXEMPT).
An old tab named in words fails too: "(Practice, Replays)", "in Practice", "the Practice tab", "the Remake page".

Paths written with commas after Settings ("Settings, Adventure, Style and hero, Play as", "in Settings: Multiplayer";
Things to try's lines and most notices) are checked the same way (comma_paths): a tab first, then its page or row,
then the page's row; a page also by its name before its colon, and the Start menu's rows made in code (portPauseRow,
a form's section: "Calibrate sticks...", "Pixls") under any tab or page. Each translation that names Settings must
name each place in its own words (or the English). "Settings, Enhancements, Characters, Play as" (a tester's find,
11-26) fails here.

Then each translation that writes a path (>, › or →): it must use the language's own name for each place (that
name's translation on its own, where the pack has one) or the English name.

The texts: the English of every language pack (port/assets/lang, every English the game translates) and the C/C++
string literals under port/ (adjacent literals joined), comments left out.

  python tools/port/help_path_lint.py [-v]
  exit 0 every path exists, 1 a stale or unknown path (each listed)
"""
import argparse
import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import gen_lang  # noqa: E402

ROOT = gen_lang.ROOT
LAYOUT = os.path.join(ROOT, "port", "settings", "settings_layout.cpp")
LANGS = gen_lang.LANGS + ["ja_game"]

# other programs' menus, named as their first name (LiveSplit's Control > Start Server, macOS's System Settings)
EXTERNAL = {"Control", "System Settings", "Edit Layout, add Control"}
# texts that name another program's places (iOS's Settings app)
EXEMPT = ("Settings > Privacy > Photos", "Settings, System, Display",
          "Found %s (Paper Mario 64).")  # (a partner of that game, not a tab)

ARROW = re.compile(r" (?:>|›) ")
# a path written with commas: "Settings, Adventure, Style and hero", "in Settings: Multiplayer"
COMMA_START = re.compile(r"\bSettings(?:, |: )")
LIT = r'"(?:[^"\\\n]|\\.)*"'
LITS = re.compile(r'(?:%s\s*)+' % LIT)
COMMENT = re.compile(r'/\*.*?\*/|//[^\n]*|' + LIT, re.S)
# a text that may name an old tab in words (the full test is in run, which knows the names)
OLD_HINT = re.compile(r"\((?:Settings > )?[A-Z]|\b(?:in|on|from|under) (?:the )?[A-Z]|\b[Tt]he [A-Z]\w*(?:'s)? (?:tab|page)\b")
TRAIL = " .,;:)!?\"'\n"
LEAD = " (\"'"


def layout():
    """tabs {tab: {page: [rows]}}, rows {tab: set}, old tab names"""
    src = open(LAYOUT, encoding="utf-8").read()
    body = src[src.index("const Row kLayout[] = {"):]
    body = body[:body.index("\n};")]
    body = COMMENT.sub(lambda m: m.group(0) if m.group(0).startswith('"') else "", body)
    tabs, tab, page = {}, None, None
    for kind, name in re.findall(r'\b(TAB|GROUP|ITEM|FROM|NEW|NEW_FROM)\("((?:[^"\\]|\\.)*)"', body):
        if kind == "TAB":
            tab, page = name, None
            tabs[tab] = {None: []}
        elif kind == "GROUP":
            page = name
            tabs[tab][page] = []
        else:
            tabs[tab][page].append(name)
    olds = src[src.index("kOldTabs[]"):]
    old = dict(re.findall(r'\{"([^"]+)", "([^"]+)", "[^"]+"\}', olds[:olds.index("};")]))
    return tabs, old


class Places:
    def __init__(self):
        self.tabs, self.old = layout()
        src = open(LAYOUT, encoding="utf-8").read()
        self.settings = list(self.tabs)[:int(re.search(r"kSettingsTabs = (\d+)", src).group(1))]
        self.pages = {}  # page -> [tab]
        self.rows = {}  # row -> [(tab, page)]
        self.short = {}  # a page's name before its colon -> the pages ("Paper Mario 64: link and partners")
        for t, pages in self.tabs.items():
            for p, rows in pages.items():
                if p is not None:
                    self.pages.setdefault(p, []).append(t)
                    if ": " in p:
                        self.short.setdefault(p.split(": ")[0], []).append(p)
                for r in rows:
                    self.rows.setdefault(r, []).append((t, p))
        # the Start menu's own rows and panels made in code, not kLayout's (portPauseRow, a PortPauseForm's section):
        # "Calibrate sticks...", "Pixls"; held by any tab or page in a comma path
        self.coded = set()
        for path in glob.glob(os.path.join(ROOT, "port", "**", "*.c*"), recursive=True):
            try:
                src = open(path, encoding="utf-8", errors="replace").read()
            except OSError:
                continue
            for name in re.findall(r'portPauseRow\(\s*"([^"]+)"', src):
                self.coded.add(name.rstrip("."))
            for name in re.findall(r'PortPauseForm\s+\w+\s*=\s*\{\s*"[^"]*",\s*"([^"]+)"', src):
                self.coded.add(name)

    def first(self, name):
        """every place a path's first name can be: ("root",) ("tab", t) ("page", p) ("row",) ("ext",)"""
        out = []
        if name in ("Settings", "Start menu"):
            out.append(("root", name))
        if name in self.tabs:
            out.append(("tab", name))
        if name in self.pages:
            out.append(("page", name))
        if name in self.rows:
            out.append(("row",))
        if name in EXTERNAL:
            out.append(("ext",))
        return out

    def child(self, nodes, name):
        out = []
        for node in nodes:
            kind = node[0]
            if kind == "ext":
                out.append(("row",))
            elif kind == "row":
                # (a row holds its own choices and buttons, never another place: "Characters > Use a character
                # pack" named the old Characters tab, not the Remake look's Characters row)
                if name not in self.rows and name not in self.pages and name not in self.tabs:
                    out.append(("row",))
            elif kind == "root":
                # (Settings holds its categories; the Start menu those and its own tabs: Modes, Journal, Wardrobe)
                if name == "Settings":
                    out.append(("root", name))
                if name in (self.settings if node[1] == "Settings" else self.tabs):
                    out.append(("tab", name))
            elif kind == "tab":
                pages = self.tabs[node[1]]
                if name in pages:
                    out.append(("page", name))
                if any(name in rows for rows in pages.values()):
                    out.append(("row",))
            elif kind == "page":
                if any(name in self.tabs[t][node[1]] for t in self.pages[node[1]]):
                    out.append(("row",))
        return out


def words(text):
    return re.split(r"[ \n]", text)


def paths(text, places):
    """each path in text: [(name, ok, why)], the names as found"""
    out = []
    parts = ARROW.split(text)
    i = 0
    while i < len(parts) - 1:
        left = words(parts[i])
        nodes, first = [], None
        for n in range(min(len(left), 8), 0, -1):
            cand = " ".join(left[-n:]).split("(")[-1].strip(LEAD + TRAIL)
            nodes = places.first(cand)
            if nodes:
                first = cand
                break
        if not nodes:
            cand = left[-1].split("(")[-1].strip(LEAD + TRAIL)
            # (not a name: "x > -50", "%s > %s", "Party tab > Pixls" (the game's own Party tab))
            if cand[:1].isupper() and "%" not in cand:
                why = "a tab of before the regroup" if cand in places.old else "not a tab, page or row"
                out.append([(cand, False, why), (" ".join(words(parts[i + 1])[:4]), True, "")])
            i += 1
            continue
        chain = [(first, True, "")]
        j = i + 1
        while j < len(parts):
            right = words(parts[j])
            got, name = [], None
            under_row = all(nd[0] == "row" for nd in nodes)
            for n in range(min(len(right), 9), 0, -1):
                cand = " ".join(right[:n]).strip(LEAD + TRAIL)
                for c in (cand, cand.split(":")[0].strip(TRAIL), cand.split(",")[0].strip(TRAIL),
                          cand.split(";")[0].strip(TRAIL)):
                    if under_row and (c in places.rows or c in places.pages or c in places.tabs):
                        break  # (a row never holds another place: the longest name decides)
                    got = places.child(nodes, c)
                    if got:
                        name = c
                        break
                else:
                    if got:
                        break
                    continue
                break
            if not got:
                guess = " ".join(right[:4]).strip(LEAD + TRAIL)
                was = " (a tab of before the regroup)" if guess.split(")")[0] in places.old else ""
                chain.append((guess, False, "not in " + first + was))
                break
            chain.append((name, True, ""))
            nodes, first = got, name
            # the path goes on only if this part is just the name (no words after it before the next arrow)
            rest = parts[j][len(name):].strip(TRAIL) if parts[j].startswith(name) else "x"
            if rest or j == len(parts) - 1:
                break
            j += 1
        out.append(chain)
        i = j if j > i else i + 1
    return out


def comma_paths(text, places):
    """each Settings path written with commas ("Settings, Adventure, Style and hero, Play as", "Settings: Multiplayer"):
    [(name, ok, why)]. The first name after Settings is a tab (a Start-menu one too); each next one a page of it or a
    row on it (a page by its whole name or the part before its colon: "Paper Mario 64" for "Paper Mario 64: link
    and partners"), then a row of the page. The path ends at the end of its sentence or at a part that doesn't start
    with a capital; a capitalised part its parent doesn't hold fails."""
    out = []
    for m in COMMA_START.finditer(text):
        rest = text[m.end():]
        end = re.search(r"[.;!?)\n]|$", rest)
        segs = rest[:end.start()].split(", ")
        chain, nodes = [], [("root", "Start menu")]
        for k, seg in enumerate(segs):
            seg = seg.strip(LEAD + TRAIL)
            if not seg[:1].isupper() or "%" in seg:
                break
            ws = seg.split(" ")
            got, name = [], None
            for n in range(len(ws), 0, -1):
                cand = " ".join(ws[:n]).strip(TRAIL)
                got = places.child(nodes, cand) or [g for pg in places.short.get(cand, []) for g in places.child(nodes, pg)]
                if not got and k > 0 and cand in places.coded and any(nd[0] in ("tab", "page") for nd in nodes):
                    got = [("row",)]
                if got:
                    name = cand
                    break
            if not got:
                if k == 0:
                    why = "a tab of before the regroup" if seg in places.old or ws[0] in places.old else "not a tab"
                else:
                    why = "not in " + chain[-1][0] + (" (a tab of before the regroup)" if seg in places.old else "")
                chain.append((seg, False, why))
                break
            chain.append((name, True, ""))
            nodes = [nd for nd in got if nd[0] != "root"]
            if name != seg or not nodes:
                break  # (words after the name: the path ends there)
        if chain:
            out.append(chain)
    return out


def source_texts():
    for path in glob.glob(os.path.join(ROOT, "port", "**", "*.*"), recursive=True):
        if not path.endswith((".c", ".cpp", ".h", ".inc", ".mm", ".m")) or "generated" in path:
            continue
        try:
            src = open(path, encoding="utf-8", errors="replace").read()
        except OSError:
            continue
        src = re.sub(r'/\*.*?\*/|//[^\n]*', lambda m: "\n" * m.group(0).count("\n"), src, flags=re.S)
        for m in LITS.finditer(src):
            text = "".join(x[1:-1] for x in re.findall(LIT, m.group(0)))
            if ARROW.search(text) or OLD_HINT.search(text) or COMMA_START.search(text):
                line = src.count("\n", 0, m.start()) + 1
                yield os.path.relpath(path, ROOT).replace("\\", "/") + ":" + str(line), text.replace("\\n", "\n")


def check(verbose=False):
    """(problems, texts with a path): each problem a line, its text under it"""
    places = Places()
    packs = {code: gen_lang.read(code) for code in LANGS}
    texts = {}
    for where, text in source_texts():
        texts.setdefault(text, where)
    for code, pairs in packs.items():
        for en in pairs:
            if ARROW.search(en) or OLD_HINT.search(en) or COMMA_START.search(en):
                texts.setdefault(en, "port/assets/lang/" + code)
    # a tab of before the regroup named in words: "(Practice, Replays)", "in Practice", "the Practice tab"
    # (a page is a sub-tab: "the Challenges tab" is Adventure's; a row may share an old tab's name, "in Achievements")
    no_tab = [o for o in places.old if o not in places.tabs and o not in places.pages]
    no_place = [o for o in no_tab if o not in places.rows]
    alt = lambda names: "|".join(re.escape(o) for o in sorted(names, key=len, reverse=True))  # noqa: E731
    stale = re.compile(r"(?:\(|\b(?:in|on|from|under) (?:the )?)(%s)(?=[,)]|$| >| page\b)|\b[Tt]he (%s)(?:'s)? tab\b"
                       % (alt(no_place), alt(no_tab)))
    bad = []
    for text, where in sorted(texts.items(), key=lambda kv: kv[1]):
        if any(e in text for e in EXEMPT):
            continue
        for m in stale.finditer(text):
            bad.append(f"{where}: [{m.group(1) or m.group(2)}: a tab of before the regroup]\n    {text[:160]!r}")
        # paths written with commas: each place as it is today, and in each translation its own words (or the
        # English), where the translation names Settings at all (a short line may leave the place out)
        for chain in comma_paths(text, places):
            if not all(ok for _, ok, _ in chain):
                shown = ", ".join(n if ok else f"[{n}: {why}]" for n, ok, why in chain)
                bad.append(f"{where}: Settings, {shown}\n    {text[:160]!r}")
                continue
            if verbose:
                print("ok   ", "Settings, " + ", ".join(n for n, _, _ in chain), "   ", where)
            for code, pairs in packs.items():
                tr = pairs.get(text)
                own_settings = pairs.get("Settings")
                if tr is None or not (own_settings and own_settings in tr or "Settings" in tr):
                    continue
                for name, _, _ in chain:
                    owns = [o for o in [pairs.get(name)] + [pairs.get(pg) for pg in places.short.get(name, [])] if o]
                    if owns and name not in tr and not any(o in tr for o in owns):
                        bad.append(f"{code}: {where}: {text[:90]!r}\n    the translation lacks {name!r} "
                                   f"({owns[0]!r}): {tr[:140]!r}")
        for chain in paths(text, places):
            if all(ok for _, ok, _ in chain):
                if verbose:
                    print("ok   ", " > ".join(n for n, _, _ in chain), "   ", where)
                # the translations: each name in the language's own words (or the English)
                for code, pairs in packs.items():
                    tr = pairs.get(text)
                    # (a translation may leave the path out: the JP release's short lines)
                    if tr is None or not re.search(r"[>›→]", tr):
                        continue
                    for name, _, _ in chain:
                        own = pairs.get(name)
                        if name in ("Settings",) or own is None:
                            continue
                        if own not in tr and name not in tr:
                            bad.append(f"{code}: {where}: {text[:90]!r}\n    the translation lacks {name!r} "
                                       f"({own!r}): {tr[:140]!r}")
                continue
            shown = " > ".join(n if ok else f"[{n}: {why}]" for n, ok, why in chain)
            bad.append(f"{where}: {shown}\n    {text[:160]!r}")
    return bad, len(texts)


def problems():
    """testpass.py lint: each stale or unknown settings path, or a translation naming a place by another word"""
    return check()[0]


def run(verbose=False):
    bad, count = check(verbose)
    for line in bad:
        print(line)
    print(f"help_path_lint: {count} texts with a path, {len(bad)} problem(s)")
    return 1 if bad else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("-v", "--verbose", action="store_true")
    a = ap.parse_args()
    return run(a.verbose)


if __name__ == "__main__":
    sys.exit(main())
