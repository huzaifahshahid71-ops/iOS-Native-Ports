#!/usr/bin/env python3
"""Write the level mod "The Gallery Contract" in the recipe layout, all of it ours.

    python -I tools/port/scene/examples/gallery_contract/make_recipe.py OUT_MOD_DIR

The folder it writes is a level mod as a modder ships it (docs/modding/levels/recipe-format.md):

  mod.json                                  copied from this folder
  levels/gallery_contract/level.json        copied from this folder: the recipe
  levels/gallery_contract/mission.lua       copied from this folder: the mission logic
  levels/gallery_contract/gallery_contract.glb   the Gallery level (make_showcase_glb.py)
                                            with a third target, a sound emitter and an
                                            alarm speaker added
  levels/gallery_contract/photos/*.png      the three target photos, drawn here
  levels/gallery_contract/sounds/*.wav      the hum and the alarm (synth.py)
  levels/gallery_contract/map.png           the pause map: the plan of the level
  levels/gallery_contract/news/*.png        the newspaper page and its pictures
  levels/gallery_contract/debriefing/*.png  materials for the debriefing's backdrop

Then build it with tools/port/scene/build_level.py OUT_MOD_DIR --out <mods>/gallery_contract.
Everything is generated from code, deterministically; nothing comes from the game.
"""
import math
import shutil
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT_DIR = HERE.parents[4]
sys.path.insert(0, str(ROOT_DIR))

from tools.port.scene import make_showcase_glb as showcase, paint, synth  # noqa: E402
from tools.port.scene.paint import Canvas  # noqa: E402

LEVEL = "gallery_contract"

# The model: the showcase's level plus what the contract needs (Blender coordinates, metres).
EXTRA_ACTORS = {
    "Broker": ({"type": "target_agent", "route": "PINGPONG"}, [(-2.5, 1.6, 0), (5.6, 1.6, 0), (5.6, -3.0, 0)]),
}
EXTRA_EMPTIES = [
    ("object_HallHum", (0.0, 0.0, 2.5), 0.0),
    ("object_AlarmSpeaker", (-4.0, -8.5, 3.0), 0.0),
    ("view_LoadingDoor", (-5.0, -7.0, 0.0), -90.0),       # 47 comes in by the loading door (start_from)
]


# --------------------------------------------------------------------------- photos

