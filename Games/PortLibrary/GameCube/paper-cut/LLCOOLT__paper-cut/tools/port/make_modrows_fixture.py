#!/usr/bin/env python3
"""Test mods for the mod browser's in-use rows (tests/port/testpass/modrows_*.json, their "user_gen"): one small mod of
each kind the Downloads pickup offers, made at test time in DEST (the row's fake Downloads folder), nothing committed.
Our own made-up text, Lua, generated pictures and the committed template character pack; the disc-file kinds are made
from the tester's own disc at test time (one message file with one line changed; one music stream under another's
name), never kept or committed.

  make_modrows_fixture.py DEST text_zip          ModRows_Text.zip: a mod.json mod whose messages/ replace Goombella's
                                                 first line in Petal Meadows' first battle (stg1_hei_02_02)
  make_modrows_fixture.py DEST text_7z           ModRows_Seven.7z: the same kind of mod in a .7z (LZMA2)
  make_modrows_fixture.py DEST text_rar          ModRows_Rar.rar: the same in a .rar (RAR 5, stored)
  make_modrows_fixture.py DEST disctree TREE     "ModRows Disc Text/": an extracted disc's files as GC Rebuilder makes
                                                 them (root/msg/US/hei_01.txt: the disc's own file, that line
                                                 changed; root/a/a_mario- as the disc has it, read only at the
                                                 start: the install line's restart note)
  make_modrows_fixture.py DEST riivolution TREE  ModRows_Riiv.zip: the same file as a Riivolution pack (riivolution/
                                                 modrows.xml and its folder)
  make_modrows_fixture.py DEST music TREE        ModRows_Music.zip: Dolphin's layout (files/sound/stream/...): Rogueport's
                                                 stream (stg_gor2_32k.stm, BGM_STG0_GOR1) holding the casino's music
  make_modrows_fixture.py DEST lua_file          modrows_lua.lua: a loose Lua file (a hook's print and a magenta box)
  make_modrows_fixture.py DEST lua_mod           ModRows_Lua.ttydmod: a mod.json mod with lua/main.lua (a green box)
  make_modrows_fixture.py DEST texpack NAME...   "ModRows Texture Pack/": Dolphin's tex1_ names given, each a magenta
                                                 picture of its size
  make_modrows_fixture.py DEST texture NAME      one tex1_ file (magenta) on its own
  make_modrows_fixture.py DEST map REPO          ModRows_Map.zip: a new room (gor_99 from gor_01's files, a script and a
                                                 message of its own) and a map edit tinting gor_01 (maps/gor_01.json)
  make_modrows_fixture.py DEST langpack          ModRows_Lang.zip: a language pack (code=en) renaming menu texts
  make_modrows_fixture.py DEST data              ModRows_Data.zip: a mod.json mod whose patches/ make a Mushroom heal 9 HP
  make_modrows_fixture.py DEST native TREE       ModRows_Native.zip: examples/mods/hello-native with the library TREE's
                                                 US Aurora build made (build-pc-us-aurora/mods), in lib/<platform>/
  make_modrows_fixture.py DEST restart          "ModRows Restart/": a mod folder whose overlay/ holds a made-up file of
                                                 Mario's model's names (a/e_mario_zzmodrows: read only at the start by
                                                 name, never loaded by the game): turned on or off in play, its note
                                                 says it changes after a restart
  make_modrows_fixture.py DEST remakechar TREE   "ModRows Remake Char/": a mod folder whose overlay/a/a_mario- is Mario's
                                                 textures as the tester's disc has them (unchanged, made at test time):
                                                 a mod that changes Mario, for Remake characters' notice
  make_modrows_fixture.py DEST charpack REPO     ModRows_Cutout.zip: the template character pack
                                                 (examples/character_packs/cutout) zipped as a player would share it

TREE: the checkout whose orig/G8ME01/*.iso is the tester's disc ({tree}); REPO: this checkout ({repo})."""
import glob
import json
import os
import re
import struct
import sys
import zipfile
import zlib

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

