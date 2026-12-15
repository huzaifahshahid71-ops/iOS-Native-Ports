#!/usr/bin/env python3
"""The settings places a test row names, checked against the settings as the code lays them out today: no game run,
no build, a few seconds for every row.

The table (--table OUT.json writes it): port/settings/settings_layout.cpp's kLayout, read as the game reads it
(TAB = a tab, GROUP = a page of it, ITEM/FROM/NEW/NEW_FROM = its rows; .fold() a row folded into another, never
shown; .lab("id") a Lab's row), each tab, page and row with an id (its index: "8", "8.1", "8.1.0"), kOldTabs' old
tab names (what $TTYD_PAUSE_ROW still accepts for them), pause_settings_aurora.c's kOldModes (old Modes pages), and
the Start menu's tab ids. Rows that a page builds itself (a form's buttons: "Calibrate sticks...", "Play today's
puzzle", a panel's lines) are no kLayout row; for those the label only has to be a string in the code (port/).

What a row names, and the check (tools/port/testpass_lint.py's "label" check only asks whether a name is a string
anywhere; this asks whether the place is there):

  $TTYD_PAUSE_ROW (and TTYD_RESTART_SET's), each '|' part, "Tab[/Page[/Panel]]/Row" or "Row"
  $TTYD_SETTINGS_TAB "Tab[/Page]" (or a Start menu tab index)    $TTYD_SETTINGS_FOCUS "<a row's label>"
  log_must "[pause] row '<path>'" / "[pause] row path <path> -> <Tab>/<Page>/<Row>" / "[pause] set <Row>:" /
           "[s3] settings tab <given>: <Tab> > <Page>" / "[s3] settings page: <Tab> > <Page>"
  input "row:" "srow:" "orow:" "wrow:" "prow:" targets, "row=" "orow=" "wrow=" conditions ('_' a space),
        "tab=N" / "page=N" (the Start menu's tabs: settings, modes, online, wardrobe or an index)

Each finding is STALE (the game cannot find it: the row's run fails on it; testpass.py lint fails the row) or OLD
(the game still finds it through the old names and its search of every page, but the path is not where the row is
today; reported, not failed). Each comes with the nearest current place.

  python tools/port/settings_paths.py                         every row: the findings, one a line
  python tools/port/settings_paths.py --changed-since REF     the rows added or changed since git REF
  python tools/port/settings_paths.py --only 'grad_*' --check exit 1 on any STALE finding
  python tools/port/settings_paths.py --md STALE_ROWS.md      the list as a Markdown table (STALE, then OLD)
  python tools/port/settings_paths.py --table out.json        the table itself
  (testpass.py lint runs it on each row it lints: problems_for(scenario))
"""
import argparse
import difflib
import fnmatch
import glob
import hashlib
import json
import os
import re
import subprocess
import sys
import tempfile

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
ROWS = os.path.join(REPO, "tests", "port", "testpass")
LAYOUT = os.path.join(REPO, "port", "settings", "settings_layout.cpp")
PAUSE = os.path.join(REPO, "port", "src", "aurora", "pause_settings_aurora.c")
SRC_EXT = (".c", ".cpp", ".cc", ".h", ".hpp", ".inc", ".m", ".mm")

# the Start menu's tabs by id (port/include/port/pause_settings.h, menu3.h; flows_pc.c's tab= / page=)
START_TABS = {"settings": 5, "modes": 6, "online": 7, "wardrobe": 0}
START_TAB_MAX = 8  # (PORT_PAUSE_QUIT_TAB)

_LIT = re.compile(r'(?:u8|L|u|U)?"((?:[^"\\\n]|\\.)*)"')
_COMMENT = re.compile(r'/\*.*?\*/|//[^\n]*|(?:u8|L|u|U)?"(?:[^"\\\n]|\\.)*"|\'(?:[^\'\\\n]|\\.)*\'', re.S)


def _uncomment(src):
    return _COMMENT.sub(lambda m: m.group(0) if m.group(0)[-1] in "\"'" else " " * 0 + "\n" * m.group(0).count("\n"),
                        src)


def _unescape(s):
    return re.sub(r'\\(.)', lambda m: {"n": "\n", "t": "\t"}.get(m.group(1), m.group(1)), s)


# --- the table --------------------------------------------------------------------------------------------------

