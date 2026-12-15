#!/usr/bin/env python3
"""Generate lang_tables_gen.inc: the port's own menus in other
languages (port/settings/tr.cpp, port/include/port/tr.h), from
port/assets/lang/<code>.txt and the feature files in port/assets/lang/<code>/
(one per feature, so work on two features doesn't touch the same file).

Each file is UTF-8: an English line, then its translation on the next line,
then a blank line; lines starting with '#' are comments. A line break inside
a text is written \\n. The English is the text exactly as the code has it.

For each language the table holds, sorted by the English:
  - the translation in UTF-8 (the settings page, Dear ImGui);
  - the same in the game's encoding, for text drawn with the game's font (the
    Start menu's Settings tab): Latin-1 for the US and EU releases' font;
    NULL where that font can't show it (a letter outside its encoding).
    Japanese: ja_game.txt's text in Shift-JIS. The JP release's font has the
    kana and only about 200 other characters (JA_FONT below: no 、 or 。, few
    kanji), so its text is written for it, as the game's own is, and checked
    against them.
and the Japanese file's characters as Dear ImGui glyph ranges, so only those
are merged into the page's fonts.

The same format is read at run time from language packs (<user>/mods/<pack>/
lang/, docs/LANGUAGE_PACKS.md) by port/settings/tr.cpp's parseLang, with the
same rules; keep the two in step. The one difference: a pack's English line
with no translation under it is kept as not translated yet (the template's
empty lines), where this stops.

The table is made at build time (CMakeLists.txt: <build>/generated/lang_tables_gen.inc, included by tr.cpp) and
is never committed, so two branches that add texts never touch the same file: a feature's texts go in its own
port/assets/lang/<code>/<feature>.txt.

  gen_lang.py --out FILE           write the table (only when it changed, so an unchanged table rebuilds nothing)
  gen_lang.py [--check] [--out F]  read and check every file; with --out, fail if F exists and is out of date
"""
import argparse
import os
import re
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
SRC = os.path.join(ROOT, "port", "assets", "lang")
LANGS = ["de", "fr", "es", "it", "ja", "pt-br", "ru", "pl", "nl", "zh-hans", "ko"]  # (pt-br: kTr_pt_br, a C name)
# Languages whose letters the disc's font hasn't (or has only some of): Paper Cut's own text in the game's
# windows is drawn whole in the bundled Noto fonts there (port/settings/font_ext.cpp), never part in the
# disc's letters and part in Noto's, so their table has no game-encoding column (NULL). Dutch writes with the
# disc's Latin-1 letters; Portugal's Portuguese (later) too, its ã õ made as Brazil's are
EXT_LANGS = {"ru", "pl", "zh-hans", "ko", "uk", "tr", "zh-hant"}

# The JP release's font (f/papermarioset_JPN.bfn, its MAP1 blocks): ASCII but < > \ ` (a tag's marks), the
# kana, full-width digits and letters, and these
JA_FONT = set("=　．・：？！ー／～（）『』＋－×＆☆○→←↑↓♪８９わをんワヲンヴ位一引院右鵜雲駅王黄屋音下何家火花画回海界絵階"
              "外街学観間岩気技客丘休近空兄計月件見元原後光口港航行号合国黒今左財三山使姉子紙試事寺時自室実社車手樹出所助"
              "女勝小上城場色心森人図水数世星正生西青石赤説雪先船選前全組相草賊族村太体代大地中虫町長鳥直通弟天店伝島東当"
              "動道南二日入年買売箱鳩犯番飛姫氷負部風物分平宝方法砲北本魔妹味無娘名面木目問門夜用旅力列恋老話")
JA_FONT |= set(chr(c) for c in range(0x20, 0x7F) if chr(c) not in "<>\\`")
JA_FONT |= set(chr(c) for c in range(0x3041, 0x3094)) | set(chr(c) for c in range(0x30A1, 0x30F7))
JA_FONT |= set(chr(c) for c in range(0xFF10, 0xFF18)) | set(chr(c) for c in range(0xFF21, 0xFF3B))
JA_FONT |= {"\n"}  # a line break (written \n), not a letter: the game's messages break lines too


