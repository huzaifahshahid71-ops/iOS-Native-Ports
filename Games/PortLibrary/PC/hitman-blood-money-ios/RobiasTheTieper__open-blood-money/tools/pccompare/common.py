"""Shared loaders for the PC/PS2 comparison scripts (tools/pccompare/).

PC facts come from build/pc-compare/pc-raw/records.jsonl (ghidra_export.py), PS2 facts from
build/pc-compare/ps2-records.jsonl, ps2-vtables.jsonl and ps2-lines.json (ps2_records.py,
ps2_lines.py). The recon data under build/pc-recon/unpacked/ (vtables.tsv from
DumpVtables.java, exports.txt) is read as is.
"""
import collections
import json
import math
import pathlib
import re
import struct

REPO = pathlib.Path(__file__).resolve().parents[2]
OUT = REPO / "build" / "pc-compare"
RECON = REPO / "build" / "pc-recon"

# The script-interface table: PC 0x7f1d20 holds 716 code pointers in the order of the PS2
# `ScriptInterfaces[716]` (src/engine/ScriptInterfaces/scriptinterfaces.h, PS2 .data symbol
# ScriptInterfaces). See docs/development/pc-differences/platform-and-audio.md.
PC_SI_TABLE = 0x7f1d20
SI_COUNT = 716
OVERRIDES = pathlib.Path(__file__).resolve().parent / "overrides.tsv"

PATH_RE = re.compile(r"^[A-Za-z0-9_.\-]+(?:[\\/][A-Za-z0-9_.\-]+)*\.(?:cpp|c|h|hpp|inl)$", re.I)


def norm_path(p):
    p = p.replace("\\", "/").lower()
    p = re.sub(r"^(?:[a-z]:)?/*(?:code/+)?", "", p)
    if p.startswith("src/"):
        p = p[4:]
    return p


def is_path(s):
    return bool(PATH_RE.match(s)) and ("\\" in s or "/" in s)


def f32(x):
    """Round a float to float32 and return its repr, so PC and PS2 values compare exactly."""
    try:
        return repr(struct.unpack("<f", struct.pack("<f", x))[0])
    except (OverflowError, struct.error):
        return repr(x)


def int_as_float(v):
    """A 32-bit immediate that is almost certainly a float bit pattern (low mantissa bits clear)."""
    if v < 0 or v > 0xffffffff or v & 0xfff:
        return None
    e = (v >> 23) & 0xff
    if not (0x70 <= e <= 0x90):
        return None
    return struct.unpack("<f", struct.pack("<I", v))[0]


TRIVIAL_FLOATS = {f32(0.0), f32(1.0), f32(-0.0)}


class Func:
    __slots__ = ("side", "addr", "size", "name", "calls", "callsites", "vcalls", "strings", "paths",
                 "floats", "ints", "globals", "fnptrs", "datarefs", "unit", "scope", "symbol", "id",
                 "debug_path", "lines", "sites", "insns", "thunk", "kind", "file", "file_anchor",
                 "callers", "extcalls", "signature")

    def __init__(self, side):
        self.side = side
        self.callers = []
        self.sites = []
        self.lines = {}
        self.file = None
        self.file_anchor = False
        self.kind = "code"
        self.extcalls = []


def _vt_off(op):
    m = re.search(r"\[(?:E[A-Z]{2})(?:_\+_0x([0-9a-f]+))?\]$", op)
    if m:
        return int(m.group(1) or "0", 16)
    return None


