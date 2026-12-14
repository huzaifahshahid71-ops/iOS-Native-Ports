#!/usr/bin/env python3
"""Every VU microcode memory state the game can upload, from its executable alone.

Berserk stores its VU microcode inline in the boot executable, each piece as a VIF "NOP, MPG num addr" followed by the code (8-byte
aligned). Pieces that follow each other are one package: the VU0 package and the VU1 package. In the VU1 package some pieces have a
range of VU memory to themselves (the resident library) and others share a range ("slots": alternative renderers, one of which is
uploaded at a time). The memory images written here are the resident pieces plus one choice (or none) per slot, for every combination,
in the snapshot format recomp/vurecomp.cpp reads (--snapshots): vu<unit>_<hash>_<start>.bin, plus every piece's start in entries.txt.
vurecomp then compiles every program that can start in them, so the app needs no test run to have reached a stage's renderer.

usage: microcode.py <boot ELF> <snapshot dir>
"""
from __future__ import annotations

import itertools
import struct
import sys
from pathlib import Path

LOWER_NOP = 0x8000033C


def fnv64(data: bytes) -> int:
    h = 0xCBF29CE484222325
    for b in data:
        h = ((h ^ b) * 0x100000001B3) & 0xFFFFFFFFFFFFFFFF
    return h


def packets(elf: bytes) -> list[tuple[int, int, int, bytes]]:
    """(file position, instruction count, VU byte address, code) of every inline MPG piece that decodes as microcode."""
    phoff, = struct.unpack_from("<I", elf, 28)
    phentsize, phnum = struct.unpack_from("<HH", elf, 42)
    found = []
    for i in range(phnum):
        kind, off, vaddr, _, filesz, _ = struct.unpack_from("<6I", elf, phoff + i * phentsize)
        if kind != 1 or not filesz:
            continue
        img = elf[off:off + filesz]
        for at in range(8, len(img) - 8, 8):
            v, = struct.unpack_from("<I", img, at - 4)
            if (v >> 24) & 0x7F != 0x4A:
                continue
            num = ((v >> 16) & 0xFF) or 256
            addr = (v & 0xFFFF) * 8
            if addr + num * 8 > 0x4000 or at + num * 8 > len(img):
                continue
            code = img[at:at + num * 8]
            lo = [struct.unpack_from("<I", code, 8 * k)[0] for k in range(num)]
            hi = [struct.unpack_from("<I", code, 8 * k + 4)[0] for k in range(num)]
            # Upper words have the I/E/M/D/T bits mostly clear, and microcode has NOP lowers or program ends.
            if sum(1 for h in hi if (h >> 27) & 0x1B == 0) < num * 0.8:
                continue
            if not any(l == LOWER_NOP for l in lo) and not any(h & 0x40000000 for h in hi):
                continue
            found.append((vaddr + at, num, addr, code))
    return found


def packages(found):
    groups = []
    for p in found:
        if groups and p[0] - (groups[-1][-1][0] + groups[-1][-1][1] * 8) <= 48:
            groups[-1].append(p)
        else:
            groups.append([p])
    return groups


def overlaps(a, b) -> bool:
    return a[2] < b[2] + b[1] * 8 and b[2] < a[2] + a[1] * 8


def images(group, size: int):
    """Resident pieces plus every combination of one piece (or none) per slot."""
    resident = [p for p in group if not any(q is not p and overlaps(p, q) for q in group)]
    shared = [p for p in group if p not in resident]
    slots: list[list] = []
    for p in shared:
        for slot in slots:
            if any(overlaps(p, q) for q in slot):
                slot.append(p)
                break
        else:
            slots.append([p])
    base = bytearray(size)
    for p in resident:
        base[p[2]:p[2] + len(p[3])] = p[3]
    for choice in itertools.product(*[[None] + slot for slot in slots]):
        image = bytearray(base)
        for p in choice:
            if p:
                image[p[2]:p[2] + len(p[3])] = p[3]
        start = next((p[2] for p in choice if p), resident[0][2] if resident else 0)
        yield bytes(image), start


def code_starts(image: bytes) -> set[int]:
    """Where code can begin besides a piece's start: after a program end (E bit) or after an unconditional branch or jump (B, JR,
    JALR), each with its delay slot. The resident library's routines are reached by JR from data the game computes at run time; they
    begin at such places (every entry the desktop run saw does)."""
    starts = set()
    for pc in range(0, len(image) - 8, 8):
        lo, hi = struct.unpack_from("<II", image, pc)
        if hi & 0x80000000:
            continue
        if hi & 0x40000000 or (lo >> 25) in (0x20, 0x24, 0x25):
            if pc + 16 < len(image):
                starts.add(pc + 16)
    return starts


def write_snapshots(elf_path: Path, out: Path) -> tuple[int, int]:
    found = packets(elf_path.read_bytes())
    out.mkdir(parents=True, exist_ok=True)
    count = 0
    entries = set()
    for group in packages(found):
        # A package that needs more than VU0's 4 KiB is VU1's; a small one could be either, so it is given to both.
        span = max(p[2] + p[1] * 8 for p in group)
        for unit in ((1,) if span > 0x1000 else (0, 1)):
            size = 0x4000 if unit else 0x1000
            for image, start in images(group, size):
                (out / f"vu{unit}_{fnv64(image):016x}_{start:04x}.bin").write_bytes(image)
                entries.update((unit, a) for a in code_starts(image))
                count += 1
            entries.update((unit, p[2]) for p in group)
    listing = out / "entries.txt"
    old = listing.read_text().splitlines() if listing.is_file() else []
    listing.write_text("\n".join(sorted(set(old) | {f"{u} {a:04x}" for u, a in entries})) + "\n", encoding="ascii")
    return len(found), count


if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit(__doc__.strip().splitlines()[-1])
    pieces, written = write_snapshots(Path(sys.argv[1]), Path(sys.argv[2]))
    print(f"{pieces} microcode pieces, {written} memory images")
