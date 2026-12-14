#!/usr/bin/env python3
"""Paper Cut's own text in the game's message windows: no page holds more lines than the window shows.

The game's font never wraps and a message window shows three lines a page (src/driver/msgdrv.c; Large text's
portMsgLarge: 34 + 2 * 32 of the window's 100); a fourth line runs off the bottom of the bubble and can't be read
(a player's report: the Paper Mario 64 enemies' Tattles, all in one box). Paper Cut's speech and Tattles are laid
out by battlex_aurora.c's gameLayout (30 columns, pages of three lines, a key wait and a page turn after each) or
written with their own line and page breaks; this measures every such text the way the game draws it - the
release's own font from the disc (its WID1 advances, msgAnalize's letter spacing), the bubble's width, its line
and page breaks - and fails on a page of more than three lines or a line wider than the bubble.

What it reads:
  - every English text in port/assets/lang/*.txt and */*.txt with a message window's stop (<k>, <p>, <o>) and
    every translation of it, in each language (en; de, fr, es, it, nl, pt-br in the US and EU fonts; ja and
    ja_game in the JP release's font; ru, pl, ko, zh-hans in the bundled font, measured approximately and
    reported, not failed);
  - every such string literal in port/src (adjacent literals joined) that no language file has.
A text laid out by the code (no line break of its own) is put through gameLayout first, as the game gets it.
Texts that place their own text (<pos>, <select>, <kanban>, ...: large_text_pc.c's portLargeTextMsgFits) are
skipped, as the window's own rules apply there.

The game itself has a safety net (msgdrv.c portMsgPageGuard: a page of Paper Cut's text that would overflow is
split where it overflows, logged as "[msg pages]"); this is the build-time check that the texts never need it.
Paper Mario 64's own text (the player's ROM: Tattles, boss lines) isn't in the repository: the game checks it
at run time ($TTYD_MSG_PAGES_CHECK=1, "[msg pages] check:" lines).

  python tools/port/msg_pages.py [--iso-dir DIR] [--lang en,de,...] [-v]
  exit 0 all fit, 1 overflow (each listed), 2 no disc fonts found
"""
import argparse
import glob
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import gen_lang  # noqa: E402
import gcdisc  # noqa: E402

ROOT = gen_lang.ROOT
PAGE_LINES = 3  # a speech window's lines a page (msgdrv.c portMsgLarge at 100 %)
ROOM = 470.0  # the bubble's text width: 560 less the text's left 62 and the border (msgdrv.c portMsgPageGuard)
COLS, SPEECH_LINES = 30, 3  # battlex_aurora.c gameLayout's SPEECH_COLS, SPEECH_LINES
STAR_COLS = 2
ICON_W = 40.0  # an <icon>'s advance (msgdrv.c portMsgIconWidth with no extra)
# a sample for a format's fill-ins: a name, a number
FILL = {"s": "Goombella", "d": "99", "i": "99", "u": "99", "x": "ff", "X": "FF", "c": "A"}
NO_FIT = {"pos", "wpos", "select", "scaleX", "center", "r", "small", "plate", "kanban", "diary", "housou", "clear",
          "anim", "paper"}
STOPS = re.compile(r"<(k|p|o)>")
EXACT = ["en", "de", "fr", "es", "it", "nl", "pt-br", "ja", "ja_game"]
APPROX = sorted(gen_lang.EXT_LANGS & set(gen_lang.LANGS))


# --- the game's fonts, from the discs ---------------------------------------------------------------------------

