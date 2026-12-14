"""Classify every mapped PC/PS2 pair by how far the PC code departs from the PS2 code.

Reads build/pc-compare/mapping.tsv and the per-function facts of both sides, disassembles each
mapped PC function (capstone) and PS2 function (the ELF) once more for branch counts, traps and
integer immediates with their instruction context, normalises away the known build noise
(docs/development/pc-comparison.md, "Comparing the pairs") and writes

    build/pc-compare/diffs.tsv          one row per pair: category, flags, sizes, evidence
    build/pc-compare/diffs-summary.txt  counts by category and by top-level src/ directory

Evidence is written from the PS2 side to the PC side: `+call X` is a call the PC function makes
and the PS2 function does not, `-const 0.5` a constant only the PS2 function has.

usage: python -I tools/pccompare/compare_pairs.py [--explain ADDR ...]
    --explain prints every feature of the given pairs (PC or PS2 address) with the rule that
    kept or dropped it, for checking the normalisation by hand.
"""
import bisect
import collections
import csv
import json
import math
import re
import struct
import sys

import capstone

sys.path.insert(0, str(__import__("pathlib").Path(__file__).resolve().parent))
from common import (OUT, RECON, REPO, f32, is_path, load_pc, load_pc_vtables, load_ps2,  # noqa: E402
                    load_ps2_vtables)

PC_IMAGE = RECON / "unpacked" / "HitmanBloodMoney.unpacked.exe"
PC_BASE = 0x400000
ELF = REPO / "extracted" / "HITMAN3.ELF"

MSVC_INLINE_LIMIT = 160   # a PS2 callee below this size missing on the PC is probably inlined
SIZE_SCALE = 0.77     # PC code is about 0.77 of the PS2 size (build_mapping.py)
ALLOC_PC = set()   # PC allocation entry points (filled by Comparer.setup_keys)
CATEGORY_ORDER = ["platform", "stub-on-one-side", "structure", "strings", "calls", "constants",
                  "minor", "same"]

# PC globals that are build noise: the SEH chain head (fs:[0])
PC_NOISE_GLOBALS = {0xffdff000}
# float constants that only the int/float conversion code of one compiler uses
TRIVIAL = {f32(0.0), f32(1.0), f32(-0.0), f32(-1.0)}
CONVERSION_FLOATS = {f32(2.0 ** 31), f32(2.0 ** 32), f32(2.0 ** 63), f32(2.0 ** 64), f32(-(2.0 ** 31))}


# ----------------------------------------------------------------------------------------------
# small helpers
# ----------------------------------------------------------------------------------------------
def s32(v):
    v &= 0xffffffff
    return v - (1 << 32) if v & 0x80000000 else v


def is_pow2ish(v):
    """Powers of two, masks 2^n-1 and their complements: flag and mask values, not literals."""
    a = v & 0xffffffff
    for x in (a, (~a) & 0xffffffff, (a + 1) & 0xffffffff):
        if x and x & (x - 1) == 0:
            return True
    return False


def distinctive_int(v):
    """The integer heuristic (documented in pc-comparison.md): a literal is compared only when
    it is unlikely to be an offset, a size, a flag or a small enum value, which the two compilers
    materialise differently."""
    v = s32(v)
    if -64 <= v <= 64:
        return False
    if is_pow2ish(v):
        return False
    if 0 < v < 0x1000 and v % 4 == 0 and v % 10:
        return False            # field offsets and struct sizes; round decimal numbers stay
    return True


def float_close(a, b):
    if a == b:
        return True
    if a == 0 or b == 0:
        return False
    return abs(a - b) <= 2e-6 * max(abs(a), abs(b))


def fmt_float(x):
    return f"{float(x):.7g}"


def bits_as_float(v):
    """An int immediate read as an IEEE single (None for zero, denormals, inf and NaN)."""
    v &= 0xffffffff
    e = (v >> 23) & 0xff
    if e == 0 or e == 0xff:
        return None
    return struct.unpack("<f", struct.pack("<I", v))[0]


def nice_float(v):
    """An int immediate that is a float bit pattern: a float store (`mov [ecx+8], 0x42c80000`,
    `push 0x3f3504f3` for a float argument, `lui; ori; sw`). Accepted for bit patterns of
    0x30000000 and above (integer literals that large are rare) whose value lies in 1e-6..1e10,
    is +-FLT_MAX or has at most five significant digits (0x7e967699 is 1e38)."""
    x = bits_as_float(v)
    u = v & 0xffffffff
    if x is None or (u < 0x30000000 or 0x80000000 <= u < 0xb0000000):
        return None
    if 1e-6 <= abs(x) <= 1e10 or u in (0x7f7fffff, 0xff7fffff):   # or +-FLT_MAX
        return x
    if f32(float(f"{x:.5g}")) != f32(x):
        return None
    return x


def short_float(v):
    """A word of read-only data that is a short float literal (at most four significant digits)
    and not four printable characters: used for initialisers copied with lw/ld/lq, where most
    words are string bytes."""
    x = bits_as_float(v)
    if x is None or not plausible_float(x):
        return None
    raw = struct.pack("<I", v & 0xffffffff)
    if all(0x20 <= b < 0x7f for b in raw):
        return None
    if f32(float(f"{x:.4g}")) != f32(x) and (v & 0xffffffff) not in (0x7f7fffff, 0xff7fffff):
        return None
    return x


def raw_float(x):
    """'f0.1@00755e30' or 'd0.5@...' (a records float) -> f32 repr, None when unreadable."""
    try:
        return f32(float(x.split("@")[0][1:]))
    except ValueError:
        return None


def plausible_float(x):
    return not (math.isnan(x) or math.isinf(x)) and (x == 0 or abs(x) > 1e-30)


def _magic_numbers():
    """Multipliers that both compilers use for division by a constant (x / 10 is a multiply by
    0x66666667 and a shift on PC, 0xcccccccd on PS2)."""
    out = set()
    for d in range(3, 4097):
        if d & (d - 1) == 0:
            continue
        for sh in range(0, 13):
            m = (1 << (32 + sh)) / d
            for v in (math.floor(m), math.ceil(m), math.floor(m) + 1):
                if v < (1 << 32):
                    out.add(v & 0xffffffff)
    return out


MAGIC = _magic_numbers()

# z:\code\audiolib\...\x.h: an absolute __FILE__, which common.is_path does not accept; the
# script-interface sources are .si files (z:/code/engine/scriptinterfaces/scene.si)
DRIVE_PATH = re.compile(r"^[A-Za-z]:[\\/].*\.(?:cpp|c|h|hpp|inl|si)$", re.I)
TEXT_RE = re.compile(r"[A-Za-z0-9 _.,:;%/()<>'\"!?=+*#\[\]{}|&$@^~\t\n\r\\-]")


def texty(s):
    """A string literal, not the bytes of a pointer or a float constant that a load happened to
    read (`|'E` is a 24-bit PS2 address; `fff?` is 0.9f)."""
    if len(s) < 2:
        return False
    raw = s.encode("latin1")
    if len(raw) == 3:
        # the low three bytes of a pointer ("Tu0" is 0x307554): a PS2 word address, or any PC
        # address when the bytes are not all letters and digits ("M00" and "M13" stay)
        v = raw[0] | raw[1] << 8 | raw[2] << 16
        if 0x100000 <= v < 0x600000 and v % 4 == 0:
            return False
        if 0x400000 <= v < 0xa00000 and (v % 16 == 0 or not raw.isalnum()):
            return False
    if len(raw) >= 4 and not raw[:4].isalnum():
        x = bits_as_float(struct.unpack("<I", raw[:4])[0])
        if x is not None and 1e-4 <= abs(x) <= 1e6 and f32(float(f"{x:.4g}")) == f32(x):
            return False
        if x is not None and 1e-6 <= abs(x) <= 1e6 and any(c < 0x20 and c not in (9, 10) for c in raw[:4]):
            return False        # a float constant that runs into a string ("!\rR<rCrowd" is 1/78)
    if ".?A" in s or "@@" in s:
        return False        # RTTI type names
    good = sum(1 for c in s if TEXT_RE.match(c))
    if good < 0.85 * len(s):
        return False
    if len(s) <= 4 and not re.fullmatch(r"[A-Za-z0-9_ .%:/\\-]+", s):
        return False
    return True


def ctor_dtor_kind(name):
    """'ctor', 'dtor' or None for a demangled PS2 name like A::B::~B or A::A."""
    base = name.split("(")[0]
    parts = base.split("::")
    if len(parts) < 2:
        return None
    last, cls = parts[-1], re.sub(r"<.*>", "", parts[-2])
    last = re.sub(r"<.*>", "", last)
    if last.startswith("~"):
        return "dtor"
    if last == cls:
        return "ctor"
    return None


def subsystem(path):
    parts = path.split("/")
    if parts and parts[0] == "src":
        parts = parts[1:]
    return "/".join(parts[:2]) if len(parts) > 2 else "/".join(parts[:1])


# ----------------------------------------------------------------------------------------------
# PC disassembly
# ----------------------------------------------------------------------------------------------
IMM_RE = re.compile(r"^-?(?:0x[0-9a-f]+|\d+)$")


def pc_cstring_bytes(data, off):
    if off < 0 or off >= len(data) or (off and data[off - 1] != 0):
        return None
    end = data.find(b"\0", off, off + 512)
    if end < 0 or end - off < 3:
        return None
    raw = data[off:end]
    if any(c < 0x20 and c not in (9, 10, 13) or c > 0x7e for c in raw):
        return None
    return raw.decode("latin1")


def pc_cstring(img, v):
    off = v - PC_BASE
    if off < 0 or off >= len(img):
        return None
    end = img.find(b"\0", off, off + 512)
    if end < 0 or end - off < 2:
        return None
    raw = img[off:end]
    if any(c < 0x20 and c not in (9, 10, 13) or c > 0x7e for c in raw):
        return None
    return raw.decode("latin1")


class PcCode:
    __slots__ = ("jcc", "trap_jcc", "traps", "ints", "seh", "stub", "rets", "strs", "assert_mem",
                 "assert_calls", "extra_calls", "size", "extended")


CHKSTK_PC = {0x727cc0}      # __chkstk / _alloca_probe: `mov eax, frame size; call __chkstk`
DEBUG_PC = {0x446c90}       # the debug memory tracker's "set current colour" (0xff60a0 tags)
MEM_RE = re.compile(r"\[(0x[0-9a-f]+)\]")
TERMINATORS = ("ret", "retn", "jmp")


