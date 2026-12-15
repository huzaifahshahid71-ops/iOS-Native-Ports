"""Online play's notes in every language: each refusal, failure and relay note the games can show is translated.

The connection's and the relay's notes are English in the code (online_ws_pc.c's setError, the notes
statesync_net_pc.c keeps in S.failed and S.refused, statesync.h's PORT_SYNC_ ones, the hub lobbies' in
hub_pc.c), shown through portOnlineNoteTr (port/include/port/online_social.h), which finds a note with a value
in it ("yours %s") by its pattern. This reads every such sentence from those files (a string literal, its
adjacent pieces joined, that reads as a sentence and isn't a log line's) and checks that each language's text
(port/assets/lang/<code>.txt and <code>/*.txt: de, es, fr, it, ja, ja_game) has it.

  python tools/port/online_notes.py            (exit 1 and the missing ones; testpass.py lint runs it too)
  python tools/port/online_notes.py --list     (every note found)
"""
import glob
import os
import re
import sys

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
FILES = ["port/src/common/online_ws_pc.c", "port/src/common/statesync_net_pc.c", "port/include/port/statesync.h",
         "port/src/common/hub_pc.c"]
LANGS = ["de", "es", "fr", "it", "ja", "ja_game"]
LITERAL = re.compile(r'"((?:[^"\\\n]|\\.)*)"')
LOGGING = re.compile(r"\b(ssLog|SDL_Log|printf|fprintf|snprintf\(\s*(?:line|text|path|url|buf|out|S\.refusedBuild|S\.ticket"
                     r"|S\.code)\b|hubLog|ssNetLog|portLog)\s*\(?")
# a sentence a player reads: a capital first, a space, its end a stop (or a value's closing)
SENTENCE = re.compile(r"^[A-Z][^\n]* [^\n]*[.!?)]$")
# the web build's JavaScript strings (EM_JS) and a few that never reach a player
SKIP_IF = ("EM_JS",)
# the tests' stand-in relay's own (never on a player's screen)
NOT_SHOWN = {"The test relay's connection failed while sending."}


def unescape(s):
    return s.replace('\\"', '"').replace("\\n", "\n").replace("\\\\", "\\")


def notes_of(path):
    """every sentence literal of the file (adjacent literals joined), outside log calls"""
    src = open(os.path.join(REPO, path), encoding="utf-8", errors="replace").read()
    src = re.sub(r"/\*.*?\*/", lambda m: re.sub(r"[^\n]", " ", m.group(0)), src, flags=re.S)  # (comments out, lines kept)
    src = re.sub(r"//[^\n]*", "", src)
    found = []
    pos = 0
    while True:
        m = LITERAL.search(src, pos)
        if not m:
            break
        parts, end = [m.group(1)], m.end()
        while True:
            n = re.match(r'\s*"((?:[^"\\\n]|\\.)*)"', src[end:])
            if not n:
                break
            parts.append(n.group(1))
            end += n.end()
        pos = end
        text = unescape("".join(parts))
        start = max(src.rfind(";", 0, m.start()), src.rfind("{", 0, m.start()), src.rfind("}", 0, m.start()))
        statement = src[start + 1:m.start()]
        if LOGGING.search(statement) or any(s in statement for s in SKIP_IF):
            continue
        line = src.count("\n", 0, m.start()) + 1
        if "EM_JS" in src[max(0, src.rfind("\n#", 0, m.start())):m.start()] and path.endswith("online_ws_pc.c") \
                and line < 110:
            continue  # (the browser's own JavaScript, before the C)
        if SENTENCE.match(text) and len(text) > 12 and text not in NOT_SHOWN:
            found.append((text, "%s:%d" % (path, line)))
    return found


def all_notes():
    seen = {}
    for f in FILES:
        if os.path.exists(os.path.join(REPO, f)):
            for text, where in notes_of(f):
                seen.setdefault(text, where)
    return seen


def lang_keys(code):
    """the English lines a language has (gen_lang.py's format: English, its translation, a blank line)"""
    keys = set()
    files = [os.path.join(REPO, "port", "assets", "lang", code + ".txt")]
    files += glob.glob(os.path.join(REPO, "port", "assets", "lang", code, "*.txt"))
    for path in files:
        if not os.path.exists(path):
            continue
        lines = [ln.rstrip("\n").rstrip("\r") for ln in open(path, encoding="utf-8")]
        lines = [ln for ln in lines if not ln.startswith("#")]
        i = 0
        while i < len(lines):
            if lines[i] == "":
                i += 1
                continue
            keys.add(lines[i].replace("\\n", "\n"))
            i += 2
    return keys


def problems():
    notes = all_notes()
    missing = []
    for code in LANGS:
        keys = lang_keys(code)
        for text, where in notes.items():
            if text not in keys:
                missing.append("%s: %s (%s)" % (code, text, where))
    if missing:
        return "%d online notes untranslated: %s" % (len(missing), "; ".join(missing[:6]) +
                                                      (" ..." if len(missing) > 6 else ""))
    return ""


def main():
    if "--list" in sys.argv[1:]:
        for text, where in sorted(all_notes().items(), key=lambda kv: kv[1]):
            print("%s\t%s" % (where, text))
        return 0
    if "--missing" in sys.argv[1:]:
        notes = all_notes()
        need = sorted({t for code in LANGS for t in notes if t not in lang_keys(code)})
        for t in need:
            print(t)
        return 0
    bad = problems()
    print("online_notes: " + (bad or "ok (%d notes, %d languages)" % (len(all_notes()), len(LANGS))))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
