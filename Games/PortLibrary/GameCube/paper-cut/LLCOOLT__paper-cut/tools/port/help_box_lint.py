#!/usr/bin/env python3
"""Paper Cut's own help texts in the game's help boxes: every line inside its box, every language.

A help box draws its text as it is: the game's font never wraps, so a line with no line breaks of its own ran off
the box's edge (a tester, 11-24: the Party tab's Rainbow Flutter, "Flutter in an enemy's face. It may ge"). The
boxes now rewrap a line that runs past them (port/include/port/large_text.h portHelpBoxWrap and win_root.c
portHelpLarge: the text's own breaks joined, broken again at the box's room with the font's widths); this measures
every such text the way the box will show it - the release's own font from the disc (msg_pages.py's), the box's
room, the rewrap - and fails on what still can't fit:

  menu     the Start menu's help box (win_root.c winMsgDisp) and the lists' (winmgr.c winMgrHelpDraw): a line
           past 460 is rewrapped at 430; two lines a page, paged with the C-stick. Fails: a word wider than the box.
  battle   the battle menu's help window (battle_menu_disp.c DrawMenuHelpWin, 400 wide at 0.8: 450 of the font's
           room): a line past 470, or a third line (drawn under the window), is rewrapped at 450, or wider (squeezed
           to no less than 0.8) to keep two lines. Fails: more than two lines, a line squeezed past 0.8, or past the
           window's line buffer (127 bytes a line; the rest is dropped).

The texts (English from the sources, each translation from port/assets/lang):
  - the Pixls' moves (pixl_*_pc.c PixlMoveDef: menu + battle), the duo moves (duo_pc.c) and the Bros. attacks
    (bros_attacks_pc.c): as written;
  - the Pixls' Party tab help (spm_pixl_party_pc.c kHelp, after "Joins with <partner>."): gameLayout, 30 columns;
  - the folded badges and dishes (battlex_pc.c) and Director's Cut's badges (directors_cut_aurora.c): their
    descriptions laid out at 30 columns (menu; a dish's battle too), Director's Cut's short menu lines as written.
Paper Mario 64's partners' moves and badges are the player's ROM's text (not in the repository): the boxes rewrap
them at run time the same way.

  python tools/port/help_box_lint.py [--before] [--lang en,de,...] [-v]
     --before: the boxes as they were before the rewrap (a line drawn as written), for comparison
  exit 0 all fit, 1 overflow (each listed), 2 no disc fonts found
"""
import argparse
import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import gen_lang  # noqa: E402
import msg_pages  # noqa: E402

ROOT = gen_lang.ROOT
COMMON = os.path.join(ROOT, "port", "src", "common")
AURORA = os.path.join(ROOT, "port", "src", "aurora")

MENU_OVER, MENU_ROOM = 460.0, 430.0  # win_root.c portHelpLarge at 100 %; winmgr.c WINMGR_HELP_ROOM
BATTLE_OVER, BATTLE_ROOM, BATTLE_WIDE = 470.0, 450.0, 562.0  # battle_menu_disp.c DrawMenuHelpWin
BATTLE_LINES, BATTLE_BYTES = 2, 0x7F  # (the window's line buffer: 0x30 bytes before 11-24)
ICON_W = 32.0  # an <icon ...> or a {button} (win_root.c portHelpOver)
EXACT = msg_pages.EXACT
APPROX = msg_pages.APPROX

LIT = r'"(?:[^"\\\n]|\\.)*"'
LITS = r'(?:%s\s*)+' % LIT
COMMENT = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)


def joined(lits):
    return "".join(msg_pages.c_unescape(x[1:-1]) for x in re.findall(LIT, lits))


def source(path):
    src = open(path, encoding="utf-8", errors="replace").read()
    return COMMENT.sub(lambda m: re.sub(r"[^\n]", " ", m.group(0)), src)


def where(path, src, at):
    return "%s:%d" % (os.path.relpath(path, ROOT).replace("\\", "/"), src.count("\n", 0, at) + 1)


