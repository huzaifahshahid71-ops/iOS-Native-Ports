#!/usr/bin/env python3
"""Checks XenonRecomp's output for single PowerPC instructions.

Each test is a short function (encoded here, ending in blr), a starting state
and the expected state. insn_harness turns the functions into C++ with
XenonRecomp's emitter; this script writes a driver that sets the state, calls
each function and compares, compiles it all with the host compiler and runs it.
Expected values come from the PowerPC/VMX128 definitions (and Xenia where the
Xbox 360 differs), written out independently of the emitter.

Vectors are given in guest order (element 0 first, big-endian bytes); the
driver stores them reversed, as the recompiled code expects.

Usage: tools/insn_tests/run_tests.py [build dir]   (default: build/release)
"""

import math
import os
import struct
import subprocess
import sys
import tempfile

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
XENON = os.path.join(ROOT, "thirdparty", "XenonRecomp")

# ---------------------------------------------------------------------------
# Encoding
# ---------------------------------------------------------------------------

BLR = 0x4E800020


def D(op, rt, ra, imm):
    return (op << 26) | (rt << 21) | (ra << 16) | (imm & 0xFFFF)


def X(xo, rt, ra, rb, rc=0, op=31):
    return (op << 26) | (rt << 21) | (ra << 16) | (rb << 11) | (xo << 1) | rc


def XO(xo, rt, ra, rb, oe=0, rc=0):
    return (31 << 26) | (rt << 21) | (ra << 16) | (rb << 11) | (oe << 10) | (xo << 1) | rc


def XL(xo, bt, ba, bb, lk=0):
    return (19 << 26) | (bt << 21) | (ba << 16) | (bb << 11) | (xo << 1) | lk


def BC(bo, bi, bd, lk=0):
    return (16 << 26) | (bo << 21) | (bi << 16) | (bd & 0xFFFC) | lk


def I(li, lk=0):
    return (18 << 26) | (li & 0x3FFFFFC) | lk


def M(op, rs, ra, rb, mb, me, rc=0):
    return (op << 26) | (rs << 21) | (ra << 16) | (rb << 11) | (mb << 6) | (me << 1) | rc


def mb6(mb):
    return (((mb & 0x1F) << 1) | (mb >> 5)) << 5


def MD(xo, rs, ra, sh, mb, rc=0):
    return (30 << 26) | (rs << 21) | (ra << 16) | ((sh & 0x1F) << 11) | mb6(mb) | (xo << 2) | ((sh >> 5) << 1) | rc


def MDS(xo, rs, ra, rb, mb, rc=0):
    return (30 << 26) | (rs << 21) | (ra << 16) | (rb << 11) | mb6(mb) | (xo << 1) | rc


def VX(xo, vd, va, vb):
    return (4 << 26) | (vd << 21) | (va << 16) | (vb << 11) | xo


def VC(xo, vd, va, vb, rc=0):
    return (4 << 26) | (vd << 21) | (va << 16) | (vb << 11) | (rc << 10) | xo


def VA(xo, vd, va, vb, vc):
    return (4 << 26) | (vd << 21) | (va << 16) | (vb << 11) | (vc << 6) | xo


def vd128(v):
    return ((v & 0x60) >> 3) | ((v & 0x1F) << 21)


def va128(v):
    return ((v & 0x40) << 4) | (v & 0x20) | ((v & 0x1F) << 16)


def vb128(v):
    return ((v & 0x60) >> 5) | ((v & 0x1F) << 11)


def VX128(op, xop, vd, va, vb):
    return (op << 26) | (xop & 0x3D0) | vd128(vd) | va128(va) | vb128(vb)


def VPKD3D128(vd, vb, kind, mask, shift):
    return (6 << 26) | (1552 & 0x730) | vd128(vd) | vb128(vb) | (kind << 18) | (mask << 16) | (shift << 6)


def VUPKD3D128(vd, vb, uimm):
    return (6 << 26) | (2032 & 0x7F0) | vd128(vd) | vb128(vb) | (uimm << 16)


# ---------------------------------------------------------------------------
# Values
# ---------------------------------------------------------------------------

def f32bits(x):
    return struct.unpack(">I", struct.pack(">f", x))[0]


def f64bits(x):
    return struct.unpack(">Q", struct.pack(">d", x))[0]


def vwords(*words):
    """Guest vector from four 32-bit words."""
    return b"".join(struct.pack(">I", w & 0xFFFFFFFF) for w in words)


def vfloats(*floats):
    return b"".join(struct.pack(">f", x) for x in floats)


def vhalves(*halves):
    return b"".join(struct.pack(">H", h & 0xFFFF) for h in halves)


def vbytes(*values):
    return bytes(v & 0xFF for v in values)


