"""
Name:        graphics_subjects.py
Description: the sheet of each tile and sprite cell of Sunset Riders and the colours it shows with, from what the
             scenarios show: writes graphics_subjects.txt, which tools/graphics_assets.py reads
Version:     0.1.0
Created:     29-11-2026
Modified:    29-11-2026
Author:      Sebastian Toyos

Usage: python tools/graphics_subjects.py [--run] [rom folder or .zip]

Reads build/graphics_uses/NAME.txt, kref --graphics-uses for each control script of tests/controls (--run makes
them first, JOBS scripts at a time): the reference's chips (MAME's K052109 and K053244, tools/core/konami/reference/
video/kvideo_053245.cpp) mark each tile and sprite cell a frame shows for the first time with a palette, a line
"tile CODE LAYER PALETTE FRAME KEY" or "sprite CODE PALETTE FRAME KEY", and each palette of the palette RAM whose
colours settle, "palette P C0 ... C15 FRAME KEY"; KEY is the work RAM's bytes at 104001, 104003, 104005, 104007 and
104300 (CMakeLists.txt's K_GRAPHICS_KEY), which say the scene (subject()).

A code's subject is the first scene that shows it, by the game's order (ORDER): the boot's checks, the story, the
title, the choice of player, each stage's poster, play and tally, the continue, the high scores, the outlaws, the
ending and the test mode. Two subjects are what they are wherever they show: text_and_hud, the tiles 0000-05FF (the
character set every layer writes its texts with: the fonts, the HUD, the tallies) and any tile the fixed layer shows;
and every_stage, the sprite cells COMMON_STAGES stages or more show in play (the riders, their shots, the outlaws of
every stage). A code no scenario shows, or blank (all its pens 0), goes with its neighbours in the ROM: a run of
them between two shown codes of one sheet goes to that sheet, between two sheets it is cut at its most aligned
code. A code shows in its sheet with the palette it showed with first in its subject; a subject's codes of more
than PALETTES_A_SHEET palettes are in sheets of PALETTES_A_SHEET palettes each (NAME_0, NAME_1...), by palette.

A palette's colours in a sheet are those it settled at in the subject after its codes first showed (the end of a
fade, or the brightest of a fade that never stands still, kref's "palette" lines), the most common of them; the line gives the address of the 68000 program's 16 words that are those colours
(or most of them: a palette the program cycles, its first state), and the colours themselves only when the program
holds no such 16 words (the test mode's colour bars). graphics_subjects.txt has no bytes of the ROM set but those.
"""
import subprocess
import sys
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path[:0] = [str(TOOLS / "core"), str(TOOLS)]
import game_profile  # noqa: E402  (the game's: its root, its ROM set)

ROOT = game_profile.ROOT
USES = ROOT / "build" / "graphics_uses"
OUT = ROOT / "graphics_subjects.txt"
JOBS = 6
TILES = 0x8000              # the K052109's 1 MB of tiles, 32 bytes each
CELLS = 0x4000              # the K053245's 2 MB of sprite cells, 128 bytes each
STAGES = 8
PALETTES_A_SHEET = 15       # an 8-bit sheet's 16 slots of 16 colours: the first grey, for the codes no scenario shows
PALETTE_WORDS_ALIKE = 10    # of 16: a palette the program holds most of is its colours (a cycled palette's start)
FIXED_LAYER = 0
TEXT_TILES = 0x0600         # the character set: 0000-05FF, on every layer
COMMON_STAGES = 4           # a sprite cell four stages' play shows is every stage's
# the attract mode's steps (104003 while 104001 is 1) and the game's scenes (104005 while it is 2)
ATTRACT_STEPS = {1: "select", 3: "story", 4: "title", 7: "high_scores", 8: "outlaws"}
DEMO_STEP = 5
GAME_SCENES = {2: "poster", 3: None, 4: None, 5: "tally", 6: "continue", 7: "continue", 8: "ending"}
CHECKS = 5                  # 104005 while the attract mode's step 3 is the RAM and ROM checks
ORDER = ["boot", "story", "title", "select"]
for _stage in range(1, STAGES + 1):
    ORDER += [f"stage_{_stage}_poster", f"stage_{_stage}", f"stage_{_stage}_tally"]