def texts():
    """[(english, layout, boxes, where)]: layout 'raw' (as written), 'cols' (gameLayout 30), 'pixl' (the Party
    tab's: after its "Joins with" line, 30 columns)"""
    out = []
    # {"tag", "Name", "Description..."}: a move's (Pixls, duo moves, Bros. attacks)
    row3 = re.compile(r'\{\s*"([a-z][a-z0-9_]*)"\s*,\s*(%s)\s*,\s*(%s)' % (LIT, LITS))
    files = sorted(glob.glob(os.path.join(COMMON, "pixl_*_pc.c"))) + [os.path.join(COMMON, "duo_pc.c"),
                                                                      os.path.join(COMMON, "bros_attacks_pc.c")]
    for path in files:
        src = source(path)
        for m in row3.finditer(src):
            desc = joined(m.group(3))
            if " " in desc and len(desc) >= 12:
                out.append((desc, "raw", ("menu", "battle"), where(path, src, m.start())))
    # the folded badges and dishes: {"Name", "Description", {...} or ITEM_...}
    path = os.path.join(COMMON, "battlex_pc.c")
    src = source(path)
    for table, boxes in (("kBadgeSet", ("menu",)), ("kDishes", ("menu", "battle"))):  # (a dish: the battle's Items)
        m = re.search(r"\b%s\[[^\]]*\]\s*=\s*\{" % table, src)
        end = src.find("\n};", m.end())
        for r in re.finditer(r'\{\s*(%s)\s*,\s*(%s)\s*,' % (LIT, LITS), src[m.end():end]):
            out.append((joined(r.group(2)), "cols", boxes, where(path, src, m.end() + r.start())))
    # Director's Cut: {ITEM_X, n, "key", "Name", "Text", "Menu", coins}
    path = os.path.join(AURORA, "directors_cut_aurora.c")
    src = source(path)
    for r in re.finditer(r'\{\s*ITEM_\w+\s*,\s*[^,]+,\s*"\w+"\s*,\s*%s\s*,\s*(%s)\s*,\s*(%s)\s*,' % (LIT, LITS, LITS),
                         src):
        out.append((joined(r.group(1)), "cols", ("menu",), where(path, src, r.start())))  # (badges: not in battle)
        out.append((joined(r.group(2)), "raw", ("menu",), where(path, src, r.start())))
    # the Pixls' Party tab help
    path = os.path.join(COMMON, "spm_pixl_party_pc.c")
    src = source(path)
    m = re.search(r"\bkHelp\[PORT_SPM_PIXLS\]\s*=\s*\{", src)
    end = src.find("\n};", m.end())
    for r in re.finditer(LITS, src[m.end():end]):
        out.append((joined(r.group(0)), "pixl", ("menu",), where(path, src, m.end() + r.start())))
    return out


# --- measured as the boxes draw it ------------------------------------------------------------------------------

TAG = re.compile(r"<[^<>]*>|\{[A-Za-z0-9_+]+\}")


def width(line, letter_w):
    w, i = 0.0, 0
    for m in TAG.finditer(line):
        w += sum(letter_w(c) for c in line[i:m.start()])
        if m.group(0).startswith(("<icon", "{")):
            w += ICON_W
        i = m.end()
    return w + sum(letter_w(c) for c in line[i:])


def wrap(text, room, letter_w):
    """the box's rewrap (large_text_pc.c portLargeTextWrap): the text's own breaks joined, broken between words
    (Japanese between any two letters) so no line is wider than room; a word longer than a line stays whole"""
    flat = []
    for k, c in enumerate(text):
        if c != "\n":
            flat.append(c)
        elif flat and flat[-1] != " " and k + 1 < len(text) and not msg_pages.is_cjk(text[k + 1]):
            flat.append(" ")
    flat = "".join(flat)
    # tokens: a word with its tags, or one Japanese letter (each followed by its gap)
    tokens = re.findall(r"(?:<[^<>]*>|\{[A-Za-z0-9_+]+\}|[^\s<{　-鿿＀-￯])+\s*|"
                        r"[　-鿿＀-￯]\s*|[<{]\s*", flat)
    lines, line = [], ""
    for t in tokens:
        if line and width((line + t).rstrip(), letter_w) > room:
            lines.append(line.rstrip())
            line = t.lstrip()
        else:
            line += t
    if line.strip():
        lines.append(line.rstrip())
    return lines or [""]


def shown(text, layout, code):
    """the text as the game gets it (before the box)"""
    text = msg_pages.fill_formats(text)
    if layout == "cols" and "\n" not in text:
        return msg_pages.game_layout(text, 30, 0)
    if layout == "pixl":
        # (its first line, in the menu language; the JP release keeps its own lines after it)
        line = "Joins with Goombella, as Tiptron does."
        if code == "ja_game":
            return line + "\n" + text
        return msg_pages.game_layout(line + " " + text, 30, 0)
    return text


