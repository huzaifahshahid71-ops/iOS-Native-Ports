"""Step 2 of the PC/PS2 comparison: map PC functions to PS2 functions.

Inputs (made by ghidra_export.py, ps2_records.py, ps2_lines.py; see common.py):
    build/pc-compare/pc-raw/records.jsonl, ps2-records.jsonl, ps2-vtables.jsonl, ps2-lines.json,
    build/pc-recon/unpacked/vtables.tsv (PC RTTI vtables)
Outputs in build/pc-compare/:
    mapping.tsv        pc_addr ps2_addr ps2_name src_file method confidence score evidence
    unmatched_pc.tsv   pc_addr size category file_guess class_guess strings
    unmatched_ps2.tsv  ps2_addr size name src_file reason
    stats.txt          coverage per method, confidence and subsystem
    pc-classes.tsv     every PC function's category (game, eh-funclet, static-init, thunk, lib:*)

Method, in the order it runs (each later stage only adds pairs, it never overrides one):
    reviewed   force rows of tools/pccompare/overrides.tsv (pairs settled by the hand reviews in
               docs/development/pc-differences/); its forbid rows are refused by every stage
    sitable    the script-interface table: PC 0x7f1d20 entry n is the PS2 ScriptInterfaces[n]
    string     a string literal referenced by exactly one PC and one PS2 function
    line       a PC __FILE__/__LINE__ argument pair (debug `new`, asserts) whose line lies inside
               exactly one PS2 function's line range in that file (mdebug $LM labels)
    vtable     RTTI class vtables against the PS2 _ZTV vtables of the same class, slot by slot
               (GCC's D1/D0 destructor pair collapsed to MSVC's one slot), with local reorders
               resolved by similarity; votes from every class that shares the slot
    strset     strings shared by a few functions on each side, assigned by similarity
    callgraph  callee sequences of matched pairs aligned with each other (and unique unmatched
               callers of matched pairs)
    order      per-source-file sequence alignment between matched neighbours (both compilers emit
               a file's functions in source order)
    variant    GCC's extra constructor/destructor copies (C1/C2, D1/D2) attached to the PC
               function their sibling matched; PC folds them into one function
Each pair gets a score from `similarity()` (strings, floats, matched callees, size, line sites)
and a confidence band: high (two independent anchors, or one strong anchor with agreeing
evidence), medium (one anchor, no contradiction), low (propagated with weak evidence).

usage: python -I tools/pccompare/build_mapping.py
"""
import bisect
import collections
import math
import re
import sys

sys.path.insert(0, str(__import__("pathlib").Path(__file__).resolve().parent))
from common import (OUT, load_overrides, load_pc, load_pc_data_words, load_pc_si_table,  # noqa: E402
                    load_pc_vtables, load_ps2, load_ps2_data_words, load_ps2_si_table, load_ps2_vtables)

SIZE_SCALE = 0.77  # median PC/PS2 code size ratio measured on string-anchored pairs


# ----------------------------------------------------------------------------------------------
# PC function categories
# ----------------------------------------------------------------------------------------------
FIRST_PARTY_DIRS = ("engine/", "hitman3/", "common/", "audiolib/", "libraries/znet/", "./engine/",
                    "./hitman3/", "./common/")
ZLIB_STRINGS = ("invalid block type", "incorrect header check", "invalid distance", "inflate ",
                "deflate ", "need dictionary", "stream end", "incompatible version", "too many length")


def classify_pc(pc, pvt):
    """Return {addr: category}. Categories: game, eh-funclet, thunk, import, static-init,
    lib:jpeg, lib:zlib, lib:quazal, lib:d3dx-stub, unclassified."""
    fs = sorted(pc.values(), key=lambda f: f.addr)
    cat = {}
    quazal_classes = set()
    for name, addr, off, slots in pvt:
        if "@Quazal" in name or "Quazal@" in name:
            for s in slots:
                quazal_classes.add(s)
    marks = {}
    for f in fs:
        if f.kind != "code":
            cat[f.addr] = f.kind
            continue
        if f.size <= 40 and f.vcalls == [0x34] and len(f.globals) == 2 and not f.calls:
            # out-of-line geom type test, (GetTypeID() & T::m_Mask) == T::m_Id; GCC inlines it
            cat[f.addr] = "pc-helper:type-test"
            continue
        if f.addr >= 0x740000:
            cat[f.addr] = "static-init"  # MSVC dynamic initialisers ($E) and their atexit destructors
            continue
        if f.name.startswith(("jpeg_", "jinit_", "jcopy_", "jdiv_", "jround_", "jzero_")) or \
                f.name == "WriteJPEGToMemoryRGB":
            marks[f.addr] = "lib:jpeg"
        elif any(z in s for s in f.strings for z in ZLIB_STRINGS) or \
                any("1.2." in s and "Jean-loup" in s for s in f.strings):
            marks[f.addr] = "lib:zlib"
        elif f.addr in quazal_classes or any(re.fullmatch(r"[A-Za-z0-9_]+\.(?:cpp|h)", s) for s in f.strings) \
                or any("Quazal" in s for s in f.strings):
            marks[f.addr] = "lib:quazal"
        elif any(p.startswith(FIRST_PARTY_DIRS) for p in f.paths) or any(p.startswith(FIRST_PARTY_DIRS) for p, _ in f.sites):
            marks[f.addr] = "game"
    # fill runs between two marks of the same library
    order = [f for f in fs if f.kind == "code" and f.addr < 0x740000]
    last = None
    for i, f in enumerate(order):
        m = marks.get(f.addr)
        if m:
            if last is not None and marks[order[last].addr] == m and m.startswith("lib:"):
                for j in range(last + 1, i):
                    cat.setdefault(order[j].addr, m)
            last = i
            cat[f.addr] = m
    for f in order:
        cat.setdefault(f.addr, "unclassified")
        c = cat[f.addr]
        if c.startswith("lib:") and CRT_RANGE[0] <= f.addr < CRT_RANGE[1]:
            # the statically linked MSVC runtime helpers (_ftol2, __chkstk, __allshr, the eh
            # vector iterators, the CRT entry), which the Quazal run used to swallow
            cat[f.addr] = "lib:crt"
        elif c.startswith("lib:") and f.size <= 3:
            # a lone `ret` or `xor eax, eax; ret` that identical-code folding placed among the
            # library code: it stands for first-party functions too (0x5e0ef0, 0x6f7400)
            cat[f.addr] = "unclassified"
    return cat


CRT_RANGE = (0x727b00, 0x729000)


# ----------------------------------------------------------------------------------------------
# class names
# ----------------------------------------------------------------------------------------------
def itanium_tokens(sym):
    s = sym[4:] if sym.startswith("_ZTV") else sym
    out = []
    i = 0

    def source_name(i):
        j = i
        while j < len(s) and s[j].isdigit():
            j += 1
        n = int(s[i:j])
        return s[j:j + n], j + n

    while i < len(s):
        c = s[i]
        if c.isdigit():
            name, i = source_name(i)
            out.append(name)
        elif c == "L":
            # literal template argument: L <type> <value> E; the type may be a (nested) name
            i += 1
            if i < len(s) and s[i] == "N":
                depth = 1
                i += 1
                while i < len(s) and depth:
                    if s[i].isdigit():
                        _, i = source_name(i)
                    elif s[i] == "E":
                        depth -= 1
                        i += 1
                    else:
                        i += 1
            elif i < len(s) and s[i].isdigit():
                _, i = source_name(i)
            else:
                i += 1
            neg = i < len(s) and s[i] == "n"
            if neg:
                i += 1
            j = i
            while j < len(s) and s[j].isdigit():
                j += 1
            if j > i:
                out.append(("-" if neg else "") + str(int(s[i:j])))
            i = j + 1
        else:
            i += 1
    return tuple(out)


def msvc_number(enc):
    if enc and enc[0].isdigit():
        return int(enc[0]) + 1
    v = 0
    for ch in enc:
        if "A" <= ch <= "P":
            v = v * 16 + (ord(ch) - 65)
    return v


def msvc_tokens(name):
    m = re.match(r"\.\?A[VU](.*)@@$", name)
    s = m.group(1) if m else name
    out = []
    expect_type = False
    i = 0
    pieces = s.split("@")
    for piece in pieces:
        if piece == "":
            expect_type = True
            continue
        if piece.startswith("?$"):
            out.append(piece[2:])
            expect_type = True
            continue
        if piece.startswith("$0"):
            enc = piece[2:]
            if enc[:1].isdigit():
                out.append(str(int(enc[0]) + 1))
                piece = enc[1:]
                expect_type = True
                if not piece:
                    continue
            else:
                out.append(str(msvc_number(enc if enc else "A")))
                expect_type = True
                continue
        if expect_type:
            m2 = re.match(r"^(?:[PQAB][AB])*(?:W4|[VU])(\?\$)?(.*)$", piece)
            if m2:
                piece = m2.group(2)
                if m2.group(1):
                    out.append(piece)
                    expect_type = True
                    continue
            elif re.fullmatch(r"[A-Z_]{1,2}|\d", piece):
                expect_type = True
                continue
            elif re.match(r"^[A-Z_]{1,2}\d?$", piece):
                continue
            # a builtin code glued to the next argument, e.g. 'H' then '$0..' are separate pieces
            m3 = re.match(r"^[DEFGHIJKMN_]+(\$0.*)$", piece)
            if m3:
                enc = m3.group(1)[2:]
                out.append(str(msvc_number(enc if enc else "A")))
                continue
        if re.fullmatch(r"\d", piece):
            continue
        if re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", piece):
            out.append(piece)
        expect_type = False
    return tuple(out)


