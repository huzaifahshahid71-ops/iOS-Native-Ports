#!/usr/bin/env python3
"""Ahead-of-time translator for the IOP (R3000A) modules a game loads.

The desktop probe writes every IOP module it links (runtime/src/iop/kernel.cpp, link_module, PS2_IOP_CAPTURE) as the image the
module has in IOP memory right after relocation and import linking. Each image becomes C++ here: every instruction of its text
is a label, a 16 KiB stretch of text is one function, and the code does exactly what runtime/src/iop/cpu.cpp does for the same
word. On the device the IOP then runs only this compiled code (runtime/src/iop/native.cpp): a module that was not translated
stops the game with a message instead of being interpreted.

usage: iop_recomp.py <capture dir> <output dir>

A capture file is a 16-byte header (base, size, text size, 0: little-endian words) and then `size` bytes of the module's
memory. Its name is <module name>@<base in hex>.bin.
"""
from __future__ import annotations

import re
import struct
import sys
from pathlib import Path

HLE_OPCODE = 0x3F
UNIT_BYTES = 16 << 10


def fnv_words(words: list[int]) -> int:
    h = 0xCBF29CE484222325
    for w in words:
        for k in range(4):
            h = ((h ^ ((w >> (8 * k)) & 0xFF)) * 0x100000001B3) & 0xFFFFFFFFFFFFFFFF
    return h


def stub_words(words: list[int]) -> set[int]:
    """Word indices of the import stubs (as kernel.cpp link_imports finds them): their contents depend on where other modules
    were linked and on the host's library numbering, so they are read from memory when they run and left out of the hash."""
    stubs = set()
    n = len(words)
    for i in range(n - 5):
        if words[i] != 0x41E00000:
            continue
        j = i + 5
        while j + 1 < n:
            w0, w1 = words[j], words[j + 1]
            linked_j = (w0 >> 26) == 2 and w1 == 0
            hle = (w0 >> 26) == HLE_OPCODE and (w1 & 0xFFFF0000) == 0x24000000
            unlinked = w0 == 0x03E00008 and (w1 & 0xFFFF0000) == 0x24000000
            if not (linked_j or hle or unlinked):
                break
            stubs.update((j, j + 1))
            j += 2
    return stubs


def stub_starts(words: list[int]) -> set[int]:
    starts = set()
    n = len(words)
    for i in range(n - 5):
        if words[i] != 0x41E00000:
            continue
        j = i + 5
        while j + 1 < n:
            w0, w1 = words[j], words[j + 1]
            if not (((w0 >> 26) == 2 and w1 == 0) or ((w0 >> 26) == HLE_OPCODE and (w1 & 0xFFFF0000) == 0x24000000)
                    or (w0 == 0x03E00008 and (w1 & 0xFFFF0000) == 0x24000000)):
                break
            starts.add(j)
            j += 2
    return starts


def module_hash(words: list[int], stubs: set[int]) -> int:
    return fnv_words([0 if i in stubs else w for i, w in enumerate(words)])


def simm(w: int) -> int:
    v = w & 0xFFFF
    return v - 0x10000 if v & 0x8000 else v


def u32(v: int) -> str:
    return f"0x{v & 0xFFFFFFFF:08X}u"


