#!/usr/bin/env python3
"""A static check that every test pass row (tests/port/testpass/*.json) still tests something the code has: no game
run, no build. For each row (and each online player of it):

  log       each log_must regex can still be printed: some printf/log/format string in port/, src/, rels/ and libs/ (specifiers
            such as %d and %s loosened to "anything of that kind", adjacent literals joined, "a" + x + "b" and
            << chains joined by a wildcard) has a line that the regex can find something in (an intersection of
            the two, not a guess from words). A row's "[tag] " start may come from a helper that adds it: the
            rest is tried alone too. log_must_not regexes that nothing can print are "never fires" (a check
            that can't fail).
  label     each name a row navigates by: $TTYD_PAUSE_ROW / $TTYD_SETTINGS_TAB path parts, "row:", "orow:",
            "wrow:", "prow:", "arow:", "srow:" targets and "row=" / "orow=" / "wrow=" conditions ('_' a space),
            ui_click items: a string in the code or the English side of the lang files (an exact label, the
            label with "...", or a format string's line that makes it: "Chapter %d").
  key       each settings key (the row's "settings", "setting KEY V" lines, $TTYD_SET_<key>) is a string in the
            code (lab_<id>: an id in kLabs).
  env       each TTYD_* variable the row sets is read somewhere (a literal in port/, src/, extern/aurora or the
            harness; TTYD_SET_<x> through its prefix).
  file      the input script, user_files, user_gen scripts, "start" savestate ids, user_from rows and path-like
            env values exist; TTYD_MAP rooms are maps the game has.
  tab       press_until_tab / wait_tab / press_until_log names the input scripts know.

One line a finding: "<row>: <check>: <what is missing>  (nearest: <closest current string>)".

  python tools/port/testpass_lint.py --check                 every row; exit 1 on any finding
  python tools/port/testpass_lint.py --check --only 'moderun_*'
  python tools/port/testpass_lint.py --check --json out.json  the findings as JSON too
  python tools/port/testpass_lint.py --check --kinds log,label
"""
import argparse
import bisect
import collections
import difflib
import fnmatch
import glob
import json
import os
import re
import sys

try:
    import re._parser as sre_parse  # (3.11+)
    from re._constants import (ANY, ASSERT, ASSERT_NOT, AT, BRANCH, CATEGORY, GROUPREF, IN, LITERAL, MAX_REPEAT,
                               MIN_REPEAT, NEGATE, NOT_LITERAL, RANGE, SUBPATTERN, MAXREPEAT, CATEGORY_DIGIT,
                               CATEGORY_NOT_DIGIT, CATEGORY_SPACE, CATEGORY_NOT_SPACE, CATEGORY_WORD,
                               CATEGORY_NOT_WORD)
    try:
        from re._constants import POSSESSIVE_REPEAT, ATOMIC_GROUP
    except ImportError:
        POSSESSIVE_REPEAT = ATOMIC_GROUP = None
except ImportError:  # pragma: no cover
    import sre_parse
    from sre_constants import *  # noqa

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
ROWS = os.path.join(REPO, "tests", "port", "testpass")
SRC_EXT = (".c", ".cpp", ".cc", ".h", ".hpp", ".inc", ".m", ".mm")
STAR = "\x00"  # a wildcard joined between literals ("a" + x + "b")

# --- the code's strings -------------------------------------------------------------------------------------------

_LIT = re.compile(r'(?:u8|L|u|U)?"((?:[^"\\\n]|\\.)*)"', re.S)
_PRI = re.compile(r"^\s*(PRI([diouxX])(?:8|16|32|64|PTR|MAX|LEAST\d+|FAST\d+)|SCNd64|[A-Z_]*FMT[A-Z_]*)\s*$")
_JOIN = re.compile(r"^\s*(?:\+|<<)[^;{}\"]{0,100}?(?:\+|<<)\s*$")


def strip_comments(src):
    """comments blanked, strings and chars kept"""
    out, i, n = [], 0, len(src)
    while i < n:
        c = src[i]
        if c == '"' or c == "'":
            j = i + 1
            while j < n and src[j] != c and src[j] != "\n":
                j += 2 if src[j] == "\\" else 1
            out.append(src[i:j + 1])
            i = j + 1
        elif src.startswith("//", i):
            j = src.find("\n", i)
            i = n if j < 0 else j
        elif src.startswith("/*", i):
            j = src.find("*/", i + 2)
            out.append(" " * 0 + ("\n" * src.count("\n", i, n if j < 0 else j)))
            i = n if j < 0 else j + 2
        else:
            out.append(c)
            i += 1
    return "".join(out)


def unescape(s):
    def rep(m):
        e = m.group(1)
        simple = {"n": "\n", "t": "\t", "r": "\r", "0": "\0", "\\": "\\", '"': '"', "'": "'", "a": "\a",
                  "b": "\b", "f": "\f", "v": "\v", "?": "?", "e": "\x1b"}
        if e[0] == "x":
            try:
                return chr(int(e[1:], 16))
            except ValueError:
                return ""
        if e[0] in "01234567" and len(e) > 1:
            return chr(int(e, 8))
        if e[0] == "u" or e[0] == "U":
            try:
                return chr(int(e[1:], 16))
            except ValueError:
                return ""
        return simple.get(e, e)
    return re.sub(r"\\(x[0-9a-fA-F]{1,2}|u[0-9a-fA-F]{4}|U[0-9a-fA-F]{8}|[0-7]{1,3}|.)", rep, s, flags=re.S)