def half(x):
    """Float to Xenos half (no infinities: values above 65504 saturate to 0x7FFF)."""
    if x != x or abs(x) > 65504.0:
        return 0x7FFF | (0x8000 if (x != x or x < 0) and math.copysign(1, x) < 0 else 0)
    return struct.unpack(">H", struct.pack(">e", x))[0]


def three(n):
    """The 3.0 + n form vpkd3d128/vupkd3d128 use for packed integers."""
    return (0x40400000 + n) & 0xFFFFFFFF


# ---------------------------------------------------------------------------
# Tests: (name, [words], {start state}, {expected state})
# State keys: r3..., f1... (float bits as int), v1... (16 guest bytes),
# cr0..cr7 ("lt gt eq so" letters that are set), ca, ctr, lr, calls (number of
# test_callee calls), indirect (list of indirect call targets), mem
# {address: bytes}.
# ---------------------------------------------------------------------------

TESTS = []


def test(name, words, start=None, expect=None):
    TESTS.append((name, list(words) + [BLR], start or {}, expect or {}))


# --- vpkd3d128 -------------------------------------------------------------
# D3D color: ARGB from (x, y, z, w) floats in 3.0 + c/255 form, clamped.
color_in = vwords(three(0x11), three(0x22), three(0x33), three(0x44))
test("pk_color", [VPKD3D128(1, 2, 0, 1, 3)], {"v1": vwords(0, 0, 0, 0), "v2": color_in},
     {"v1": vwords(0, 0, 0, 0x44112233)})
test("pk_color_clamp", [VPKD3D128(1, 2, 0, 1, 3)], {"v1": vwords(0, 0, 0, 0), "v2": vwords(f32bits(2.0), three(0x1FF), three(0x80), f32bits(float("nan")))},
     {"v1": vwords(0, 0, 0, 0x0000FF80)})
test("pk_color_mask2", [VPKD3D128(1, 2, 0, 2, 1)], {"v1": vwords(1, 2, 3, 4), "v2": color_in},
     {"v1": vwords(1, 2, 0x44112233, 0)})
test("pk_short2", [VPKD3D128(1, 2, 1, 1, 3)], {"v1": vwords(9, 9, 9, 9), "v2": vwords(three(-5), three(40000), 0, 0)},
     {"v1": vwords(9, 9, 9, (0xFFFB << 16) | 0x7FFF)})
test("pk_packed32", [VPKD3D128(1, 2, 2, 1, 3)], {"v1": vwords(0, 0, 0, 0), "v2": vwords(three(-1), three(511), three(-600), three(2))},
     {"v1": vwords(0, 0, 0, (2 << 30) | (0x201 << 20) | (0x1FF << 10) | 0x3FF)})
test("pk_float16_2", [VPKD3D128(1, 2, 3, 1, 3)], {"v1": vwords(0, 0, 0, 0), "v2": vfloats(1.5, -2.0, 7.0, 8.0)},
     {"v1": vwords(0, 0, 0, (half(1.5) << 16) | half(-2.0))})
test("pk_short4", [VPKD3D128(1, 2, 4, 2, 2)], {"v1": vwords(0, 0, 0, 0), "v2": vwords(three(1), three(-2), three(3), three(-40000))},
     {"v1": vwords(0, 0, (1 << 16) | 0xFFFE, (3 << 16) | 0x8001)})
test("pk_float16_4", [VPKD3D128(1, 2, 5, 2, 2)], {"v1": vwords(0, 0, 0, 0), "v2": vfloats(1.0, 0.5, -3.25, 100000.0)},
     {"v1": vwords(0, 0, (half(1.0) << 16) | half(0.5), (half(-3.25) << 16) | 0x7FFF)})

# --- vupkd3d128 ------------------------------------------------------------
test("upk_color", [VUPKD3D128(1, 2, 0 << 2)], {"v2": vwords(0, 0, 0, 0x44112233)},
     {"v1": vwords(0x3F800011, 0x3F800022, 0x3F800033, 0x3F800044)})
test("upk_short2", [VUPKD3D128(1, 2, 1 << 2)], {"v2": vwords(0, 0, 0, (0xFFFB << 16) | 0x8000)},
     {"v1": vwords(three(-5), 0x7FC00000, 0, f32bits(1.0))})
test("upk_packed32", [VUPKD3D128(1, 2, 2 << 2)], {"v2": vwords(0, 0, 0, (3 << 30) | (0x200 << 20) | (0x1FF << 10) | 0x3FF)},
     {"v1": vwords(three(-1), three(511), 0x7FC00000, 0x3F800003)})