def load_pc():
    funcs = {}
    for line in open(OUT / "pc-raw" / "records.jsonl", encoding="utf-8"):
        r = json.loads(line)
        f = Func("pc")
        f.addr = int(r["addr"], 16)
        f.size = r["size"]
        f.insns = r["insns"]
        f.name = r["name"]
        f.thunk = r["thunk"]
        f.calls, f.callsites, f.vcalls = [], [], []
        for c, args in zip(r["calls"], r.get("callargs", [[]] * len(r["calls"]))):
            tgt, site = c.rsplit("@", 1)
            tail = tgt.startswith("tail:")
            if tail:
                tgt = tgt[5:]
            if tgt.startswith("ind:"):
                off = _vt_off(tgt[4:])
                if off is not None:
                    f.vcalls.append(off)
                continue
            if tgt.startswith("ext:"):
                f.extcalls.append(tgt[4:])
                continue
            if tgt.startswith("ptr:"):
                continue
            f.calls.append(int(tgt, 16))
            f.callsites.append((int(site, 16), tail, args))
        strs = [s for s in r["strings"]]
        f.paths = sorted({norm_path(s) for s in strs if is_path(s)})
        f.strings = [s for s in strs if not is_path(s) and len(s) >= 2]
        fl = set()
        for x in r["floats"]:
            v = x.split("@")[0]
            try:
                fl.add(f32(float(v[1:])))
            except ValueError:
                pass
        ints = []
        for v in r["ints"]:
            fv = int_as_float(v)
            if fv is not None:
                fl.add(f32(fv))
            else:
                ints.append(v)
        f.floats = fl - TRIVIAL_FLOATS
        f.ints = ints
        f.globals = [int(g.split(":")[0], 16) for g in r["globals"]]
        f.fnptrs = [int(x, 16) for x in r["fnptrs"]]
        f.datarefs = [int(x, 16) for x in r["datarefs"]]
        # __FILE__/__LINE__ argument pairs (debug new, asserts)
        for site, tail, args in f.callsites:
            for i in range(len(args) - 1):
                a, b = args[i], args[i + 1]
                if a.startswith("s") and is_path(a[1:]) and b.startswith("i"):
                    f.sites.append((norm_path(a[1:]), int(b[1:])))
                    break
        if f.name.startswith(("Unwind@", "Catch@", "Catch_All@")):
            f.kind = "eh-funclet"
        elif f.thunk or f.name.startswith("thunk_"):
            f.kind = "thunk"
        elif "::" in f.name and f.name.split("::")[0].upper().endswith(".DLL"):
            f.kind = "import"
        funcs[f.addr] = f
    # resolve thunks in call lists
    def resolve(a, depth=0):
        f = funcs.get(a)
        if f and f.kind == "thunk" and f.thunk and not f.thunk.startswith("ext:") and depth < 5:
            return resolve(int(f.thunk, 16), depth + 1)
        return a
    for f in funcs.values():
        f.calls = [resolve(a) for a in f.calls]
    for f in funcs.values():
        for c in set(f.calls):
            if c in funcs:
                funcs[c].callers.append(f.addr)
    return funcs


def load_ps2():
    funcs = {}
    lines = json.load(open(OUT / "ps2-lines.json"))
    for line in open(OUT / "ps2-records.jsonl", encoding="utf-8"):
        r = json.loads(line)
        f = Func("ps2")
        f.addr = int(r["addr"], 16)
        f.size = r["size"]
        f.insns = f.size // 4
        f.name = r["name"]
        f.symbol = r["symbol"]
        f.id = r["id"]
        f.unit = r["unit"]
        f.debug_path = norm_path(r["debug_path"]) if r["debug_path"] else ""
        f.scope = r["scope"]
        f.signature = r.get("signature") or ""
        f.thunk = ""
        f.calls, f.callsites, f.vcalls = [], [], []
        for c in r["calls"]:
            tgt, site = c.rsplit("@", 1)
            tail = tgt.startswith("tail:")
            if tail:
                tgt = tgt[5:]
            if tgt.startswith("ind:"):
                v = tgt[4:]
                if v.lstrip("-").isdigit():
                    f.vcalls.append(int(v))
                continue
            f.calls.append(int(tgt, 16))
            f.callsites.append((int(site, 16), tail, None))
        f.strings = [s for s in r["strings"] if len(s) >= 2]
        f.paths = []
        fl = set()
        for x in r["floats"]:
            try:
                fl.add(f32(float(x.split("@")[0][1:])))
            except ValueError:
                pass
        ints = []
        for v in r["ints"]:
            fv = int_as_float(v)
            if fv is not None:
                fl.add(f32(fv))
            else:
                ints.append(v)
        f.floats = fl - TRIVIAL_FLOATS
        f.ints = ints
        f.globals = [int(g.split(":")[0], 16) for g in r["globals"]]
        f.fnptrs = [int(x, 16) for x in r["fnptrs"]]
        f.datarefs = []
        f.lines = lines.get(r["addr"], {})
        f.file = norm_path(r["unit"])
        funcs[f.addr] = f
    for f in funcs.values():
        for c in set(f.calls):
            if c in funcs:
                funcs[c].callers.append(f.addr)
    return funcs