def class_key(tokens):
    return tuple(sorted(tokens))


def ps2_class(name):
    """Class part of a PS2 display name 'A::B::method' -> 'A::B'."""
    base = re.sub(r"<[^<>]*>", "", re.sub(r"<[^<>]*>", "", name))
    parts = base.split("::")
    return "::".join(parts[:-1]) if len(parts) > 1 else ""


def ps2_method(name):
    base = re.sub(r"<[^<>]*>", "", re.sub(r"<[^<>]*>", "", name))
    return base.split("::")[-1]


VARIANT = re.compile(r"(C[123]|D[012])E")


def msvc_overload_order(names, window=12):
    """Index order of a GCC vtable's slots as MSVC lays them out: each name's overloads (within
    `window` slots) gathered at the first one's position, last declared first."""
    order = []
    done = set()
    for i, n in enumerate(names):
        if i in done:
            continue
        if n in ("?", "__cxa_pure_virtual"):
            grp = [i]
        else:
            grp = [j for j in range(i, min(len(names), i + window)) if names[j] == n and j not in done]
        for j in reversed(grp):
            order.append(j)
            done.add(j)
    return order


COMPILER_GENERATED = ("__static_initialization", "_GLOBAL__", "__tcf")


def variant_kind(sym):
    """'ctor', 'dtor', 'deleting' or None from an Itanium mangled name."""
    m = re.search(r"(C[123]|D[012])E", sym or "")
    if not m:
        return None
    v = m.group(1)
    if v == "D0":
        return "deleting"
    return "ctor" if v[0] == "C" else "dtor"