test("upk_float16_2", [VUPKD3D128(1, 2, 3 << 2)], {"v2": vwords(0, 0, 0, (half(1.5) << 16) | half(-2.0))},
     {"v1": vfloats(1.5, -2.0, 0.0, 1.0)})
test("upk_short4", [VUPKD3D128(1, 2, 4 << 2)], {"v2": vwords(0, 0, (1 << 16) | 0xFFFE, (3 << 16) | 0x8000)},
     {"v1": vwords(three(1), three(-2), three(3), 0x7FC00000)})
test("upk_float16_4", [VUPKD3D128(1, 2, 5 << 2)], {"v2": vwords(0, 0, (half(1.0) << 16) | half(0.5), (0x7C00 << 16) | 0x0001)},
     {"v1": vfloats(1.0, 0.5, 65536.0, 0.0)})

# --- branches --------------------------------------------------------------
# Each: the branch, "li r3, 1" (skipped when taken), "li r4, 2".
LI3 = D(14, 3, 0, 1)
LI4 = D(14, 4, 0, 2)


def branch_test(name, branch, start, taken, extra=None):
    expect = {"r3": 0 if taken else 1, "r4": 2}
    expect.update(extra or {})
    start = dict(start)
    start.setdefault("r3", 0)
    test(name, [branch, LI3, LI4], start, expect)


# bdnzt: --ctr; branch if ctr != 0 and the CR bit is set (cr1.gt = bit 5)
branch_test("bdnzt_taken", BC(8, 5, 8), {"ctr": 2, "cr1": "gt"}, True, {"ctr": 1})
branch_test("bdnzt_ctr0", BC(8, 5, 8), {"ctr": 1, "cr1": "gt"}, False, {"ctr": 0})
branch_test("bdnzt_bit_clear", BC(8, 5, 8), {"ctr": 2, "cr1": ""}, False, {"ctr": 1})
# bdzf: --ctr; branch if ctr == 0 and the CR bit is clear (cr2.lt = bit 8)
branch_test("bdzf_taken", BC(2, 8, 8), {"ctr": 1, "cr2": ""}, True, {"ctr": 0})
branch_test("bdzf_bit_set", BC(2, 8, 8), {"ctr": 1, "cr2": "lt"}, False, {"ctr": 0})
# bdnzf on a bit other than eq (the old code always tested eq)
branch_test("bdnzf_gt", BC(0, 1, 8), {"ctr": 3, "cr0": "eq"}, True, {"ctr": 2})
branch_test("bdnzf_gt_set", BC(0, 1, 8), {"ctr": 3, "cr0": "gt"}, False, {"ctr": 2})
# bso / bns cr3
branch_test("bso_taken", BC(12, 15, 8), {"cr3": "so"}, True)
branch_test("bso_not", BC(12, 15, 8), {"cr3": ""}, False)
branch_test("bns_taken", BC(4, 15, 8), {"cr3": ""}, True)
# bnslr: return when so is clear
test("bnslr_taken", [XL(16, 4, 15, 0), LI3], {"r3": 0, "cr3": ""}, {"r3": 0})
test("bnslr_not", [XL(16, 4, 15, 0), LI3], {"r3": 0, "cr3": "so"}, {"r3": 1})
# Calls: test_callee sits 0x800 bytes after each test function.
test("bcl_call", [BC(12, 2, 0x800, lk=1)], {"cr0": "eq"}, {"calls": 1, "lr": "next"})
test("bcl_nocall", [BC(12, 2, 0x800, lk=1)], {"cr0": ""}, {"calls": 0})
test("bdnzl_call", [BC(16, 0, 0x800, lk=1)], {"ctr": 2}, {"calls": 1, "ctr": 1})
# bltctrl: call ctr when cr0.lt
test("bltctrl", [XL(528, 12, 0, 0, lk=1)], {"cr0": "lt", "ctr": 0x82345678}, {"indirect": [0x82345678]})
test("bltctrl_not", [XL(528, 12, 0, 0, lk=1)], {"cr0": "", "ctr": 0x82345678}, {"indirect": []})
# bnectr is in the original set; bgectr: tail call through ctr when !lt
test("bgectr", [XL(528, 4, 0, 0), LI3], {"r3": 0, "cr0": "", "ctr": 0x82111110}, {"indirect": [0x82111110], "r3": 0})
# blrl: call lr, lr becomes the next instruction
test("blrl", [XL(16, 20, 0, 0, lk=1)], {"lr": 0x82222220}, {"indirect": [0x82222220]})
# beqlrl
test("beqlrl", [XL(16, 12, 2, 0, lk=1)], {"cr0": "eq", "lr": 0x82333330}, {"indirect": [0x82333330]})
# bdnzlr: return while ctr != 0
test("bdnzlr", [XL(16, 16, 0, 0), LI3], {"r3": 0, "ctr": 5}, {"r3": 0, "ctr": 4})
test("bdnzlr_last", [XL(16, 16, 0, 0), LI3], {"r3": 0, "ctr": 1}, {"r3": 1, "ctr": 0})

