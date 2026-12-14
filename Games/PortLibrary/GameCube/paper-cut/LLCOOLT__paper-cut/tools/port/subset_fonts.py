#!/usr/bin/env python3
"""Make Paper Cut's own copies of the Noto fonts (port/assets/fonts/*-pc.*): its menus in Russian, Polish,
Korean, Simplified Chinese and the rest (port/settings/tr.cpp's ImGui fonts; port/settings/font_ext.cpp
draws the same letters in the game's windows). Each is the upstream font cut down to the letters Paper Cut
needs, so the app stays small: a fixed base (below) and every letter the menus' translations use
(port/assets/lang/<code>.txt and <code>/*.txt).

The upstream files, unchanged, from Google's Noto projects on GitHub (SIL Open Font License 1.1:
port/assets/fonts/OFL-NotoSans.txt and OFL-NotoSansCJK.txt, docs/THIRD_PARTY.md):

  NotoSans-Medium.ttf     https://github.com/notofonts/notofonts.github.io/raw/main/fonts/NotoSans/hinted/ttf/NotoSans-Medium.ttf
                          (Noto Sans 2.015, notofonts/latin-greek-cyrillic)
  NotoSansKR-Medium.otf   https://github.com/notofonts/noto-cjk/raw/main/Sans/SubsetOTF/KR/NotoSansKR-Medium.otf
  NotoSansSC-Medium.otf   https://github.com/notofonts/noto-cjk/raw/main/Sans/SubsetOTF/SC/NotoSansSC-Medium.otf
                          (Noto Sans CJK 2.004, notofonts/noto-cjk)

  subset_fonts.py --src DIR    write the three from the upstream files in DIR (needs fontTools)
  subset_fonts.py --check      fail when a translation has a letter none of the three has (needs fontTools)

Run it again after a translation adds letters (a Chinese or Korean draft): --check says when.
"""
import argparse
import glob
import os
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
LANG = os.path.join(ROOT, "port", "assets", "lang")
OUT = os.path.join(ROOT, "port", "assets", "fonts")

# what each copy is called, its upstream file, and which letters go in it
LATIN, KOREAN, CHINESE = "NotoSans-Medium-pc.ttf", "NotoSansKR-Medium-pc.otf", "NotoSansSC-Medium-pc.otf"
UPSTREAM = {LATIN: "NotoSans-Medium.ttf", KOREAN: "NotoSansKR-Medium.otf", CHINESE: "NotoSansSC-Medium.otf"}

# the picker's names, each in its own script (tr.cpp's kChoices): always there, whatever the menu language
NAMES = "English Deutsch Français Español Italiano Português (Brasil) Русский Polski Nederlands 简体中文 한국어"


def rng(a, b):
    return {chr(c) for c in range(a, b + 1)}


def is_hangul(c):
    o = ord(c)
    return 0xAC00 <= o <= 0xD7A3 or 0x1100 <= o <= 0x11FF or 0x3130 <= o <= 0x318F


def is_han(c):
    o = ord(c)
    return 0x3400 <= o <= 0x4DBF or 0x4E00 <= o <= 0x9FFF or 0xF900 <= o <= 0xFAFF


def is_cjk_mark(c):
    """CJK punctuation and full-width forms: in both CJK copies"""
    o = ord(c)
    return 0x3000 <= o <= 0x303F or 0xFF00 <= o <= 0xFFEF


def ks_x_1001_hangul():
    """the 2,350 Hangul syllables of KS X 1001 (EUC-KR's): every word Korean writes day to day"""
    out = set()
    for a in range(0xB0, 0xC9):
        for b in range(0xA1, 0xFF):
            try:
                out.add(bytes([a, b]).decode("euc-kr"))
            except UnicodeDecodeError:
                pass
    return {c for c in out if 0xAC00 <= ord(c) <= 0xD7A3}


def gb2312_level1():
    """the 3,755 most common Chinese characters (GB 2312's first level): names and new texts mostly in it"""
    out = set()
    for a in range(0xB0, 0xD8):
        for b in range(0xA1, 0xFF):
            try:
                out.add(bytes([a, b]).decode("gb2312"))
            except UnicodeDecodeError:
                pass
    return out


