#!/usr/bin/env python3
"""Recomp Achievements' list for RecompLauncher, from the game's own table.

  gen_recomp_achievements.py            write packaging/recomp_achievements.json
  gen_recomp_achievements.py --check    exit 1 if that file differs from the table (or the table is unsound)

Every row of port/src/common/achievements_pc.c's kList (the Journal's achievements, all of them: Paper Mario 64's,
Super Paper Mario's, the Experimental modes' and the secrets included) becomes one entry of an events list in the
format of github.com/elripalda/RecompAchievements docs/SPEC.md: its id, title, description, points, type (or bonus)
and its event, the name key recomp_ach_pc.c sends when it is earned. kBoards become the list's leaderboards. Each
entry's icon is one of the list's built-in icons, chosen from the in-game icon's item (a star for a Crystal Star, a
clock for the Stopwatch...) or else the row's page group, in the group's colour; the game's own pictures come from
the player's disc and are not uploaded.

RecompLauncher hosts the list: it is uploaded in its developer hub (PC recomps, Achievements), not shipped in
recomplauncher.json, whose schema has no place for it. --check runs in the tests (tools/port/testpass.py) so the
list and the table can't drift: the same count, the same ids, events, titles and points."""
import argparse
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import check_achievements  # noqa: E402  (its reader of kList)

REPO = check_achievements.REPO
OUT = os.path.join(REPO, "packaging", "recomp_achievements.json")
GAME = "paper-cut"          # the catalog id hello sends (recomp_ach_pc.c's RECOMP_GAME)
VERSIONS = ">=0.7.0"        # the first release that sends these events through the library

TYPES = {"T_NONE": None, "T_PROG": "progression", "T_WIN": "win", "T_MISS": "missable", "T_BONUS": None}

# the page's groups: the icon and colour a row gets when its item says nothing more
GROUPS = {
    "C_STORY": ("flag", "gold"), "C_EXPLORE": ("map", "green"), "C_COLLECT": ("gem", "cyan"),
    "C_BATTLE": ("swords", "red"), "C_PLAYAS": ("controller", "purple"), "C_MODES": ("puzzle", "orange"),
    "C_MULTI": ("together", "pink"), "C_PM64": ("star", "blue"), "C_SECRET": ("secret", "gray"),
}

# the in-game icon's item (ITEM_*), by a part of its name, to the nearest built-in icon (first match wins)
ITEMS = [
    ("SKULL", "skull"), ("CHAMPS_BELT", "crown"), ("STOPWATCH", "timer"), ("TIMING", "timer"), ("SLOW", "slow"),
    ("CRYSTAL_STAR", "gem"), ("DIAMOND_STAR", "gem"), ("EMERALD_STAR", "gem"), ("RUBY_STAR", "gem"),
    ("SAPPHIRE_STAR", "gem"), ("GARNET_STAR", "gem"), ("GOLD_STAR", "star"), ("SHOOTING_STAR", "star"),
    ("STAR_PIECE", "star"), ("SHINE_SPRITE", "sparkles"), ("STAR_KEY", "key"), ("GROTTO_KEY", "key"),
    ("MAP", "map"), ("COIN", "coins"), ("GOLD_BAR", "coins"), ("LOTTERY", "dice"), ("CARD", "dice"),
    ("HEART", "heart"), ("UP_ARROW", "mountain"), ("PEEKABOO", "target"), ("BOOS_SHEET", "ghost"),
    ("EMBLEM", "together"), ("SUPER_LUIGI", "book"), ("DIARY", "book"), ("COOKBOOK", "book"), ("MAIL", "book"),
    ("POSTAGE", "book"), ("ROUTING", "book"), ("POSTER", "book"), ("DUBIOUS_PAPER", "book"), ("TICKET", "flag"),
    ("FIRE", "flame"), ("THUNDER", "bolt"), ("POWER", "bolt"), ("ICE_STORM", "moon"), ("SNOW", "moon"),
    ("SHIELD", "shield"), ("SHELL", "shield"), ("DEFEND", "shield"), ("DODGE", "shield"), ("LAST_STAND", "shield"),
    ("BOMB", "bomb"), ("HAMMER", "build"), ("WHACKA", "build"), ("BOOTS", "steps"), ("JUMP", "steps"),
    ("MYSTERY", "secret"), ("PAPER_CURSE", "magic"), ("RUIN_POWDER", "magic"), ("ULTRA_STONE", "magic"),
    ("DIZZY", "sparkles"), ("APPEAL", "music"), ("AUDIENCE", "music"), ("PRESENT", "gift"), ("PACKAGE", "gift"),
    ("BOX", "gift"), ("SACK", "gift"), ("CAKE", "gift"), ("TART", "gift"), ("MEAT", "gift"), ("ZESS", "gift"),
    ("PEACH", "gift"), ("POP", "gift"), ("COCONUT", "leaf"), ("FLOWER", "leaf"), ("HORSETAIL", "leaf"),
    ("SHROOM", "leaf"), ("PUNI", "bug"), ("DATA_DISK", "controller"), ("REPEL", "fast"), ("DRAIN", "heart"),
    ("FIRST_ATTACK", "fast"), ("FP_PLUS", "magic"), ("POINT_SWAP", "dice"), ("DOUBLE_DIP", "gift"),
]
ICONS = {"trophy", "star", "crown", "medal", "award", "flag", "done", "skull", "ghost", "swords", "sword", "shield",
         "heart", "target", "crosshair", "bomb", "flame", "bolt", "timer", "hourglass", "fast", "slow", "gem",
         "coins", "key", "unlock", "secret", "map", "compass", "mountain", "steps", "castle", "anchor", "rocket",
         "car", "controller", "puzzle", "book", "music", "fish", "leaf", "bug", "sparkles", "magic", "gift", "dice",
         "together", "build", "sun", "moon", "endless"}