ORDER += ["continue", "high_scores", "outlaws", "ending", "test_mode"]
RANK = {name: index for index, name in enumerate(ORDER)}


def subject(key):
    """The scene of a frame, from kref's key: 104001 the mode, 104003 the attract mode's step, 104005 the game's
    scene, 104007 its step, 104300 the stage"""
    mode, step, scene, _, stage = (int(key[at:at + 2], 16) for at in range(0, 10, 2))
    if mode == 1:
        if step == 3 and scene == CHECKS:
            return "boot"
        if step == DEMO_STEP:
            return f"stage_{stage + 1}" + ("_poster" if scene == 2 else "")
        return ATTRACT_STEPS.get(step, "story")
    if mode == 2:
        part = GAME_SCENES.get(scene)
        if part in ("continue", "ending"):
            return part
        return f"stage_{min(stage, STAGES - 1) + 1}" + (f"_{part}" if part else "")
    if mode == 3:
        return "test_mode"
    return "boot"


def run_reference():
    """kref --graphics-uses on every control script"""
    USES.mkdir(parents=True, exist_ok=True)
    reference = ROOT / "build" / "bin" / ("kref.exe" if sys.platform == "win32" else "kref")

    def run(script):
        result = subprocess.run([str(reference), "--script", str(script), "--graphics-uses",
                                 str(USES / f"{script.stem}.txt")], cwd=ROOT, capture_output=True, text=True)
        return script.stem, result.returncode

    with ThreadPoolExecutor(JOBS) as pool:
        for name, code in pool.map(run, sorted((ROOT / "tests" / "controls").glob("*.txt"))):
            if code:
                raise SystemExit(f"kref stopped on {name} (exit {code})")


def ranges(codes):
    parts = []
    for code in sorted(codes):
        if parts and parts[-1][1] + 1 == code:
            parts[-1][1] = code
        else:
            parts.append([code, code])
    return " ".join(f"{first:04X}" if first == last else f"{first:04X}-{last:04X}" for first, last in parts)


def read_uses(paths):
    """{kind: {code: {subject: Counter(palette)}}}, the tiles shown on the fixed layer, and the uses and the settled
    palettes of each script in frame order: [(frame, subject, palette)], {palette: [(frame, subject, words)]}"""
    seen = {"tile": defaultdict(lambda: defaultdict(Counter)), "sprite": defaultdict(lambda: defaultdict(Counter))}
    fixed = set()
    scripts = []
    for path in paths:
        uses, settled = [], defaultdict(list)
        for line in path.read_text(encoding="ascii").splitlines():
            parts = line.split()
            if not parts or parts[0].startswith("#"):
                continue
            frame, scene = int(parts[-2]), subject(parts[-1])
            if parts[0] == "palette":
                # before the program's first mode the palette RAM holds the RAM check's patterns, no colours
                if parts[-1][:2] != "00":
                    settled[int(parts[1])].append((frame, scene, tuple(int(word, 16) for word in parts[2:18])))
                continue
            code = int(parts[1], 16)
            palette = int(parts[3] if parts[0] == "tile" else parts[2])
            if parts[0] == "tile" and int(parts[2]) == FIXED_LAYER:
                fixed.add(code)
            seen[parts[0]][code][scene][palette] += 1
            uses.append((frame, scene, palette))
        scripts.append((uses, settled))
    return seen, fixed, scripts


