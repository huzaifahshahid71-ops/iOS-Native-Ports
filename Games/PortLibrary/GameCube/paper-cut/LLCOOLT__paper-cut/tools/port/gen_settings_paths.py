"""The settings regroup (22 tabs to 13, with Modes, Journal and Wardrobe out of Settings): every settings path the
tests name, rewritten to its new place from the map (tools/port/specs/settings3_map.json, one entry a row: where
it was, its label, where it goes).

What it rewrites, each string edited where it stands (no file is written out again from parsed JSON, so every
other byte stays):
  tests/port/testpass/*.json
    env TTYD_PAUSE_ROW     "Tab/Row", "Tab/Page/Row", "Tab/Group/Row", several joined by '|'  ->  "Tab/Page/Row"
    env TTYD_RESTART_SET   its TTYD_PAUSE_ROW=... part
    env TTYD_SETTINGS_TAB  an old tab or page  ->  "Tab", or "Tab/Page" when all of it went to one page
    log_must and the like  "[pause] row '<path>'..." (a regular expression: escaped the way the line already is),
                           "[settings] <tab> on the ..." for a TTYD_SETTINGS_TAB this run changed
    clip.feature, and quoted paths in desc and clip.shows
    input lines            "row:<Old_tab>" (a tab's tile on the Settings home)  ->  the new tab
  tools/port/gen_*.py      plain string literals that are a whole path, or a "Tab/" or "Tab/Group/" start of one

A row the map does not list (a mode's own "Start a run", a panel's inner row) goes with its owner (OWNERS below),
or with its old tab or group when all of that went to one page ("by prefix"); when that split, it takes the page
most of it went to and is printed as a split for a person to check. Rows that left Settings for the Journal, the
Wardrobe or the Settings home are not rewritten (there is no Settings page to name): they are listed.

  python tools/port/gen_settings_paths.py                    the dry run (the default): counts, and what it can't map
  python tools/port/gen_settings_paths.py --list out.txt     the same, every value and file written to out.txt
  python tools/port/gen_settings_paths.py --only 'grad_*'    those files alone (a glob on the file's name)
  python tools/port/gen_settings_paths.py --survey           the forms the paths take today, and the scenarios
                                                             that count presses to a row instead of naming it
  python tools/port/gen_settings_paths.py --apply            write the files
"""
import argparse
import ast
import collections
import fnmatch
import glob
import io
import json
import os
import re
import sys
import tokenize

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
MAP = os.path.join(HERE, "specs", "settings3_map.json")
MINE = {"gen_settings_paths.py", "gen_settings_docs.py", "gen_subtabs_rows.py"}

# the 13 Settings tabs and their pages, in the order the plan shows them (section 2.3, with 9.1's names; the map
# lists rows in today's order, so the order is kept here and checked against the map: Map.order_problems)
ORDER = [
    ("Presets", ["Presets"]),
    ("Adventure", ["Style and hero", "Twists", "Challenges", "Randomizer", "Remake rules",
                   "Difficulty and battle rules"]),
    ("Helpers", ["Speed", "Skip and rewind", "Travel and maps", "Saving and collecting", "Battle",
                 "Partners and badges"]),
    ("Extras", ["Restored content", "Story extras", "After the story", "New badges and dishes", "Just for fun", "Side jobs"]),
    ("Multiplayer", ["Co-op", "Brothers and teams", "Notes and echoes", "Online", "Online rooms"]),
    ("Games and mods", ["Your games", "Remake", "Paper Mario 64", "PM64: foes and more", "Super Paper Mario",
                        "Sticker Star", "Mods"]),
    ("Tools", ["Timer", "Practice states", "Debug", "Edit the file", "Editors", "Streaming"]),
    ("Display", ["Screen", "Frame rate", "Picture", "HUD and pop-ups"]),
    ("Graphics", ["Quality", "Remake look and HD", "Remaster and light", "Paper and 3D", "Loading and drivers"]),
    ("Audio", ["Volume", "Output", "Soundtrack"]),
    ("Controls", ["Controllers", "Rumble and light", "Touch layout", "Touch play", "Mouse and more"]),
    ("Accessibility", ["Seeing", "Hearing and reading", "Finding your way", "Action commands", "Battle info",
                       "Ways to play"]),
    ("Saves", ["Saving", "Backups and sync", "Move to another device"]),
    ("General", ["Language", "Starting", "Updates and help", "Your settings", "Tips", "More"]),
]

