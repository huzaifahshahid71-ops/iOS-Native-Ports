"""The settings regroup, for the words: the settings paths README.md and docs/*.md name in prose
("Settings > Enhancements > Field > **Fast travel**", "Enhancements → Battle", "Multiplayer → **Paper echoes**"),
rewritten to the new tabs and pages from the map (tools/port/specs/settings3_map.json; gen_settings_paths.py has
the map's reading and does the same for the tests).

A path is a tab's name, then parts joined by " > " or " → " (the arrow may end a line), each part a page, a group
or a row's label, in bold or not; "Settings" may lead it. The path's last row decides the new place:
"Tab > Page > Row", the row's own marks (bold) and the path's own arrows kept. A path of a tab or page alone goes
to the new tab (and page) when all of it went to one. Not rewritten, and listed for a person: a path whose rows
split over several tabs, one that left Settings for the Journal or the Wardrobe, and a "Settings > Modes > ..."
path loses its "Settings" (Modes is a tab of the Start menu now; the sentence may want a look).

  python tools/port/gen_settings_docs.py            the dry run (the default): each line before and after
  python tools/port/gen_settings_docs.py --apply    write the files
  python tools/port/gen_settings_docs.py --check    fail (exit 1) when a doc names a "Settings > ..." path that is
                                                    not a tab, page and row of the map (for CI, after --apply)
"""
import argparse
import glob
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gen_settings_paths as paths  # noqa: E402

SEP = r"(?:[ \t]+(?:>|->)|[ \t]*→)(?:[ \t]*\r?\n[ \t]*|[ \t]+)"
_SEP = re.compile(SEP)
_OPEN = re.compile(r"\*\*|\*|\"|“|")
_CLOSE = {"**": "**", "*": "*", '"': '"', "“": "”", "": ""}
# "Settings >" that is another program's (the path after it is not ours): the words just before it
NOT_OURS = re.compile(r"(System|Windows'?|macOS|iOS|Android|Steam|Dolphin)('s)?( own)?[ \t]+\**$|"
                      r"(Windows|macOS|iOS|Android|System)[^.\n]{0,60}\($")

# ... or what follows it: another program's settings the docs send the reader to (a phone's, GitHub's)
OTHER_PROGRAMS = ("Devices > Bluetooth", "Actions > General", "Secrets and variables", "Privacy & Security")


def docs(root, only=None):
    out = [os.path.join(root, "README.md")] + sorted(glob.glob(os.path.join(root, "docs", "*.md")))
    return [p for p in out if os.path.exists(p) and (only is None or re.search(only, os.path.basename(p)))]