COLOURS = {"gold", "orange", "red", "pink", "purple", "blue", "cyan", "green", "gray"}

BOARD = re.compile(r'\{(\d+),\s*"((?:[^"\\]|\\.)*)",\s*"((?:[^"\\]|\\.)*)",\s*"(\w+)",\s*([01]),\s*(NULL|"\w+")\}')


def icon(row):
    base, colour = GROUPS[row["cat"]]
    if TYPES[row["type"]] == "win":
        return "trophy:gold"
    item = row["item"]
    for part, name in ITEMS:
        if part in item:
            base = name
            break
    return f"{base}:{colour}"


def boards(src):
    body = src[src.index("static const Board kBoards[]"):src.index("#define BOARDS")]
    body = re.sub(r"/\*.*?\*/", "", body, flags=re.S)
    out = []
    for m in BOARD.finditer(body):
        b = {"id": int(m[1]), "title": m[2].replace('\\"', '"'), "description": m[3].replace('\\"', '"'),
             "format": m[4]}
        if m[5] == "1":
            b["lower_is_better"] = True
        out.append(b)
    return out, len(re.findall(r'^\s*\{\d+,', body, re.M))


def build():
    """the list, and what's wrong with the table for it"""
    problems = []
    src, body, rows = check_achievements.rows()
    expected = len(re.findall(r'^\s*\{\d+,', body, re.M))
    if len(rows) != expected or not rows:
        problems.append(f"kList: {len(rows)} rows read of {expected}")
    achievements = []
    for r in rows:
        a = {"id": r["num"], "title": r["name"], "description": r["note"], "points": int(r["points"])}
        if TYPES.get(r["type"]):
            a["type"] = TYPES[r["type"]]
        if r["type"] == "T_BONUS":
            a["bonus"] = True
        a["event"] = r["id"]
        a["icon"] = icon(r)
        achievements.append(a)
    lboards, expected_boards = boards(src)
    if len(lboards) != expected_boards:
        problems.append(f"kBoards: {len(lboards)} rows read of {expected_boards}")
    seen_ids, seen_events = set(), set()
    for a in achievements:
        if a["id"] in seen_ids:
            problems.append(f"{a['event']}: id {a['id']} used twice")
        if a["event"] in seen_events:
            problems.append(f"{a['event']}: event used twice")
        if a["points"] not in (5, 10, 25, 50):
            problems.append(f"{a['event']}: {a['points']} points (5, 10, 25 or 50)")
        if not re.fullmatch(r"[a-z0-9_]+", a["event"]):
            problems.append(f"{a['event']}: an event name of a-z, 0-9 and _ only")
        b, c = a["icon"].split(":")
        if b not in ICONS or c not in COLOURS:
            problems.append(f"{a['event']}: icon {a['icon']} isn't a built-in one")
        seen_ids.add(a["id"])
        seen_events.add(a["event"])
    if sum(1 for a in achievements if a.get("type") == "win") < 1:
        problems.append("no win row: the list could never be Beaten")
    lst = {"format": 1, "game": GAME, "source": "events", "versions": VERSIONS, "achievements": achievements,
           "leaderboards": lboards}
    return lst, problems


def text(lst):
    """one entry a line, as the format's examples"""
    head = {k: v for k, v in lst.items() if k not in ("achievements", "leaderboards")}
    out = "{\n" + "".join(f"  {json.dumps(k)}: {json.dumps(v, ensure_ascii=False)},\n" for k, v in head.items())
    for key in ("achievements", "leaderboards"):
        rows = [json.dumps(x, ensure_ascii=False) for x in lst[key]]
        out += f'  "{key}": [\n' + ",\n".join("    " + r for r in rows) + "\n  ]"
        out += ",\n" if key == "achievements" else "\n"
    return out + "}\n"


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--check", action="store_true", help="fail if the committed list differs from the table")
    args = ap.parse_args()
    lst, problems = build()
    want = text(lst)
    n, nb = len(lst["achievements"]), len(lst["leaderboards"])
    if args.check:
        have = open(OUT, encoding="utf-8").read() if os.path.isfile(OUT) else ""
        if have.replace("\r\n", "\n") != want:
            try:
                listed = len(json.loads(have)["achievements"])
            except (ValueError, KeyError):
                listed = "no"
            problems.append(f"{os.path.relpath(OUT, REPO)} is out of date ({listed} achievements listed, {n} in the "
                            "game): run tools/port/gen_recomp_achievements.py and upload it in the developer hub")
    else:
        with open(OUT, "w", encoding="utf-8", newline="\n") as f:
            f.write(want)
    print(f"gen_recomp_achievements: {n} achievements, {nb} leaderboards, {len(problems)} problems")
    for p in problems:
        print("  " + p)
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
