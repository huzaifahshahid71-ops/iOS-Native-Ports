#!/usr/bin/env python3
"""How much of a code mod is data and how much is code, by symbol: a modded main.dol, modded RELs, a Riivolution
XML's <memory> patches and Gecko codes, each compared with the player's own disc (read in place) and mapped onto the
decomp's symbols (config/<version>/symbols.txt and splits.txt).

Each changed byte range is put in one of:
  data        a data symbol whose type Paper Cut's build has (a struct the reflection knows, a number, an evt
              script's words): its bytes can be imported (port/mods/code_import.cpp)
  data-ptr    a pointer inside data (a REL relocation that differs, or a word in main.dol that is or becomes an
              address): not imported
  data-other  data of a type the import can't map (a union, a struct the reflection lacks), or unnamed data (string
              literals, @-constants)
  code-imm    an instruction whose immediate alone changed (li/addi/addis/cmpwi/cmplwi/ori/andi./mulli/subfic)
  code-branch a branch made a nop, a nop made a branch, or a branch's condition or target changed
  code        any other change to an instruction (or code the mod adds)
  outside     bytes outside every symbol (added code or data)

  codemod_measure.py [--version G8ME01] [--disc DIR] [--json] [--all] MOD...

MOD: a modded file (main.dol, x.rel), a folder holding them (as the disc lays them out, sys/main.dol and
files/rel/x.rel, or flat), a Riivolution .xml or a Gecko .txt. --disc: the player's extracted disc (default
orig/<version> of this repo or of its main checkout). --all lists every symbol (default: the 40 largest).
"""
import argparse
import json
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import codemod_lib as L  # noqa: E402

# the struct types the reflection can map (tools/port/gen_reflect.py's types; reflect.spec "type" lines)
STRUCTS = None


def known_structs():
    global STRUCTS
    if STRUCTS is None:
        STRUCTS = set()
        spec = os.path.join(L.ROOT, "port", "mods", "reflect.spec")
        for ln in open(spec, encoding="utf-8"):
            p = ln.split("#", 1)[0].split()
            if len(p) == 3 and p[0] == "type":
                STRUCTS.add(p[1])
        STRUCTS |= {"BattleWeapon", "ItemData", "PoseTableEntry", "BattleUnitKind", "Vec"}
    return STRUCTS


SCALARS = {"s8", "u8", "s16", "u16", "s32", "u32", "f32", "f64", "int", "float", "double", "char", "EvtWord",
           "BOOL", "short", "long"}


def importable_type(t):
    if t is None:
        return False
    token = t[0]
    return token in SCALARS or token in known_structs() or token in ("char*", "const char*")


def find_disc(version, disc):
    for d in ([disc] if disc else [os.path.join(L.ROOT, "orig", version),
                                   os.path.join(os.path.dirname(L.ROOT), "ttyd-port", "orig", version)]):
        if d and os.path.exists(os.path.join(d, "sys", "main.dol")):
            return d
    sys.exit("codemod_measure: no extracted disc (sys/main.dol, files/rel/) found; pass --disc")


def collect(mods):
    """-> {"dol": bytes or None, "rels": {area: bytes}, "memory": [(addr, bytes, orig)], "gecko": [(addr, bytes)],
    "gecko_other": n}"""
    out = {"dol": None, "rels": {}, "memory": [], "gecko": [], "gecko_other": 0}

    def one(path):
        low = path.lower()
        if low.endswith(".dol"):
            out["dol"] = open(path, "rb").read()
        elif low.endswith(".rel"):
            out["rels"][os.path.basename(low)[:-4]] = open(path, "rb").read()
        elif low.endswith(".xml"):
            out["memory"] += L.riivolution_memory(open(path, encoding="utf-8", errors="replace").read())
        elif low.endswith(".txt") or low.endswith(".ini"):
            w, o = L.gecko_writes(open(path, encoding="utf-8", errors="replace").read())
            out["gecko"] += w
            out["gecko_other"] += o

    for m in mods:
        if os.path.isdir(m):
            for dp, _, fs in os.walk(m):
                for f in fs:
                    one(os.path.join(dp, f))
        else:
            one(m)
    return out


# ---- instructions ---------------------------------------------------------------------------------------------

IMM_OPS = {7: "mulli", 8: "subfic", 10: "cmplwi", 11: "cmpwi", 14: "addi/li", 15: "addis/lis", 24: "ori", 25: "oris",
           26: "xori", 28: "andi.", 29: "andis."}
