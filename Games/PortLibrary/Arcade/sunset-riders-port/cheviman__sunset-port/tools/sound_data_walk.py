"""
Name:        sound_data_walk.py
Description: the music and effects the Z80's driver plays, walked from its song and effect tables as the driver
             reads them
Version:     0.3.0
Created:     26-11-2026
Modified:    26-11-2026
Author:      Sebastian Toyos

Usage: python tools/sound_data_walk.py [rom folder or .zip] [--reads FOLDER]
Writes build/listing/sound_data_walk.txt: what the walk reads, and the bytes the scenarios' track readers read
that no span holds.

The Z80's sound region is 0000-EFFF (64 KB, no banks). The walk starts from the driver's tables:
  - the song table at 5735 (25 u16; commands 80-98, 0B92), each pointing at a header: a layout byte (0-3: 8, 10,
    11 or 12 channels, SONG_LAYOUT), then one u16 per channel, the FM ones' tracks first and the PCM ones' after
  - the effect table at 594A (114 u16; commands 01-71, 0E1D, and entry 0, which no command reaches), each pointing
    at a record: a kind byte (its low nibble picks command_kinds[K] at 111B, EFFECT_KINDS), a priority, and one u16
    per channel it starts: an FM effect track, or a PCM sound record of 14 bytes (struct pcm_sound)
  - the tracks no table names, from sound_symbols.txt's elements (TRACK_ELEMENTS)
A track is read a command at a time, a byte and its arguments, in its format (FORMATS): FM music (12B0 reads it,
1C05 the commands D0-FF), FM effect (1C91, 2417) and PCM (40EB, 4C33). Bytes 00-CF are notes (one byte, or two for
an FM effect's 00-1F; in an FM effect's delta mode, from DF to DF, every byte is one); D9, in music and PCM, ties a
note (the D9s, then the note; an FM effect's is one byte); EE, FA and FB open a loop the first time and close it the
second (EE 4 bytes then 1; FA/FB 1, then 2 with the count); FC/FD call a part (3 bytes) and the next FC/FD inside it
returns; F9 jumps (3 bytes); FF ends. The lengths are where each handler leaves DE. A part is read until it ends,
jumps, reaches the start of another track (many songs' tracks end with FB FF, a loop of 255 passes, and the next
channel's track follows, in its own format), or runs into bytes another part holds.
"""
import sys
from collections import Counter, defaultdict
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path[:0] = [str(TOOLS / "core"), str(TOOLS)]
import game_profile  # noqa: E402  (the game's: its root, its ROM set)

ROOT = game_profile.ROOT
LISTING = ROOT / "build" / "listing"

SONG_TABLE = 0x5735
SONG_COUNT = 25
EFFECT_TABLE = 0x594A
EFFECT_COUNT = 114
PCM_SOUND = 14                  # a PCM sound record's bytes (4D42-4E18)
MAX_TRACK = 0x2000
LIMIT = 0xF000

# track formats: {command: length} for fixed-length commands
# FM music (reader 12B0/1C05)
FM_MUSIC = {}
for i in range(0xD0):
    FM_MUSIC[i] = 1
FM_MUSIC.update({
    0xD8: 2, 0xDA: 2, 0xDB: 2, 0xDC: 3, 0xDD: 1, 0xDE: 1, 0xDF: 1,
    0xE1: 2, 0xE2: 2, 0xE3: 2, 0xE4: 2, 0xE6: 2,
    0xEA: 2, 0xEB: 2, 0xEC: 2, 0xED: 2,
    0xEF: 3,
    0xF0: 1, 0xF1: 1, 0xF2: 1, 0xF3: 1, 0xF4: 1, 0xF5: 1, 0xF6: 1, 0xF7: 1,
    0xF8: 1,
    0xFE: 1,
})
FM_MUSIC_VAR = {
    0xE0: lambda x: 5 if x != 0 else 7,
    0xE5: lambda x: 2 if x == 0 else 3,
    0xE9: lambda x: 2 if x == 0 else 6,
}

