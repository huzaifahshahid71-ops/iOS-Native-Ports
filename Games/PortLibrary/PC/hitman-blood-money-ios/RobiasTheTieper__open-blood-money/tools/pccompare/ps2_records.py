"""PS2 side of the PC/PS2 comparison: per-function facts from extracted/HITMAN3.ELF.

For every function range in tools/config/source-tree.json this writes one JSON object per line
to build/pc-compare/ps2-records.jsonl with the same kind of facts that
tools/pccompare/ghidra/ExportPcFunctions.java exports for the PC executable:

    addr, size, id, name (display name), symbol (mangled), unit (src/ file), debug_path,
    scope (game/sdk/runtime/third_party/unclassified, from tools/matching/scope.py),
    calls     ["<target hex>@<site>", "tail:<target>@<site>", "ind:<offset>@<site>"] in address order
    strings   C strings addressed through lui/addiu (or lui + load) pairs
    floats    "f<value>@<addr>" for lwc1 from data, "f<value>@imm" for lui[/ori] + mtc1
    ints      32-bit lui/ori constants that are not addresses, li immediates
    globals   "<addr>:<symbol>" data addresses that are not strings (":w" for stores)
    fnptrs    function addresses materialised with lui/addiu (callbacks, vtables are separate)

It also writes build/pc-compare/ps2-vtables.jsonl: one object per _ZTV symbol with its
sub-tables (offset-to-top, slot function addresses), from the ELF data.

The address tracking is a linear sweep over each function: `lui` sets a register's high half,
`addiu`/`ori`/loads/stores through it complete the address, `addu` keeps the base (array
indexing), any other write forgets it. That is how GCC 3.2 -G0 materialises every data address.

usage: python -I tools/pccompare/ps2_records.py
"""
import json
import pathlib
import struct
import sys

from elftools.elf.elffile import ELFFile

REPO = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(REPO / "tools"))
from matching.scope import classify_function, load_scope  # noqa: E402

OUT = REPO / "build" / "pc-compare"


def load_elf():
    f = open(REPO / "extracted" / "HITMAN3.ELF", "rb")
    e = ELFFile(f)
    secs = []
    for s in e.iter_sections():
        if s["sh_addr"] and s["sh_size"]:
            data = s.data() if s["sh_type"] != "SHT_NOBITS" else None
            secs.append((s.name, s["sh_addr"], s["sh_size"], data))
    syms = {}
    funcs = {}
    objs = []
    for sym in e.get_section_by_name(".symtab").iter_symbols():
        if not sym.name or sym["st_shndx"] == "SHN_UNDEF":
            continue
        t = sym["st_info"]["type"]
        if t == "STT_FUNC":
            funcs.setdefault(sym["st_value"], sym.name)
        elif t == "STT_OBJECT":
            syms.setdefault(sym["st_value"], sym.name)
            objs.append((sym.name, sym["st_value"], sym["st_size"]))
        elif t == "STT_NOTYPE" and sym.name.startswith("_ZTV"):
            objs.append((sym.name, sym["st_value"], sym["st_size"]))
    return secs, syms, funcs, objs


class Mem:
    def __init__(self, secs):
        self.secs = secs

    def section(self, a):
        for name, base, size, data in self.secs:
            if base <= a < base + size:
                return name, base, data
        return None, None, None

    def word(self, a):
        _, base, data = self.section(a)
        if data is None:
            return None
        return struct.unpack_from("<I", data, a - base)[0]

    def cstring(self, a):
        name, base, data = self.section(a)
        if data is None or name in (".text", ".vutext"):
            return None
        off = a - base
        end = data.find(b"\0", off, off + 1024)
        if end < 0 or end - off < 3:
            return None
        raw = data[off:end]
        if any(c < 0x20 and c not in (9, 10, 13) or c > 0x7e for c in raw):
            return None
        return raw.decode("latin1")


def sx(v):
    return v - 0x10000 if v & 0x8000 else v