class Unit:
    def __init__(self, module: str, base: int, words: list[int], start: int, count: int, stubs: set[int], text_words: int,
                 starts: set[int]):
        self.module, self.base, self.words = module, base, words
        self.start, self.count, self.stubs, self.text_words = start, count, stubs, text_words
        self.starts = starts
        self.lines: list[str] = []

    def addr(self, i: int) -> int:
        return self.base + 4 * i

    def label(self, a: int) -> str:
        return f"L_{a & 0xFFFFFFFF:08X}"

    def in_unit(self, a: int) -> bool:
        i = (a - self.base) // 4
        return (a - self.base) % 4 == 0 and self.start <= i < self.start + self.count

    def emit(self, text: str):
        self.lines.append("    " + text)

    # ---- one instruction (no control flow), as cpu.cpp ----
    def plain(self, w: int, pc: int) -> str | None:
        """C++ of a plain instruction, None for control flow / special cases."""
        op = w >> 26
        rs, rt, rd, sa = (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, (w >> 6) & 31
        imm = simm(w)
        R = lambda n: f"r[{n}]"

        def setr(n: int, expr: str) -> str:
            return f"r[{n}] = {expr};" if n else f"(void)({expr});"

        if op == 0:
            f = w & 63
            if f == 0x00: return setr(rd, f"{R(rt)} << {sa}u")
            if f == 0x02: return setr(rd, f"{R(rt)} >> {sa}u")
            if f == 0x03: return setr(rd, f"static_cast<std::uint32_t>(static_cast<std::int32_t>({R(rt)}) >> {sa})")
            if f == 0x04: return setr(rd, f"{R(rt)} << ({R(rs)} & 31u)")
            if f == 0x06: return setr(rd, f"{R(rt)} >> ({R(rs)} & 31u)")
            if f == 0x07: return setr(rd, f"static_cast<std::uint32_t>(static_cast<std::int32_t>({R(rt)}) >> ({R(rs)} & 31u))")
            if f == 0x0D: return f'std::fprintf(stderr, "[iop] break at 0x%08X\\n", {u32(pc)});'
            if f == 0x0F: return ";"
            if f == 0x10: return setr(rd, "c.hi")
            if f == 0x11: return f"c.hi = {R(rs)};"
            if f == 0x12: return setr(rd, "c.lo")
            if f == 0x13: return f"c.lo = {R(rs)};"
            if f == 0x18:
                return (f"{{ const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>({R(rs)})) * static_cast<std::int32_t>({R(rt)}); "
                        "c.lo = static_cast<std::uint32_t>(p); c.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); }")
            if f == 0x19:
                return (f"{{ const std::uint64_t p = static_cast<std::uint64_t>({R(rs)}) * {R(rt)}; "
                        "c.lo = static_cast<std::uint32_t>(p); c.hi = static_cast<std::uint32_t>(p >> 32); }")
            if f == 0x1A:
                return (f"{{ const auto n = static_cast<std::int32_t>({R(rs)}), d = static_cast<std::int32_t>({R(rt)}); "
                        "if (d == 0) { c.lo = n < 0 ? 1u : 0xFFFFFFFFu; c.hi = static_cast<std::uint32_t>(n); } "
                        "else if (n == INT32_MIN && d == -1) { c.lo = static_cast<std::uint32_t>(INT32_MIN); c.hi = 0; } "
                        "else { c.lo = static_cast<std::uint32_t>(n / d); c.hi = static_cast<std::uint32_t>(n % d); } }")
            if f == 0x1B:
                return (f"{{ const std::uint32_t n = {R(rs)}, d = {R(rt)}; if (d == 0) {{ c.lo = 0xFFFFFFFFu; c.hi = n; }} "
                        "else { c.lo = n / d; c.hi = n % d; } }")
            if f in (0x20, 0x21): return setr(rd, f"{R(rs)} + {R(rt)}")
            if f in (0x22, 0x23): return setr(rd, f"{R(rs)} - {R(rt)}")
            if f == 0x24: return setr(rd, f"{R(rs)} & {R(rt)}")
            if f == 0x25: return setr(rd, f"{R(rs)} | {R(rt)}")
            if f == 0x26: return setr(rd, f"{R(rs)} ^ {R(rt)}")
            if f == 0x27: return setr(rd, f"~({R(rs)} | {R(rt)})")
            if f == 0x2A: return setr(rd, f"static_cast<std::uint32_t>(static_cast<std::int32_t>({R(rs)}) < static_cast<std::int32_t>({R(rt)}))")
            if f == 0x2B: return setr(rd, f"static_cast<std::uint32_t>({R(rs)} < {R(rt)})")
            return None
        if op in (0x08, 0x09): return setr(rt, f"{R(rs)} + {u32(imm)}")
        if op == 0x0A: return setr(rt, f"static_cast<std::uint32_t>(static_cast<std::int32_t>({R(rs)}) < {imm})")
        if op == 0x0B: return setr(rt, f"static_cast<std::uint32_t>({R(rs)} < {u32(imm)})")
        if op == 0x0C: return setr(rt, f"{R(rs)} & {u32(w & 0xFFFF)}")
        if op == 0x0D: return setr(rt, f"{R(rs)} | {u32(w & 0xFFFF)}")
        if op == 0x0E: return setr(rt, f"{R(rs)} ^ {u32(w & 0xFFFF)}")
        if op == 0x0F: return setr(rt, u32((w & 0xFFFF) << 16))
        if op == 0x10:
            if rs == 0:
                v = {12: "c.status", 13: "c.cause", 14: "c.epc", 15: "0x1Fu"}.get(rd, "0u")
                return setr(rt, v)
            if rs == 4:
                if rd == 12: return f"kernel::set_status(c, {R(rt)});"
                if rd == 13: return f"c.cause = {R(rt)};"
                if rd == 14: return f"c.epc = {R(rt)};"
                return ";"
            if (w & 63) == 0x10:
                return "c.status = (c.status & ~0xFu) | ((c.status >> 2) & 0xFu);"
            return ";"
        a = f"{R(rs)} + {u32(imm)}"
        if op == 0x20: return setr(rt, f"static_cast<std::uint32_t>(static_cast<std::int8_t>(read8({a})))")
        if op == 0x21: return setr(rt, f"static_cast<std::uint32_t>(static_cast<std::int16_t>(read16({a})))")
        if op == 0x22:
            body = (f"{{ const std::uint32_t a = {a}, shift = (3u - (a & 3u)) * 8u; const std::uint32_t mem = read32(a & ~3u); "
                    f"const std::uint32_t v = (mem << shift) | (shift ? ({R(rt)} & ((1u << shift) - 1u)) : 0u); ")
            return body + (f"r[{rt}] = v; }}" if rt else "(void)v; }")
        if op == 0x23: return setr(rt, f"read32({a})")
        if op == 0x24: return setr(rt, f"static_cast<std::uint32_t>(read8({a}))")
        if op == 0x25: return setr(rt, f"static_cast<std::uint32_t>(read16({a}))")
        if op == 0x26:
            body = (f"{{ const std::uint32_t a = {a}, shift = (a & 3u) * 8u; const std::uint32_t mem = read32(a & ~3u); "
                    f"const std::uint32_t v = (mem >> shift) | (shift ? ({R(rt)} & ~(0xFFFFFFFFu >> shift)) : 0u); ")
            return body + (f"r[{rt}] = v; }}" if rt else "(void)v; }")
        if op == 0x28: return f"write8({a}, static_cast<std::uint8_t>({R(rt)}));"
        if op == 0x29: return f"write16({a}, static_cast<std::uint16_t>({R(rt)}));"
        if op == 0x2A:
            return (f"{{ const std::uint32_t a = {a}, shift = (3u - (a & 3u)) * 8u; const std::uint32_t mem = read32(a & ~3u); "
                    f"write32(a & ~3u, ({R(rt)} >> shift) | (shift ? (mem & ~(0xFFFFFFFFu >> shift)) : 0u)); }}")
        if op == 0x2B: return f"write32({a}, {R(rt)});"
        if op == 0x2E:
            return (f"{{ const std::uint32_t a = {a}, shift = (a & 3u) * 8u; const std::uint32_t mem = read32(a & ~3u); "
                    f"write32(a & ~3u, ({R(rt)} << shift) | (shift ? (mem & ((1u << shift) - 1u)) : 0u)); }}")
        if op == 0x2F: return ";"
        return None

    @staticmethod
    def is_store(w: int) -> bool:
        return (w >> 26) in (0x28, 0x29, 0x2A, 0x2B, 0x2E) or ((w >> 26) == 0x10 and ((w >> 21) & 31) == 4)

    @staticmethod
    def branch_kind(w: int) -> str | None:
        op = w >> 26
        if op == 0 and (w & 63) in (0x08, 0x09): return "jr" if (w & 63) == 0x08 else "jalr"
        if op == 0 and (w & 63) == 0x0C: return "syscall"
        if op == 1: return "regimm"
        if op in (2, 3): return "j"
        if op in (4, 5, 6, 7): return "b"
        if op == HLE_OPCODE: return "hle"
        return None

    def condition(self, w: int) -> str:
        op = w >> 26
        rs, rt = (w >> 21) & 31, (w >> 16) & 31
        if op == 1:
            return f"static_cast<std::int32_t>(r[{rs}]) >= 0" if rt & 1 else f"static_cast<std::int32_t>(r[{rs}]) < 0"
        return {4: f"r[{rs}] == r[{rt}]", 5: f"r[{rs}] != r[{rt}]",
                6: f"static_cast<std::int32_t>(r[{rs}]) <= 0", 7: f"static_cast<std::int32_t>(r[{rs}]) > 0"}[op]

    def goto_pc(self) -> str:
        return "goto next;"

    def generate(self) -> str:
        e = self.emit
        name = self.fn_name()
        out = [f"void {name}(Cpu &c, std::int64_t &budget) {{",
               "    std::uint32_t *const r = c.r;",
               "    std::int64_t b = budget;",
               "    std::uint32_t pc = c.pc;",
               "    goto dispatch;",
               "next:",
               "    r[0] = 0;",
               "    if (b <= 0 || kernel::switch_pending()) goto leave;",
               "dispatch:",
               "    if (pc & 3u) goto leave;",
               f"    switch ((pc - {u32(self.addr(self.start))}) >> 2) {{"]
        for i in range(self.start, self.start + self.count):
            a = self.addr(i)
            out.append(f"    case {i - self.start}u: goto {self.label(a)};")
        out += ["    default: goto leave;", "    }"]
        self.lines = []
        for i in range(self.start, self.start + self.count):
            self.instruction(i)
        out += self.lines
        out += [f"    pc = {u32(self.addr(self.start + self.count))};",
                "    goto next;",
                "leave:",
                "    r[0] = 0;",
                "    c.pc = pc;",
                "    c.npc = pc + 4u;",
                "    budget = b;",
                "}", ""]
        return "\n".join(out)

    def fn_name(self) -> str:
        return f"iop_{self.module}_{self.base:08X}_{self.start:05X}"

    def stub_code(self, i: int, a: int) -> list[str]:
        # An import stub: what link_imports put there is read now. A host library function (the HLE opcode) or a jump to the
        # export of another module, with a nop in its delay slot.
        return [f"{{ const std::uint32_t w = ram32({u32(a)});",
                f"  if ((w >> 26) == {HLE_OPCODE}u) {{ --b; c.pc = r[31]; c.npc = c.pc + 4u; r[0] = 0; budget = b; call_hle(c, w & 0x03FFFFFFu); "
                "b = budget; r[0] = 0; pc = c.pc; goto next; }",
                f"  if ((w >> 26) == 2u && ram32({u32(a + 4)}) == 0u) {{ b -= 2; pc = {u32(a & 0xF0000000)} | ((w & 0x03FFFFFFu) << 2); goto next; }}",
                f"  pc = {u32(a)}; budget = b; native_stub_fault(c, {u32(a)}, w); return; }}"]

    def instruction(self, i: int):
        e = self.emit
        a = self.addr(i)
        w = self.words[i]
        self.lines.append(f"{self.label(a)}:")
        if i >= self.text_words:
            e(f"pc = {u32(a)}; budget = b; native_bad(c, {u32(a)}, ram32({u32(a)})); return;")
            return
        if i in self.starts:
            for line in self.stub_code(i, a):
                e(line)
            return
        if i in self.stubs:
            # The second word of a stub (a nop, or the library index link_imports left there) runs only when something jumps
            # to it; as an instruction it does nothing.
            e("--b;")
            return
        kind = self.branch_kind(w)
        if kind is None:
            code = self.plain(w, a)
            if code is None:
                e(f"pc = {u32(a)}; budget = b; native_bad(c, {u32(a)}, {u32(w)}); return;")
                return
            e("--b; " + code)
            if self.is_store(w):
                # A store to a hardware register or COP0 can raise an interrupt or wake a thread: the interpreter looks after every
                # instruction, so this code looks after every store.
                e(f"if (kernel::switch_pending()) {{ pc = {u32(a + 4)}; r[0] = 0; goto leave; }}")
            return
        if kind == "syscall":
            e(f"--b; c.pc = {u32(a + 4)}; c.npc = {u32(a + 8)}; r[0] = 0; budget = b; kernel::syscall(c, {u32(a)}); b = budget; pc = c.pc;")
            e("if (pc != " + u32(a + 4) + " || kernel::switch_pending()) goto next;")
            return
        if kind == "hle":
            e(f"--b; c.pc = r[31]; c.npc = c.pc + 4u; r[0] = 0; budget = b; call_hle(c, {u32(w & 0x03FFFFFF)}); b = budget; r[0] = 0; pc = c.pc; goto next;")
            return
        # Control flow with a delay slot. The slot runs after the condition and the link are taken, before the jump, as in cpu.cpp
        # (c.pc, c.npc). The pair is one step: no budget or switch check between them.
        slot_i = i + 1
        slot_w = self.words[slot_i] if slot_i < len(self.words) else 0
        slot_kind = self.branch_kind(slot_w) if slot_i < self.text_words else "bad"
        if slot_i in self.stubs or slot_kind is not None or slot_i >= self.text_words:
            e(f"pc = {u32(a)}; budget = b; native_bad(c, {u32(a)}, {u32(w)}); return;")
            return
        slot = self.plain(slot_w, a + 4)
        if slot is None:
            e(f"pc = {u32(a)}; budget = b; native_bad(c, {u32(a + 4)}, {u32(slot_w)}); return;")
            return
        rs, rt, rd = (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
        if kind == "j":
            target = (a & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
            link = f"r[31] = {u32(a + 8)}; " if (w >> 26) == 3 else ""
            e(f"--b; {link}--b; {slot} pc = {u32(target)}; goto next;")
        elif kind == "jr":
            e(f"{{ --b; const std::uint32_t t = r[{rs}]; --b; {slot} pc = t; goto next; }}")
        elif kind == "jalr":
            link = f"r[{rd}] = {u32(a + 8)}; " if rd else ""
            e(f"{{ --b; const std::uint32_t t = r[{rs}]; {link}r[0] = 0; --b; {slot} pc = t; goto next; }}")
        else:
            target = a + 4 + (simm(w) << 2)
            link = ""
            if kind == "regimm" and (rt & 0x1E) == 0x10:
                link = f"r[31] = {u32(a + 8)}; "
            e(f"{{ --b; const bool taken = {self.condition(w)}; {link}--b; {slot} pc = taken ? {u32(target)} : {u32(a + 8)}; goto next; }}")


def translate(capture: Path, out: Path) -> dict:
    m = re.fullmatch(r"(.+)@([0-9A-Fa-f]{8})\.bin", capture.name)
    if not m:
        raise SystemExit(f"{capture}: not a capture file name")
    data = capture.read_bytes()
    base, size, text, _ = struct.unpack_from("<4I", data, 0)
    image = data[16:16 + size]
    if len(image) != size or base != int(m[2], 16):
        raise SystemExit(f"{capture}: damaged capture")
    # The hash covers whole words, as native.cpp image_hash (size / 4, rounded down).
    words = list(struct.unpack(f"<{size // 4}I", image[:size // 4 * 4]))
    stubs = stub_words(words)
    starts = stub_starts(words)
    text_words = min(len(words), (text + 3) // 4) if text else len(words)
    safe = re.sub(r"[^A-Za-z0-9]", "_", m[1])[:40] or "module"
    digest = module_hash(words, stubs)
    units = []
    per = UNIT_BYTES // 4
    for start in range(0, text_words, per):
        units.append(Unit(safe, base, words, start, min(per, text_words - start), stubs, text_words, starts))
    source = ["// Generated by recomp/iop_recomp.py from an IOP module the desktop probe linked. Do not edit.",
              '#include "iop/native.hpp"', "#include <climits>", "#include <cstdio>", "",
              "namespace ps2::iop::native::gen {", "using namespace ps2::iop;", ""]
    for u in units:
        source.append(u.generate())
    entries = ",\n".join(f"    {{{u32(u.addr(u.start))}, {u.count * 4}u, &{u.fn_name()}}}" for u in units)
    tag = f"{safe}_{base:08X}"
    source += [f"const Unit kUnits_{tag}[] = {{", entries, "};", "",
               f"extern const Module kModule_{tag} = {{\"{m[1]}\", {u32(base)}, {size}u, {text_words * 4}u, 0x{digest:016X}ull, kUnits_{tag}, {len(units)}u}};",
               "", "}", ""]
    (out / f"iop_{tag}.cpp").write_text("\n".join(source))
    return {"tag": tag, "name": m[1], "base": base, "size": size, "text": text_words * 4, "hash": digest,
            "stubs": len(stubs) // 2, "units": len(units)}


def main(argv: list[str]) -> int:
    if len(argv) != 3:
        print(__doc__.strip().splitlines()[-4], file=sys.stderr)
        return 2
    captures, out = Path(argv[1]), Path(argv[2])
    out.mkdir(parents=True, exist_ok=True)
    for old in out.glob("iop_*.cpp"):
        old.unlink()
    modules = [translate(p, out) for p in sorted(captures.glob("*@*.bin"))]
    table = ['// Generated by recomp/iop_recomp.py. Do not edit.', '#include "iop/native.hpp"', "",
             "namespace ps2::iop::native::gen {"]
    table += [f"extern const Module kModule_{m['tag']};" for m in modules]
    table += ["}", "", "void register_generated_iop() {",
              "    static const ps2::iop::native::Module *const modules[] = {"
              + ", ".join(f"&ps2::iop::native::gen::kModule_{m['tag']}" for m in modules) + ("" if modules else "nullptr") + "};",
              f"    ps2::iop::native::register_modules(modules, {len(modules)}u);", "}", ""]
    (out / "iop_table.cpp").write_text("\n".join(table))
    for m in modules:
        print(f"IOP module {m['name']} at 0x{m['base']:08X}: {m['text']} bytes of text, {m['stubs']} import stubs, "
              f"{m['units']} units, hash {m['hash']:016X}")
    print(f"{len(modules)} IOP modules translated")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