# --- condition register ----------------------------------------------------
test("cror", [XL(449, 0, 5, 10)], {"cr0": "", "cr1": "gt", "cr2": ""}, {"cr0": "lt"})
test("crnor", [XL(33, 3, 5, 10)], {"cr0": "", "cr1": "", "cr2": ""}, {"cr0": "so"})
test("crnot", [XL(33, 2, 6, 6)], {"cr0": "eq", "cr1": "eq"}, {"cr0": ""})
test("crset", [XL(289, 4, 4, 4)], {"cr1": ""}, {"cr1": "lt"})
test("crclr", [XL(193, 6, 6, 6)], {"cr1": "eq gt"}, {"cr1": "gt"})
test("crmove", [XL(449, 1, 14, 14)], {"cr0": "", "cr3": "eq"}, {"cr0": "gt"})
test("crandc", [XL(129, 0, 1, 2)], {"cr0": "gt"}, {"cr0": "gt lt"})
test("creqv", [XL(289, 0, 1, 2)], {"cr0": "gt eq"}, {"cr0": "gt eq lt"})
test("crxor", [XL(193, 3, 1, 2)], {"cr0": "gt"}, {"cr0": "gt so"})
test("mcrf", [XL(0, 7 << 2, 2 << 2, 0)], {"cr2": "lt so", "cr7": "eq"}, {"cr7": "lt so"})
test("mtcrf", [X(144, 3, 0, 0) | (0x21 << 12)], {"r3": 0x0A00000C, "cr2": "lt", "cr7": "", "cr0": ""},
     {"cr2": "lt eq", "cr7": "lt gt", "cr0": ""})
test("mfocrf_cr2", [X(19, 3, 0, 0) | (1 << 20) | (0x20 << 12)], {"cr2": "lt eq"}, {"r3": 0x00A00000})
test("mfocrf_cr7", [X(19, 3, 0, 0) | (1 << 20) | (0x01 << 12)], {"cr7": "gt so"}, {"r3": 0x5})

# --- integer ---------------------------------------------------------------
test("addc", [XO(10, 3, 4, 5)], {"r4": 0xFFFFFFFF, "r5": 2}, {"r3": 0x100000001, "ca": 1})
test("addme", [XO(234, 3, 4, 0)], {"r4": 0, "ca": 0}, {"r3": 0xFFFFFFFFFFFFFFFF, "ca": 0})
test("addme_ca", [XO(234, 3, 4, 0)], {"r4": 5, "ca": 1}, {"r3": 5, "ca": 1})
test("subfze", [XO(200, 3, 4, 0)], {"r4": 0, "ca": 1}, {"r3": 0, "ca": 1})
test("subfze_nc", [XO(200, 3, 4, 0)], {"r4": 1, "ca": 1}, {"r3": 0xFFFFFFFFFFFFFFFF, "ca": 0})
test("subfme", [XO(232, 3, 4, 0)], {"r4": 0xFFFFFFFF, "ca": 0}, {"r3": 0xFFFFFFFEFFFFFFFF, "ca": 0})
test("eqv_rc", [X(284, 4, 3, 5, rc=1)], {"r4": 0xF0F0, "r5": 0xF0F0, "cr0": ""}, {"r3": 0xFFFFFFFFFFFFFFFF, "cr0": "lt"})
test("rlwnm", [M(23, 4, 3, 5, 24, 31)], {"r4": 0x12345678, "r5": 8}, {"r3": 0x12})
test("rldcl", [MDS(8, 4, 3, 5, 56)], {"r4": 0x0123456789ABCDEF, "r5": 8}, {"r3": 0x01})
test("rldcr", [MDS(9, 4, 3, 5, 7)], {"r4": 0x0123456789ABCDEF, "r5": 8}, {"r3": 0x2300000000000000})
test("rldic", [MD(2, 4, 3, 8, 48)], {"r4": 0x0123456789ABCDEF}, {"r3": 0xEF00})
test("mulhd", [XO(73, 3, 4, 5)], {"r4": 0xFFFFFFFFFFFFFFFF, "r5": 5}, {"r3": 0xFFFFFFFFFFFFFFFF})
test("mulhdu", [XO(9, 3, 4, 5)], {"r4": 0xFFFFFFFFFFFFFFFF, "r5": 5}, {"r3": 4})
test("mfxer", [X(339, 3, 1, 0)], {"ca": 1}, {"r3": 0x20000000})
test("mfctr", [X(339, 3, 9, 0)], {"ctr": 0x1234}, {"r3": 0x1234})