# rows the map does not list, and the row that owns them (a mode's own page, a panel's inner rows): the path takes
# the owner's page. (row, a pattern on the scenario's file name or None for any, the owner's label in the map);
# the first that fits wins.
OWNERS = [
    ("Start a run", r"pit1000|pit_1000", "Pit of 1000"),
    ("Your runs", r"pit1000|pit_1000", "Pit of 1000"),
    ("Continue the run", r"pit1000|pit_1000", "Pit of 1000"),
    ("Start a run", None, "Roguelike"),
    ("Your runs", None, "Roguelike"),
    ("Continue the run", None, "Roguelike"),
    ("Use this code", None, "Roguelike"),
    ("Start today's run", r"pit1000|pit_1000", "Pit of 1000"),
    ("Start today's run", None, "Roguelike"),
    ("A coin purse", None, "Roguelike"),
    ("The rules", None, "Pit of 1000"),
    ("New career", None, "Glitz Pit career"),
    ("Continue the career", None, "Glitz Pit career"),
    ("Leave the career", None, "Glitz Pit career"),
    ("Talk to Grubba", None, "Glitz Pit career"),
    ("Talk to Jolene", None, "Glitz Pit career"),
    ("Fight", None, "Boss refights"),
    ("Start Boss Rush 2.0", None, "Boss Rush 2.0"),
    ("Start the boss rush", None, "Boss rush"),
    ("Start at", None, "Boss rush"),
    ("Medals", None, "Boss rush"),
    ("Start the endless Glitz Pit", None, "Endless Glitz Pit"),
    ("Today's puzzle", None, "Battle puzzles"),
    ("Start the trial", None, "Time trials"),
    ("Leave the trial", None, "Time trials"),
    ("Enter the dojo", None, "Action-command dojo"),
    ("Race a ghost", None, "Ghost races"),
    ("Stop the race", None, "Ghost races"),
    ("See the board", None, "Leaderboards"),
    ("Board", None, "Leaderboards"),
    ("Visit the trophy room", None, "Trophy room"),
    ("Plaques and exhibits", None, "Trophy room"),
    ("Replay the curtain call", None, "Curtain call and Wrapped"),
    ("Show your Wrapped", None, "Curtain call and Wrapped"),
    ("Chapter 1", None, "Chapter select"),
    ("Chapter 1: Castle and Dragon", None, "Gallery"),
    ("Climb the Paper Tower", None, "The Paper Tower"),
    ("Leave the tower", None, "The Paper Tower"),
    ("Start from an act", None, "The Paper Tower"),
    ("Retry this scene", None, "The Paper Tower"),
    ("Rawk Hawk", None, "Exhibition matches"),
    ("Champions' gauntlet", None, "Exhibition matches"),
    ("Copy its code", None, "Your Troubles"),
    ("Start a quiz party", None, "Quiz party"),
    ("Play here", None, "Raid boss"),
    ("Quick join", None, "Raid boss"),
    ("Your Tattle card deck", None, "Tattle cards"),
    ("Start the Showdown", None, "Glitz Pit Showdown"),
    ("Start a co-op Pit run", None, "Pit of 100 Trials in co-op"),
    ("See the race board", None, "Race room"),
    ("Remake characters", None, "Remake look"),
    ("Remake menus", None, "Remake look"),
    ("Remake rooms", None, "Remake look"),
    ("Remake maps", None, "Remake look"),
    ("HD textures from your disc", None, "HD textures"),
    ("Calibrate sticks...", None, "Stick calibration"),
    ("Turn order in battle", None, "Turn order"),
    ("More read aloud", None, "Read text aloud"),
    ("Calmer fades", None, "Less flashing"),
    ("Read the message log", None, "Message log"),
    ("Your Paper Mario save", None, "A Paper Mario save"),
    ("Your Paper Mario ROM", None, "Link Paper Mario 64"),
    ("Your remake folder", None, "Link the remake"),
    ("Link", None, "Link your games"),
    ("Unlink", None, "Link your games"),
    ("Koops", None, "Link your games"),
    ("Pixls", None, "Link your games"),
    ("Tracks matched", None, "Link the remake"),
    ("Track", None, "Jukebox"),
    ("Remake track", None, "Jukebox"),
    ("Store worn", None, "Badge loadouts"),
    ("Choose player 3's controller", None, "Players"),
]

# a panel's name as a path's middle part ("Modes/Modes shown/Quiz party" is the switch inside the panel, not the
# mode's own row of the same name): the path takes the panel's page
PANELS = {"Modes shown"}

REWRITE = {"settings", "modes"}  # the kinds of home a path can name; the rest left Settings (listed, not rewritten)


def home_of(home):
    """a map entry's "home" as (kind, tab)"""
    if home.startswith("Settings > "):
        return "settings", home[len("Settings > "):]
    if home == "Start menu > Modes":
        return "modes", "Modes"
    if home == "Start menu > Journal":
        return "journal", "Journal"
    if home.startswith("Wardrobe"):
        return "wardrobe", "Wardrobe"
    if home == "Settings home":
        return "home", "Settings home"
    raise SystemExit(f"the map has a home this script does not know: {home!r}")


Res = collections.namedtuple("Res", "new status note")