# FM effect (reader 1C91/1C92)
FM_EFFECT = {}
for i in range(0x20):
    FM_EFFECT[i] = 2
for i in range(0x20, 0xD0):
    FM_EFFECT[i] = 1
FM_EFFECT.update({
    0xD0: 1, 0xD1: 1, 0xD2: 1, 0xD3: 1, 0xD4: 1, 0xD5: 1, 0xD6: 1, 0xD7: 1,
    0xD8: 2, 0xD9: 1, 0xDA: 2, 0xDB: 1, 0xDC: 1, 0xDD: 1, 0xDE: 1, 0xDF: 1,
    0xE0: 5, 0xE1: 2, 0xE2: 2, 0xE3: 2, 0xE4: 2, 0xE9: 6, 0xEA: 2, 0xEB: 2, 0xEC: 1,
    0xED: 2,
    0xF0: 1, 0xF1: 1, 0xF2: 1, 0xF3: 1, 0xF4: 1, 0xF5: 1, 0xF6: 1, 0xF7: 1,
    0xF8: 1,
    0xFE: 1,
})
FM_EFFECT_VAR = {
    0xE5: lambda x: 2 if x == 0 else 3,
    0xE6: lambda x: 2 if x == 0 else 6,
    0xE7: lambda x: 2 if x == 0 else 4,
    0xE8: lambda x: 2 if x == 0 else 3,
    0xEF: lambda x: 2 if x == 0 else 4,
}

# PCM (reader 40EB/40EC)
PCM = {}
for i in range(0xD0):
    PCM[i] = 1
PCM.update({
    0xD0: 1, 0xD1: 1, 0xD2: 1, 0xD3: 1, 0xD4: 1, 0xD5: 1, 0xD6: 1, 0xD7: 1,
    0xD8: 2, 0xD9: 1, 0xDA: 2, 0xDB: 2, 0xDC: 2, 0xDD: 1, 0xDE: 1, 0xDF: 1,
    0xE1: 2, 0xE2: 2, 0xE3: 2, 0xE4: 2, 0xE6: 1, 0xE7: 2, 0xE8: 1, 0xE9: 1, 0xEA: 1, 0xEB: 2, 0xEC: 2,
    0xED: 2, 0xEF: 3,
    0xF0: 1, 0xF1: 1, 0xF2: 1, 0xF3: 1, 0xF4: 1, 0xF5: 1, 0xF6: 1, 0xF7: 1,
    0xF8: 1,
    0xFE: 1,
})
PCM_VAR = {
    0xE0: lambda x: 5 if x & 0xF0 == 0 else 3,
    0xE5: lambda x: 2 if x == 0 else 3,
}

# effect kinds (command_kinds, 111B[K]): what each u16 of the record starts, in order. "fm": an FM channel (103E),
# which reads an FM effect track; "sound": a PCM sound record (struct pcm_sound), which a PCM channel plays in its
# effect mode (10CF sets +1 bit 0: 40BF -> 4D22), and the record at F600 too (4D1E). The channels, by kind:
EFFECT_KINDS = {
    0x0: ["sound"],                         # PCM F580
    0x1: ["sound"],                         # PCM F500 or F580
    0x2: ["sound", "sound"],                # F600, PCM F580
    0x3: ["fm"],                            # F300 or F380
    0x4: ["fm", "sound"],                   # PCM F580
    0x5: ["fm", "sound"],                   # PCM F580 or F600
    0x6: ["fm", "sound", "sound"],          # F600, PCM F580
    0x7: ["fm", "fm"],
    0x8: ["fm", "fm", "sound"],             # PCM F580
    0x9: ["fm", "fm", "sound"],             # PCM F580 or F600
    0xA: ["fm", "fm", "sound", "sound"],    # F600, PCM F580
    0xB: ["sound"] * 4,                     # PCM F400-F580
    0xC: ["fm"] * 8,
    0xD: ["fm"] * 8 + ["sound"] * 4,
    0xE: ["fm"] * 8 + ["sound"] * 4,
    0xF: ["sound"],                         # PCM F500
}