def check(text, box, letter_w, byte_len, before):
    """'' fits, else why"""
    lines = text.split("\n")
    widths = [width(l, letter_w) for l in lines]
    if box == "menu":
        if max(widths) <= MENU_OVER:
            return ""
        if before:
            return "a line %.0f px (the box %.0f)" % (max(widths), MENU_OVER)
        laid = wrap(text, MENU_ROOM, letter_w)
        widest = max(width(l, letter_w) for l in laid)
        return "" if widest <= MENU_OVER else "a word %.0f px (the box %.0f)" % (widest, MENU_OVER)
    # battle
    plain = [TAG.sub("", l) for l in lines]
    if not before and (max(widths) > BATTLE_OVER or len([l for l in lines if l.strip()]) > BATTLE_LINES):
        laid = wrap(text, BATTLE_ROOM, letter_w)
        if len(laid) > BATTLE_LINES:
            wide = wrap(text, BATTLE_WIDE, letter_w)
            if len(wide) <= BATTLE_LINES:
                laid = wide
        lines = laid
        widths = [width(l, letter_w) for l in lines]
        plain = [TAG.sub("", l) for l in lines]
    why = []
    if len([l for l in lines if l.strip()]) > BATTLE_LINES:
        why.append("%d lines (the window %d)" % (len(lines), BATTLE_LINES))
    if max(widths) > BATTLE_WIDE:
        why.append("a line %.0f px (squeezed under 0.8 past %.0f)" % (max(widths), BATTLE_WIDE))
    most = 0x2F if before else BATTLE_BYTES
    if max(byte_len(l) for l in plain) > most:
        why.append("a line of %d bytes (the window's %d)" % (max(byte_len(l) for l in plain), most))
    return "; ".join(why)


def byte_len_of(code):
    if code in ("ja", "ja_game"):
        return lambda s: len(s.encode("cp932", errors="replace"))
    if code in gen_lang.EXT_LANGS:
        return lambda s: len(s.encode("utf-8"))
    return lambda s: len(s.encode("latin-1", errors="replace"))


def run(fonts, langs=None, before=False, verbose=False):
    eu = fonts.get("eu", fonts["us"])
    widths = {"latin": [msg_pages.latin_width(fonts["us"]), msg_pages.latin_width(eu)],
              "jp": [msg_pages.jp_width(fonts["jp"])]}
    codes = ["en"] + [c for c in EXACT[1:] + APPROX if c != "en"]
    if langs:
        codes = [c for c in codes if c in langs]
    tables = {}
    for code in codes:
        if code != "en":
            try:
                tables[code] = gen_lang.read(code)
            except SystemExit as e:
                print(f"help_box_lint: {code}: {e}")
                tables[code] = {}
    items = texts()
    summary, report, failed = [], [], 0
    for code in codes:
        kind = "jp" if code in ("ja", "ja_game") else "latin"
        blen = byte_len_of(code)
        checked = bad = 0
        for en, layout, boxes, at in items:
            text = en if code == "en" else tables[code].get(en)
            if text is None:
                continue
            text = shown(msg_pages.game_form(code, text), layout, code)
            checked += 1
            whys = []
            for box in boxes:
                for w in widths[kind]:
                    why = check(text, box, w, blen, before)
                    if why:
                        whys.append(f"{box}: {why}")
                        break
            if whys:
                bad += 1
                report.append(f"  {code}: {at}: {en[:60]!r}: " + "; ".join(whys))
                if verbose:
                    report.append("      " + text.replace("\n", "\n      "))
        exact = code not in APPROX
        if exact:
            failed += bad
        summary.append(f"help_box_lint: {code:8} {checked:4} texts, {bad:3} overflow"
                       f"{'' if exact else ' (approximate font: not failed)'}")
    return summary, report, failed


def problems():
    """testpass.py lint: the overflowing help texts in the exactly measured languages; none without the fonts"""
    fonts = msg_pages.find_fonts()
    if fonts is None:
        return []
    _, report, failed = run(fonts, EXACT)
    return report if failed else []


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--iso-dir", help="the discs (default <repo>/orig, then the main checkout's)")
    ap.add_argument("--lang", help="comma-separated codes (default: all)")
    ap.add_argument("--before", action="store_true", help="the boxes without the rewrap (as before 11-24)")
    ap.add_argument("-v", "--verbose", action="store_true", help="each overflow's text as shown")
    a = ap.parse_args()
    fonts = msg_pages.find_fonts(a.iso_dir)
    if fonts is None:
        print("help_box_lint: no disc fonts (orig/G8ME01 and orig/G8MJ01: --iso-dir)")
        return 2
    summary, report, failed = run(fonts, a.lang.split(",") if a.lang else None, a.before, a.verbose)
    for line in summary + report:
        print(line)
    print(f"help_box_lint: {'FAILED: ' + str(failed) + ' overflowing' if failed else 'every help text fits'}"
          f"{' (before the rewrap)' if a.before else ''}")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