class Table:
    def __init__(self):
        src = _uncomment(open(LAYOUT, encoding="utf-8").read())
        body = src[src.index("const Row kLayout[] = {"):]
        body = body[:body.index("\n};")]
        self.tabs = []  # [{"id", "name", "settings", "pages": [{"id", "name", "rows": [{"id", "label", ...}]}]}]
        row_re = re.compile(r'\b(TAB|GROUP|ITEM|FROM|NEW|NEW_FROM)\("((?:[^"\\]|\\.)*)"(?:\s*,\s*"((?:[^"\\]|\\.)*)")?'
                            r'\)((?:\s*\.\s*(?:lab|fold|home)\([^)]*\))*)')
        tab = page = None
        for kind, name, frm, mods in row_re.findall(body):
            name = _unescape(name)
            if kind == "TAB":
                tab = {"id": str(len(self.tabs)), "name": name, "pages": []}
                self.tabs.append(tab)
                page = None
            elif kind == "GROUP":
                page = {"id": f"{tab['id']}.{len(tab['pages'])}", "name": name, "rows": []}
                tab["pages"].append(page)
            else:
                if page is None:  # (rows before a tab's first page)
                    page = {"id": f"{tab['id']}.{len(tab['pages'])}", "name": "", "rows": []}
                    tab["pages"].append(page)
                r = {"id": f"{page['id']}.{len(page['rows'])}", "label": name}
                if frm:
                    r["from"] = _unescape(frm)
                m = re.search(r'\.lab\("([^"]+)"\)', mods)
                if m:
                    r["lab"] = m.group(1)
                if ".fold(" in mods:
                    r["folded"] = True
                if kind.startswith("NEW"):
                    r["new"] = True
                page["rows"].append(r)
        n = int(re.search(r"kSettingsTabs = (\d+)", src).group(1))
        for t in self.tabs:
            t["settings"] = int(t["id"]) < n
        olds = src[src.index("kOldTabs[]"):]
        self.old_tabs = {o: {"tab": t, "page": p} for o, t, p in
                         re.findall(r'\{"([^"]+)", "([^"]+)", "([^"]+)"\}', olds[:olds.index("};")])}
        try:
            psrc = open(PAUSE, encoding="utf-8").read()
            om = psrc[psrc.index("} kOldModes[] = {"):]
            om = om[:om.index("};")]
            self.old_modes = {o: {"tab": t, "page": p} for o, t, p in
                              re.findall(r'\{"([^"]+)", "([^"]+)", "([^"]+)"\}', om)}
        except (OSError, ValueError):
            self.old_modes = {}
        self.tab = {t["name"]: t for t in self.tabs}
        self.places = {}  # label -> [(tab, page, row)], shown rows
        self.folded = {}
        for t in self.tabs:
            for p in t["pages"]:
                for r in p["rows"]:
                    (self.folded if r.get("folded") else self.places).setdefault(r["label"], []).append(
                        (t["name"], p["name"], r))
        self.pages = {}  # page name -> [tab]
        for t in self.tabs:
            for p in t["pages"]:
                if p["name"]:
                    self.pages.setdefault(p["name"], []).append(t["name"])
        self.labels = sorted(self.places)
        # kLabs: a Lab's own switch is a row named by the feature's name, only while it has one: a TAG never, a
        # FEATURE (graduated) not when its own row took over (kOwnRow). Those names are no row then.
        own = src[src.index("kOwnRow[]"):] if "kOwnRow[]" in src else ""
        own_ids = set(re.findall(r'\{"([a-z0-9_]+)", \{', own[:own.index("};")])) if own else set()
        self.labs = {}
        for kind, lid, name in re.findall(r'^\s*(FEATURE|LAB|TAG|EXPERIMENTAL)\("([a-z0-9_]+)",\s*"((?:[^"\\]|\\.)*)"',
                                          src, re.M):
            self.labs[lid] = {"kind": kind, "name": _unescape(name),
                              "switch": kind in ("LAB", "EXPERIMENTAL") or (kind == "FEATURE" and lid not in own_ids)}
        self.no_switch = {x["name"] for x in self.labs.values() if not x["switch"]} - \
            {x["name"] for x in self.labs.values() if x["switch"]}
        self._strings = None
        self._formats = None
        self._near = {}

    # (the code's strings: a page's own rows, panels' lines, forms' buttons; git grep reads them in a second)
    @property
    def strings(self):
        if self._strings is None:
            count = {}
            try:
                text = subprocess.run(["git", "-C", REPO, "grep", "--untracked", "-h", "-o", "-E",
                                       # (any length, "" too: a "" or a literal over 80 characters once put the
                                       # match out of step, the rest of its line read between the quotes;
                                       # second_player.cpp's {"", "Choose player 2's controller", ...})
                                       r'"([^"\\]|\\.)*"', "--"] + [f"port/*{e}" for e in SRC_EXT] +
                                      ["*.lua"],  # (a Lua mod's own rows: the test mods' and the examples')
                                      capture_output=True, text=True, encoding="utf-8", errors="replace").stdout
            except OSError:
                text = ""
            for lit in text.splitlines():
                lit = lit[1:-1]
                lit = _unescape(lit) if "\\" in lit else lit
                count[lit] = count.get(lit, 0) + 1
            # (a Lab's name with no switch row, said only in kLabs: no row; "HD textures from your disc" after
            # it graduated into HD textures)
            self._strings = {s for s, n in count.items() if not (n == 1 and s in self.no_switch)}
        return self._strings

    def page_names(self, tab):
        return [p["name"] for p in self.tab[tab]["pages"] if p["name"]]

    def rows_on(self, tab, page=None):
        t = self.tab[tab]
        return [r["label"] for p in t["pages"] if page is None or p["name"] == page for r in p["rows"]
                if not r.get("folded")]

    def is_label(self, label):
        """a row the game can find by this name: a kLayout row, or a string in the code (a page's own rows; the
        game also matches "<name>..." and a printf'd form: "Chapter %d")"""
        if label in self.places:
            return True
        s = self.strings
        if label in s or label + "..." in s or label + ":" in s:
            return True
        if re.search(r"\d", label):
            pat = re.sub(r"\d+", "%d", label)
            if pat in s or pat.replace("%d", "%u") in s or pat.replace("%d", "%i") in s:
                return True
        # (a printf'd row: "Duel: %s", "Chapter %d: %s")
        if self._formats is None:
            fm = []
            for x in s:
                # (a format that starts with a word of its own: "Duel: %s", not "%sx" or "C%s")
                if "%" in x and len(x) <= 60 and re.match(r"[A-Za-z][\w'.-]{2,}[ :]", x) and \
                        re.search(r"%[-+ 0-9.]*[sdui]", x):
                    rx = "".join(".+" if re.fullmatch(r"%[-+ 0-9.]*[sdui]", p) else re.escape(p.replace("%%", "%"))
                                 for p in re.split(r"(%[-+ 0-9.]*[sdui])", x))
                    fm.append(re.compile(rx + r"(\.\.\.)?"))
            self._formats = fm
        return any(f.fullmatch(label) for f in self._formats)

    def where(self, label, tab_hint=None):
        """the current path of a kLayout row (its tab first when it has one there)"""
        got = self.places.get(label) or []
        got = sorted(got, key=lambda x: x[0] != tab_hint)
        if not got:
            return None
        t, p, _ = got[0]
        return "/".join(x for x in (t, p, label) if x)

    def nearest(self, label, tab=None, page=None):
        key = (label, tab, page)
        if key in self._near:
            return self._near[key]
        best = None
        pools = []
        if tab in self.tab:
            pools.append(self.rows_on(tab, page if page in self.page_names(tab) else None))
        pools.append(self.labels)
        for pool in pools:
            # (a short name of today's for a longer one of before: "HD textures from your disc" -> "HD textures")
            low = label.lower()
            pre = [x for x in pool if len(x) >= 4 and (label.startswith(x + " ") or x.startswith(label + " ") or
                                                       low.endswith(" " + x.lower()))]
            if pre:
                best = self.where(max(pre, key=len), tab)
                break
            m = difflib.get_close_matches(label, pool, n=1, cutoff=0.6)
            if m:
                best = self.where(m[0], tab)
                break
        if best is None:
            # (a page's own row: the code's strings of a near length)
            low = label.lower()
            pool = [s for s in self.strings if abs(len(s) - len(label)) <= 8 and s[:1].isupper()
                    and s[:1].lower() == low[:1]]
            m = difflib.get_close_matches(label, pool, n=1, cutoff=0.7)
            best = m[0] if m else None
        self._near[key] = best
        return best

    def fingerprint(self):
        """the table and the code's strings, hashed: a row's findings kept from a run against the same"""
        h = hashlib.sha1(json.dumps([self.tabs, self.old_tabs, self.old_modes, sorted(self.no_switch)],
                                    sort_keys=True).encode())
        h.update("\x00".join(sorted(self.strings)).encode("utf-8", "replace"))
        h.update(open(os.path.abspath(__file__), "rb").read())  # (the check itself)
        return h.hexdigest()

    def to_json(self):
        return {"generated_from": ["port/settings/settings_layout.cpp kLayout, kOldTabs, kSettingsTabs",
                                   "port/src/aurora/pause_settings_aurora.c kOldModes"],
                "tabs": self.tabs, "old_tabs": self.old_tabs, "old_modes": self.old_modes,
                "start_menu_tabs": dict(START_TABS, quit=START_TAB_MAX),
                "paths": [f"{t['name']}/{p['name']}/{r['label']}" if p["name"] else f"{t['name']}/{r['label']}"
                          for t in self.tabs for p in t["pages"] for r in p["rows"] if not r.get("folded")]}

    # --- one path ---------------------------------------------------------------------------------------------

    def check_pause_path(self, path):
        """$TTYD_PAUSE_ROW's form: None (current), or (severity, why, suggestion)"""
        path = path.strip()
        if not path:
            return None
        parts = [x.strip() for x in path.split("/")]
        label = parts[-1]
        if label in self.folded and label not in self.places:
            return ("STALE", f"row '{label}' is folded into another row (never shown)", self.nearest(label))
        known = self.is_label(label)
        if len(parts) == 1:
            if known:
                return None
            return ("STALE", f"no row '{label}'", self.nearest(label))
        tab, mids = parts[0], parts[1:-1]
        here = self.where(label, tab)
        if tab not in self.tab:
            if tab in self.old_tabs:
                if label in self.places:
                    return ("OLD", f"'{tab}' is a tab of before the regroup", here)
                if not known:
                    return ("STALE", f"'{tab}' is an old tab and no row '{label}'", self.nearest(label))
                o = self.old_tabs[tab]
                return ("OLD", f"'{tab}' is a tab of before the regroup",
                        "/".join([o["tab"]] + mids[-1:] + [label]) if mids else f"{o['tab']}/{label}")
            if label in self.places:
                return ("OLD", f"'{tab}' is no tab (the row is found by its label)", here)
            return ("STALE", f"'{tab}' is no tab" + ("" if known else f" and no row '{label}'"),
                    self.nearest(label) if not known else None)
        if not known:
            return ("STALE", f"no row '{label}'", self.nearest(label, tab, mids[0] if mids else None))
        if tab == "Modes" and mids == ["Shown"]:
            return None  # ("Modes/Shown/<mode>": that mode's switch on the Modes shown checklist)
        if label in self.places:
            ok = any(t == tab and (not mids or mids[0] == p or self._panel_ok(tab, p, mids)) for t, p, _ in
                     self.places[label])
            if ok:
                return None
            if mids and mids[0] not in self.page_names(tab):
                why = self._mid_why(tab, mids[0])
            else:
                why = f"row '{label}' is not on {'/'.join(parts[:-1])}"
            return ("OLD", why, here)
        # (a page's own row: the path's tab and page must still be there)
        if mids and mids[0] not in self.page_names(tab) and mids[0] not in self.places:
            return ("OLD", self._mid_why(tab, mids[0]), None)
        return None

    def _panel_ok(self, tab, page, mids):
        # "Tab/Page/Panel/Row" or "Tab/Panel/Row": a row inside a panel row of that page
        return mids and (mids[0] == page or mids[0] in self.places)

    def _mid_why(self, tab, mid):
        if tab == "Modes" and mid in self.old_modes:
            return f"'{mid}' is an old Modes page (now {self.old_modes[mid]['tab']}/{self.old_modes[mid]['page']})"
        if mid in self.old_tabs:
            return f"'{mid}' is an old tab or page (now {self.old_tabs[mid]['tab']}/{self.old_tabs[mid]['page']})"
        if mid in self.pages:
            return f"'{mid}' is a page of {', '.join(self.pages[mid])}, not {tab}"
        return f"'{mid}' is no page of {tab}"

    def check_locator(self, kind, sep, raw, rest):
        """an input line's "row:NAME" / "row=NAME" ... target ('_' a space; rest: the line after it)"""
        lab = raw.replace("_", " ").strip()
        if not lab or lab.isdigit() or lab in ("last", "Back", "book:left", "book:right", "(cursor)"):
            return None
        if re.fullmatch(r"[\w .-]+\.[A-Za-z0-9]{2,4}", lab):
            return None  # (a found file's row, by its name: "test.fla")
        if kind == "row" and lab.startswith("sub:"):  # (a sub-tab of the page shown, by its page's name)
            page = lab[4:]
            if page in self.pages:
                return None
            near = difflib.get_close_matches(page, list(self.pages), n=1, cutoff=0.5)
            return ("STALE", f"no page '{page}' (a sub-tab)", "sub:" + near[0].replace(" ", "_") if near else None)
        if kind == "srow":  # (the full settings page: "Tab X", "Page X", "Tabs", "Close", a row or "Row/Choice")
            if lab.startswith("Tab ") and lab[4:] in self.tab or lab.startswith("Page ") and lab[5:] in self.pages:
                return None
            if lab.startswith("Tab ") or lab.startswith("Page "):
                word, name = lab.split(" ", 1)
                pool = list(self.tab) if word == "Tab" else list(self.pages)
                near = difflib.get_close_matches(name, pool, n=1, cutoff=0.5)
                return ("STALE", f"no {word.lower()} '{name}' on the settings page",
                        f"{word}_{near[0].replace(' ', '_')}" if near else None)
            if "/" in lab and self.is_label(lab.rsplit("/", 1)[0]):
                return None
        if self.is_label(lab) or self.is_label(lab.rstrip(":")):
            return None
        why = f"no row '{lab}' in the code"
        if raw[:1] in "\"'":
            why += " (the step reads its target up to the first space: quotes don't join words)"
        # (words after it on the line: the target cut at a space, "row:Games and mods")
        words = rest.split()
        for n in range(min(len(words), 8), 0, -1):
            joined = (lab.strip("\"'") + " " + " ".join(words[:n])).strip("\"'")
            if self.is_label(joined):
                return ("STALE", why + f" (the line names '{joined}': '_' for its spaces)",
                        f"{kind}{sep}{joined.replace(' ', '_')}")
        if raw[:1] in "\"'":
            return ("STALE", why, None)
        return ("STALE", why, self.nearest(lab))

    def check_tab_page(self, tab, page=None, exact=False):
        """$TTYD_SETTINGS_TAB, an [s3] line: (severity, why, suggestion) or None"""
        if tab.isdigit():
            return None if int(tab) < len(self.tabs) else ("STALE", f"tab index {tab} (there are {len(self.tabs)})",
                                                           None)
        if tab not in self.tab:
            o = self.old_tabs.get(page or "") or self.old_tabs.get(tab)
            if o and not exact:
                return ("OLD", f"'{tab}' is a tab of before the regroup", f"{o['tab']}/{o['page']}")
            if tab in self.pages:
                return ("STALE" if exact else "OLD", f"'{tab}' is a page, not a tab",
                        f"{self.pages[tab][0]}/{tab}")
            near = difflib.get_close_matches(tab, list(self.tab), n=1, cutoff=0.5)
            return ("STALE", f"no tab '{tab}'", near[0] if near else (f"{o['tab']}/{o['page']}" if o else None))
        if page and page not in self.page_names(tab):
            near = difflib.get_close_matches(page, self.page_names(tab), n=1, cutoff=0.4)
            if page in self.pages:
                return ("STALE" if exact else "OLD", f"'{page}' is a page of {', '.join(self.pages[page])}",
                        f"{self.pages[page][0]}/{page}")
            return ("STALE", f"no page '{page}' on {tab}", f"{tab}/{near[0]}" if near else tab)
        return None


