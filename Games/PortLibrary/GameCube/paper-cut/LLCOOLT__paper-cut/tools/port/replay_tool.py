#!/usr/bin/env python3
"""A replay file (docs/REPLAYS.md, "The file") made to look like another version's, for the tests of
replays across versions (port/include/port/replay_compat.h; tests/port/testpass/replay_versions_*.json).

  replay_tool.py DEST SRC [--version V] [--strip-vers] [--vers FORMAT LOGIC] [--magic N]
  replay_tool.py --show SRC

DEST is written from SRC (a recording this build made), changed:
  --version V        the version string it names (another release's: "0.4.1"; a dev build's: "dev+0000000")
  --strip-vers       without the VERS trailer, as every file before 0.6.0 was (it is placed by its version
                     string then)
  --vers F L         its VERS trailer saying format F and game logic L (added when it has none)
  --magic N          its magic PCRPLAY<N> (3 and up: a later Paper Cut's file)
--show prints what a file says: magic, version, disc, name, the VERS trailer.

Only the header's version string and the trailer at the end are touched; the input, card and checks are
SRC's own, so a file with this build's logic still plays in step.
"""
import argparse
import struct
import sys

VERS = b"VERS"


def u32(b, at):
    return struct.unpack_from("<I", b, at)[0]


def header(data):
    """(magic, version, its start and end in data, disc ID)"""
    if len(data) < 12 or data[:7] != b"PCRPLAY":
        raise ValueError("not a replay (no PCRPLAY magic)")
    n = u32(data, 8)
    version = data[12:12 + n]
    game_len = u32(data, 12 + n)
    game = data[16 + n:16 + n + game_len]
    return data[:8], version.decode("utf-8", "replace"), 12, 12 + n, game.decode("utf-8", "replace")


def vers_at(data):
    """where the VERS trailer starts (the file's last 16 bytes), or None"""
    if len(data) >= 16 and data[-16:-12] == VERS and u32(data, len(data) - 12) == 8:
        return len(data) - 16
    return None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("dest", nargs="?")
    ap.add_argument("src", nargs="?")
    ap.add_argument("--show", metavar="FILE")
    ap.add_argument("--version")
    ap.add_argument("--strip-vers", action="store_true")
    ap.add_argument("--vers", nargs=2, type=int, metavar=("FORMAT", "LOGIC"))
    ap.add_argument("--magic", type=int)
    a = ap.parse_args()
    if a.show:
        data = open(a.show, "rb").read()
        magic, version, _, _, game = header(data)
        at = vers_at(data)
        trailer = f"format {u32(data, at + 8)}, game logic {u32(data, at + 12)}" if at is not None else "none"
        print(f"{magic.decode()} version {version!r} disc {game} ({len(data)} bytes); VERS: {trailer}")
        return 0
    if not a.dest or not a.src:
        ap.error("DEST and SRC are needed (or --show FILE)")
    data = bytearray(open(a.src, "rb").read())
    magic, _, start, end, _ = header(bytes(data))
    if a.strip_vers or a.vers:
        at = vers_at(bytes(data))
        if at is not None:
            del data[at:]
    if a.vers:
        data += VERS + struct.pack("<III", 8, a.vers[0], a.vers[1])
    if a.version is not None:
        v = a.version.encode("utf-8")
        data[start - 4:end] = struct.pack("<I", len(v)) + v
    if a.magic is not None:
        if not 1 <= a.magic <= 9:
            ap.error("--magic is 1 to 9")
        data[7] = ord(str(a.magic))
    open(a.dest, "wb").write(bytes(data))
    return 0


if __name__ == "__main__":
    sys.exit(main())
