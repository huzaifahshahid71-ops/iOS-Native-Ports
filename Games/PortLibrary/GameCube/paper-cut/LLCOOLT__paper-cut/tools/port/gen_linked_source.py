#!/usr/bin/env python3
"""A remembered link gone wrong, for testpass's user_gen (tests/port/testpass/linked_source_*.json).

  gen_linked_source.py DEST KIND [TARGET]

DEST is the file a link is remembered in (in the fresh user folder: remake_music_folder.txt, spm/source.txt,
sticker_star/source.txt); TARGET (default "linked_source") a name in the user folder that DEST is made to point at,
as a player's own folder would be, then made into KIND:

  missing  nothing there (the folder moved or deleted since)
  empty    an empty folder
  junk     a folder of junk files: random bytes, some under the names the readers look for (data/data_ui.elf.zst,
           ui/icon/icon.bntx.zst, sound/stream/*.lopus, msg/...), some with a Zstandard header that claims a huge
           size; nothing of any game's (random bytes made here, never committed)
  file     a file where the folder was
  sized    junk the remake's readers really read: random files at the names and exact sizes the release check
           looks for (so it says US 1.0.0 and every reader goes on), the .zst ones real Zstandard frames (padded to
           size with skippable frames) holding an ELF, BNTX or MSBT header over random sections; still nothing of
           any game's, all made here from random bytes
  archives DEST's folder made a Downloads folder of junk archives (.7z with a real signature and junk after it,
           .zip, .rar), for the Downloads watcher ($TTYD_MODS_DOWNLOADS); nothing remembered

Prints what it made."""
import os
import random
import struct
import sys

ZSTD = bytes([0x28, 0xB5, 0x2F, 0xFD])
SEVEN_Z = bytes([0x37, 0x7A, 0xBC, 0xAF, 0x27, 0x1C, 0x00, 0x04])
ZIP = bytes([0x50, 0x4B, 0x03, 0x04])
RAR = bytes([0x52, 0x61, 0x72, 0x21, 0x1A, 0x07, 0x01, 0x00])
EOL = chr(10)


def noise(rng, n):
    return bytes(rng.getrandbits(8) for _ in range(n))


def junk(folder, rng):
    names = ["data/data_ui.elf.zst", "data/data_model_npc.elf.zst", "ui/icon/icon.bntx.zst",
             "ui/tattle/tattle.bntx.zst", "sound/stream/BGM_STG1_NOK1.lopus", "sound/stream/BGM_EVT_TITLE.bwav",
             "msg/US_English_Final/hint.msbt", "character/pera/mario.bfres.zst", "map/gor_01/data_Mobj.elf.zst",
             "files/opening.bnr", "sys/main.dol", "readme.txt", "R8PE01.rvz", "game.3ds", "notes.bin"]
    for i, name in enumerate(names):
        path = os.path.join(folder, *name.split("/"))
        os.makedirs(os.path.dirname(path), exist_ok=True)
        body = noise(rng, rng.randint(0, 4096))
        if name.endswith(".zst") and i % 2 == 0:
            # a Zstandard frame header (single segment, 8-byte content size) claiming 2 GB - 1, then junk
            body = ZSTD + bytes([0xE0]) + struct.pack("<Q", 0x7FFFFFFF) + body
        elif name.endswith(".zst"):
            body = ZSTD + body
        with open(path, "wb") as f:
            f.write(body)


# the release check's files and sizes (port/src/common/remake_elf_pc.c kReleaseUS, kReleaseMark 1.0.0), but the
# 650 MB sound archive (one missing is only missing)
SIZED = [("data/map/MapId.elf.zst", 7942), ("data/event/EventFlg.elf.zst", 2018),
         ("data/character/data_character_item.elf.zst", 22087), ("data/model/data_model_npc.elf.zst", 186572),
         ("sound/data/data_sndSystem.elf.zst", 14459), ("data/data_ui.elf.zst", 46649),
         ("msg/US_English_Final/hint.msbt", 116160), ("msg/US_English_Final/muj.msbt", 128480),
         ("msg/US_English_Final/peach.msbt", 89952)]
MORE = ["ui/icon/icon.bntx.zst", "ui/tattle/tattle.bntx.zst", "data/sound/data_sound.elf.zst",
        "data/model/data_model_mobj.elf.zst", "map/gor_01/data_Mobj.elf.zst", "data/map/gor_01/data_Mobj.elf.zst",
        "msg/US_English_Final/global.msbt", "msg/US_English_Final/stg1.msbt", "sound/stream/BGM_STG1_NOK1.lopus",
        "movie/opening.mp4"]


