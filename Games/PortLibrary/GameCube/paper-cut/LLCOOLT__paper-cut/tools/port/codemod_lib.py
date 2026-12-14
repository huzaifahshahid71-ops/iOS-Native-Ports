#!/usr/bin/env python3
"""Shared pieces for a code mod's import (tools/port/codemod_measure.py, tools/port/gen_codemod_syms.py): the
decomp's symbol maps (config/<version>/symbols.txt and splits.txt, main.dol's and each REL's), the GameCube's
main.dol and REL file formats, and a data symbol's type as its PC source defines it.

No game data here: only the decomp's names and addresses, and the shapes of the files. A disc's files are read
where they are (the player's own disc), never copied or kept.
"""
import os
import re
import struct

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))

SYM = re.compile(r"^(\S+) = (\.\w+):0x([0-9A-Fa-f]+); // type:(\w+)(?: size:0x([0-9A-Fa-f]+))?(.*)$")


class Sym:
    __slots__ = ("name", "section", "start", "size", "kind", "local", "tu", "string")

    def __init__(self, name, section, start, size, kind, local, string):
        self.name, self.section, self.start, self.size = name, section, start, size
        self.kind, self.local, self.string, self.tu = kind, local, string, None

    def __repr__(self):
        return f"{self.name}@{self.section}+0x{self.start:X}"


class Module:
    """One module's map: main.dol ("dol") or a REL (its area name). Sections by name (in splits.txt's order: a
    REL's section index is that order's position + 1), each section's symbols sorted by start, and the source
    files (TUs) by range."""

    def __init__(self, version, name):
        self.version, self.name = version, name
        base = os.path.join(ROOT, "config", version) if name == "dol" else os.path.join(ROOT, "config", version, name)
        self.sections, self.types = [], {}
        self.tus = {}  # section -> [(start, end, tu)]
        cur = None
        for ln in open(os.path.join(base, "splits.txt"), encoding="utf-8"):
            m = re.match(r"^\t(\.\w+)\s+type:(\w+)", ln)
            if m and cur is None:
                self.sections.append(m.group(1))
                self.types[m.group(1)] = m.group(2)
                continue
            m = re.match(r"^(\S.*):\s*$", ln)
            if m:
                cur = m.group(1) if m.group(1) != "Sections" else None
                continue
            m = re.match(r"^\t(\.\w+)\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)", ln)
            if m and cur is not None:
                self.tus.setdefault(m.group(1), []).append((int(m.group(2), 16), int(m.group(3), 16), cur))
        for v in self.tus.values():
            v.sort()
        self.syms = {}
        for ln in open(os.path.join(base, "symbols.txt"), encoding="utf-8"):
            m = SYM.match(ln)
            if not m:
                continue
            rest = m.group(6)
            s = Sym(m.group(1), m.group(2), int(m.group(3), 16), int(m.group(5) or "0", 16), m.group(4),
                    "scope:local" in rest, "data:string" in rest)
            s.tu = self.tu_at(s.section, s.start)
            self.syms.setdefault(s.section, []).append(s)
        for v in self.syms.values():
            v.sort(key=lambda s: s.start)
        self._starts = {k: [s.start for s in v] for k, v in self.syms.items()}

    def tu_at(self, section, at):
        for start, end, tu in self.tus.get(section, ()):
            if start <= at < end:
                return tu
        return None

    def section_index(self, section):
        return self.sections.index(section) + 1

    def section_name(self, index):
        return self.sections[index - 1] if 0 < index <= len(self.sections) else None

    def is_code(self, section):
        return self.types.get(section) == "code"

    def sym_at(self, section, at):
        import bisect
        starts = self._starts.get(section, [])
        i = bisect.bisect_right(starts, at) - 1
        while i >= 0:
            s = self.syms[section][i]
            if s.start <= at < s.start + max(s.size, 1):
                return s
            if s.start + max(s.size, 1) <= at:
                return None
            i -= 1
        return None

    def source_path(self, tu):
        """The PC source of a TU (src/... or rels/<area>/src/...), or None."""
        if tu is None:
            return None
        for p in ([os.path.join(ROOT, "src", tu), os.path.join(ROOT, "libs", tu)] if self.name == "dol"
                  else [os.path.join(ROOT, "rels", self.name, "src", tu)]):
            if os.path.exists(p):
                return p
        return None


_SRC_CACHE = {}


def source_text(path):
    if path not in _SRC_CACHE:
        _SRC_CACHE[path] = open(path, encoding="utf-8", errors="replace").read() if path else ""
    return _SRC_CACHE[path]


_DEFS = {}
_DEF = re.compile(r"^(static\s+)?(?:const\s+)?(?:struct\s+)?(\w+)\s+(?:const\s+)?(\*\s*)?(\w+)\s*((?:\[[^\]]*\])*)\s*(=|;)",
                  re.M)
_EVT = re.compile(r"^(static\s+)?EVT_BEGIN\(\s*(\w+)\s*\)", re.M)