# --- loads and stores ------------------------------------------------------
test("lhzu", [D(41, 3, 4, 2)], {"r4": 0x1000, "mem": {0x1002: b"\xBE\xEF"}}, {"r3": 0xBEEF, "r4": 0x1002})
test("lhaux", [X(375, 3, 4, 5)], {"r4": 0x1000, "r5": 4, "mem": {0x1004: b"\x80\x01"}}, {"r3": 0xFFFFFFFFFFFF8001, "r4": 0x1004})
test("lhbrx", [X(790, 3, 0, 5)], {"r5": 0x1000, "mem": {0x1000: b"\x12\x34"}}, {"r3": 0x3412})
test("lwzux", [X(55, 3, 4, 5)], {"r4": 0x1000, "r5": 8, "mem": {0x1008: b"\xDE\xAD\xBE\xEF"}}, {"r3": 0xDEADBEEF, "r4": 0x1008})
test("stmw_lmw", [D(47, 29, 4, 0), D(46, 5, 4, 4)], {"r4": 0x1000, "r29": 0x11, "r30": 0x22, "r31": 0x33},
     {"mem": {0x1000: struct.pack(">III", 0x11, 0x22, 0x33)}, "r5": 0x22})
test("sthu", [D(45, 3, 4, -2)], {"r3": 0xABCD, "r4": 0x1002}, {"mem": {0x1000: b"\xAB\xCD"}, "r4": 0x1000})
test("stfsu", [D(53, 1, 4, 4)], {"f1": f64bits(1.5), "r4": 0x1000}, {"mem": {0x1004: struct.pack(">f", 1.5)}, "r4": 0x1004})
test("lfdu", [D(51, 1, 4, 8)], {"r4": 0x1000, "mem": {0x1008: struct.pack(">d", -2.25)}}, {"f1": f64bits(-2.25), "r4": 0x1008})
test("stvebx", [X(135, 2, 0, 5)], {"r5": 0x1003, "v2": bytes(range(16)), "mem": {0x1000: b"\0\0\0\0"}}, {"mem": {0x1000: b"\0\0\0\x03"}})

# --- floating point --------------------------------------------------------
test("fctiw", [X(14, 1, 0, 2, op=63)], {"f2": f64bits(2.5)}, {"f1low": 2})
test("fctiw_neg", [X(14, 1, 0, 2, op=63)], {"f2": f64bits(-3.7)}, {"f1low": 0xFFFFFFFC})
test("fctiw_big", [X(14, 1, 0, 2, op=63)], {"f2": f64bits(1e12)}, {"f1low": 0x7FFFFFFF})
test("fnmadd", [(63 << 26) | (1 << 21) | (2 << 16) | (3 << 11) | (4 << 6) | (31 << 1)], {"f2": f64bits(2.0), "f3": f64bits(4.0), "f4": f64bits(3.0)},
     {"f1": f64bits(-(2.0 * 3.0 + 4.0))})
test("fcmpo", [X(32, 1 << 2, 1, 2, op=63)], {"f1": f64bits(1.0), "f2": f64bits(2.0)}, {"cr1": "lt"})

# --- vectors ---------------------------------------------------------------
va = vhalves(1, 0x1FF, 0xFFFF, 0x80, 2, 3, 4, 5)
vb = vhalves(6, 7, 8, 9, 0x100, 0xFF, 10, 11)
test("vpkuhum", [VX(14, 1, 2, 3)], {"v2": va, "v3": vb}, {"v1": vbytes(1, 0xFF, 0xFF, 0x80, 2, 3, 4, 5, 6, 7, 8, 9, 0, 0xFF, 10, 11)})
test("vpkuhus", [VX(142, 1, 2, 3)], {"v2": va, "v3": vb}, {"v1": vbytes(1, 0xFF, 0xFF, 0x80, 2, 3, 4, 5, 6, 7, 8, 9, 0xFF, 0xFF, 10, 11)})
test("vpkswss", [VX(462, 1, 2, 3)], {"v2": vwords(1, 0x10000, -5, -100000), "v3": vwords(7, 8, 9, 10)},
     {"v1": vhalves(1, 0x7FFF, -5, -32768, 7, 8, 9, 10)})
test("vpkswss128", [VX128(5, 640, 70, 2, 99)], {"v2": vwords(1, 0x10000, -5, -100000), "v99": vwords(7, 8, 9, 10)},
     {"v70": vhalves(1, 0x7FFF, -5, -32768, 7, 8, 9, 10)})