NOP = 0x60000000


def classify_insn(old, new):
    """'code-imm' (with the op), 'code-branch' or 'code'."""
    po, pn = old >> 26, new >> 26
    if po == pn and po in IMM_OPS and (old & 0xFFFF0000) == (new & 0xFFFF0000):
        return "code-imm", IMM_OPS[po]
    branchy = (16, 18)
    if (po in branchy and new == NOP) or (old == NOP and pn in branchy) or (po in branchy and pn in branchy) or \
            (po == 16 and pn == 18) or (po == 18 and pn == 16):
        return "code-branch", None
    return "code", None


# ---- the diff -------------------------------------------------------------------------------------------------

class Report:
    def __init__(self):
        self.by_sym = {}  # (module, symbol) -> {"cls":{cls:bytes}, "tu":..., "type":..., "ops": set}
        self.totals = {}

    def add(self, module, sym, cls, n, tu=None, typ=None, op=None):
        key = (module, sym)
        e = self.by_sym.setdefault(key, {"cls": {}, "tu": tu, "type": typ, "ops": set()})
        e["cls"][cls] = e["cls"].get(cls, 0) + n
        if op:
            e["ops"].add(op)
        self.totals[cls] = self.totals.get(cls, 0) + n


def data_class(mod, sym, ptr):
    if ptr:
        return "data-ptr"
    if sym is None:
        return "outside"
    if sym.name.startswith("@") or sym.string or sym.local and sym.name.startswith("lbl_"):
        return "data-other"
    t = L.def_type(mod.source_path(sym.tu), sym.name)
    return "data" if importable_type(t) else "data-other"


def sym_type(mod, sym):
    if sym is None:
        return None
    t = L.def_type(mod.source_path(sym.tu), sym.name)
    return None if t is None else t[0] + ("[]" if t[1] != 1 else "")


def diff_words(report, modname, mod, section, base, old, new, ptr_sites, code):
    """old/new: a section's bytes (new may be longer: added bytes are 'outside'); base: the section's start (an
    address for main.dol, 0 for a REL); ptr_sites: offsets in the section that hold a pointer in either."""
    n = min(len(old), len(new))
    k = 0
    while k < n:
        if old[k] == new[k] and k not in ptr_sites:
            k += 1
            continue
        if k in ptr_sites and old[k:k + 4] == new[k:k + 4] and not ptr_sites[k]:
            k += 1
            continue
        w = k & ~3
        sym = mod.sym_at(section, base + w)
        name = sym.name if sym else f"{section}+0x{base + w:X}"
        if code:
            if w + 4 <= n:
                o, nw = struct.unpack_from(">I", old, w)[0], struct.unpack_from(">I", new, w)[0]
                cls, op = classify_insn(o, nw) if o != nw else ("code", None)
            else:
                cls, op = "code", None
            if w in ptr_sites and ptr_sites[w]:
                cls, op = "code", None
            report.add(modname, name, cls, 4, sym.tu if sym else None, "function", op)
            k = w + 4
        else:
            ptr = (w in ptr_sites and ptr_sites[w])
            report.add(modname, name, data_class(mod, sym, ptr), 1, sym.tu if sym else None, sym_type(mod, sym))
            k += 1
    if len(new) > len(old):
        report.add(modname, f"{section} (added)", "outside", len(new) - len(old))


def measure_dol(report, version, clean, modded):
    mod = L.Module(version, "dol")
    a, b = L.Dol(bytearray(clean)), L.Dol(bytearray(modded))
    # each DOL section by the decomp's section it holds (its first TU range's section)
    for (o_off, o_addr, o_size), (m_off, m_addr, m_size) in zip(a.secs, b.secs):
        if o_addr != m_addr:
            report.add("dol", f"section at 0x{m_addr:08X} (moved)", "outside", m_size)
            continue
        section = next((s for s, rs in mod.tus.items() for (st, en, _) in rs if st <= o_addr < en), None)
        old, new = bytes(a.data[o_off:o_off + o_size]), bytes(b.data[m_off:m_off + m_size])
        # main.dol has no relocations: a data word that is or becomes an address in RAM is a pointer
        ptr = {}
        if section and not mod.is_code(section):
            for w in range(0, min(len(old), len(new)) - 3, 4):
                ov, nv = struct.unpack_from(">I", old, w)[0], struct.unpack_from(">I", new, w)[0]
                if ov != nv and (0x80000000 <= ov < 0x81800000 or 0x80000000 <= nv < 0x81800000):
                    ptr[w] = True
        diff_words(report, "dol", mod, section or "?", o_addr, old, new, ptr, section is not None and
                   mod.is_code(section))
    for (m_off, m_addr, m_size) in b.secs[len(a.secs):]:
        report.add("dol", f"section at 0x{m_addr:08X} (added)", "outside", m_size)