def settled_colours(scripts):
    """{(subject, palette): Counter(words)}: for each use, the colours its palette settled or peaked at next in its
    subject (the end of a fade, a fade's brightest), or else last before it; a fill (pens 1-15 all one colour: black,
    a flash's white) only when it has no other"""
    votes = defaultdict(Counter)
    for uses, settled in scripts:
        for frame, scene, palette in uses:
            versions = settled.get(palette, [])
            later = [words for at, where, words in versions if at >= frame and where == scene and len(set(words[1:])) > 1]
            earlier = [words for at, _, words in versions if at < frame and len(set(words[1:])) > 1]
            if later:
                votes[scene, palette][later[0]] += 1
            elif earlier:
                votes[scene, palette][earlier[-1]] += 1
            elif versions:
                votes[scene, palette][versions[0][2]] += 1
    return votes


def find_colours(program, words, cache):
    """The program's address of these 16 colour words (or of the 16 most like them), or None"""
    if words in cache:
        return cache[words]
    data = b"".join(word.to_bytes(2, "big") for word in words)
    place = program.find(data)
    while place >= 0 and place % 2:
        place = program.find(data, place + 1)
    if place < 0:
        votes = Counter()
        for pen in range(15):
            pair = data[pen * 2:pen * 2 + 4]
            if pair == bytes(4):
                continue
            at = program.find(pair)
            while at >= 0:
                if at % 2 == 0 and at >= pen * 2:
                    votes[at - pen * 2] += 1
                at = program.find(pair, at + 1)
        place = None
        for base, _ in votes.most_common(8):
            alike = sum(program[base + 2 * pen:base + 2 * pen + 2] == data[2 * pen:2 * pen + 2] for pen in range(16))
            if alike >= PALETTE_WORDS_ALIKE:
                place = base
                break
    cache[words] = place
    return place


def sheets_of(kind, seen, fixed, count):
    """{code: sheet} for every code of the region, and for the ones shown {code: palette} and {code: the scene that
    shows it first}"""
    owner, palette_of, subject_of, scene_of = {}, {}, {}, {}
    for code, scenes in seen[kind].items():
        first = min(scenes, key=lambda name: RANK[name])
        palette_of[code] = scenes[first].most_common(1)[0][0]
        subject_of[code] = scene_of[code] = first
        if kind == "tile" and (code in fixed or code < TEXT_TILES):
            subject_of[code] = "text_and_hud"
        elif kind == "sprite" and sum(name.startswith("stage_") and name[-1].isdigit() for name in scenes) >= COMMON_STAGES:
            subject_of[code] = "every_stage"
    # a subject of more than PALETTES_A_SHEET palettes: sheets of PALETTES_A_SHEET palettes, the most used first
    by_subject = defaultdict(Counter)
    for code, name in subject_of.items():
        by_subject[name][palette_of[code]] += 1
    split = {}
    for name, palettes in by_subject.items():
        ordered = [palette for palette, _ in palettes.most_common()]
        if len(ordered) <= PALETTES_A_SHEET:
            split.update({(name, palette): name for palette in ordered})
            continue
        for index in range(0, len(ordered), PALETTES_A_SHEET):
            for palette in ordered[index:index + PALETTES_A_SHEET]:
                split[name, palette] = f"{name}_{index // PALETTES_A_SHEET}"
    for code, name in subject_of.items():
        owner[code] = split[name, palette_of[code]]
    # the rest with their neighbours: a run between two codes of one sheet goes to it, between two sheets it is cut at
    # its most aligned code
    shown = sorted(owner)
    if not shown:
        return {code: "unseen" for code in range(count)}, {}, {}
    run_start = 0
    for index in range(len(shown) + 1):
        stop = shown[index] if index < len(shown) else count
        before = owner[shown[index - 1]] if index else owner[shown[0]]
        after = owner[shown[index]] if index < len(shown) else before
        if stop > run_start:
            cut = stop
            if before != after:
                cut = max(range(run_start, stop + 1), key=lambda code: ((code & -code) if code else 1 << 20, -code))
            for code in range(run_start, stop):
                owner[code] = before if code < cut else after
        run_start = stop + 1
    return owner, palette_of, scene_of