PRINTF = re.compile(r"%(%|[-+#0-9.*hlLqjzt]*[diuxXeEfFgGcspn])")


def conversions(text):
    """a text's printf conversions in order, %% left out (tr.cpp's conversions(): widths and flags
    may differ, an argument's size may not)"""
    return [re.sub(r"[-+#0-9.]", "", c) for c in PRINTF.findall(text) if c != "%"]


MSG_STOPS = re.compile(r"<(k|p|o|key|once_stop|dkey|/dkey|select|scrl_auto)(?:[ >])")


def read(code):
    """<code>.txt, then each feature's own file in <code>/ (port/assets/lang/de/<feature>.txt), by name"""
    pairs = {}
    paths = [os.path.join(SRC, code + ".txt")]
    extra = os.path.join(SRC, code)
    if os.path.isdir(extra):
        paths += [os.path.join(extra, f) for f in sorted(os.listdir(extra)) if f.endswith(".txt")]
    for path in paths:
        if not os.path.exists(path):
            continue
        name = os.path.relpath(path, SRC)
        lines = [l.rstrip("\r\n") for l in open(path, encoding="utf-8-sig")]
        lines = [l for l in lines if not l.startswith("#")]
        i = 0
        while i < len(lines):
            if lines[i] == "":
                i += 1
                continue
            if i + 1 >= len(lines) or lines[i + 1] == "":
                sys.exit(f"gen_lang: {name}: no translation for {lines[i]!r}")
            if i + 2 < len(lines) and lines[i + 2] != "":
                # (a text of two lines written on two lines: its English and translation each became
                # half an entry, and the game showed the English; a line break is \n)
                sys.exit(f"gen_lang: {name}: more than two lines at {lines[i]!r}: write a line break as \\n")
            en, tr = lines[i].replace("\\n", "\n"), lines[i + 1].replace("\\n", "\n")
            if en in pairs and pairs[en] != tr:
                sys.exit(f"gen_lang: {name}: {en!r} translated twice")
            # a message window's key waits and stops, as the English's: online, a window of
            # Paper Cut's text takes the same presses and frames for every player whatever
            # their language (src/driver/msgdrv.c, msgMain)
            if MSG_STOPS.findall(en) != MSG_STOPS.findall(tr):
                sys.exit(f"gen_lang: {name}: {en!r}: the translation's {MSG_STOPS.findall(tr)} "
                         f"must be the English's {MSG_STOPS.findall(en)}")
            # a format the code fills in (portTrf, snprintf): the translation's conversions, the English's
            if conversions(en) != conversions(tr):
                sys.exit(f"gen_lang: {name}: {en!r}: the translation's printf conversions {conversions(tr)} "
                         f"must be the English's {conversions(en)}")
            pairs[en] = tr
            i += 2
    return pairs


def c_string(data):
    """bytes as a C string literal (octal escapes: never run into the next character)"""
    out = '"'
    for b in data:
        c = chr(b)
        if c == '"' or c == "\\":
            out += "\\" + c
        elif c == "\n":
            out += "\\n"
        elif 0x20 <= b < 0x7F:
            out += c
        else:
            out += "\\%03o" % b
    return out + '"'


# typography the US/EU font has no letter for, written as it can (the same as tr.cpp's latin1(), for packs)
LATIN_FOLD = {"…": "...", "–": "-", "—": "-", "‘": "'", "’": "'", "‚": "'",
              "“": '"', "”": '"', "„": '"', "Œ": "OE", "œ": "oe"}
# the Latin-1 letters the US/EU font lacks (papermarioset_US/_EU.bfn's MAP1 blocks), as it can show them
# (tr.cpp's latinLack the same; tools/port/font_chars.py's US_FONT is the font's whole map). Not Portuguese's
# ã õ Ã Õ: src/manager/fontmgr.c makes them at run time from the font's own letters (portTildeMake), nor the
# no-break space, which it draws as its space (French's, fr_spacing)
LATIN_LACKS = {"¢": "c", "£": "L", "¥": "Y", "¦": "|", "§": "S", "¨": '"', "©": "(c)", "¬": "-",
               "­": "", "®": "(R)", "¯": "-", "°": "º", "±": "+/-", "´": "'", "µ": "u", "¶": "P", "·": "-",
               "¸": ",", "¹": "1", "Å": "A", "Æ": "AE", "Ý": "Y", "å": "a", "æ": "ae",
               "ð": "d", "÷": "/", "ø": "o", "ý": "y", "þ": "th", "ÿ": "y"}