def _defs(path):
    """name -> (type token, element count or None for [], static) of a source's file-scope variables."""
    if path not in _DEFS:
        out = {}
        text = source_text(path)
        for m in _EVT.finditer(text):
            out[m.group(2)] = ("EvtWord", None, bool(m.group(1)))
        for m in _DEF.finditer(text):
            token, name = m.group(2), m.group(4)
            if token in ("return", "extern", "typedef", "else", "goto", "case") or name in out and                     out[name][1] is not None:
                continue
            if m.group(3):
                token += "*"
            dims = re.findall(r"\[([^\]]*)\]", m.group(5))
            count = 1
            for d in dims:
                try:
                    count = count * int(d.strip(), 0)
                except ValueError:
                    count = None
                    break
            out[name] = (token, count, bool(m.group(1)) or (name in out and out[name][2]))
        _DEFS[path] = out
    return _DEFS[path]


def def_type(path, name):
    """(type token, element count or None for [], static) of a file-scope variable as its PC source defines or
    declares it, or None. EVT_BEGIN(name) is an EvtWord array."""
    if not path:
        return None
    return _defs(path).get(name)


# ---- main.dol -------------------------------------------------------------------------------------------------

class Dol:
    def __init__(self, data):
        self.data = data
        self.secs = []  # (file offset, address, size)
        for i in range(18):
            off, addr, size = struct.unpack_from(">I", data, i * 4)[0], struct.unpack_from(">I", data, 0x48 + i * 4)[0], \
                struct.unpack_from(">I", data, 0x90 + i * 4)[0]
            if size:
                self.secs.append((off, addr, size))

    def byte(self, a):
        for off, addr, size in self.secs:
            if addr <= a < addr + size:
                return self.data[off + a - addr]
        return None

    def write(self, a, b):
        for k, v in enumerate(b):
            for off, addr, size in self.secs:
                if addr <= a + k < addr + size:
                    self.data[off + a + k - addr] = v
                    break
            else:
                return False
        return True

    def ranges(self):
        for off, addr, size in self.secs:
            yield addr, size, off


# ---- REL ------------------------------------------------------------------------------------------------------

R_PPC_ADDR32, R_DOLPHIN_NOP, R_DOLPHIN_SECTION, R_DOLPHIN_END = 1, 201, 202, 203


class Rel:
    """A REL: its sections ((offset, size, exec) by index) and its relocations by site: (section, offset) ->
    (type, module id, target section, addend)."""

    def __init__(self, data):
        self.data = data
        (self.id, _, _, n, self.sec_at, _, _, self.version, self.bss, self.rel_at, self.imp_at,
         self.imp_size) = struct.unpack_from(">12I", data, 0)
        self.sections = {}
        for i in range(n):
            off, size = struct.unpack_from(">II", data, self.sec_at + i * 8)
            if size and off & ~3:
                self.sections[i] = (off & ~3, size, bool(off & 1))
            elif size:
                self.sections[i] = (0, size, bool(off & 1))  # (bss)
        self.relocs = {}
        for k in range(self.imp_size // 8):
            module, at = struct.unpack_from(">II", data, self.imp_at + k * 8)
            sec, offset = None, 0
            while at + 8 <= len(data):
                delta, typ, tsec, addend = struct.unpack_from(">HBBI", data, at)
                at += 8
                offset += delta
                if typ == R_DOLPHIN_END:
                    break
                if typ == R_DOLPHIN_SECTION:
                    sec, offset = tsec, 0
                    continue
                if typ == R_DOLPHIN_NOP:
                    continue
                self.relocs[(sec, offset)] = (typ, module, tsec, addend)

    def section_bytes(self, i):
        off, size, _ = self.sections.get(i, (0, 0, False))
        return self.data[off:off + size] if off else b""


RELOC_SIZE = {1: 4, 2: 4, 3: 2, 4: 2, 5: 2, 6: 2, 7: 4, 10: 4, 11: 4}


# ---- patches by address (Riivolution <memory>, Gecko) ---------------------------------------------------------

def riivolution_memory(xml):
    """A Riivolution XML's <memory offset= value= [original=]> patches: [(address, bytes, original or None)]."""
    out = []
    for m in re.finditer(r"<memory\b([^>]*)/?>", xml):
        attrs = dict(re.findall(r'(\w+)\s*=\s*"([^"]*)"', m.group(1)))
        if "offset" not in attrs or "value" not in attrs:
            continue
        try:
            addr = int(attrs["offset"], 16)
            value = bytes.fromhex(attrs["value"])
            orig = bytes.fromhex(attrs["original"]) if "original" in attrs else None
        except ValueError:
            continue
        out.append((addr, value, orig))
    return out


def gecko_writes(text):
    """A Gecko code list's plain writes (00 8-bit, 02 16-bit, 04 32-bit at 0x80xxxxxx): [(address, bytes)], and the
    count of other code lines (conditions, C2 inserted code...), which aren't writes."""
    out, other = [], 0
    for ln in text.splitlines():
        m = re.match(r"^\s*\*?\s*([0-9A-Fa-f]{8})\s+([0-9A-Fa-f]{8})\s*$", ln)
        if not m:
            continue
        a, v = int(m.group(1), 16), int(m.group(2), 16)
        op = a >> 24 & 0xFE
        addr = 0x80000000 | (a & 0x01FFFFFF)
        if op == 0x04:
            out.append((addr, struct.pack(">I", v)))
        elif op == 0x02 and v >> 16 == 0:
            out.append((addr, struct.pack(">H", v & 0xFFFF)))
        elif op == 0x00 and v >> 8 == 0:
            out.append((addr, bytes([v & 0xFF])))
        else:
            other += 1
    return out, other
