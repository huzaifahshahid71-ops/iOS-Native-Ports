#!/usr/bin/env python3
"""Prepares the optional Berserk extras that the app carries (ports/berserk/port.py --mods <dir>).

  mods.py overlay --iso <original NTSC-J ISO> --patch <fan patch .xdelta> --out <name>.bkov [--force]
      A translation patch as a sector overlay: only the sectors the patch changes, read by the app over the player's own ISO
      (ios/overlay.hpp). The player's ISO is never modified and no second 4 GB image is needed.
  mods.py textures --pack <Berserk.rar or folder> --out <dir>/Textures [--max-scale 4]
      A PCSX2 texture replacement pack (DDS files named by PCSX2's texture hash) as one indexed file the GS reads.

Overlay format (little-endian): "BKOV", u32 version 1, char serial[16], u64 base size, u64 patched size, u32 check count,
u32 run count, then checks {u32 sector, u32 0, u64 FNV-1a of the original sector}, then runs {u32 first sector, u32 sector count,
u64 offset of their data in this file}, then the data.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import vcdiff  # noqa: E402

SECTOR = 2048


def fnv64(data: bytes) -> int:
    h = 0xCBF29CE484222325
    for b in data:
        h = ((h ^ b) * 0x100000001B3) & 0xFFFFFFFFFFFFFFFF
    return h


def iso_serial(iso: Path) -> str:
    with iso.open("rb") as f:
        f.seek(16 * SECTOR)
        pvd = f.read(SECTOR)
        root_lba, root_len = struct.unpack_from("<I", pvd, 158)[0], struct.unpack_from("<I", pvd, 166)[0]
        f.seek(root_lba * SECTOR)
        root = f.read(root_len)
    i = 0
    while i < len(root):
        n = root[i]
        if not n:
            i = (i // SECTOR + 1) * SECTOR
            continue
        name = root[i + 33:i + 33 + root[i + 32]].decode("ascii", "replace")
        if name.startswith("SYSTEM.CNF"):
            lba, size = struct.unpack_from("<I", root, i + 2)[0], struct.unpack_from("<I", root, i + 10)[0]
            with iso.open("rb") as f:
                f.seek(lba * SECTOR)
                cnf = f.read(size).decode("ascii", "replace")
            m = re.search(r"([A-Z]{4})_(\d{3})\.(\d{2})", cnf)
            if m:
                return f"{m[1]}-{m[2]}{m[3]}"
        i += n
    raise SystemExit(f"{iso}: no SYSTEM.CNF boot line")


def make_overlay(iso: Path, patch: Path, out: Path, force: bool) -> int:
    serial = iso_serial(iso)
    base_size = iso.stat().st_size
    sectors = {}  # sector -> bytes of the patched disc that differ from the original
    target_size = 0
    bad = []
    with patch.open("rb") as stream, iso.open("rb") as source:
        for w in vcdiff.windows(stream):
            target_size = w.target_offset + w.target_length
            if w.identity:
                continue
            if w.source_offset + w.source_length > base_size:
                raise SystemExit(f"window {w.index} reads past the end of {iso.name}: the ISO is incomplete "
                                 f"(it has {base_size} bytes; the patch reads up to {w.source_offset + w.source_length})")
            source.seek(w.source_offset)
            segment = source.read(w.source_length)
            target = vcdiff.decode(w, segment, verify=False)
            if w.checksum is not None and vcdiff.adler32(target) != w.checksum:
                bad.append(w.index)
            if w.target_offset % SECTOR:
                raise SystemExit("patch windows are not sector aligned")
            source.seek(w.target_offset)
            original = source.read(len(target))
            for k in range(0, len(target), SECTOR):
                new = target[k:k + SECTOR]
                if len(new) < SECTOR:
                    new = new + bytes(SECTOR - len(new))
                old = original[k:k + SECTOR]
                if new != old.ljust(SECTOR, b"\0"):
                    sectors[(w.target_offset + k) // SECTOR] = new
    if bad:
        message = (f"{len(bad)} patch windows do not match their checksums ({', '.join(map(str, bad[:10]))}): "
                   f"{iso.name} is not the disc the patch was made from (a different dump, or a damaged copy)")
        if not force:
            raise SystemExit(message + ". Use --force to make the overlay anyway (as DeltaPatcher without checksum validation).")
        print("WARNING: " + message, flush=True)
    runs = []
    for s in sorted(sectors):
        if runs and runs[-1][0] + runs[-1][1] == s:
            runs[-1][1] += 1
        else:
            runs.append([s, 1])
    with iso.open("rb") as f:
        checks = []
        # The disc's volume, SYSTEM.CNF and executable; then original sectors the patch replaces (up to 24, spread over the runs): an
        # ISO that is already a translated or otherwise modified copy differs there, and the app keeps it as it is instead of mixing.
        sample = [first for first, _ in runs][:: max(1, len(runs) // 24)][:24]
        for s in (16, 336, 337, *sample):
            f.seek(s * SECTOR)
            checks.append((s, fnv64(f.read(SECTOR).ljust(SECTOR, b"\0"))))
    header = b"BKOV" + struct.pack("<I", 1) + serial.encode().ljust(16, b"\0") + struct.pack("<QQII", base_size, target_size, len(checks), len(runs))
    table_size = len(checks) * 16 + len(runs) * 16
    offset = len(header) + table_size
    out.parent.mkdir(parents=True, exist_ok=True)
    with out.open("wb") as o:
        o.write(header)
        for s, h in checks:
            o.write(struct.pack("<IIQ", s, 0, h))
        at = offset
        for first, count in runs:
            o.write(struct.pack("<IIQ", first, count, at))
            at += count * SECTOR
        for first, count in runs:
            for s in range(first, first + count):
                o.write(sectors[s])
    print(f"{out.name}: {serial}, {len(sectors)} sectors in {len(runs)} runs ({len(sectors) * SECTOR / 1048576:.1f} MiB), "
          f"patched disc {target_size} bytes", flush=True)
    return 0


# ------------------------------------------------------------------------------------------------------------------ texture pack

NAME = re.compile(r"([0-9a-f]{1,16})-(?:([0-9a-f]{1,16})-)?([0-9a-f]{8})\.dds", re.I)


def dds_levels(data: bytes):
    if data[:4] != b"DDS " or len(data) < 128:
        raise ValueError("not a DDS file")
    height, width = struct.unpack_from("<II", data, 12)
    mips = max(1, struct.unpack_from("<I", data, 28)[0])
    fourcc = data[84:88]
    offset = 128
    if fourcc == b"DX10":
        dxgi = struct.unpack_from("<I", data, 128)[0]
        offset += 20
        fourcc = {71: b"DXT1", 74: b"DXT3", 77: b"DXT5", 98: b"BC7 "}.get(dxgi, b"????")
    block = {b"DXT1": 8, b"DXT3": 16, b"DXT5": 16, b"BC7 ": 16}.get(fourcc)
    if not block:
        raise ValueError(f"unsupported DDS format {fourcc!r}")
    levels = []
    w, h = width, height
    for _ in range(mips):
        size = max(1, (w + 3) // 4) * max(1, (h + 3) // 4) * block
        levels.append((w, h, data[offset:offset + size]))
        offset += size
        w, h = max(1, w // 2), max(1, h // 2)
    return fourcc.decode().strip(), levels


def pack_textures(pack: Path, out: Path, max_scale: int) -> int:
    temporary = None
    if pack.is_file():
        temporary = Path(tempfile.mkdtemp(prefix="berserk-textures-", dir=out.parent if out.parent.exists() else None))
        subprocess.run(["unar", "-q", "-f", "-o", str(temporary), str(pack)], check=True)
        folder = temporary
    else:
        folder = pack
    files = sorted(p for p in folder.rglob("*.dds") if p.is_file())
    out.mkdir(parents=True, exist_ok=True)
    index = []
    total = 0
    formats = {}
    with (out / "textures.pak").open("wb") as data:
        for path in files:
            m = NAME.fullmatch(path.name)
            if not m:
                continue
            bits = int(m[3], 16)
            tw, th = 1 << ((bits >> 6) & 15), 1 << ((bits >> 10) & 15)
            try:
                fmt, levels = dds_levels(path.read_bytes())
            except ValueError as error:
                print(f"skipped {path.name}: {error}")
                continue
            # The largest level at most max_scale times the PS2 texture (the pack's are often 8x: more than a phone shows).
            chosen = next((lv for lv in levels if lv[0] <= tw * max_scale and lv[1] <= th * max_scale), levels[-1])
            w, h, blob = chosen
            if w % 4 or h % 4:
                chosen = next((lv for lv in levels if lv[0] % 4 == 0 and lv[1] % 4 == 0), None)
                if not chosen:
                    continue
                w, h, blob = chosen
            offset = data.tell()
            data.write(blob)
            data.write(bytes(-len(blob) % 16))
            formats[fmt] = formats.get(fmt, 0) + 1
            index.append({"tex": m[1].lower(), "clut": (m[2] or "0").lower(), "bits": bits & ~(1 << 14),
                          "w": w, "h": h, "fmt": fmt, "at": offset, "size": len(blob)})
            total += len(blob)
    # A flat binary index for the device: 48-byte records sorted by (tex, clut, bits).
    index.sort(key=lambda e: (int(e["tex"], 16), int(e["clut"], 16), e["bits"]))
    fmt_codes = {"DXT1": 1, "DXT3": 2, "DXT5": 3, "BC7": 7}
    with (out / "textures.idx").open("wb") as f:
        f.write(b"BKTX" + struct.pack("<II", 1, len(index)))
        for e in index:
            f.write(struct.pack("<QQIHHIIQQ", int(e["tex"], 16), int(e["clut"], 16), e["bits"], e["w"], e["h"],
                                fmt_codes[e["fmt"]], 0, e["at"], e["size"]))
    (out / "index.json").write_text(json.dumps({"count": len(index), "bytes": total, "formats": formats,
                                                "max_scale": max_scale}, indent=1), encoding="utf-8")
    if temporary:
        shutil.rmtree(temporary)
    print(f"{len(index)} textures, {total / 1048576:.0f} MiB, formats {formats}", flush=True)
    return 0


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest="action", required=True)
    o = sub.add_parser("overlay")
    o.add_argument("--iso", type=Path, required=True)
    o.add_argument("--patch", type=Path, required=True)
    o.add_argument("--out", type=Path, required=True)
    o.add_argument("--force", action="store_true")
    t = sub.add_parser("textures")
    t.add_argument("--pack", type=Path, required=True)
    t.add_argument("--out", type=Path, required=True)
    t.add_argument("--max-scale", type=int, default=4)
    args = parser.parse_args()
    if args.action == "overlay":
        return make_overlay(args.iso, args.patch, args.out, args.force)
    return pack_textures(args.pack, args.out, args.max_scale)


if __name__ == "__main__":
    sys.exit(main())