def fake_elf(rng, n):
    # an ELF64 header whose section table is there, its sections random (types the reader acts on, offsets and
    # sizes inside the file or just past it)
    shnum = 10
    body = bytearray(noise(rng, max(n, 0x40 + shnum * 64 + 64)))
    size = len(body)
    shoff = size - shnum * 64
    body[0:4] = bytes([0x7F, 0x45, 0x4C, 0x46])
    body[0x28:0x30] = struct.pack("<Q", shoff)
    body[0x3A:0x40] = struct.pack("<HHH", 64, shnum, rng.randrange(shnum))
    for i in range(shnum):
        h = shoff + i * 64
        off = rng.randrange(0x40, shoff)
        sz = rng.randrange(0, size - off + rng.choice([0, 0, 24, 4096]))
        body[h:h + 64] = struct.pack("<IIQQQQIIQQ", rng.getrandbits(16), rng.choice([1, 2, 3, 4, 8]), 0, 0, off, sz,
                                     rng.randrange(shnum + 2), rng.randrange(shnum + 2), 8, 24)
    return bytes(body)


def fake_bntx(rng, n):
    body = bytearray(noise(rng, max(n, 0x200)))
    body[0:4] = b"BNTX"
    body[0x0C:0x0E] = struct.pack("<H", 0xFEFF)
    body[0x20:0x24] = b"NX  "
    body[0x24:0x30] = struct.pack("<IQ", rng.randrange(1, 40), 0x40)
    return bytes(body)


def fake_msbt(rng, n):
    body = bytearray(noise(rng, n))
    body[0:8] = b"MsgStdBn"
    body[8:10] = struct.pack("<H", 0xFEFF)
    return bytes(body)


def zstd_sized(raw, size, rng):
    # raw compressed (a frame with its size), padded to exactly size with a skippable frame; raw cut until it fits
    try:
        from compression import zstd
    except ImportError:
        return (ZSTD + raw)[:size]
    while True:
        frame = zstd.compress(raw)
        if len(frame) + 8 <= size or len(raw) < 64:
            break
        raw = raw[:len(raw) // 2]
    pad = size - len(frame) - 8
    if pad < 0:
        return frame[:size]
    return frame + struct.pack("<II", 0x184D2A50, pad) + noise(rng, pad)


def sized(folder, rng):
    for rel, size in SIZED + [(m, rng.randrange(2000, 60000)) for m in MORE]:
        path = os.path.join(folder, *rel.split("/"))
        os.makedirs(os.path.dirname(path), exist_ok=True)
        if ".elf" in rel:
            data = zstd_sized(fake_elf(rng, rng.randrange(4000, 200000)), size, rng)
        elif ".bntx" in rel:
            data = zstd_sized(fake_bntx(rng, rng.randrange(4000, 400000)), size, rng)
        elif rel.endswith(".msbt"):
            data = fake_msbt(rng, size)
        else:
            data = noise(rng, size)
        with open(path, "wb") as f:
            f.write(data)


def archives(folder, rng):
    os.makedirs(folder, exist_ok=True)
    for i in range(6):
        tail = noise(rng, rng.randint(32, 2048))
        # a 7z signature header (its next header's offset and size inside the file), then junk
        head = SEVEN_Z + struct.pack("<IQQI", 0, 0, len(tail), 0)
        with open(os.path.join(folder, f"pack{i}.7z"), "wb") as f:
            f.write(head + tail)
    with open(os.path.join(folder, "pack.zip"), "wb") as f:
        f.write(ZIP + noise(rng, 512))
    with open(os.path.join(folder, "pack.rar"), "wb") as f:
        f.write(RAR + noise(rng, 512))


def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    dest, kind = sys.argv[1], sys.argv[2]
    rng = random.Random(1129)
    if kind == "archives":
        folder = os.path.dirname(os.path.abspath(dest))
        archives(folder, rng)
        with open(dest, "w", encoding="utf-8") as f:
            f.write("junk archives" + EOL)
        print(f"{folder}: junk archives")
        return
    if kind == "crash_report":
        # the last run's crash report as the crash handler leaves it (crash_report.txt, kept as last_crash.txt)
        with open(dest, "w", encoding="utf-8", newline="") as f:
            f.write("*** crash: access violation (a test's: tools/port/gen_linked_source.py)" + EOL +
                    "when: in the launcher" + EOL)
        print(f"{dest}: a crash report")
        return
    user =os.path.dirname(os.path.abspath(dest))
    if os.path.basename(user) in ("spm", "sticker_star"):
        user = os.path.dirname(user)
    target = os.path.join(user, sys.argv[3] if len(sys.argv) > 3 else "linked_source")
    if kind == "empty":
        os.makedirs(target, exist_ok=True)
    elif kind == "junk":
        junk(target, rng)
    elif kind == "sized":
        sized(target, rng)
    elif kind == "file":
        with open(target, "wb") as f:
            f.write(noise(rng, 1000))
    elif kind != "missing":
        sys.exit(f"unknown kind {kind}")
    os.makedirs(os.path.dirname(os.path.abspath(dest)), exist_ok=True)
    with open(dest, "w", encoding="utf-8", newline="") as f:
        f.write(target.replace(os.sep, "/") + EOL)
    print(f"{dest}: {kind} at {target}")


if __name__ == "__main__":
    main()