# --- the rows ---------------------------------------------------------------------------------------------------

# (the game reads a dev step's target with sscanf %s: up to the first space, quotes and all)
_LOCATOR = re.compile(r"(?<![\w-])(row|srow|orow|wrow|prow)([:=])(\S+)")
_TABCOND = re.compile(r"(?<![\w-])(tab|page)=(\S+)")
_META = set(".*+?[](){}|^$")


def _rx_text(rx):
    """a regex's literal text, or None when it has more than escapes in it"""
    out, i = [], 0
    while i < len(rx):
        c = rx[i]
        if c == "\\" and i + 1 < len(rx):
            n = rx[i + 1]
            if n.isalnum():
                return None
            out.append(n)
            i += 2
            continue
        if c in _META:
            return None
        out.append(c)
        i += 1
    return "".join(out)


def _script(s):
    inp = s.get("input")
    if isinstance(inp, list):
        return [str(x) for x in inp]
    if isinstance(inp, str):
        p = inp.replace("{repo}/", "").replace("{repo}", "")
        p = p if os.path.isabs(p) else os.path.join(REPO, p)
        try:
            return open(p, encoding="utf-8").read().splitlines()
        except OSError:
            return []
    return []


def _games(s):
    """(who, env, log_must, script) of each game of a row"""
    out = []
    players = (s.get("online") or {}).get("players") or []
    base_env = s.get("env") or {}
    out.append(("", base_env, s.get("log_must") or [], _script(s)))
    for i, pl in enumerate(players):
        out.append((f"player {pl.get('role', i)}", dict(base_env, **(pl.get("env") or {})), pl.get("log_must") or [],
                    _script(pl) if pl.get("input") else []))
    return out