def translations():
    """every letter of every translation file but Japanese's (its letters are the system's font's)"""
    text = NAMES
    for path in glob.glob(os.path.join(LANG, "*.txt")) + glob.glob(os.path.join(LANG, "*", "*.txt")):
        if os.path.basename(path).startswith("ja") or os.path.basename(os.path.dirname(path)).startswith("ja"):
            continue
        with open(path, encoding="utf-8-sig") as f:
            text += "".join(l for l in f if not l.startswith("#"))
    return set(text) - {"\n", "\r"}


def wanted():
    used = translations()
    latin = (rng(0x20, 0x7E) | rng(0xA0, 0x17F) | rng(0x218, 0x21B) | rng(0x370, 0x3FF) | rng(0x400, 0x4FF) |
             rng(0x2010, 0x2027) | rng(0x2030, 0x203A) | {"€", "№", "™"})
    latin |= {c for c in used if not (is_hangul(c) or is_han(c) or is_cjk_mark(c)) and ord(c) >= 0x20}
    marks = rng(0x3000, 0x303F) | rng(0xFF01, 0xFF5E)
    korean = ks_x_1001_hangul() | rng(0x3131, 0x318E) | marks | {c for c in used if is_hangul(c) or is_cjk_mark(c)}
    chinese = gb2312_level1() | marks | {c for c in used if is_han(c) or is_cjk_mark(c)}
    return {LATIN: latin, KOREAN: korean, CHINESE: chinese}


def cmap_of(path):
    from fontTools.ttLib import TTFont
    return set(TTFont(path, lazy=True).getBestCmap())


def write(src):
    from fontTools import subset
    from fontTools.ttLib import TTFont
    for name, chars in wanted().items():
        up = os.path.join(src, UPSTREAM[name])
        if not os.path.exists(up):
            sys.exit(f"subset_fonts: {up} missing (its upstream URL is in this file's notes)")
        o = subset.Options()
        o.layout_features = []  # (no shaping: one glyph a letter, as Dear ImGui and the game's font draw)
        o.hinting = False
        o.name_IDs = ["*"]      # (the copyright and licence lines stay)
        o.name_languages = ["*"]
        o.notdef_outline = True
        o.glyph_names = False
        font = TTFont(up)
        have = set(font.getBestCmap())
        s = subset.Subsetter(o)
        s.populate(unicodes=sorted(ord(c) for c in chars if ord(c) in have))
        s.subset(font)
        out = os.path.join(OUT, name)
        font.save(out)
        print(f"subset_fonts: {os.path.relpath(out, ROOT)}: {len(font.getBestCmap())} letters, "
              f"{os.path.getsize(out) // 1024} KB")


def check():
    have = set()
    for name in UPSTREAM:
        path = os.path.join(OUT, name)
        if not os.path.exists(path):
            sys.exit(f"subset_fonts: {os.path.relpath(path, ROOT)} missing: run subset_fonts.py --src DIR")
        have |= cmap_of(path)
    # (letters the game's and Paper Cut's own fonts draw anyway: Japanese has its own, from the system's font)
    lacking = sorted(c for c in translations() if ord(c) > 0xFF and ord(c) not in have and not
                     (0x3040 <= ord(c) <= 0x30FF))
    ja = set()
    for path in [os.path.join(LANG, "ja.txt")] + glob.glob(os.path.join(LANG, "ja", "*.txt")) + \
            [os.path.join(LANG, "ja_game.txt")] + glob.glob(os.path.join(LANG, "ja_game", "*.txt")):
        if os.path.exists(path):
            with open(path, encoding="utf-8-sig") as f:
                ja |= set(f.read())
    lacking = [c for c in lacking if c not in ja]
    if lacking:
        sys.exit("subset_fonts: letters no Noto copy has (run subset_fonts.py --src DIR): " + "".join(lacking))
    print("subset_fonts: every translation's letters are in the fonts")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--src", help="the folder holding the upstream files")
    ap.add_argument("--check", action="store_true")
    a = ap.parse_args()
    if a.check:
        check()
    elif a.src:
        write(a.src)
    else:
        ap.print_help()


if __name__ == "__main__":
    main()