# the tracks no table names, which sound_symbols.txt gives as elements (NAME TYPE[1] lines): their format
TRACK_ELEMENTS = {
    "fm_music_track": "fm music",
    "fm_effect_track": "fm effect",
    "pcm_track": "pcm",
}

# song layout: L -> (fm_count, pcm_count)
SONG_LAYOUT = {
    0: (6, 2),
    1: (7, 3),
    2: (8, 3),
    3: (8, 4),
}

# a track format: (the commands of a fixed length, those whose length the next byte gives)
FORMATS = {
    "fm music": (FM_MUSIC, FM_MUSIC_VAR),
    "fm effect": (FM_EFFECT, FM_EFFECT_VAR),
    "pcm": (PCM, PCM_VAR),
}


class Walk:
    def __init__(self, image, code=()):
        self.image = image
        self.code = set(code)
        self.spans = {}
        self.owner = {}
        self.problems = []
        self.songs = 0
        self.effects = 0
        self.tracks = set()
        self.commands = Counter()
        self.pcm_sounds = {}       # a PCM sound record's address -> who names it first
        self.walked_parts = set()
        self.starts = set()        # where the tracks and sound records begin
        self.command_at = set()    # where each command the walk read begins
        self.reached_starts = []   # (a part, the start of another track it reads up to without an end)
        self.shared_starts = []    # (a part, the start of another track its last command's bytes run into)
        self.names = {}            # a track's, a header's or a record's start -> its name, by who names it first
        self.reached = {}          # a part's start (a jump's or a call's target) -> the track whose walk reached it
        self.delta_at = set()      # the commands an FM effect track has in its delta mode (each a byte, 1CCB)

    def claim(self, first, stop, kind):
        if first >= stop:
            return True
        if first in self.spans and self.spans[first] == (stop, kind):
            return True
        taken = {self.owner[byte] for byte in range(first, stop) if byte in self.owner}
        if taken:
            if all(self.spans[start][1] == kind for start in taken):
                first = min([first] + list(taken))
                stop = max([stop] + [self.spans[start][0] for start in taken])
                for start in taken:
                    del self.spans[start]
            else:
                start = min(taken)
                self.problems.append(
                    f"{kind} at {first:04X}-{stop - 1:04X} runs over a {self.spans[start][1]} at {start:04X}")
                return False
        self.spans[first] = (stop, kind)
        for byte in range(first, stop):
            self.owner[byte] = first
        return True

    def byte(self, address):
        return self.image[address]

    def word(self, address):
        return self.image[address] | self.image[address + 1] << 8

    def run(self, extra=()):
        """The songs' tracks and the effects' (and the tracks no table names: 'extra', (address, kind) pairs). Every
        start is known before any track is read, so that a track that reaches another's start without an end stops
        there: song 0F's tracks close with FB FF (a loop of 255 passes) and no FF, and the bytes after each are the
        next channel's, which may be another format"""
        tracks = self.song_tracks() + self.effect_tracks() + list(extra)
        self.starts = {address for address, kind in tracks}
        for address, kind in tracks:
            if kind == "pcm sound":
                self.claim(address, address + PCM_SOUND, kind)
            else:
                self.walk_track(address, kind)

    def song_tracks(self):
        """The song table and the songs' headers; their tracks, as (address, kind)"""
        tracks = []
        if not self.claim(SONG_TABLE, SONG_TABLE + SONG_COUNT * 2, "song table"):
            return tracks
        for index in range(SONG_COUNT):
            header = self.word(SONG_TABLE + 2 * index)
            if header >= LIMIT:
                self.problems.append(f"song {index:02X}: header at {header:04X} out of range")
                continue
            layout = self.byte(header)
            if layout not in SONG_LAYOUT:
                self.problems.append(f"song {index:02X}: layout byte {layout:02X} invalid")
                continue
            fm_count, pcm_count = SONG_LAYOUT[layout]
            track_count = fm_count + pcm_count
            header_stop = header + 1 + 2 * track_count
            if header_stop > LIMIT:
                self.problems.append(f"song {index:02X}: header runs past {LIMIT:04X}")
                continue
            if not self.claim(header, header_stop, "song header"):
                continue
            self.songs += 1
            self.names.setdefault(header, f"song_{index:02X}_header")
            for track in range(track_count):
                address = self.word(header + 1 + 2 * track)
                if address >= LIMIT:
                    self.problems.append(f"song {index:02X} track {track}: address {address:04X} out of range")
                    continue
                fm = track < fm_count
                self.names.setdefault(address, f"song_{index:02X}_{'fm' if fm else 'pcm'}_"
                                               f"{track if fm else track - fm_count}")
                tracks.append((address, "fm music" if fm else "pcm"))
        return tracks

    def effect_tracks(self):
        """The effect table and the effects' records; what they start, as (address, kind). Entry 0 too: command 00
        never reaches the table (0B5E sends it to 02B5, which stops everything), but its u16 names a record (5A2E)"""
        tracks = []
        if not self.claim(EFFECT_TABLE, EFFECT_TABLE + EFFECT_COUNT * 2, "effect table"):
            return tracks
        for index in range(EFFECT_COUNT):
            record = self.word(EFFECT_TABLE + 2 * index)
            if record >= LIMIT:
                self.problems.append(f"effect {index:02X}: record at {record:04X} out of range")
                continue
            channels = EFFECT_KINDS[self.byte(record) & 0x0F]
            record_stop = record + 2 + 2 * len(channels)
            if record_stop > LIMIT:
                self.problems.append(f"effect {index:02X}: record runs past {LIMIT:04X}")
                continue
            if not self.claim(record, record_stop, "effect record"):
                continue
            self.effects += 1
            self.names.setdefault(record, f"effect_{index:02X}_record")
            for channel, kind in enumerate(channels):
                address = self.word(record + 2 + 2 * channel)
                if address >= LIMIT:
                    self.problems.append(f"effect {index:02X} channel {channel}: address {address:04X} out of range")
                    continue
                self.names.setdefault(address, f"effect_{index:02X}_{channel}")
                if kind == "fm":
                    tracks.append((address, "fm effect"))
                else:
                    self.pcm_sounds.setdefault(address, f"effect {index:02X} channel {channel}")
                    tracks.append((address, "pcm sound"))
        return tracks

    def walk_track(self, start, kind):
        """Walk a track from 'start' in the format 'kind', a part at a time: a part goes on until it ends (FF, or the
        FC/FD that returns from a subroutine), jumps (F9: the target is a part of its own), reaches another track's
        start, or runs into bytes another part holds (an error when they are of another kind, or when it lands inside
        one of their commands). The loops (EE, FA, FB) are read as the driver reads them the first time, an opener
        and then its closer, and a part keeps the state it was reached with"""
        fixed, var = FORMATS[kind]
        work = [(start, 0, 0, 0, 0, 0, 0)]  # (address, ee, fa, fb, fc, fd, delta)
        while work:
            addr, ee_active, fa_open, fb_open, fc_active, fd_active, delta = work.pop()
            key = (addr, kind, ee_active, fa_open, fb_open, fc_active, fd_active, delta)
            if key in self.walked_parts:
                continue
            self.walked_parts.add(key)
            self.tracks.add((addr, kind))
            at = addr
            while at - addr < MAX_TRACK:
                if at >= LIMIT:
                    self.problems.append(f"{kind} at {addr:04X}: ran into {LIMIT:04X}")
                    break
                if at in self.code:
                    self.problems.append(f"{kind} at {addr:04X}: ran into code at {at:04X}")
                    break
                if at != addr and at in self.starts:
                    self.reached_starts.append((addr, at))
                    break
                if at in self.owner:
                    other = self.spans[self.owner[at]][1]
                    if other != kind:
                        self.problems.append(f"{kind} at {addr:04X}: runs into a {other} at {at:04X}")
                    elif at not in self.command_at:
                        self.problems.append(f"{kind} at {addr:04X}: runs into the middle of a command at {at:04X}")
                    break
                self.command_at.add(at)
                command_start = at
                command = self.byte(at)
                self.commands[command] += 1
                if kind == "fm effect" and delta:
                    # delta mode (DF toggles it): every byte but DF is one (1CCB)
                    self.delta_at.add(at)
                    if command == 0xDF:
                        delta = 0
                    at += 1
                elif command == 0xD9 and kind != "fm effect":
                    # a tie: the D9s, then the note they hold (16AE, 483C)
                    while at < LIMIT and self.byte(at) == 0xD9:
                        at += 1
                    at += 1
                elif command in fixed:
                    at += fixed[command]
                    if kind == "fm effect" and command == 0xDF:
                        delta = 1
                elif command in var:
                    at += var[command](self.byte(at + 1))
                elif 0xD0 <= command <= 0xD7:
                    at += 1
                elif command == 0xEE:
                    at += 1 if ee_active else 4
                    ee_active ^= 1
                elif command == 0xFA:
                    at += 2 if fa_open else 1
                    fa_open ^= 1
                elif command == 0xFB:
                    at += 2 if fb_open else 1
                    fb_open ^= 1
                elif command in (0xFC, 0xFD):
                    returning = fc_active if command == 0xFC else fd_active
                    if returning:
                        at += 1     # the return
                        break
                    target = self.word(at + 1)
                    at += 3
                    if target < LIMIT:
                        self.reached.setdefault(target, start)
                        work.append((target, ee_active, fa_open, fb_open, fc_active or command == 0xFC,
                                     fd_active or command == 0xFD, delta))
                elif command == 0xF9:
                    target = self.word(at + 1)
                    at += 3
                    if target < LIMIT:
                        self.reached.setdefault(target, start)
                        work.append((target, ee_active, fa_open, fb_open, fc_active, fd_active, delta))
                    break
                elif command == 0xFF:
                    at += 1
                    break
                else:
                    self.problems.append(f"{kind} at {addr:04X}: unknown command {command:02X} at {at:04X}")
                    break
                inside = [place for place in range(command_start + 1, at) if place in self.starts]
                if inside:
                    # a command whose argument is another track's first byte (8E38's FB, the count of the loop
                    # 8D3F closes, is 8E39's E0): the walk stops at that start, which its own track reads
                    self.shared_starts.append((addr, inside[0]))
                    at = inside[0]
                    break
            if at > addr:
                self.claim(addr, at, kind)