def portrait(seed, hair, hair_style, skin=150, suit=40, shirt=225, moustache=False, glasses=False, age=0.0):
    """A head-and-shoulders photo in grey, 158 x 170 (the briefing shows 79 x 85)."""
    w, h = 158, 170
    c = Canvas(w, h, (0, 0, 0, 255))
    for y in range(h):                                      # backdrop: a studio gradient
        v = int(35 + 55 * (1 - y / h))
        c.rect(0, y, w, y + 1, (v, v, v, 255))
    c.noise(6, seed)
    # shoulders and suit, shirt and tie
    c.polygon([(8, h), (22, 128), (55, 112), (103, 112), (136, 128), (150, h)], (suit, suit, suit, 255))
    c.polygon([(62, 113), (96, 113), (79, 150)], (shirt, shirt, shirt, 255))
    c.polygon([(75, 120), (83, 120), (86, 160), (79, 168), (72, 160)], (suit // 2, suit // 2, suit // 2, 255))
    # neck
    c.rect(66, 92, 92, 118, (int(skin * 0.8),) * 3 + (255,))

    def shade(nx, ny):                                       # light from the upper left
        return max(0.45, min(1.15, 1.0 - 0.35 * nx - 0.25 * ny - 0.15 * (nx * nx + ny * ny)))
    c.ellipse(79, 66, 31, 40, (skin, skin, skin), shade)
    c.ellipse(48, 70, 5, 9, (int(skin * 0.8),) * 3)          # ears
    c.ellipse(110, 70, 5, 9, (int(skin * 0.7),) * 3)
    # hair
    hv = (hair, hair, hair, 255)
    if hair_style == "receding":
        c.ellipse(51, 60, 5, 15, hv[:3])
        c.ellipse(107, 60, 5, 15, hv[:3])
    elif hair_style == "short":
        c.ellipse(79, 40, 33, 18, hv[:3])
        c.ellipse(50, 50, 7, 16, hv[:3])
        c.ellipse(108, 50, 7, 16, hv[:3])
    else:                                                    # swept back
        c.ellipse(79, 38, 34, 20, hv[:3])
        c.ellipse(52, 46, 9, 18, hv[:3])
        c.ellipse(106, 46, 9, 18, hv[:3])
        c.line(60, 32, 98, 30, (min(255, hair + 40),) * 3 + (255,), 2)
    # face
    dark = (int(skin * 0.35),) * 3 + (255,)
    c.line(60, 56, 73, 54, (hair, hair, hair, 255), 3)       # brows
    c.line(85, 54, 98, 56, (hair, hair, hair, 255), 3)
    c.ellipse(67, 63, 4, 2.5, (30, 30, 30))                  # eyes
    c.ellipse(91, 63, 4, 2.5, (30, 30, 30))
    c.polygon([(79, 64), (84, 82), (76, 82)], (int(skin * 0.75),) * 3 + (255,))   # nose
    if moustache:
        c.polygon([(66, 88), (79, 85), (92, 88), (90, 92), (79, 90), (68, 92)], (hair, hair, hair, 255))
    c.line(70, 94, 88, 94, dark, 2)                          # mouth
    if glasses:
        for cx in (67, 91):
            c.frame(cx - 10, 57, cx + 10, 70, (20, 20, 20, 255), 2)
        c.line(77, 62, 81, 62, (20, 20, 20, 255), 2)
    if age > 0:                                              # lines of age
        g = (int(skin * 0.6),) * 3 + (255,)
        c.line(60, 46, 98, 46, g, 1)
        c.line(62, 72, 64, 80, g, 1)
        c.line(96, 72, 94, 80, g, 1)
    c.noise(4, seed + 1)
    return c


def photos(folder):
    folder.mkdir(parents=True, exist_ok=True)
    portrait(11, hair=215, hair_style="receding", skin=190, moustache=True, age=1.0).save(folder / "victor_kane.png")
    portrait(12, hair=20, hair_style="short", skin=185, suit=45).save(folder / "marco_kane.png")
    portrait(13, hair=80, hair_style="swept", skin=180, suit=110, shirt=230, glasses=True).save(folder / "elias_brandt.png")


# --------------------------------------------------------------------------- the pause map

def plan(folder):
    """The plan of the level, north up, over the footprint of all rooms (the map room the
    builder makes spans exactly that footprint)."""
    x0, x1 = showcase.HALL[0], showcase.OFFICE[2]            # metres, Blender x
    y0, y1 = showcase.STORE[1], showcase.HALL[3]             # metres, Blender y (north)
    size = 512
    sx, sy = size / (x1 - x0), size / (y1 - y0)

    def px(x, y):
        return (x - x0) * sx, (y1 - y) * sy
    c = Canvas(size, size, (18, 28, 40, 255))
    floor, wall, text = (52, 74, 96, 255), (190, 210, 225, 255), (235, 240, 245, 255)
    for name, (rx0, ry0, rx1, ry1, _) in (("HALL", showcase.HALL), ("OFFICE", showcase.OFFICE),
                                           ("STOREROOM", showcase.STORE)):
        a, b = px(rx0, ry1), px(rx1, ry0)
        c.rect(a[0], a[1], b[0], b[1], floor)
        c.frame(int(a[0]), int(a[1]), int(b[0]), int(b[1]), wall, 4)
    # doorways: gaps in the walls
    door = (52, 74, 96, 255)
    a, b = px(7.0 - 0.15, showcase.OFFICE_DOOR[1]), px(7.0 + 0.15, showcase.OFFICE_DOOR[0])
    c.rect(a[0] - 3, a[1], b[0] + 3, b[1], door)
    a, b = px(showcase.STORE_DOOR[0], -6.0 + 0.15), px(showcase.STORE_DOOR[1], -6.0 - 0.15)
    c.rect(a[0], a[1] - 3, b[0], b[1] + 3, door)
    # the gallery and the stairs
    a, b = px(showcase.HALL[0], showcase.HALL[3]), px(showcase.HALL[2], showcase.GALLERY_Y)
    c.rect(a[0] + 4, a[1] + 4, b[0] - 4, b[1], (70, 96, 120, 255))
    c.line(a[0] + 4, b[1], b[0] - 4, b[1], (150, 170, 185, 255), 2)
    s0, s1 = px(showcase.STAIR_X[0], showcase.GALLERY_Y), px(showcase.STAIR_X[1], showcase.STAIR_Y0)
    for k in range(showcase.STEPS + 1):
        y = s0[1] + (s1[1] - s0[1]) * k / showcase.STEPS
        c.line(s0[0] + 4, y, s1[0], y, (150, 170, 185, 255), 1)
    # columns, the exit
    for cx in (1.5, 4.5):
        p = px(cx, -1.5)
        c.ellipse(p[0], p[1], 0.42 * sx, 0.42 * sy, (150, 170, 185))
    p = px(-6.2, -7.0)
    c.rect(p[0] - 10, p[1] - 14, p[0] + 10, p[1] + 14, (60, 150, 70, 255))
    c.text(p[0] + 14, p[1] - 7, "EXIT", (120, 220, 130, 255), 2)
    # labels
    for label, (lx, ly) in (("HALL", (2.0, -3.6)), ("GALLERY", (1.0, 4.6)), ("OFFICE", (10.5, -2.8)),
                            ("STOREROOM", (-2.5, -10.0))):
        p = px(lx, ly)
        c.text_centred(p[0], p[1] - 7, label, text, 2)
    c.text(size - 40, size - 30, "N", text, 3)
    c.line(size - 33, size - 38, size - 33, size - 80, text, 3)
    c.polygon([(size - 43, size - 72), (size - 33, size - 90), (size - 23, size - 72)], text)
    c.save(folder / "map.png")


# --------------------------------------------------------------------------- the newspaper

PAPER = (236, 232, 222, 255)
INK = (40, 38, 36, 255)


def newspaper(folder):
    """The page behind the newspaper's text: masthead, rules and ads. The game prints the
    stories over the blank columns (NewsPaper/Texts in the scene's LOC), so they stay
    where the disc's page has them: left 70-315, centre 335-905, right 920-1165."""
    folder.mkdir(parents=True, exist_ok=True)
    c = Canvas(1280, 1850, PAPER)
    c.noise(5, 31)
    c.rect(64, 70, 1216, 74, INK)
    c.text_centred(640, 84, "PORT HALDEN'S OWN NEWSPAPER SINCE 1891", INK, 2)
    c.text_centred(640, 140, "THE HALDEN CHRONICLE", INK, 9, 1)
    c.rect(64, 238, 1216, 244, INK)
    c.text(70, 252, "MARCH 2004", INK, 2)
    c.text(1210 - Canvas.text_width("CITY EDITION   PRICE 50 CENTS", 2), 252, "CITY EDITION   PRICE 50 CENTS", INK, 2)
    c.rect(64, 274, 1216, 278, INK)
    c.text_centred(640, 292, "WEATHER: FOG CLEARING BY NOON  -  TIDES 06:12 AND 18:40", INK, 2)
    c.rect(64, 320, 1216, 323, INK)
    c.rect(64, 327, 1216, 329, INK)
    c.rect(325, 360, 328, 1716, INK)                         # column rules
    c.rect(911, 360, 914, 1716, INK)
    c.rect(336, 1236, 904, 1239, INK)
    c.rect(922, 782, 1166, 785, INK)
    # left: an ad for the gallery's auction
    c.rect(72, 400, 316, 780, (210, 200, 180, 255))
    c.frame(72, 400, 316, 780, INK, 3)
    c.text_centred(194, 420, "HALDEN", INK, 4)
    c.text_centred(194, 456, "GALLERY", INK, 4)
    c.rect(100, 500, 288, 680, (120, 110, 95, 255))
    c.rect(112, 512, 276, 668, (170, 150, 120, 255))
    c.ellipse(194, 600, 50, 40, (90, 110, 130))
    c.text_centred(194, 700, "SPRING AUCTION", INK, 2)
    c.text_centred(194, 724, "BY INVITATION", INK, 2)
    c.rect(72, 786, 316, 789, INK)
    # bottom: ads, the weather, a tide table
    c.rect(72, 1490, 316, 1712, (200, 215, 225, 255))
    c.frame(72, 1490, 316, 1712, INK, 3)
    c.text_centred(194, 1510, "HARBOUR", INK, 3)
    c.text_centred(194, 1540, "FERRIES", INK, 3)
    c.text_centred(194, 1590, "DAILY CROSSINGS", INK, 2)
    c.text_centred(194, 1615, "TO THE ISLANDS", INK, 2)
    c.text_centred(194, 1670, "TEL 555 0199", INK, 2)
    c.rect(336, 1586, 904, 1589, INK)
    c.text(345, 1600, "WEATHER", INK, 4)
    c.text(345, 1650, "FOG, THEN CLEAR", INK, 2)
    c.text(345, 1680, "48F / 9C", INK, 4)
    c.ellipse(590, 1690, 34, 18, (160, 165, 170))
    c.text(640, 1600, "THE HALDEN CHRONICLE", INK, 2)
    c.text(640, 1625, "12 QUAY STREET", INK, 2)
    c.text(640, 1650, "AN OPEN BLOOD MONEY LEVEL", INK, 2)
    for k in range(30):
        c.rect(700 + k * 6, 1680, 700 + k * 6 + (1 + k % 3), 1712, INK)
    c.rect(922, 1490, 1166, 1712, (225, 220, 205, 255))
    c.frame(922, 1490, 1166, 1712, INK, 3)
    c.text_centred(1044, 1505, "TIDES", INK, 3)
    for k, (t, hgt) in enumerate((("06:12", "4.1 M"), ("12:25", "0.6 M"), ("18:40", "4.3 M"), ("00:51", "0.4 M"))):
        c.text(940, 1550 + k * 36, t, INK, 2)
        c.text(1080, 1550 + k * 36, hgt, INK, 2)
    c.rect(64, 1720, 1216, 1726, INK)
    c.save(folder / "page.png")

    def scene(width, height, seed, kind):
        s = Canvas(width, height, (150, 150, 150, 255))
        for y in range(height):
            v = int(120 + 90 * y / height)
            s.rect(0, y, width, y + 1, (v, v, v, 255))
        if kind == "quay":
            s.rect(0, int(height * 0.6), width, height, (70, 80, 90, 255))
            for k in range(6):
                x = 20 + k * width // 6
                s.rect(x, int(height * 0.35), x + width // 10, int(height * 0.6), (60, 60, 60, 255))
            s.polygon([(10, int(height * 0.6)), (width - 10, int(height * 0.6)), (width - 40, int(height * 0.7)),
                       (40, int(height * 0.7))], (40, 40, 45, 255))
        elif kind == "ferry":
            s.rect(0, int(height * 0.55), width, height, (90, 100, 110, 255))
            s.polygon([(30, int(height * 0.55)), (width - 30, int(height * 0.55)), (width - 60, int(height * 0.68)),
                       (60, int(height * 0.68))], (230, 230, 230, 255))
            s.rect(width // 3, int(height * 0.4), width * 2 // 3, int(height * 0.55), (210, 210, 210, 255))
            s.rect(width // 2 - 8, int(height * 0.28), width // 2 + 8, int(height * 0.4), (180, 40, 40, 255))
        else:                                                # a lighthouse
            s.rect(0, int(height * 0.75), width, height, (80, 90, 100, 255))
            s.polygon([(width // 2 - 30, int(height * 0.75)), (width // 2 + 30, int(height * 0.75)),
                       (width // 2 + 18, int(height * 0.2)), (width // 2 - 18, int(height * 0.2))], (235, 235, 235, 255))
            for k in range(3):
                y = int(height * (0.3 + 0.15 * k))
                s.rect(width // 2 - 26, y, width // 2 + 26, y + 12, (180, 50, 50, 255))
            s.rect(width // 2 - 16, int(height * 0.12), width // 2 + 16, int(height * 0.2), (250, 230, 150, 255))
        s.noise(8, seed)
        return s
    scene(280, 190, 41, "quay").save(folder / "story.png")
    scene(236, 165, 42, "ferry").save(folder / "filler_a.png")
    scene(236, 275, 43, "lighthouse").save(folder / "filler_b.png")


# --------------------------------------------------------------------------- the debriefing

def debriefing(folder):
    """The level's own materials for the debriefing's backdrop (the showcase's textures)."""
    folder.mkdir(parents=True, exist_ok=True)
    for name, (size, px) in {"brick": (128, showcase.tex_brick()), "concrete": (64, showcase.tex_concrete()),
                             "marble": (128, showcase.tex_marble_tiles()), "planks": (128, showcase.tex_planks()),
                             "crate": (64, showcase.tex_crate()), "plaster": (128, showcase.tex_plaster())}.items():
        c = Canvas(size, size)
        c.px = bytearray(px)
        c.save(folder / f"{name}.png")


# --------------------------------------------------------------------------- sounds

def sounds(folder):
    folder.mkdir(parents=True, exist_ok=True)
    for name, kind, params in (("hum", "hum", {"seconds": 2.0}), ("alarm", "alarm", {})):
        samples, rate = synth.make(kind, rate=22050, **params)
        synth.write_wav(folder / f"{name}.wav", samples, rate)


def main(argv):
    if len(argv) != 1:
        print(__doc__)
        return 2
    out = Path(argv[0])
    level_dir = out / "levels" / LEVEL
    level_dir.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(HERE / "mod.json", out / "mod.json")
    shutil.copyfile(HERE / "level.json", level_dir / "level.json")
    shutil.copyfile(HERE / "mission.lua", level_dir / "mission.lua")
    showcase.build(level_dir / f"{LEVEL}.glb", EXTRA_ACTORS, EXTRA_EMPTIES,
                   generator="tools/port/scene/examples/gallery_contract/make_recipe.py")
    photos(level_dir / "photos")
    plan(level_dir)
    newspaper(level_dir / "news")
    debriefing(level_dir / "debriefing")
    sounds(level_dir / "sounds")
    print(f"wrote the recipe of {LEVEL} to {out}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