LATIN_LACKS.update({chr(c): "" for c in range(0x7F, 0xA0)})
# a message tag ("<p>", "<col c00000ff>", "</col>", "<!STG1_07>"): '<', not a space, its '>' before another
# '<' (tr.cpp's tagLen). Any other '<' or '>' is a stray mark the fonts have no letter for (fold_marks)
TAG = re.compile(r"<[^\s<>][^<>\n]*>")


def fold_marks(text, jp):
    """a stray '<' or '>' (a menu path's "Settings > Audio", the ">>" button) as the font's look-alike:
    « » on the US and EU releases, ← → on the JP one; tags as they are (tr.cpp's latin1 and jaFont)"""
    parts = re.split("(" + TAG.pattern + ")", text)
    marks = {"<": "←", ">": "→"} if jp else {"<": "«", ">": "»"}
    return "".join(p if i % 2 else "".join(marks.get(c, c) for c in p) for i, p in enumerate(parts))


def game_bytes(code, text):
    if code in EXT_LANGS:
        return None  # (the bundled font's, in the game's windows: tr.cpp's extForm)
    try:
        if code == "ja":
            return text.encode("cp932")
        text = fold_marks(text, False)
        return "".join(LATIN_LACKS.get(c, LATIN_FOLD.get(c, c)) for c in text).encode("latin-1")
    except UnicodeEncodeError:
        return None


# French typography: a space before ? ! ; : and inside « », and never a line break there (a wrap left a "?" alone at a
# line's start, r62_gc2 gc2_look_fr_219 07_free_turn). Every French text gets a no-break space (U+00A0) there: the
# space it has made no-break, and one put in where it has none ("Salut!" "Salut !"), only after a letter, a
# placeholder or a closing mark and only before a space, the end, a tag or another mark, so times (12:30), addresses
# (archipelago.gg:38281, https://), formats (%d:%02d) and commands (!getitem) stay as they are; tags are left alone.
# Dear ImGui keeps U+00A0 on its line (it breaks at ' ' only); the US/EU font has no letter for it, so
# src/manager/fontmgr.c draws 0xA0 as its space (and the game font's wraps break at ' ' only too).
NBSP = " "
FR_MARK_END = r"(?=$|[\s<?!»\"')])"
FR_SPACED = re.compile(r"(?<=\S) ([?!;:])" + FR_MARK_END)
FR_BARE = re.compile(r"(?<=[^\W\d_]|[)}»\"'…])([?!;:])" + FR_MARK_END)
FR_OPEN = re.compile(r"«[  ]?(?=\S)")
FR_CLOSE = re.compile(r"(?<=\S)[  ]?»")


def fr_spacing(text):
    parts = re.split("(" + TAG.pattern + ")", text)
    out = []
    for i, p in enumerate(parts):
        if i % 2 == 0:
            p = FR_SPACED.sub(NBSP + r"\1", p)
            p = FR_BARE.sub(NBSP + r"\1", p)
            p = FR_OPEN.sub("«" + NBSP, p)
            p = FR_CLOSE.sub(NBSP + "»", p)
        out.append(p)
    return "".join(out)


def ja_font_bytes(text):
    """the JP font's text in Shift-JIS, or None when the font lacks a letter. Message tags and line
    breaks aren't letters: checked with the tags left out, as ja_game.txt is (tr.cpp's jaFont the same)"""
    text = fold_marks(text, True)
    if any(c not in JA_FONT for c in TAG.sub("", text)):
        return None
    return text.encode("cp932")


def ranges(chars):
    cps = sorted(set(ord(c) for c in chars if ord(c) > 0xFF))
    out = []
    for cp in cps:
        if out and out[-1][1] == cp - 1:
            out[-1][1] = cp
        else:
            out.append([cp, cp])
    return out