class Map:
    def __init__(self, path=MAP):
        self.rows = json.load(open(path, encoding="utf-8"))
        self.by_label = collections.defaultdict(list)
        self.pages = collections.OrderedDict()  # new tab -> its pages (Settings' tabs and Modes)
        self.kind = {}
        self.old_tabs, self.old_pages, self.old_groups = set(), set(), set()
        self.pre = collections.defaultdict(collections.Counter)  # an old start of a path -> where its rows went
        for r in self.rows:
            self.by_label[r["label"]].append(r)
            d = self.dest(r)
            self.kind[d[1]] = d[0]
            if d[0] in REWRITE and r["sub"] not in self.pages.setdefault(d[1], []):
                self.pages[d[1]].append(r["sub"])
            tab, page, group = r["old"]
            self.old_tabs.add(tab)
            self.pre[(tab,)][d] += 1
            if page:
                self.old_pages.add(page)
                self.pre[(tab, page)][d] += 1
                self.pre[(page,)][d] += 1
            if group:
                self.old_groups.add(group)
                self.pre[(tab, group)][d] += 1
                if page:
                    self.pre[(page, group)][d] += 1
        self.old_names = self.old_tabs | self.old_pages
        # (an old tab's or page's name as a path's start)
        self.old_start = re.compile(r"(?<![A-Za-z/])(?:" + "|".join(
            map(re.escape, sorted(self.old_names, key=len, reverse=True))) + r")/(?=[A-Z])")
        self.all_pages = {p for ps in self.pages.values() for p in ps}

    @staticmethod
    def dest(r):
        kind, tab = home_of(r["home"])
        return kind, tab, r["sub"]

    def order_problems(self):
        """ORDER against the map: a tab or page one has and the other lacks"""
        out = []
        for tab, pages in ORDER:
            got = self.pages.get(tab)
            if got is None:
                out.append(f"ORDER has the tab {tab}, the map does not")
            elif sorted(got) != sorted(pages):
                out.append(f"{tab}: ORDER has {sorted(set(pages) - set(got))} more, the map has "
                           f"{sorted(set(got) - set(pages))} more")
        for tab in self.pages:
            if tab != "Modes" and tab not in dict(ORDER):
                out.append(f"the map has the tab {tab}, ORDER does not")
        return out

    def row_for(self, last, segs):
        """the map's row a path's last part names ("Bindings..." and "Bindings" are one), or None; a label the
        map has twice is picked by the path's old tab, then by its middle part"""
        rows = self.by_label.get(last)
        if not rows and last.endswith("..."):
            rows = self.by_label.get(last[:-3])
        if not rows:
            rows = self.by_label.get(last + "...")
        if not rows:
            return None
        if len(rows) > 1:
            for pick in (lambda r: segs[0] in (r["old"][0], r["old"][1]) and (len(segs) < 3 or segs[1] in r["old"]),
                         lambda r: segs[0] in (r["old"][0], r["old"][1])):
                some = [r for r in rows if pick(r)]
                if len(some) == 1:
                    return some[0]
            return None
        return rows[0]

    def owner_for(self, last, fname):
        for row, pattern, owner in OWNERS:
            if row == last and (pattern is None or re.search(pattern, fname)):
                rows = self.by_label.get(owner)
                return rows[0] if rows and len(rows) == 1 else None
        return None

    def is_new(self, segs):
        return len(segs) == 3 and segs[0] in self.pages and segs[1] in self.pages[segs[0]]

    def resolve_one(self, path, fname=""):
        """one path (no '|') to its new form"""
        segs = path.split("/")
        last = segs[-1]
        if len(segs) == 1:
            if path in self.old_names:
                return self.resolve_tab(path)
            return Res(None, "bare", "")
        if segs[0] not in self.old_names and segs[0] not in self.pages:
            return Res(None, "unmapped", "its first part is no tab or page, old or new")
        d, status = None, None
        panel_pages = {self.dest(self.by_label[p][0])[1:] for p in PANELS if len(self.by_label.get(p, ())) == 1}
        if self.is_new(segs) and (segs[0], segs[1]) in panel_pages:
            return Res(None, "same", "")  # (a panel's inner row, already on the panel's page: a second run)
        if len(segs) >= 3 and segs[-2] in PANELS and len(self.by_label.get(segs[-2], ())) == 1:
            d, status = self.dest(self.by_label[segs[-2]][0]), "panel"
        if d is None:
            row = self.row_for(last, segs)
            if row is not None:
                d, status = self.dest(row), "label"
            elif len(self.by_label.get(last, ())) > 1:
                return Res(None, "unmapped", "the map has this label more than once and the path does not say which")
        if d is None and len(segs) == 2 and segs[0] in self.old_tabs and last in self.old_pages:
            return self.resolve_tab(last)  # ("Enhancements/Field": a page, no row)
        c = None
        if d is None:
            c = self.pre.get(tuple(segs[:2])) if len(segs) >= 3 else None
            if c is None and self.is_new(segs):
                # (not an old tab and group, and a new tab and page: kept, so a second run changes nothing)
                return Res(None, "valid", "a new tab and page already; the row is not in the map")
            if c is None:
                c = self.pre.get((segs[0],))
        if d is None and not (c and len(c) == 1):
            # (all of its old tab or group on one page: that page; else the row's owner, a mode's own "Start a run")
            row = self.owner_for(last, fname)
            if row is not None:
                d, status = self.dest(row), "owner"
        note = ""
        if d is None:
            if self.is_new(segs):
                return Res(None, "valid", "a new tab and page already; the row is not in the map")
            if not c:
                return Res(None, "unmapped", "nothing of this tab is in the map")
            # (split: the tab most of it went to, then that tab's page most went to)
            by_tab = collections.Counter()
            for dd, n in c.items():
                by_tab[dd[:2]] += n
            top = by_tab.most_common(1)[0][0]
            d = next(dd for dd, _ in c.most_common() if dd[:2] == top)
            status = "prefix" if len(c) == 1 else "split"
            if status == "split":
                note = ", ".join(f"{t}/{p} {n}" for (_, t, p), n in c.most_common())
        if d[0] not in REWRITE:
            return Res(None, "left", f"{d[1]} > {d[2]}")
        new = f"{d[1]}/{d[2]}/{last}"
        if new == path:
            return Res(None, "same", "")
        return Res(new, status, note)

    def resolve(self, value, fname=""):
        """a TTYD_PAUSE_ROW value (paths joined by '|'): (the new value or None, [(old, Res)])"""
        parts = value.split("|")
        res = [self.resolve_one(p, fname) for p in parts]
        new = "|".join(r.new if r.new is not None else p for p, r in zip(parts, res))
        return (new if new != value else None), list(zip(parts, res))

    def resolve_tab(self, name, settings_only=False):
        """an old tab's or page's name alone (TTYD_SETTINGS_TAB): the new tab, with the page when all of it went
        to one page; when its rows went to several tabs, the tab most went to, as a split"""
        rows = [r for r in self.rows if r["old"][0] == name] if name in self.old_tabs else \
               [r for r in self.rows if r["old"][1] == name] if name in self.old_pages else []
        if not rows:
            segs = name.split("/")
            if name in self.pages or (len(segs) == 2 and segs[0] in self.pages and segs[1] in self.pages[segs[0]]):
                return Res(None, "same", "")
            return Res(None, "unmapped", "no tab or page of this name, old or new")
        tabs = collections.Counter(self.dest(r)[:2] for r in rows)
        pages = collections.Counter(self.dest(r) for r in rows)
        (kind, tab), _ = tabs.most_common(1)[0]
        note = ", ".join(f"{t} {n}" for (_, t), n in tabs.most_common()) if len(tabs) > 1 else ""
        if kind not in REWRITE or (settings_only and kind != "settings"):
            # (settings_only: the full settings page and the Settings home have Settings' 13 tabs, not Modes)
            return Res(None, "left", f"{tab}" + (f" ({note})" if note else ""))
        new = f"{tab}/{pages.most_common(1)[0][0][2]}" if len(pages) == 1 else tab
        if new == name:
            return Res(None, "same", note)
        return Res(new, "split" if len(tabs) > 1 else ("tab+page" if "/" in new else "tab"), note)


# --- a JSON file's strings, where they stand -------------------------------------------------------------------

_STR = re.compile(r'"(?:[^"\\]|\\.)*"', re.S)
_WS = re.compile(r"\s*")
_SCALAR = re.compile(r"[^\s,\]\}]+")