def disasm_pc(md, img, rec, image_end, next_start=None, in_code=None, cut_hint=False):
    """Branches, traps and classified immediates of one PC function.

    The body runs from the entry to Ghidra's last byte, never past the next function's entry.
    A body that Ghidra cut short (it ends in a call, a lone `int3` that the code falls into, or
    an unrecovered switch table: cut_hint) is extended to the next function, up to its padding
    or a switch table; calls found there go to extra_calls."""
    a = int(rec["addr"], 16)
    lo, hi = int(rec["min"], 16), int(rec["max"], 16)
    if hi >= a and (lo < a or hi + 1 - lo == rec["size"] or hi + 1 - lo < 2 * rec["size"] + 64):
        end = hi + 1
    else:
        end = a + rec["size"]
    limit = next_start if next_start and next_start > a else end
    end = min(end, limit)
    code = img[a - PC_BASE:max(end, limit) - PC_BASE]
    allins = list(md.disasm_lite(code, a))
    body = [i for i in allins if i[0] < end]
    out = PcCode()
    out.extended = False
    # a body cut short: extend it to the next function
    if body and limit > end:
        last = body[-1]
        prev = body[-2] if len(body) > 1 else None
        cut = cut_hint or last[2] == "call" or (last[2] == "int3" and prev is not None and
                                                 not prev[2].startswith(TERMINATORS) and prev[2] != "int3")
        if not cut and not last[2].startswith(TERMINATORS) and last[2] not in ("int3", "nop"):
            cut = True
        if cut:
            ext = list(body)
            k = len(body)
            while k < len(allins):
                ad, sz, mn, op = allins[k]
                if ad % 4 == 0 and ad + 4 <= limit:
                    v = struct.unpack_from("<I", img, ad - PC_BASE)[0]
                    if a <= v < limit:
                        break         # a switch table after the code
                if mn in ("int3", "nop"):
                    run = k
                    while run < len(allins) and allins[run][2] in ("int3", "nop"):
                        run += 1
                    if run - k >= 2 or run == len(allins) or allins[run][0] >= limit:
                        break         # alignment padding before the next function
                ext.append(allins[k])
                k += 1
            if len(ext) > len(body):
                body = ext
                out.extended = True
    insns = body
    out.size = (insns[-1][0] + insns[-1][1] - a) if out.extended else rec["size"]
    at = {ad: (mn, op) for ad, sz, mn, op in insns}
    out.jcc = out.trap_jcc = out.traps = out.rets = 0
    out.ints = []
    out.strs = []
    out.seh = False
    out.assert_mem = collections.Counter()
    out.assert_calls = set()
    out.extra_calls = []
    pending = []          # (value, context) of pushes since the last call
    pending_path = False  # a pushed __FILE__ string: the pushes are file/line/size arguments
    last_ecx = None
    ecx_at = 0
    last_eax = None       # index in out.ints of the last `mov eax, imm`
    last_cmp = None
    fpu_mem = []          # constants the FPU read since the last conditional jump
    call_tgt, call_age, test_call = None, 9, None
    for n_insn, (ad, sz, mn, op) in enumerate(insns):
        call_age += 1
        if mn == "int3":
            out.traps += 1
            continue
        if mn.startswith("ret"):
            out.rets += 1
            continue
        if mn.startswith("j") and mn != "jmp":
            # fcomp; fnstsw ax; test ah, N; jp; jne: the x87 parity test is part of one compare
            nxt_mn = insns[n_insn + 1][2] if n_insn + 1 < len(insns) else ""
            if not (mn in ("jp", "jnp") and nxt_mn.startswith("j") and nxt_mn != "jmp"):
                out.jcc += 1
            try:
                t = int(op, 16)
            except ValueError:
                continue
            nxt = ad + sz
            if at.get(t, ("",))[0] == "int3" or at.get(nxt, ("",))[0] == "int3":
                out.trap_jcc += 1
                if last_cmp is not None:  # cmp ax, 0x1fe; jbe ok; int3: an assert's bound
                    out.ints[last_cmp] = (out.ints[last_cmp][0], "assert")
                for m in fpu_mem:         # fcomp [1e6]; fnstsw; test ah; jp ok; int3
                    out.assert_mem[m] += 1
                if test_call is not None:  # call IsDeadActorInsideBounds; test al, al; jne ok; int3
                    out.assert_calls.add(test_call)
            last_cmp = None
            fpu_mem = []
            test_call = None
            continue
        if "fs:" in op:
            out.seh = True
        if mn.startswith("f"):
            for m in MEM_RE.findall(op):
                fpu_mem.append(int(m, 16))
        if mn.startswith("rep"):
            if last_ecx is not None and n_insn - ecx_at <= 4:   # mov ecx, N; rep movsd: N words
                out.ints[last_ecx] = (out.ints[last_ecx][0], "size")
            last_ecx = None
            continue
        if mn == "call":
            try:
                tgt = int(op, 16)
            except ValueError:
                tgt = None
            if tgt in ALLOC_PC:   # the size pushed for new / ZPoolAllocator::Alloc
                pending = [(v, "size") for v, _ in pending]
            if tgt in DEBUG_PC:
                pending = [(v, "debug") for v, _ in pending]
            if tgt in CHKSTK_PC and last_eax is not None:
                out.ints[last_eax] = (out.ints[last_eax][0], "frame")
            if not pending_path:
                out.ints.extend(pending)
            pending, pending_path = [], False
            if tgt is not None:
                out.extra_calls.append((tgt, ad))   # every direct call; pc_code keeps those Ghidra missed
            call_tgt, call_age = tgt, 0
            continue
        ops = [o.strip() for o in op.split(",")] if op else []
        if mn in ("test", "cmp", "sub", "dec") and ops and ops[0] in ("al", "eax", "ax") and \
                call_tgt is not None and call_age <= 2:
            test_call = call_tgt
        if mn == "add" and ops and ops[0] == "esp":
            call_age -= 1            # the caller popping the arguments
        if mn == "mov" and len(ops) == 2 and ops[0] == "dword ptr [ebp - 4]":
            continue                 # the SEH try level
        for k, o in enumerate(ops):
            if not IMM_RE.match(o):
                continue
            v = int(o, 0) & 0xffffffff
            if PC_BASE <= v < image_end:
                s = pc_cstring(img, v)
                if in_code is not None and in_code(v):
                    s = None             # `push 0x772e64` read as "hd.w": bytes inside code
                if s is not None and mn == "push" and (DRIVE_PATH.match(s) or is_path(s.lstrip("\\/"))):
                    pending_path = True  # also `push offset "\engine\...\zactor.cpp" + 1`
                elif s is not None and img[v - PC_BASE - 1] == 0:
                    out.strs.append(s)   # Ghidra leaves short literals ("tex") undefined
                continue      # an address: a global, a string or a function
            if mn == "push":
                pending.append((v, "value"))
            elif mn in ("mov", "cmp"):
                if ops[0] in ("esp", "ebp"):
                    continue
                # a float bit pattern only counts when it is stored or pushed, not when it is
                # loaded into a register (`mov eax, 0x40000000; test [ecx+0x3c], eax`)
                out.ints.append((v, "cmp" if mn == "cmp" else "value" if "[" in ops[0] else "regval"))
                if mn == "mov" and ops[0] == "ecx":
                    last_ecx = len(out.ints) - 1
                    ecx_at = n_insn
                if mn == "mov" and ops[0] == "eax":
                    last_eax = len(out.ints) - 1
                if mn == "cmp":
                    last_cmp = len(out.ints) - 1
            elif mn in ("test", "and", "or", "xor"):
                if ops[0] == "esp":
                    continue
                out.ints.append((v, "mask"))
                if mn == "test":
                    last_cmp = len(out.ints) - 1
            elif mn in ("add", "sub", "adc", "sbb"):
                if ops[0] in ("esp", "ebp"):
                    continue
                out.ints.append((v, "arith"))
            # ret N, shifts, imul by element sizes, enter: not literals
    if not pending_path:
        out.ints.extend(pending)
    # a stub: only `ret`, a constant return, or a trap
    real = [i for i in insns if i[2] not in ("nop", "int3")]
    writes = any("[" in i[3] for i in real)   # any memory operand: a getter or setter, not a stub
    for i in real:   # `mov eax, offset s_Properties; ret` returns a static's address
        m = re.match(r"eax, (0x[0-9a-f]+)$", i[3]) if i[2] == "mov" else None
        if m and PC_BASE <= int(m.group(1), 16) < image_end:
            writes = True
    out.stub = (len(real) <= 3 and out.jcc == 0 and not writes and
                not any(i[2] in ("call", "jmp") for i in real)) or \
        (out.traps and len(real) <= 1 and not any(i[2] in ("call", "jmp") for i in real))
    return out


# ----------------------------------------------------------------------------------------------
# PS2 disassembly
# ----------------------------------------------------------------------------------------------
class Ps2Code:
    __slots__ = ("br", "div_traps", "breaks", "ints", "stub", "floats", "const_addrs", "strs", "luivals",
                 "dead_floats")


CALLER_SAVED = frozenset(list(range(1, 16)) + [24, 25, 31])
SCRATCHPAD = (0x70000000, 0x70004000)   # the 16 KiB PS2 scratchpad: SPR_* buffers are addresses


def ps2_decode_flow(words, addr):
    """(kind, target index, likely) of each control-transfer instruction, by index. kind is
    'cond', 'b' (unconditional, in the function), 'out' (a tail jump), 'ret', 'jr' (a jump
    through a register: a switch table) or 'call'."""
    n = len(words)
    flow = {}
    for i, w in enumerate(words):
        op = w >> 26
        rs, rt = (w >> 21) & 31, (w >> 16) & 31
        imm = w & 0xffff
        simm = imm - 0x10000 if imm & 0x8000 else imm
        tgt = i + 1 + simm
        if op in (4, 5, 6, 7, 0x14, 0x15, 0x16, 0x17):
            if op in (4, 0x14) and rs == 0 and rt == 0:
                flow[i] = ("b", tgt, False)
            else:
                flow[i] = ("cond", tgt, op >= 0x14)
        elif op == 1 and rt in (0, 1, 2, 3):
            if rt == 1 and rs == 0:
                flow[i] = ("b", tgt, False)        # bgez $zero: b
            else:
                flow[i] = ("cond", tgt, rt in (2, 3))
        elif op == 1 and rt in (0x10, 0x11, 0x12, 0x13):
            flow[i] = ("call", None, False)         # bltzal/bgezal
        elif op == 0x11 and rs == 8:
            flow[i] = ("cond", tgt, bool(rt & 2))  # bc1f/bc1t, bc1fl/bc1tl
        elif op == 2:
            t = (((addr + 4 * i) & 0xf0000000) | ((w & 0x3ffffff) << 2))
            k = (t - addr) // 4
            flow[i] = ("b", k, False) if 0 <= k < n and t % 4 == 0 else ("out", None, False)
        elif op == 3:
            flow[i] = ("call", None, False)
        elif op == 0 and (w & 63) == 8:
            flow[i] = ("ret", None, False) if rs == 31 else ("jr", None, False)
        elif op == 0 and (w & 63) == 9:
            flow[i] = ("call", None, False)
    return flow