def file_literals(src):
    """the strings of one source file: [(whole string, its text joined with its neighbours)] (adjacent literals and
    PRI macros joined as the compiler does; "a" + x + "b" joined with a wildcard)"""
    src = strip_comments(src)
    toks = [(m.start(), m.end(), unescape(m.group(1))) for m in _LIT.finditer(src)]
    out = []
    cur = None
    for k, (a, b, text) in enumerate(toks):
        if cur is not None:
            gap = src[cur[1]:a]
            m = _PRI.match(gap)
            if gap.strip() == "":
                cur = [cur[0], b, cur[2] + text, cur[3] + text]
                continue
            if m:
                conv = m.group(2) or "d"
                cur = [cur[0], b, cur[2] + "%" + conv + text, cur[3] + "%" + conv + text]
                continue
            if _JOIN.match(gap):
                out.append(cur[2])  # (each piece is a string of its own too)
                cur = [cur[0], b, text, cur[3] + STAR + text]
                continue
            out.append(cur[2])
            if cur[3] != cur[2]:
                out.append(cur[3])
        cur = [a, b, text, text]
    if cur is not None:
        out.append(cur[2])
        if cur[3] != cur[2]:
            out.append(cur[3])
    return out


def lang_english(path):
    """the English lines of a lang file (each entry: English, then the translation, a blank line between)"""
    out = []
    try:
        lines = open(path, encoding="utf-8", errors="replace").read().splitlines()
    except OSError:
        return out
    block = []
    for ln in lines + [""]:
        if ln.strip() == "":
            if block:
                out.append(block[0])
            block = []
        elif not ln.startswith("#"):
            block.append(ln)
    return out


class Corpus:
    def __init__(self, roots, extra_roots=()):
        self.strings = set()       # every literal, whole
        self.lines = []            # [(format text of one line, origin)]
        self.harness = set()       # literals of the harness (env read there)
        seen_lines = set()
        files = []
        for root in roots:
            for dp, dn, fn in os.walk(os.path.join(REPO, root)):
                dn[:] = [d for d in dn if not d.startswith("build") and d not in (".git", "node_modules")]
                for f in fn:
                    if f.endswith(SRC_EXT) or f.endswith(".lua"):
                        files.append(os.path.join(dp, f))
        for path in files:
            try:
                src = open(path, encoding="utf-8", errors="replace").read()
            except OSError:
                continue
            rel = os.path.relpath(path, REPO).replace("\\", "/")
            for lit in file_literals(src):
                self.strings.add(lit.replace(STAR, ""))
                pieces = lit.split("\n")
                if pieces[-1]:
                    pieces[-1] += STAR  # (no newline at its end: the line may go on in the next print)
                for piece in pieces:
                    if piece and piece not in seen_lines and re.search(r"[A-Za-z]", piece):
                        seen_lines.add(piece)
                        self.lines.append((piece, rel))
        self.extra = set()
        for root in extra_roots:  # (Aurora's own strings: env names, a few log lines)
            base = os.path.join(REPO, root)
            for dp, dn, fn in os.walk(base):
                dn[:] = [d for d in dn if d not in (".git", "build", "third_party", "extern", "vendor")]
                for f in fn:
                    if f.endswith(SRC_EXT):
                        try:
                            src = open(os.path.join(dp, f), encoding="utf-8", errors="replace").read()
                        except OSError:
                            continue
                        for m in re.finditer(r'"(TTYD_[A-Z0-9_]+|\[[a-z_ -]+\][^"]*)"', src):
                            self.extra.add(m.group(1))
        for path in glob.glob(os.path.join(REPO, "port", "assets", "lang", "*", "*.txt")):
            if os.sep + "de" + os.sep in path:  # (every language holds the same English; one is enough)
                for e in lang_english(path):
                    self.strings.add(e)
        for path in glob.glob(os.path.join(REPO, "tools", "port", "*.py")) + \
                glob.glob(os.path.join(REPO, "tools", "port", "*.sh")) + \
                glob.glob(os.path.join(REPO, "tools", "*.sh")):
            try:
                self.harness.update(re.findall(r"TTYD_[A-Z0-9_]+", open(path, encoding="utf-8",
                                                                         errors="replace").read()))
            except OSError:
                pass
        self.lower = {}
        for s in self.strings:
            self.lower.setdefault(s.lower(), s)
        self.ttyd = {s for s in self.strings if re.fullmatch(r"TTYD_[A-Z0-9_]+", s)} | \
            {s for s in self.extra if s.startswith("TTYD_")}
        self.ttyd_prefixes = sorted(s for s in self.ttyd if s.endswith("_"))
        self.formats = [s for s in self.strings if "%" in s and len(s) < 200]
        # the lines by their "[tag]"
        self.tag_lines = collections.defaultdict(list)
        for i, (text, _) in enumerate(self.lines):
            m = re.match(r"\[([A-Za-z0-9_. -]+)\]", text)
            if m:
                self.tag_lines[m.group(1)].append(i)
        self.key_prefixes = tuple(s for s in self.strings if re.fullmatch(r"[a-z][a-z0-9_]{2,}_", s))
        # word index of the lines
        self.index = collections.defaultdict(list)
        for i, (text, _) in enumerate(self.lines):
            for w in set(re.findall(r"[A-Za-z][A-Za-z0-9_]{2,}", text.replace(STAR, " "))):
                self.index[w.lower()].append(i)
        self._fmt_re = {}
        self.sorted_strings = sorted(self.strings)

    def fmt_regex(self, s):
        r = self._fmt_re.get(s)
        if r is None:
            parts, i = [], 0
            for m in FMT_SPEC.finditer(s):
                parts.append(re.escape(s[i:m.start()]))
                parts.append("%" if m.group(0) == "%%" else ".*?")
                i = m.end()
            parts.append(re.escape(s[i:]))
            try:
                r = re.compile("".join(parts).replace(re.escape(STAR), ".*?"), re.S)
            except re.error:
                r = re.compile(re.escape(s))
            self._fmt_re[s] = r
        return r

    def has_label(self, name):
        """the label (or "<label>..." / any case / a format line that makes it) is a string of the code"""
        if not name:
            return True
        if name in self.strings or (name + "...") in self.strings or (name + "…") in self.strings:
            return True
        if name.lower() in self.lower:
            return True
        for s in self.formats:
            if s[:1] == "%" or s.startswith(name[:2]) or "%" in s[:len(name)]:
                if self.fmt_regex(s).fullmatch(name):
                    return True
        return False

    def nearest(self, name, pool=None, n=1):
        pool = pool if pool is not None else self.sorted_strings
        pool = [p for p in pool if 0.5 * len(name) <= len(p) <= 2 * len(name) + 8] if pool is self.sorted_strings \
            else pool
        got = difflib.get_close_matches(name, pool, n=n, cutoff=0.6)
        return got[0] if got else None


