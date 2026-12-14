#!/usr/bin/env python3
"""Checks every achievement (port/src/common/achievements_pc.c's kList) without running the game:
  - its name and note have a translation in every language (port/assets/lang/<code>.txt and <code>/*.txt; ja_game is
    the JP font's form of some, not a language of its own), and so do the page's groups;
  - a mode's counter (K_COUNTER, K_BITS, K_BIT) is written somewhere: a portAchievementCounterAdd/Max/Bit("key", ...)
    call outside the list, or the record's own "c key" line (Souvenir's);
  - it can be earned: a goal within what the game has (100 Star Pieces, 42 Shine Sprites, 30 troubles, 7 partners,
    level 99, a set's 31 bits; the card players, the raid's bosses, the Bros. Attacks, the Paper Tower's and the Pit of
    1000's floors counted from their own tables), a feature it names (its lab) listed in settings_layout.cpp's kLabs,
    and Play as's set only Luigi, Peach and Bowser;
  - ids and names are unique.
usage: check_achievements.py [REPORT]   (a testpass row's user_gen: REPORT in the run's user folder)
Exit 1 with each problem listed; the report holds the table either way."""
import os
import re
import subprocess
import sys

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
LIST = os.path.join(REPO, "port", "src", "common", "achievements_pc.c")
LANG = os.path.join(REPO, "port", "assets", "lang")
ROW = re.compile(r'\{(\d+),\s*(\d+),\s*(T_\w+),\s*"(\w+)",\s*"((?:[^"\\]|\\.)*)",\s*"((?:[^"\\]|\\.)*)",\s*(K_\w+),\s*([^,]+),\s*(NULL|"\w+"),'
                 r'\s*([^,]+),\s*(C_\w+),\s*([^,]+),\s*(\w+)\s*(?:,\s*"(\w+)")?\s*\}', re.S)


def read(p):
    return open(p, encoding="utf-8-sig").read()


def rows():
    src = read(LIST)
    body = src[src.index("static const Achievement kList[]"):src.index("#define COUNT")]
    body = re.sub(r"/\*.*?\*/", "", body, flags=re.S)
    # adjacent string literals ("a" "b") joined, as the compiler does
    body = re.sub(r'"\s*\n\s*"', "", body)
    out = []
    for m in ROW.finditer(body):
        out.append(dict(num=int(m[1]), points=int(m[2]), type=m[3], id=m[4], name=m[5].replace('\\"', '"'),
                        note=m[6].replace('\\"', '"'), kind=m[7], a=m[8].strip(),
                        key=None if m[9] == "NULL" else m[9].strip('"'), b=m[10].strip(), cat=m[11],
                        flags=m[12].strip(), item=m[13], lab=m[14]))
    return src, body, out


def lang_table(code):
    keys = set()
    files = [os.path.join(LANG, code + ".txt")]
    d = os.path.join(LANG, code)
    files += [os.path.join(d, f) for f in sorted(os.listdir(d)) if f.endswith(".txt")]
    for f in files:
        if not os.path.isfile(f):
            continue
        lines = read(f).replace("\r\n", "\n").split("\n")
        i = 0
        while i < len(lines):
            if lines[i].startswith("#") or lines[i] == "":
                i += 1
                continue
            if i + 1 < len(lines) and lines[i + 1] != "":
                keys.add(lines[i].replace("\\n", "\n"))
            i += 3
    return keys


def sources():
    """the port's and the game's C/C++ files (git's list: no walk of build dirs)"""
    try:
        names = subprocess.run(["git", "ls-files", "port", "src"], cwd=REPO, capture_output=True, text=True,
                               check=True).stdout.split("\n")
    except (OSError, subprocess.CalledProcessError):
        names = []
    return [n for n in names if n.endswith((".c", ".cpp", ".h", ".inc"))]


def count_rows(path, start, end):
    """rows of a C table ({"...) between two marks"""
    s = read(os.path.join(REPO, path))
    s = s[s.index(start):]
    s = s[:s.index(end)]
    return len(re.findall(r'^\s*\{\s*"', s, re.M))


def define(path, name):
    m = re.search(r"#define\s+%s\s+(\d+)" % name, read(os.path.join(REPO, path)))
    return int(m[1]) if m else None