# ----------------------------------------------------------------------------------------------
# the mapper
# ----------------------------------------------------------------------------------------------
class Mapper:
    def __init__(self, pc, ps2, pccat):
        self.pc = pc
        self.ps2 = ps2
        self.cat = pccat
        self.q2p = {}                      # ps2 addr -> pc addr
        self.p2q = collections.defaultdict(set)
        self.info = {}                     # ps2 addr -> [method, score, evidence]
        self.game = {a for a, f in ps2.items() if f.scope == "game"}
        self.pc_game = {a for a, c in pccat.items() if c in ("game", "unclassified")}
        self.byfile_lines = collections.defaultdict(list)
        for f in ps2.values():
            for p, (lo, hi) in f.lines.items():
                self.byfile_lines[p].append((lo, hi, f.addr))
        self.siblings = collections.defaultdict(list)
        for f in ps2.values():
            k = variant_kind(f.symbol)
            if k in ("ctor", "dtor"):
                self.siblings[(re.sub(r"(C[123]|D[12])E", "XE", f.symbol), k)].append(f.addr)
        self.pc_virtual = {s for _, _, _, slots in load_pc_vtables() for s in slots}
        self.ps2_virtual = {int(x, 16) for v in load_ps2_vtables() for sub in v["subs"] for x in sub["slots"]}
        self.gmap = {}
        self.vt_votes = {}
        self.forbid = set()
        self.forbid_hits = collections.Counter()
        self.pc_only_refused = set()

    def learn_globals(self):
        """PC global <-> PS2 global correspondences from the globals matched pairs share."""
        co = collections.Counter()
        pn = collections.Counter()
        qn = collections.Counter()
        for q, p in self.q2p.items():
            if self.info[q][0] == "variant":
                continue
            pg = set(self.pc[p].globals)
            qg = set(self.ps2[q].globals)
            if not pg or not qg or len(pg) * len(qg) > 400:
                continue
            for a in pg:
                pn[a] += 1
                for b in qg:
                    co[(a, b)] += 1
            for b in qg:
                qn[b] += 1
        best = {}
        for (a, b), n in co.items():
            if n >= 3 and n >= 0.6 * pn[a] and n >= 0.6 * qn[b]:
                if a not in best or best[a][0] < n:
                    best[a] = (n, b)
        used = collections.Counter(b for _, b in best.values())
        self.gmap = {a: b for a, (n, b) in best.items() if used[b] == 1}
        return len(self.gmap)

    # ---------------------------------------------------------------- similarity
    def similarity(self, p, q, detail=False):
        P, Q = self.pc[p], self.ps2[q]
        s = 0.0
        ev = []
        ps, qs = set(P.strings), set(Q.strings)
        if ps or qs:
            inter = len(ps & qs)
            if inter:
                s += 3 + 3 * inter / len(ps | qs)
                ev.append(f"str{inter}/{len(ps | qs)}")
            elif ps and qs:
                s -= 2.5
                ev.append("str-disjoint")
            elif len(qs) >= 2:
                s -= 1.5
                ev.append("str-missing")
        pf, qf = P.floats, Q.floats
        if pf and qf:
            inter = len(pf & qf)
            if inter:
                s += 0.5 + 2 * inter / len(pf | qf)
                ev.append(f"flt{inter}/{len(pf | qf)}")
            elif len(pf) >= 2 and len(qf) >= 2:
                s -= 1
                ev.append("flt-disjoint")
        elif max(len(pf), len(qf)) >= 3:
            s -= 0.5
        lr = math.log((P.size + 10) / (Q.size * SIZE_SCALE + 10))
        if abs(lr) > 0.7:
            s -= (abs(lr) - 0.7) * 2
            ev.append(f"size{lr:+.1f}")
        # callees
        qcalls = set(Q.calls)
        agree = dis = 0
        for c in set(P.calls):
            m = self.p2q.get(c)
            if m:
                if m & qcalls:
                    agree += 1
                else:
                    dis += 1
        pcalls = set(P.calls)
        rdis = 0
        for c in qcalls:
            m = self.q2p.get(c)
            if m is not None and m not in pcalls:
                rdis += 1
        if agree or dis or rdis:
            s += 1.5 * min(agree, 6) - 0.4 * min(dis, 6) - 0.4 * min(rdis, 6)
            ev.append(f"calls+{agree}-{dis}/{rdis}")
        nd = abs(len(pcalls) - len(qcalls))
        if nd > 2:
            s -= min(nd - 2, 10) * 0.15
        # line sites
        for path, line in P.sites:
            r = Q.lines.get(path)
            if r:
                lo, hi = r
                if lo <= line <= hi:
                    s += 4
                    ev.append(f"line{line}")
                    break
                d = min(abs(lo - line), abs(hi - line))
                if d > 12:
                    s -= 2
                    ev.append(f"line-far{d}")
                    break
        if P.vcalls and Q.vcalls:
            a, b = set(P.vcalls), set(Q.vcalls)
            j = len(a & b) / len(a | b)
            if j:
                s += 0.5 * j
        if P.size > 16 and (p in self.pc_virtual) != (q in self.ps2_virtual):
            s -= 1.5
            ev.append("virt-mismatch")
        if self.gmap:
            pg = {self.gmap[g] for g in P.globals if g in self.gmap}
            if pg:
                qg = set(Q.globals)
                a = len(pg & qg)
                d = len(pg - qg)
                if a:
                    s += 1.0 * min(a, 4)
                    ev.append(f"glob+{a}")
                if d:
                    s -= 0.3 * min(d, 4)
        if detail:
            return s, ev
        return s

    # ---------------------------------------------------------------- bookkeeping
    def forbidden(self, p, q):
        f = self.forbid
        if (p, q) in f or (p, None) in f or (None, q) in f:
            self.forbid_hits[(p, q)] += 1
            return True
        return False

    def pc_only_vtref(self, p, q):
        """Every vtable the PC function stores belongs to an RTTI class that has no PS2 vtable (a
        D3D, Windows or other PC-only class): a constructor, destructor or inlined `new` of
        PC-only code, unless the PS2 function is a platform adapter."""
        a = self.pc_vtrefs.get(p)
        if not a or (a & self.ps2_cls_all) or self.platform_ps2(q):
            return False
        return True

    def can_take(self, p, q):
        if q in self.q2p:
            return False
        if self.forbidden(p, q):
            return False
        if self.ps2[q].name.startswith(COMPILER_GENERATED):
            return False
        if q not in self.game or p not in self.pc_game:
            return False
        if self.p2q.get(p):
            if self.pc[p].size > 3 and any(self.info[x][0] == "reviewed" for x in self.p2q[p]):
                # a reviewed PC function has exactly the partners overrides.tsv gives; a lone
                # `ret` or `return 0` keeps collecting the identical empty functions
                return False
            # an ICF-folded PC function may stand for several identical tiny PS2 functions
            P = self.pc[p]
            if P.size > 12:
                return False
            if any(self.ps2[x].size > 24 for x in self.p2q[p]) or self.ps2[q].size > 24:
                return False
        return True

    def platform_ps2(self, q):
        """A PS2 platform adapter: its PC counterpart is a different (Windows/D3D) class."""
        f = self.ps2[q]
        base = f.unit.rsplit("/", 1)[-1].lower()
        return "/_ps2/" in f.unit or "ps2" in base or "PS2" in f.name or "Ps2" in f.name

    def setup_classes(self, pvt, qvt):
        self.pc_cls = collections.defaultdict(set)
        for name, addr, off, slots in pvt:
            k = class_key(msvc_tokens(name))
            for s in slots:
                self.pc_cls[s].add(k)
        self.ps2_cls = collections.defaultdict(set)
        for v in qvt:
            k = class_key(itanium_tokens(v["symbol"]))
            for sub in v["subs"]:
                for x in sub["slots"]:
                    self.ps2_cls[int(x, 16)].add(k)
        self.ps2_cls_all = {k for ks in self.ps2_cls.values() for k in ks}
        # which class's vtable a function stores (constructors and destructors do)
        pc_vt = {addr: class_key(msvc_tokens(name)) for name, addr, off, slots in pvt}
        ps2_vt = {}
        for v in qvt:
            k = class_key(itanium_tokens(v["symbol"]))
            off = int(v["addr"], 16)
            for sub in v["subs"]:
                ps2_vt[off + 8] = k
                off += 8 + 4 * len(sub["slots"])
        self.pc_vtrefs = {a: {pc_vt[g] for g in f.globals if g in pc_vt}
                          for a, f in self.pc.items()}
        self.ps2_vtrefs = {a: {ps2_vt[g] for g in f.globals if g in ps2_vt}
                           for a, f in self.ps2.items()}
        self.ps2_vtables = qvt

    def vtref_conflict(self, p, q):
        """A PS2 constructor or destructor and a PC function that store different classes'
        vtables."""
        if variant_kind(self.ps2[q].symbol) not in ("ctor", "dtor"):
            return False
        a, b = self.pc_vtrefs.get(p), self.ps2_vtrefs.get(q)
        return bool(a) and bool(b) and not (a & b)

    def anchor_vtrefs(self):
        """Constructors and destructors by the vtable they store: per class, the PS2 C1/C2 and
        D1/D2 functions that store its vtable against the PC functions that store the RTTI vtable
        of the same class. The PC destructor is the one the class's scalar deleting destructor
        (matched through its vtable slot) calls."""
        pcby = collections.defaultdict(set)
        for a, ks in self.pc_vtrefs.items():
            if a in self.pc_game:
                for k in ks:
                    pcby[k].add(a)
        psby = collections.defaultdict(list)
        for a, ks in self.ps2_vtrefs.items():
            kind = variant_kind(self.ps2[a].symbol)
            if a in self.game and kind in ("ctor", "dtor"):
                for k in ks:
                    psby[k].append(a)
        deleting = {}
        for v in self.ps2_vtables:
            k = class_key(itanium_tokens(v["symbol"]))
            for x in v["subs"][0]["slots"] if v["subs"] else []:
                a = int(x, 16)
                if a in self.ps2 and variant_kind(self.ps2[a].symbol) == "deleting":
                    deleting[k] = a
        n = 0
        for k, qs in psby.items():
            ps = {p for p in pcby.get(k, ()) if not self.p2q.get(p)}
            if not ps:
                continue
            groups = collections.defaultdict(list)
            for q in qs:
                f = self.ps2[q]
                groups[(re.sub(r"(C[123]|D[12])E", "XE", f.symbol), variant_kind(f.symbol))].append(q)
            todo = {g: sorted(v) for g, v in groups.items() if not any(x in self.q2p for x in v)}
            # destructor: callee of the matched scalar deleting destructor
            d0 = deleting.get(k)
            if d0 in self.q2p:
                dc = [c for c in self.pc[self.q2p[d0]].calls if c in ps]
                dgroups = [g for g in todo if g[1] == "dtor"]
                if len(set(dc)) == 1 and len(dgroups) == 1:
                    p = dc[0]
                    for q in todo.pop(dgroups[0]):
                        if self.add(p, q, "vtref", "dtor called by the deleting dtor"):
                            n += 1
                    ps.discard(p)
            rest = [g for g in todo]
            if len(rest) == 1 and len(ps) == 1:
                p = next(iter(ps))
                if self.similarity(p, todo[rest[0]][0]) >= -1.5:
                    for q in todo[rest[0]]:
                        if self.add(p, q, "vtref", "only function storing the class vtable"):
                            n += 1
            elif rest and len(ps) <= 4:
                cands = {(p, todo[g][0]) for p in ps for g in rest}
                n += self.greedy(cands, "vtref", 0.5, 1.0)
        return n

    def relation(self, p, q):
        """same: the PC function is the same source function; platform: the PS2 function is a
        PS2 adapter (or another class's override) and the PC one its Windows/D3D counterpart,
        in the same vtable slot; folded: the PC function stands for several identical PS2 ones."""
        if self.platform_ps2(q):
            return "platform"
        a = self.pc_cls.get(p)
        b = self.ps2_cls.get(q)
        if a and b and not (a & b) and self.pc[p].size > 12:
            return "platform"
        if len(self.p2q.get(p, ())) > 1:
            kinds = {variant_kind(self.ps2[x].symbol) for x in self.p2q[p]}
            return "variants" if kinds <= {"ctor", "dtor"} and None not in kinds else "folded"
        return "same"

    def class_conflict(self, p, q):
        """Both are virtual, the PC classes have PS2 vtables of the same name, yet none of them
        holds the PS2 function (and it is not a platform adapter)."""
        a = self.pc_cls.get(p)
        b = self.ps2_cls.get(q)
        if not a or not b or self.platform_ps2(q):
            return False
        if self.pc[p].size <= 12:
            return False  # folded tiny functions sit in unrelated vtables
        return not (a & b) and bool(a & self.ps2_cls_all)

    def add(self, p, q, method, evidence=""):
        if not self.can_take(p, q):
            return False
        if method in ("datatable", "order") and q in getattr(self, "big_overloads", ()):
            return False  # positions inside big overload sets are not comparable
        if method != "variant" and self.vtref_conflict(p, q):
            return False
        if method in ("callgraph", "order", "datatable") and self.pc_only_vtref(p, q):
            # propagated pairs only: an anchored function may inline `new` of a PC-only class
            # (ZHM3MenuFactory::WindowFactory, ZVideoPlayer::BeginPlaying)
            self.pc_only_refused.add((p, q))
            return False
        if method not in ("vtable", "string", "line"):
            if self.class_conflict(p, q):
                return False
            vb = self.vt_best.get(p) if hasattr(self, "vt_best") else None
            if vb is not None and vb[1] != q and vb[0] >= 2 and not self.platform_ps2(q):
                return False
        self.q2p[q] = p
        self.p2q[p].add(q)
        self.info[q] = [method, None, evidence]
        return True

    # ---------------------------------------------------------------- anchors
    def apply_overrides(self, rows):
        """tools/pccompare/overrides.tsv: forbid rows feed can_take(); force rows become pairs
        (method "reviewed") before any other stage, so every later stage builds on them."""
        self.override_rows = rows
        self.override_missing = []
        for a, p, q, name, src, note in rows:
            if a == "forbid":
                self.forbid.add((p, q))
        n = 0
        for a, p, q, name, src, note in rows:
            if a != "force":
                continue
            if p not in self.pc or q not in self.ps2:
                self.override_missing.append((p, q, name))
                continue
            if q in self.q2p:
                continue
            self.q2p[q] = p
            self.p2q[p].add(q)
            self.info[q] = ["reviewed", None, src]
            n += 1
        return n

    def anchor_sitable(self):
        """The script-interface table: entry n of the PC table at 0x7f1d20 is the PS2
        ScriptInterfaces[n]. Several entries that share a PC function are identical-code folds."""
        pt, qt = load_pc_si_table(), load_ps2_si_table()
        st = self.si_stats = collections.Counter()
        n = 0
        for i, (p, q) in enumerate(zip(pt, qt)):
            if p not in self.pc:
                st["PC entry is not a function"] += 1
                continue
            if q not in self.game:
                st["PS2 entry not in scope"] += 1
                continue
            if q in self.q2p:
                st["already paired, same PC function" if self.q2p[q] == p else "already paired, other PC function"] += 1
                continue
            if self.forbidden(p, q):
                st["forbidden"] += 1
                continue
            self.q2p[q] = p
            self.p2q[p].add(q)
            self.info[q] = ["sitable", None, f"entry {i}"]
            n += 1
        st["paired"] = n
        st["distinct PC functions"] = len(set(pt))
        return n

    def anchor_strings(self):
        po = collections.defaultdict(set)
        qo = collections.defaultdict(set)
        for f in self.pc.values():
            if f.addr in self.pc_game:
                for s in set(f.strings):
                    po[s].add(f.addr)
        for f in self.ps2.values():
            for s in set(f.strings):
                qo[s].add(f.addr)
        votes = collections.Counter()
        for s in sorted(set(po) & set(qo)):
            if len(po[s]) == 1 and len(qo[s]) == 1:
                votes[(next(iter(po[s])), next(iter(qo[s])))] += 1
        pcv = collections.defaultdict(list)
        qv = collections.defaultdict(list)
        for (p, q), n in votes.items():
            pcv[p].append((n, q))
            qv[q].append((n, p))
        n = 0
        for (p, q), k in sorted(votes.items(), key=lambda x: -x[1]):
            # the strongest vote on both sides wins; ties are left to later stages
            bp = sorted(pcv[p], reverse=True)
            bq = sorted(qv[q], reverse=True)
            if bp[0][1] != q or bq[0][1] != p:
                continue
            if len(bp) > 1 and bp[1][0] == bp[0][0] or len(bq) > 1 and bq[1][0] == bq[0][0]:
                continue
            if k == 1 and self.similarity(p, q) < -1:
                continue
            if self.add(p, q, "string", f"unique-strings={k}"):
                n += 1
        self.po, self.qo = po, qo
        return n

    def line_candidates(self, p):
        """PS2 functions whose own .cpp line range holds the PC function's __FILE__/__LINE__
        sites. Header sites are skipped: every function that inlined the header code spans that
        header line. Prefer functions that contain every .cpp site; among those keep the
        smallest range, so a caller that inlined a static function of the same file loses to it."""
        P = self.pc[p]
        sites = [(path, line) for path, line in P.sites if path.endswith((".cpp", ".c"))]
        if not sites:
            return set()
        per = []
        for path, line in sites:
            c = {(hi - lo, a) for lo, hi, a in self.byfile_lines.get(path, []) if lo <= line <= hi
                 and a in self.game and not self.ps2[a].name.startswith(COMPILER_GENERATED)}
            if c:
                per.append(c)
        if not per:
            return set()
        common = set.intersection(*[{a for _, a in c} for c in per])
        if common:
            span = {a: sp for c in per for sp, a in c if a in common}
            m = min(span.values())
            return {a for a, sp in span.items() if sp == m}
        votes = collections.Counter()
        for c in per:
            m = min(sp for sp, _ in c)
            for sp, a in c:
                if sp == m:
                    votes[a] += 1
        top = max(votes.values())
        return {a for a, v in votes.items() if v == top}

    def anchor_lines(self):
        n = 0
        want = collections.defaultdict(set)
        for p in self.pc_game:
            c = self.line_candidates(p)
            if len(c) == 1:
                want[next(iter(c))].add(p)
            elif len(c) > 1:
                # several PS2 functions span the line (an inline header range); pick by similarity
                sc = sorted(((self.similarity(p, q), q) for q in c), reverse=True)
                if sc[0][0] > 3 and sc[0][0] - sc[1][0] > 2:
                    want[sc[0][1]].add(p)
        for q, ps in want.items():
            if len(ps) != 1:
                continue
            p = next(iter(ps))
            if q in self.q2p:
                continue
            # the line bonus (+4) is part of the score: demand that the rest does not contradict
            # (lines drift where the PC source changed, e.g. PC-only menu code) and sizes agree
            if self.similarity(p, q) < 2.5 or not self.size_ok(p, q, 1.5):
                continue
            if self.add(p, q, "line", "file-line"):
                n += 1
        return n

    def anchor_vtables(self, pvt, qvt):
        P = collections.defaultdict(list)
        for name, addr, off, slots in pvt:
            P[class_key(msvc_tokens(name))].append((name, off, slots))
        votes = collections.Counter()
        classes = collections.defaultdict(set)
        nclass = 0
        jobs = []
        if not hasattr(self, "big_overloads"):
            self.big_overloads = set()
        for v in qvt:
            key = class_key(itanium_tokens(v["symbol"]))
            if key not in P or len(P[key]) == 0:
                continue
            pcsubs = sorted(P[key], key=lambda x: x[1])
            if len({n for n, _, _ in pcsubs}) != 1:
                continue
            nclass += 1
            for si, sub in enumerate(v["subs"]):
                if si >= len(pcsubs):
                    break
                q = [int(x, 16) for x in sub["slots"]]
                col = []
                for x in q:
                    f = self.ps2.get(x)
                    if f and variant_kind(f.symbol) == "deleting" and col and self.ps2.get(col[-1])                             and variant_kind(self.ps2[col[-1]].symbol) == "dtor":
                        col[-1] = (col[-1], x)
                        continue
                    col.append(x)
                # MSVC groups the overloads of one name at the first one's slot, in reverse
                # declaration order; GCC keeps declaration order (measured: 34 moved slots
                # confirmed by independent pairs, 2 contradicted)
                names = [ps2_method(self.ps2[x[1] if isinstance(x, tuple) else x].name)
                         if (x[1] if isinstance(x, tuple) else x) in self.ps2 else "?" for x in col]
                col = [col[i] for i in msvc_overload_order(names)]
                # big overload sets (CSharedCom::SetVal, ZPackedOutput::ExchangeData) differ
                # between the builds; leave their slots to the other methods
                big = {n for n, k in collections.Counter(names).items() if k >= 3 and n != "__cxa_pure_virtual"}
                for x in col:
                    a = x[1] if isinstance(x, tuple) else x
                    if a in self.ps2 and ps2_method(self.ps2[a].name) in big:
                        self.big_overloads.add(a)
                col = [None if (names_x := ps2_method(self.ps2[x[1] if isinstance(x, tuple) else x].name)
                                if (x[1] if isinstance(x, tuple) else x) in self.ps2 else "?") in big else x
                       for x in col]
                jobs.append((pcsubs[si][0], pcsubs[si][2], col))
        # learn systematic slot moves (PC declares some virtuals in another order, MSVC groups
        # overloads): key (PS2 slot index, method name) -> PC index offset, from pairs that did
        # not come from vtables
        def mname(x):
            a = x[1] if isinstance(x, tuple) else x
            return ps2_method(self.ps2[a].name) if a in self.ps2 else "?"
        deltas = collections.defaultdict(collections.Counter)
        for name, p, col in jobs:
            for j, x in enumerate(col):
                a = x[1] if isinstance(x, tuple) else x
                if a in self.q2p and self.info[a][0] not in ("vtable", "datatable"):
                    ks = [k for k, sl in enumerate(p) if sl == self.q2p[a]]
                    if len(ks) == 1:
                        deltas[(j, mname(x))][ks[0] - j] += 1
        self.slot_moves = {}
        for key, c in deltas.items():
            d, k = c.most_common(1)[0]
            if d != 0 and k >= 2 and k * 3 >= 2 * sum(c.values()):
                self.slot_moves[key] = d
        for name, p, col in jobs:
            prefer = {(j + self.slot_moves[(j, mname(x))], j) for j, x in enumerate(col)
                      if (j, mname(x)) in self.slot_moves}
            pairs = self.align_slots(p, col, prefer)
            for a, b in pairs:
                if b is None:
                    continue
                if isinstance(b, tuple):
                    # MSVC's one destructor slot is the scalar deleting destructor (= D0)
                    b = b[1]
                votes[(a, b)] += 1
                classes[(a, b)].add(name)
        self.vt_votes = votes
        self.vt_best = {}
        for (a, b), k in votes.items():
            if k > self.vt_best.get(a, (0, None))[0]:
                self.vt_best[a] = (k, b)
        byq = collections.defaultdict(list)
        for (a, b), k in votes.items():
            byq[b].append((k, a))
        n = 0
        for (a, b), k in sorted(votes.items(), key=lambda x: -x[1]):
            if b not in self.game or b in self.q2p or a not in self.pc:
                continue
            alts = sorted(byq[b], reverse=True)
            if len(alts) > 1 and alts[1][0] * 2 > alts[0][0]:
                continue  # several PC functions claim this slot (adjustor thunks, overrides)
            if alts[0][1] != a:
                continue
            sc = self.similarity(a, b)
            if sc < -3:
                continue
            if self.add(a, b, "vtable", f"slots={k}"):
                n += 1
        return n, nclass

    def align_slots(self, p, q, prefer=None):
        """Pair PC slots with PS2 slots. Equal length: by position, with swaps inside windows of
        three slots when similarity says so. Different lengths, or learned slot moves (prefer:
        (pc index, ps2 index) pairs): DP alignment; a pair is kept when its similarity is
        positive, it is preferred, or it sits in a diagonal run of at least three slots."""
        prefer = prefer or set()
        def qaddr(x):
            return x[1] if isinstance(x, tuple) else x

        def sc(a, b):
            if a not in self.pc or qaddr(b) not in self.ps2:
                return -5
            return self.similarity(a, qaddr(b))
        if len(p) == len(q) and not prefer:
            pairs = list(zip(p, q))
            # local swap repair
            for i in range(len(pairs) - 1):
                for j in (i + 1, i + 2):
                    if j >= len(pairs):
                        continue
                    a1, b1 = pairs[i]
                    a2, b2 = pairs[j]
                    if a1 == a2 or qaddr(b1) == qaddr(b2):
                        continue
                    cur = sc(a1, b1) + sc(a2, b2)
                    alt = sc(a1, b2) + sc(a2, b1)
                    if alt > cur + 3:
                        pairs[i] = (a1, b2)
                        pairs[j] = (a2, b1)
            return pairs
        n, m = len(p), len(q)
        if n * m > 250000:
            return []
        gap = -1.0
        D = [[0.0] * (m + 1) for _ in range(n + 1)]
        B = [[0] * (m + 1) for _ in range(n + 1)]
        for i in range(1, n + 1):
            D[i][0] = D[i - 1][0] + gap
            B[i][0] = 1
        for j in range(1, m + 1):
            D[0][j] = D[0][j - 1] + gap
            B[0][j] = 2
        cache = {}
        for i in range(1, n + 1):
            for j in range(1, m + 1):
                a, b = p[i - 1], q[j - 1]
                key = (a, qaddr(b))
                if key not in cache:
                    cache[key] = min(sc(a, b), 6) + 1.0
                d = D[i - 1][j - 1] + cache[key] + (6 if (i - 1, j - 1) in prefer else 0)
                u = D[i - 1][j] + gap
                l = D[i][j - 1] + gap
                if d >= u and d >= l:
                    D[i][j], B[i][j] = d, 0
                elif u >= l:
                    D[i][j], B[i][j] = u, 1
                else:
                    D[i][j], B[i][j] = l, 2
        i, j = n, m
        path = []
        while i > 0 and j > 0:
            if B[i][j] == 0:
                path.append((i - 1, j - 1))
                i -= 1
                j -= 1
            elif B[i][j] == 1:
                i -= 1
            else:
                j -= 1
        path.reverse()
        on = set(path)
        out = []
        for i, j in path:
            run = ((i - 1, j - 1) in on) + ((i + 1, j + 1) in on)
            if cache[(p[i], qaddr(q[j]))] > 1.5 or (i, j) in prefer or run == 2:
                out.append((p[i], q[j]))
        return out

    def anchor_string_sets(self):
        """Strings with 2..6 owners on each side: assign owners greedily by similarity."""
        n = 0
        for rnd in range(2):
            cand = []
            for s in sorted(set(self.po) & set(self.qo)):
                ps, qs = self.po[s], self.qo[s]
                if not (1 <= len(ps) <= 8 and 1 <= len(qs) <= 8) or len(ps) == len(qs) == 1:
                    continue
                for p in ps:
                    if self.p2q.get(p):
                        continue
                    for q in qs:
                        if q in self.q2p or q not in self.game:
                            continue
                        cand.append((p, q))
            n += self.greedy(set(cand), "strset", 4.0, 2.0)
        return n

    def greedy(self, cands, method, thresh, margin):
        """Accept candidate pairs whose similarity is >= thresh and beats every competing
        candidate of either function by margin."""
        scored = {}
        byp = collections.defaultdict(list)
        byq = collections.defaultdict(list)
        for p, q in cands:
            s = self.similarity(p, q)
            scored[(p, q)] = s
            byp[p].append((s, q))
            byq[q].append((s, p))
        n = 0
        for (p, q), s in sorted(scored.items(), key=lambda x: -x[1]):
            if s < thresh:
                break
            if self.p2q.get(p) or q in self.q2p:
                continue
            others = [x for x, qq in byp[p] if qq != q and qq not in self.q2p] + \
                     [x for x, pp in byq[q] if pp != p and not self.p2q.get(pp)]
            if others and max(others) > s - margin:
                continue
            if self.add(p, q, method, f"sim={s:.1f}"):
                n += 1
        return n

    # ---------------------------------------------------------------- propagation
    def seq(self, f, side):
        out = []
        ok = self.pc_game if side == "pc" else self.game
        for c in f.calls:
            if c in ok and (not out or out[-1] != c):
                out.append(c)
        return out

    def anchored_gaps(self, a, b):
        """Split two sequences at their monotone chain of already matched pairs.
        Returns [(pc gap, ps2 gap, bounded_left, bounded_right)] with matched items removed."""
        n, m = len(a), len(b)
        if not n or not m or n * m > 60000:
            return []
        # LCS over matched pairs
        D = [[0] * (m + 1) for _ in range(n + 1)]
        for i in range(n - 1, -1, -1):
            pa = self.p2q.get(a[i])
            row, nxt = D[i], D[i + 1]
            for j in range(m - 1, -1, -1):
                if pa and b[j] in pa:
                    row[j] = nxt[j + 1] + 1
                else:
                    row[j] = max(nxt[j], row[j + 1])
        chain = []
        i = j = 0
        while i < n and j < m:
            pa = self.p2q.get(a[i])
            if pa and b[j] in pa:
                chain.append((i, j))
                i += 1
                j += 1
            elif D[i + 1][j] >= D[i][j + 1]:
                i += 1
            else:
                j += 1
        gaps = []
        prev = (-1, -1)
        for k, (ci, cj) in enumerate(chain + [(n, m)]):
            ga = [x for x in a[prev[0] + 1:ci] if not self.p2q.get(x)]
            gb = [y for y in b[prev[1] + 1:cj] if y not in self.q2p]
            if ga and gb:
                gaps.append((ga, gb))
            prev = (ci, cj)
        return gaps

    def gap_pairs(self, ga, gb):
        """DP alignment inside one gap: returns [(pc, ps2, sim)] in order."""
        n, m = len(ga), len(gb)
        if n * m > 900:
            return []
        S = [[self.similarity(x, y) for y in gb] for x in ga]
        D = [[0.0] * (m + 1) for _ in range(n + 1)]
        B = [[0] * (m + 1) for _ in range(n + 1)]
        for i in range(1, n + 1):
            B[i][0] = 1
        for j in range(1, m + 1):
            B[0][j] = 2
        for i in range(1, n + 1):
            for j in range(1, m + 1):
                d = D[i - 1][j - 1] + S[i - 1][j - 1] + 1.0
                u = D[i - 1][j]
                l = D[i][j - 1]
                if d >= u and d >= l:
                    D[i][j], B[i][j] = d, 0
                elif u >= l:
                    D[i][j], B[i][j] = u, 1
                else:
                    D[i][j], B[i][j] = l, 2
        i, j = n, m
        out = []
        while i > 0 and j > 0:
            if B[i][j] == 0:
                out.append((ga[i - 1], gb[j - 1], S[i - 1][j - 1]))
                i -= 1
                j -= 1
            elif B[i][j] == 1:
                i -= 1
            else:
                j -= 1
        return out[::-1]

    def size_ok(self, p, q, tol=0.9):
        lr = math.log((self.pc[p].size + 10) / (self.ps2[q].size * SIZE_SCALE + 10))
        return abs(lr) < tol

    def resolve_gaps(self, gaps, method, strong=2.0, weak=-0.5):
        """Collect candidate pairs from aligned gaps and accept them.
        strong: sim >= strong anywhere; balanced: the gap has as many PC as PS2 functions
        (at most 4) and every aligned pair is size-compatible with sim >= weak; votes: the
        same pair proposed by two or more contexts with sim >= weak + 1."""
        cand = {}
        votes = collections.Counter()
        for ga, gb in gaps:
            pairs = self.gap_pairs(ga, gb)
            balanced = len(ga) == len(gb) <= 4 and len(pairs) == len(ga) and \
                all(s >= weak and self.size_ok(x, y) for x, y, s in pairs)
            for x, y, s in pairs:
                votes[(x, y)] += 1
                kind = "strong" if s >= strong else ("balanced" if balanced else None)
                if kind:
                    prev = cand.get((x, y))
                    if not prev or prev[1] == "balanced" and kind == "strong":
                        cand[(x, y)] = (s, kind)
        xt = collections.Counter()
        yt = collections.Counter()
        for (x, y), v in votes.items():
            xt[x] += v
            yt[y] += v
        for (x, y), v in votes.items():
            if v >= 2 and (x, y) not in cand:
                dominant = v >= 0.6 * xt[x] and v >= 0.6 * yt[y]
                need = weak + 1 if not dominant else (weak if v < 4 else weak - 1)
                s = self.similarity(x, y)
                if s >= need and self.size_ok(x, y, 0.9 if not dominant else 1.2):
                    cand[(x, y)] = (s, f"votes{v}" + ("-dominant" if dominant else ""))
        # one candidate per function: best score wins, ties drop both
        byp = collections.defaultdict(list)
        byq = collections.defaultdict(list)
        for (x, y), (s, k) in cand.items():
            byp[x].append((s, y))
            byq[y].append((s, x))
        n = 0
        for (x, y), (s, k) in sorted(cand.items(), key=lambda t: -t[1][0]):
            if self.p2q.get(x) or y in self.q2p:
                continue
            alt = [t for t, yy in byp[x] if yy != y and yy not in self.q2p] + \
                  [t for t, xx in byq[y] if xx != x and not self.p2q.get(xx)]
            if alt and max(alt) >= s - 0.5:
                continue
            if self.add(x, y, method, f"{k};sim={s:.1f};v={votes[(x, y)]}"):
                n += 1
        return n

    def propagate_calls(self, strong=2.0, weak=-0.5):
        gaps = []
        for q, p in list(self.q2p.items()):
            a = self.seq(self.pc[p], "pc")
            b = self.seq(self.ps2[q], "ps2")
            gaps += self.anchored_gaps(a, b)
            # callers: unmatched callers of a matched pair, as unordered singletons
            pc_callers = [c for c in self.pc[p].callers if c in self.pc_game and not self.p2q.get(c)]
            ps_callers = [c for c in self.ps2[q].callers if c in self.game and c not in self.q2p]
            if 1 <= len(pc_callers) <= 4 and 1 <= len(ps_callers) <= 4:
                # few unmatched callers on each side: align them in address (source) order
                gaps.append((sorted(set(pc_callers)), sorted(set(ps_callers))))
        return self.resolve_gaps(gaps, "callgraph", strong, weak)

    def pc_file(self, p):
        P = self.pc[p]
        qs = self.p2q.get(p)
        if qs:
            return self.ps2[next(iter(qs))].file
        cpp = {x for x in P.paths if x.endswith((".cpp", ".c"))} | {x for x, _ in P.sites if x.endswith((".cpp", ".c"))}
        if len(cpp) == 1:
            return next(iter(cpp))
        return None

    def attribute_files(self):
        order = sorted(a for a in self.pc if self.cat.get(a) in ("game", "unclassified"))
        files = {a: self.pc_file(a) for a in order}
        anchored = {a for a, f in files.items() if f}
        last = None
        for i, a in enumerate(order):
            if files[a]:
                if last is not None and files[order[last]] == files[a]:
                    for j in range(last + 1, i):
                        files[order[j]] = files[a]
                last = i
        self.pcfile = files
        self.pcfile_anchor = anchored
        return order

    def propagate_order(self, strong=2.0, weak=-0.5):
        """Align each PS2 unit's functions (address order) with the PC functions between the PC
        partners of two consecutive matched functions of that unit."""
        order = self.attribute_files()
        pos = {a: i for i, a in enumerate(order)}
        ps2_by_file = collections.defaultdict(list)
        for a in sorted(self.game):
            ps2_by_file[self.ps2[a].file].append(a)
        gaps = []
        for F, lst in ps2_by_file.items():
            anchors = [(i, self.q2p[a]) for i, a in enumerate(lst) if a in self.q2p]
            for (i1, p1), (i2, p2) in zip(anchors, anchors[1:]):
                if i2 - i1 < 2 or p1 not in pos or p2 not in pos:
                    continue
                if not (pos[p1] < pos[p2]) or pos[p2] - pos[p1] > 80:
                    continue
                ga = [x for x in order[pos[p1] + 1:pos[p2]] if not self.p2q.get(x)]
                # PC functions attributed to another file do not belong to this run
                ga = [x for x in ga if self.pcfile.get(x) in (None, F)]
                gb = [y for y in lst[i1 + 1:i2] if y not in self.q2p]
                if ga and gb:
                    gaps.append((ga, gb))
        return self.resolve_gaps(gaps, "order", strong, weak)


    def setup_tables(self, pcw, psw):
        self.pcw, self.psw = pcw, psw
        self.lp = collections.defaultdict(list)
        self.lq = collections.defaultdict(list)
        for a, (k, v) in pcw.items():
            if k == "f":
                self.lp[v].append(a)
        for a, (k, v) in psw.items():
            if k == "f":
                self.lq[v].append(a)
        # string-keyed seeds: a string pointer stored once on each side
        sp = collections.defaultdict(list)
        sq = collections.defaultdict(list)
        for a, (k, v) in pcw.items():
            if k == "s":
                sp[v].append(a)
        for a, (k, v) in psw.items():
            if k == "s":
                sq[v].append(a)
        self.pc_vt_starts = {addr for _, addr, _, _ in load_pc_vtables()}
        self.ps2_vt_starts = set()
        for v in load_ps2_vtables():
            base = int(v["addr"], 16)
            self.ps2_vt_starts.add(base + 8)
            off = base
            for sub in v["subs"]:
                self.ps2_vt_starts.add(off + 8)
                off += 8 + 4 * len(sub["slots"])
        self.table_seeds = [(sp[s][0], sq[s][0]) for s in sp if len(sp[s]) == 1 and len(sq.get(s, ())) == 1]

    def walk_table(self, wp, wq, votes, span=48):
        """Walk outwards from two corresponding data words; equal offsets hold corresponding
        entries while the two tables keep agreeing. Words that are neither a function nor a
        string on both sides (record fields) are skipped; a pointer on one side only, or a known
        vtable start on either side, ends the walk."""
        for step in (4, -4):
            miss = 0
            for k in range(1, span + 1):
                ap, aq = wp + step * k, wq + step * k
                if step > 0 and (ap in self.pc_vt_starts or aq in self.ps2_vt_starts):
                    break
                if step < 0 and (ap + 4 in self.pc_vt_starts or aq + 4 in self.ps2_vt_starts):
                    break
                a = self.pcw.get(ap)
                b = self.psw.get(aq)
                if a is None and b is None:
                    miss += 1
                    if miss > 2:
                        break
                    continue
                if a is None or b is None or a[0] != b[0]:
                    break
                if a[0] == "s":
                    if a[1] != b[1]:
                        break
                    miss = 0
                    continue
                x, y = a[1], b[1]
                px = self.p2q.get(x)
                if px:
                    if y in px:
                        miss = 0
                        continue
                    break
                if y in self.q2p:
                    break
                votes[(x, y)] += 1
                miss = 0

    def propagate_tables(self):
        votes = collections.Counter()
        for q, p in list(self.q2p.items()):
            if len(self.p2q[p]) > 1:
                continue
            lp, lq = self.lp.get(p, ()), self.lq.get(q, ())
            if not lp or not lq or len(lp) > 4 or len(lq) > 4:
                continue
            for wp in lp:
                for wq in lq:
                    self.walk_table(wp, wq, votes)
        for wp, wq in self.table_seeds:
            self.walk_table(wp, wq, votes, span=8)
        cand = []
        for (x, y), v in votes.items():
            if x not in self.pc_game or y not in self.game:
                continue
            s = self.similarity(x, y)
            if (s >= 0 or v >= 2 and s >= -1.0) and (self.size_ok(x, y, 1.2) or s >= 2):
                cand.append((v + s, x, y, s, v))
        n = 0
        byx = collections.Counter(x for _, x, _, _, _ in cand)
        byy = collections.Counter(y for _, _, y, _, _ in cand)
        for sc, x, y, s, v in sorted(cand, reverse=True):
            if byx[x] > 1 or byy[y] > 1:
                # competing table positions: keep only a clear winner
                alts = [c for c in cand if (c[1] == x or c[2] == y) and c is not None and (c[1], c[2]) != (x, y)]
                if alts and max(c[0] for c in alts) >= sc - 1:
                    continue
            if self.add(x, y, "datatable", f"votes={v};sim={s:.1f}"):
                n += 1
        return n

    def cross_check(self, pvt, qvt):
        """Independent agreement checks for every final pair, by method: does the pair agree with
        the unique-string proposal, the file/line candidates, the vtable slot vote, and the
        vtable class membership? Used as the automatic precision estimate in stats.txt."""
        sprop = {}
        for s in sorted(set(self.po) & set(self.qo)):
            if len(self.po[s]) == 1 and len(self.qo[s]) == 1:
                sprop.setdefault(next(iter(self.po[s])), set()).add(next(iter(self.qo[s])))
        vbest = {}
        for (a, b), k in self.vt_votes.items():
            if k > vbest.get(a, (0, None))[0]:
                vbest[a] = (k, b)
        pc_cls = collections.defaultdict(set)
        for name, addr, off, slots in pvt:
            k = class_key(msvc_tokens(name))
            for s in slots:
                pc_cls[s].add(k)
        ps2_cls = collections.defaultdict(set)
        for v in qvt:
            k = class_key(itanium_tokens(v["symbol"]))
            for sub in v["subs"]:
                for x in sub["slots"]:
                    ps2_cls[int(x, 16)].add(k)
        res = collections.defaultdict(lambda: collections.defaultdict(lambda: [0, 0]))
        self.check_detail = {}
        for q, p in self.q2p.items():
            method = self.info[q][0]
            checks = {}
            if p in sprop and len(sprop[p]) == 1:
                checks["string"] = q in sprop[p]
            lc = self.line_candidates(p)
            if lc and len(lc) <= 3:
                checks["line"] = q in lc
            if p in vbest and len(self.p2q[p]) == 1:
                checks["vtable"] = vbest[p][1] == q
            if p in pc_cls and q in ps2_cls and len(self.p2q[p]) == 1:
                checks["class"] = bool(pc_cls[p] & ps2_cls[q])
            self.check_detail[q] = checks
            for k, ok in checks.items():
                if k == method or (method == "vtable" and k == "class"):
                    continue
                r = res[(method, self.info[q][3])][k]
                r[0] += ok
                r[1] += 1
        return res

    def prune(self):
        """Drop pairs that the final call graph contradicts: at least two matched callees on
        one side whose partners the other side does not call, none agreeing, and a negative
        score once the method's own bonus (line +4) is taken out. Anchors are accepted before
        most callees are known, so this is their late check."""
        dropped = []
        for q, p in list(self.q2p.items()):
            method = self.info[q][0]
            if method in ("variant", "reviewed", "sitable"):
                continue
            if variant_kind(self.ps2[q].symbol):
                # constructors and destructors: MSVC inlines base/member ctors and dtors that
                # GCC calls (and the scalar deleting destructor inlines the destructor)
                continue
            s, ev = self.similarity(p, q, detail=True)
            calls = next((x for x in ev if x.startswith("calls+")), None)
            if not calls:
                continue
            m = re.match(r"calls\+(\d+)-(\d+)/(\d+)", calls)
            agree, dis, rdis = (int(x) for x in m.groups())
            base = s - (4 if any(x.startswith("line") and not x.startswith("line-far") for x in ev) else 0)
            if agree == 0 and dis + rdis >= 2 and base < -0.5:
                dropped.append((p, q, method, s, ";".join(ev)))
        for p, q, method, s, ev in dropped:
            del self.q2p[q]
            self.p2q[p].discard(q)
            del self.info[q]
        # variants whose sibling was dropped
        for q in [q for q, i in self.info.items() if i[0] == "variant"]:
            sib = re.search(r"sibling of ([0-9a-f]+)", self.info[q][2])
            if sib and int(sib.group(1), 16) not in self.q2p:
                p = self.q2p.pop(q)
                self.p2q[p].discard(q)
                del self.info[q]
        first = not getattr(self, "pruned_written", False)
        self.pruned_written = True
        with open(OUT / "pruned.tsv", "w" if first else "a", encoding="utf-8") as fo:
            if first:
                fo.write("pc_addr\tps2_addr\tps2_name\tmethod\tscore\tevidence\n")
            for p, q, method, s, ev in dropped:
                fo.write(f"{p:08x}\t{q:08x}\t{self.ps2[q].name}\t{method}\t{s:.1f}\t{ev}\n")
        return len(dropped)

    def add_variants(self):
        n = 0
        for key, addrs in self.siblings.items():
            if len(addrs) < 2:
                continue
            mapped = [a for a in addrs if a in self.q2p]
            if not mapped:
                continue
            p = self.q2p[mapped[0]]
            for a in addrs:
                if a not in self.q2p and a in self.game and not self.forbidden(p, a):
                    self.q2p[a] = p
                    self.p2q[p].add(a)
                    self.info[a] = ["variant", None, f"sibling of {mapped[0]:08x}"]
                    n += 1
        return n

    # ---------------------------------------------------------------- confidence
    def finalize(self):
        line_c = {}
        for p in self.pc_game:
            c = self.line_candidates(p)
            if c:
                line_c[p] = c
        order = sorted(self.q2p, key=lambda q: self.info[q][0] == "variant")
        for q in order:
            p = self.q2p[q]
            method = self.info[q][0]
            s, ev = self.similarity(p, q, detail=True)
            indep = 0
            if method != "string" and any(x.startswith("str") and "disjoint" not in x and "missing" not in x for x in ev):
                indep += 1
            if method != "line" and p in line_c and q in line_c[p]:
                indep += 1
            if method != "vtable" and self.vt_votes.get((p, q)):
                indep += 1
            if any(x.startswith("calls+") and not x.startswith("calls+0") for x in ev):
                indep += 0.5
            contra = any(x in ("str-disjoint", "flt-disjoint") or x.startswith("line-far") for x in ev) or s < -1
            if method == "variant":
                conf = self.info[self.q2p_sibling(q)][3] if self.q2p_sibling(q) else "medium"
            elif method in ("reviewed", "sitable"):
                conf = "high"     # a hand review, or the exact table position
            elif contra:
                conf = "low"
            elif method in ("string", "line", "vtable", "vtref") and (indep >= 1 or s >= 6):
                conf = "high"
            elif method in ("string", "line", "vtable", "vtref"):
                conf = "medium"
            elif indep >= 1.5 or s >= 7:
                conf = "high"
            elif s >= 3:
                conf = "medium"
            else:
                conf = "low"
            self.info[q] = [method, s, ";".join(ev), conf]

    def q2p_sibling(self, q):
        m = re.search(r"sibling of ([0-9a-f]+)", self.info[q][2] or "")
        if m:
            a = int(m.group(1), 16)
            if a in self.info and len(self.info[a]) > 3:
                return a
        return None


