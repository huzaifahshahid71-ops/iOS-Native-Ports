#!/usr/bin/env python3
"""Contact sheets of the bosses' move sweeps: a row per move, a column per phase (wind-up, release, hit).

  boss_sheet.py auto RUN_DIR OUT_DIR [--tag TAG]
      every "<pm64sheet|spmbsheet|ssbsheet>_<boss>_m<N>_<a_windup|b_release|c_hit>" capture under RUN_DIR (the
      testpass run's folder, or one scenario's), one sheet per boss: OUT_DIR/<game>_<boss>[_TAG].jpg. Each row is
      labelled with the move's number and name (Super Paper Mario's and Sticker Star's from the engines' sweep
      lists; Paper Mario 64's from the run's log: its kind and look).
      --flagged: only the moves the state checks ($TTYD_BOSSFX_CHECK, the bossfx_state rows) flag: a FAIL, no
      verdict at all (no state hook), and one sample move per boss; each row labelled with its verdict.
  boss_sheet.py rows OUT.jpg --title T --cols A,B,C --row "label|img|img|img" ...
      any sheet by hand (the Star Spirits' moves).

The captures come from the games' own sweeps ($TTYD_PM64_FORCE "<name>:*", $TTYD_SPMB_SWEEP=1, $TTYD_SSB_SWEEP=1),
each still timed from the move's phase in the engine ("[pm64] sheet: ...", "[spmb] sheet: ...", "[ssb] sheet: ..."
log lines). Pillow only.
"""
import argparse
import glob
import os
import re
import sys

from PIL import Image, ImageDraw, ImageFont

CELL_W, CELL_H = 400, 225
LABEL_W = 220
HEAD_H = 36

SPM_MOVES = {
    "ochunks": ["Chunk Charge", "Block Heave", "Chunk Bounce", "Pump Up"],
    "mimi": ["Rubee Rain", "Twirl Kick", "Mimicry", "True form", "Leg Flurry", "Head Spin", "Rubee Storm"],
    "dimentio": ["Magic Box", "Box Barrage", "Dimension Snap", "Ciao Bomb (set)", "Ciao Bomb (burst)"],
    "fracktail": ["Chomp", "Tail Sweep", "Ground Pound"],
    "francis": ["Tongue Lash", "Chameleo-Bomb", "Camouflage", "Nerd Rage"],
    "mrl": ["Mirror Jump", "Hammer", "Spin Hammer", "Spin Jump", "Green Thunder", "Mock", "Brobot", "Robo Punch", "Missile Volley",
            "Brobot Stomp"],
    "bonechill": ["Frost Breath", "Ice Shard", "Bone Claw", "Deep Freeze", "Blizzard"],
    "bleck": ["Void Orb", "Dark Wave", "Curse", "Chaos (gather)", "Void Burst"],
}
SS_MOVES = {
    "goomba": ["Sparkle Stomp", "Goomba Rain", "Stack Slam", "Crown", "Royal Charge", "Sparkle Burst", "Crown Crush"],
    "pokey": ["Spike Slam", "Segment Toss", "Pokey Quake", "Falls apart", "Head Bonk", "Spike Shower"],
    "blooper": ["Tentacle Slap", "Ink Blast", "Body Slam", "Poison Ink", "Tentacle Frenzy"],
    "petey": ["Chomp", "Goop Spit", "Belly Flop", "Rage", "Leaf Storm"],
    "blizzard": ["Snowball", "Snow Slam", "Blizzard", "Fresh Snow", "Gather", "Avalanche"],
    "kamek": ["Magic Blast", "Triple Spell", "Shrink Spell", "Broom Dash", "Mirror Magic", "Spellstorm"],
    "jr": ["Shell Spin", "Jr. Stomp", "Junior Fire", "Shell Guard", "Shell Barrage", "Junior Pound"],
    "bowser": ["Claw Swipe", "Fire Breath", "Shell Slam", "Roar", "Giant", "Giant Stomp", "Mega Fireball", "Inferno"],
}
# (the sheets' keys: the engines' English names, as the [bossfx] lines give them)
ENGLISH = {
    "spmbsheet": {"ochunks": "O'Chunks", "mimi": "Mimi", "dimentio": "Dimentio", "fracktail": "Fracktail",
                  "francis": "Francis", "mrl": "Mr. L", "bonechill": "Bonechill", "bleck": "Count Bleck"},
    "ssbsheet": {"goomba": "Megasparkle Goomba", "pokey": "Tower Power Pokey", "blooper": "Gooper Blooper",
                 "petey": "Petey Piranha", "blizzard": "Mizzter Blizzard", "kamek": "Kamek", "jr": "Bowser Jr.", "bowser": "Bowser"},
}
PM64_KINDS = ["jump", "rush", "shot", "slam", "pound", "swarm", "all", "quake", "heal", "charge", "warn", "summon",
              "clones", "swallow", "rest", "barrier", "copy"]