test("vpkuwus", [VX(206, 1, 2, 3)], {"v2": vwords(1, 0x10000, 5, 0xFFFFFFFF), "v3": vwords(7, 8, 9, 10)},
     {"v1": vhalves(1, 0xFFFF, 5, 0xFFFF, 7, 8, 9, 10)})
test("vmuleub", [VX(520, 1, 2, 3)], {"v2": vbytes(*range(1, 17)), "v3": vbytes(*([2] * 16))},
     {"v1": vhalves(2, 6, 10, 14, 18, 22, 26, 30)})
test("vmulosh", [VX(328, 1, 2, 3)], {"v2": vhalves(0, -3, 0, 4, 0, 5, 0, 6), "v3": vhalves(0, 1000, 0, -2, 0, 7, 0, 8)},
     {"v1": vwords(-3000, -8, 35, 48)})
test("vsl", [VX(452, 1, 2, 3)], {"v2": vwords(0x80000001, 0, 0, 0x80000000), "v3": vbytes(*([3] * 16))},
     {"v1": vwords(0x00000008, 0, 4, 0)})
test("vslo", [VX(1036, 1, 2, 3)], {"v2": bytes(range(16)), "v3": vbytes(*([0] * 15 + [2 << 3]))},
     {"v1": bytes(list(range(2, 16)) + [0, 0])})
test("vsro", [VX(1100, 1, 2, 3)], {"v2": bytes(range(16)), "v3": vbytes(*([0] * 15 + [3 << 3]))},
     {"v1": bytes([0, 0, 0] + list(range(13)))})
test("vrlh", [VX(68, 1, 2, 3)], {"v2": vhalves(0x8001, 0x1234, 0, 0, 0, 0, 0, 0xF000), "v3": vhalves(1, 4, 0, 0, 0, 0, 0, 20)},
     {"v1": vhalves(0x0003, 0x2341, 0, 0, 0, 0, 0, 0x000F)})
test("vsrah", [VX(836, 1, 2, 3)], {"v2": vhalves(-16, 16, 0, 0, 0, 0, 0, 0), "v3": vhalves(2, 2, 0, 0, 0, 0, 0, 0)},
     {"v1": vhalves(-4, 4, 0, 0, 0, 0, 0, 0)})
test("vctuxs", [VX(906, 1, 0, 2) | (1 << 16)], {"v2": vfloats(1.75, -1.0, 3e9, float("nan"))},
     {"v1": vwords(3, 0, 0xFFFFFFFF, 0)})
test("vsum4ubs", [VX(1544, 1, 2, 3)], {"v2": vbytes(*([200] * 16)), "v3": vwords(1, 2, 3, 0xFFFFFFFF)},
     {"v1": vwords(801, 802, 803, 0xFFFFFFFF)})
test("vsumsws", [VX(1928, 1, 2, 3)], {"v2": vwords(1, 2, 3, 4), "v3": vwords(100, 200, 300, 400)},
     {"v1": vwords(0, 0, 0, 410)})
test("vsum2sws", [VX(1672, 1, 2, 3)], {"v2": vwords(1, 2, 3, 4), "v3": vwords(100, 200, 300, 400)},
     {"v1": vwords(0, 203, 0, 407)})
test("vavgsw", [VX(1410, 1, 2, 3)], {"v2": vwords(1, -1, 0x7FFFFFFF, -4), "v3": vwords(2, -2, 0x7FFFFFFF, 1)},
     {"v1": vwords(2, -1, 0x7FFFFFFF, -1)})
test("vcmpgtuw_rc", [VC(646, 1, 2, 3, rc=1)], {"v2": vwords(5, 0xFFFFFFFF, 1, 9), "v3": vwords(4, 1, 1, 8), "cr6": ""},
     {"v1": vwords(0xFFFFFFFF, 0xFFFFFFFF, 0, 0xFFFFFFFF), "cr6": ""})
test("vcmpgtsh_all", [VC(838, 1, 2, 3, rc=1)], {"v2": vhalves(*([5] * 8)), "v3": vhalves(*([-5] * 8)), "cr6": ""},
     {"v1": vhalves(*([0xFFFF] * 8)), "cr6": "lt"})
test("vnor", [VX(1284, 1, 2, 3)], {"v2": vwords(0xF0F0F0F0, 0, 0, 0), "v3": vwords(0x0F0F0F00, 0, 0, 0)},
     {"v1": vwords(0x0000000F, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF)})
test("vsel128", [VX128(5, 848, 1, 2, 3)], {"v1": vwords(0xFFFF0000, 0, 0, 0), "v2": vwords(0x11111111, 1, 2, 3), "v3": vwords(0x22222222, 4, 5, 6)},
     {"v1": vwords(0x22221111, 1, 2, 3)})