FMT_SPEC = re.compile(r"%(?:%|[-+ #0']*(?:\*|\d+)?(?:\.(?:\*|\d+))?(?:hh|h|ll|l|L|z|j|t|I64|I32|q)?"
                      r"[diouxXeEfFgGaAcsSpn])|\{(?::[^{}]*)?\}")


# --- regular expressions as automata ------------------------------------------------------------------------------

PRINTABLE = [chr(c) for c in range(32, 127)] + list("\téèàüöäñçß…’‘“”—–×·♪★")


class NFA:
    def __init__(self):
        self.eps = []   # state -> [state]
        self.edges = []  # state -> [(pred, state)]

    def new(self):
        self.eps.append([])
        self.edges.append([])
        return len(self.eps) - 1


def pred_has(pred, ch):
    kind = pred[0]
    if kind == "lit":
        return ch == pred[1] or (pred[2] and ch.lower() == pred[1].lower())
    if kind == "not":
        return ch != pred[1]
    if kind == "any":
        return ch != "\n" or pred[1]
    if kind == "in":
        neg, items, icase = pred[1], pred[2], pred[3]
        hit = False
        for op, av in items:
            if op == LITERAL:
                hit = ch == chr(av) or (icase and ch.lower() == chr(av).lower())
            elif op == RANGE:
                hit = av[0] <= ord(ch) <= av[1] or (icase and (av[0] <= ord(ch.lower()) <= av[1] or
                                                               av[0] <= ord(ch.upper()) <= av[1]))
            elif op == CATEGORY:
                hit = {CATEGORY_DIGIT: ch.isdigit(), CATEGORY_NOT_DIGIT: not ch.isdigit(),
                       CATEGORY_SPACE: ch.isspace(), CATEGORY_NOT_SPACE: not ch.isspace(),
                       CATEGORY_WORD: ch.isalnum() or ch == "_",
                       CATEGORY_NOT_WORD: not (ch.isalnum() or ch == "_")}.get(av, True)
            if hit:
                break
        return hit != neg
    if kind == "fmt":  # a format specifier's characters
        return ch in pred[1] if pred[1] is not None else ch != "\n"
    return True


def pred_chars(pred):
    if pred[0] == "lit":
        return [pred[1]]
    return None


def preds_meet(p, q):
    a = pred_chars(p)
    if a is not None:
        return any(pred_has(q, c) for c in a)
    b = pred_chars(q)
    if b is not None:
        return any(pred_has(p, c) for c in b)
    cands = PRINTABLE
    if p[0] == "in":
        cands = cands + [chr(av) for op, av in p[2] if op == LITERAL]
    return any(pred_has(p, c) and pred_has(q, c) for c in cands)


class TooHard(Exception):
    pass


