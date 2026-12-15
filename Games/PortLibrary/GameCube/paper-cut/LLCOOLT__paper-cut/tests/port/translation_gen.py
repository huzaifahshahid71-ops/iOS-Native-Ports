#!/usr/bin/env python3
"""A testpass user_gen script (tests/port/testpass/grad_translations*.json): a translation as Paper Cut keeps one once
added (port/include/port/translations.h: <user>/translations/<id>/translation.txt, files.txt and files/<disc path>),
made at test time from the tester's own US disc: the message file that holds the old Toad's line in Rogueport's plaza
(gor_01_019_08), its words in capitals (the "translation"), nothing else changed. Nothing from the disc is committed;
the patch reading and the launcher's adding are the launcher's (a person's check).

  translation_gen.py DEST TREE
      DEST   the translation's folder (translations/<id>)
      TREE   the checkout whose build runs ({tree}): its orig/G8ME01 disc image
"""
import glob
import os
import struct
import sys
import zlib

TAG = b"gor_01_019_08\0"
NAME = "Paper Cut test (capitals)"


def be32(b, o):
    return struct.unpack_from(">I", b, o)[0]


def files_of(f):
    """the disc's file system: {path: (offset, size)}"""
    f.seek(0x424)
    fst_off, fst_size = struct.unpack(">II", f.read(8))
    f.seek(fst_off)
    fst = f.read(fst_size)
    n = be32(fst, 8)
    names = fst[n * 12:]
    out = {}
    ends = [(n, "")]  # (the entry after a folder's last, its path)
    for i in range(1, n):
        while ends and i >= ends[-1][0]:
            ends.pop()
        word = be32(fst, i * 12)
        name_at = word & 0xFFFFFF
        name = names[name_at:names.index(b"\0", name_at)].decode("latin-1")
        parent = ends[-1][1] if ends else ""
        if word >> 24:
            ends.append((be32(fst, i * 12 + 8), parent + "/" + name))
        else:
            out[parent + "/" + name] = (be32(fst, i * 12 + 4), be32(fst, i * 12 + 8))
    return out


def capitals(text):
    """the message's letters in capitals, its <tags> left as they are"""
    out = bytearray()
    in_tag = False
    for c in text:
        if c == ord("<"):
            in_tag = True
        elif c == ord(">"):
            in_tag = False
        out.append(c - 32 if not in_tag and ord("a") <= c <= ord("z") else c)
    return bytes(out)


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    dest, tree = sys.argv[1:]
    isos = sorted(glob.glob(os.path.join(tree, "orig", "G8ME01", "*.iso")))
    if not isos:
        sys.exit("no US disc image in orig/G8ME01")
    with open(isos[0], "rb") as f:
        found = None
        for path, (off, size) in sorted(files_of(f).items()):
            if not path.lower().startswith("/msg/") or size > 4 << 20:
                continue
            f.seek(off)
            data = f.read(size)
            at = data.find(TAG)
            if at >= 0 and (at == 0 or data[at - 1] == 0):
                found = path, data, at + len(TAG)
                break
    if found is None:
        sys.exit(f"no message file on {isos[0]} has {TAG[:-1].decode()}")
    path, data, start = found
    end = data.index(b"\0", start)
    new = data[:start] + capitals(data[start:end]) + data[end:]
    if new == data:
        sys.exit("the line has no small letters to change")
    host = os.path.join(dest, "files", *path.strip("/").split("/"))
    os.makedirs(os.path.dirname(host), exist_ok=True)
    with open(host, "wb") as f:
        f.write(new)
    with open(os.path.join(dest, "files.txt"), "w", encoding="utf-8", newline="\n") as f:
        f.write(f"{len(new)}\t{path}\n")
    crc = zlib.crc32(new) & 0xFFFFFFFF
    with open(os.path.join(dest, "translation.txt"), "w", encoding="utf-8", newline="\n") as f:
        f.write(f"name={NAME}\nlang=\ngame=G8ME01\nslot=\nsource_crc=00000000\ntarget_crc={crc:08X}\ncredits=\n"
                f"known=\nfiles=1\nbytes={len(new)}\nsystem=0\nkind=cosmetic\nremoved=0\n")
    print(f"translation_gen: {path} ({len(new)} bytes) in {dest}")


if __name__ == "__main__":
    main()