def disasm_ps2(text, mem, addr, size):
    """Branches, traps, classified immediates and float constants of one PS2 function. Like
    ps2_records.py it tracks `lui` halves, and it also follows a completed address into a later
    `lwc1 0(reg)`, which the records count as a global.

    The register state (lui high halves, completed data addresses) is computed per basic block
    with a small data-flow pass: a block starts with the state its predecessors agree on, the
    delay slot of a branch-likely only reaches the taken path, a call clobbers the caller-saved
    registers, and switch-table targets (.rodata words pointing into the function) follow their
    `jr`. A high half that only some predecessors hold is kept as a candidate (`luihist`) for the
    `lui` in a branch-likely delay slot; any other write to the register forgets it."""
    base, data = text
    words = struct.unpack_from(f"<{size // 4}I", data, addr - base)
    n = len(words)
    flow = ps2_decode_flow(words, addr)
    # basic blocks
    leaders = {0}
    for i, (kind, t, likely) in flow.items():
        if kind == "call":
            continue
        if t is not None and 0 <= t < n:
            leaders.add(t)
        if i + 2 < n:
            leaders.add(i + 2)
    table_targets = sorted(k for k in (mem.table_targets(addr, size)) if 0 <= k < n)
    leaders.update(table_targets)
    starts = sorted(leaders)
    block_of = {}
    for bi, s in enumerate(starts):
        e = starts[bi + 1] if bi + 1 < len(starts) else n
        block_of[s] = (s, e)

    def empty():
        return ({}, {}, {}, {})

    def copy(st):
        return (dict(st[0]), dict(st[1]), dict(st[2]), {r: set(v) for r, v in st[3].items()})

    def merge(states):
        states = [s for s in states if s is not None]
        if not states:
            return None
        out = []
        for k in range(3):
            d = dict(states[0][k])
            for s in states[1:]:
                d = {r: v for r, v in d.items() if r in s[k] and s[k][r] == v}
            out.append(d)
        hist = {}
        for s in states:
            for r, v in s[3].items():
                hist.setdefault(r, set()).update(v)
            for r, v in s[0].items():
                if r not in out[0]:
                    hist.setdefault(r, set()).add(v)
        out.append(hist)
        return tuple(out)

    def run_block(s, e, st, E):
        """Run instructions s..e-1 on state st; returns {successor index: state}."""
        succ = {}
        i = s
        clobber_at = None
        while i < e:
            step(st, words[i], E, i)
            if clobber_at == i:
                for r in CALLER_SAVED:
                    for d in st:
                        d.pop(r, None)
                clobber_at = None
            f = flow.get(i)
            if f is None:
                i += 1
                continue
            kind, t, likely = f
            if kind == "call":
                clobber_at = i + 1
                i += 1
                continue
            # a branch or jump: run the delay slot, then hand the state to the successors
            before = copy(st) if likely else None
            if i + 1 < n:
                step(st, words[i + 1], E, i + 1)
            if kind == "cond":
                if t is not None and 0 <= t < n:
                    succ[t] = copy(st)
                if i + 2 < n:
                    succ[i + 2] = before if likely else copy(st)
            elif kind == "b":
                if 0 <= t < n:
                    succ[t] = copy(st)
            elif kind == "jr":
                for k in table_targets:
                    succ[k] = copy(st)
            return succ
        if e < n:
            succ[e] = st
        return succ

    out = Ps2Code()
    out.br = out.div_traps = out.breaks = 0
    out.ints = []
    out.floats = []
    out.strs = []
    out.const_addrs = set()
    out.luivals = set()
    out.dead_floats = []
    E = {"out": out, "lireg": {}, "bigoff": set(), "frame": 0}

    def step(st, w, E, i):
        hi, ad, luimem, luihist = st
        op = w >> 26
        rs = (w >> 21) & 31
        rt = (w >> 16) & 31
        rd = (w >> 11) & 31
        imm = w & 0xffff
        simm = imm - 0x10000 if imm & 0x8000 else imm
        lireg = E["lireg"] if E else None
        o = E["out"] if E else None
        hist_rs = luihist.get(rs)
        # a constant that is added to a pointer is an offset into a large object, not a literal
        # (a large-object offset), or that multiplies an index is an element size
        if op == 0 and (w & 63) in (0x21, 0x2d, 0x23, 0x2f, 0x18, 0x19, 0x24, 0x25, 0x26, 0x27):
            if E:
                for r in (rs, rt):
                    k = lireg.get(r)
                    if k is not None:   # and/or/xor/nor with a 32-bit constant: a bit mask
                        o.ints[k] = (o.ints[k][0], "offset" if (w & 63) < 0x24 else "mask")
                        if (w & 63) == 0x23 and rd == 29 and rs == 29:
                            E["frame"] = max(E["frame"], o.ints[k][0])   # subu $sp, $sp, $t4
                if (w & 63) in (0x21, 0x2d) and (rs in E["bigoff"] or rt in E["bigoff"]):
                    E["bigoff"].add(rd)    # lui 1; addu: the base of an offset past 32 KiB
        dest = rd if op == 0 else rt if (0x08 <= op <= 0x0f or 0x20 <= op <= 0x27 or
                                         op in (0x37, 0x1a, 0x1b, 0x1e)) else None
        if dest is not None:
            if E:
                lireg.pop(dest, None)
                if not (op == 0 and (w & 63) in (0x21, 0x2d)):
                    E["bigoff"].discard(dest)
            if op not in (0x0f, 0x09, 0x19) or (op != 0x0f and rs != dest):
                luimem.pop(dest, None)
            if op != 0x0f:
                luihist.pop(dest, None)
        if op == 0:
            funct = w & 63
            if E and funct in (0x0a, 0x0b) and rd:
                o.br += 1     # movz/movn: a branch on the PC
            if E and funct == 0x0d:
                code = (w >> 6) & 0xfffff
                if code in (6, 7):
                    o.div_traps += 1
                else:
                    o.breaks += 1
            if funct in (0x21, 0x2d) and (rs in ad or rt in ad):
                ad[rd] = None    # base + index: an array, no fixed address
                hi.pop(rd, None)
            elif funct in (0x08, 0x09, 0x0d, 0x0c, 0x0f):
                pass
            else:
                hi.pop(rd, None)
                ad.pop(rd, None)
            return
        if op in (4, 5, 6, 7, 0x14, 0x15, 0x16, 0x17):
            if E and not (op in (4, 0x14) and rs == 0 and rt == 0):
                o.br += 1
            return
        if op == 1 and rt in (0, 1, 2, 3, 0x10, 0x11, 0x12, 0x13):
            if E and not (rt == 1 and rs == 0):
                o.br += 1
            return
        if op == 0x11 and rs == 8:
            if E:
                o.br += 1
            return
        if op == 0x11 and rs == 16 and (w & 63) in (0x28, 0x29):
            if E:
                o.br += 1     # max.s/min.s: a branch on the PC
        if op == 0x11 and rs == 4:  # mtc1: a float built from immediates
            if E and rt in hi:
                o.floats.append(struct.unpack("<f", struct.pack("<I", hi[rt]))[0])
            return
        if op in (2, 3) or op == 0x11 or op == 0x12:
            return
        if op == 0x0f:      # lui
            hi[rt] = imm << 16
            luimem[rt] = imm << 16
            luihist.pop(rt, None)
            ad.pop(rt, None)
            if E:
                o.luivals.add(imm << 16)
                if imm < 0x10:
                    E["bigoff"].add(rt)
            return
        if E and op in (0x09, 0x19) and rs not in hi and rs not in luimem and hist_rs and abs(simm) >= 0x100:
            # `lui $a1` in a branch-likely delay slot, `addiu $a1, $a1, %lo(s)` at the target: a
            # high half that some predecessor holds, if it lands on a literal
            for h in sorted(hist_rs):
                v = (h + simm) & 0xffffffff
                if mem.rodata(v):
                    stx = mem.cstring(v)
                    w2 = mem.word(v) if v % 4 == 0 else None
                    if stx is not None:
                        o.strs.append(stx)
                    elif w2 is not None and short_float(w2) is not None:
                        o.floats.append(short_float(w2))
        if op in (0x09, 0x19, 0x0d):  # addiu/daddiu/ori
            if rs in hi:
                h = hi[rs]
                v = (h + simm) & 0xffffffff if op != 0x0d else h | imm
                hi.pop(rt, None)
                if SCRATCHPAD[0] <= v < SCRATCHPAD[1]:
                    ad[rt] = None      # a scratchpad buffer (SPR_*): an address
                elif mem.in_sections(v):
                    ad[rt] = v
                    if E and v % 4 == 0 and mem.rodata(v):
                        # a constant-pool address: GCC often loads it later through a branch
                        # (both arms of an if share one `lwc1 $f12, 0($t7)`)
                        w2 = mem.word(v)
                        if w2 is not None and short_float(w2) is not None:
                            o.floats.append(short_float(w2))
                            o.const_addrs.add(v)
                    if E and mem.rodata(v):
                        stx = mem.cstring(v)    # a literal the records missed
                        if stx is not None:
                            o.strs.append(stx)
                else:
                    ad.pop(rt, None)
                    if E:
                        o.ints.append((v, "offset" if rs in E["bigoff"] and op != 0x0d and h < 0x100000 else "value"))
                        lireg[rt] = len(o.ints) - 1
                    if op == 0x0d:
                        hi[rt] = v   # a 32-bit constant, possibly moved to an FPU register
                return
            if rs == 0:
                if E:
                    o.ints.append(((simm if op != 0x0d else imm) & 0xffffffff, "value"))
                    lireg[rt] = len(o.ints) - 1
                hi.pop(rt, None)
                ad.pop(rt, None)
                return
            elif op == 0x0d:
                if E:
                    o.ints.append((imm, "mask"))
            elif rs not in (29, 30) and rs not in ad:
                if E:
                    o.ints.append((simm & 0xffffffff, "offset" if rs in E["bigoff"] else "arith"))
            hi.pop(rt, None)
            ad.pop(rt, None)
            return
        if op in (0x0a, 0x0b):  # slti/sltiu
            if E:
                o.ints.append((simm & 0xffffffff, "cmp"))
            hi.pop(rt, None)
            ad.pop(rt, None)
            return
        if op in (0x0c, 0x0e):  # andi/xori
            if E:
                o.ints.append((imm, "mask"))
            hi.pop(rt, None)
            ad.pop(rt, None)
            return
        if op == 0x31:      # lwc1
            a = None
            if rs in hi:
                a = (hi[rs] + simm) & 0xffffffff
            elif ad.get(rs) is not None:
                a = (ad[rs] + simm) & 0xffffffff
            if E and a is not None:
                v = mem.word(a)
                if v is not None:
                    o.floats.append(struct.unpack("<f", struct.pack("<I", v))[0])
                    o.const_addrs.add(a)
                    if rs in ad and ad[rs] is not None:
                        o.const_addrs.add(ad[rs])
            return
        if op in (0x28, 0x29, 0x2b, 0x3f, 0x1f):  # stores: a lui value stored as data
            if E and rt in hi and rs not in hi and rs not in ad:
                v = hi[rt]
                if not mem.in_sections(v) and not SCRATCHPAD[0] <= v < SCRATCHPAD[1]:
                    o.ints.append((v, "value"))
            return
        if op >= 0x20 or op == 0x1e:      # loads
            base_a = ad.get(rs) if ad.get(rs) is not None else hi.get(rs)
            if E and base_a is not None:
                a = (base_a + simm) & 0xffffffff
                if op in (0x23, 0x37, 0x1e) and mem.rodata(a):
                    # lw/ld/lq of a read-only initialiser (`V3 Max = {-1e38f, ...}` is a word copy)
                    for k in range({0x23: 1, 0x37: 2, 0x1e: 4}[op]):
                        v = mem.word(a + 4 * k)
                        if v is not None and short_float(v) is not None:
                            o.floats.append(short_float(v))
                        elif v is not None and mem.rodata(v):
                            stx = mem.cstring(v)   # `const char *szGroups[] = {"WeaponsGroup", ...}`
                            if stx is not None:
                                o.strs.append(stx)
                    o.const_addrs.add(a)
                    if ad.get(rs) is not None:
                        o.const_addrs.add(ad[rs])
                elif op == 0x23 and mem.in_sections(a):
                    # lw of a writable global that points at a literal: a `static const char *`
                    # (CRigidBody::NAME, action-map names), which Ghidra follows on the PC
                    v = mem.word(a)
                    if v is not None and mem.rodata(v):
                        stx = mem.cstring(v)
                        if stx is not None:
                            o.strs.append(stx)
            if op < 0x28 or op in (0x35, 0x36, 0x37, 0x1e):
                hi.pop(rt, None)
                ad.pop(rt, None)
            return
        hi.pop(rt, None)
        ad.pop(rt, None)

    # fixpoint over the blocks (states only; nothing is recorded)
    ins = {}
    pred_states = {0: {-1: empty()}}
    todo = list(starts)
    for _ in range(8):
        changed = False
        for s in todo:
            st = merge(list(pred_states.get(s, {}).values()))
            if st is None or ins.get(s) == st:
                continue
            ins[s] = st
            for k, v in run_block(s, block_of[s][1], copy(st), None).items():
                d = pred_states.setdefault(k, {})
                if d.get(s) != v:
                    d[s] = v
                    changed = True
        if not changed:
            break

    # the recording pass, block by block in address order
    for s in starts:
        st = ins.get(s)
        run_block(s, block_of[s][1], copy(st) if st is not None else empty(), E)
    if E["frame"] >= 0x8000:
        # a frame past 32 KiB: its locals are reached through `ori $t5, $zero, off; addu $t5, $fp`
        out.ints = [(v, "offset") if ctx == "value" and 0x8000 <= v <= E["frame"] else (v, ctx)
                    for v, ctx in out.ints]
    real = sum(1 for w in words if w != 0)
    stores = sum(1 for w in words if (w >> 26) >= 0x20 or (w >> 26) == 0x1e)   # loads and stores
    calls = sum(1 for w in words if (w >> 26) == 3 or (w >> 26) == 2 or
                ((w >> 26) == 0 and (w & 63) == 9))
    out.stub = not stores and not calls and (real <= 3 or (out.breaks > 0 and real <= 6))
    return out