def json_strings(s):
    """every string VALUE of a JSON text as (start, end, path): path is the keys and list indexes down to it"""
    out = []

    def skip(i):
        return _WS.match(s, i).end()

    def value(i, path):
        i = skip(i)
        c = s[i]
        if c == "{":
            i = skip(i + 1)
            if s[i] == "}":
                return i + 1
            while True:
                m = _STR.match(s, skip(i))
                i = skip(m.end())
                if s[i] != ":":
                    raise ValueError("no ':' after a key")
                i = skip(value(i + 1, path + (json.loads(m.group()),)))
                if s[i] == ",":
                    i += 1
                    continue
                if s[i] != "}":
                    raise ValueError("no '}'")
                return i + 1
        if c == "[":
            i = skip(i + 1)
            if s[i] == "]":
                return i + 1
            n = 0
            while True:
                i = skip(value(i, path + (n,)))
                n += 1
                if s[i] == ",":
                    i += 1
                    continue
                if s[i] != "]":
                    raise ValueError("no ']'")
                return i + 1
        if c == '"':
            m = _STR.match(s, i)
            out.append((m.start(), m.end(), path))
            return m.end()
        return _SCALAR.match(s, i).end()

    value(0, ())
    return out


def json_literal(new, raw_old, old):
    """`new` written the way raw_old wrote `old` (plain or \\u-escaped), or None when raw_old is written some way
    json.dumps would not write it (then the string is left and said)"""
    for ascii_only in (False, True):
        if json.dumps(old, ensure_ascii=ascii_only) == raw_old:
            return json.dumps(new, ensure_ascii=ascii_only)
    return None


def differing(a, b, path=()):
    """the leaves two parsed JSON values differ at"""
    if isinstance(a, dict) and isinstance(b, dict) and list(a) == list(b):
        return [p for k in a for p in differing(a[k], b[k], path + (k,))]
    if isinstance(a, list) and isinstance(b, list) and len(a) == len(b):
        return [p for i, (x, y) in enumerate(zip(a, b)) for p in differing(x, y, path + (i,))]
    return [] if a == b and type(a) is type(b) else [path]


# --- the regular expressions the log checks are -----------------------------------------------------------------

_SPECIAL = set(".^$*+?{}[]|()\\")
# (the path of "[pause] row '<path>'": up to the quote, or to a group or class the check goes on with)
_ROW_RX = re.compile(r"(row ')((?:\\.|[^'\\(\[])*)")
_MORE_RX = re.compile(r"'((?:\\.|[^'\\(\[])*)")
_ROW_DOT_RX =re.compile(r"(row \.)((?:\\.|[^'\\(\[])*?)(?=\.:)")


def rx_plain(rx):
    """a regular expression's literal text, or None when it is more than escaped text"""
    # (an unescaped '.' is common in hand-written checks, "Bindings...": taken as the dot it stands for)
    if re.search(r"\\[A-Za-z0-9]", rx) or re.search(r"[\^$*+?{}|)\]]", re.sub(r"\\.", "", rx)):
        return None
    return re.sub(r"\\(.)", r"\1", rx)


def rx_like(text, model):
    """text escaped the way model escapes (model: the expression it replaces part of)"""
    escaped = set(re.findall(r"\\([^A-Za-z0-9])", model))
    return "".join("\\" + c if c in escaped or c in _SPECIAL else c for c in text)


