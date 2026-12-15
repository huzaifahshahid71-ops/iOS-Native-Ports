"""
Name:        ssriders_rom.py
Description: MAME 'ssriders' ROM set (Sunset Riders, 4 Players ver EAC) and its regions
Version:     0.1.0
Created:     21-11-2026
Modified:    21-11-2026
Author:      Sebastian Toyos

Files are identified by CRC32 + SHA1, not by name. Accepts a folder or the .zip as is.
Region layouts follow ROM_START( ssriders ) in MAME src/mame/konami/tmnt.cpp (BSD-3-Clause).
"""
import hashlib
import zipfile
import zlib
from pathlib import Path

SET_NAME = "ssriders"

# MAME name -> (crc32, sha1, size)
ROM_FILES = {
    "064eac02.8e": ("5a5425f4", "213226558d772f3ae573ee851b881536ce2faa2a", 0x040000),
    "064eac03.8g": ("093c00fb", "208a3688504bad3bc23135ceb0f15226dd98558e", 0x040000),
    "064eab04.10e": ("ef2315bd", "2c8b11321cb5fdb78d760fabca666c0d8cc5b298", 0x020000),
    "064eab05.10g": ("51d6fbc4", "e80de7d155b7f263c48ef4ae2702059be3c18e76", 0x020000),
    "064e01.2f": ("44b9bc52", "4654d6e14c6956c40a19cb41155accb63f0da338", 0x010000),
    "064e12.16k": ("e2bdc619", "04449deb267b0beacfa33640b593eb16194aa0d9", 0x080000),
    "064e11.12k": ("2d8ca8b0", "7c882f79c2402cf75979c681071007d76e4db9ae", 0x080000),
    "064e09.7l": ("4160c372", "0b36181e5ccd785c7fb89b9f41e458066a42c3b0", 0x100000),
    "064e07.3l": ("64dd673c", "bea4d17a71dd21c635866ee69b4892dc9d0ab455", 0x100000),
    "064e06.1d": ("59810df9", "a0affc6330bdbfab1447dc0cf13c20ff708c2c71", 0x100000),
    "ssriders_eac.nv": ("f6d641a7", "6c680d49e1b07a47b29ff263a6009d226bd120cf", 0x000080),
}

# The 68000 program image: 0x000000-0x0BFFFF, no mirrors (the board maps work RAM at 0x104000)
PROGRAM_AREAS = [
    (0x000000, 0x080000),  # 064eac02.8e (even bytes) + 064eac03.8g (odd bytes)
    (0x080000, 0x0C0000),  # 064eab04.10e (even bytes) + 064eab05.10g (odd bytes)
]
PROGRAM_SIZE = 0x0C0000


def read_files(source):
    """Return {original_name: bytes} from a folder or a .zip."""
    source = Path(source)
    contents = {}
    if source.is_file() and source.suffix.lower() == ".zip":
        with zipfile.ZipFile(source) as archive:
            for entry in archive.infolist():
                if not entry.is_dir():
                    contents[Path(entry.filename).name] = archive.read(entry)
        return contents
    for path in sorted(source.iterdir()):
        if path.is_file():
            contents[path.name] = path.read_bytes()
    return contents


def identify_set(source):
    """Return ({mame_name: bytes}, [report lines]), matching every file by its hashes. A folder that holds
    none of the set's files loose is read through the first .zip in it that does."""
    found, report = _identify(source)
    if not found and Path(source).is_dir():
        for archive in sorted(Path(source).glob("*.zip")):
            found, report = _identify(archive)
            if found:
                break
    return found, report


def _identify(source):
    by_crc = {crc: name for name, (crc, _, _) in ROM_FILES.items()}
    found = {}
    report = []
    for original_name, data in read_files(source).items():
        crc = format(zlib.crc32(data) & 0xFFFFFFFF, "08x")
        mame_name = by_crc.get(crc)
        if mame_name and ROM_FILES[mame_name][1] == hashlib.sha1(data).hexdigest():
            found[mame_name] = data
            report.append(f"OK      {original_name:20} = {mame_name}")
        else:
            report.append(f"--      {original_name:20} not part of the set (crc {crc})")
    for mame_name in sorted(set(ROM_FILES) - set(found)):
        report.append(f"MISSING {mame_name}")
    return found, report


def load_set(source):
    """Like identify_set, but stops when a file is missing."""
    found, _ = identify_set(source)
    missing = sorted(set(ROM_FILES) - set(found))
    if missing:
        raise SystemExit(f"The '{SET_NAME}' ROM set is incomplete. Missing: " + ", ".join(missing))
    return found


def interleave16(even, odd):
    """ROM_LOAD16_BYTE: even bytes from one chip, odd bytes from the other."""
    result = bytearray(len(even) * 2)
    result[0::2] = even
    result[1::2] = odd
    return result


def interleave32(first, second):
    """ROM_LOAD32_WORD: every 4-byte group takes a 16-bit word of each chip, the first chip's first."""
    result = bytearray(len(first) * 2)
    for lane, chip in enumerate((first, second)):
        result[lane * 2::4] = chip[0::2]
        result[lane * 2 + 1::4] = chip[1::2]
    return result


def build_program(rom):
    """maincpu region (768 KB, big endian) as the 68000 sees it at 0x000000-0x0BFFFF."""
    return bytes(interleave16(rom["064eac02.8e"], rom["064eac03.8g"])
                 + interleave16(rom["064eab04.10e"], rom["064eab05.10g"]))


def build_sound(rom):
    """audiocpu region (64 KB): the Z80 program."""
    return bytes(rom["064e01.2f"])


def build_tiles(rom):
    """k052109 region (1 MB) in file byte order: the tile layers' graphics."""
    return bytes(interleave32(rom["064e12.16k"], rom["064e11.12k"]))


def build_sprites(rom):
    """k053245 region (2 MB) in file byte order: the sprites' graphics."""
    return bytes(interleave32(rom["064e09.7l"], rom["064e07.3l"]))


def build_pcm(rom):
    """k053260 region (1 MB): the K053260's samples."""
    return bytes(rom["064e06.1d"])


def build_eeprom(rom):
    """eeprom region (128 bytes): the factory default settings."""
    return bytes(rom["ssriders_eac.nv"])


def canonical_address(address):
    """Map a 68000 address to its offset in the program image, or None if it is not ROM.

    The 68000 drives 24 address lines: the top byte of an address is not decoded."""
    address &= 0xFFFFFF
    return address if address < PROGRAM_SIZE else None


class ProgramMemory:
    """68000 view of the program ROM for the disassembler: big endian, anything outside it reads 0xFF."""

    def __init__(self, image):
        self.image = image

    def r8(self, address):
        offset = canonical_address(address)
        return self.image[offset] if offset is not None else 0xFF

    def r16(self, address):
        return (self.r8(address) << 8) | self.r8(address + 1)

    def r32(self, address):
        return (self.r16(address) << 16) | self.r16(address + 2)