# ----------------------------------------------------------------------------------------------
def subsystem(path):
    parts = path.split("/")
    if parts and parts[0] == "src":
        parts = parts[1:]
    return "/".join(parts[:2]) if len(parts) > 2 else "/".join(parts[:1])


def main():
    pc = load_pc()
    ps2 = load_ps2()
    pvt = load_pc_vtables()
    qvt = load_ps2_vtables()
    cat = classify_pc(pc, pvt)
    M = Mapper(pc, ps2, cat)
    M.setup_tables(load_pc_data_words(pc), load_ps2_data_words(ps2))
    M.setup_classes(pvt, qvt)
    log = []

    def step(name, n):
        log.append(f"{name:28s} +{n:6d}  total {len(M.q2p):6d}")
        print(log[-1], flush=True)

    step("reviewed (overrides.tsv)", M.apply_overrides(load_overrides()))
    step("sitable (script interfaces)", M.anchor_sitable())
    step("string", M.anchor_strings())
    step("line", M.anchor_lines())
    n, nclass = M.anchor_vtables(pvt, qvt)
    step(f"vtable ({nclass} classes, {len(M.slot_moves)} slot moves)", n)
    print(sorted(M.slot_moves.items())[:40])
    step("vtref (ctor/dtor by stored vtable)", M.anchor_vtrefs())
    step("strset", M.anchor_string_sets())
    step("variant", M.add_variants())
    for it in range(12):
        g = M.learn_globals()
        a = M.propagate_calls()
        step(f"callgraph {it} ({g} globals)", a)
        b = M.propagate_order()
        step(f"order {it}", b)
        c = M.anchor_string_sets()
        step(f"strset {it}", c)
        n2, _ = M.anchor_vtables(pvt, qvt)
        step(f"vtable {it}", n2)
        t = M.propagate_tables()
        step(f"datatable {it}", t)
        t += M.anchor_vtrefs()
        v = M.add_variants()
        if a + b + c + n2 + t == 0:
            break
    step("variant", M.add_variants())
    step("prune (contradicted by callees)", -M.prune())
    for it in range(3):
        a = M.propagate_calls()
        b = M.propagate_order()
        step(f"after prune {it}", a + b)
        if a + b == 0:
            break
    n = M.prune()
    step("prune again", -n)
    step("variant", M.add_variants())
    M.finalize()
    M.attribute_files()
    xc = M.cross_check(pvt, qvt)
    write_outputs(M, cat, log, xc)