LINE_TAG = "stg1_hei_02_02"


def text_mod(mid, name, words):
    return [
        ("mod.json", ('{\n  "id": "%s",\n  "name": "%s",\n  "version": "1.0",\n  "author": "Paper Cut tests",\n'
                      '  "description": "A test mod: Goombella\'s first battle line.",\n  "games": ["G8ME01"]\n}\n'
                      % (mid, name)).encode()),
        ("messages/US/battle.txt", ("The mod rows' text mod: Goombella's first line in Petal Meadows' first battle.\n\n"
                                    "[%s]\n%s<k>\n" % (LINE_TAG, words)).encode()),
    ]


def write_zip(path, files):
    with zipfile.ZipFile(path, "w", zipfile.ZIP_DEFLATED) as z:
        for name, data in files:
            z.writestr(name, data)


def disc(tree):
    isos = sorted(glob.glob(os.path.join(tree, "orig", "G8ME01", "*.iso")))
    if not isos:
        sys.exit(f"make_modrows_fixture: no US disc image in {tree}/orig/G8ME01")
    import gcdisc
    return gcdisc.Disc(isos[0])


def changed_line(tree):
    """msg/US/hei_01.txt from the tester's disc, Goombella's first battle line replaced"""
    data = disc(tree).read("msg/US/hei_01.txt")
    parts = data.split(b"\0")
    i = parts.index(LINE_TAG.encode())
    parts[i + 1] = b"This line comes from the Mod rows disc files.<k>"
    return b"\0".join(parts)


def png(path, w, h, rgb):
    row = b"\0" + bytes(rgb) * w
    raw = row * h

    def chunk(kind, data):
        return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data) & 0xFFFFFFFF)

    with open(path, "wb") as f:
        f.write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 2, 0, 0, 0)) +
                chunk(b"IDAT", zlib.compress(raw)) + chunk(b"IEND", b""))


def tex(dest, name):
    m = re.match(r"tex1_(\d+)x(\d+)_", name)
    if not m:
        sys.exit(f"make_modrows_fixture: {name} isn't a tex1_ name")
    png(os.path.join(dest, name if name.endswith(".png") else name + ".png"), int(m.group(1)), int(m.group(2)),
        (255, 0, 255))


LUA = """-- The mod rows' %s: a hook's print and a box over the game, while it runs
print("modrows %s: started")
ttyd.on("map_load", function(map)
  print("modrows %s: map " .. tostring(map))
end)
ttyd.on("hud", function()
  hud.rect(40, 300, 200, 120, %s)
end)
"""


