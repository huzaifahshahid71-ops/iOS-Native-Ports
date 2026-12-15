#!/usr/bin/env python3
"""Synthetic stand-ins for mods made for Dolphin, for the disc-file mod rows (tests/port/testpass/mods_disctree_*.json,
their "user_gen"): made at test time in DEST, nothing committed. Every file is a line of made-up text: no game data.

  DEST/DiscTreeDrop/      GC Rebuilder's layout: root/ (with &&SystemData/, left out) and a readme beside it
  DEST/RiivoPick/         a Riivolution pack: riivolution/riivopick.xml and files/
  DEST/disctree_zip.zip   Dolphin's Extract Entire Disc layout in one wrapper folder: Wrapper/DATA/files/ and
                          Wrapper/DATA/sys/ (left out), a readme beside it
  DEST/opts.zip    a main tree and an option beside it (Pack/Main/, Pack/Mario Fix/)
  DEST/aaa_00.txt         one loose file the US disc has by that name (in msg/US)

  make_disctree_mods.py DEST"""
import os
import sys
import zipfile

TREE = {
    "DiscTreeDrop/readme.txt": "Synthetic test tree for Paper Cut (no game data).\n",
    "DiscTreeDrop/root/msg/US/zz_disctree.txt": "synthetic msg/US file from a dropped disc tree\n",
    "DiscTreeDrop/root/a/zz_disctree_a.bin": "synthetic a/ file from a dropped disc tree\n",
    "DiscTreeDrop/root/&&SystemData/ISO.hdr": "synthetic stand-in for a system file\n",
    # (the pack's own folder dropped: its XML's paths start at the SD card's root, /RiivoPick/...; an option's
    # choice turns on a second patch, a file put by name where the disc has it)
    "RiivoPick/riivolution/riivopick.xml": (
        '<wiidisc version="1" root="/RiivoPick">\n  <id game="G8M"/>\n  <options>\n'
        '    <section name="RiivoPick">\n      <option name="Extra">\n'
        '        <choice name="On"><patch id="extra"/></choice>\n      </option>\n    </section>\n  </options>\n'
        '  <patch id="riivopick">\n    <folder external="/RiivoPick/files" disc="/"/>\n'
        '    <memory offset="0x80001800" value="60000000"/>\n  </patch>\n'
        '  <patch id="extra">\n    <file external="extra/aaa_00.txt" disc="aaa_00.txt"/>\n'
        '    <memory offset="0x80001804" value="60000000"/>\n  </patch>\n</wiidisc>\n'),
    "RiivoPick/files/msg/US/zz_riivo.txt": "synthetic msg/US file from a picked Riivolution pack\n",
    "RiivoPick/extra/aaa_00.txt": "synthetic Riivolution option file over msg/US/aaa_00.txt\n",
}
# a mod with an option beside its main tree, a few folders deep, a readme around (GameBanana's partner mods: "Mario
# Fix" folders); and one loose file the US disc has by name (aaa_00.txt: msg/US's text of a test room no one visits)
OPTIONS = {
    "Pack/readme.txt": "Synthetic test zip for Paper Cut (no game data).\n",
    "Pack/Main/a/zz_main.bin": "synthetic a/ file of the main tree\n",
    "Pack/Main/msg/US/zz_main.txt": "synthetic msg/US file of the main tree\n",
    # (a tree found by the disc's folders must replace one of the disc's files: a room's text the row never visits)
    "Pack/Main/msg/US/aji_00.txt": "synthetic text over msg/US/aji_00.txt\n",
    "Pack/Mario Fix/a/zz_main.bin": "synthetic a/ file of the option, over the main tree's\n",
}
LOOSE = {"aaa_00.txt": "synthetic loose file over msg/US/aaa_00.txt\n"}
ZIP = {
    "Wrapper/readme.txt": "Synthetic test zip for Paper Cut (no game data).\n",
    "Wrapper/DATA/files/msg/US/zz_zip.txt": "synthetic msg/US file from a dropped disc-tree zip\n",
    "Wrapper/DATA/sys/boot.bin": "synthetic stand-in for a system file\n",
}


def main():
    dest = sys.argv[1]
    for rel, text in TREE.items():
        path = os.path.join(dest, *rel.split("/"))
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, "w", encoding="utf-8", newline="\n") as f:
            f.write(text)
    for rel, text in LOOSE.items():
        with open(os.path.join(dest, rel), "w", encoding="utf-8", newline="\n") as f:
            f.write(text)
    for zname, members in (("disctree_zip.zip", ZIP), ("opts.zip", OPTIONS)):
        with zipfile.ZipFile(os.path.join(dest, zname), "w", zipfile.ZIP_DEFLATED) as z:
            for name, text in members.items():
                info = zipfile.ZipInfo(name, date_time=(2026, 11, 17, 0, 0, 0))
                info.compress_type = zipfile.ZIP_DEFLATED
                z.writestr(info, text)


if __name__ == "__main__":
    main()
