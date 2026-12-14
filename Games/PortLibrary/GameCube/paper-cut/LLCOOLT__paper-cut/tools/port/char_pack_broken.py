#!/usr/bin/env python3
"""A broken character pack for the tests (tests/port/testpass/charpack_broken.json): the template
(examples/character_packs/cutout) copied to DEST with one thing wrong, which the game must refuse with a plain
message and never crash on (docs/CHARACTER_PACKS.md, Safety). Made at test time; nothing committed.

  char_pack_broken.py DEST KIND
      KIND: model_table (a table past the file's end), anim_index (an animation's change past the model's
      parts), tree_loop (a part its own brother), tpl_size (the texture file cut short), manifest_format
      (format=2), manifest_nobase (no base line), texture_missing (no texture file); from the partner's
      template (examples/character_packs/cutout_goombella): partner_mario_key (a Play as pack's key, pronouns=),
      partner_standin (a stand-in for an animation Goombella hasn't)
"""
import os
import shutil
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
TEMPLATE = os.path.join(os.path.dirname(os.path.dirname(HERE)), "examples", "character_packs", "cutout")


def be32(d, o):
    return struct.unpack_from(">I", d, o)[0]


def main(argv):
    dest, kind = argv[0], argv[1]
    if os.path.exists(dest):
        shutil.rmtree(dest)
    shutil.copytree(TEMPLATE + ("_goombella" if kind.startswith("partner_") else ""), dest)
    model = os.path.join(dest, "a", "cutout")
    tex = model + "-"
    man = os.path.join(dest, "character.txt")
    d = bytearray(open(model, "rb").read())
    text = open(man, encoding="utf-8").read()
    if kind == "model_table":
        struct.pack_into(">I", d, 0x14C + 4 * 2, 0x7FFFFFF0)  # (the points' table)
    elif kind == "anim_index":
        at, n = be32(d, 0x14C + 4 * 24), be32(d, 0xE8 + 4 * 24)
        for i in range(n):
            off = be32(d, at + 0x40 * i + 0x3C)
            if be32(d, off + 4 + 4 * 6) > 0:  # (an animation with part changes)
                struct.pack_into(">B", d, off + be32(d, off + 0x24 + 4 * 6), 0xFF)
                break
    elif kind == "tree_loop":
        struct.pack_into(">i", d, be32(d, 0x14C + 4 * 23) + 0x40, 0)
    elif kind == "tpl_size":
        open(tex, "r+b").truncate(200)
    elif kind == "manifest_format":
        text = text.replace("format=1", "format=2")
    elif kind == "manifest_nobase":
        text = "\n".join(l for l in text.splitlines() if not l.startswith("base=")) + "\n"
    elif kind == "texture_missing":
        os.remove(tex)
    elif kind == "partner_mario_key":
        text += "pronouns=she\n"
    elif kind == "partner_standin":
        text += "standin.PKR_NOPE_1=S_1\n"
    else:
        sys.exit("char_pack_broken: no kind %s" % kind)
    open(model, "wb").write(d)
    # (each its own id, so they don't refuse each other for that)
    text = text.replace("id=example.cutout", "id=example.broken." + kind.replace("_", "-"))
    with open(man, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