class Run:
    """one pass over the files: what changed and what could not"""

    def __init__(self, m):
        self.m = m
        self.status = collections.Counter()           # status -> values
        self.by_old_tab = collections.Counter()       # the old first part -> values rewritten
        self.kinds = collections.Counter()            # where the value stood -> values rewritten
        self.listed = collections.defaultdict(lambda: collections.defaultdict(set))  # status -> value -> files
        self.notes = {}
        self.problems = []
        self.files_changed = []
        self.residual = collections.Counter()

    def note(self, status, old, res, fname, where):
        self.status[status] += 1
        if res.new is not None:
            self.by_old_tab[old.split("/")[0]] += 1
            self.kinds[where] += 1
        if status not in ("same", "label", "panel", "tab", "tab+page"):
            self.listed[status][old].add(fname)
        if res.note or res.new:
            self.notes[old] = (res.new, res.note)

    def path_value(self, value, fname, where):
        new, parts = self.m.resolve(value, fname)
        for old, res in parts:
            self.note(res.status, old, res, fname, where)
        return new

    def tab_value(self, value, fname, where):
        res = self.m.resolve_tab(value, settings_only=True)
        self.note(res.status, value, res, fname, where)
        return res.new

    def rx_rows(self, text, fname, where):
        """the "row '<path>'" checks in a regular expression"""
        def one(mm):
            raw = mm.group(2)
            plain = rx_plain(raw)
            if plain is None or "|" in plain or "/" not in plain:
                if plain is None and "/" in raw:
                    self.listed["a check too clever to rewrite"][raw].add(fname)
                return mm.group(0)
            res = self.m.resolve_one(plain, fname)
            if res.status not in ("label", "owner", "panel", "same"):
                # (a label with an apostrophe of its own, "Co-op players' own badges": the quote was not the end)
                more, at = plain, mm.end()
                for _ in range(2):
                    nxt = _MORE_RX.match(mm.string, at)
                    if nxt is None or rx_plain(nxt.group(1)) is None:
                        break
                    more, at = more + "'" + rx_plain(nxt.group(1)), nxt.end()
                    longer = self.m.resolve_one(more, fname)
                    if longer.status in ("label", "owner", "panel", "same"):
                        plain, res = more, longer
                        break
            self.note(res.status, plain, res, fname, where)
            if res.new is None:
                return mm.group(0)
            cut = max(raw.rfind("/"), 0)
            if raw[cut - 1:cut] == "\\":
                cut -= 1
            # (the row's own part stays as written; the new tab and page are escaped the way the line escapes)
            head = res.new[:len(res.new) - len(plain.rsplit("/", 1)[-1]) - 1]
            return mm.group(1) + rx_like(head, text) + raw[cut:]
        return _ROW_DOT_RX.sub(one, _ROW_RX.sub(one, text))

    def quoted_paths(self, text, fname, where):
        """a "Tab/.../Row" in prose (a description): the longest run of text from an old tab's name that ends on a
        row of the map (or one with an owner)"""
        out, i = [], 0
        for mm in self.m.old_start.finditer(text):
            if mm.start() < i:
                continue
            rest = text[mm.start():mm.start() + 140]
            for n in range(len(rest), mm.end() - mm.start(), -1):
                if n < len(rest) and (rest[n].isalnum() or rest[n - 1] == " "):
                    continue  # (not in the middle of a word)
                res = self.m.resolve_one(rest[:n], fname)
                if res.status == "same" or (res.status == "valid" and rest[n:n + 1] in ("'", "")):
                    break  # (a new path already)
                if res.status in ("label", "owner", "panel"):
                    self.note(res.status, rest[:n], res, fname, where)
                    out.append(text[i:mm.start()] + res.new)
                    i = mm.start() + n
                    break
        return "".join(out) + text[i:]

    def input_line(self, line, fname):
        """an input line's "row:<Old_tab>" (a tab's tile on the Settings home) and "row:sub:<Page>" """
        def one(mm):
            name = mm.group(2).replace("_", " ")
            if mm.group(1):
                if name not in self.m.all_pages:
                    self.listed["a sub-tab that is no new page (input line)"][mm.group(0)].add(fname)
                return mm.group(0)
            if name not in self.m.old_names or name in self.m.by_label:
                return mm.group(0)
            res = self.m.resolve_tab(name, settings_only=True)
            if res.status in ("split", "left", "unmapped"):
                self.listed["a tab's tile that is gone (input line): by hand"][mm.group(0)].add(fname)
                self.status["tile " + res.status] += 1
                return mm.group(0)
            if res.new is None:
                return mm.group(0)
            self.note(res.status, name, res, fname, "input row:<tab>")
            return "row:" + res.new.split("/")[0].replace(" ", "_")
        return re.sub(r"\brow:(sub:)?([^\s\"]+)", one, line)

    # --- a scenario --------------------------------------------------------------------------------------------

    def scenario(self, text, fname):
        """the scenario's text with its paths rewritten, or None when nothing changes"""
        try:
            before = json.loads(text)
            tokens = json_strings(text)
        except (ValueError, IndexError, AttributeError) as e:
            self.problems.append(f"{fname}: not read ({e})")
            return None
        edits, tab_changes, planned = [], {}, 0
        later = []
        for start, end, path in tokens:
            raw = text[start:end]
            if ("/" not in raw and "row:" not in raw and "[settings" not in raw
                    and "TTYD_SETTINGS_TAB" not in path and "TTYD_PAUSE_ROW" not in path):
                continue
            old = json.loads(raw)
            keys = [k for k in path if isinstance(k, str)]
            key = keys[-1] if keys else ""
            new = None
            if "env" in keys[:-1]:
                if key == "TTYD_PAUSE_ROW":
                    new = self.path_value(old, fname, "env TTYD_PAUSE_ROW")
                elif key == "TTYD_SETTINGS_TAB":
                    new = self.tab_value(old, fname, "env TTYD_SETTINGS_TAB")
                    if new is not None:
                        tab_changes[old] = new
                elif key == "TTYD_RESTART_SET":
                    new = re.sub(r"(TTYD_PAUSE_ROW=)([^;]*)",
                                 lambda mm: mm.group(1) + (self.path_value(mm.group(2), fname, "env TTYD_RESTART_SET")
                                                           or mm.group(2)), old)
            elif key == "input":
                new = self.input_line(old, fname)
            else:
                later.append((start, end, path, raw, old, key))
                continue
            if new is not None and new != old:
                edits.append((start, end, raw, old, new))
        for start, end, path, raw, old, key in later:
            new = old
            if key == "feature":
                new = self.path_value(old, fname, "clip.feature") or old
            elif key in ("desc", "shows"):
                new = self.quoted_paths(old, fname, key)
            else:
                new = self.rx_rows(old, fname, "log checks")
                for was, now in tab_changes.items():
                    # (the page prints the tab it was asked for: "[settings] <tab> on the launcher's page: N rows")
                    for form in {was, re.escape(was), was.replace(" ", "\\ ")}:
                        for tail in (" on the ", " rows:"):
                            new2 = new.replace("\\[settings\\] " + form + tail,
                                               "\\[settings\\] " + rx_like(now, old) + tail)
                            if new2 != new:
                                self.kinds["log checks ([settings] <tab> on the ... / rows:)"] += 1
                                new = new2
            if new != old:
                edits.append((start, end, raw, old, new))
        if not edits:
            self.count_residual(before, fname)
            return None
        out, i = [], 0
        for start, end, raw, old, new in sorted(edits):
            lit = json_literal(new, raw, old)
            if lit is None:
                self.problems.append(f"{fname}: a string written an unusual way, left: {raw[:80]}")
                continue
            out.append(text[i:start] + lit)
            i = end
            planned += 1
        result = "".join(out) + text[i:]
        after = json.loads(result)
        if len(differing(before, after)) != planned:
            self.problems.append(f"{fname}: the rewrite changed {len(differing(before, after))} values, "
                                 f"{planned} were meant: left as it was")
            return None
        self.check_logs(after, fname)
        self.count_residual(after, fname)
        return result if result != text else None

    def check_logs(self, after, fname):
        """every "row '<path>'" check that names one of the run's own paths names it as the env now has it"""
        asked, checks = set(), []

        def walk(o, key=None, in_env=False):
            if isinstance(o, dict):
                for k, v in o.items():
                    walk(v, k, in_env or k == "env")
            elif isinstance(o, list):
                for v in o:
                    walk(v, key, in_env)
            elif isinstance(o, str):
                if in_env and key == "TTYD_PAUSE_ROW":
                    asked.update(o.split("|"))
                elif in_env and key == "TTYD_RESTART_SET":
                    for mm in re.finditer(r"TTYD_PAUSE_ROW=([^;]*)", o):
                        asked.update(mm.group(1).split("|"))
                elif not in_env and key not in ("desc", "shows", "feature", "input"):
                    for mm in _ROW_RX.finditer(o):
                        checks.append((mm.group(2), o))
        walk(after)
        lasts = {a.rsplit("/", 1)[-1] for a in asked if "/" in a}
        for raw, whole in checks:
            plain = rx_plain(raw)
            if plain is None or "/" not in plain:
                continue
            if plain.rsplit("/", 1)[-1] in lasts and not any(a.startswith(plain) for a in asked):
                self.problems.append(f"{fname}: a check names '{plain}', which the run does not ask for "
                                     f"({', '.join(sorted(asked))})")

    def count_residual(self, data, fname):
        """strings that still name a tab that is gone, as the start of a path"""
        gone = sorted(self.m.old_tabs - set(self.m.pages), key=len, reverse=True)
        rx = re.compile(r"(?<![A-Za-z/])(" + "|".join(map(re.escape, gone)) + r")\\?/(?=[A-Z])")

        def walk(o):
            if isinstance(o, dict):
                for v in o.values():
                    walk(v)
            elif isinstance(o, list):
                for v in o:
                    walk(v)
            elif isinstance(o, str):
                for mm in rx.finditer(o):
                    self.residual[mm.group(1)] += 1
                    self.listed["still names a gone tab after the rewrite"][o[max(0, mm.start() - 20):mm.end() + 50]].add(fname)
        walk(data)

    # --- a generator -------------------------------------------------------------------------------------------

    def generator(self, text, fname):
        """a generator script: its plain string literals that are a path (or a path's "Tab/" start); what it
        composes from parts is listed for a person. Returns (the new text or None, a report line or None)"""
        try:
            toks = list(tokenize.generate_tokens(io.StringIO(text).readline))
        except (tokenize.TokenError, SyntaxError, IndentationError) as e:
            self.problems.append(f"{fname}: not read ({e})")
            return None, None
        if not re.search(r"TTYD_PAUSE_ROW|TTYD_SETTINGS_TAB|row '", text):
            return None, None  # (no generator of settings paths)
        lines = text.splitlines(keepends=True)
        starts = [0]
        for ln in lines:
            starts.append(starts[-1] + len(ln))
        edits, composed, bare, left, tables = [], set(), collections.Counter(), 0, set()
        fstring = getattr(tokenize, "FSTRING_MIDDLE", None)
        old_start = re.compile(r"^(?:" + "|".join(map(re.escape, sorted(self.m.old_names, key=len, reverse=True)))
                               + r")/")
        for t in toks:
            if fstring is not None and t.type == fstring:
                if old_start.match(t.string):
                    composed.add(t.start[0])
                continue
            if t.type != tokenize.STRING:
                continue
            mm = re.match(r"^([A-Za-z]*)('''|\"\"\"|'|\")(.*)\2$", t.string, re.S)
            if not mm or len(mm.group(2)) == 3:
                continue
            prefix, quote, body = mm.group(1).lower(), mm.group(2), mm.group(3)
            if "f" in prefix:
                if old_start.match(body):
                    composed.add(t.start[0])
                continue
            if "b" in prefix:
                continue
            try:
                value = ast.literal_eval(t.string)
            except (ValueError, SyntaxError):
                continue
            new = None
            if value in self.m.old_names:
                res = self.m.resolve_tab(value)
                if res.status != "same":
                    bare[value] += 1
                continue
            if "row '" in value or "row \\'" in value:
                new = self.rx_rows(value, fname, "generator log checks")
            elif old_start.match(value) and value.endswith("/"):
                c = self.m.pre.get(tuple(value[:-1].split("/")))
                if c and len(c) == 1 and next(iter(c))[0] in REWRITE:
                    (_, tab, page), = c
                    new = f"{tab}/{page}/"
                    self.kinds["generator path starts"] += 1
                    self.status["prefix"] += 1
                else:
                    composed.add(t.start[0])
                    self.listed["a generator's path start that splits or left Settings: by hand"][value].add(
                        f"{fname}:{t.start[0]}")
            elif old_start.match(value) and "\n" not in value and len(value) < 300:
                new = self.path_value(value, fname, "generator literals")
                if new is None:
                    left += 1
            if new is None or new == value:
                continue
            if body != value or quote in new or ("\\" in new and "r" not in prefix):
                self.problems.append(f"{fname}:{t.start[0]}: a literal with escapes, by hand: {t.string[:80]}")
                continue
            a = starts[t.start[0] - 1] + t.start[1]
            b = starts[t.end[0] - 1] + t.end[1]
            edits.append((a, b, mm.group(1) + quote + new + quote))
        groups = "|".join(map(re.escape, sorted(self.m.old_groups | self.m.old_pages, key=len, reverse=True)))
        table = re.compile(r"\bpage[\"']?\]?\s*[:=]\s*[\"'](?:" + groups + r")[\"']")
        for n, ln in enumerate(lines, 1):
            code = ln.split("#")[0]
            if table.search(code):
                tables.add(n)  # (a table's page="Battles": an old page or group a path is put together from)
            if re.search(r"TTYD_(PAUSE_ROW|SETTINGS_TAB)", code) and re.search(
                    r"TTYD_(PAUSE_ROW|SETTINGS_TAB)[\"']?\]?\s*[:=]\s*(?![\"'][^\"']*[\"']\s*[,})\]]|None)\S", code):
                if not any(starts[n - 1] <= a < starts[n] for a, _, _ in edits):
                    composed.add(n)
        out, i = [], 0
        for a, b, lit in sorted(edits):
            out.append(text[i:a] + lit)
            i = b
        result = "".join(out) + text[i:]
        if edits:
            try:
                compile(result, fname, "exec")
            except SyntaxError as e:
                self.problems.append(f"{fname}: the rewrite does not compile ({e}): left as it was")
                return None, None
        report = None
        if edits or composed or bare or left or tables:
            report = (f"{fname}: {len(edits)} literals rewritten"
                      + (f"; a table of old pages or groups (page=...) on {len(tables)} lines from line "
                         f"{min(tables)}: by hand" if tables else "")
                      + (f"; composes paths at lines {','.join(map(str, sorted(composed)))}" if composed else "")
                      + (f"; old tab names alone: {', '.join(f'{k} x{v}' for k, v in sorted(bare.items()))}"
                         if bare else ""))
        return (result if edits and result != text else None), report


