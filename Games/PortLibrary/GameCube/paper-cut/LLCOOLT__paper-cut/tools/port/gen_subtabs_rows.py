"""One row a Settings tab (the Start menu's Settings tab, 13 tabs of pages: the settings regroup), in the GameCube
menu look and the remake's, each opening the tab on its first row and turning through every page by ZR with a
still of each (the review stills).

The tabs and their pages come from the map (tools/port/specs/settings3_map.json, read by gen_settings_paths.py:
its ORDER has the order the plan shows them in, checked here against the map), no longer from the old sub-tab
table. The row a tab opens on is the first row of its first page the map lists that is a row of its own (not one
inside another row's panel). The map lists rows in the old order, so once the game is built, give a log of
subtabs_b_dump_max (its "[subtabs-dump]" lines: each page's rows as the game has them) and the first rows, and the
pages' order, are the game's own.

  python tools/port/gen_subtabs_rows.py                       what it would write, and the old rows it would leave
  python tools/port/gen_subtabs_rows.py --write               write the rows
  python tools/port/gen_subtabs_rows.py --write <log.txt>     the same, first rows and page order from that run
  python tools/port/gen_subtabs_rows.py --write --prune       and delete the rows of tabs that are gone
"""
import argparse
import glob
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gen_settings_paths as paths  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OUT = os.path.join(ROOT, "tests", "port", "testpass")


def pages_from_map(m):
    """[(tab, its pages in order, the page and the row it opens on)] from the map, in ORDER's order"""
    problems = m.order_problems()
    if problems:
        raise SystemExit("gen_settings_paths.py's ORDER and the map disagree:\n  " + "\n  ".join(problems))
    out = []
    # (the row a page opens on: the layout table's own first shown row of it, else the map's first)
    import gen_settings_layout3 as layout3
    _, lrows = layout3.parse(layout3.LAYOUT)
    for tab, subs in paths.ORDER:
        first = next((layout3.unescape(r["label"]) for r in lrows if r["tab"] == tab and r["group"] == subs[0]
                      and not r["fold"] and not r.get("home")
                      and any(x["label"] == layout3.unescape(r["label"]) and not x["inside"] for x in m.rows)), None)
        if first is None:
            first = next((r["label"] for r in m.rows if not r["inside"] and m.dest(r) == ("settings", tab, subs[0])), None)
        if first is None:
            raise SystemExit(f"{tab}: its first page, {subs[0]}, has no row of its own in the map; give a run's log")
        out.append((tab, subs, subs[0], first))
    return out


def pages_from_log(log, m):
    """the same from a run's "[subtabs-dump]" lines (page<TAB>group<TAB>kind<TAB>slots<TAB>label): the game's
    own order; only the map's 13 Settings tabs"""
    order, subs, first = [], {}, {}
    for line in open(log, encoding="utf-8", errors="replace"):
        mm = re.match(r"^\[subtabs-dump\] ([^\t]+)\t[^\t]*\t(-?\d+)\t\d+\t(.*)$", line.rstrip("\n"))
        if not mm:
            continue
        page, kind, label = mm.group(1), int(mm.group(2)), mm.group(3)
        tab, _, sub = page.partition("/")
        if tab not in subs:
            order.append(tab)
            subs[tab] = []
        if sub and sub not in subs[tab]:
            subs[tab].append(sub)
        # (the row a path opens the tab on: its first one with a name, not a list's line)
        if tab not in first and label and kind in (0, 1, 2, 3, 8, 11, 12, 20) and "/" not in label:
            first[tab] = label
    want = dict(paths.ORDER)
    for tab in want:
        if tab not in subs:
            raise SystemExit(f"the log has no page of {tab}: not a run of the regrouped settings?")
        if sorted(subs[tab]) != sorted(want[tab]):
            print(f"note: {tab}'s pages in the log ({', '.join(subs[tab])}) are not the map's ({', '.join(want[tab])})",
                  file=sys.stderr)
    return [(t, subs[t], subs[t][0] if subs[t] else None, first[t]) for t in order if t in want and first.get(t)]