class Docs:
    def __init__(self, m):
        self.m = m
        self.labels = set(m.by_label)
        # (rows the map does not list but gen_settings_paths.py knows the owner of: a panel's inner rows)
        self.inner = {row: m.by_label[owner][0] for row, _, owner in paths.OWNERS if len(m.by_label.get(owner, ())) == 1}
        self.names = sorted(self.labels | m.old_pages | m.old_groups | m.all_pages | set(self.inner)
                            | {lb + "..." for lb in self.labels}, key=len, reverse=True)
        tabs = sorted(m.old_names | set(m.pages), key=len, reverse=True)
        self.anchor = re.compile(r"(?<![A-Za-z>→])(?:(Settings)(" + SEP + r"))?(\*\*|\*|)(" +
                                 "|".join(map(re.escape, tabs)) + r")(?=" + SEP + r")")
        self.changes, self.hand, self.bad = [], [], []

    def part(self, text, i):
        """a part of a path at i (after an arrow): (open mark, name, close mark, end) or None"""
        mark = _OPEN.match(text, i).group()
        j = i + len(mark)
        for name in self.names:
            if text.startswith(name, j) and not text[j + len(name):j + len(name) + 1].isalnum():
                end = j + len(name)
                close = _CLOSE[mark] if text.startswith(_CLOSE[mark], end) else ""
                return mark, name, close, end + len(close)
        return None

    def chain(self, text, mm):
        """the path that starts at an anchor: its parts and where it ends"""
        parts, seps, i = [], [], mm.end()
        while True:
            s = _SEP.match(text, i)
            if s is None:
                break
            p = self.part(text, s.end())
            if p is None:
                break
            seps.append(s.group())
            parts.append(p)
            i = p[3]
            if p[2] and p[0]:
                # (a part in marks of its own ends a path, unless another arrow follows)
                continue
        return parts, seps, i

    def rewrite(self, text, fname):
        out, at, seen = [], 0, 0
        for mm in self.anchor.finditer(text):
            if mm.start() < seen or re.search(SEP + r"\**$", text[max(0, mm.start() - 12):mm.start()]):
                continue  # (inside a path already read, or after an arrow: a part of a path, not its start)
            lead, lead_sep, mark, tab = mm.group(1), mm.group(2), mm.group(3), mm.group(4)
            if lead and (NOT_OURS.search(text[max(0, mm.start() - 80):mm.start()])
                         or text.startswith(OTHER_PROGRAMS, mm.end(2))):
                continue
            parts, seps, end = self.chain(text, mm)
            seen = end
            old = text[mm.start():end]
            line = text.count("\n", 0, mm.start()) + 1
            sep = seps[0] if seps else _SEP.match(text, mm.end()).group()
            sep1 = re.sub(r"\s*\n\s*", " ", sep)  # (an added arrow never breaks the line)
            row = None
            if (len(parts) == 1 and parts[0][1] in self.m.pages.get(tab, ()) and tab not in self.m.old_names):
                continue  # ("New tab > Page": new already; the page's name may be a row's too, "Mods")
            for k in range(len(parts) - 1, -1, -1):
                name = parts[k][1]
                segs = [tab] + [p[1] for p in parts[:k + 1]]
                r = self.m.row_for(name, segs)
                # (a part that is a page or group as well as a row, not the last: a page)
                if r is not None and (k == len(parts) - 1 or name not in self.m.all_pages | self.m.old_groups):
                    row = (k, r)
                    break
            new = None
            if row is not None:
                k, r = row
                kind, ntab, page = self.m.dest(r)
                if kind not in paths.REWRITE:
                    self.hand.append((fname, line, old, f"left Settings: {r['home']} > {page}"))
                    continue
                tail = "".join(s + p[0] + p[1] + p[2] for s, p in zip(seps[k + 1:], parts[k + 1:]))
                head = (lead + lead_sep) if lead and kind == "settings" else ""
                new = head + mark + ntab + sep1 + page + (seps[k] if k < len(seps) and k > 0 else sep1) \
                    + parts[k][0] + parts[k][1] + parts[k][2] + tail
                if lead and kind != "settings" and new != old[len(lead + lead_sep):]:
                    self.hand.append((fname, line, old, "rewritten, and no longer under Settings: read the sentence"))
                elif lead and kind != "settings":
                    new = old[len(lead + lead_sep):]
                    self.hand.append((fname, line, old, "rewritten, and no longer under Settings: read the sentence"))
            else:
                # a tab alone, or a tab and its page or group: where all of it went, if it went to one place
                segs = [tab] + [p[1] for p in parts]
                c = self.m.pre.get(tuple(segs[:2])) if parts else None
                used = 1 if c else 0
                if not c:
                    c = self.m.pre.get((tab,))
                if not c:
                    if tab in self.m.pages:
                        continue  # (a new tab already)
                    self.hand.append((fname, line, old, "no such tab in the map"))
                    continue
                tabs = {d[:2] for d in c}
                rest = "".join(s + p[0] + p[1] + p[2] for s, p in zip(seps[used:], parts[used:]))
                if len(c) == 1:
                    (kind, ntab, page), = c
                    if kind not in paths.REWRITE:
                        self.hand.append((fname, line, old, f"left Settings: {ntab} > {page}"))
                        continue
                    if parts[used:] and parts[used][1] == page:
                        rest = "".join(s + p[0] + p[1] + p[2] for s, p in zip(seps[used + 1:], parts[used + 1:]))
                    head = (lead + lead_sep) if lead and kind == "settings" else ""
                    new = head + mark + ntab + sep1 + page + rest
                elif len(tabs) == 1:
                    (kind, ntab), = tabs
                    if kind not in paths.REWRITE:
                        self.hand.append((fname, line, old, f"left Settings: {ntab}"))
                        continue
                    if used and ntab == tab:
                        continue  # (the tab stays; its page became several: nothing to say better)
                    if used:
                        self.hand.append((fname, line, old, f"not rewritten: its page '{parts[0][1]}' became several "
                                                            f"pages of {ntab}: by hand"))
                        continue
                    head = (lead + lead_sep) if lead and kind == "settings" else ""
                    new = head + mark + ntab + rest
                else:
                    where = ", ".join(f"{t} {n}" for (_, t, _p), n in c.most_common(4))
                    after = text[end:end + 50].split("\n")[0]
                    self.hand.append((fname, line, old + after, f"split, not rewritten ({where}): by hand"))
                    continue
            if new is None or new == old:
                continue
            out.append(text[at:mm.start()] + new)
            at = end
            a = max(text.rfind("\n", 0, mm.start()) + 1, mm.start() - 50)
            b = text.find("\n", end)
            b = min(len(text) if b < 0 else b, end + 50)
            self.changes.append((fname, line, text[a:b], text[a:mm.start()] + new + text[end:b]))
        return "".join(out) + text[at:]

    def check(self, text, fname):
        """every "Settings > ..." path: a tab of Settings, then a page of it and a row on it (any may be left out)"""
        for mm in re.finditer(r"(?<![A-Za-z])Settings" + SEP + r"(\*\*|\*|)", text):
            if NOT_OURS.search(text[max(0, mm.start() - 80):mm.start()]) or text.startswith(OTHER_PROGRAMS, mm.end()):
                continue
            line = text.count("\n", 0, mm.start()) + 1
            rest =text[mm.end():mm.end() + 70].split("\n")[0]
            tab = next((t for t in sorted(self.m.pages, key=len, reverse=True)
                        if text.startswith(t, mm.end()) and self.m.kind[t] == "settings"
                        and not text[mm.end() + len(t):mm.end() + len(t) + 1].isalnum()), None)
            if tab is None:
                self.bad.append((fname, line, f"Settings > {rest}", "not a tab of Settings"))
                continue
            i = mm.end() + len(tab)
            i += len(mm.group(1)) if text.startswith(mm.group(1), i) else 0
            page = None
            while True:
                s = _SEP.match(text, i)
                if s is None:
                    break
                p = self.part(text, s.end())
                here = text[s.end():s.end() + 60].split("\n")[0]
                if p is None:
                    self.bad.append((fname, line, f"Settings > {tab} ... {here}", "not a page or row of the map"))
                    break
                name = p[1]
                if page is None and name in self.m.pages[tab] and not (
                        name in self.labels and _SEP.match(text, p[3]) is None and
                        self.m.dest(self.m.by_label[name][0])[1:] != (tab, name)):
                    page = name
                else:
                    rows = [r for r in self.m.by_label.get(name, []) + self.m.by_label.get(name.rstrip("."), [])
                            + ([self.inner[name]] if name in self.inner else [])
                            if self.m.dest(r)[1] == tab and (page is None or r["sub"] == page)]
                    if not rows:
                        self.bad.append((fname, line, f"Settings > {tab} ... {here}",
                                         f"not a row of {tab}" + (f" > {page}" if page else "")))
                        break
                i = p[3]


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--map", default=paths.MAP)
    ap.add_argument("--root", default=paths.ROOT, help="the repository to work on (default: this one)")
    ap.add_argument("--apply", action="store_true", help="write the files (without it: a dry run)")
    ap.add_argument("--dry-run", action="store_true", help="the default: change nothing, print each line")
    ap.add_argument("--check", action="store_true", help="fail when a doc names a Settings path not in the map")
    ap.add_argument("--only", help="a pattern on the file's name")
    ap.add_argument("--quiet", action="store_true", help="counts only")
    a = ap.parse_args()
    m = paths.Map(a.map)
    d = Docs(m)
    files = docs(a.root, a.only)
    if a.check:
        for p in files:
            d.check(paths.read(p)[1], os.path.relpath(p, a.root).replace("\\", "/"))
        for f, line, what, why in d.bad:
            print(f"{f}:{line}: {what}: {why}")
        print(f"{len(d.bad)} settings paths in {len({b[0] for b in d.bad})} of {len(files)} docs are not in the map"
              if d.bad else f"every 'Settings > ...' path in {len(files)} docs is in the map")
        return 1 if d.bad else 0
    changed = []
    for p in files:
        data, text = paths.read(p)
        new = d.rewrite(text, os.path.relpath(p, a.root).replace("\\", "/"))
        if new != text:
            changed.append((p, new.encode("utf-8")))
    if a.apply:
        for p, data in changed:
            with open(p, "wb") as f:
                f.write(data)
    if not a.quiet:
        for f, line, before, after in d.changes:
            print(f"{f}:{line}\n  - {before.strip()[:240]}\n  + {after.strip()[:240]}")
    print(f"docs {'rewritten' if a.apply else 'to rewrite (dry run: nothing written)'}: {len(changed)} of {len(files)}"
          f" files, {len(d.changes)} paths")
    print(f"for a person ({len(d.hand)}):")
    for f, line, what, why in d.hand:
        w = " ".join(what.split())
        print(f"  {f}:{line}: {w[:110]}: {why}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
