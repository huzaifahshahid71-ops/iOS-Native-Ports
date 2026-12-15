"""
Name:        sound_assets.py
Description: Sunset Riders' K053260 samples as WAV files, by the records the Z80 driver plays them from, and back
             byte for byte
Version:     0.1.0
Created:     26-11-2026
Modified:    26-11-2026
Author:      Sebastian Toyos

Usage: python tools/sound_assets.py [rom folder or .zip] [--out FOLDER] [--check]
Writes assets/sounds (the WAVs and samples.txt: tools/core/konami/k053260.py says how); --check gives the region back
from them and compares it with the ROM set's (064e06.1d, 1 MB).

A sample is what a record of the driver plays (sound_symbols.txt's pcm_sample and pcm_sound): its flags (bit 4
KADPCM, bit 3 reversed, which no record is), its length, its start's bits 0-15 and its bank, bits 16-20; the chip
plays the bytes from the start + 1 on. The records are the ones sound_symbols.txt's tables point at (the 9
instruments of pcm_sample_pointers, the drums of pcm_drums_0 and pcm_drums_1) and the effects' PCM channels
(tools/sound_data_walk.py's effect table: 81 records, effect 71's among them, whose 14 bytes are an FM track's and
name bytes three other samples play). A sample is named after the first record that plays it, in that order:
instrument_N, drum_0_N, drum_1_N, effect_XX_N (the effect's number, the channel's). Its rate is its record's pitch's;
an instrument has none of its own (the note gives it, pcm_pitches), and its WAV takes F81's (28185 Hz), the pitch
most of the pcm_sound records have.
"""
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path[:0] = [str(TOOLS / "core"), str(TOOLS)]
import game_profile  # noqa: E402  (the game's: its root, its ROM set)
import sound_coverage  # noqa: E402  (the core's: sound_symbols.txt's data lines, load_lines)
import sound_data_walk  # noqa: E402  (the effect table and the PCM records its channels name)
from konami import k053260  # noqa: E402  (the core's: the region as WAVs and back)

ROOT = game_profile.ROOT
OUT = ROOT / "assets" / "sounds"
RECORDS = {"pcm_sample": 10, "pcm_sound": 14}      # the record's size (sound_symbols.txt's struct lines)
TABLE_NAMES = {"pcm_sample_pointers": "instrument", "pcm_drums_0": "drum_0", "pcm_drums_1": "drum_1"}
NOMINAL_PITCH = 0xF81                               # an instrument's WAV rate: pcm_pitches' note 58
KADPCM = 0x10
REVERSED = 0x08


def records(image):
    """The samples for k053260.write: one a distinct (first, length, kind), named and timed by the first record that
    plays it, the tables' records first, the effects' after"""
    tables, _ = sound_coverage.load_lines(sound_coverage.SYMBOLS)
    walk = sound_data_walk.Walk(image)
    walk.effect_tracks()
    out = []
    seen = set()
    for address, name, _, count, target, _, _ in tables:
        if target not in RECORDS:
            continue
        for index in range(count):
            record = int.from_bytes(image[address + 2 * index:address + 2 * index + 2], "little")
            label = f"{TABLE_NAMES.get(name, name)}_{index}"
            _visit(image, record, label, target, out, seen)
    for record, label in walk.pcm_sounds.items():
        parts = label.split()
        _visit(image, record, f"effect_{parts[1]}_{parts[3]}", "pcm_sound", out, seen)
    return out


def _visit(image, record, label, target, out, seen):
    """The sample of the record of struct 'target' at 'record', added to 'out' unless 'seen' has it"""
    size = RECORDS[target]
    data = image[record:record + size]
    if target == "pcm_sample":
        flags = data[0]
        length = int.from_bytes(data[1:3], "little")
        start = int.from_bytes(data[3:5], "little")
        bank = data[5]
        rate = k053260.rate(NOMINAL_PITCH)
    else:
        pitch = int.from_bytes(data[0:2], "little")
        flags = data[3]
        length = int.from_bytes(data[4:6], "little")
        start = int.from_bytes(data[6:8], "little")
        bank = data[8]
        rate = k053260.rate(pitch & 0xFFF)
    if flags & REVERSED:
        raise SystemExit(f"{label}: record at {record:04X} is reversed")
    first = (start | (bank & 0x1F) << 16) + 1
    kind = "kadpcm" if flags & KADPCM else "pcm"
    key = (first, length, kind)
    if key not in seen:
        seen.add(key)
        out.append((label, first, length, kind, rate))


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
    sets = game_profile.rom.load_set(source)
    region = game_profile.rom.build_pcm(sets)
    if check:
        rebuilt = k053260.read(out, len(region))
        differ = [place for place in range(len(region)) if rebuilt[place] != region[place]]
        if differ:
            print(f"the K053260's samples: {len(differ)} bytes differ from the ROM set's, the first at {differ[0]:06X}")
            return 1
        print(f"the K053260's samples ({out}): the same as the ROM set's, byte for byte")
        return 0
    with_file, without, runs = k053260.write(region, records(game_profile.rom.build_sound(sets)), out)
    print(f"{out}: {with_file} samples as WAVs, {without} with no file (other samples' files hold their bytes), "
          f"{runs} runs of bytes no sample plays")
    return 0


if __name__ == "__main__":
    sys.exit(main())