def main():
    report = sys.argv[1] if len(sys.argv) > 1 else None
    problems = []
    src, body, ach = rows()
    expected = len(re.findall(r'^\s*\{\d+,', body, re.M))
    if len(ach) != expected or not ach:
        problems.append(f"the list: {len(ach)} rows read of {expected} (a row this check can't read)")
    ids, names = {}, {}
    for a in ach:
        if a["id"] in ids:
            problems.append(f"{a['id']}: id used twice")
        if a["name"] in names:
            problems.append(f"{a['id']}: name {a['name']!r} also {names[a['name']]}'s")
        ids[a["id"]] = a
        names[a["name"]] = a["id"]

    # Recomp Achievements' model: a number each (never reused), points 5/10/25/50, a type; Beaten needs a win
    nums = {}
    for a in ach:
        if a["num"] in nums:
            problems.append(f"{a['id']}: number {a['num']} also {nums[a['num']]}'s")
        nums[a["num"]] = a["id"]
        if a["points"] not in (5, 10, 25, 50):
            problems.append(f"{a['id']}: {a['points']} points (5, 10, 25 or 50)")
        if a["type"] not in ("T_NONE", "T_PROG", "T_WIN", "T_MISS", "T_BONUS"):
            problems.append(f"{a['id']}: type {a['type']}")
    if not any(a["type"] == "T_WIN" for a in ach) or not any(a["type"] == "T_PROG" for a in ach):
        problems.append("no progression row or no win: nothing makes a file Beaten")

    # text in every language
    codes = sorted(c for c in os.listdir(LANG) if os.path.isdir(os.path.join(LANG, c)) and c != "ja_game")
    cats = re.search(r"kCategories\[C_COUNT\]\s*=\s*\{(.*?)\};", src, re.S)
    groups = re.findall(r'"([^"]+)"', cats[1]) if cats else []
    missing = {}
    for code in codes:
        keys = lang_table(code)
        for a in ach:
            for t in (a["name"], a["note"]):
                if t not in keys:
                    missing.setdefault(a["id"], []).append(f"{code}: {t!r}")
        for g in groups:
            if g not in keys:
                problems.append(f"group {g!r}: no {code} text")
    for i, m in missing.items():
        problems.append(f"{i}: untranslated " + "; ".join(m))

    # each counter written
    texts = {}
    for n in sources():
        p = os.path.join(REPO, n)
        if os.path.isfile(p):
            s = read(p)
            if n.replace("\\", "/").endswith("common/achievements_pc.c"):
                s = s.replace(body, "")  # (the list itself names every key)
            texts[n] = s
    writers = {}
    for n, s in texts.items():
        for m in re.finditer(r'portAchievementCounter(?:Add|Max|Bit)\(\s*"(\w+)"', s):
            writers.setdefault(m[1], set()).add(n)
        # (a key named by the file's own #define: field_study_aurora.c's THESIS_KEY)
        defs = dict(re.findall(r'#define\s+(\w+)\s+"(\w+)"', s))
        for m in re.finditer(r'portAchievementCounter(?:Add|Max|Bit)\(\s*([A-Z_][A-Z0-9_]*)\s*,', s):
            if m[1] in defs:
                writers.setdefault(defs[m[1]], set()).add(n)
        for m in re.finditer(r'"c (\w+) ', s):
            writers.setdefault(m[1], set()).add(n)
    # (the badges worn: wornNow's kKeys, read by K_WORN; not in the list)
    for a in ach:
        if a["kind"] in ("K_COUNTER", "K_BITS", "K_BIT") and a["key"] not in writers:
            problems.append(f"{a['id']}: nothing writes its counter {a['key']!r}")

    # can be earned
    def num(v):
        try:
            return int(v, 0)
        except ValueError:
            return None
    supplies = {
        "card_players": count_rows("port/src/aurora/cards_journey_aurora.c", "static const Player kPlayers[]", "};"),
        "raid_kinds": count_rows("port/src/aurora/raid_aurora.c", "static const RaidBoss kBosses[]", "};"),
        "bros_attacks": 7,
        "tower_floor": define("port/include/port/postgame.h", "PORT_TOWER_FLOORS"),
        "pit1000_floor": define("port/include/port/pit1000.h", "PIT1000_FLOORS"),
        "specials": 8,
        "emotes": 6,
        "playas": 3,
    }
    caps = {"K_STAR_PIECES": 100, "K_SHINES": 42, "K_TROUBLES": 30, "K_PARTNERS": 7, "K_LEVEL": 99,
            "K_BITS": 31, "K_FULL_BAG": 20, "K_STAR_POWER": 800}
    labs_src = read(os.path.join(REPO, "port", "settings", "settings_layout.cpp"))
    lab_ids = set(re.findall(r'\b(?:LAB|FEATURE|TAG|EXPERIMENTAL)\(\s*"(\w+)"', labs_src))
    for a in ach:
        goal = num(a["a"])
        if a["kind"] in caps and goal is not None and goal > caps[a["kind"]]:
            problems.append(f"{a['id']}: asks for {goal}, the game has {caps[a['kind']]}")
        sup = supplies.get(a["key"]) if a["key"] else None
        if sup is not None and goal is not None and a["kind"] in ("K_COUNTER", "K_BITS") and goal > sup:
            problems.append(f"{a['id']}: asks for {goal} of {a['key']}, there are {sup}")
        if a["kind"] == "K_BIT":
            bit = num(a["b"])
            if a["key"] == "playas" and bit is not None and bit > 2:
                problems.append(f"{a['id']}: a Play as pick past Bowser")
        if a["key"] == "playas" and "PORT_PLAY_AS_" in a["b"] and not re.search(r"PEACH|BOWSER|LUIGI", a["b"]):
            problems.append(f"{a['id']}: a Play as pick past Bowser ({a['b']})")
        if a["lab"]:
            if a["lab"] not in lab_ids:
                problems.append(f"{a['id']}: its feature {a['lab']!r} isn't in settings_layout.cpp's kLabs")

    lines = [f"achievements: {len(ach)}, languages: {len(codes)} ({' '.join(codes)})", ""]
    lines.append("id\tkind\tgoal\tcounter\tgroup\tfeature\twriters")
    for a in ach:
        w = ",".join(sorted(os.path.basename(x) for x in writers.get(a["key"], []))) if a["key"] else "-"
        lines.append("\t".join([a["id"], a["kind"], a["a"], a["key"] or "-", a["cat"], a["lab"] or "-", w]))
    lines.append("")
    lines += [f"PROBLEM {p}" for p in problems] or ["no problems"]
    text = "\n".join(lines) + "\n"
    if report:
        os.makedirs(os.path.dirname(os.path.abspath(report)), exist_ok=True)
        open(report, "w", encoding="utf-8").write(text)
    print(f"check_achievements: {len(ach)} achievements, {len(codes)} languages, {len(problems)} problems")
    for p in problems:
        print("  " + p)
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