def load_pc_vtables():
    """[(class name, vtable address, offset in class, [slot addresses])] from the recon dump."""
    out = []
    for line in open(RECON / "unpacked" / "vtables.tsv", encoding="utf-8"):
        p = line.rstrip("\n").split("\t")
        if len(p) < 4:
            continue
        slots = [int(x, 16) for x in p[3].split(",") if x]
        out.append((p[0], int(p[1], 16), int(p[2]), slots))
    return out


def load_ps2_vtables():
    return [json.loads(l) for l in open(OUT / "ps2-vtables.jsonl", encoding="utf-8")]


def size_ratio(pc, ps2):
    return math.log((pc.size + 8) / (ps2.size * 0.75 + 8))


def _cstring(data, off, base_ok=lambda o: True):
    if off < 0 or off >= len(data):
        return None
    end = data.find(b"\0", off, off + 512)
    if end < 0 or end - off < 2:
        return None
    raw = data[off:end]
    if any(c < 0x20 and c not in (9, 10, 13) or c > 0x7e for c in raw):
        return None
    return raw.decode("latin1")


def load_pc_data_words(pc):
    """{word address: ('f', function) | ('s', string)} for 4-aligned words of the PC image that
    lie outside every function body and hold a function entry or a pointer to a C string.
    The unpacked executable maps file offset = VA - 0x400000."""
    data = open(RECON / "unpacked" / "HitmanBloodMoney.unpacked.exe", "rb").read()
    base = 0x400000
    bodies = sorted((f.addr, f.addr + f.size) for f in pc.values())
    starts = [b[0] for b in bodies]
    import bisect
    out = {}
    lo, hi = 0x401000, base + len(data)
    for off in range(0x1000, len(data) - 3, 4):
        v = struct.unpack_from("<I", data, off)[0]
        if not (lo <= v < hi):
            continue
        a = base + off
        i = bisect.bisect_right(starts, a) - 1
        if i >= 0 and a < bodies[i][1]:
            continue
        if v in pc:
            out[a] = ("f", v)
        else:
            s = _cstring(data, v - base)
            if s is not None and len(s) >= 3:
                out[a] = ("s", s)
    return out


def load_ps2_data_words(ps2):
    """Same as load_pc_data_words for the PS2 .data and .rodata sections."""
    from elftools.elf.elffile import ELFFile
    e = ELFFile(open(REPO / "extracted" / "HITMAN3.ELF", "rb"))
    secs = {s.name: (s["sh_addr"], s.data()) for s in e.iter_sections()
            if s.name in (".data", ".rodata")}
    out = {}
    for name, (base, data) in secs.items():
        for off in range(0, len(data) - 3, 4):
            v = struct.unpack_from("<I", data, off)[0]
            if v in ps2:
                out[base + off] = ("f", v)
                continue
            for bn, (b2, d2) in secs.items():
                if b2 <= v < b2 + len(d2):
                    s = _cstring(d2, v - b2)
                    if s is not None and len(s) >= 3:
                        out[base + off] = ("s", s)
                    break
    return out


def load_pc_si_table():
    """The 716 PC script-interface function addresses, in table order."""
    img = open(RECON / "unpacked" / "HitmanBloodMoney.unpacked.exe", "rb").read()
    return list(struct.unpack_from(f"<{SI_COUNT}I", img, PC_SI_TABLE - 0x400000))


def load_ps2_si_table():
    """The 716 PS2 ScriptInterfaces entries, read from the ELF's .data."""
    from elftools.elf.elffile import ELFFile
    e = ELFFile(open(REPO / "extracted" / "HITMAN3.ELF", "rb"))
    sym = next(x for x in e.get_section_by_name(".symtab").iter_symbols() if x.name == "ScriptInterfaces")
    addr = sym["st_value"]
    for s in e.iter_sections():
        if s.name == ".data" and s["sh_addr"] <= addr < s["sh_addr"] + s["sh_size"]:
            return list(struct.unpack_from(f"<{SI_COUNT}I", s.data(), addr - s["sh_addr"]))
    raise RuntimeError("ScriptInterfaces not in .data")


def load_overrides():
    """Rows of tools/pccompare/overrides.tsv: (action, pc or None, ps2 or None, name, source, note);
    None stands for '*'."""
    out = []
    for line in open(OVERRIDES, encoding="utf-8"):
        if not line.strip() or line.startswith("#") or line.startswith("action\t"):
            continue
        a, p, q, n, src, note = (line.rstrip("\n").split("\t") + [""] * 6)[:6]
        out.append((a, None if p == "*" else int(p, 16), None if q == "*" else int(q, 16), n, src, note))
    return out
