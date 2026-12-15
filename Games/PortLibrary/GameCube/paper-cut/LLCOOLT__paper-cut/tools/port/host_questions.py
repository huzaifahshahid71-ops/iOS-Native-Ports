#!/usr/bin/env python3
"""The modes' hosts in the world (world_entrances_aurora.c): each host's question, the bubble's last page with the
choice under it, fits the bubble's three lines in every language.

A host's speech is laid out by battlex_aurora.c's gameLayout (30 columns, three lines a page, the third two
columns short for the key mark; a Japanese, Chinese or Korean letter two columns); when it takes more than one
page, setLaidOut starts its last sentence, the question, on a page of its own so the choice shows the whole
question. A question of four lines is paged again inside itself and the choice showed only its end ("master?",
J1 must64t world_mode_dungeon_master). This lays out every host line with a question in port/assets/lang's
world-entrances.txt and world-hosts-060.txt (English and each translation, ja_game's own line breaks aside) as
the game does and lists every question over three lines.

  python tools/port/host_questions.py      exit 1 on a question over three lines
"""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
LANG = os.path.join(os.path.dirname(os.path.dirname(HERE)), "port", "assets", "lang")
FILES = ("world-entrances.txt", "world-hosts-060.txt")
COLS, STAR, PAGE = 30, 2, 3
# (as setLaidOut: '.', '!' or '?' and a space, or a full-width ！ ？ 。 with text after it)
END = re.compile(r"(?:[.!?] (?=\S)|[！？。](?=.))")


def width(s):
    return sum(2 if ord(c) >= 0x2E80 else 1 for c in s)


def lines(text):
    """gameLayout's lines of text on one page (a spaced text breaks between words, an unspaced one anywhere)"""
    spaced = " " in text.strip()
    out, cur, w = [], "", 0
    for t in (text.split() if spaced else list(text)):
        tw = width(t)
        lim = COLS - STAR if len(out) + 1 >= PAGE else COLS
        gap = 1 if spaced and cur else 0
        if cur and w + gap + tw > lim:
            out.append(cur)
            cur, w = t, tw
        else:
            cur += (" " if gap else "") + t
            w += gap + tw
    if cur:
        out.append(cur)
    return out


def question(text):
    """the page the choice shows: the whole speech if it fits one page, else its last sentence (with a '?')"""
    if len(lines(text)) <= PAGE:
        return text
    last = None
    for m in END.finditer(text):
        last = m.end()
    q = text[last:].lstrip() if last is not None else text
    return q if ("?" in q or "？" in q) else None  # (no question to keep whole: setLaidOut leaves it as it came)


def pairs(path):
    """(English, translation) of a language file: blocks of two lines, '#' lines aside"""
    if not os.path.exists(path):
        return []
    out = []
    with open(path, encoding="utf-8") as f:
        for block in f.read().split("\n\n"):
            b = [x for x in block.strip().split("\n") if x and not x.startswith("#")]
            if len(b) >= 2:
                out.append((b[0], b[1]))
    return out


def problems():
    bad = []
    seen = set()
    for lang in sorted(os.listdir(LANG)):
        if lang == "ja_game" or not os.path.isdir(os.path.join(LANG, lang)):
            continue  # (the JP release's own lines carry their own line breaks)
        for f in FILES:
            for en, tr in pairs(os.path.join(LANG, lang, f)):
                if "?" not in en:
                    continue
                for who, t in (("en", en), (lang, tr)):
                    if (who, t) in seen or (who != "en" and t == en):
                        continue
                    seen.add((who, t))
                    q = question(t)
                    if q is None:
                        continue  # (a speech whose last sentence is a statement, with a "?" earlier: the choice sits
                                  # under its last page as under any other speech, nothing clipped)
                    n = len(lines(q))
                    if n > PAGE:
                        bad.append("%s %s: a question of %d lines: %s" % (who, f, n, q))
    return bad


def main():
    bad = problems()
    for b in bad:
        print(b)
    print("host_questions: %d question(s) over three lines" % len(bad))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
