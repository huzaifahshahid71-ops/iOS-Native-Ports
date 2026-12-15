"""Writes the bossfx_state rows (tests/port/testpass/bossfx_state_*.json) from the boss move sweeps.

Each sweep row (pm64_bossfx_sweep_*, spmb_sweep_*, ssb_sweep_*) plays every move of its bosses in turn; its
bossfx_state twin plays the same with the moves' state checks on ($TTYD_BOSSFX_CHECK=1,
port/include/port/bossfx_check.h) against tests/port/bossfx_expect.txt, and must log one passing line per move of the
table ("[bossfx] <boss> move N: anim ok / fx ... ok / visible ok") and no FAIL. A _rm twin runs it again with the
remake character look on (a wrong or swapped effect under it fails the same table).

    python tools/port/gen_bossfx_state.py
"""
import glob
import json
import os
import re

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
ROWS = os.path.join(REPO, "tests", "port", "testpass")
TABLE = os.path.join(REPO, "tests", "port", "bossfx_expect.txt")


def table():
    out = {}
    if not os.path.exists(TABLE):
        return out
    for line in open(TABLE, encoding="utf-8"):
        line = line.rstrip("\n")
        if not line or line.startswith("#"):
            continue
        game, boss, move, flags, _types = line.split("|", 4)
        out.setdefault(game, {}).setdefault(boss, []).append((int(move), flags))
    return out


def bosses_of(row, game, tab):
    """the table's bosses this sweep row plays"""
    env = row.get("env", {})
    if game == "pm64":
        names = [n.split(":")[0] for n in str(env.get("TTYD_PM64_FORCE", "")).split(";") if n]
        return [b for b in tab.get("pm64", {}) if b in names or b.split(" f")[0] in names]
    want = re.search(r"\\\[s[sp]m?b\\\] (.+?): the fight is set", " ".join(row.get("log_must", [])))
    if want:
        name = want.group(1).replace("\\", "")
        return [b for b in tab.get(game, {}) if b == name]
    return []


def main():
    tab = table()
    made = 0
    for path in sorted(glob.glob(os.path.join(ROWS, "*.json"))):
        base = os.path.basename(path)[:-5]
        if base.startswith("pm64_bossfx_sweep_"):
            game, who = "pm64", base[len("pm64_bossfx_sweep_"):]
        elif base.startswith("spmb_sweep_"):
            game, who = "spm", base[len("spmb_sweep_"):]
        elif base.startswith("ssb_sweep_"):
            game, who = "ss", base[len("ssb_sweep_"):]
        else:
            continue
        row = json.load(open(path, encoding="utf-8"))
        musts = []
        clones = str(row.get("env", {}).get("TTYD_PM64_CLONES_STAY", "")) == "1"
        for b in bosses_of(row, game, tab):
            for m, flags in sorted(tab[game][b]):
                if "C" in flags and not clones:
                    continue  # (a move that needs its clones: only a sweep that keeps them)
                musts.append("^\\[bossfx\\] %s move %d: anim ok / fx .* ok / visible ok" % (re.escape(b), m))
        for rm in (0, 1):
            r = json.loads(json.dumps(row))
            name = "bossfx_state_%s_%s%s" % (game, who, "_rm" if rm else "")
            r["desc"] = ("The state checks of %s's moves (%s, %s): %s's sweep with $TTYD_BOSSFX_CHECK=1 "
                         "(port/include/port/bossfx_check.h): each move's animation leaves its pose and plays, its "
                         "effects are the table's (tests/port/bossfx_expect.txt), alive long enough and, where marked, "
                         "fly from the boss to its target on the screen, and the boss is drawn at a size; one passing "
                         "[bossfx] line per move, no FAIL%s. Written by tools/port/gen_bossfx_state.py"
                         % (who, game, "the remake character look on" if rm else "the GameCube look", base,
                            "" if not rm else ": with the remake characters on, the same effects (none swapped)"))
            r["groups"] = ["bossfx_state"] + (["bossfx_state_rm"] if rm else [])
            r["env"]["TTYD_BOSSFX_CHECK"] = "1"
            r["env"]["TTYD_BOSSFX_EXPECT"] = "{repo}/tests/port/bossfx_expect.txt"
            if rm:
                r.setdefault("settings", {})["remake_models_on"] = 1
                r["env"]["TTYD_REMAKE_ROOT"] = "{remakedir}"
                r["env"]["TTYD_REMAKE_MODELS"] = "1"
            r["log_must"] = list(row.get("log_must", [])) + ["^\\[bossfx\\] expected table: [1-9]"] + musts
            r["log_must_not"] = list(row.get("log_must_not", [])) + ["^\\[bossfx\\] .*FAIL"]
            out = os.path.join(ROWS, name + ".json")
            with open(out, "w", encoding="utf-8", newline="\n") as f:
                json.dump(r, f, indent=1, ensure_ascii=False)
                f.write("\n")
            made += 1
    print("wrote %d rows" % made)


if __name__ == "__main__":
    main()