def main():
    arguments = sys.argv[1:]
    if "--run" in arguments:
        arguments.remove("--run")
        run_reference()
    paths = sorted(USES.glob("*.txt"))
    if not paths:
        raise SystemExit(f"no kref --graphics-uses files in {USES} (python tools/graphics_subjects.py --run)")
    sets = game_profile.rom.load_set(Path(arguments[0]) if arguments else ROOT / "rom")
    program = game_profile.rom.build_program(sets)
    regions = {"tile": (game_profile.rom.build_tiles(sets), 32, TILES),
               "sprite": (game_profile.rom.build_sprites(sets), 128, CELLS)}
    seen, fixed, scripts = read_uses(paths)
    votes = settled_colours(scripts)
    cache = {}
    lines = ["# The sheets of Sunset Riders' tiles and sprite cells and their colours (tools/graphics_subjects.py, from",
             "# kref --graphics-uses on every control script), which tools/graphics_assets.py reads. KIND SHEET CODES:",
             "# every code of the region in one sheet, by the scene that shows it first (or with its neighbours);",
             "# KIND_palette P CODES: the palette (0-127, the palette RAM's colour / 16) a code shows with in its sheet,",
             "# a code in none grey; KIND_colours SHEET P ADDRESS: palette P's colours in the sheet, the 68000",
             "# program's 16 words at ADDRESS, or = and the 16 xBGR 555 words when the program has none like them"]
    report = []
    for kind, label in (("tile", "tiles"), ("sprite", "sprites")):
        region, size, count = regions[kind]
        blank = {code for code in range(count) if not any(region[code * size:(code + 1) * size])}
        owner, palette_of, scene_of = sheets_of(kind, seen, fixed, count)
        fills = set()
        sheets = defaultdict(list)
        for code in range(count):
            sheets[owner[code]].append(code)
        order = sorted(sheets, key=lambda name: (min(sheets[name]), name))
        for name in order:
            lines.append(f"{label}  {name}  {ranges(sheets[name])}")
        by_palette = defaultdict(set)
        for code, palette in palette_of.items():
            by_palette[palette].add(code)
        for palette in sorted(by_palette):
            lines.append(f"{kind}_palette  {palette}  {ranges(by_palette[palette])}")
        for name in order:
            palettes = sorted({palette_of[code] for code in sheets[name] if code in palette_of})
            for palette in palettes:
                # the colours it settled at in the scenes that first show the sheet's codes of this palette (any
                # scene's when none of those has it settle)
                choice = Counter()
                for where in {scene_of[code] for code in sheets[name] if palette_of.get(code) == palette}:
                    choice.update(votes.get((where, palette), Counter()))
                if not choice:
                    for (where, kept), counted in votes.items():
                        if kept == palette:
                            choice.update(counted)
                words = choice.most_common(1)[0][0] if choice else (0,) * 16
                if len(set(words[1:])) <= 1:
                    # only ever a fill (a flash's white and black): no colours, its codes stay grey
                    fills.update(code for code in sheets[name] if palette_of.get(code) == palette)
                    continue
                place = find_colours(program, words, cache)
                if place is None:
                    lines.append(f"{kind}_colours  {name}  {palette}  = {' '.join(f'{word:04X}' for word in words)}")
                else:
                    lines.append(f"{kind}_colours  {name}  {palette}  {place:06X}")
        shown = len(palette_of)
        unseen = count - shown - len(blank)
        report.append(f"{label}: {count}, {shown - len(fills)} shown in their colours, {len(fills)} shown only as a"
                      f" flash's fill (grey), {unseen} grey (no scenario shows them), {len(blank)} blank;"
                      f" {len(order)} sheets")
    OUT.write_text("\n".join(lines) + "\n", encoding="ascii")
    print(f"{OUT.name}: {len(paths)} scripts; " + "; ".join(report))
    return 0


if __name__ == "__main__":
    sys.exit(main())