def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    dest, what, args = sys.argv[1], sys.argv[2], sys.argv[3:]
    os.makedirs(dest, exist_ok=True)
    if what == "text_zip":
        write_zip(os.path.join(dest, "ModRows_Text.zip"),
                  text_mod("test.modrows.text", "Mod rows text", "This line comes from the Mod rows zip."))
    elif what == "text_7z":
        import make_archive_mods
        files = [("ModRowsSeven/" + n, d) for n, d in
                 text_mod("test.modrows.seven", "Mod rows seven", "This line comes from the Mod rows 7z.")]
        make_archive_mods.write(os.path.join(dest, "ModRows_Seven.7z"), files, True, False)
    elif what == "text_rar":
        import make_rar_mods
        files = [("ModRowsRar/" + n, d) for n, d in
                 text_mod("test.modrows.rar", "Mod rows rar", "This line comes from the Mod rows rar.")]
        make_rar_mods.rar5(os.path.join(dest, "ModRows_Rar.rar"), files)
    elif what == "disctree":
        root = os.path.join(dest, "ModRows Disc Text")
        os.makedirs(os.path.join(root, "root", "msg", "US"))
        os.makedirs(os.path.join(root, "root", "&&SystemData"))
        with open(os.path.join(root, "root", "msg", "US", "hei_01.txt"), "wb") as f:
            f.write(changed_line(args[0]))
        # and Mario's model textures as the disc has them (unchanged): a file the game reads once, at its start
        os.makedirs(os.path.join(root, "root", "a"))
        with open(os.path.join(root, "root", "a", "a_mario-"), "wb") as f:
            f.write(disc(args[0]).read("a/a_mario-"))
        with open(os.path.join(root, "readme.txt"), "w") as f:
            f.write("Mod rows test: Goombella's first battle line changed (made from your disc at test time).\n")
    elif what == "riivolution":
        xml = (b'<wiidisc version="1">\n  <id game="G8M"/>\n  <options>\n    <section name="Mod rows">\n'
               b'      <option name="Text"><choice name="On"><patch id="text"/></choice></option>\n    </section>\n'
               b'  </options>\n  <patch id="text">\n    <folder external="/modrows/files" disc="/"/>\n  </patch>\n'
               b'</wiidisc>\n')
        write_zip(os.path.join(dest, "ModRows_Riiv.zip"),
                  [("riivolution/modrows.xml", xml),
                   ("modrows/files/msg/US/hei_01.txt",
                    changed_line(args[0]).replace(b"Mod rows disc files", b"Mod rows Riivolution pack"))])
    elif what == "music":
        d = disc(args[0])
        write_zip(os.path.join(dest, "ModRows_Music.zip"),
                  [("files/sound/stream/stg_gor2_32k.stm", d.read("sound/stream/stg_gor1_32k.stm"))])
    elif what == "lua_file":
        with open(os.path.join(dest, "modrows_lua.lua"), "w") as f:
            f.write(LUA % ("loose Lua file", "lua file", "lua file", "0xFF00FFFF"))
    elif what == "lua_mod":
        write_zip(os.path.join(dest, "ModRows_Lua.ttydmod"), [
            ("mod.json", b'{\n  "id": "test.modrows.lua",\n  "name": "Mod rows Lua",\n  "version": "1.0",\n'
                         b'  "description": "A test Lua mod: a print and a green box."\n}\n'),
            ("lua/main.lua", (LUA % ("Lua mod", "lua mod", "lua mod", "0x00FF00FF")).encode()),
        ])
    elif what == "texpack":
        root = os.path.join(dest, "ModRows Texture Pack")
        os.makedirs(root)
        for name in args:
            tex(root, name)
    elif what == "texture":
        tex(dest, args[0])
    elif what == "map":
        repo = args[0]
        room = os.path.join(repo, "examples", "mods", "hello-room")
        files = [
            ("mod.json", b'{\n  "id": "test.modrows.map",\n  "name": "Mod rows map",\n  "version": "1.0",\n'
                         b'  "description": "A test map mod: gor_99 (a new room) and a tint over gor_01.",\n'
                         b'  "games": ["G8ME01"],\n'
                         b'  "maps": {"gor_99": {"init": "gor_99_init", "files": "gor_01"}}\n}\n'),
            ("maps/gor_01.json", b'{\n  "room": "gor_01",\n  "things": [\n    {"type": "light", "light": 5},\n'
                                 b'    {"type": "save_block", "pos": [0, 60, 60]}\n  ]\n}\n'),
        ]
        for sub in ("evt", "messages"):
            for name in sorted(os.listdir(os.path.join(room, sub))):
                with open(os.path.join(room, sub, name), "rb") as f:
                    files.append((f"{sub}/{name}", f.read()))
        write_zip(os.path.join(dest, "ModRows_Map.zip"), files)
    elif what == "langpack":
        write_zip(os.path.join(dest, "ModRows_Lang.zip"), [
            ("ModRowsLang/lang/pack.txt", b"# The mod rows' language pack: English with menu texts renamed\n"
                                          b"name=Mod rows English\ncode=en\nfor=menus\n"),
            ("ModRowsLang/lang/strings.txt", b"Browse mods...\nBrowse mods (Mod rows pack)...\n\n"
                                             b"Settings\nSettings (Mod rows pack)\n"),
        ])
    elif what == "remakechar":
        root = os.path.join(dest, "ModRows Remake Char")
        os.makedirs(os.path.join(root, "overlay", "a"))
        manifest = {
            "id": "test.modrows.remakechar",
            "name": "Mod rows remake char",
            "version": "1.0",
            "author": "Paper Cut tests",
            "description": "A test mod: Mario's textures (the disc's own, unchanged), so a mod changes Mario.",
            "games": ["G8ME01"],
        }
        with open(os.path.join(root, "mod.json"), "w") as f:
            json.dump(manifest, f, indent=2)
        with open(os.path.join(root, "overlay", "a", "a_mario-"), "wb") as f:
            f.write(disc(args[0]).read("a/a_mario-"))
    elif what == "restart":
        root = os.path.join(dest, "ModRows Restart")
        os.makedirs(os.path.join(root, "overlay", "a"))
        manifest = {
            "id": "test.modrows.restart",
            "name": "Mod rows restart",
            "version": "1.0",
            "author": "Paper Cut tests",
            "description": "A test mod: a made-up file under one of Mario's model names, read only at the start. "
                           "Its note is long on purpose, to wrap on the Mods page: it says so, then says it again, "
                           "so the line runs past the width of the page.",
            "games": ["G8ME01"],
        }
        with open(os.path.join(root, "mod.json"), "w") as f:
            json.dump(manifest, f, indent=2)
        with open(os.path.join(root, "overlay", "a", "e_mario_zzmodrows"), "w") as f:
            f.write("Paper Cut test file: not a model, never loaded by the game.")
    elif what == "data":
        write_zip(os.path.join(dest, "ModRows_Data.zip"), [
            ("mod.json", b'{\n  "id": "test.modrows.data",\n  "name": "Mod rows data",\n  "version": "1.0",\n'
                         b'  "description": "A test data mod: a Mushroom heals 9 HP."\n}\n'),
            ("patches/items.txt", b"# the mod rows' data patch: a Mushroom heals 9 HP (5 in the game)\n"
                                  b"itemDataTable[ITEM_MUSHROOM].hp_restored = 9\n"),
        ])
    elif what == "native":
        import stage_mod_lib
        # (a staged run: its build dir is build-pc-us-aurora$TESTPASS_AURORA_SUFFIX, e.g. -bs_<hash>; else the plain one)
        bdir = "build-pc-us-aurora" + os.environ.get("TESTPASS_AURORA_SUFFIX", "")
        libs = [p for p in sorted(glob.glob(os.path.join(args[0], bdir, "mods", "hello-native.*")))
                if p.endswith((".dll", ".so", ".dylib"))]
        if not libs:
            sys.exit(f"make_modrows_fixture: no hello-native library in {args[0]}/{bdir}/mods")
        src = os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))),
                           "examples", "mods", "hello-native", "mod.json")
        with open(src, "rb") as f, open(libs[0], "rb") as lib:
            write_zip(os.path.join(dest, "ModRows_Native.zip"), [
                ("mod.json", f.read()),
                ("lib/%s/%s" % (stage_mod_lib.mod_platform(), os.path.basename(libs[0])), lib.read()),
            ])
    elif what == "charpack":
        src = os.path.join(args[0], "examples", "character_packs", "cutout")
        with zipfile.ZipFile(os.path.join(dest, "ModRows_Cutout.zip"), "w", zipfile.ZIP_DEFLATED) as z:
            for base, _, names in os.walk(src):
                for name in sorted(names):
                    full = os.path.join(base, name)
                    z.write(full, os.path.relpath(full, src).replace(os.sep, "/"))
    else:
        sys.exit(f"make_modrows_fixture: unknown kind {what}\n{__doc__}")


if __name__ == "__main__":
    main()
