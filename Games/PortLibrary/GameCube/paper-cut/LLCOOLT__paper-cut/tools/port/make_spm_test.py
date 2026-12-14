#!/usr/bin/env python3
"""A synthetic stand-in for a player's linked Super Paper Mario (port/include/port/spm.h), made from nothing:
no game data, no keys. Its music is a made-up tune (a few sine tones) encoded here as DSP-ADPCM in a BRSTM;
its other files are bytes of no meaning under the names the link looks for.

    make_spm_test.py DEST [--rvz | --iso] [--id R8PE01] [--seconds S] [--name bgm_test_field]

Default: DEST is a folder laid out as Dolphin's "Extract Entire Disc" makes one (DATA/sys/boot.bin,
DATA/files/...). --rvz: DEST is an RVZ file (compression none, 64 KiB chunks) holding the same files.
--iso: DEST is a plain-image look-alike (a Wii disc header only, nothing else), which the link must refuse.
--id: another game's ID for the "isn't Super Paper Mario" refusal."""
import argparse
import math
import os
import struct

SECTOR_DATA = 0x7C00


def adpcm_brstm(seconds, rate=32000):
    """A two-channel BRSTM of DSP-ADPCM: coefficient pair 1 is (2048, 0), so each sample is the last plus its
    nibble times the frame's scale; the encoder picks the smallest scale that follows the tune."""
    total = int(seconds * rate) // 14 * 14
    block_samples = 14 * 0x2000 // 8 // 4 * 4  # a block of 0x2000 bytes per channel
    block_bytes = block_samples // 14 * 8
    chans = []
    for ch in range(2):
        target = [int(6000 * math.sin(2 * math.pi * (330 if ch == 0 else 440) * i / rate) *
                      (0.6 + 0.4 * math.sin(2 * math.pi * 0.5 * i / rate))) for i in range(total)]
        out = bytearray()
        hist = 0
        for f in range(total // 14):
            seg = target[f * 14:(f + 1) * 14]
            for scale in range(12):
                h = hist
                nibs = []
                ok = True
                for t in seg:
                    n = round((t - h) / (1 << scale))
                    if n < -8 or n > 7:
                        ok = False
                        break
                    nibs.append(n & 0xF)
                    h = max(-32768, min(32767, h + (((n << scale) << 11) + 1024 >> 11)))
                if ok:
                    break
            hist = h
            frame = bytearray([0x10 | scale]) + bytes((nibs[i * 2] << 4) | nibs[i * 2 + 1] for i in range(7))
            out += frame
        chans.append(out)
    blocks = (total + block_samples - 1) // block_samples
    last_samples = total - (blocks - 1) * block_samples
    last_size = (last_samples + 13) // 14 * 8
    last_padded = (last_size + 0x1F) & ~0x1F
    head_at, head_size = 0x40, 0x200
    adpc_at = head_at + head_size
    adpc_size = (8 + blocks * 2 * 4 + 0x1F) & ~0x1F
    data_at = adpc_at + adpc_size
    audio_at = data_at + 0x20
    body = bytearray()
    for b in range(blocks):
        last = b == blocks - 1
        size = last_padded if last else block_bytes
        for ch in range(2):
            piece = chans[ch][b * block_bytes:b * block_bytes + (last_size if last else block_bytes)]
            body += piece + bytes(size - len(piece))
    head = bytearray(head_size)
    head[0:4] = b"HEAD"
    struct.pack_into(">I", head, 4, head_size)
    s1, s2, s3 = 0x20, 0x60, 0x80
    struct.pack_into(">IIIIII", head, 8, 0x01000000, s1 - 8, 0x01000000, s2 - 8, 0x01000000, s3 - 8)
    struct.pack_into(">BBBBHHIIIIIIIIIII", head, s1, 2, 1, 2, 0, rate, 0, 0, total, audio_at, blocks, block_bytes,
                     block_samples, last_size, last_samples, last_padded, block_samples, 4)
    head[s3] = 2
    for ch in range(2):
        ref = 0xA0 + ch * 0x40
        struct.pack_into(">II", head, s3 + 4 + ch * 8, 0x01000000, ref - 8)
        struct.pack_into(">II", head, ref, 0x01000000, ref)
        struct.pack_into(">h", head, ref + 8 + 4, 2048)
    adpc = bytearray(adpc_size)
    adpc[0:4] = b"ADPC"
    struct.pack_into(">I", adpc, 4, adpc_size)
    data = bytearray(0x20)
    data[0:4] = b"DATA"
    struct.pack_into(">I", data, 4, 0x20 + len(body))
    hdr = bytearray(0x40)
    hdr[0:4] = b"RSTM"
    struct.pack_into(">HHIHHIIIIII", hdr, 4, 0xFEFF, 0x0100, audio_at + len(body), 0x40, 2, head_at, head_size,
                     adpc_at, adpc_size, data_at, 0x20 + len(body))
    return bytes(hdr + head + adpc + data + body)


def files(seconds, name):
    return {
        "rel/relF.bin": bytes((i * 7) & 0xFF for i in range(256)),
        "a/test_model": bytes((i * 13 + 1) & 0xFF for i in range(512)),
        "sound/" + name + ".brstm": adpcm_brstm(seconds),
    }


def boot(game_id):
    b = bytearray(0x440)
    b[0:6] = game_id.encode("ascii")
    struct.pack_into(">I", b, 0x18, 0x5D1C9EA3)
    return b


def write_folder(dest, game_id, fs):
    sys_dir = os.path.join(dest, "DATA", "sys")
    os.makedirs(sys_dir, exist_ok=True)
    with open(os.path.join(sys_dir, "boot.bin"), "wb") as f:
        f.write(boot(game_id))
    for path, data in fs.items():
        full = os.path.join(dest, "DATA", "files", *path.split("/"))
        os.makedirs(os.path.dirname(full), exist_ok=True)
        with open(full, "wb") as f:
            f.write(data)


def partition(game_id, fs):
    """the partition's decrypted data: boot block, a file system table, the files"""
    tree = {}
    for path in sorted(fs):
        node = tree
        parts = path.split("/")
        for p in parts[:-1]:
            node = node.setdefault(p, {})
        node[parts[-1]] = fs[path]
    entries, names = [], bytearray()
    placed = []

    def add(name, node, parent):
        at = len(names)
        names.extend(name.encode("ascii") + b"\0")
        if isinstance(node, dict):
            i = len(entries)
            entries.append([1, at, parent, 0])
            for k in sorted(node):
                add(k, node[k], i)
            entries[i][3] = len(entries)
        else:
            entries.append([0, at, 0, len(node)])
            placed.append((len(entries) - 1, node))

    entries.append([1, 0, 0, 0])
    names.extend(b"\0")
    for k in sorted(tree):
        add(k, tree[k], 0)
    entries[0][3] = len(entries)
    fst_at = 0x2000
    offset = (fst_at + len(entries) * 12 + len(names) + 0x7FFF) & ~0x7FFF
    data = bytearray(offset)
    for index, blob in placed:
        entries[index][2] = offset >> 2
        data += blob + bytes(((len(blob) + 0x7FFF) & ~0x7FFF) - len(blob))
        offset += (len(blob) + 0x7FFF) & ~0x7FFF
    fst = bytearray()
    for flag, at, a, b in entries:
        fst += struct.pack(">III", (flag << 24) | at, a, b)
    fst += names
    data[fst_at:fst_at + len(fst)] = fst
    data[0:0x440] = boot(game_id)
    struct.pack_into(">II", data, 0x424, fst_at >> 2, (len(fst) + 3) >> 2)
    sectors = (len(data) + SECTOR_DATA - 1) // SECTOR_DATA
    return bytes(data + bytes(sectors * SECTOR_DATA - len(data))), sectors


def write_rvz(dest, game_id, fs):
    part, sectors = partition(game_id, fs)
    chunk = 0x10000
    spc = chunk // 0x8000
    first = 0x0F820000 // 0x8000
    out = bytearray(0x48 + 0xDC)
    groups = []
    for g in range((sectors + spc - 1) // spc):
        piece = part[g * spc * SECTOR_DATA:min(sectors, (g + 1) * spc) * SECTOR_DATA]
        body = struct.pack(">H", 0) + b"\0\0" + piece  # one empty exception list, padded to 4
        while len(out) % 4:
            out.append(0)
        groups.append((len(out) >> 2, len(body)))
        out += body
    while len(out) % 4:
        out.append(0)
    table_at = len(out)
    for at4, size in groups:
        out += struct.pack(">III", at4, size, 0)
    part_at = len(out)
    out += bytes(16) + struct.pack(">IIII", first, sectors, 0, len(groups)) + bytes(16)
    out[0:4] = b"RVZ\x01"
    struct.pack_into(">III", out, 4, 0x01000000, 0x00030000, 0xDC)
    disc = 0x48
    struct.pack_into(">IIiI", out, disc, 2, 0, 0, chunk)
    out[disc + 0x10:disc + 0x16] = game_id.encode("ascii")
    struct.pack_into(">I", out, disc + 0x10 + 0x18, 0x5D1C9EA3)
    struct.pack_into(">IIQ", out, disc + 0x90, 1, 0x30, part_at)
    struct.pack_into(">IQI", out, disc + 0xC4, len(groups), table_at, len(groups) * 12)
    with open(dest, "wb") as f:
        f.write(out)


def gc_iso_file(iso, want):
    """a file of a GameCube disc image (unencrypted: the tester's own TTYD disc), by its path; None if absent"""
    with open(iso, "rb") as f:
        boot = f.read(0x440)
        fst_at, fst_size = struct.unpack_from(">II", boot, 0x424)
        f.seek(fst_at)
        fst = f.read(fst_size)
        count = struct.unpack_from(">I", fst, 8)[0]
        names = fst[count * 12:]
        ends, stack = [count], []
        for i in range(1, count):
            word, a, b = struct.unpack_from(">III", fst, i * 12)
            while len(ends) > 1 and i >= ends[-1]:
                ends.pop()
                stack.pop()
            name = names[word & 0xFFFFFF:names.index(b"\0", word & 0xFFFFFF)].decode("ascii", "replace")
            if word >> 24:
                stack.append(name)
                ends.append(b)
            elif "/".join(stack + [name]).lower() == want.lower():
                f.seek(a)
                return f.read(b)
    return None


def ttyd_model(orig, model):
    """--model-from: a model of the tester's own TTYD disc (orig/<ID>, its .iso), and its texture: SPM's model
    format is TTYD's, so a TTYD model stands in for an SPM one (made at test time, never committed)"""
    isos = [os.path.join(orig, n) for n in sorted(os.listdir(orig)) if n.lower().endswith(".iso")]
    if not isos:
        raise SystemExit("make_spm_test: no disc image in " + orig)
    m = gc_iso_file(isos[0], "a/" + model)
    if m is None:
        raise SystemExit("make_spm_test: no a/%s on %s" % (model, isos[0]))
    tex = m[0x44:0x84].split(b"\0")[0].decode("ascii")
    t = gc_iso_file(isos[0], "a/" + tex + "-")
    if t is None:
        raise SystemExit("make_spm_test: no texture a/%s- on %s" % (tex, isos[0]))
    return {"a/test_" + model: m, "a/" + tex + "-": t}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--model-from", default="", help="orig/<ID>: a TTYD model as the folder's test model")
    ap.add_argument("--model", default="c_kuribo")
    ap.add_argument("dest")
    ap.add_argument("--rvz", action="store_true")
    ap.add_argument("--iso", action="store_true")
    ap.add_argument("--id", default="R8PE01")
    ap.add_argument("--seconds", type=float, default=3.0)
    ap.add_argument("--name", default="bgm_test_field")
    a = ap.parse_args()
    if a.iso:
        with open(a.dest, "wb") as f:
            f.write(boot(a.id) + bytes(0x8000))
        return
    fs = files(a.seconds, a.name)
    if a.model_from:
        fs.update(ttyd_model(a.model_from, a.model))
    if a.rvz:
        write_rvz(a.dest, a.id, fs)
    else:
        write_folder(a.dest, a.id, fs)


if __name__ == "__main__":
    main()