def generate():
    lines = ["// GENERATED by tools/port/gen_lang.py from port/assets/lang/*.txt. Do not edit.",
             "// {English, the translation (UTF-8), the same in the game's encoding or NULL}, sorted by the English.", ""]
    ja_chars = ""
    for code in LANGS:
        pairs = read(code)
        game_text = read("ja_game") if code == "ja" else {}
        for en, t in game_text.items():
            bad = "".join(sorted(set(c for c in TAG.sub("", t) if c not in JA_FONT)))  # (tags aren't drawn)
            if bad:
                sys.exit(f"gen_lang: ja_game.txt: {en!r}: the JP font has no {bad}")
            if en not in pairs:
                # (the table is by the ja files' English: without it the JP release shows the English)
                sys.exit(f"gen_lang: ja_game.txt: {en!r} has no translation in ja/: add it there too")
        ident = code.replace("-", "_")
        lines.append(f"static const TrEntry kTr_{ident}[] = {{")
        for en in sorted(pairs, key=lambda s: s.encode("utf-8")):
            tr = pairs[en]
            if code == "fr":
                tr = fr_spacing(tr)
            if code == "ja":
                # the JP font's text, or the page's when the font has all of it
                g = game_text.get(en, tr)
                game = ja_font_bytes(g)
            else:
                game = game_bytes(code, tr)
            lines.append("    {%s, %s, %s}," % (c_string(en.encode("utf-8")), c_string(tr.encode("utf-8")),
                                                c_string(game) if game is not None else "nullptr"))
            if code == "ja":
                ja_chars += tr
        if not pairs:
            lines.append("    {nullptr, nullptr, nullptr},")
        lines.append("};")
        lines.append(f"static const size_t kTrCount_{ident} = {len(pairs)};")
        if code != "ja":
            # its translations' letters past Latin-1, for the settings page's fonts (tr.cpp: merged from the
            # bundled Noto fonts, only when the menus are in this language)
            lines.append(f"static const ImWchar kTrGlyphs_{ident}[] = {{")
            for a, b in ranges("".join(pairs.values())):
                lines.append(f"    0x{a:04X}, 0x{b:04X},")
            lines.append("    0,")
            lines.append("};")
        lines.append("")
    lines.append("// the Japanese translations' characters (and the kana and punctuation around them), for the fonts")
    lines.append("static const ImWchar kTrJaGlyphs[] = {")
    rs = ranges(ja_chars + "日本語" + "".join(chr(c) for c in range(0x3000, 0x3100)) + "".join(chr(c) for c in range(0xFF00, 0xFF70)))
    for a, b in rs:
        lines.append(f"    0x{a:04X}, 0x{b:04X},")
    lines.append("    0,")
    lines.append("};")
    lines.append("")
    lines.append("// the JP release's font past ASCII (JA_FONT): {character, its Shift-JIS}, by character (language packs)")
    lines.append("static const TrJaFontChar kTrJaFontMap[] = {")
    for c in sorted(JA_FONT, key=ord):
        if ord(c) >= 0x80:
            b = c.encode("cp932")
            lines.append(f"    {{0x{ord(c):04X}, 0x{int.from_bytes(b, 'big'):04X}}},")
    lines.append("};")
    return "\n".join(lines) + "\n"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--out", help="the table to write (the build's generated/lang_tables_gen.inc)")
    a = ap.parse_args()
    text = generate()
    have = None
    if a.out and os.path.exists(a.out):
        with open(a.out, encoding="utf-8", newline="") as f:
            have = f.read()
    if a.check or not a.out:
        if have is not None and have != text:
            sys.exit(f"gen_lang: {a.out} is out of date: run tools/port/gen_lang.py --out {a.out}")
        print("gen_lang: every language file reads and checks (the table is made at build time)")
        return
    if have == text:
        return
    os.makedirs(os.path.dirname(os.path.abspath(a.out)), exist_ok=True)
    with open(a.out, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    print(f"gen_lang: wrote {a.out}")


if __name__ == "__main__":
    main()