LOADS = {0x20: 1, 0x24: 1, 0x21: 2, 0x25: 2, 0x23: 4, 0x27: 4, 0x37: 8, 0x1e: 16, 0x31: 4, 0x36: 4}
STORES = {0x28, 0x29, 0x2b, 0x3f, 0x1f, 0x39, 0x3e}


def analyse(mem, start, size, funcs, syms, text):
    tbase = text[1]
    tdata = text[3]
    hi = {}       # reg -> high half (lui)
    lw_from = {}  # reg -> displacement of the load that defined it
    calls, strs, floats, ints, globs, fnptrs = [], [], [], [], [], []

    def data_ref(addr, kind, reg_dest=None):
        name, base, data = mem.section(addr)
        if name is None:
            return False
        if name in (".text",):
            if addr in funcs and not (start <= addr < start + size):
                fnptrs.append(f"{addr:08x}")
            return True
        if kind == "lwc1" and data is not None:
            v = struct.unpack("<f", struct.pack("<I", mem.word(addr & ~3)))[0]
            floats.append(f"f{v!r}@{addr:08x}")
            return True
        if kind == "addr":
            s = mem.cstring(addr)
            if s is not None:
                strs.append(s)
                return True
        sym = syms.get(addr)
        globs.append(f"{addr:08x}" + (f":{sym}" if sym else "") + (":w" if kind == "store" else ""))
        return True

    for pc in range(start, start + size, 4):
        w = struct.unpack_from("<I", tdata, pc - tbase)[0]
        op = w >> 26
        rs = (w >> 21) & 31
        rt = (w >> 16) & 31
        rd = (w >> 11) & 31
        imm = w & 0xffff
        if op == 0x03:  # jal
            tgt = ((pc + 4) & 0xf0000000) | ((w & 0x3ffffff) << 2)
            calls.append(f"{tgt:08x}@{pc:08x}")
            continue
        if op == 0x02:  # j
            tgt = ((pc + 4) & 0xf0000000) | ((w & 0x3ffffff) << 2)
            if not (start <= tgt < start + size):
                calls.append(f"tail:{tgt:08x}@{pc:08x}")
            continue
        if op == 0:
            funct = w & 63
            if funct == 0x09:  # jalr
                off = lw_from.get(rs)
                calls.append(f"ind:{off if off is not None else 'reg'}@{pc:08x}")
                hi.pop(rd, None)
                lw_from.pop(rd, None)
                continue
            if funct == 0x08:  # jr
                if rs != 31:
                    off = lw_from.get(rs)
                    if off is not None:
                        calls.append(f"tail:ind:{off}@{pc:08x}")
                continue
            if funct in (0x21, 0x2d) and (rs in hi or rt in hi) and rd != 0:  # addu/daddu keeps a base
                h = hi.get(rs, hi.get(rt))
                hi[rd] = h
                lw_from.pop(rd, None)
                continue
            if rd:
                hi.pop(rd, None)
                lw_from.pop(rd, None)
            continue
        if op == 0x0f:  # lui
            hi[rt] = imm << 16
            lw_from.pop(rt, None)
            continue
        if op in (0x09, 0x19):  # addiu/daddiu
            if rs in hi:
                a = (hi[rs] + sx(imm)) & 0xffffffff
                if not data_ref(a, "addr"):
                    ints.append(a)
                if rt != rs:
                    hi.pop(rt, None)
                else:
                    hi.pop(rt, None)
            else:
                if rs == 0 and rt:
                    ints.append(sx(imm) & 0xffffffff)
                hi.pop(rt, None)
            lw_from.pop(rt, None)
            continue
        if op == 0x0d:  # ori
            if rs in hi:
                v = hi[rs] | imm
                if not data_ref(v, "addr"):
                    ints.append(v)
                    hi.pop(rt, None)
                    hi[("ori", rt)] = v
                else:
                    hi.pop(rt, None)
            else:
                if rs == 0 and rt:
                    ints.append(imm)
                hi.pop(rt, None)
            lw_from.pop(rt, None)
            continue
        if op == 0x11 and rs == 4:  # mtc1 rt -> fs
            if rt in hi or ("ori", rt) in hi:
                v = hi.get(("ori", rt), hi.get(rt))
                f = struct.unpack("<f", struct.pack("<I", v))[0]
                floats.append(f"f{f!r}@imm")
            elif rt == 0:
                floats.append("f0.0@imm")
            continue
        if op in LOADS or op in STORES:
            if rs in hi:
                a = (hi[rs] + sx(imm)) & 0xffffffff
                data_ref(a, "lwc1" if op == 0x31 else ("store" if op in STORES else "load"))
            if op in LOADS and op not in (0x31, 0x36):
                if rs == 29 or rs == 30:
                    lw_from.pop(rt, None)
                else:
                    lw_from[rt] = sx(imm)
                hi.pop(rt, None)
            continue
        if op in (0x0c, 0x0a, 0x0b, 0x0e, 0x18):  # andi, slti, sltiu, xori, daddi
            if op in (0x0a, 0x0b) and rs == 0:
                pass
            if imm > 0xff:
                ints.append(imm)
            hi.pop(rt, None)
            lw_from.pop(rt, None)
            continue
        if op in (0x04, 0x05, 0x06, 0x07, 0x14, 0x15, 0x16, 0x17, 0x01, 0x11, 0x12):
            continue
        if rt:
            hi.pop(rt, None)
            lw_from.pop(rt, None)
    return calls, strs, floats, ints, globs, fnptrs