def findings_for(s, table):
    """[{"ref", "bad", "severity", "why", "suggest"}] for one scenario (a loaded row)"""
    out = []
    seen = set()

    def add(ref, bad, res, who):
        if res is None:
            return
        key = (ref, bad, res[1])
        if key in seen:
            return
        seen.add(key)
        out.append({"ref": ref + (f" ({who})" if who else ""), "bad": bad, "severity": res[0], "why": res[1],
                    "suggest": res[2]})

    for who, env, logs, lines in _games(s):
        asked = []
        for var in ("TTYD_PAUSE_ROW", "TTYD_RESTART_SET"):
            v = env.get(var)
            if not v:
                continue
            v = str(v)
            if var == "TTYD_RESTART_SET":
                m = re.search(r"TTYD_PAUSE_ROW=([^;]*)", v)
                if not m:
                    continue
                v = m.group(1)
            for p in v.split("|"):
                asked.append(p.strip())
                add(var, p.strip(), table.check_pause_path(p), who)
        v = env.get("TTYD_SETTINGS_TAB")
        if v:
            tab, _, page = str(v).partition("/")
            add("TTYD_SETTINGS_TAB", str(v), table.check_tab_page(tab, page or None), who)
        v = env.get("TTYD_SETTINGS_FOCUS")
        if v and str(v) not in table.places and str(v) != "Search":  # (Search: the page's search box)
            res = ("STALE", f"no row '{v}' on the settings page", table.nearest(str(v)))
            if str(v) in table.folded:
                res = ("STALE", f"row '{v}' is folded into another row", res[2])
            add("TTYD_SETTINGS_FOCUS", str(v), res, who)
        for rx in logs:
            rx = str(rx)
            m = re.search(r"\\\[pause\\\] row '(.*)'(?::| shown)", rx)
            m2 = re.search(r"\\\[pause\\\] row path (.+?) -> (.+?)\$?$", rx)
            if m2:
                got = _rx_text(m2.group(2))
                if got:
                    t, _, rest = got.partition("/")
                    pg, _, lab = rest.partition("/")
                    if t not in table.tab:
                        add("log_must", rx, table.check_tab_page(t, None, exact=True), who)
                    elif pg != "-" and lab and lab in table.places and not any(
                            tt == t and pp == pg for tt, pp, _ in table.places[lab]):
                        add("log_must", rx, ("STALE", f"the row '{lab}' resolves to {table.where(lab, t)} today",
                                             table.where(lab, t)), who)
                    elif lab and not table.is_label(lab):
                        add("log_must", rx, ("STALE", f"no row '{lab}'", table.nearest(lab, t)), who)
            elif m:
                p = _rx_text(m.group(1))
                if p and p not in asked:
                    res = table.check_pause_path(p)
                    if asked and res is None and "/" in p:
                        res = ("STALE", "the log expects a path the row never asks for ($TTYD_PAUSE_ROW: "
                                        + " | ".join(asked) + ")", asked[0] if len(asked) == 1 else None)
                    add("log_must", rx, res if res is None or res[0] == "STALE" or not asked else None, who)
            m = re.search(r"\\\[pause\\\] set (.+?)(?::|$)", rx)
            if m:
                lab = _rx_text(m.group(1).rstrip("\\"))
                if lab and not table.is_label(lab):
                    add("log_must", rx, ("STALE", f"'[pause] set {lab}': no row '{lab}'", table.nearest(lab)), who)
            m = re.search(r"\\\[s3\\\] settings (?:tab .*?|page): (.+?) > (.+?)(?:\$|\\n|$)", rx)
            if m:
                t, pg = _rx_text(m.group(1)), _rx_text(m.group(2))
                if t and pg:
                    add("log_must", rx, table.check_tab_page(t, pg, exact=True), who)
        for ln in lines:
            body = ln.split("#")[0]
            # (a click's, finger's or hover's target takes the words after it up to a button or a number, quotes
            # joining: flows_pc.c targetWords; any other step's (row=, an "expect") one word, sscanf %s)
            joined = None
            mc = re.search(r"(?:^|\bthen\s+|^\s*dev\s+)(click|finger|hover)\s+((?:row|srow|orow|wrow|prow):.*)$",
                           body.strip())
            if mc:
                words, quoted, tgt = mc.group(2).split(" "), False, []
                for w in words:
                    if not w:
                        continue
                    if tgt and not quoted and (w.isdigit() or w in ("left", "middle", "right", "x1")):
                        break
                    tgt.append(w)
                    if w.count('"') % 2:
                        quoted = not quoted
                joined = " ".join(tgt).replace('"', "")
            for m in _LOCATOR.finditer(body):
                kind, sep, raw = m.groups()
                if joined is not None and sep == ":" and joined.startswith(f"{kind}:") and \
                        joined.split(" ")[0] == f"{kind}:{raw}".replace('"', ""):
                    raw = joined[len(kind) + 1:].replace(" ", "_")
                    res = table.check_locator(kind, sep, raw, "")
                else:
                    res = table.check_locator(kind, sep, raw, body[m.end():])
                add(f"{kind}{sep}", raw, res, who)
            for m in _TABCOND.finditer(body):
                kind, tid = m.groups()
                tid = tid.strip("\"',;)")
                if tid.isdigit():
                    n = int(tid)
                    if n > START_TAB_MAX:
                        add(f"{kind}=", tid, ("STALE", f"Start menu tab {n} (the last is {START_TAB_MAX})", None), who)
                    else:
                        named = [k for k, x in START_TABS.items() if x == n and k != "wardrobe"]
                        if named:
                            add(f"{kind}=", tid, ("OLD", f"a tab index: {kind}={named[0]} says it by name",
                                                  f"{kind}={named[0]}"), who)
                elif tid not in START_TABS and re.fullmatch(r"[a-z]+", tid):
                    add(f"{kind}=", tid, ("STALE", f"no Start menu tab '{tid}' ({', '.join(START_TABS)})", None), who)
    return out