def spans(program, starts):
    """For the sound coverage (the profile's SOUND_DATA_WALK): {first: (stop, kind)} of what the walk reads, and the
    problems it met. 'starts' ({elements name: {address: where from}}, sound_symbols.txt's tables and lines) gives
    the tracks no table names (TRACK_ELEMENTS) and the shapes, each read a byte at a time up to its FF (the
    modulation's end)"""
    walk = walk_of(program, starts)
    return walk.spans, walk.problems


def walk_of(program, starts, image=None):
    """The Walk spans() reads its spans from (tools/sound_data_assets.py takes its names and commands too)"""
    if image is None:
        image = game_profile.rom.build_sound(game_profile.rom.load_set(game_profile.ROOT / "rom"))
    code = {byte for address, instruction in program.analysis.instructions.items()
            for byte in range(address, address + instruction.length)}
    walk = Walk(image, code)
    walk.run(extra_tracks(starts))
    for address in sorted(starts.get("shape", {})):
        end = address
        while end < LIMIT and image[end] != 0xFF and end not in code:
            end += 1
        if end >= LIMIT or end in code:
            walk.problems.append(f"shape at {address:04X}: no FF before {end:04X}")
            continue
        walk.claim(address, end + 1, "shape")
    return walk


def extra_tracks(starts):
    """The tracks no table names, from the elements sound_symbols.txt gives: [(address, kind)]"""
    return [(address, kind) for name, kind in TRACK_ELEMENTS.items() for address in sorted(starts.get(name, {}))]