def vtables(mem, objs, funcs):
    out = []
    for name, addr, size in objs:
        if not name.startswith("_ZTV") or size < 8:
            continue
        words = [mem.word(addr + 4 * i) for i in range(size // 4)]
        subs = []
        i = 0
        while i + 1 < len(words):
            off2top = words[i]
            if words[i + 1] != 0 and i == 0:
                break
            j = i + 2
            slots = []
            while j < len(words):
                if j + 1 < len(words) and words[j] != 0 and words[j] not in funcs and words[j + 1] == 0 \
                        and words[j] >= 0x80000000:
                    break
                slots.append(f"{words[j]:08x}")
                j += 1
            o = off2top - (1 << 32) if off2top >= 0x80000000 else off2top
            subs.append({"offset": -o, "slots": slots})
            i = j
        out.append({"symbol": name, "addr": f"{addr:08x}", "size": size, "subs": subs})
    return out


def main():
    secs, syms, funcs, objs = load_elf()
    mem = Mem(secs)
    text = next(s for s in secs if s[0] == ".text")
    tree = json.load(open(REPO / "tools/config/source-tree.json"))
    scope = load_scope()
    OUT.mkdir(parents=True, exist_ok=True)
    rows = [r for r in tree["ranges"] if r["kind"] == "function"]
    starts = {r["address"] for r in rows}
    allf = dict(funcs)
    for r in rows:
        allf.setdefault(r["address"], r["symbol"])
    with open(OUT / "ps2-records.jsonl", "w", encoding="utf-8") as fo:
        for r in rows:
            a, n = r["address"], r["size"]
            if not (text[1] <= a < text[1] + text[2]):
                continue
            calls, strs, floats, ints, globs, fnptrs = analyse(mem, a, n, allf, syms, text)
            fo.write(json.dumps({
                "addr": f"{a:08x}", "size": n, "id": r["id"], "name": r.get("display_name", r["symbol"]),
                "symbol": r["symbol"], "unit": r["source"], "debug_path": r.get("debug_path", ""),
                "scope": classify_function(r, scope), "signature": r.get("signature", ""),
                "calls": calls, "strings": strs, "floats": floats, "ints": ints, "globals": globs,
                "fnptrs": fnptrs}) + "\n")
    with open(OUT / "ps2-vtables.jsonl", "w", encoding="utf-8") as fo:
        for v in vtables(mem, objs, starts | set(funcs)):
            fo.write(json.dumps(v) + "\n")
    print(f"wrote {len(rows)} PS2 function records and vtables to {OUT}")


if __name__ == "__main__":
    main()
