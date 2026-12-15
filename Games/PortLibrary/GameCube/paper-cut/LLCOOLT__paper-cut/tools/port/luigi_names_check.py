#!/usr/bin/env python3
"""Self-check for Luigi's partners' names (spec sec. 2.4): each language's typed name must be in that disc's own text,
the talk line the friend's NPC says (`luigi_npc_0N` in gor_00/01/03/04) or the Luigi book (`msg_luigi_book*` in
global). It catches a typo in a typed name and a release that renames someone. Patty is ours (no disc text): skipped.

usage:
  luigi_names_check.py [DEST] [--iso DISC.iso ...] [--lang-dir port/assets/lang]
    DEST   (a testpass row's user_gen passes it first) a file the report is also written to
    --iso  the discs to check; none: every orig/G8M{E,J,P}01/*.iso under the repo
    --lang-dir  also warn where a name is missing from a language's own table (port/assets/lang/<code>.txt)
Prints one line per (disc, language, friend), then "luigi_names: ok N/N" and exits 0, or "luigi_names: FAIL ..." and 1.
"""
import argparse
import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, HERE)
from gcdisc import Disc  # noqa: E402

# The typed names (the spec's table), per language, in friend order Blooey, Jerry, Torque, Hayzee, Screamy.
NAMES = {
    "en": ["Blooey", "Jerry", "Torque", "Hayzee", "Screamy"],
    "ja": ["キック", "チェリー", "トルク", "ラクガン", "ス・クリーミ"],
    "de": ["Gloom", "Kra-wumm", "Schraub", "Susella", "Creepy"],
    "fr": ["Episseiche", "Boberise", "Clédouze", "Pétulant", "Sue Crème"],
    "it": ["Calamaboh", "Gina", "Bricolo", "Gladiola", "Fiordilatte"],
    "es": ["Sepi", "Cerebomb", "Bríccolo", "Margaplácida", "Cremosillo"],
}
FRIENDS = ["Blooey", "Jerry", "Torque", "Hayzee", "Screamy"]
# the friend's own talk line: luigi_npc_0N (N) in this map's text. Blooey has 01 (first) and 06 (sooty), both gor_01.
TALK = [("gor_01", "luigi_npc_01"), ("gor_03", "luigi_npc_02"), ("gor_01", "luigi_npc_03"),
        ("gor_00", "luigi_npc_04"), ("gor_04", "luigi_npc_05")]
# lang dir name in the repo
LANGCODE = {"en": "en", "ja": "ja", "de": "de", "fr": "fr", "it": "it", "es": "es"}
# release -> [(language, disc text folder)]
FOLDERS = {
    "G8ME01": [("en", "msg/US/")],
    "G8MJ01": [("ja", "msg/")],
    "G8MP01": [("en", "msg/US/"), ("de", "msg/DE/"), ("fr", "msg/FR/"), ("it", "msg/IT/"), ("es", "msg/SP/")],
}


def decode(b, lang):
    if lang == "ja":
        return b.decode("shift_jis", "replace")
    try:
        return b.decode("utf-8")
    except UnicodeDecodeError:
        return b.decode("cp1252", "replace")


def plain(s):
    """a line's words as the player reads them: no control tags, no line breaks, no spaces"""
    s = re.sub(r"<[^>]*>", "", s)
    s = s.replace("\u3000", "").replace("\u30fb", "\u30fb")
    return re.sub(r"\s+", "", s)


def entry(text, key):
    """the text of one message: from its key to the next key line (a name at the start of a line)"""
    m = re.search(r"(?m)^(?:<k>\s*)?" + re.escape(key) + r"\b", text)
    if not m:
        m = re.search(re.escape(key) + r"\b", text)
    if not m:
        return None
    rest = text[m.end():]
    n = re.search(r"(?m)^(?:<k>\s*)?[a-z][a-z0-9_]*_\d\d\b|<k>\s*luigi_npc_\d\d", rest)
    return rest[:n.start()] if n else rest


def check_disc(iso, lang_dir, out):
    d = Disc(iso)
    ok = bad = 0
    for lang, folder in FOLDERS.get(d.game_id, []):
        texts = {}

        def get(name):
            if name not in texts:
                try:
                    texts[name] = decode(d.read(folder + name + ".txt"), lang)
                except Exception:
                    texts[name] = ""
            return texts[name]

        book = " ".join(plain(m) for m in re.findall(r"msg_luigi_book\d*_txt\d+[^\n]*(?:\n(?!msg_)[^\n]*)*", get("global")))
        for i, friend in enumerate(FRIENDS):
            name = NAMES[lang][i]
            mp, key = TALK[i]
            talk = entry(get(mp), key)
            want = plain(name)
            where = None
            if talk is not None and want in plain(talk):
                where = f"{mp} {key}"
            elif want in plain(get("global")):
                where = "global (the Luigi book)"
            if where:
                ok += 1
                out.append(f"luigi_names: {d.game_id} {lang} {friend} = {name}: in {where}")
            else:
                bad += 1
                out.append(f"luigi_names: FAIL {d.game_id} {lang} {friend} = {name}: not in {mp} {key} or the book")
            if lang_dir:
                p = os.path.join(lang_dir, LANGCODE[lang] + ".txt")
                if lang != "en" and os.path.isfile(p) and name not in open(p, encoding="utf-8", errors="replace").read():
                    out.append(f"luigi_names: warn {lang} table has no row for {name} ({friend})")
    return ok, bad


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("dest", nargs="?")
    ap.add_argument("--iso", action="append")
    ap.add_argument("--lang-dir")
    a = ap.parse_args()
    isos = a.iso or sorted(glob.glob(os.path.join(REPO, "orig", "G8M*01", "*.iso")))
    if not isos:
        print("luigi_names: FAIL no disc found")
        return 1
    out = []
    ok = bad = 0
    for iso in isos:
        o, b = check_disc(iso, a.lang_dir, out)
        ok, bad = ok + o, bad + b
    out.append(f"luigi_names: ok {ok}/{ok + bad}" if not bad else f"luigi_names: FAIL {bad} of {ok + bad}")
    text = "\n".join(out) + "\n"
    sys.stdout.reconfigure(encoding="utf-8")
    sys.stdout.write(text)
    if a.dest:
        os.makedirs(os.path.dirname(os.path.abspath(a.dest)), exist_ok=True)
        open(a.dest, "w", encoding="utf-8", newline="\n").write(text)
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