class Ps2Mem:
    def __init__(self):
        from elftools.elf.elffile import ELFFile
        e = ELFFile(open(ELF, "rb"))
        self.secs = []
        self.text = None
        for s in e.iter_sections():
            if s["sh_addr"] and s["sh_size"]:
                d = s.data() if s["sh_type"] != "SHT_NOBITS" else None
                self.secs.append((s["sh_addr"], s["sh_addr"] + s["sh_size"], d))
            if s.name == ".text":
                self.text = (s["sh_addr"], s.data())
            if s.name == ".rodata":
                self.ro = (s["sh_addr"], s["sh_addr"] + s["sh_size"])
                rodata = s.data()
        self.secs.sort()
        # .rodata words that point into .text: switch-table entries (and a few function pointers,
        # which are function starts and never interior targets)
        lo, hi = self.text[0], self.text[0] + len(self.text[1])
        self.code_ptrs = sorted({v for v in struct.unpack_from(f"<{len(rodata) // 4}I", rodata)
                                 if lo <= v < hi and v % 4 == 0})

    def table_targets(self, addr, size):
        """Instruction indices of the function at addr that a .rodata switch table points to."""
        i = bisect.bisect_right(self.code_ptrs, addr)
        out = []
        while i < len(self.code_ptrs) and self.code_ptrs[i] < addr + size:
            out.append((self.code_ptrs[i] - addr) // 4)
            i += 1
        return out

    def rodata(self, v):
        return self.ro[0] <= v < self.ro[1]

    def cstring(self, a):
        for lo, hi, d in self.secs:
            if lo <= a < hi and d is not None:
                return pc_cstring_bytes(d, a - lo)
        return None

    def in_sections(self, v):
        for lo, hi, _ in self.secs:
            if lo <= v < hi:
                return True
        return False

    def word(self, a):
        for lo, hi, d in self.secs:
            if lo <= a < hi:
                if d is None or a + 4 > hi:
                    return None
                return struct.unpack_from("<I", d, (a & ~3) - lo)[0]
        return None


# ----------------------------------------------------------------------------------------------
# the comparison
# ----------------------------------------------------------------------------------------------
class Comparer:
    def __init__(self):
        self.rows = list(csv.DictReader(open(OUT / "mapping.tsv", encoding="utf-8"), delimiter="\t"))
        self.pc = load_pc()
        self.ps2 = load_ps2()
        self.pcrec = {}
        for line in open(OUT / "pc-raw" / "records.jsonl", encoding="utf-8"):
            r = json.loads(line)
            self.pcrec[int(r["addr"], 16)] = r
        # function bounds: no body runs past the next entry, and no string lies inside code
        self.pc_starts = sorted(self.pcrec)
        self.pc_ends = [a + self.pcrec[a]["size"] for a in self.pc_starts]
        # MSVC places a function's catch blocks inside its own span: they do not end it
        self.pc_entries = [a for a in self.pc_starts
                           if not self.pcrec[a]["name"].startswith(("Catch@", "Catch_All@", "Unwind@"))]
        # bodies Ghidra cut at a switch table it could not recover
        self.cut_hint = set()
        for line in open(OUT / "pc-raw" / "decomp.jsonl", encoding="utf-8"):
            if "Could not recover jumptable" in line:
                self.cut_hint.add(int(line[9:17], 16))
        self.pccat = {}
        for r in csv.DictReader(open(OUT / "pc-classes.tsv", encoding="utf-8"), delimiter="\t"):
            self.pccat[int(r["pc_addr"], 16)] = r["category"]
        self.linesets = json.load(open(OUT / "ps2-linesets.json"))
        self.q2p = {}
        self.p2q = collections.defaultdict(set)
        for r in self.rows:
            p, q = int(r["pc_addr"], 16), int(r["ps2_addr"], 16)
            self.q2p[q] = p
            self.p2q[p].add(q)
        self.img = open(PC_IMAGE, "rb").read()
        self.md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self.mem = Ps2Mem()
        self.text = self.mem.text
        self.pcc = {}
        self.qcc = {}
        self._pf = {}
        self._qf = {}
        self._interior = {}
        self.ps2sym = {}
        self.qrecf = {}
        for line in open(OUT / "ps2-records.jsonl", encoding="utf-8"):
            r = json.loads(line)
            self.qrecf[int(r["addr"], 16)] = r["floats"]
            for g in r["globals"]:
                parts = g.split(":")
                if len(parts) > 1 and parts[1] and parts[1] != "w":
                    self.ps2sym[int(parts[0], 16)] = parts[1]
        self.setup_keys()
        for p in sorted({int(r["pc_addr"], 16) for r in self.rows}):
            if p in self.pcrec:
                self.pc_code(p)       # extends the call lists of cut bodies
        self.learn_systematic()
        self.learn_globals()
        self.ps2_virtual = {int(x, 16) for v in load_ps2_vtables() for sub in v["subs"] for x in sub["slots"]}
        # vtables of PC RTTI classes that have no PS2 vtable: storing one is an inlined `new` (or
        # constructor) of PC-only code
        from build_mapping import class_key, itanium_tokens, msvc_tokens
        ps2keys = {class_key(itanium_tokens(v["symbol"])) for v in load_ps2_vtables()}
        self.pc_only_vt = {}
        for name, addr, off, slots in load_pc_vtables():
            if class_key(msvc_tokens(name)) not in ps2keys and ".?AV?$" not in name and ".?AU?$" not in name:
                # (templates are skipped: their mangled arguments do not always tokenise alike)
                m = re.match(r"\.\?A[VU](.*?)@@$", name)
                self.pc_only_vt[addr] = (m.group(1) if m else name).replace("@", "::")
        self.pc_virtual = {sl for _, _, _, slots in load_pc_vtables() for sl in slots}

    def in_code(self, v):
        i = bisect.bisect_right(self.pc_starts, v) - 1
        return i >= 0 and v < self.pc_ends[i] and self.pcrec[self.pc_starts[i]]["size"] > 3

    def pc_code(self, p):
        c = self.pcc.get(p)
        if c is None:
            rec = self.pcrec[p]
            i = bisect.bisect_right(self.pc_entries, p)
            nxt = self.pc_entries[i] if i < len(self.pc_entries) else None
            c = self.pcc[p] = disasm_pc(self.md, self.img, rec, PC_BASE + len(self.img), nxt,
                                        self.in_code, p in self.cut_hint)
            if c.extra_calls and p in self.pc:
                # direct calls Ghidra's body missed: after a lone int3, after a call it took for
                # non-returning (printf), past an unrecovered switch table
                sites = {int(x.rsplit("@", 1)[1], 16) for x in rec["calls"]}
                miss = [t for t, ad in c.extra_calls if ad not in sites and t in self.pcrec and
                        not self.pcrec[t]["name"].startswith(("Catch@", "Unwind@"))]
                self.pc[p].calls = self.pc[p].calls + miss
                c.extra_calls = miss
        return c

    def ps2_code(self, q):
        c = self.qcc.get(q)
        if c is None:
            f = self.ps2[q]
            c = self.qcc[q] = disasm_ps2(self.text, self.mem, q, f.size)
        return c

    # ------------------------------------------------------------ call keys
    def setup_keys(self):
        """Every callee on either side gets a key: 'P<pc addr>' for mapped functions (the PC
        address stands for all its PS2 partners), 'new'/'delete' for allocation, 'L<name>' for
        library functions, 'U<addr>' for unmapped ones, or None for noise that is dropped."""
        pc, ps2 = self.pc, self.ps2
        self.pckey = {}
        self.qkey = {}
        for q, f in ps2.items():
            n = f.name
            if re.search(r"\boperator new\b", n) or n == "ZEventBuffer::AllocEventRam":
                k = "new"
            elif re.search(r"\boperator delete\b", n) or n in ("ZEventBuffer::FreeEventRam",
                                                                "ZEventBuffer::FreeEventBuffer"):
                k = "delete"
            elif q in self.q2p:
                k = f"P{self.q2p[q]:08x}"
            elif f.scope != "game":
                k = "L" + norm_lib(f.symbol)
            elif f.size <= 8:
                k = None            # jr ra; nop: an empty function
            else:
                k = f"Q{q:08x}"
            self.qkey[q] = k
        # byte-identical PS2 functions are one function to MSVC's identical-code folding: an
        # unmapped twin takes the key of a mapped one (ZLNKWHANDS::GetListOfLWHObjectsWithinBox
        # and ZHM3Actor::GetListOfActorsWithinBox, the two StandActorStill)
        base, data = self.mem.text
        groups = collections.defaultdict(list)
        for q, f in ps2.items():
            if f.scope == "game" and f.size >= 12 and base <= q < base + len(data):
                groups[data[q - base:q - base + f.size]].append(q)
        self.twins = {}
        for qs in groups.values():
            if len(qs) < 2:
                continue
            mapped = [q for q in qs if q in self.q2p]
            for q in qs:
                self.twins[q] = qs
                if mapped and q not in self.q2p:
                    self.qkey[q] = self.qkey[mapped[0]]
        for p, f in pc.items():
            cat = self.pccat.get(p, "")
            qs = self.p2q.get(p)
            if qs:
                ks = {self.qkey[q] for q in qs}
                k = ks.pop() if len(ks) == 1 else f"P{p:08x}"
            elif cat == "pc-helper:type-test":
                k = None
            elif f.size <= 3:
                k = None            # ret: an empty function (EditPrint, __break)
            elif cat == "lib:crt":
                k = None            # _ftol2, __chkstk, __allshr, eh vector iterators: compiler support
            elif cat.startswith("lib:"):
                k = "L" + cat
            else:
                k = f"U{p:08x}"
            self.pckey[p] = k
        # thin unmatched PC wrappers (one call, at most 48 bytes; the debug `new` with file and
        # line, a free with file and line) stand for their callee
        for _ in range(3):
            for p, f in pc.items():
                if (self.pckey.get(p) or "").startswith("U") and f.size <= 48 and len(set(f.calls)) == 1:
                    t = f.calls[0]
                    if t != p and self.pckey.get(t) and not self.pckey[t].startswith("U"):
                        self.pckey[p] = self.pckey[t]
                    elif t != p and self.pckey.get(t) is None:
                        self.pckey[p] = None
                elif (self.pckey.get(p) or "").startswith("U") and f.size <= 48 and not f.calls \
                        and not f.strings and len(f.vcalls) == 1 and f.vcalls[0] == 0x34 and \
                        len(set(f.globals)) <= 1:
                    self.pckey[p] = None    # GetTypeID() == T::m_Id style helper
        # PC wrappers around allocation
        self.pckey[0x446620] = "new"
        self.pckey[0x446600] = None
        for a in DEBUG_PC:
            self.pckey[a] = None    # the memory tracker's colour tag around allocations
        ALLOC_PC.update(a for a, k in self.pckey.items() if k == "new")
        ALLOC_PC.update(a for a, qs in self.p2q.items()
                        if any(re.search(r"Alloc(?:ator)?::Alloc\b|::Alloc$", self.ps2[q].name) for q in qs))

    def keyname(self, k):
        if k is None:
            return "?"
        if k in ("new", "delete"):
            return "operator " + k
        if k[0] == "P":
            p = int(k[1:], 16)
            qs = sorted(self.p2q.get(p, ()))
            return self.ps2[qs[0]].name if qs else f"FUN_{p:08x}"
        if k[0] == "Q":
            f = self.ps2.get(int(k[1:], 16))
            return f.name if f else f"ps2_{k[1:]}"
        if k[0] == "U":
            return f"FUN_{k[1:]}"
        return k[1:]

    def pc_calls(self, p):
        f = self.pc[p]
        ks = {}
        for c in f.calls:
            k = self.pckey.get(c, f"U{c:08x}")
            if k:
                ks.setdefault(k, c)
        for e in f.extcalls:
            ks.setdefault("L" + norm_lib(e), None)
        return ks

    def ps2_calls(self, q):
        f = self.ps2[q]
        ks = {}
        for c in f.calls:
            k = self.qkey.get(c, f"Q{c:08x}")
            if k:
                ks.setdefault(k, c)
        return ks

    # ------------------------------------------------------------ closures for inlining
    def pc_closure(self, p, depth=2):
        seen = set()
        frontier = [p]
        for _ in range(depth):
            nxt = []
            for a in frontier:
                for c in self.pc[a].calls if a in self.pc else ():
                    if c not in seen and c in self.pc and c != p:
                        seen.add(c)
                        nxt.append(c)
            frontier = nxt
        return seen

    def ps2_closure(self, q, depth=2):
        seen = set()
        frontier = [q]
        for _ in range(depth):
            nxt = []
            for a in frontier:
                for c in self.ps2[a].calls if a in self.ps2 else ():
                    if c not in seen and c in self.ps2 and c != q:
                        seen.add(c)
                        nxt.append(c)
            frontier = nxt
        return seen

    # ------------------------------------------------------------ features
    def pfeat(self, p):
        """(strings, floats, ints, literals) of a PC function: texty strings, float constants
        (with float bit patterns moved over from the integer immediates), every integer
        immediate, and the distinctive integer literals that are compared."""
        c = self._pf.get(p)
        if c is None:
            f = self.pc[p]
            ints = self.pc_code(p).ints if p in self.pcrec else []
            # the records' own floats (FPU memory operands), not load_pc's, which also turns
            # integer immediates with clear low bits into floats (`test [x], 0x40000000` is 2.0)
            fl = set()
            if p in self.pcrec:
                # a constant read only in the compare block of a trap jump is an assert bound
                left = collections.Counter(self.pc_code(p).assert_mem)
                for x in self.pcrec[p]["floats"]:
                    at = x.rsplit("@", 1)[-1]
                    m = int(at, 16) if re.fullmatch(r"[0-9a-f]{8}", at) else None
                    if m is not None and left[m] > 0:
                        left[m] -= 1
                        continue
                    fl.add(raw_float(x))
            strs = list(f.strings) + (self.pc_code(p).strs if p in self.pcrec else [])
            strs = [x for x in strs if not DRIVE_PATH.match(x) and not is_path(x)]
            c = self._pf[p] = self._features(strs, fl - {None}, ints)
        return c

    def qfeat(self, q):
        c = self._qf.get(q)
        if c is None:
            f = self.ps2[q]
            code = self.ps2_code(q)
            fl = {raw_float(x) for x in self.qrecf.get(q, ())} | {f32(x) for x in code.floats}
            c = self._qf[q] = self._features(list(f.strings) + code.strs, fl - {None}, code.ints)
        return c

    @staticmethod
    def _features(strings, floats, ints):
        # three characters at least: ps2_records.py reads no shorter strings
        S = {x for x in strings if len(x) >= 3 and texty(x)}
        F = set()
        for x in strings:
            # Ghidra and the PS2 sweep read some float constants as strings ("fff?" is 0.9f)
            raw = x.encode("latin1")
            if x not in S and len(raw) >= 4:
                fv = nice_float(struct.unpack("<I", raw[:4])[0])
                if fv is not None and 1e-4 <= abs(fv) <= 1e6:
                    F.add(f32(fv))
        for x in floats:
            v = float(x)
            if plausible_float(v):
                F.add(f32(v))
        I, V = set(), set()
        for v, ctx in ints:
            if (v & 0xffffffff) in MAGIC:
                continue
            single_bit = v & 0xffffffff and (v & 0xffffffff) & ((v & 0xffffffff) - 1) == 0
            if (ctx == "value" and not single_bit) or (ctx == "regval" and not is_pow2ish(v)):
                # a pushed or stored 0x40000000 is a flag (BASEGEOM_HasDynamicParent) as often as
                # it is 2.0f; the cross-check in compare() matches it against either form
                fv = nice_float(v)
                if fv is not None:
                    F.add(f32(fv))
                    continue
            I.add(s32(v))
            if ctx in ("value", "cmp", "regval") and distinctive_int(v):
                V.add(s32(v))
        F -= CONVERSION_FLOATS | TRIVIAL
        return S, F, I, V

    def closure_feats(self, p=None, q=None):
        """Union of the features of the callees (two levels) on one side, with the other side's
        features of their partners: what an inlined or out-of-line callee can account for."""
        S, F, I, K = set(), set(), set(), set()
        if p is not None:
            for c in self.pc_closure(p):
                s, f, i, _ = self.pfeat(c)
                S |= s; F |= f; I |= i
                K |= set(self.pc_calls(c))
                for g in self.p2q.get(c, ()):
                    s, f, i, _ = self.qfeat(g)
                    S |= s; F |= f; I |= i
                    K |= set(self.ps2_calls(g))
        else:
            for g in self.ps2_closure(q):
                s, f, i, _ = self.qfeat(g)
                S |= s; F |= f; I |= i
                K |= set(self.ps2_calls(g))
                c = self.q2p.get(g)
                if c is not None and c in self.pc:
                    s, f, i, _ = self.pfeat(c)
                    S |= s; F |= f; I |= i
                    K |= set(self.pc_calls(c))
        G = set()
        if p is not None:
            for c in self.pc_closure(p):
                for g in self.p2q.get(c, ()):
                    G |= {self.gmap_r.get(x, x) for x in self.qglobals(g)}
                G |= self.pglobals(c)
        else:
            for g in self.ps2_closure(q):
                G |= self.qglobals(g)
                c = self.q2p.get(g)
                if c is not None and c in self.pc:
                    G |= {self.gmap.get(x, x) for x in self.pglobals(c)}
        return S, F, I, K, G

    # ------------------------------------------------------------ inlining tests
    def gcc_inlined(self, q, g):
        """Did GCC inline PS2 function g into q? Some of g's own lines (those of its home file
        within its own line cluster) are in q's line table. Two functions share a line only
        through inlining."""
        ls = self.linesets.get(f"{g:08x}")
        mine = self.linesets.get(f"{q:08x}")
        if not ls or not mine:
            return False
        home = ls.get("@entry")
        rng = self.ps2[g].lines.get(home)
        if not home or not rng or home not in mine:
            return False
        lo, hi = rng
        own = {x for x in ls[home] if lo <= x <= hi}
        return bool(own & set(mine[home]))

    # ------------------------------------------------------------ learned noise
    def learn_systematic(self):
        """Callees that one compiler inlines nearly everywhere (ZEventBuffer::FreeEventRam,
        vlen, mmmul, REFTAB::Add): a key is systematic for a side when at least 3 pairs call it
        only on that side and they are at least half of the pairs that call it on that side."""
        n_p = collections.Counter()
        n_ponly = collections.Counter()
        n_q = collections.Counter()
        n_qonly = collections.Counter()
        for r in self.rows:
            if r["relation"] == "platform":
                continue
            p, q = int(r["pc_addr"], 16), int(r["ps2_addr"], 16)
            pk, qk = set(self.pc_calls(p)), set(self.ps2_calls(q))
            for k in pk:
                n_p[k] += 1
                if k not in qk:
                    n_ponly[k] += 1
            for k in qk:
                n_q[k] += 1
                if k not in pk:
                    n_qonly[k] += 1
        self.sys_p = {k for k, n in n_ponly.items() if n >= 3 and n >= 0.5 * n_p[k]}
        self.sys_q = {k for k, n in n_qonly.items() if n >= 3 and n >= 0.5 * n_q[k]}

    def learn_globals(self):
        """PC global <-> PS2 global from the pairs: a PC global and a PS2 global that occur
        together in at least 3 pairs and in at least 60% of the pairs touching either. Globals
        that only hold float constants on the PS2 side are not globals."""
        co = collections.Counter()
        pn = collections.Counter()
        qn = collections.Counter()
        for r in self.rows:
            if r["relation"] != "same":
                continue
            p, q = int(r["pc_addr"], 16), int(r["ps2_addr"], 16)
            pg, qg = self.pglobals(p), self.qglobals(q)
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
        self.gmap_r = {b: a for a, b in self.gmap.items()}

    def pglobals(self, p):
        return {g for g in self.pc[p].globals if g not in PC_NOISE_GLOBALS}

    def qglobals(self, q):
        return set(self.ps2[q].globals) - self.ps2_code(q).const_addrs

    def interior_string(self, s_):
        """True when every copy of the string in the PC image follows another printable byte:
        the PC references the tail of a longer string (tail merging, or &s[1])."""
        r = self._interior.get(s_)
        if r is None:
            pat = s_.encode("latin1") + b"\0"
            pos = self.img.find(pat)
            r = pos >= 0
            while pos >= 0:
                if pos == 0 or self.img[pos - 1] < 0x20 or self.img[pos - 1] > 0x7e:
                    r = False
                    break
                pos = self.img.find(pat, pos + 1)
            self._interior[s_] = r
        return r

    def debug_strings(self, p):
        """Strings the PC passes to compiled-out debug output (calls to empty functions such as
        EditPrint, or alongside a __FILE__ argument)."""
        out = set()
        rec = self.pcrec.get(p)
        if not rec:
            return out
        for c, args in zip(rec["calls"], rec.get("callargs", [])):
            tgt = c.rsplit("@", 1)[0]
            noisy = any(a.startswith("s") and is_path(a[1:]) for a in args)
            if re.fullmatch(r"(?:tail:)?[0-9a-f]{8}", tgt):
                t = int(tgt[-8:], 16)
                if t in self.pc and self.pckey.get(t, "x") is None:
                    noisy = True
            if noisy:
                out |= {a[1:] for a in args if a.startswith("s")}
        return out

    # ------------------------------------------------------------ one pair
    def compare(self, row, trace=None):
        p, q = int(row["pc_addr"], 16), int(row["ps2_addr"], 16)
        P, Q = self.pc[p], self.ps2[q]
        pcode, qcode = self.pc_code(p), self.ps2_code(q)
        real = collections.defaultdict(list)   # category -> evidence
        weak = []                              # differences that are probably noise or unresolvable
        noise = collections.Counter()          # what the normalisation removed

        def note(kind, text, why=""):
            if trace is not None:
                trace.append(f"{kind:10} {text[:70]:70} {why}")

        def drop(what, text, why):
            noise[what] += 1
            note("noise", text, why)

        def soft(text, why):
            weak.append(text)
            note("weak", text, why)

        def hard(cat, text, why=""):
            real[cat].append(text)
            note(cat.upper(), text, why)

        if pcode.traps:
            noise["pc-trap"] += pcode.traps
        if pcode.seh:
            noise["seh"] += 1
        if qcode.breaks:
            noise["ps2-break"] += qcode.breaks
        if row["relation"] in ("folded", "variants"):
            noise[row["relation"]] += 1

        pS, pF, pI, pV = self.pfeat(p)
        qS, qF, qI, qV = self.qfeat(q)
        pcl = self.closure_feats(p=p)
        qcl = self.closure_feats(q=q)

        # ---------------- calls
        pk, qk = self.pc_calls(p), self.ps2_calls(q)
        inl_pc = [0, 0, 0]   # size, branches and virtual calls of PS2 callees the PC inlined
        inl_q = [0, 0, 0]    # of PC callees that GCC inlined
        pending = []         # unexplained call differences: (text, sign, callee is virtual)
        maybe = [0, 0, 0]    # unmapped PS2 callees missing on the PC: perhaps inlined there
        maybe_q = [0, 0, 0]  # unmatched PC callees missing on the PS2: perhaps inlined by GCC
        for k in sorted(set(qk) - set(pk)):
            g = qk[k]
            G = self.ps2.get(g)
            name = self.keyname(k)
            t = f"-call {name}"
            if k in ("new", "delete"):
                drop("alloc", t, "allocation (the PC calls a debug new with file and line)"); continue
            if k[0] == "L":
                soft(f"~-lib {name}", "library function"); continue
            why = None
            if G and ctor_dtor_kind(G.name):
                why = "constructor/destructor: MSVC inlines them"
            elif G:
                gs, gf, _, _ = self.qfeat(g)
                if set(self.ps2_calls(g)) & set(pk) or gs & pS or gf & pF:
                    why = "the PC inlined it: its callees or constants are in the PC body"
                elif G.size <= 64:
                    why = f"small ({G.size} bytes): the PC inlined it"
                elif k in self.sys_q:
                    why = "systematic: the PC never calls it where the PS2 does"
                elif G.unit and "/_ps2/" in G.unit:
                    why = "a PS2 platform helper (VU0 math): the PC inlines its own version"
            if why:
                drop("inlined", t, why)
                if G:
                    # each call site holds its own inlined copy (SetAnimHandle 13 times)
                    m = max(1, Q.calls.count(g))
                    inl_pc[0] += G.size * m
                    inl_pc[1] += self.ps2_code(g).br * m
                    inl_pc[2] += len(G.vcalls) * m
                continue
            if k in pcl[3]:
                drop("moved", t, "a PC callee calls it (GCC inlined that callee)"); continue
            if k[0] == "Q":
                if G:
                    maybe[0] += G.size
                    maybe[1] += self.ps2_code(g).br
                    maybe[2] += len(G.vcalls)
                soft("?" + t, "unmapped PS2 callee"); continue
            pending.append((t, -1, g in self.ps2_virtual, G.size if G else 0))
        for k in sorted(set(pk) - set(qk)):
            c = pk[k]
            name = self.keyname(k)
            t = f"+call {name}"
            if k in ("new", "delete"):
                drop("alloc", t, "allocation"); continue
            if k in ("Lisnan", "Lfinite", "L_isnan", "L_finite"):
                drop("assert", t, "isnan/finite in a PC assert"); continue
            if c is not None and c in pcode.assert_calls:
                drop("assert", t, "its result only decides a trap (a PC assert)"); continue
            if k[0] == "L":
                soft(f"~+lib {name}", "library function"); continue
            why = None
            for g in sorted(self.p2q.get(c, ())) if c is not None else ():
                G = self.ps2[g]
                s2, f2, _, _ = self.qfeat(g)
                if self.gcc_inlined(q, g):
                    why = "GCC inlined it: its lines are in the PS2 line table"
                elif ctor_dtor_kind(G.name):
                    why = "constructor/destructor"
                elif set(self.ps2_calls(g)) & set(qk) or s2 & qS or f2 & qF:
                    why = "GCC inlined it: its callees or constants are in the PS2 body"
                elif G.size <= 24:
                    why = f"small ({G.size} bytes)"
                if why:
                    m = max(1, P.calls.count(c))
                    inl_q[0] += G.size * m
                    inl_q[1] += self.ps2_code(g).br * m
                    inl_q[2] += len(self.pc[c].vcalls) * m
                    break
            if not why and c is not None and c in self.pc and not self.p2q.get(c):
                s1, f1, _, _ = self.pfeat(c)
                ck = set(self.pc_calls(c))
                if s1 & qS or f1 & qF or (ck and ck <= set(qk)):
                    why = "GCC inlined it: its callees or constants are in the PS2 body"
                    inl_q[0] += self.pc[c].size / SIZE_SCALE
                    inl_q[2] += len(self.pc[c].vcalls)
            if not why and k in self.sys_p:
                why = "systematic: the PS2 never calls it where the PC does"
            if not why and any(self.ps2[g].unit and "/_ps2/" in self.ps2[g].unit
                               for g in self.p2q.get(c, ())):
                why = "the PS2 partner is a PS2 platform helper (VU0 math): GCC uses its inline version"
            if why:
                drop("inlined", t, why); continue
            if k in qcl[3]:
                drop("moved", t, "a PS2 callee calls it (the PC inlined that callee)"); continue
            if k[0] == "U" and self.pccat.get(c, "").startswith("first-party:pc-only"):
                if c in self.pc and self.pc[c].size <= 24 and not self.pc[c].calls:
                    # a folded tiny setter that sits in a PC-only class's vtable
                    soft(f"?{t}", "a tiny callee without calls: probably folded, not PC-only code")
                else:
                    hard("calls", f"{t} (PC-only code, {self.pccat[c].split(':')[1]})")
                continue
            if k[0] == "U":
                if c in self.pc:
                    maybe_q[0] += self.pc[c].size / SIZE_SCALE
                    maybe_q[1] += self.pc_code(c).jcc - self.pc_code(c).trap_jcc
                    maybe_q[2] += len(self.pc[c].vcalls)
                soft("?" + t, "unmatched PC callee"); continue
            # virtual on either side: MSVC calls a local object's virtuals directly
            virt = c in self.pc_virtual or any(g in self.ps2_virtual for g in self.p2q.get(c, ()))
            pending.append((t, 1, virt, min(
                (self.ps2[g].size for g in self.p2q.get(c, ())), default=0)))

        # ---------------- virtual calls: slot numbers differ between the builds (the D1/D0
        # destructor pair, MSVC's overload order, the learned moves), so only their number is
        # compared, after adding those of the callees one side inlined
        exp_v = max(len(Q.vcalls) + inl_pc[2] - inl_q[2], 0)
        nv = len(P.vcalls)
        # a direct call to a virtual function on one side can be a call through the vtable on
        # the other (GCC calls a member object's virtuals directly)
        lo = min(exp_v, len(Q.vcalls)) - maybe_q[2]
        hi = max(exp_v, len(Q.vcalls)) + maybe[2]
        for k in set(qk) - set(pk):
            if qk[k] in self.ps2_virtual:
                hi += 1
        for k in set(pk) - set(qk):
            if pk[k] in self.pc_virtual:
                lo -= 1
        residual = P.size - SIZE_SCALE * (Q.size + inl_pc[0] - inl_q[0])
        kind = ctor_dtor_kind(Q.name)
        thunk = "thunk to" in Q.name
        for t, sign, virt, size in sorted(pending, key=lambda x: x[3]):
            if virt and sign < 0 and nv >= exp_v and nv > len(Q.vcalls) - 1:
                # equal counts too: the PC calls it through the vtable where GCC devirtualised
                exp_v += 1
                drop("devirtualised", t, "virtual function: the PC calls it through the vtable")
            elif virt and sign < 0 and nv > exp_v:
                exp_v += 1
                drop("devirtualised", t, "virtual function: the PC calls it through the vtable")
            elif virt and sign > 0 and exp_v > nv:
                exp_v -= 1
                drop("devirtualised", t, "virtual function: the PS2 calls it through the vtable")
            elif size and sign < 0 and residual >= 0.6 * SIZE_SCALE * size:
                residual -= 0.6 * SIZE_SCALE * size
                drop("inlined", t, f"the PC body is large enough to hold it inlined ({size} bytes)")
            elif size and sign > 0 and -residual >= 0.6 * SIZE_SCALE * size:
                residual += 0.6 * SIZE_SCALE * size
                drop("inlined", t, f"the PS2 body is large enough to hold it inlined ({size} bytes)")
            elif sign < 0 and nv > exp_v:
                exp_v += 1
                drop("devirtualised", t, "the PC has a spare virtual call: it calls this through the vtable")
            elif kind or thunk:
                soft("~" + t, "in a constructor, destructor or thunk: inlining of members and bases")
            elif sign < 0 and size < MSVC_INLINE_LIMIT:
                soft("~" + t, f"{size} bytes: MSVC may have inlined it without a trace")
            else:
                hard("calls", t)
        lo = max(lo, 0)
        if nv != len(Q.vcalls):
            soft(f"?vcalls {len(Q.vcalls)}->{nv}", f"virtual calls, expected {lo}..{hi} on the PC")

        # ---------------- PC-only classes created inline
        if not kind:
            for cls in sorted({self.pc_only_vt[g] for g in P.globals if g in self.pc_only_vt}):
                hard("calls", f"+vtable {cls} (PC-only class)",
                     "the PC function stores the vtable of a class the PS2 build lacks")

        # ---------------- strings
        dbg = self.debug_strings(p)
        q_only = sorted(qS - pS)
        p_only = sorted(pS - qS - dbg)
        for x in sorted(pS & dbg - qS):
            drop("debug-str", f'+str "{x}"', "argument of compiled-out debug output")
        for s_ in list(q_only):
            m = next((t for t in sorted(pS | pcl[0]) if t.endswith(s_) or s_.endswith(t)), None)
            if m is not None:
                q_only.remove(s_)
                if m in p_only:
                    p_only.remove(m)
                drop("str-merged", f'-str "{s_}"', f'MSVC string tail merging ("{m}")')
        for s_ in list(p_only):
            m = next((t for t in sorted(qS | qcl[0]) if t.endswith(s_) or s_.endswith(t)), None)
            if m is None and self.interior_string(s_):
                m = "a pointer into a longer string"
            if m is not None:
                p_only.remove(s_)
                drop("str-merged", f'+str "{s_}"', f'MSVC string tail merging ("{m}")')
        pc_gstr = None
        pc_tstr = qt_str = None
        pc_imms = {v & 0xffffffff for v, _ in pcode.ints}
        for s_ in q_only:
            if s_ in pcl[0]:
                drop("str-callee", f'-str "{s_}"', "in a PC callee"); continue
            if any(t != s_ and t.endswith(s_) for t in qS):
                drop("str-tail", f'-str "{s_}"', "a tail of another PS2 string of this function"); continue
            if len(s_) <= 4 and int.from_bytes(s_.encode("latin1").ljust(4, b"\0"), "little") in pc_imms:
                drop("str-imm", f'-str "{s_}"', "the PC stores the four bytes as an immediate"); continue
            if pc_tstr is None:
                pc_tstr = self.pc_table_strings(p)
            if s_ in pc_tstr:
                drop("str-table", f'-str "{s_}"', "the PC reaches it through a pointer table or global"); continue
            if pc_gstr is None:
                pc_gstr = {pc_cstring(self.img, g) for g in self.pglobals(p)}
            if s_ in pc_gstr:
                drop("str-copy", f'-str "{s_}"', "the PC copies it inline from the literal (inlined strcpy)")
                continue
            hard("strings", f'-str "{s_}"')
        for s_ in p_only:
            if s_ in qcl[0]:
                drop("str-callee", f'+str "{s_}"', "in a PS2 callee"); continue
            if any(t != s_ and t.endswith(s_) for t in pS):
                drop("str-tail", f'+str "{s_}"', "a tail of another PC string of this function"); continue
            if qt_str is None:
                qt_str = self.ps2_table_strings(q)
            if s_ in qt_str:
                drop("str-table", f'+str "{s_}"', "the PS2 reaches it through a pointer table or global"); continue
            hard("strings", f'+str "{s_}"')

        # ---------------- float constants
        def match(x, pool):
            for y in pool:
                if float_close(x, y) or float_close(-x, y) or (x and y and float_close(1.0 / x, y)):
                    return True
            return False

        qFv = [float(x) for x in qF]
        pFv = [float(x) for x in pF]
        pcl_f = [float(x) for x in pcl[1]]
        qcl_f = [float(x) for x in qcl[1]]
        # a PC literal that is the product or quotient of two PS2 literals (or the reverse):
        # one compiler folded `x * 0.04f * 1024` into `x * 40.96`
        def folded_with(x, a, pool):
            for b in pool:
                for y in (a * b, a / b if b else 0, b / a if a else 0):
                    if y and float_close(abs(x), abs(y)):
                        return True
            return False

        def folded(x, pool):
            return any(folded_with(x, a, pool) for a in pool)

        q_un = [x for x in qFv if not match(x, pFv)]
        p_un = [x for x in pFv if not match(x, qFv)]
        # the factors programmers fold by hand: 2, a half, 2 pi, degrees to radians, TIMETYPE
        factors = [2.0, 0.5, math.pi, 2 * math.pi, math.pi / 180, 180 / math.pi]
        pool_q = q_un + [x for x in qFv if x not in q_un][:12] + factors
        pool_p = p_un + [x for x in pFv if x not in p_un][:12] + factors
        fold_p = {x for x in p_un if any(folded_with(x, a, pool_q) for a in q_un)}
        fold_q = {x for x in q_un if any(folded_with(x, a, pool_p) for a in p_un)}
        if fold_p or fold_q:
            for x in sorted(fold_q):
                drop("const-folded", f"-const {fmt_float(x)}", "a product or quotient of PC literals")
            for x in sorted(fold_p):
                drop("const-folded", f"+const {fmt_float(x)}", "a product or quotient of PS2 literals")
            # the factors of a folded PC literal are gone from the PC, and the reverse
            for x in list(q_un):
                if any(folded_with(y, x, pool_q) for y in fold_p):
                    fold_q.add(x)
            for x in list(p_un):
                if any(folded_with(y, x, pool_p) for y in fold_q):
                    fold_p.add(x)
        qFv = [x for x in qFv if x not in fold_q]
        pFv = [x for x in pFv if x not in fold_p]
        q_skip = fold_q
        p_skip = fold_p
        pgl_f = gq_f = None
        un_q, un_p = [], []
        for x in sorted(qFv):
            if match(x, pFv):
                continue
            if match(x, pcl_f):
                drop("const-callee", f"-const {fmt_float(x)}", "in a PC callee"); continue
            if pgl_f is None:
                pgl_f = self.pc_global_floats(p)
            if match(x, pgl_f):
                drop("const-global", f"-const {fmt_float(x)}", "the PC reads it from a global or static table")
                continue
            un_q.append(x)
        for x in sorted(pFv):
            if match(x, qFv):
                continue
            if match(x, qcl_f):
                drop("const-callee", f"+const {fmt_float(x)}", "in a PS2 callee"); continue
            if gq_f is None:
                gq_f = self.ps2_global_floats(q)
            if match(x, gq_f):
                drop("const-global", f"+const {fmt_float(x)}", "the PS2 reads it from a global or static table")
                continue
            un_p.append(x)
        # floats that the other compiler handles as integers or folds into integer code
        pc_bits = {v & 0xffffffff for v, _ in pcode.ints}
        q_bits = {v & 0xffffffff for v, _ in qcode.ints} | qcode.luivals
        calls_rand = any(norm_lib(e) == "rand" for e in P.extcalls) or \
            any(self.ps2[c].name == "rand" for c in Q.calls if c in self.ps2)
        cl_p = cl_q = None

        def bits(x):
            return struct.unpack("<I", struct.pack("<f", x))[0]

        def explain_q(x):
            if bits(x) in pc_bits:
                return "the PC uses its bit pattern as an integer (cmp [x], 0x4479c000)"
            t = x * 1024
            if abs(t) >= 1 and abs(t - round(t)) < 1e-3 and (int(round(t)) in pI or -int(round(t)) in pI):
                return "TIMETYPE: the PC adds or compares N * 1024 fixed-point seconds"
            if calls_rand and abs(x) < 1e-6:
                r = x * 2.0 ** 31
                if abs(r - round(r, 2)) < 1e-3 * max(1, abs(r)):
                    return "rand() scaled by 2^31 (newlib RAND_MAX); MSVC scales by 1/32767"
            return None

        def explain_p(x):
            if bits(x) in q_bits:
                return "the PS2 uses its bit pattern as an integer (lui 0xc3fa)"
            if calls_rand:
                for d in (32767.0, 32768.0):
                    r = x * d
                    if abs(r - round(r, 2)) < 1e-3 * max(1, abs(r)):
                        return "rand() scaled by 1/32767 (MSVC RAND_MAX)"
            return None
        for x in list(un_q):
            why = explain_q(x)
            if why is None:
                if cl_p is None:
                    cl_p = [float(y) for c in self.pc[p].callers if c in self.pc for y in self.pfeat(c)[1]]
                if match(x, cl_p):
                    why = "in a PC caller (the constant moved up a level)"
            if why:
                un_q.remove(x)
                drop("const-int", f"-const {fmt_float(x)}", why)
        for x in list(un_p):
            why = explain_p(x)
            if why is None:
                if cl_q is None:
                    cl_q = [float(y) for c in Q.callers if c in self.ps2 for y in self.qfeat(c)[1]]
                if match(x, cl_q):
                    why = "in a PS2 caller (the constant moved down a level)"
            if why:
                un_p.remove(x)
                drop("const-int", f"+const {fmt_float(x)}", why)
        # A literal changed on both sides is a substitution; a literal on one side only is
        # reported when it is round (three significant digits or fewer, as programmers write
        # them). Non-round one-sided values are mostly constants one compiler folded
        # (2 / (b - a), log2 through fyl2x, numeric_limits<float>::max()).
        def round_(x):
            return f32(float(f"{x:.3g}")) == f32(x)
        both = bool(un_q) and bool(un_p)
        for x in un_q:
            if both or round_(x):
                hard("constants", f"-const {fmt_float(x)}")
            else:
                soft(f"?-const {fmt_float(x)}", "one-sided and not round: probably folded")
        for x in un_p:
            if both or round_(x):
                hard("constants", f"+const {fmt_float(x)}")
            else:
                soft(f"?+const {fmt_float(x)}", "one-sided and not round: probably folded")

        # ---------------- integer literals
        # a bound differs by one between the compilers (GCC tests `x <= 1000` as `slti 1001`)
        iq = [v for v in sorted(qV - pV) if not ({v, -v, v - 1, v + 1} & pI)]
        ip = [v for v in sorted(pV - qV) if not ({v, -v, v - 1, v + 1} & qI)]
        # a range test `a < x && x < b` is `(unsigned)(x - a - 1) < b - a - 1` for one compiler
        def span(v, pool):
            pool = [x for x in pool if abs(x) > 16][:40]
            return any(abs(abs(b - a) - abs(v)) <= 1 for a in pool for b in pool if a != b)
        iq = [v for v in iq if not span(v, pI)]
        ip = [v for v in ip if not span(v, qI)]
        # a float bit pattern compared or stored as an integer on one side only
        pFf = [float(x) for x in pF]
        qFf = [float(x) for x in qF]
        iq = [v for v in iq if not (bits_as_float(v) is not None and match(bits_as_float(v), pFf))]
        ip = [v for v in ip if not (bits_as_float(v) is not None and match(bits_as_float(v), qFf))]
        # a bound in elements on one side and in bytes on the other (`cmp eax, 0x168`: 9 sprites
        # of 0x28 bytes; `aStackPtr - aStack < 100` on ints is `< 400`)
        def scaled(v, pool):
            return any(v % k == 0 and abs(v // k) > 8 and v // k in pool for k in (2, 4, 8, 12, 16))
        iq = [v for v in iq if not scaled(v, pI)]
        ip = [v for v in ip if not scaled(v, qI)]
        iq2 = []
        for v in iq:
            if v in pcl[2]:
                drop("int-callee", f"-int {v}", "in a PC callee")
            else:
                iq2.append(v)
        ip2 = []
        for v in ip:
            if v in qcl[2]:
                drop("int-callee", f"+int {v}", "in a PS2 callee")
            else:
                ip2.append(v)
        if iq2 and ip2:
            for v in iq2:
                hard("constants", f"-int {v}", "both sides have an unmatched literal")
            for v in ip2:
                hard("constants", f"+int {v}", "both sides have an unmatched literal")
        else:
            for v in iq2:
                soft(f"?-int {v}", "literal on one side only")
            for v in ip2:
                soft(f"?+int {v}", "literal on one side only")

        # ---------------- globals
        pg, qg = self.pglobals(p), self.qglobals(q)
        for g in sorted(qg):
            a = self.gmap_r.get(g)
            if a is not None and a not in pg and a not in pcl[4]:
                sym = self.ps2_symbol(g)
                soft(f"?-glob {sym}", "global only touched on the PS2")
        for a in sorted(pg):
            g = self.gmap.get(a)
            if g is not None and g not in qg and g not in qcl[4]:
                soft(f"?+glob {self.ps2_symbol(g)}", "global only touched on the PC")

        # ---------------- size, branches, stubs
        # MSVC tests the result of every `new` (and of every pool allocation behind an inlined
        # class operator new) before running the constructor
        pb = max(pcode.jcc - pcode.trap_jcc - sum(1 for c in P.calls if self.pckey.get(c) == "new"
                                                  or c in ALLOC_PC), 0)
        qb = qcode.br - qcode.div_traps
        psize = max(P.size, pcode.size)       # a body Ghidra cut short, extended
        exp_size = max(Q.size + inl_pc[0] - inl_q[0], Q.size * 0.5)
        exp_br = max(qb + inl_pc[1] - inl_q[1], qb // 2)
        lr = math.log((psize + 24) / (exp_size * SIZE_SCALE + 24))
        # unmatched callees on one side may hold code the other side inlined (CHUNKFILE accessors,
        # the 31 ZAudioControllerType constructors)
        lr_maybe = math.log((psize + maybe_q[0] * SIZE_SCALE + 24) /
                            ((Q.size + maybe[0]) * SIZE_SCALE + 24))
        stats = dict(pc_size=psize, ps2_size=Q.size, pc_br=pb, ps2_br=qb,
                     exp_size=round(exp_size), exp_br=exp_br, lr=round(lr, 2))
        stub = None
        pc_any = set(P.calls) | set(P.extcalls)
        if qcode.stub and not pcode.stub and (pc_any or pb >= 2 or P.size >= 40):
            stub = "PS2 stub"
        elif pcode.stub and not qcode.stub and (Q.calls or qb >= 2 or Q.size >= 48):
            stub = "PC stub"
        if stub and ("thunk" in Q.name or kind):   # thunks and (D2/C2) copies are compiler output
            stub = None
        if stub == "PS2 stub" and not qcode.breaks and P.size <= 32 and P.calls and all(
                self.pckey.get(c) == "delete" or
                any(ctor_dtor_kind(self.ps2[g].name) == "dtor" for g in self.p2q.get(c, ())) for c in P.calls):
            # MSVC destroys by-value class arguments in the callee: an empty body that frees its
            # zstring argument (ZListDataInterface::SetWindow)
            stub = None
            drop("byvalue-arg", "PS2 stub", "the PC body only destroys its by-value argument")
        if stub:
            hard("stub-on-one-side", f"{stub} (PC {P.size} bytes, PS2 {Q.size} bytes)")
        else:
            # the expected PC size is 0.77 of the PS2 size, with or without the callees one side
            # inlined; the ratio nearer to 1 is used, so a wrong inlining guess cannot flag a pair
            raw = math.log((psize + 24) / (Q.size * SIZE_SCALE + 24))
            lr = 0.0 if raw * lr <= 0 else min(raw, lr, key=abs)
            lr = 0.0 if lr * lr_maybe <= 0 else min(lr, lr_maybe, key=abs)
            stats["lr"] = round(lr, 2)
            ratio, gap = (6.0, 400) if kind else (2.5, 200)
            if abs(lr) > math.log(ratio) and abs(psize - Q.size * SIZE_SCALE) > gap:
                hard("structure", f"size PC {psize} / PS2 {Q.size} bytes "
                                  f"(x{math.exp(lr):.1f} of the expected PC size)")
            blo, bhi = min(qb, exp_br), max(qb, exp_br)
            blo = min(blo, max(qb - maybe_q[1], 0))   # branches an unmatched PC callee may hold
            bhi = max(bhi, qb + maybe[1])
            boff = pb - bhi if pb > bhi else blo - pb if pb < blo else 0
            if boff >= 12 and max((pb + 2) / (bhi + 2), (blo + 2) / (pb + 2)) > 3:
                hard("structure", f"branches PS2 {qb} -> PC {pb}")
        return real, weak, noise, stats

    def pc_table_strings(self, p):
        """Strings that the PC function and its direct callees can reach through the first 64
        words of the globals they touch: string tables indexed at run time (szActionNames,
        g_aHM3ItemTypeNameList) and `static const char *` globals."""
        out = set()
        gs = set(self.pglobals(p))
        for c in self.pc_closure(p, 1):
            gs |= self.pglobals(c)
        for g in gs:
            off = g - PC_BASE
            if not 0 <= off < len(self.img) - 4:
                continue
            for k in range(64):
                if off + 4 * k + 4 > len(self.img):
                    break
                v = struct.unpack_from("<I", self.img, off + 4 * k)[0]
                if PC_BASE <= v < PC_BASE + len(self.img) and not self.in_code(v):
                    st = pc_cstring(self.img, v)
                    if st is not None:
                        out.add(st)
        return out

    def ps2_table_strings(self, q):
        """The PS2 counterpart of pc_table_strings, over the globals and read-only initialisers
        of the function and its direct callees."""
        out = set()
        gs = set(self.ps2[q].globals) | self.ps2_code(q).const_addrs
        for g in self.ps2_closure(q, 1):
            gs |= set(self.ps2[g].globals)
        for g in gs:
            for k in range(64):
                v = self.mem.word(g + 4 * k)
                if v is None:
                    break
                if self.mem.in_sections(v):
                    st = self.mem.cstring(v)
                    if st is not None:
                        out.add(st)
        return out

    def ps2_global_floats(self, q):
        """Floats stored in the first 64 bytes of the globals q and its callees touch: a value
        one side reads from a static table (`s_CrouchOffset`) is not a literal there."""
        out = []
        gs = set(self.qglobals(q))
        for g in self.ps2_closure(q, 1):
            gs |= self.qglobals(g)
        for g in gs:
            for k in range(16):
                v = self.mem.word(g + 4 * k)
                x = bits_as_float(v) if v is not None else None
                if x is not None and plausible_float(x):
                    out.append(x)
        return out

    def pc_global_floats(self, p):
        out = []
        gs = set(self.pglobals(p))
        for c in self.pc_closure(p, 1):
            gs |= self.pglobals(c)
        for g in gs:
            off = g - PC_BASE
            if 0 <= off < len(self.img) - 64:
                for k in range(16):
                    x = bits_as_float(struct.unpack_from("<I", self.img, off + 4 * k)[0])
                    if x is not None and plausible_float(x):
                        out.append(x)
        # floats Ghidra saw read from writable data are globals too, but are already in pF
        return out

    def ps2_symbol(self, g):
        n = self.ps2sym.get(g)
        return n if n else f"ps2:{g:08x}"


def norm_lib(n):
    n = n.lower().lstrip("_")
    n = re.sub(r"^(?:imp_)+", "", n)
    alias = {"stricmp": "strcasecmp", "strnicmp": "strncasecmp", "strcmpi": "strcasecmp",
             "sqrtf": "sqrt", "sinf": "sin", "cosf": "cos", "atan2f": "atan2", "powf": "pow",
             "fabsf": "fabs", "floorf": "floor", "ceilf": "ceil", "acosf": "acos", "asinf": "asin",
             "tanf": "tan", "atanf": "atan", "expf": "exp", "logf": "log", "fmodf": "fmod",
             "cipow": "pow", "cisqrt": "sqrt", "cisin": "sin", "cicos": "cos", "ciatan2": "atan2",
             "ciacos": "acos", "ciasin": "asin", "cifmod": "fmod", "ciexp": "exp", "cilog": "log"}
    return alias.get(n, n)


def categorise(row, real, weak):
    flags = [c for c in CATEGORY_ORDER if real.get(c)]
    if row["relation"] == "platform":
        flags.insert(0, "platform")
    if weak:
        flags.append("minor")
    cat = flags[0] if flags else "same"
    return cat, flags


def main():
    C = Comparer()
    if "--explain" in sys.argv:
        addrs = {int(a, 16) for a in sys.argv[sys.argv.index("--explain") + 1:]}
        for r in C.rows:
            if int(r["pc_addr"], 16) in addrs or int(r["ps2_addr"], 16) in addrs:
                tr = []
                real, weak, noise, st = C.compare(r, tr)
                cat, flags = categorise(r, real, weak)
                print("=" * 100)
                print(f"PC {r['pc_addr']}  PS2 {r['ps2_addr']}  {r['ps2_name']}  [{r['relation']}, "
                      f"{r['method']}/{r['confidence']}]  -> {cat}  {','.join(flags)}")
                print("   ", st)
                print("\n".join(tr))
                print("    noise:", dict(noise))
        return
    out = []
    for r in C.rows:
        real, weak, noise, st = C.compare(r)
        cat, flags = categorise(r, real, weak)
        out.append((r, cat, flags, real, weak, noise, st))
    write_outputs(C, out)


def tsv_field(v):
    """Control characters in string literals (\n, \r, \t) written as escapes, so every row is one
    line. Read the file with csv.QUOTE_NONE: evidence contains double quotes."""
    return re.sub(r"[\x00-\x1f\x7f]", lambda m: {"\n": "\\n", "\r": "\\r", "\t": "\\t"}.get(
        m.group(0), f"\\x{ord(m.group(0)):02x}"), v)


def write_outputs(C, out):
    cols = ["pc_addr", "ps2_addr", "ps2_name", "src_file", "subsystem", "relation", "confidence",
            "category", "flags", "pc_size", "ps2_size", "pc_branches", "ps2_branches", "evidence",
            "minor", "noise"]
    with open(OUT / "diffs.tsv", "w", encoding="utf-8", newline="") as f:
        f.write("\t".join(cols) + "\n")
        for r, cat, flags, real, weak, noise, st in out:
            ev = [e for c in CATEGORY_ORDER for e in real.get(c, ())]
            vals = [r["pc_addr"], r["ps2_addr"], r["ps2_name"], r["src_file"], subsystem(r["src_file"]),
                    r["relation"], r["confidence"], cat, ",".join(flags), str(st["pc_size"]),
                    str(st["ps2_size"]), str(st["pc_br"]), str(st["ps2_br"]), "; ".join(ev),
                    "; ".join(weak), ",".join(f"{k}={v}" for k, v in sorted(noise.items()))]
            f.write("\t".join(tsv_field(v) for v in vals) + "\n")
    cats = collections.Counter(o[1] for o in out)
    by_sub = collections.defaultdict(collections.Counter)
    for r, cat, *_ in out:
        by_sub[subsystem(r["src_file"])][cat] += 1
    flag_counts = collections.Counter(fl for o in out for fl in o[2])
    lines = [f"PC/PS2 pair comparison: {len(out)} pairs (tools/pccompare/compare_pairs.py)", ""]
    lines.append("By category (each pair once, first matching category in the order below):")
    for c in CATEGORY_ORDER:
        lines.append(f"  {c:18} {cats.get(c, 0):6}   (flag set on {flag_counts.get(c, 0)} pairs)")
    lines.append("")
    order = ["same", "minor", "constants", "calls", "strings", "structure", "stub-on-one-side", "platform"]
    head = f"{'subsystem':34}" + "".join(f"{c[:9]:>10}" for c in order) + f"{'total':>8}"
    lines.append("By top-level src/ directory:")
    lines.append(head)
    for sub, c in sorted(by_sub.items(), key=lambda kv: -sum(kv[1].values())):
        lines.append(f"{sub:34}" + "".join(f"{c.get(k, 0):10}" for k in order) + f"{sum(c.values()):8}")
    tot = collections.Counter(o[1] for o in out)
    lines.append(f"{'all':34}" + "".join(f"{tot.get(k, 0):10}" for k in order) + f"{len(out):8}")
    lines.append("")
    ev = collections.Counter()
    for r, cat, flags, real, *_ in out:
        for c in ("calls", "strings", "constants"):
            for e in real.get(c, ()):
                ev[e] += 1
    lines.append("Most frequent evidence items (a high count usually means a build-wide pattern):")
    for e, n in ev.most_common(40):
        lines.append(f"  {n:5}  {e}")
    lines.append("")
    lines.append(f"Learned: {len(C.sys_p)} callees inlined by GCC almost everywhere, {len(C.sys_q)} "
                 f"inlined by MSVC almost everywhere, {len(C.gmap)} global correspondences.")
    open(OUT / "diffs-summary.txt", "w", encoding="utf-8").write("\n".join(lines) + "\n")
    print("\n".join(lines[:12]))
    print(f"wrote {OUT / 'diffs.tsv'} and diffs-summary.txt")


if __name__ == "__main__":
    main()