test("vsubuws", [VX(1664, 1, 2, 3)], {"v2": vwords(5, 1, 0, 9), "v3": vwords(3, 2, 0, 9)}, {"v1": vwords(2, 0, 0, 0)})
test("vpkpx", [VX(782, 1, 2, 3)], {"v2": vwords(0x01F80800, 0, 0, 0), "v3": vwords(0, 0, 0, 0xFFFFFFFF)},
     {"v1": vhalves((1 << 15) | (0x1F << 10) | (1 << 5) | 0, 0, 0, 0, 0, 0, 0, 0xFFFF)})
test("vupkhpx", [VX(846, 1, 0, 2)], {"v2": vhalves(0x8421, 0x7FFF, 0, 1, 0, 0, 0, 0)},
     {"v1": vwords(0xFF010101, 0x001F1F1F, 0, 0x00000001)})
test("vspltish", [VX(844, 1, 0x1E, 0)], {}, {"v1": vhalves(*([-2] * 8))})
test("vmhraddshs", [VA(33, 1, 2, 3, 4)], {"v2": vhalves(*([0x4000] * 8)), "v3": vhalves(*([0x4000] * 8)), "v4": vhalves(*([1] * 8))},
     {"v1": vhalves(*([0x2001] * 8))})

# ---------------------------------------------------------------------------
# Driver
# ---------------------------------------------------------------------------

CR_FIELDS = ("lt", "gt", "eq", "so")


def cpp_bytes(data):
    return "{" + ", ".join(f"0x{b:02X}" for b in data) + "}"


def write_driver(path):
    lines = [
        '#include "insn_test_config.h"',
        "#include <ppc_context.h>",
        "#include <cstdio>",
        "#include <cstdlib>",
        "#include <vector>",
        "",
        "static int g_calls;",
        "static std::vector<uint32_t> g_indirect;",
        "static int g_failures;",
        "PPC_FUNC(test_callee) { g_calls++; }",
        "void TestIndirectCall(uint32_t target) { g_indirect.push_back(target); }",
        "",
        "static void SetVector(PPCVRegister& v, const uint8_t (&guest)[16]) { for (int i = 0; i < 16; i++) v.u8[i] = guest[15 - i]; }",
        "static bool SameVector(const PPCVRegister& v, const uint8_t (&guest)[16]) { for (int i = 0; i < 16; i++) if (v.u8[i] != guest[15 - i]) return false; return true; }",
        "static void Fail(const char* test, const char* what) { printf(\"FAIL %s: %s\\n\", test, what); g_failures++; }",
        "",
    ]
    for name, _, _, _ in TESTS:
        lines.append(f"PPC_EXTERN_FUNC(test_{name});")
    lines += ["", "int main()", "{",
              "    uint8_t* mem = (uint8_t*)aligned_alloc(0x10000, 0x10000);"]
    for index, (name, words, start, expect) in enumerate(TESTS):
        base = 0x82000000 + index * 0x1000  # where insn_harness places it
        lines.append("    {")
        lines.append("        memset(mem, 0, 0x10000);")
        lines.append("        alignas(0x40) static PPCContext ctx;")
        lines.append("        ctx = PPCContext{};")
        lines.append("        g_calls = 0; g_indirect.clear();")
        for key, value in start.items():
            if key == "mem":
                for address, data in value.items():
                    lines.append(f"        {{ static const uint8_t d[] = {cpp_bytes(data)}; memcpy(mem + 0x{address:X}, d, sizeof(d)); }}")
            elif key.startswith("cr"):
                for field in CR_FIELDS:
                    lines.append(f"        ctx.{key}.{field} = {int(field in value.split())};")
            elif key == "ca":
                lines.append(f"        ctx.xer.ca = {value};")
            elif key == "ctr":
                lines.append(f"        ctx.ctr.u64 = 0x{value:X};")
            elif key == "lr":
                lines.append(f"        ctx.lr = 0x{value:X};")
            elif key[0] == "v":
                lines.append(f"        {{ static const uint8_t g[16] = {cpp_bytes(value)}; SetVector(ctx.{key}, g); }}")
            else:
                lines.append(f"        ctx.{key}.u64 = 0x{value & 0xFFFFFFFFFFFFFFFF:X}ull;")
        lines.append(f"        test_{name}(ctx, mem);")
        for key, value in expect.items():
            if key == "mem":
                for address, data in value.items():
                    lines.append(f"        {{ static const uint8_t d[] = {cpp_bytes(data)}; if (memcmp(mem + 0x{address:X}, d, sizeof(d))) Fail(\"{name}\", \"memory 0x{address:X}\"); }}")
            elif key.startswith("cr"):
                cond = " || ".join(f"ctx.{key}.{f} != {int(f in value.split())}" for f in CR_FIELDS)
                lines.append(f"        if ({cond}) {{ printf(\"  {key} = %d%d%d%d\\n\", ctx.{key}.lt, ctx.{key}.gt, ctx.{key}.eq, ctx.{key}.so); Fail(\"{name}\", \"{key}\"); }}")
            elif key == "ca":
                lines.append(f"        if (ctx.xer.ca != {value}) Fail(\"{name}\", \"ca\");")
            elif key == "ctr":
                lines.append(f"        if (ctx.ctr.u32 != 0x{value:X}) Fail(\"{name}\", \"ctr\");")
            elif key == "lr":
                expected = base + 4 if value == "next" else value
                lines.append(f"        if (ctx.lr != 0x{expected:X}) Fail(\"{name}\", \"lr\");")
            elif key == "calls":
                lines.append(f"        if (g_calls != {value}) Fail(\"{name}\", \"calls\");")
            elif key == "indirect":
                targets = ", ".join(f"0x{t:X}u" for t in value)
                lines.append(f"        if (g_indirect != std::vector<uint32_t>{{{targets}}}) Fail(\"{name}\", \"indirect calls\");")
            elif key == "f1low":
                lines.append(f"        if (ctx.f1.u32 != 0x{value:X}) {{ printf(\"  f1 = %08X\\n\", ctx.f1.u32); Fail(\"{name}\", \"f1\"); }}")
            elif key[0] == "v":
                lines.append(f"        {{ static const uint8_t g[16] = {cpp_bytes(value)}; if (!SameVector(ctx.{key}, g)) {{ printf(\"  {key} =\"); for (int i = 15; i >= 0; i--) printf(\" %02X\", ctx.{key}.u8[i]); printf(\"\\n\"); Fail(\"{name}\", \"{key}\"); }} }}")
            else:
                lines.append(f"        if (ctx.{key}.u64 != 0x{value & 0xFFFFFFFFFFFFFFFF:X}ull) {{ printf(\"  {key} = %016llX\\n\", (unsigned long long)ctx.{key}.u64); Fail(\"{name}\", \"{key}\"); }}")
        lines.append("    }")
    lines += [f'    printf("%d of {len(TESTS)} tests failed\\n", g_failures);',
              "    return g_failures ? 1 : 0;", "}", ""]
    with open(path, "w") as out:
        out.write("\n".join(lines))


