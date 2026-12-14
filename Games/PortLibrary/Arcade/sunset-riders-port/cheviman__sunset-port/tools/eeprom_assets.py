"""
Name:        eeprom_assets.py
Description: Sunset Riders' EEPROM as it leaves the factory, as text, and back byte for byte
Version:     0.1.0
Created:     08-12-2026
Modified:    08-12-2026
Author:      Sebastian Toyos

Usage: python tools/eeprom_assets.py [rom folder or .zip] [--out FOLDER] [--check]
Writes assets/eeprom.txt from the set's ssriders_eac.nv: the ER5911's 128 bytes (the game's settings at its first
start), 16 a line, each line 'u8' and its bytes in hex, a '#' comment first (The Simpsons' write_eeprom, in its
tools/extract_assets.py); --check reads it back and compares it with the set's. The game reads it as
runtime/src/assets_graphics.c's assets_eeprom_load: what follows '#' is a comment, every other line is 'u8' bytes.
"""
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path[:0] = [str(TOOLS / "core"), str(TOOLS)]
import game_profile  # noqa: E402  (the game's: its root, its ROM set)

ROOT = game_profile.ROOT
OUT = ROOT / "assets"
NAME = "eeprom.txt"
PER_LINE = 16


def write_eeprom(path, data):
    """The EEPROM's bytes as 'u8' lines in hex, PER_LINE a line"""
    lines = ["# The ER5911 EEPROM's 128 bytes as the board leaves the factory (the game's settings at its first start)"]
    lines += ["u8 " + " ".join(f"{byte:02X}" for byte in data[at:at + PER_LINE])
              for at in range(0, len(data), PER_LINE)]
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("\n".join(lines) + "\n", encoding="ascii")


def read_eeprom(path):
    """The bytes of the 'u8' lines (what follows '#' a comment)"""
    if not path.exists():
        raise SystemExit(f"{path}: missing (python tools/eeprom_assets.py)")
    data = bytearray()
    for number, line in enumerate(path.read_text(encoding="ascii").splitlines(), 1):
        fields = line.split("#", 1)[0].split()
        if not fields:
            continue
        if fields[0] != "u8":
            raise SystemExit(f"{path}: line {number}: a line no format reads: {fields[0]}")
        data += bytes(int(item, 16) for item in fields[1:])
    return bytes(data)


def main():
    arguments = sys.argv[1:]
    check = "--check" in arguments
    if check:
        arguments.remove("--check")
    out = OUT
    if "--out" in arguments:
        position = arguments.index("--out")
        out = Path(arguments[position + 1])
        del arguments[position:position + 2]
    source = Path(arguments[0]) if arguments else ROOT / "rom"
    original = game_profile.rom.build_eeprom(game_profile.rom.load_set(source))
    path = out / NAME
    if check:
        rebuilt = read_eeprom(path)
        if rebuilt != original:
            if len(rebuilt) != len(original):
                print(f"{path}: {len(rebuilt)} bytes, the ROM set's EEPROM has {len(original)}")
            else:
                places = [place for place in range(len(original)) if rebuilt[place] != original[place]]
                print(f"{path}: {len(places)} bytes differ from the ROM set's, the first at {places[0]:02X}")
            return 1
        print(f"the EEPROM ({path}): the same as the ROM set's, byte for byte")
        return 0
    write_eeprom(path, original)
    print(f"{path}: the EEPROM's {len(original)} bytes")
    return 0


if __name__ == "__main__":
    sys.exit(main())