def build(nfa, items, start, flags, depth=0):
    """the parsed items from state start; returns the end state"""
    if depth > 60:
        raise TooHard()
    cur = start
    icase = bool(flags & re.I)
    dotall = bool(flags & re.S)
    for op, av in items:
        if op == LITERAL:
            nxt = nfa.new()
            nfa.edges[cur].append((("lit", chr(av), icase), nxt))
            cur = nxt
        elif op == NOT_LITERAL:
            nxt = nfa.new()
            nfa.edges[cur].append((("not", chr(av)), nxt))
            cur = nxt
        elif op == ANY:
            nxt = nfa.new()
            nfa.edges[cur].append((("any", dotall), nxt))
            cur = nxt
        elif op == IN:
            neg = bool(av) and av[0][0] == NEGATE
            nxt = nfa.new()
            nfa.edges[cur].append((("in", neg, [x for x in av if x[0] != NEGATE], icase), nxt))
            cur = nxt
        elif op in (MAX_REPEAT, MIN_REPEAT) or (POSSESSIVE_REPEAT is not None and op == POSSESSIVE_REPEAT):
            lo, hi, sub = av
            if lo > 20:
                lo = 20
            for _ in range(lo):
                cur = build(nfa, sub, cur, flags, depth + 1)
            if hi == MAXREPEAT or hi - lo > 8:
                loop = nfa.new()
                nfa.eps[cur].append(loop)
                end = build(nfa, sub, loop, flags, depth + 1)
                nfa.eps[end].append(loop)
                after = nfa.new()
                nfa.eps[loop].append(after)
                cur = after
            else:
                after = nfa.new()
                for _ in range(hi - lo):
                    nfa.eps[cur].append(after)
                    cur = build(nfa, sub, cur, flags, depth + 1)
                nfa.eps[cur].append(after)
                cur = after
        elif op == SUBPATTERN:
            sub = av[-1]
            add = av[1] if len(av) == 4 else 0
            cur = build(nfa, sub, cur, flags | (add or 0), depth + 1)
        elif ATOMIC_GROUP is not None and op == ATOMIC_GROUP:
            cur = build(nfa, av, cur, flags, depth + 1)
        elif op == BRANCH:
            after = nfa.new()
            for alt in av[1]:
                end = build(nfa, alt, cur, flags, depth + 1)
                nfa.eps[end].append(after)
            cur = after
        elif op in (AT, ASSERT, ASSERT_NOT):
            pass  # (anchors and look-arounds: loosened away)
        elif op == GROUPREF:
            loop = nfa.new()
            nfa.eps[cur].append(loop)
            nfa.edges[loop].append((("any", False), loop))
            cur = loop
        else:
            raise TooHard()
    return cur


def regex_nfa(rx):
    p = sre_parse.parse(rx)
    nfa = NFA()
    s = nfa.new()
    pre_flags = p.state.flags if hasattr(p, "state") else 0
    e = build(nfa, list(p), s, pre_flags)
    return nfa, s, e


def format_elems(text):
    """a line of a format string as [("lit", ch) | ("star", chars or None)]"""
    out, i = [], 0
    for m in FMT_SPEC.finditer(text):
        out += [("c", ch) for ch in text[i:m.start()]]
        spec = m.group(0)
        i = m.end()
        if spec == "%%":
            out.append(("c", "%"))
            continue
        conv = spec[-1]
        if conv in "diu":
            out.append(("star", set("-+ 0123456789")))
        elif conv in "xXop":
            out.append(("star", set(" 0123456789abcdefABCDEFx")))
        elif conv in "eEfFgGaA":
            out.append(("star", set("-+ 0123456789.eEinfaINFA")))
        elif conv == "c":
            out.append(("one", None))
        else:
            out.append(("star", None))
    out += [("c", ch) for ch in text[i:]]
    res = []
    for kind, v in out:
        if kind == "c" and v == STAR:
            res.append(("star", None))
        else:
            res.append((kind, v))
    return res


def closure(nfa, states):
    st = list(states)
    seen = set(st)
    while st:
        s = st.pop()
        for t in nfa.eps[s]:
            if t not in seen:
                seen.add(t)
                st.append(t)
    return seen


def can_print(nfa, start, end, elems, need=1, budget=20000):
    """some line the format makes has a part the regex matches, with at least `need` of the regex's characters met
    by the format's own text (not all of it inside a %s): a walk of (regex state, place in the format, own text
    met) from any place of the format (the regex searches) to the regex's end"""
    fpreds = []
    for kind, v in elems:
        if kind == "c":
            fpreds.append(("lit", v, False))
        elif kind == "one":
            fpreds.append(("any", False))
        else:
            fpreds.append(("fmt", v))
    n = len(elems)
    todo = []
    for i in range(n + 1):  # (the regex may start anywhere in the line)
        for s in closure(nfa, [start]):
            todo.append((s, i, 0))
    seen = set(todo)
    steps = 0
    while todo:
        s, i, k = todo.pop()
        if s == end and k >= need:
            return True
        steps += 1
        if steps > budget:
            return False
        nxt = []
        for t in nfa.eps[s]:
            nxt.append((t, i, k))
        if i < n and elems[i][0] == "star":
            nxt.append((s, i + 1, k))  # (the specifier prints nothing more)
        if i < n:
            fp = fpreds[i]
            for pred, t in nfa.edges[s]:
                if preds_meet(pred, fp):
                    if elems[i][0] == "star":
                        nxt.append((t, i, k))      # (more of the specifier)
                        nxt.append((t, i + 1, k))
                    else:
                        nxt.append((t, i + 1, min(need, k + 1)))
        for x in nxt:
            if x not in seen:
                seen.add(x)
                todo.append(x)
    return False