_TABLE = None


def table():
    global _TABLE
    if _TABLE is None:
        _TABLE = Table()
    return _TABLE


def problems_for(s):
    """testpass.py lint: the row's STALE settings places, one text each"""
    try:
        return [f"settings place {f['ref']} {f['bad']!r}: {f['why']}" +
                (f" (now: {f['suggest']!r})" if f["suggest"] else "")
                for f in findings_for(s, table()) if f["severity"] == "STALE"]
    except Exception as e:  # (a broken check is said, never a silent pass)
        return [f"settings_paths.py failed: {e!r}"]


_DIRSTAT = {}


def _stat(path):
    """[mtime, size] or None; a folder's files listed once (os.scandir: no open per file on Windows)"""
    d = os.path.normcase(os.path.dirname(os.path.abspath(path)))
    if d not in _DIRSTAT:
        got = {}
        try:
            with os.scandir(d) as it:
                for e in it:
                    if e.is_file():
                        st = e.stat()
                        got[os.path.normcase(e.name)] = [st.st_mtime_ns, st.st_size]
        except OSError:
            pass
        _DIRSTAT[d] = got
    hit = _DIRSTAT[d].get(os.path.normcase(os.path.basename(path)))
    if hit is not None:
        return hit
    try:
        x = os.stat(path)
        return [x.st_mtime_ns, x.st_size]
    except OSError:
        return None