def symbol_starts(path):
    """sound_symbols.txt's lines of elements no table points at (ADDRESS data NAME TYPE[1]), as the coverage hands
    them to spans(): {TYPE: {address: NAME}}"""
    starts = defaultdict(dict)
    for line in path.read_text(encoding="utf-8").splitlines():
        fields = line.split("#")[0].split()
        if len(fields) >= 4 and fields[1] == "data" and fields[3].endswith("[1]"):
            starts[fields[3][:-3]][int(fields[0], 16)] = fields[2]
    return starts


def load_reads(folder):
    reads = defaultdict(set)
    for path in sorted(Path(folder).rglob("sound_rom_reads.txt")):
        for line in path.read_text(encoding="ascii").splitlines():
            if not line.strip() or line.startswith("#"):
                continue
            pc, span = line.split()
            first, last = (int(value, 16) for value in span.split("-"))
            reads[int(pc, 16)].update(range(first, last + 1))
    return reads


def report(walk, image, reads=None):
    kinds = Counter()
    for first, (stop, kind) in walk.spans.items():
        kinds[kind] += stop - first
    lines = ["Sound data walk", "===============", "",
             f"songs: {walk.songs}, effects: {walk.effects}, tracks: {len(walk.tracks)}, "
             f"PCM sound records the effects name: {len(walk.pcm_sounds)}"]
    lines += [f"  {kind:<16} {count:7d} bytes" for kind, count in sorted(kinds.items())]
    lines.append("  commands: " + ", ".join(
        f"{command:02X} {count}" if isinstance(command, int) else f"{command} {count}"
        for command, count in sorted(walk.commands.items(), key=str)))
    if reads is not None:
        walked = set(walk.owner)
        missed = defaultdict(set)
        for pc, places in reads.items():
            missed[pc] |= places - walked
        lines += ["", "bytes the track readers read in the scenarios that no span holds, by reader:"]
        lines += [f"  {pc:04X} {len(places):6d}" + (f"  {min(places):04X}-{max(places):04X}" if places else "")
                  for pc, places in sorted(missed.items())]
    lines += ["", f"tracks read up to another track's start, with no end before it: {len(walk.reached_starts)}"]
    lines += [f"  {part:04X} -> {start:04X}" for part, start in sorted(walk.reached_starts)]
    lines += ["", f"tracks whose last command's bytes run into another track's start: {len(walk.shared_starts)}"]
    lines += [f"  {part:04X} -> {start:04X}" for part, start in sorted(walk.shared_starts)]
    lines += ["", f"problems: {len(walk.problems)}"] + [f"  {problem}" for problem in walk.problems[:40]]
    return lines


def main():
    arguments = sys.argv[1:]
    reads = None
    if "--reads" in arguments:
        position = arguments.index("--reads")
        reads = load_reads(arguments[position + 1])
        del arguments[position:position + 2]
    source = Path(arguments[0]) if arguments else game_profile.ROOT / "rom"
    image = game_profile.rom.build_sound(game_profile.rom.load_set(source))
    from z80 import analysis as z80_analysis
    program = z80_analysis.load_program(image, game_profile.ROOT / "sound_symbols.txt")
    code = {byte for address, instruction in program.analysis.instructions.items()
            for byte in range(address, address + instruction.length)}
    walk = Walk(image, code)
    walk.run(extra_tracks(symbol_starts(game_profile.ROOT / "sound_symbols.txt")))
    lines = report(walk, image, reads)
    out = LISTING
    out.mkdir(parents=True, exist_ok=True)
    (out / "sound_data_walk.txt").write_text("\n".join(lines) + "\n", encoding="ascii")
    print("\n".join(lines[:70]))


if __name__ == "__main__":
    main()