def row(tab, subs, page, first, look, write):
    slug = re.sub(r"[^a-z0-9]+", "_", tab.lower()).strip("_")
    name = f"subtabs_tab_{slug}_{look}"
    # ("Tab/Page/Row", the form gen_settings_paths.py gives every path)
    path = f"{tab}/{page}/{first}" if page else f"{tab}/{first}"
    shots, inputs, musts = ["s1"], ["wait_seq 2 3000", "press_until_control b 3000", "until still 900",
                                     "press_until_menu start 600", "wait 50", "press_until_tab right settings 600",
                                     "wait 20", "press a", "wait 60", "shot s1"], []
    for i, sub in enumerate(subs[1:], 2):
        inputs += ["press r", "wait 40", f"shot s{i}"]
        shots.append(f"s{i}")
        musts.append("^\\[pause\\] sub-tab " + re.escape(sub) + " \\(by pad\\)")
    inputs.append("end")
    d = {
        "desc": f"Settings in 13 tabs (the regroup): the Start menu's Settings tab, {tab} as "
                + (f"{len(subs)} pages, ZR through each with a still" if len(subs) > 1 else "one page")
                + (" in the remake's menu look (remake_look 1, the remake's 2D sets made first)" if look == "rm"
                   else " in the GameCube menu look") + ", 16:9 (1280x720): the review stills",
        "groups": ["subtabs_b", "subtabs_b_tabs", f"subtabs_b_{look}"] + (["release"] if look == "gc" else []),
        "versions": ["us"],
        "new": True,
        "env": {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_PARTY": "1", "TTYD_EXIT_FRAMES": 2000 + 200 * len(subs),
                "TTYD_PAUSE_ROW": path, "TTYD_SHOT_FINAL": "1", "TTYD_LABS": "all"},
        "settings": {"window_w": 1280, "window_h": 720, "widescreen": 1, "background_input": 1},
        "input": inputs,
        "expect_shots": shots,
        "log_must": [f"^\\[pause\\] row '{re.escape(path)}': the cursor on it$"] + musts + ["^\\[input\\] end$"],
        "timeout": 300 if look == "gc" else 480,
    }
    if look == "rm":
        d["env"]["TTYD_REMAKE_ROOT"] = "{remakedir}"
        d["settings"]["remake_look"] = 1
        d["user_from"] = "remake2d_prepare"
    if write:
        with open(os.path.join(OUT, name + ".json"), "w", encoding="utf-8", newline="\n") as f:
            json.dump(d, f, indent=1, ensure_ascii=False)
            f.write("\n")
    return name, path, len(subs)


if __name__ == "__main__":
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("log", nargs="?", help="a run of subtabs_b_dump_max: its log.txt (the game's own first rows)")
    ap.add_argument("--map", default=paths.MAP)
    ap.add_argument("--write", action="store_true", help="write the rows (without it: say what would be written)")
    ap.add_argument("--prune", action="store_true", help="with --write: delete the rows of tabs that are gone")
    a = ap.parse_args()
    m = paths.Map(a.map)
    tabs = pages_from_log(a.log, m) if a.log else pages_from_map(m)
    made = [row(tab, subs, page, first, look, a.write) for tab, subs, page, first in tabs for look in ("gc", "rm")]
    for name, path, n in made:
        print(f"{name}  {path}  ({n} page{'s' if n != 1 else ''})")
    names = {name for name, _, _ in made}
    # (the rows this script wrote for the old tabs and pages, by their names; a hand-made row is not one)
    old = {"subtabs_tab_" + re.sub(r"[^a-z0-9]+", "_", n.lower()).strip("_") + "_" + look
           for n in m.old_names for look in ("gc", "rm")}
    stale = sorted(os.path.basename(p)[:-5] for p in glob.glob(os.path.join(OUT, "subtabs_tab_*.json"))
                   if os.path.basename(p)[:-5] not in names and os.path.basename(p)[:-5] in old)
    if stale:
        print(f"rows of tabs that are gone ({len(stale)}; --write --prune deletes them): " + " ".join(stale))
        if a.write and a.prune:
            for s in stale:
                os.remove(os.path.join(OUT, s + ".json"))
    if not a.write:
        print(f"nothing written ({len(made)} rows would be; --write writes them)")