def measure_rel(report, version, area, clean, modded):
    try:
        mod = L.Module(version, area)
    except FileNotFoundError:
        report.add(area, "(no symbol map)", "outside", len(modded))
        return
    a, b = L.Rel(clean), L.Rel(modded)
    for i, (off, size, exe) in sorted(b.sections.items()):
        section = mod.section_name(i)
        if section is None or off == 0:
            continue
        old, new = a.section_bytes(i), b.section_bytes(i)
        sites = {}
        for (sec, at), r in list(a.relocs.items()) + list(b.relocs.items()):
            if sec == i:
                differs = a.relocs.get((sec, at)) != b.relocs.get((sec, at))
                w = at & ~3
                sites[w] = sites.get(w, False) or differs
        diff_words(report, area, mod, section, 0, old, new, sites, exe)


def apply_patches(clean_dol, patches):
    d = L.Dol(bytearray(clean_dol))
    missed = 0
    for addr, value in patches:
        if not d.write(addr, value):
            missed += 1
    return bytes(d.data), missed


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--version", default="G8ME01")
    ap.add_argument("--disc")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--all", action="store_true")
    ap.add_argument("mods", nargs="+")
    a = ap.parse_args()
    disc = find_disc(a.version, a.disc)
    got = collect(a.mods)
    report = Report()
    clean_dol = open(os.path.join(disc, "sys", "main.dol"), "rb").read()
    notes = []
    dol = got["dol"]
    by_address = [(addr, v) for addr, v, _ in got["memory"]] + got["gecko"]
    if by_address:
        dol, missed = apply_patches(dol or clean_dol, by_address)
        if missed:
            notes.append(f"{missed} patches by address outside main.dol (a REL's memory, or nothing): not mapped")
    if got["gecko_other"]:
        notes.append(f"{got['gecko_other']} Gecko lines that aren't plain writes (conditions, inserted code): code")
        report.totals["code"] = report.totals.get("code", 0) + 8 * got["gecko_other"]
    if dol is not None:
        measure_dol(report, a.version, clean_dol, dol)
    for area, data in sorted(got["rels"].items()):
        path = os.path.join(disc, "files", "rel", area + ".rel")
        if not os.path.exists(path):
            report.add(area, "(not on the disc)", "outside", len(data))
            continue
        measure_rel(report, a.version, area, open(path, "rb").read(), data)

    data = sum(v for k, v in report.totals.items() if k.startswith("data"))
    code = sum(v for k, v in report.totals.items() if k.startswith("code"))
    out = report.totals.get("outside", 0)
    total = max(1, data + code + out)
    if a.json:
        print(json.dumps({"totals": report.totals, "notes": notes, "symbols": [
            {"module": m, "symbol": s, "tu": e["tu"], "type": e["type"], "bytes": e["cls"], "ops": sorted(e["ops"])}
            for (m, s), e in sorted(report.by_sym.items())]}, indent=1))
        return 0
    print(f"changed bytes: {data + code + out} (data {data}, {100 * data // total}%; code {code}, "
          f"{100 * code // total}%; outside {out})")
    for k in sorted(report.totals):
        print(f"  {k:12} {report.totals[k]}")
    importable = report.totals.get("data", 0) + report.totals.get("code-imm", 0)
    print(f"  importable as data or a known knob candidate: {100 * importable // total}% of the bytes")
    syms = sorted(report.by_sym.items(), key=lambda kv: -sum(kv[1]["cls"].values()))
    print(f"symbols: {len(syms)}")
    for (m, s), e in syms if a.all else syms[:40]:
        cls = ", ".join(f"{k} {v}" for k, v in sorted(e["cls"].items()))
        ops = f" [{', '.join(sorted(e['ops']))}]" if e["ops"] else ""
        print(f"  {m:5} {s:40} {(e['type'] or ''):22} {cls}{ops}  ({e['tu']})")
    for n in notes:
        print("note: " + n)
    return 0


if __name__ == "__main__":
    sys.exit(main())
