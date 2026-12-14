#!/usr/bin/env python3
"""Synthetic GameCube code mods for the code-mod import rows (tests/port/testpass/codemods_*.json, their "user_gen"):
the shapes disc mods come in (an extracted disc in GC Rebuilder's root/ layout, a Riivolution pack), made at test time
from the tester's own disc (ISO, read in place) with a few bytes changed, in DEST. Nothing is committed and nothing is
downloaded; the copies of the disc's code files live in the run's folder and go with it.

  DEST/GoombaHP/root/rel/hei.rel        Petal Meadows' Goomba (hei unit_kuriboo) at 7 max HP, not 2
  DEST/CheapShop/root/rel/gor.rel       Rogueport's item shop (gor_01 goods_list) selling its Mushroom for 1 coin
  DEST/ShopScript/root/rel/gor.rel      the shop's setup script (gor_01_shop_setup) testing the Contact Lens's flag
                                        against 1, not 0: its other branch (the Super Luigi books' shelves) runs
  DEST/RiivoMem/                        a Riivolution pack: one synthetic text file and a <memory> patch on main.dol's
                                        itemDataTable: the Mushroom heals 9 HP, not 5
  DEST/CodeTweak/root/&&SystemData/Start.dol   main.dol with HP Plus giving 10 max HP, not 5 (its addi's immediate
                                        in pouchReviseMarioParam: a known code tweak) and a nop in pouchAddCoin (code
                                        Paper Cut can't apply: listed), beside a synthetic text file

  make_codemod_fixtures.py DEST ISO [goomba|shop|evt|riivo|code ...]   (none named: all)
"""
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import codemod_lib as L  # noqa: E402
from gcdisc import Disc  # noqa: E402

VERSION = "G8ME01"
ITEM_MUSHROOM, ITEM_SIZE, HP_RESTORED = 0x94, 40, 0x1D  # (ItemData on the disc: hp_restored at 0x1D, one byte)
MAX_HP = 0x8  # (BattleUnitKind on the disc: maxHp, s16)
PRICE = 0x4   # (ShopItem: price, s32)


def sym(module, name, tu=None):
    for syms in module.syms.values():
        for s in syms:
            if s.name == name and (tu is None or s.tu == tu):
                return s
    raise SystemExit(f"make_codemod_fixtures: no {name} in {module.name}'s symbols")


def rel_patch(data, module, s, offset, new, old=None):
    """data: a REL's bytes; s: a symbol in it; the bytes at s + offset (in its section) made new (checked: old)."""
    rel = L.Rel(bytes(data))
    off, size, _ = rel.sections[module.section_index(s.section)]
    at = off + s.start + offset
    if old is not None and bytes(data[at:at + len(old)]) != old:
        raise SystemExit(f"make_codemod_fixtures: {s.name}+0x{offset:X} is {bytes(data[at:at + len(old)]).hex()}, "
                         f"not {old.hex()}")
    data[at:at + len(new)] = new


def write(path, data):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "wb") as f:
        f.write(data)


def dol_word(dol, addr):
    return struct.unpack(">I", bytes(dol.byte(addr + k) for k in range(4)))[0]


def read_dol(iso):
    """main.dol from a plain image: its offset in the disc header, its length from its sections."""
    with open(iso, "rb") as f:
        f.seek(0x420)
        at = struct.unpack(">I", f.read(4))[0]
        f.seek(at)
        head = f.read(0x100)
        size = max(struct.unpack_from(">I", head, i * 4)[0] + struct.unpack_from(">I", head, 0x90 + i * 4)[0]
                   for i in range(18))
        f.seek(at)
        return f.read(size)


def main():
    if len(sys.argv) < 3:
        print(__doc__)
        return 2
    dest, iso = sys.argv[1], sys.argv[2]
    kinds = sys.argv[3:] or ["goomba", "shop", "evt", "riivo", "code"]
    disc = Disc(iso)
    if disc.game_id != VERSION:
        raise SystemExit(f"make_codemod_fixtures: {iso} is {disc.game_id}, not {VERSION}")
    if "goomba" in kinds:
        m = L.Module(VERSION, "hei")
        data = bytearray(disc.read("rel/hei.rel"))
        rel_patch(data, m, sym(m, "unit_kuriboo", "unit/unit_kuriboo.c"), MAX_HP, struct.pack(">h", 7),
                  struct.pack(">h", 2))
        write(os.path.join(dest, "GoombaHP", "root", "rel", "hei.rel"), data)
    if "shop" in kinds:
        m = L.Module(VERSION, "gor")
        data = bytearray(disc.read("rel/gor.rel"))
        rel_patch(data, m, sym(m, "goods_list", "gor_01.c"), PRICE, struct.pack(">i", 1), struct.pack(">i", 5))
        write(os.path.join(dest, "CheapShop", "root", "rel", "gor.rel"), data)
    if "evt" in kinds:
        m = L.Module(VERSION, "gor")
        data = bytearray(disc.read("rel/gor.rel"))
        # IF_INT_EQUAL(GSWF(GSWF_GOR01_LENS_DELIVERED), 0): the opcode word, the flag, then the 0 made 1
        rel_patch(data, m, sym(m, "gor_01_shop_setup"), 8, struct.pack(">i", 1), struct.pack(">i", 0))
        write(os.path.join(dest, "ShopScript", "root", "rel", "gor.rel"), data)
    if "riivo" in kinds:
        table = sym(L.Module(VERSION, "dol"), "itemDataTable")
        at = table.start + ITEM_MUSHROOM * ITEM_SIZE + HP_RESTORED
        root = os.path.join(dest, "RiivoMem")
        xml = ('<wiidisc version="1" root="/RiivoMem">\n  <id game="G8M"/>\n'
               '  <patch id="riivomem">\n    <folder external="/RiivoMem/files" disc="/"/>\n'
               f'    <memory offset="0x{at:08X}" value="09" original="05"/>\n  </patch>\n</wiidisc>\n')
        write(os.path.join(root, "riivolution", "riivomem.xml"), xml.encode())
        write(os.path.join(root, "files", "msg", "US", "zz_riivomem.txt"),
              b"synthetic msg/US file from a Riivolution pack with a memory patch\n")
    if "code" in kinds:
        dol = L.Dol(bytearray(read_dol(iso)))
        m = L.Module(VERSION, "dol")
        f = sym(m, "pouchReviseMarioParam")
        changed = 0
        for a in range(f.start + 4, f.start + f.size - 4, 4):
            before, w, after = dol_word(dol, a - 4), dol_word(dol, a), dol_word(dol, a + 4)
            # lha r3, 0x72(rX); addi r0, r3, 5; sth r0, 0x72(rX): the HP Plus's
            if w >> 26 == 14 and w & 0xFFFF == 5 and before >> 26 == 42 and before & 0xFFFF == 0x72 and \
                    after >> 26 == 44 and after & 0xFFFF == 0x72:
                dol.write(a, struct.pack(">I", (w & 0xFFFF0000) | 10))
                changed += 1
        if changed == 0:
            raise SystemExit("make_codemod_fixtures: no HP Plus addi in pouchReviseMarioParam")
        coin = sym(m, "pouchAddCoin")
        dol.write(coin.start + 8, struct.pack(">I", 0x60000000))
        write(os.path.join(dest, "CodeTweak", "root", "&&SystemData", "Start.dol"), bytes(dol.data))
        write(os.path.join(dest, "CodeTweak", "root", "msg", "US", "zz_codetweak.txt"),
              b"synthetic msg/US file beside a code tweak\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