def _script_files(s):
    """the input script files a row reads (its players' too)"""
    out = []
    for g in [s] + list((s.get("online") or {}).get("players") or []):
        inp = g.get("input")
        if isinstance(inp, str):
            p = inp.replace("{repo}/", "").replace("{repo}", "")
            out.append(p if os.path.isabs(p) else os.path.join(REPO, p))
    return out


def load(path):
    with open(path, encoding="utf-8") as f:
        s = json.load(f)
    s.setdefault("name", os.path.splitext(os.path.basename(path))[0])
    return s


def changed_rows(ref):
    git = ["git", "-C", REPO]
    spec = ["--", "tests/port/testpass/*.json"]
    names = subprocess.run(git + ["diff", "--name-only", "--diff-filter=AMR", ref] + spec, capture_output=True,
                           text=True, check=True).stdout.split()
    names += subprocess.run(git + ["ls-files", "--others", "--exclude-standard"] + spec, capture_output=True,
                            text=True, check=True).stdout.split()
    return sorted({os.path.join(REPO, p) for p in names if os.path.isfile(os.path.join(REPO, p))})


def _md_cell(x):
    return str(x if x is not None else "-").replace("|", "\\|").replace("\n", " ")


def write_md(path, found, nrows, head):
    stale = [f for f in found if f["severity"] == "STALE"]
    old = [f for f in found if f["severity"] == "OLD"]
    with open(path, "w", encoding="utf-8", newline="\n") as fh:
        fh.write(f"# Stale settings places in test rows ({head})\n\n")
        fh.write(f"Written by tools/port/settings_paths.py --md over {nrows} rows: {len({f['row'] for f in stale})} "
                 f"rows with a STALE place ({len(stale)} references), {len({f['row'] for f in old})} rows with an "
                 f"OLD one ({len(old)}).\n\n")
        fh.write("STALE: the game cannot find it, the row fails on it (testpass.py lint fails it now). OLD: still "
                 "found through the old names or the search of every page, but not where the row is today; worth "
                 "moving when the row is touched, not failed.\n\n")
        for title, rows in (("STALE", stale), ("OLD", old)):
            fh.write(f"## {title} ({len(rows)})\n\n| row | where | bad path | why | suggested current |\n"
                     "|---|---|---|---|---|\n")
            for f in rows:
                fh.write(f"| {_md_cell(f['row'])} | {_md_cell(f['ref'])} | `{_md_cell(f['bad'])}` | "
                         f"{_md_cell(f['why'])} | {('`' + _md_cell(f['suggest']) + '`') if f['suggest'] else '-'} |\n")
            fh.write("\n")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("rows", nargs="*", help="row names or paths (default: every row)")
    ap.add_argument("--only", default="*", help="a glob on the rows' names")
    ap.add_argument("--changed-since", metavar="REF", help="the rows added or changed since git REF")
    ap.add_argument("--check", action="store_true", help="exit 1 on any STALE finding")
    ap.add_argument("--stale-only", action="store_true", help="leave the OLD findings out")
    ap.add_argument("--md", help="the findings as a Markdown table here")
    ap.add_argument("--json", help="the findings as JSON here")
    ap.add_argument("--no-cache", action="store_true", help="every row read again (no findings kept from the last run)")
    ap.add_argument("--table", help="write the settings table (tabs, pages, rows, ids, old names) here as JSON")
    a = ap.parse_args()
    t = table()
    if a.table:
        with open(a.table, "w", encoding="utf-8", newline="\n") as fh:
            json.dump(t.to_json(), fh, indent=1, ensure_ascii=False)
        print(f"settings_paths: table of {len(t.tabs)} tabs, {sum(len(x['pages']) for x in t.tabs)} pages, "
              f"{len(t.to_json()['paths'])} rows -> {a.table}")
        if not (a.rows or a.changed_since or a.md or a.json or a.check):
            return 0
    if a.changed_since:
        paths = changed_rows(a.changed_since)
    elif a.rows:
        paths = [r if os.path.isfile(r) else os.path.join(ROWS, r + ".json") for r in a.rows]
    else:
        paths = sorted(glob.glob(os.path.join(ROWS, "*.json")))
    paths = [p for p in paths if fnmatch.fnmatch(os.path.splitext(os.path.basename(p))[0], a.only)]
    found = []
    # (a row unchanged since the last run, against the same table, keeps its findings: opening 9,600 files is
    # most of a full run on Windows; the cache lives in the temp folder, one per checkout)
    cache_path = os.path.join(tempfile.gettempdir(), "papercut_settings_paths_%s.json" %
                              hashlib.sha1(REPO.encode()).hexdigest()[:10])
    fp = t.fingerprint()
    cache = {}
    if not a.no_cache:
        try:
            with open(cache_path, encoding="utf-8") as fh:
                c = json.load(fh)
            cache = c["rows"] if c.get("fp") == fp else {}
        except (OSError, ValueError, KeyError):
            cache = {}
    stats = {}
    if not a.rows and not a.changed_since:
        with os.scandir(ROWS) as it:
            for e in it:
                if e.name.endswith(".json"):
                    st = e.stat()
                    stats[e.path] = [st.st_mtime_ns, st.st_size]
    fresh = {}
    for p in paths:
        try:
            st = stats.get(p)
            if st is None:
                x = os.stat(p)
                st = [x.st_mtime_ns, x.st_size]
        except OSError:
            continue
        key = os.path.basename(p)
        hit = cache.get(key)
        if hit and hit["st"] == st and all(_stat(d) == v for d, v in hit["deps"].items()):
            fresh[key] = hit
            found += [dict(f, row=hit["name"]) for f in hit["found"]]
            continue
        try:
            s = load(p)
        except (OSError, ValueError) as e:
            print(f"{os.path.basename(p)}: does not parse: {e}", file=sys.stderr)
            continue
        got = findings_for(s, t)
        deps = {d: _stat(d) for d in _script_files(s)}
        fresh[key] = {"st": st, "deps": deps, "name": s["name"], "found": got}
        found += [dict(f, row=s["name"]) for f in got]
    if not a.no_cache and any(cache.get(k) is not v for k, v in fresh.items()):
        try:
            cache.update(fresh)
            with open(cache_path + ".tmp", "w", encoding="utf-8") as fh:
                json.dump({"fp": fp, "rows": cache}, fh)
            os.replace(cache_path + ".tmp", cache_path)
        except OSError:
            pass
    if a.stale_only:
        found = [f for f in found if f["severity"] == "STALE"]
    for f in found:
        sug = f"  (now: {f['suggest']!r})" if f["suggest"] else ""
        print(f"{f['row']}: {f['severity']}: {f['ref']} {f['bad']!r}: {f['why']}{sug}")
    stale = [f for f in found if f["severity"] == "STALE"]
    print(f"settings_paths: {len(paths)} rows; STALE {len(stale)} in {len({f['row'] for f in stale})} rows; OLD "
          f"{len(found) - len(stale)} in {len({f['row'] for f in found if f['severity'] == 'OLD'})} rows",
          file=sys.stderr)
    if a.md:
        try:
            head = subprocess.run(["git", "-C", REPO, "log", "-1", "--format=%h %cd", "--date=format:%Y-%m-%d %H:%M"],
                                  capture_output=True, text=True).stdout.strip()
        except OSError:
            head = "?"
        write_md(a.md, found, len(paths), head)
    if a.json:
        with open(a.json, "w", encoding="utf-8") as fh:
            json.dump(found, fh, indent=1)
    return 1 if (a.check and stale) else 0


if __name__ == "__main__":
    sys.exit(main())