CONFIG_H = """#pragma once
// Configuration for the instruction tests (stands in for a generated
// ppc_config.h).
#define PPC_CONFIG_H_INCLUDED
#define PPC_IMAGE_BASE 0x82000000ull
#define PPC_IMAGE_SIZE 0x100000ull
#define PPC_CODE_BASE 0x82000000ull
#define PPC_CODE_SIZE 0x100000ull
#include <cstdint>
void TestIndirectCall(uint32_t target);
#define PPC_CALL_INDIRECT_FUNC(x) TestIndirectCall(uint32_t(x))
#define PPC_SWITCH_UNREACHABLE(address, value) abort()
"""


def main():
    build = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, "build", "release")
    harness = os.path.join(build, "tools", "insn_tests", "insn_harness")
    with tempfile.TemporaryDirectory() as work:
        tests_txt = os.path.join(work, "tests.txt")
        with open(tests_txt, "w") as out:
            for name, words, _, _ in TESTS:
                out.write(name + " " + " ".join(f"{w:08X}" for w in words) + "\n")
        with open(os.path.join(work, "insn_test_config.h"), "w") as out:
            out.write(CONFIG_H)
        generated = os.path.join(work, "generated.cpp")
        result = subprocess.run([harness, tests_txt, generated, "--disasm"], capture_output=True, text=True)
        if os.environ.get("INSN_TESTS_DISASM"):
            print(result.stdout)
        if result.returncode != 0:
            print(result.stdout, result.stderr)
            return 1
        unhandled = [line for line in result.stdout.splitlines() if " ? " in line]
        if unhandled:
            print("Words that don't decode:", *unhandled, sep="\n  ")
            return 1
        driver = os.path.join(work, "driver.cpp")
        write_driver(driver)
        exe = os.path.join(work, "insn_tests")
        compile_cmd = [os.environ.get("CXX", "clang++"), "-std=c++20", "-O1", "-w", "-ffp-contract=off",
                       "-I", work, "-I", os.path.join(XENON, "XenonUtils"), "-I", os.path.join(XENON, "thirdparty", "simde"),
                       generated, driver, "-o", exe]
        result = subprocess.run(compile_cmd, capture_output=True, text=True)
        if result.returncode != 0:
            print(result.stderr[:6000])
            return 1
        return subprocess.run([exe]).returncode


if __name__ == "__main__":
    sys.exit(main())