PC_ONLY_HINTS = ("_wintel", "wintel", "d3d", "directsound", "dinput", "winmain", "/pc/", "_pc", "znet",
                 "online", "lobby", "keyboard", "mouse")


def final_categories(M, cat):
    """Final PC category of every function after mapping:
    matched; first-party:ps2-file (unmatched, its file has PS2 functions); first-party:pc-only-file
    (its __FILE__ or file guess names a file the PS2 build lacks); first-party:pc-only-class (in a
    vtable of an RTTI class with no PS2 vtable); unattributed (first-party candidate with no file or
    class evidence); and the non-game kinds (eh-funclet, thunk, import, static-init, lib:*)."""
    ps2_files = {f.file for f in M.ps2.values()}
    out = {}
    for a, f in M.pc.items():
        c = cat.get(a, f.kind)
        if M.p2q.get(a):
            out[a] = "matched"
        elif c in ("game", "unclassified"):
            fg = M.pcfile.get(a)
            if fg:
                out[a] = "first-party:ps2-file" if fg in ps2_files else "first-party:pc-only-file"
            elif M.pc_cls.get(a) and not (M.pc_cls[a] & M.ps2_cls_all):
                out[a] = "first-party:pc-only-class"
            elif any(not x.endswith(".h") for x in f.paths) or f.sites:
                out[a] = "first-party:pc-only-file"
            else:
                out[a] = "unattributed"
        else:
            out[a] = c
    return out