PHASES = ["a_windup", "b_release", "c_hit"]
SHOT_RE = re.compile(r"(?:^|__)(pm64sheet|spmbsheet|ssbsheet)_([a-z0-9_]+?)_m(\d+)_(a_windup|b_release|c_hit)\.png$")


def font(size):
    for f in ("C:/Windows/Fonts/segoeui.ttf", "C:/Windows/Fonts/arial.ttf", "DejaVuSans.ttf"):
        try:
            return ImageFont.truetype(f, size)
        except OSError:
            pass
    return ImageFont.load_default()


def make_sheet(out, title, cols, rows):
    """rows: [(label, [path or None, ...])]"""
    w = LABEL_W + CELL_W * len(cols)
    h = HEAD_H * 2 + CELL_H * len(rows)
    img = Image.new("RGB", (w, h), (24, 24, 28))
    d = ImageDraw.Draw(img)
    f, fs = font(20), font(16)
    d.text((10, 6), title, fill=(255, 255, 255), font=f)
    for i, c in enumerate(cols):
        d.text((LABEL_W + i * CELL_W + 8, HEAD_H + 8), c, fill=(200, 200, 200), font=fs)
    for r, (label, paths) in enumerate(rows):
        y = HEAD_H * 2 + r * CELL_H
        words, line, lines = label.split(" "), "", []
        for wd in words:
            if len(line) + len(wd) > 22:
                lines.append(line)
                line = wd
            else:
                line = (line + " " + wd).strip()
        lines.append(line)
        d.text((8, y + 8), "\n".join(lines), fill=(255, 255, 255), font=fs)
        for i, p in enumerate(paths):
            x = LABEL_W + i * CELL_W
            if p and os.path.exists(p):
                im = Image.open(p).convert("RGB")
                im.thumbnail((CELL_W - 4, CELL_H - 4))
                img.paste(im, (x + 2, y + 2))
            else:
                d.rectangle((x + 2, y + 2, x + CELL_W - 2, y + CELL_H - 2), outline=(120, 40, 40))
                d.text((x + 12, y + CELL_H // 2 - 10), "no still", fill=(220, 90, 90), font=fs)
    os.makedirs(os.path.dirname(os.path.abspath(out)), exist_ok=True)
    img.save(out, quality=88)
    print(out)


def pm64_labels(logs):
    """{(boss_key, N): label} from the run's logs: the move's kind and look"""
    kinds, looks, names, labels = {}, {}, {}, {}
    for log in logs:
        try:
            text = open(log, encoding="utf-8", errors="replace").read()
        except OSError:
            continue
        for m in re.finditer(r"\[pm64\] boss: (.+?) turn \d+: move (\d+) \(kind (\d+)", text):
            kinds[(m.group(1), int(m.group(2)))] = int(m.group(3))
        for m in re.finditer(r"\[pm64\] fx: (.+?) move (\d+): (\S+) \(", text):
            looks[(m.group(1), int(m.group(2)))] = m.group(3)
        for m in re.finditer(r"\[pm64\] sheet: (.+?) move (\d+) \S+ in \d+ \(unit (\S+), kind (\d+), look (\S+)\)", text):
            # (the engine's own line: the unit's key, its form's suffix, the move's kind and look)
            names[m.group(3)] = m.group(1)
            k = int(m.group(4))
            kind = PM64_KINDS[k] if 0 <= k < len(PM64_KINDS) else str(k)
            look = m.group(5)
            form = re.search(r"_f(\d+)$", m.group(3))
            who = m.group(1) + (f" (form {form.group(1)})" if form else "")
            labels[(m.group(3), int(m.group(2)))] = f"{who} move {m.group(2)}: {kind}" + (
                f", {look}" if look != "none" else "")
        for m in re.finditer(r"\[pm64\] sheet: (.+?) move (\d+) ", text):
            names.setdefault(re.sub(r"[^a-z0-9]+", "_", m.group(1).lower()).strip("_"), m.group(1))
    out = dict(labels)
    for key, english in names.items():
        for (b, n), k in kinds.items():
            if b == english and (key, n) not in out:
                kind = PM64_KINDS[k] if 0 <= k < len(PM64_KINDS) else str(k)
                look = looks.get((b, n))
                out[(key, n)] = f"{english} move {n}: {kind}" + (f", {look}" if look else "")
    return out, names


def verdicts(logs):
    """{(english, N): the [bossfx] verdict line's tail} from the run's logs"""
    out = {}
    for log in logs:
        try:
            text = open(log, encoding="utf-8", errors="replace").read()
        except OSError:
            continue
        for m in re.finditer(r"^\[bossfx\] (.+?) move (\d+): (anim .*)$", text, re.M):
            out[(m.group(1), int(m.group(2)))] = m.group(3)
    return out


def auto(run_dir, out_dir, tag, flagged=False):
    shots = {}
    for p in glob.glob(os.path.join(run_dir, "**", "*.png"), recursive=True):
        m = SHOT_RE.search(os.path.basename(p))
        if not m or p.endswith("_final.png"):
            continue
        game, boss, n, ph = m.group(1), m.group(2), int(m.group(3)), m.group(4)
        shots.setdefault((game, boss), {}).setdefault(n, {})[ph] = p
    logs = glob.glob(os.path.join(run_dir, "**", "log.txt"), recursive=True)
    labels, names = pm64_labels(logs)
    seen = verdicts(logs) if flagged else {}
    made = []
    for (game, boss), moves in sorted(shots.items()):
        table = SPM_MOVES if game == "spmbsheet" else SS_MOVES if game == "ssbsheet" else None
        count = len(table[boss]) if table and boss in table else max(moves)
        rows = []
        for n in range(1, max(count, max(moves)) + 1):
            if table and boss in table and n <= len(table[boss]):
                label = f"{n}. {table[boss][n - 1]}"
            else:
                label = labels.get((boss, n), f"move {n}")
            if flagged:
                english = ENGLISH.get(game, {}).get(boss) or names.get(boss, boss)
                form = re.search(r"_f(\d+)$", boss)
                if game == "pm64sheet" and form:
                    english = names.get(boss, boss) + " f" + form.group(1)
                v = seen.get((english, n))
                if v is None:
                    label += " | no state verdict"
                elif "FAIL" in v:
                    label += " | " + v
                elif n != 1:
                    continue
                else:
                    label += " | sample: " + v
            rows.append((label, [moves.get(n, {}).get(ph) for ph in PHASES]))
        if not rows:
            continue
        g = {"pm64sheet": "pm64", "spmbsheet": "spm", "ssbsheet": "ss"}[game]
        title = f"{names.get(boss, boss)} ({g}): every move, three stills each" + (f" [{tag}]" if tag else "")
        out = os.path.join(out_dir, f"{g}_{boss}" + (f"_{tag}" if tag else "") + ".jpg")
        make_sheet(out, title, ["Wind-up", "Release (in flight)", "Hit"], rows)
        made.append(out)
    if not made:
        print("boss_sheet: no sheet captures under", run_dir)
        return 1
    return 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    a = sub.add_parser("auto")
    a.add_argument("run_dir")
    a.add_argument("out_dir")
    a.add_argument("--tag", default="")
    a.add_argument("--flagged", action="store_true")
    r = sub.add_parser("rows")
    r.add_argument("out")
    r.add_argument("--title", default="")
    r.add_argument("--cols", default="Wind-up,Release,Hit")
    r.add_argument("--row", action="append", default=[])
    ns = ap.parse_args()
    if ns.cmd == "auto":
        return auto(ns.run_dir, ns.out_dir, ns.tag, ns.flagged)
    rows = []
    for row in ns.row:
        parts = row.split("|")
        rows.append((parts[0], parts[1:]))
    make_sheet(ns.out, ns.title, ns.cols.split(","), rows)
    return 0


if __name__ == "__main__":
    sys.exit(main())