class Font:
    """a BFN (src/manager/fontmgr.c, include/manager/fontmgr.h): code -> glyph (MAP1), glyph -> advance (WID1)"""

    def __init__(self, data, charspace):
        self.charspace = charspace
        self.maps, self.wids = [], []
        self.replace = 0
        count = struct.unpack_from(">I", data, 0xC)[0]
        at = 0x20
        for _ in range(count):
            magic, size = data[at:at + 4], struct.unpack_from(">I", data, at + 4)[0]
            if magic == b"INF1":
                self.replace = struct.unpack_from(">H", data, at + 0x12)[0]
            elif magic == b"MAP1":
                mapping, first, last, n = struct.unpack_from(">HHHH", data, at + 8)
                table = struct.unpack_from(">%dH" % (size // 2 - 8), data, at + 0x10) if size > 0x10 else ()
                self.maps.append((mapping, first, last, n, table))
            elif magic == b"WID1":
                first, last = struct.unpack_from(">HH", data, at + 8)
                self.wids.append((first, last, data[at + 0xC:at + 0xC + 2 * (last - first + 1)]))
            at += size

    def glyph(self, code):
        """JUTFont_CodeToGlyph; None when no map has it (the replacement glyph is drawn)"""
        for mapping, first, last, n, table in self.maps:
            if first <= code <= last:
                if mapping == 0:
                    return code - first
                if mapping == 1:
                    lead, index = code >> 8, code & 0xFF
                    index -= 65 if index >= 0x80 else 64
                    return ((lead - 136) * 188 + index + 702) if n == 0 else ((lead - 136) * 188 + index - 94 + table[0])
                if mapping == 2:
                    return table[code - first]
                lo, hi = 0, n
                while hi >= lo:
                    mid = (lo + hi) // 2
                    if mid * 2 + 1 >= len(table):
                        break
                    if table[mid * 2] == code:
                        return table[mid * 2 + 1]
                    if code < table[mid * 2]:
                        hi = mid - 1
                    else:
                        lo = mid + 1
                return None
        return None

    def width(self, code):
        g = self.glyph(code)
        if g is None:
            g = self.replace
        for first, last, w in self.wids:
            if first <= g <= last:
                return w[2 * (g - first) + 1]
        return 0


def disc_file(iso_dir, game_id, name):
    """a file of the disc: the extracted folder's (<iso dir>/<id>/files/), else read from its image"""
    loose = os.path.join(iso_dir, game_id, "files", name)
    if os.path.exists(loose):
        return open(loose, "rb").read()
    for iso in sorted(glob.glob(os.path.join(iso_dir, game_id, "*.iso"))):
        try:
            return gcdisc.Disc(iso).read(name)
        except (KeyError, ValueError, OSError):
            continue
    return None


def load_fonts(iso_dir):
    fonts = {}
    for key, gid, name, space in [("us", "G8ME01", "f/papermarioset_US.bfn", 2), ("eu", "G8MP01",
                                                                                     "f/papermarioset_EU.bfn", 2),
                                  ("jp", "G8MJ01", "f/papermarioset_JPN.bfn", 4)]:
        data = None
        for g in [gid, "G8ME01", "G8MP01"]:  # (the US and EU discs carry every font)
            data = data or disc_file(iso_dir, g, name)
        if data is not None:
            fonts[key] = Font(data, space)
    return fonts


# --- the text as the game gets it --------------------------------------------------------------------------------

def is_cjk(c):
    return ord(c) >= 0x800  # (gameLayout's test: a UTF-8 lead byte 0xE0 and up)


def game_layout(text, cols=COLS, page_lines=SPEECH_LINES):
    """battlex_aurora.c gameLayout, letter for letter (on Python text: a letter is one column, a Japanese one
    two)"""
    out = []
    i, n = 0, len(text)
    line, lines, wait, prev_cjk, sep = 0, 1, 0, 0, 0
    spaced = "　" in text

    def brk(page):
        # (a line break right after a tag is the tag's own - msgAnalize skips it - so there it takes two)
        after_tag = bool(out) and out[-1].endswith(">")
        out.append(("\n" if after_tag else "") + ("\n<k>\n<p>\n" if page else "\n"))

    def line_cols():
        return cols - STAR_COLS if page_lines > 0 and lines >= page_lines else cols

    while i < n:
        c = text[i]
        if c in " \n":
            i += 1
            sep = sep if sep > 0 else 1
            continue
        if c == "　":
            i += 1
            sep = 2
            continue
        start = i
        if spaced and c != "<":
            width = 0
            while i < n and text[i] not in " \n<　":
                width += 2 if is_cjk(text[i]) else 1
                i += 1
            gap = sep if line > 0 else 0
            if width > line_cols():
                # (a word longer than a line: its letters as an unspaced text's, its space kept)
                if gap > 0 and line + gap < line_cols():
                    out.append("　" if gap == 2 else " ")
                    line += gap
                sep = 0
                i = start
        if spaced and c != "<" and i > start:
            if line > 0 and line + gap + width > line_cols():
                page = page_lines > 0 and lines >= page_lines
                brk(page)
                lines = 1 if page else lines + 1
                line = 0
            elif gap > 0:
                out.append("　" if gap == 2 else " ")
                line += gap
            out.append(text[start:i])
            line += width
            sep = 0
            continue
        if c == "<":
            end = text.find(">", i)
            tag = text[i:end + 1] if end >= 0 else text[i:]
            if tag == "<k>":
                wait = 1
            elif tag == "<p>":
                brk(True)
                wait, line, lines = 0, 0, 1
            else:
                out.append(tag)
            i += len(tag)
            continue
        if is_cjk(c):
            i += 1
            width = 2
        else:
            width = 0
            glued = False
            while True:
                s = i
                number, digits = True, 0
                while i < n and text[i] not in " \n<" and not is_cjk(text[i]):
                    digits += text[i].isdigit()
                    number = number and (text[i].isdigit() or text[i] in ",./")
                    width += 1
                    i += 1
                if (glued or i == s or not number or digits == 0 or i >= n or text[i] != " " or i + 1 >= n
                        or text[i + 1] < "A" or is_cjk(text[i + 1]) or text[i + 1] == "<"):
                    break
                glued = True
                i += 1
                width += 1
        cjk = is_cjk(text[start])
        gap = 1 if line > 0 and not cjk and not prev_cjk else 0
        if line > 0 and line + gap + width > line_cols():
            page = page_lines > 0 and lines >= page_lines
            brk(page)
            lines = 1 if page else lines + 1
            line = 0
        elif gap:
            out.append(" ")
            line += 1
        out.append(text[start:i])
        line += width
        prev_cjk = cjk
    if wait:
        out.append("\n<k>")
    return "".join(out)


def fill_formats(text):
    return gen_lang.PRINTF.sub(lambda m: "%" if m.group(1) == "%" else FILL.get(m.group(1)[-1], "99"), text)


def fits_tags(text):
    for m in re.finditer(r"<([^\s<>/][^\s<>]*)[^<>]*>", text):
        if m.group(1) in NO_FIT:
            return False
    return True


# --- measured as the game draws it -------------------------------------------------------------------------------

def measure(text, letter_w):
    """the pages' lines and widths as msgAnalize lays them out: [(lines, widest)] a page. A line break right after
    a tag is the tag's own (no line); <p> a new page; <icon ...> its 40; other tags no room"""
    pages = [[0.0]]
    i, n = 0, len(text)
    scale = 1.0
    while i < n:
        c = text[i]
        if c == "<" and text.find(">", i) > i:
            end = text.find(">", i)
            body = text[i + 1:end]
            name = body.split(" ")[0]
            if name == "p":
                pages.append([0.0])
            elif name == "icon":
                pages[-1][-1] += ICON_W * scale
            elif name == "scale":
                try:
                    scale = float(body.split(" ")[1])
                except (IndexError, ValueError):
                    pass
            elif name == "/scale":
                scale = 1.0
            i = end + 1
            if i < n and text[i] == "\n":
                i += 1
            continue
        if c == "\n":
            pages[-1].append(0.0)
            i += 1
            continue
        pages[-1][-1] += letter_w(c) * scale
        i += 1
    out = []
    for p in pages:
        # (a page's empty last lines show nothing: "...\n<k>\n<p>", its key wait on a line of its own)
        while len(p) > 1 and p[-1] == 0.0:
            p.pop()
        out.append((len(p), max(p)))
    return out


def latin_width(font):
    def w(c):
        if c == " ":
            c = " "
        try:
            code = c.encode("latin-1")[0]
        except UnicodeEncodeError:
            # (a letter the bundled font draws: a Cyrillic or Polish one about a Latin capital's 'N', a CJK one
            # about a full-width one)
            return 26.0 if ord(c) >= 0x2E80 else float(font.width(ord("N")) + font.charspace)
        return float(font.width(code) + font.charspace)
    return w


def jp_width(font):
    def w(c):
        if c.isascii() and not c.isdigit():
            return float(font.width(ord(c)) + 2)  # (msgAnalize: a single byte, + 2)
        try:
            b = c.encode("cp932")
        except UnicodeEncodeError:
            return 26.0
        if len(b) == 1:
            if c.isdigit():  # (the JP release draws its digits full-width: msgdrv.c portMsgLetterWidth)
                return float(font.width(0x821F + ord(c)) + 4)
            return float(font.width(b[0]) + 2)
        return float(font.width((b[0] << 8) | b[1]) + 4)
    return w


def game_form(code, text):
    """the text in the letters the font will draw: the Latin fonts' folds (gen_lang.py game_bytes), French's
    no-break spaces"""
    if code == "fr":
        text = gen_lang.fr_spacing(text)
    if code in ("ja", "ja_game") or code in gen_lang.EXT_LANGS:
        return text
    text = gen_lang.fold_marks(text, False)
    return "".join(gen_lang.LATIN_LACKS.get(c, gen_lang.LATIN_FOLD.get(c, c)) for c in text)


# --- the texts ---------------------------------------------------------------------------------------------------

LITERAL = re.compile(r'"((?:[^"\\\n]|\\.)*)"')
JOINED = re.compile(r'(?:"(?:[^"\\\n]|\\.)*"\s*)+')
COMMENT = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)


def c_unescape(s):
    return (s.replace('\\"', '"').replace("\\n", "\n").replace("\\t", "\t").replace("\\'", "'")
            .replace("\\\\", "\\"))


def source_texts():
    """{text: where} of every string literal in port/src with a message window's stop"""
    out = {}
    for path in glob.glob(os.path.join(ROOT, "port", "src", "**", "*.*"), recursive=True):
        if not path.endswith((".c", ".cpp", ".inc", ".h")):
            continue
        try:
            src = open(path, encoding="utf-8", errors="replace").read()
        except OSError:
            continue
        src = COMMENT.sub(lambda m: re.sub(r"[^\n]", " ", m.group(0)), src)
        for m in JOINED.finditer(src):
            text = "".join(c_unescape(x) for x in LITERAL.findall(m.group(0)))
            if STOPS.search(text) and len(STOPS.sub("", text)) > 12:
                line = src.count("\n", 0, m.start()) + 1
                out.setdefault(text, "%s:%d" % (os.path.relpath(path, ROOT).replace("\\", "/"), line))
    return out


def lang_texts(code):
    try:
        pairs = gen_lang.read(code)
    except SystemExit as e:
        print(f"msg_pages: {code}: {e}")
        return {}
    return {en: tr for en, tr in pairs.items() if STOPS.search(en)}


TITLE = re.compile(r"[^a-z<>\n]+$")  # a box's title line ("STAR HAVEN"): capitals, no tags


def shown_forms(code, en, text):
    """the text as the game gets it, each way the code may give it:
    - English with line breaks of its own: as written (a title line and its laid-out body, pm64_board_aurora.c's
      "%.*s\\n%s" with gameLayout(body, 30, 2), when its first line is a title);
    - else laid out by gameLayout (30 columns, three lines a page): the translation's own line breaks are spaces
      there; and the JP release's Japanese (ja_game) also as written, the callers that keep the JP font's own
      lines (pm64_npcs_aurora.c's jp() ? text : gameLayout(...))"""
    text = fill_formats(text)
    if "\n" in en:
        head, _, body = text.partition("\n")
        if en.count("\n") == 1 and TITLE.match(en.partition("\n")[0]) and "\n" not in body:
            return [head + "\n" + game_layout(body, COLS, 2)]
        return [text]
    forms = [game_layout(text)]
    if code == "ja_game" and "\n" in text:
        forms.append(text)
    return forms


def check_text(code, en, text, letter_w):
    """(fits, pages measured, the text as laid out): the worst of its forms"""
    for shown in shown_forms(code, en, text):
        pages = measure(shown, letter_w)
        if not all(lines <= PAGE_LINES and widest <= ROOM for lines, widest in pages):
            return False, pages, shown
    return True, pages, shown


def find_fonts(iso_dir=None):
    dirs = [iso_dir] if iso_dir else [os.path.join(ROOT, "orig"),
                                      os.path.join(os.path.dirname(ROOT), "ttyd-port", "orig")]
    for d in dirs:
        if d and os.path.isdir(d):
            fonts = load_fonts(d)
            if "us" in fonts and "jp" in fonts:
                return fonts
    return None


def run(fonts, langs=None, verbose=False):
    """(summary lines, overflow lines, overflowing texts in the exactly measured languages)"""
    eu = fonts.get("eu", fonts["us"])
    widths = {"latin": [latin_width(fonts["us"]), latin_width(eu)], "jp": [jp_width(fonts["jp"])]}
    summary = []

    codes = ["en"] + [c for c in EXACT[1:] + APPROX if c != "en"]
    if langs:
        codes = [c for c in codes if c in langs]
    en_texts = {}
    tables = {}
    for code in codes:
        if code == "en":
            continue
        tables[code] = lang_texts(code)
        for en in tables[code]:
            en_texts.setdefault(en, f"lang/{code}")
    sources = source_texts()
    for text, where in sources.items():
        en_texts.setdefault(text, where)

    failed = 0
    report = []
    for code in codes:
        texts = en_texts if code == "en" else tables.get(code, {})
        kind = "jp" if code in ("ja", "ja_game") else "latin"
        checked = bad = skipped = 0
        for en in sorted(texts):
            shown_text = en if code == "en" else texts[en]
            if not fits_tags(shown_text):
                skipped += 1
                continue
            checked += 1
            worst = None
            for w in widths[kind]:
                ok, pages, laid = check_text(code, en, game_form(code, shown_text), w)
                if not ok:
                    worst = (pages, laid)
                    break
            if worst is not None:
                bad += 1
                pages, laid = worst
                over = [f"page {k + 1}: {ln} lines, {wd:.0f} px" for k, (ln, wd) in enumerate(pages)
                        if ln > PAGE_LINES or wd > ROOM]
                where = en_texts.get(en, "")
                report.append(f"  {code}: {where}: {en[:70]!r}: " + "; ".join(over))
                if verbose:
                    report.append("      " + laid.replace("\n", "\n      "))
        exact = code not in APPROX
        if exact:
            failed += bad
        summary.append(f"msg_pages: {code:8} {checked:4} texts, {bad:3} overflow"
                       f"{'' if exact else ' (approximate font: not failed)'}"
                       f"{f', {skipped} placing their own text skipped' if skipped else ''}")
    return summary, report, failed


def problems():
    """testpass.py lint: the overflowing texts in the exactly measured languages; none without the discs' fonts"""
    fonts = find_fonts()
    if fonts is None:
        return []
    _, report, failed = run(fonts, EXACT)
    return report if failed else []


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--iso-dir", help="the discs (<dir>/<game id>/*.iso or files/; default <repo>/orig, then the "
                                      "main checkout's)")
    ap.add_argument("--lang", help="comma-separated codes (default: all)")
    ap.add_argument("-v", "--verbose", action="store_true", help="each overflow's text as laid out")
    a = ap.parse_args()
    fonts = find_fonts(a.iso_dir)
    if fonts is None:
        print("msg_pages: no disc fonts (orig/G8ME01 and orig/G8MJ01: --iso-dir)")
        return 2
    summary, report, failed = run(fonts, a.lang.split(",") if a.lang else None, a.verbose)
    for line in summary + report:
        print(line)
    print(f"msg_pages: {'FAILED: ' + str(failed) + ' overflowing' if failed else 'every page fits'} "
          f"({PAGE_LINES} lines a page, {ROOM:.0f} px a line)")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