def write_outputs(M, cat, log, xc):
    pc, ps2 = M.pc, M.ps2
    fcat = final_categories(M, cat)
    with open(OUT / "mapping.tsv", "w", encoding="utf-8") as fo:
        fo.write("pc_addr\tps2_addr\tps2_name\tsrc_file\tmethod\tconfidence\tscore\trelation\tevidence\tchecks\n")
        for q in sorted(M.q2p, key=lambda q: (M.q2p[q], q)):
            p = M.q2p[q]
            method, s, ev, conf = M.info[q]
            chk = ",".join(f"{k}{'+' if ok else '-'}" for k, ok in sorted(M.check_detail.get(q, {}).items()))
            rel = M.relation(p, q)
            fo.write(f"{p:08x}\t{q:08x}\t{ps2[q].name}\t{ps2[q].unit}\t{method}\t{conf}\t{s:.1f}\t{rel}\t{ev}\t{chk}\n")
    # PC class guesses from vtables
    vt_cls = collections.defaultdict(set)
    for name, addr, off, slots in load_pc_vtables():
        m = re.match(r"\.\?A[VU](.*)@@$", name)
        for s in slots:
            vt_cls[s].add(m.group(1) if m else name)
    with open(OUT / "pc-classes.tsv", "w", encoding="utf-8") as fo:
        fo.write("pc_addr\tsize\tcategory\tpre_category\tmatched\n")
        for a in sorted(pc):
            fo.write(f"{a:08x}\t{pc[a].size}\t{fcat[a]}\t{cat.get(a, pc[a].kind)}\t{int(bool(M.p2q.get(a)))}\n")
    with open(OUT / "unmatched_pc.tsv", "w", encoding="utf-8") as fo:
        fo.write("pc_addr\tsize\tcategory\tfile_guess\tfile_evidence\tclass_guess\tstrings\n")
        for a in sorted(pc):
            if M.p2q.get(a):
                continue
            c = cat.get(a, pc[a].kind)
            if c in ("eh-funclet", "thunk", "import"):
                continue
            fg = M.pcfile.get(a) or ""
            fe = "anchor" if a in M.pcfile_anchor else ("gap-fill" if fg else "")
            cls = ",".join(sorted(vt_cls.get(a, ())))[:200]
            strs = " | ".join(re.sub(r"[\t\r\n]+", " ", s)[:60] for s in pc[a].strings[:4])
            fo.write(f"{a:08x}\t{pc[a].size}\t{fcat[a]}\t{fg}\t{fe}\t{cls}\t{strs}\n")
    with open(OUT / "unmatched_ps2.tsv", "w", encoding="utf-8") as fo:
        fo.write("ps2_addr\tsize\tname\tsrc_file\treason\n")
        for a in sorted(M.game):
            if a in M.q2p:
                continue
            f = ps2[a]
            reason = ""
            if f.unit.endswith(".si.cpp") or "/ScriptInterfaces/" in f.unit:
                reason = "script-interface helper (not a ScriptInterfaces entry)"
            elif "_ps2/" in f.unit or "ps2" in f.unit.split("/")[-1]:
                reason = "ps2-platform-file"
            elif f.size <= 8:
                reason = "trivial (likely ICF-folded or inlined on PC)"
            elif f.name.startswith(("__static_initialization", "_GLOBAL__", "__tcf")):
                reason = "compiler-generated"
            fo.write(f"{a:08x}\t{f.size}\t{f.name}\t{f.unit}\t{reason}\n")
    # stats
    L = []
    L.append("PC/PS2 function mapping (tools/pccompare/build_mapping.py)\n")
    L.append("== stages ==")
    L += log
    L.append("")
    game = M.game
    mq = [q for q in M.q2p if q in game]
    gbytes = sum(ps2[q].size for q in game)
    mbytes = sum(ps2[q].size for q in mq)
    L.append(f"in-scope PS2 functions: {len(game)}; matched {len(mq)} ({100 * len(mq) / len(game):.1f}%), "
             f"bytes {mbytes}/{gbytes} ({100 * mbytes / gbytes:.1f}%)")
    pcc = collections.Counter(fcat.values())
    L.append(f"PC functions (Ghidra): {len(pc)}, by final category:")
    for c, n in sorted(pcc.items(), key=lambda t: -t[1]):
        L.append(f"   {c:28s} {n:6d}")
    first = [a for a in pc if cat.get(a) in ("game", "unclassified")]
    nm = sum(1 for a in first if M.p2q.get(a))
    L.append(f"PC first-party candidates (everything except eh-funclet, thunk, import, static-init, lib:*): "
             f"{len(first)}; matched {nm} ({100 * nm / len(first):.1f}%)")
    multi = sum(1 for a in pc if len(M.p2q.get(a, ())) > 1)
    L.append(f"PC functions standing for several PS2 functions (ICF folds, ctor/dtor variants): {multi}")
    L.append("")
    L.append("== pairs by method and confidence ==")
    mc = collections.Counter((M.info[q][0], M.info[q][3]) for q in mq)
    for m in ("reviewed", "sitable", "string", "line", "vtable", "vtref", "strset", "datatable", "callgraph",
              "order", "variant"):
        L.append(f"   {m:10s} high {mc.get((m, 'high'), 0):6d}  medium {mc.get((m, 'medium'), 0):6d}  low {mc.get((m, 'low'), 0):6d}")
    L.append("")
    L.append("== reviewed overrides (tools/pccompare/overrides.tsv) ==")
    rows = M.override_rows
    nf = sum(1 for r in rows if r[0] == "force")
    kept = sum(1 for r in rows if r[0] == "force" and r[2] in M.q2p and M.q2p[r[2]] == r[1])
    L.append(f"   force rows {nf}: in the final mapping {kept}; PC or PS2 address unknown {len(M.override_missing)}"
             + "".join(f"\n      missing: {p and f'{p:08x}'} {q and f'{q:08x}'} {n}" for p, q, n in M.override_missing))
    nb = sum(1 for r in rows if r[0] == "forbid")
    L.append(f"   forbid rows {nb}: refused {sum(M.forbid_hits.values())} candidate pairs "
             f"({len(M.forbid_hits)} distinct)")
    L.append(f"   pairs refused because the PC function stores a PC-only RTTI vtable: {len(M.pc_only_refused)} distinct")
    for p, q in sorted(M.pc_only_refused):
        L.append(f"      {p:08x} {q:08x} {ps2[q].name}" + ("   (paired elsewhere)" if q in M.q2p else ""))
    L.append("")
    L.append("== script-interface table (PC 0x7f1d20 against PS2 ScriptInterfaces[716]) ==")
    for k, v in sorted(M.si_stats.items()):
        L.append(f"   {k:40s} {v:6d}")
    L.append("")
    L.append("== automatic cross-checks: agreeing/checked, by method and confidence ==")
    L.append("   (string: the pair is the unique-string proposal; line: the PS2 function spans the PC __LINE__;")
    L.append("    vtable: the slot vote; class: PC RTTI class and PS2 vtable class share the function)")
    for (m, c) in sorted(xc, key=lambda t: (t[0], t[1])):
        parts = []
        for k, (ok, n) in sorted(xc[(m, c)].items()):
            parts.append(f"{k} {ok}/{n} ({100 * ok / max(1, n):.0f}%)")
        L.append(f"   {m:10s} {c:6s}  " + "  ".join(parts))
    L.append("")
    L.append("== coverage per subsystem (in-scope PS2 functions) ==")
    tot = collections.Counter(subsystem(ps2[q].unit) for q in game)
    got = collections.Counter(subsystem(ps2[q].unit) for q in mq)
    totb = collections.Counter()
    gotb = collections.Counter()
    for q in game:
        totb[subsystem(ps2[q].unit)] += ps2[q].size
    for q in mq:
        gotb[subsystem(ps2[q].unit)] += ps2[q].size
    for s, n in sorted(tot.items(), key=lambda x: -x[1]):
        L.append(f"   {s:40s} {got[s]:6d}/{n:6d} {100 * got[s] / n:5.1f}%   bytes {100 * gotb[s] / max(1, totb[s]):5.1f}%")
    L.append("")
    L.append("== unmatched PC first-party functions by file guess (top 50; * = file absent on PS2) ==")
    ps2_files = {f.file for f in ps2.values()}
    uf = collections.Counter()
    star = {}
    for a in first:
        if not M.p2q.get(a):
            fg = M.pcfile.get(a) or ""
            key = "/".join(fg.split("/")[:-1]) or "?"
            uf[key] += 1
            if fg and fg not in ps2_files:
                star[key] = star.get(key, 0) + 1
    for k, n in uf.most_common(50):
        L.append(f"   {k:48s} {n:6d}" + (f"   *{star[k]}" if k in star else ""))
    L.append("")
    L.append("== unmatched PC functions in PC-only RTTI classes (class prefix, top 40) ==")
    vt_cls = collections.defaultdict(set)
    for name, addr, off, slots in load_pc_vtables():
        k = class_key(msvc_tokens(name))
        if k in M.ps2_cls_all:
            continue
        for x in slots:
            vt_cls[x].add(msvc_tokens(name)[0] if msvc_tokens(name) else name)
    cc = collections.Counter()
    for a, names in vt_cls.items():
        if a in pc and not M.p2q.get(a) and cat.get(a) in ("game", "unclassified"):
            for n in names:
                cc[n] += 1
    L.append("   " + ", ".join(f"{n} {k}" for n, k in cc.most_common(40)))
    L.append("")
    L.append("== unmatched in-scope PS2 functions by reason ==")
    rs = collections.Counter()
    for a in game:
        if a in M.q2p:
            continue
        f = ps2[a]
        if f.unit.endswith(".si.cpp") or "/ScriptInterfaces/" in f.unit:
            rs["script-interface (*.si.cpp)"] += 1
        elif "_ps2/" in f.unit or "ps2" in f.unit.split("/")[-1]:
            rs["PS2 platform file (_ps2/, *ps2*.cpp)"] += 1
        elif f.name.startswith(("__static_initialization", "_GLOBAL__", "__tcf")):
            rs["compiler-generated static init"] += 1
        elif f.size <= 8:
            rs["trivial <= 8 bytes (folded/inlined on PC)"] += 1
        elif "engine/drawing" in f.unit:
            rs["engine/drawing (PS2 renderer; PC has D3D)"] += 1
        else:
            rs["other"] += 1
    for k, n in rs.most_common():
        L.append(f"   {k:48s} {n:6d}")
    open(OUT / "stats.txt", "w", encoding="utf-8").write("\n".join(L) + "\n")
    print("\n".join(L[-60:]))


if __name__ == "__main__":
    main()