def read(path):
    with open(path, "rb") as f:
        data = f.read()
    return data, data.decode("utf-8")


def targets(only, root=ROOT, new_rows=False):
    scen = sorted(glob.glob(os.path.join(root, "tests", "port", "testpass", "*.json")))
    if not new_rows:
        # (the regroup's own rows, s3_*.json, were written against the new table: not swept)
        scen = [p for p in scen if not os.path.basename(p).startswith("s3_")]
    gens = [p for p in sorted(glob.glob(os.path.join(root, "tools", "port", "gen_*.py")))
            if os.path.basename(p) not in MINE]
    if only:
        scen = [p for p in scen if fnmatch.fnmatch(os.path.basename(p), only)]
        gens = [p for p in gens if fnmatch.fnmatch(os.path.basename(p), only)]
    return scen, gens


# --- the survey --------------------------------------------------------------------------------------------------

_MOVE = re.compile(r"^(press (down|up)\b|hold (down|up)\b|dev pad \d+ (down|up)\b|dev key (down|up)\b|"
                   r"key (Down|Up)\b|dev touch stick-(down|up)\b)")
_OPEN = re.compile(r"press_until_tab \S+ settings|tab=settings then|(click|finger) tab:settings|page=settings")
_CLOSE = re.compile(r"^(press start|press_until_control|press_until_menu|end$)|menu closed|nomenu")
_NAMED = re.compile(r"\b(s?row|prow|orow)[:=]")
_TAP = re.compile(r"^(tap|dev click|dev finger) [0-9.]+ [0-9.]+\s*$")