def own_need(runs):
    """how much of the regex's fixed text the format line must have as its own (not inside a %s): six in ten of
    its longest run, at most 10 (a "[rogue] %s" line is no proof of "[rogue] floor 1: battle 19, ")"""
    if not runs:
        return 1
    return max(1, min(10, (6 * max(len(r) for r in runs) + 9) // 10))


def strict(elems):
    """the line with its %s taking no ':', '(', ')', '[' or ']' (a name, not a piece of the line's own frame)"""
    return [("star", STRICT_S) if kind == "star" and v is None else (kind, v) for kind, v in elems]


STRICT_S = set(c for c in PRINTABLE if c not in ":()[]")


def drifted(runs, text):
    """a run of the regex's fixed text that the format line has in two pieces with something put between ("turns"
    ... ": back to" with "%s (par %d)" between them): the regex matched only through a %s taking the second piece,
    the row written before the format changed. The piece pair, or None"""
    plain = FMT_SPEC.sub("", text).replace(STAR, "")
    for r in runs:
        if len(r) < 8 or r in plain:
            continue
        for j in range(4, len(r) - 4):
            p = r[:j]
            at = plain.find(p)
            if at < 0:
                continue
            rest = r[j:]
            k = len(rest)
            while k >= 5:
                at2 = plain.find(rest[:k], at + len(p) + 1)
                if at2 >= 0:
                    return (p, rest[:k])
                k -= 1
    return None


def literal_runs(items, flags=0):
    """the runs of literal text every match has, in order (a broken run where anything else comes)"""
    runs, cur = [], ""
    for op, av in items:
        if op == LITERAL:
            cur += chr(av)
            continue
        if op == SUBPATTERN:
            sub = literal_runs(av[-1])
            if len(sub) == 1 and all(o == LITERAL for o, _ in av[-1]):
                cur += sub[0]
                continue
            runs.append(cur)
            runs += sub
            cur = ""
            continue
        if op in (MAX_REPEAT, MIN_REPEAT) and av[0] >= 1:
            runs.append(cur)
            runs += literal_runs(av[2])
            cur = ""
            continue
        if op in (AT, ASSERT, ASSERT_NOT):
            continue
        runs.append(cur)
        cur = ""
    runs.append(cur)
    return [r for r in runs if r]


def literalize(rx):
    """a regex as plain text, for the nearest-match search"""
    try:
        return "…".join(literal_runs(list(sre_parse.parse(rx))))
    except Exception:
        return re.sub(r"\\(.)", r"\1", rx)


class LogCheck:
    def __init__(self, corpus):
        self.c = corpus
        self.cache = {}
        self.elems = {}

    def _elems(self, i):
        e = self.elems.get(i)
        if e is None:
            e = self.elems[i] = format_elems(self.c.lines[i][0])
        return e

    def candidates(self, rx_items):
        runs = literal_runs(rx_items)
        words = []
        for r in runs:
            for w in re.findall(r"[A-Za-z][A-Za-z0-9_]{2,}", r):
                words.append(w.lower())
        words = list(dict.fromkeys(words))
        idx = self.c.index
        words.sort(key=lambda w: len(idx.get(w, ())))
        cand = collections.Counter()
        for w in words:
            for i in idx.get(w, ()):
                cand[i] += 1
        out = [i for i, _ in cand.most_common(600)]
        # (and every line of its "[tag] ": one whose words are mostly under %s, "[pause] row '%s': %s")
        tag = re.match(r"\[([A-Za-z0-9_. -]+)\]", runs[0]) if runs else None
        if tag:
            seen = set(out)
            out += [i for i in self.c.tag_lines.get(tag.group(1), [])[:600] if i not in seen]
        return out, words, runs

    def piece_printable(self, piece):
        """a piece of fixed text some line prints (its own text, not a %s's)"""
        key = ("piece", piece)
        if key in self.cache:
            return self.cache[key]
        rx = re.escape(piece)
        ok = False
        try:
            items = list(sre_parse.parse(rx))
            nfa, s, e = regex_nfa(rx)
            cand, words, runs = self.candidates(items)
            need = min(len(piece), 10)
            ok = any(can_print(nfa, s, e, self._elems(i), need) for i in cand)
        except (TooHard, re.error, RecursionError):
            ok = False
        self.cache[key] = ok
        return ok

    def pieces_printable(self, runs):
        """the regex's fixed text in pieces (split at ": ", ", " and the like), most of it printed somewhere: a line
        made of several strings (a helper's "[pixl] %s: %s" with its message from another): none missing outright"""
        runs = list(runs)
        tag = re.match(r"\[([A-Za-z0-9_. -]+)\]\s*", runs[0]) if runs else None
        if tag and (tag.group(1) in self.c.tag_lines or "[" + tag.group(1) + "]" in self.c.strings or
                    any(s.startswith("[" + tag.group(1) + "]") for s in self.c.extra)):
            runs[0] = runs[0][tag.end():]  # (the tag is a helper's: "[pixl] %s: " + the message)
        pieces = [p.strip() for r in runs for p in re.split(r"[:,;]\s+|\s+\(|\)\s+|'", r)]
        pieces = [p for p in pieces if len(p) >= 5 and re.search(r"[A-Za-z]{3}", p)]
        if not pieces:
            return False
        got = sum(len(p) for p in pieces if self.piece_printable(p))
        return got >= 0.6 * sum(len(p) for p in pieces)

    script = ()

    def script_has(self, rx):
        """the regex is met by a line of the row's own input script (the log echoes each step: "hold b 3")"""
        try:
            c = re.compile(rx)
        except re.error:
            return False
        return any(c.search(ln) for ln in self.script)

    def check(self, rx):
        """(True, where) | (False, nearest line or None) | (None, why: not checked)"""
        if self.script and self.script_has(rx):
            return (True, "the row's own script")
        if "\\n" in rx or "[\\s\\S]" in rx or "(?s)" in rx:
            return self._check(rx)  # (its parts are cached; the whole depends on the row's script)
        if rx in self.cache:
            return self.cache[rx]
        res = self._check(rx)
        self.cache[rx] = res
        return res

    def _check(self, rx):
        if "\\n" in rx or "[\\s\\S]" in rx or "(?s)" in rx:
            # (a check over several lines: each line's part checked alone)
            seps = [r"\[\\s\\S\][*+]\??", r"\\n"] + ([r"\.\*\??"] if "(?s)" in rx else [])
            for part in re.split("|".join(seps), rx.replace("(?s)", "")):
                part = part.strip()
                while part.startswith(")") or part.startswith("|"):
                    part = part[1:]
                while part.endswith("(") or part.endswith("|"):
                    part = part[:-1]
                if not re.search(r"[A-Za-z]{3}", part):
                    continue
                try:
                    re.compile(part)
                except re.error:
                    continue  # (a group split open: its words are checked in the whole's other parts)
                if self.script and self.script_has(part):
                    continue
                if part == rx or "\\n" in part or "[\\s\\S]" in part:
                    continue  # (not split further: its other parts are checked)
                ok, where = self.check(part)
                if ok is False:
                    return (False, where)
            return (True, "pieces")
        try:
            items = list(sre_parse.parse(rx))
            nfa, s, e = regex_nfa(rx)
        except (TooHard, re.error, RecursionError):
            return (None, "too complex to check")
        cand, words, runs = self.candidates(items)
        if not words:
            return (None, "no fixed words")
        need = own_need(runs)
        drift = None
        for i in cand:
            if can_print(nfa, s, e, self._elems(i), need):
                d = None
                if not can_print(nfa, s, e, strict(self._elems(i)), need):
                    d = drifted(runs, self.c.lines[i][0])
                if d is None:
                    return (True, self.c.lines[i][1])
                drift = drift or (self.c.lines[i][0] + "  [drifted: " + repr(d[0]) + " ... " + repr(d[1]) + "]")
        # a "[tag] " the helper that prints the line adds
        m = re.match(r"^\^?\\\[([a-z0-9_. \\-]+)\\\]\s?(.*)$", rx, re.S)
        if m and m.group(2):
            rest = m.group(2).lstrip(" ")
            if rest.startswith("\\ "):
                rest = rest[2:]
            try:
                items2 = list(sre_parse.parse(rest))
                nfa2, s2, e2 = regex_nfa(rest)
                cand2, words2, runs2 = self.candidates(items2)
                need2 = own_need(runs2)
            except (TooHard, re.error, RecursionError):
                cand2, words2 = [], []
            if words2:
                for i in cand2:
                    text = self.c.lines[i][0]
                    if text.startswith("[") or not re.search(r"[A-Za-z]{3}", re.sub(FMT_SPEC, "", text)):
                        continue
                    if can_print(nfa2, s2, e2, self._elems(i), need2):
                        return (True, self.c.lines[i][1] + " (tag added by its helper)")
        # extern/aurora's lines (a "[tag] ..." literal there)
        for t in self.c.extra:
            if t.startswith("[") and can_print(nfa, s, e, format_elems(t), need):
                return (True, "extern/aurora")
        if drift:
            return (False, drift)
        if self.pieces_printable(runs):
            return (True, "in pieces (a line of several strings)")
        # nearest: among the candidates that share the most words
        plain = literalize(rx)
        best, score = None, 0.0
        for i in cand[:1500]:
            t = self.c.lines[i][0]
            r = difflib.SequenceMatcher(None, plain, t).ratio()
            if r > score:
                best, score = t, r
        return (False, best if score >= 0.45 else None)


# --- rows ---------------------------------------------------------------------------------------------------------

PAUSE_TABS = {"settings", "modes", "wardrobe", "online"}
WAIT_TABS = PAUSE_TABS | {"journal", "badges"}
LOG_ENTRIES = {"map", "stars", "badges", "recipes", "tattle", "photos", "stats", "tracker", "pm64", "quests", "recap",
               "scrapbook", "cards", "notes", "progress", "records"}
LABEL_PREFIX = re.compile(r'(?<![A-Za-z])(row|orow|wrow|prow|arow|srow)([:=])("[^"]*"|\S+)')


def script_lines(t):
    inp = t.get("input")
    if inp is None:
        return [], None
    if isinstance(inp, list):
        return [str(x) for x in inp], None
    path = os.path.join(REPO, inp)
    try:
        return open(path, encoding="utf-8").read().splitlines(), inp
    except OSError:
        return [], inp


def label_of(raw):
    v = raw.strip('"')
    v = v.replace("_", " ")
    return v.strip()


def kinds_of(row):
    """each game of a row: (who, the game's dict, its merged env, its merged settings)"""
    players = (row.get("online") or {}).get("players") or []
    out = []
    if players:
        for i, pl in enumerate(players):
            env = dict(row.get("env") or {}, **(pl.get("env") or {}))
            sets = dict(row.get("settings") or {}, **(pl.get("settings") or {}))
            out.append((f"player {pl.get('role', i)}", pl, env, sets))
        out.append(("", {"log_must": row.get("log_must", []), "log_must_not": row.get("log_must_not", []),
                         "input": row.get("input")}, row.get("env") or {}, row.get("settings") or {}))
    else:
        out.append(("", row, row.get("env") or {}, row.get("settings") or {}))
    return out


def lab_ids():
    try:
        src = open(os.path.join(REPO, "port", "settings", "settings_layout.cpp"), encoding="utf-8").read()
    except OSError:
        return set()
    return set(re.findall(r'^\s*(?:FEATURE|LAB|TAG|EXPERIMENTAL)\("([a-z0-9_]+)"', src, re.M))


def known_rooms(corpus):
    rooms = set()
    try:
        d = json.load(open(os.path.join(REPO, "tests", "port", "remake_score", "rooms.json"), encoding="utf-8"))
        rooms |= {r["room"] for r in d.get("rooms", [])}
    except (OSError, ValueError, KeyError):
        pass
    rooms |= {s for s in corpus.strings if re.fullmatch(r"[a-z]{3}_[0-9a-z]{2,3}(_[a-z])?", s)}
    for v in ("G8ME01",):
        d = os.path.join(REPO, "orig", v, "files", "map")
        if os.path.isdir(d):
            rooms |= {os.path.splitext(f)[0] for f in os.listdir(d)}
    return rooms


def catalog_ids():
    try:
        d = json.load(open(os.path.join(REPO, "tests", "port", "savestates", "catalog.json"), encoding="utf-8"))
    except (OSError, ValueError):
        return None
    st = d.get("states")
    if isinstance(st, dict):
        return set(st)
    if isinstance(st, list):
        return {x.get("id") for x in st if isinstance(x, dict)}
    return None


def exists_rel(p):
    p = p.split(">")[0]
    if any(x in p for x in ("{run}", "{out}", "{data_root}", "{tree}", "{testmods}", "{pm64rom}", "{spmdisc}",
                            "{remakedir}", "{iso}")):
        return True
    p = p.replace("{version}", "us").replace("{repo}/", "").replace("{repo}", "")
    if os.path.isabs(p):
        return True  # (a tester's own place)
    return os.path.exists(os.path.join(REPO, p)) or bool(glob.glob(os.path.join(REPO, p)))


def lint(rows, corpus, kinds):
    logc = LogCheck(corpus)
    labs = lab_ids()
    rooms = known_rooms(corpus)
    cat = catalog_ids()
    names = {os.path.splitext(os.path.basename(f))[0] for f in glob.glob(os.path.join(ROWS, "*.json"))} | \
        {os.path.splitext(os.path.basename(f))[0] for f in glob.glob(os.path.join(ROWS, "*.toml"))}
    label_cache = {}
    findings = []

    def add(row, kind, what, nearest=None, who=""):
        findings.append({"row": row, "kind": kind, "what": what + (f" ({who})" if who else ""),
                         "nearest": nearest})

    def label_ok(v):
        if v not in label_cache:
            label_cache[v] = corpus.has_label(v)
        return label_cache[v]

    def check_label(name, v, where, who):
        if not v or v.isdigit() or v in ("last", "Back", "book:left", "book:right"):
            return
        if not label_ok(v):
            add(name, "label", f"{where} \"{v}\" is no label in the code", corpus.nearest(v), who)

    for path in rows:
        name = os.path.splitext(os.path.basename(path))[0]
        try:
            row = json.load(open(path, encoding="utf-8"))
        except (OSError, ValueError) as e:
            add(name, "file", f"does not parse: {e}")
            continue
        for who, g, env, sets in kinds_of(row):
            lines, script_path = script_lines(g)
            if "file" in kinds and script_path and not lines and not exists_rel(script_path):
                add(name, "file", f"input script {script_path} is not there", None, who)
            # --- log
            logc.script = [ln.split("#")[0].strip() for ln in lines if ln.strip()]
            if "log" in kinds and not (g.get("tree") or row.get("tree")):
                for rx in g.get("log_must", []) or []:
                    ok, where = logc.check(rx)
                    if ok is False:
                        add(name, "log", f"log_must /{rx}/ is printed nowhere", where, who)
                for rx in g.get("log_must_not", []) or []:
                    ok, where = logc.check(rx)
                    if ok is False:
                        add(name, "log-not", f"log_must_not /{rx}/ is printed nowhere (never fires)", where, who)
            # --- env
            if "env" in kinds and not (g.get("tree") or row.get("tree")):  # (another tree: an old build's reads)
                for k, v in env.items():
                    if not k.startswith("TTYD_") or v is None:
                        continue
                    if k in corpus.ttyd or k in corpus.harness:
                        pass
                    elif any(k.startswith(p) for p in corpus.ttyd_prefixes):
                        pass
                    else:
                        add(name, "env", f"{k} is read nowhere", corpus.nearest(k, sorted(corpus.ttyd)), who)
            # --- settings keys
            if "key" in kinds:
                keys = [(k, "settings") for k in sets]
                keys += [(k[len("TTYD_SET_"):], "TTYD_SET_") for k in env if k.startswith("TTYD_SET_")]
                for ln in lines:
                    w = ln.split("#")[0].split()
                    if len(w) >= 2 and w[0] == "setting":
                        keys.append((w[1], "setting line"))
                for k, where in keys:
                    if k in corpus.strings or (k.startswith("lab_") and k[4:] in labs):
                        continue
                    if k.startswith(corpus.key_prefixes) or corpus.has_label(k):
                        continue  # (a key made from a prefix or a format: "mode_on_" + id, "partner_skin_%d")
                    add(name, "key", f"{where} key {k} is no setting", corpus.nearest(k), who)
            # --- labels
            if "label" in kinds:
                for var in ("TTYD_PAUSE_ROW", "TTYD_SETTINGS_TAB", "TTYD_RESTART_SET"):
                    v = env.get(var)
                    if not v:
                        continue
                    v = str(v)
                    if var == "TTYD_RESTART_SET":
                        m = re.search(r"TTYD_PAUSE_ROW=([^;]*)", v)
                        if not m:
                            continue
                        v = m.group(1)
                    for path_ in v.split("|"):
                        for part in path_.split("/"):
                            check_label(name, part.strip(), var, who)
                for ln in lines:
                    body = ln.split("#")[0]
                    w = body.split()
                    if not w:
                        continue
                    if w[0] == "ui_click" and len(w) > 1:
                        pass  # (ui_click ids are the page's own button ids, not labels)
                    for m in LABEL_PREFIX.finditer(body):
                        kind_, sep, raw = m.groups()
                        if kind_ == "srow" and (raw.isdigit() or raw == "last"):
                            continue
                        if kind_ == "arow":
                            continue  # (the Adventure setup's tiles by id)
                        check_label(name, label_of(raw), f"{kind_}{sep}", who)
            # --- tabs
            if "tab" in kinds:
                for ln in lines:
                    w = ln.split("#")[0].split()
                    if len(w) >= 3 and w[0] == "press_until_tab" and not w[2].isdigit() and w[2] not in PAUSE_TABS:
                        add(name, "tab", f"press_until_tab {w[2]} is no tab name ({', '.join(sorted(PAUSE_TABS))})",
                            None, who)
                    if len(w) >= 2 and w[0] == "wait_tab" and not w[1].isdigit() and w[1] not in WAIT_TABS:
                        add(name, "tab", f"wait_tab {w[1]} is no tab name", None, who)
                    if len(w) >= 3 and w[0] == "press_until_log" and not w[2].isdigit() and w[2] not in LOG_ENTRIES:
                        add(name, "tab", f"press_until_log {w[2]} is no Journal entry", None, who)
                    for m in re.finditer(r"\btab[:=](\S+)", ln.split("#")[0]):
                        t = m.group(1)
                        if not t.isdigit() and t not in WAIT_TABS:
                            add(name, "tab", f"tab {t} is no tab name", None, who)
            # --- files
            if "file" in kinds:
                for k, v in env.items():
                    if isinstance(v, str) and re.match(r"^(tests|tools|port|docs)/[\w./-]+$", v) and \
                            not exists_rel(v):
                        add(name, "file", f"{k}={v} is not there", None, who)
                m_ = str(env.get("TTYD_MAP") or "")
                for room in [x for x in m_.split(",")[:1] if x]:
                    if rooms and room not in rooms and not room.startswith("{"):
                        add(name, "file", f"TTYD_MAP {room} is no map", corpus.nearest(room, sorted(rooms)), who)
                for f in g.get("user_files", []) or []:
                    if not exists_rel(str(f)):
                        add(name, "file", f"user_files {f} is not there", None, who)
                for gen in g.get("user_gen", []) or []:
                    sc = gen.get("script") if isinstance(gen, dict) else None
                    if sc and not exists_rel(sc):
                        add(name, "file", f"user_gen script {sc} is not there", None, who)
        if "file" in kinds:
            st = row.get("start")
            first = next((ln.split() for ln in (row.get("input") if isinstance(row.get("input"), list) else [])
                          if ln.strip() and not ln.lstrip().startswith("#")), [])
            if not st and len(first) == 2 and first[0] == "start":
                st = first[1]
            if st and cat is not None and st not in cat:
                add(name, "file", f"start {st} is no savestate in the catalog", None)
            for k in ("user_from", "texpack_from"):
                if row.get(k) and row[k] not in names:
                    add(name, "file", f"{k} {row[k]} is no row")
            same = row.get("log_same_as")
            if isinstance(same, dict) and same.get("scenario") and same["scenario"] not in names:
                add(name, "file", f"log_same_as {same['scenario']} is no row")
    return findings


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--check", action="store_true", help="exit 1 on any finding")
    ap.add_argument("--only", default="*", help="a glob on the rows' names")
    ap.add_argument("--kinds", default="log,log-not,label,key,env,file,tab")
    ap.add_argument("--json", help="the findings written here too")
    ap.add_argument("--no-not", action="store_true", help="leave out the log_must_not findings (never fires)")
    a = ap.parse_args()
    kinds = set(a.kinds.split(","))
    rows = sorted(p for p in glob.glob(os.path.join(ROWS, "*.json"))
                  if fnmatch.fnmatch(os.path.splitext(os.path.basename(p))[0], a.only))
    corpus = Corpus(["port", "src", "rels", "libs", "include", "examples", "tools/mod_sdk", "tests/port/testpass"], extra_roots=["extern/aurora/lib", "extern/aurora/include"])
    found = lint(rows, corpus, kinds)
    if a.no_not:
        found = [f for f in found if f["kind"] != "log-not"]
    for f in found:
        near = f"  (nearest: {f['nearest']!r})" if f.get("nearest") else ""
        print(f"{f['row']}: {f['kind']}: {f['what']}{near}")
    by = collections.Counter(f["kind"] for f in found)
    print(f"testpass_lint: {len(rows)} rows, {len(found)} findings, {len({f['row'] for f in found})} rows" +
          ("".join(f"; {k} {n}" for k, n in sorted(by.items()))), file=sys.stderr)
    if a.json:
        with open(a.json, "w", encoding="utf-8") as fh:
            json.dump(found, fh, indent=1)
    return 1 if (a.check and found) else 0


if __name__ == "__main__":
    sys.exit(main())