def survey(m, only, root=ROOT):
    scen, gens = targets(only, root)
    shapes, tabs, search, inputs = (collections.Counter() for _ in range(4))
    counted, stepped, tapped = [], [], []
    for p in scen:
        name = os.path.basename(p)
        try:
            d = json.loads(read(p)[1])
        except ValueError:
            continue
        if not isinstance(d, dict):
            continue
        envs = []

        def walk(o):
            if isinstance(o, dict):
                for k, v in o.items():
                    if k == "env" and isinstance(v, dict):
                        envs.append(v)
                    else:
                        walk(v)
            elif isinstance(o, list):
                for v in o:
                    walk(v)
        walk(d)
        anchor = False
        page_open = False
        for e in envs:
            v = e.get("TTYD_PAUSE_ROW")
            if isinstance(v, str):
                anchor = True
                for part in v.split("|"):
                    segs = part.split("/")
                    first = ("old tab" if segs[0] in m.old_tabs else "old page" if segs[0] in m.old_pages
                             else "label" if len(segs) == 1 else "other")
                    mid = "" if len(segs) < 3 else ("/page" if segs[1] in m.old_pages else "/group"
                                                    if segs[1] in m.old_groups else "/other")
                    last = "row in the map" if m.row_for(segs[-1], segs) else "row not in the map"
                    shapes[f"{first}{mid}/{last}" if len(segs) > 1 else f"alone: {last}"] += 1
                if "|" in v:
                    shapes["(values of several paths joined by '|')"] += 1
            for k, c in (("TTYD_SETTINGS_TAB", tabs), ("TTYD_SETTINGS_SEARCH", search)):
                if isinstance(e.get(k), str):
                    c[e[k]] += 1
            page_open |= "TTYD_SETTINGS_OPEN" in e or str(e.get("TTYD_LAUNCHER_TAB", "")).startswith("Settings")
        lines = [ln for ln in d.get("input") or [] if isinstance(ln, str)]
        for ln in lines:
            for mm in re.finditer(r"\b(row:sub|row|srow|tab):([^\s\"]+)", ln):
                what = mm.group(2).replace("_", " ")
                if mm.group(1) == "row:sub":
                    inputs[f"{mm.group(1)}:{mm.group(2)}"] += 1
                elif mm.group(1) == "tab":
                    inputs["tab:" + (mm.group(2) if not mm.group(2).isdigit() else "<a number>")] += 1
                elif what in m.old_names and what not in m.by_label:
                    inputs[f"{mm.group(1)}:<a tab or page: {mm.group(2)}>"] += 1
            if re.match(r"press_until_tab \S+ \d", ln):
                inputs["press_until_tab <dir> <a number>"] += 1
        # presses counted to a row: in the Settings tab (from the line that reaches it to the menu's close)
        moves = taps = 0
        named = False
        inside = page_open
        for ln in lines:
            if _OPEN.search(ln):
                inside = True
                continue
            if not inside:
                continue
            if _CLOSE.search(ln) and not _OPEN.search(ln):
                inside = page_open
                continue
            if _NAMED.search(ln):
                named = True
            elif _MOVE.match(ln):
                moves += 1
            elif _TAP.match(ln):
                taps += 1
        if moves >= 2 and not anchor and not named:
            counted.append((name, moves))
        elif moves >= 1 and (anchor or named):
            stepped.append((name, moves))
        if taps:
            tapped.append((name, taps))
    out = ["TTYD_PAUSE_ROW forms (each path of a value):"]
    out += [f"  {n:5d}  {k}" for k, n in shapes.most_common()]
    out.append(f"TTYD_SETTINGS_TAB values ({sum(tabs.values())}): " + ", ".join(f"{k} {n}" for k, n in tabs.most_common()))
    out.append(f"TTYD_SETTINGS_SEARCH values ({sum(search.values())}, {len(search)} different; words, not paths)")
    out.append("input lines that name a tab, page or sub-tab:")
    out += [f"  {n:5d}  {k}" for k, n in inputs.most_common()]
    gl = []
    for p in sorted(glob.glob(os.path.join(HERE, "*.py"))):
        t = read(p)[1]
        n = len(re.findall(r"TTYD_PAUSE_ROW|TTYD_SETTINGS_TAB", t))
        if n and os.path.basename(p) not in MINE:
            gl.append(f"{os.path.basename(p)} ({n})")
    out.append(f"scripts under tools/port that name TTYD_PAUSE_ROW or TTYD_SETTINGS_TAB ({len(gl)}): " + ", ".join(gl))
    out.append(f"scenarios that COUNT presses to a row in Settings (2 or more up/down, no TTYD_PAUSE_ROW, no "
               f"row named): {len(counted)}")
    out += [f"  {n} ({k} presses)" for n, k in counted]
    out.append(f"scenarios that step up/down from a named row (TTYD_PAUSE_ROW or row:), which a changed row order "
               f"breaks the same way: {len(stepped)}")
    out.append(f"scenarios that tap fixed places with Settings open: {len(tapped)}")
    return out, stepped, tapped


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--map", default=MAP)
    ap.add_argument("--root", default=ROOT, help="the repository to work on (default: this one)")
    ap.add_argument("--apply", action="store_true", help="write the files (without it: a dry run)")
    ap.add_argument("--dry-run", action="store_true", help="the default: change nothing, print the counts")
    ap.add_argument("--only", help="a glob on the file's name")
    ap.add_argument("--new-rows", action="store_true", help="the regroup's own s3_*.json rows too (left out by default)")
    ap.add_argument("--list", help="write every value and its files to this file")
    ap.add_argument("--survey", action="store_true", help="the forms the paths take today; press-counting scenarios")
    a = ap.parse_args()
    if a.apply and a.dry_run:
        ap.error("--apply and --dry-run")
    m = Map(a.map)
    for line in m.order_problems():
        print("order:", line)
    for row, _, owner in OWNERS:
        if len(m.by_label.get(owner, ())) != 1:
            print(f"owners: '{owner}' (for '{row}') is not a label of the map")
    if a.survey:
        out, stepped, tapped = survey(m, a.only, a.root)
        print("\n".join(out))
        if a.list:
            with open(a.list, "w", encoding="utf-8", newline="\n") as f:
                f.write("\n".join(out) + "\n\nstep from a named row:\n" + "\n".join(f"  {n} ({k})" for n, k in stepped)
                        + "\n\nfixed taps with Settings open:\n" + "\n".join(f"  {n} ({k})" for n, k in tapped) + "\n")
        return 0
    run = Run(m)
    scen, gens = targets(a.only, a.root, a.new_rows)
    changed, gen_reports = [], []
    for p in scen:
        data, text = read(p)
        new = run.scenario(text, os.path.basename(p))
        if new is not None:
            changed.append((p, new.encode("utf-8")))
    n_scen = len(changed)
    for p in gens:
        data, text = read(p)
        new, report = run.generator(text, os.path.basename(p))
        if report:
            gen_reports.append(report)
        if new is not None:
            changed.append((p, new.encode("utf-8")))
    if a.apply:
        for p, data in changed:
            with open(p, "wb") as f:
                f.write(data)
    done = "rewritten" if a.apply else "to rewrite (dry run: nothing written)"
    print(f"files {done}: {n_scen} of {len(scen)} scenarios, {len(changed) - n_scen} of {len(gens)} generators")
    print("values rewritten, by where they stand: " + ", ".join(f"{k} {n}" for k, n in run.kinds.most_common()))
    print("by how the new place was found: " + ", ".join(f"{k} {run.status[k]}" for k in
          ("label", "owner", "panel", "prefix", "split", "tab", "tab+page") if run.status[k]))
    print("left as they are: " + ", ".join(f"{k} {n}" for k, n in run.status.most_common()
          if k in ("same", "valid", "bare", "left", "unmapped", "tile split", "tile left", "tile unmapped")))
    print("by old tab (the path's first part): " + ", ".join(f"{k} {n}" for k, n in run.by_old_tab.most_common()))
    order = ["split", "left", "unmapped", "valid", "bare"] + sorted(k for k in run.listed if k not in (
        "split", "left", "unmapped", "valid", "bare", "owner", "prefix")) + ["owner", "prefix"]
    full = []
    for status in order:
        vals = run.listed.get(status)
        if not vals:
            continue
        head = {"split": "SPLIT (its old tab or group went to several pages; the row is not in the map: it took "
                         "the page most went to. Check)",
                "left": "LEFT SETTINGS (Journal, Wardrobe, Settings home, or a page of Modes for the full page: not "
                        "rewritten)",
                "unmapped": "NOT MAPPABLE", "valid": "a new tab and page already, the row not in the map: kept",
                "bare": "a row's name alone (found by name wherever it is): kept",
                "owner": "by owner (OWNERS in this script)", "prefix": "by prefix (all of the old tab or group "
                                                                      "went to one page)"}.get(status, status)
        total = sum(len(v) for v in vals.values())
        full.append(f"== {head}: {len(vals)} different, in {total} files")
        for v, files in sorted(vals.items(), key=lambda kv: (-len(kv[1]), kv[0])):
            new, note = run.notes.get(v, (None, ""))
            fl = sorted(files)
            full.append(f"  {len(files):4d}  {v}" + (f"  ->  {new}" if new else "") + (f"  [{note}]" if note else "")
                        + f"  ({', '.join(fl[:3])}{', ...' if len(fl) > 3 else ''})")
    for line in full:
        if line.startswith("==") or a.list is None:
            print(line)
    if run.residual:
        print("still naming a gone tab after the rewrite: " + ", ".join(f"{k} {n}" for k, n in run.residual.most_common()))
    print("generators:")
    for r in gen_reports:
        print("  " + r)
    for pr in run.problems:
        print("PROBLEM:", pr)
    if a.list:
        with open(a.list, "w", encoding="utf-8", newline="\n") as f:
            f.write("\n".join(full) + "\n\nfiles:\n" + "\n".join("  " + os.path.relpath(p, a.root) for p, _ in changed)
                    + "\n")
    return 1 if run.problems else 0


if __name__ == "__main__":
    sys.exit(main())
