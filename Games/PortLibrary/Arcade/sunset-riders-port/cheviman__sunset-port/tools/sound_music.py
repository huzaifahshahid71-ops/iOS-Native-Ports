"""
Name:        sound_music.py
Description: Sunset Riders' music as Standard MIDI Files, a song a file, and back byte for byte
Version:     0.1.0
Created:     27-11-2026
Modified:    27-11-2026
Author:      Sebastian Toyos

Usage: python tools/sound_music.py [rom folder or .zip]
Plays every song with the driver's model and gives its bytes back through the model's way back (no files): each
song's end, the bytes back, and how many differ from the ROM set's (none). The files are written and read by
tools/sound_data_assets.py: assets/sound_data/music, a file a song header, and music.txt, the files and their
songs; its --check rebuilds every byte of the songs' headers and tracks, and of the song table, from them.

How the driver plays a song (the Z80's program, build/round_analysis/sound_listing.s; sound_symbols.txt):
- A song command (80-98, 0B92) takes song_table's header: a layout byte (0-3: FM 0-5 and PCM 0-1, FM 0-6 and PCM
  0-2, FM 0-7 and PCM 0-2, FM 0-7 and PCM 0-3) and a track address a channel, the FM ones first. Each channel's
  record (FM F000-F380 by 0D36, PCM F400-F580 by 0DBA) starts with its counter 1 and its period 0, its loops and
  transpositions cleared; its unit (+3D, PCM +64) and its octave (+16, PCM +18) stay as they were. The music's
  transposition (F680) goes to 0 and its divider (F681, F682) to 22.
- A pass of the main loop (07C1) waits for the YM2151's timer B (register 12 = F2: 14 x 1024 clocks of 3.579545 MHz,
  249.7 a second) and starts it again; then, unless the divider skips it (every F681-th pass: 0830-084B sets F699,
  and 1289 and 40C4 return), every channel ticks, FM 0-7 and then PCM 0-3: a channel whose period is not 0 does not
  count every period-th tick (12A1, 40D3), else its counter goes down, and at 0 it reads its next step (12B0, 40EB).
- A read: the commands (D0-FF, through 1C05 FM and 4C33 PCM; B is 0 in every handler, 1C6A and 4C27) up to a step:
  a byte under D0, a note (LN: N the pitch, L its length, 0 for 16; N 0 a rest), or a tie (D9s, then a byte of any
  value: its length plus 16 a D9). Its counter: the length times the unit; after DE, the next step is a grace note
  of 3 x L ticks (FM: its byte's L, 0 for 0; PCM: the length, 16 for 0) and the step after it loses those ticks.
  A counter of 0 is 65536 ticks (it goes down from 0).
- The commands the model follows: E0 (FM: x L voice v gate, or 00 divider L voice v gate; PCM: x under 10 an
  instrument (L sample v w, the flags cleared), else drum mode: kit (x >> 4) - 1, L the low nibble, v), E2 L (the
  unit 3 L), DD (the unit L or 3 L), DF (the unit halved, and back; an odd unit halves to its period: every unit-th
  tick not counted), DE (a grace note), E6 x (FM: the divider plus x), F0-F7 (FM: the octave octave_steps[N], 12 N;
  PCM: 12 N, or in drum mode the kit N - 1), E1 (FM: the flags; PCM: x not 0, drum kit x - 1), EC x (12 x bits 4-5
  plus bits 0-3 semitones, down with bit 7; the music's with bit 6, else the channel's), F9 (a jump), FA/FB (a loop:
  opens, then closes with its count: the body count times; 0 is 256), FE (a first and second time: the first FE
  marks, the next ones go back to it or on past the part, by their count's parity; FE FE sets it to FF), FF (the
  end). The others' bytes go into the files as they are. EE (a loop with a pitch sweep), FC/FD (calls) and E7/E8
  (which hang) are in no song: the model stops on them.
- A note's key: FM: its index (N + the octave + the channel's transposition + the music's) is key_codes' (161E:
  index 2 is C#0, the YM2151's key code 00), and its key the index + 11 (key code 4A, A4, 440 Hz at this clock, is
  index 58, key 69); PCM: the index into pcm_pitches (460F: index 1 on), the same + 11 (N 1 at octave 4 is middle C,
  60, on both chips); a drum's (PCM drum mode, N picks the kit's sound) DRUM_BASE + N. A note the driver plays at an
  octave the song's start did not set (song 8A's FM 5: the song before's) is at octave 0 in the files.

The files (write): Standard MIDI Files, format 1, a file a song header (song_list: the song table's entries, a
header once), named by what the game plays it for (SONGS) or song_XX, XX its command. A file's tick is the driver's
tick (a pass the divider does not skip); its division is 12 x the first E0's or E2's L of its first FM track (4
units a quarter note), 96 without one. The tempo events (FF 51) give the ticks their time: at the start and where
the divider changes (E0 00, E6), each stretch its passes' time over its ticks (timer B's alone: with the Z80 at 8
MHz a pass's work ends before the timer runs out. Against kref, MAME's Z80 and ymfm, the attract's song 93 as kref
--sound-wav plays it from frame 393: its notes 1-6, 20-25 and 49-54 s in start a median 5, 1 and 1 ms from the WAV's
rises, no drift). Every channel plays until each has come back to a state it had (its place, its loops and parts,
its unit, period, octave and transpositions, and the music's; a loop of FOREVER turns or more is the same at every
turn, FE's count by its parity) or ended, or CAP_TICKS ticks; then its next commands and a 'Z' (shown). Tracks:
  1     the song: its name (FF 03), the 'N' event, the tempo events, the 'U' events
  2-    a track a channel, FM 0 up and then PCM 0 up: its name (YM2151 channel N, K053260 channel N), the 'S'
        event, then what the channel reads, as the driver plays it
The driver's events are tools/core/midi.py's (FF 7F LEN 7D TAG DATA): 'N' the header's place, a 0 byte and the
song commands that play it; 'S' the place of the channel's track; 'C' a command, its bytes as the driver reads them
(F9's address as a place's name; FA/FB 1 byte opening a loop, 2 closing it; FE FE as one when its count takes
both); 'R' a rest; 'H' a tie, its D9s and its byte (a Note On at the tick plays it, unless its pitch is 0); 'Z'
where the file stops showing the channel; 'U' bytes no file shows (no read reaches them, or only after a file's
end), each in the file that shows the most of their piece. A note is a Note On and a Note Off at the channel's next
read (the gate, E0's and DB's, is not modelled: a 'C' event). The writer's own, which the way back skips: the tempo
events, the names, the velocity (VELOCITY: the volume commands are 'C' events), the MIDI channel (the YM2151's
channels on 1-8, the K053260's on 11-14, its drums on 10: General MIDI's percussion), the program changes (FM_BASS
or PCM_BASS for a voice or a sample whose notes are mostly below key 48, else FM_LEAD or PCM_LEAD).

The way back (read): music.txt's files; in each, its tracks with an 'S' event are the song's channels (their count
gives the layout byte), their ticks the driver's (times 12 L over the file's division), F9's names their places;
unplay reads them together, by tick and then in the pass's order, keeping each channel's record and place as the
driver does: a command's bytes go at the place and the place moves on as the driver's would, a step's byte is the
one whose pitch gives the key from the channel's octave and transpositions (or its drum) and whose length counts the
ticks to the channel's next read (its period's skips left out). The header's bytes are the layout and the 'S'
places, the song table's entries the 'N' commands' header. A byte that comes back twice (a loop's later turns, the
same place in two files) has to be the same (midi.Rebuilt). What does not come back says what failed: a file that is
no Standard MIDI File, a tick that is no whole driver's tick, a command whose length is not the driver's there, a key
no pitch nibble gives, a length no step's byte counts, a Note Off not at the next read, a place no name has.
"""

import sys
from collections import Counter, defaultdict
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path[:0] = [str(TOOLS / "core"), str(TOOLS)]
import midi  # noqa: E402  (the core's: the files' events and back)
import sound_data_walk  # noqa: E402  (the song table, the layouts, the track formats)
from midi import MusicError  # noqa: E402

SOUND_CLOCK = 3579545           # the YM2151's clock (Hz)
PASS_SECONDS = 1024 * (256 - 0xF2) / SOUND_CLOCK   # timer B (0283-0291: register 12 = F2), a pass of the main loop
START_DIVIDER = 0x16            # 0BC8: a song starts with every 22nd pass skipped (F681, F682)
CAP_TICKS = 45000               # a file shows at most some 3 minutes of its song
FIRST_SONG = 0x80               # the command of the song table's first entry
KEY_CODES = 0x161C              # key_codes (161E) less its first two indexes: a note's index -> the YM2151's key code
FM_INDEXES = range(2, 98)       # the indexes key_codes has (0 and 1 read the code before it)
PCM_PITCHES = 0x460D            # pcm_pitches (460F) less its first index: a PCM note's index -> its pitch word
PCM_INDEXES = range(1, 97)
OCTAVE_STEPS = 0x195D           # octave_steps: F0-F7 and EC's bits 4-5, 12 semitones a step
KEY_OFFSET = 11                 # a note's key: its index + 11 (FM: key code 4A, A4, is index 58, key 69; N 1 at
#                                 octave 4 is middle C, 60, on both chips)
DRUM_BASE = 34                  # a PCM drum N's key: 35 on (General MIDI's percussion keys start there)
READ_LIMIT = 4096               # commands a read may run before its step: more is a loop with no note in it
FOREVER = 0x80                  # a loop of this many turns or more (or 0: 256) never runs out in a song's time:
#                                 the music's counts are 2-64 and 255 (FB FF), and a closer at a track's end takes
#                                 the next track's first byte as its count (E0, F3)


def word(image, at):
    return image[at] | image[at + 1] << 8


class Channel:
    """A music channel's record, as the song's start (0D36 FM, 0DBA PCM) leaves it, and the driver's reading of its
    track: 'kind' "fm" (12B0, commands 1C05) or "pcm" (40EB, commands 4C33), 'hardware' its chip channel (FM 0-7:
    F000-F380, PCM 0-3: F400-F580)"""

    def __init__(self, kind, hardware, start, image, octave_steps):
        self.kind = kind
        self.pcm = kind == "pcm"
        self.hardware = hardware
        self.image = image          # the sound program, to read the track from (None on the way back)
        self.octave_steps = octave_steps
        self.place = start          # the next byte the channel reads
        self.active = True
        self.counter = 1            # +04/+05: the first pass reads the first step
        self.period = 0             # +03: every period-th tick is not counted (DF on an odd unit)
        self.period_count = 0       # +3B (PCM +46)
        self.length = 0             # +38 (PCM +44): E0's or E2's L
        self.unit = None            # +3D (PCM +64): a step's ticks a length; the song's start leaves it as it was
        self.saved_unit = 0         # +39 (PCM +45): DF's
        self.flags = 0              # +02: bit 5 a grace note next, bit 6 its ticks off the note after it; PCM bit 1
        self.grace = 0              # +50 (PCM +66)
        self.octave = 0             # +16 (PCM +18: in drum mode the drum kit); the song's start leaves it as it
        #                             was: a track that plays a note before it sets one (song 8A's FM 5) plays it
        #                             at what the song before left, which the files take as 0 (the reset's)
        self.octave_set = False
        self.unset_octave = False   # a note played before the track set its octave
        self.transpose = 0          # +17 (PCM +19): EC
        self.slots = {0xFA: 0, 0xFB: 0}      # +2F/+30, +31/+32 (PCM +39/+3A, +3B/+3C): a loop's start, 0 none
        self.counts = {0xFA: 0, 0xFB: 0}     # +44, +45 (PCM +4B, +4C): its turns so far
        self.forever = set()        # the loops' starts whose count is FOREVER
        self.repeat = 0             # +37 (PCM +41): FE's count
        self.repeat_first = 0       # +46/+47 (PCM +4D/+4E): the first FE's place
        self.repeat_second = 0      # +48/+49 (PCM +4F/+50)
        self.voice = None           # FM: E0's or E3's voice; PCM: E0's sample (the programs)
        self.reads = []             # [tick, items, step, ticks]: a read's tick, its commands [(at, data, target)],
        #                             its step (kind, at, bytes, nibble), its ticks to the next read (None: last)

    @property
    def drums(self):
        return self.pcm and bool(self.flags & 0x02)

    def state(self):
        """What the channel's future reads depend on, but time: a forever loop's turns left out"""
        counts = tuple(None if self.slots[slot] in self.forever else self.counts[slot] for slot in (0xFA, 0xFB))
        # FE's count: from 3 on its next FEs go by its parity alone, up to the wrap
        repeat = self.repeat if self.repeat < 3 or self.repeat >= 0xF0 else 3 + (self.repeat & 1)
        return (self.place, self.period, self.period_count if self.period else None, self.length, self.unit,
                self.saved_unit, self.flags, self.grace, self.octave, self.transpose, self.slots[0xFA],
                self.slots[0xFB], counts, repeat, self.repeat_first, self.repeat_second)

    # ---- the track's bytes ----

    def command_length(self, data):
        """The bytes the driver reads for the command 'data' starts (D0-FF but D9; its first bytes at least, the
        next one too for FE): FA/FB 1 when they open a loop, 2 when they close it; FE 2 when its count makes it
        take the FE after it too"""
        command = data[0]
        fixed, variable = sound_data_walk.FORMATS["pcm" if self.pcm else "fm music"]
        if command == 0xFE:
            repeat = self.repeat + 1 & 0xFF
            return 2 if repeat != 1 and repeat & 1 and len(data) > 1 and data[1] == 0xFE else 1
        if command in variable:
            if len(data) < 2:
                raise MusicError(f"{command:02X} with no byte after it")
            return variable[command](data[1])
        if command in (0xF9, 0xFC, 0xFD):
            return 3
        if command in (0xFA, 0xFB):
            return 2 if self.slots[command] else 1
        if command == 0xFF or 0xD0 <= command <= 0xD7:
            return 1
        if command == 0xEE:
            raise MusicError("EE (a loop with a pitch sweep) in a song: no song has one, the model has not")
        if command in fixed:
            return fixed[command]
        raise MusicError(f"{command:02X} hangs the driver (E7/E8 go back to the same byte)")

    def command_bytes(self, at):
        """The bytes the driver reads for the command at 'at'"""
        try:
            return bytes(self.image[at:at + self.command_length(self.image[at:at + 8])])
        except MusicError as error:
            raise MusicError(f"{at:04X}: {error}") from None

    def step_bytes(self, at):
        """A step's bytes at 'at': a note or a rest (a byte under D0), or a tie (D9s, then a byte of any value)"""
        end = at
        while self.image[end] == 0xD9:
            end += 1
        return bytes(self.image[at:end + 1])

    # ---- what a command does ----

    def execute(self, at, data, music):
        """The command 'data' (its bytes, from 'at'): what it does to the record and to the music's variables
        ('music': transpose F680, divider F681); where the track goes on (None: it ends). B is 0 in every handler
        (1C6A, 4C27)"""
        command = data[0]
        octave_steps = self.octave_steps
        if command == 0xFF:
            self.active = False
            return None
        if command == 0xF9:
            return word(data, 1)
        if command in (0xFA, 0xFB):
            if len(data) == 1:                      # opens: the body is the next byte on, no turn yet
                self.slots[command] = at
                self.counts[command] = 0
                return at + 1
            self.counts[command] = (self.counts[command] + 1) & 0xFF
            if not data[1] or data[1] >= FOREVER:
                self.forever.add(self.slots[command])
            if self.counts[command] == data[1]:
                self.slots[command] = 0
                return at + 2
            return self.slots[command] + 1
        if command == 0xFE:
            self.repeat = (self.repeat + 1) & 0xFF
            if self.repeat == 1:
                self.repeat_first = at
                return at + 1
            if not self.repeat & 1:
                return at + 1 if self.repeat == 2 else self.repeat_second
            if len(data) == 2:                      # FE FE: the count to FF
                self.repeat = 0xFF
            self.repeat_second = at + len(data)
            return self.repeat_first + 1
        if command in (0xFC, 0xFD):
            raise MusicError(f"{at:04X}: {command:02X} (a call) in a song: no song has one, the model has not")
        nibble = command & 0x0F
        if command == 0xDD:                         # the unit L or 3 L
            self.unit = self.length * 3 & 0xFF if self.unit == self.length else self.length
        elif command == 0xDE:
            self.flags |= 0x20
        elif command == 0xDF:                       # the unit halved, and back
            if self.saved_unit:
                self.unit, self.period_count, self.period, self.saved_unit = self.saved_unit, 0, 0, 0
            else:
                self.saved_unit = self.unit
                if self.unit & 1:
                    self.period = self.unit
                    self.period_count = self.unit - 1 & 0xFF
                self.unit >>= 1
        elif command == 0xE2:
            self.length = data[1]
            self.unit = data[1] * 3 & 0xFF
        elif command == 0xEC:
            value = octave_steps[data[1] >> 4 & 3] + (data[1] & 0x0F)
            value = -value & 0xFF if data[1] & 0x80 else value
            if data[1] & 0x40:
                music["transpose"] = value
            else:
                self.transpose = value
        elif not self.pcm:
            if command == 0xE0:
                rest = data[1:]
                if rest[0] == 0:
                    music["divider"] = rest[1]
                    music["divider_count"] = rest[1]
                    rest = rest[2:]
                self.length = rest[0]
                self.unit = rest[0] * 3 & 0xFF
                self.voice = rest[1]
            elif command == 0xE1:
                self.flags = data[1]
            elif command == 0xE3:
                self.voice = data[1]
            elif command == 0xE6:
                music["divider"] = (music["divider"] + data[1]) & 0xFF
                music["divider_count"] = music["divider"]
            elif 0xF0 <= command <= 0xF7:
                self.octave = octave_steps[nibble & 7]
                self.octave_set = True
        else:
            if command == 0xE0:
                if data[1] & 0xF0:                  # drum mode: kit (x >> 4) - 1
                    self.octave = (data[1] >> 4) - 1 & 0xFF
                    self.octave_set = True
                    self.length = data[1] & 0x0F
                    self.flags |= 0x02
                else:                               # an instrument: the flags cleared, its sample
                    self.flags = 0
                    self.length = data[1]
                    self.voice = data[2]
                self.unit = self.length * 3 & 0xFF
            elif command == 0xE1:
                if data[1]:
                    self.octave = data[1] - 1 & 0xFF
                    self.octave_set = True
                    self.flags |= 0x02
            elif command == 0xE3:
                self.voice = data[1]
            elif 0xF0 <= command <= 0xF6:
                self.octave = nibble - 1 & 0xFF if self.drums else 12 * nibble & 0xFF
                self.octave_set = True
        return at + len(data)

    # ---- a step ----

    def counted(self, data):
        """The ticks the step 'data' (step_bytes) counts (65536 for a 0, as the counter's wrap); the grace note's
        flags move on as the driver's do (12C7-1344 FM, 40F4-413E PCM)"""
        ties = len(data) - 1
        value = data[-1] & 0x0F or 0x10
        value = value + 0x10 * ties & 0xFF
        if self.unit is None:
            raise MusicError(f"a step before the track sets its unit (E0 or E2)")
        if self.flags & 0x20:
            self.flags = self.flags & ~0x20 | 0x40
            grace = 3 * (data[-1] & 0x0F) if not self.pcm else 3 * value & 0xFF
            self.grace = grace
            return grace or 0x10000
        ticks = (value or 0x100) * self.unit
        if self.flags & 0x40:
            self.flags &= ~0x40
            ticks = ticks - self.grace & 0xFFFF
        return ticks or 0x10000

    def index(self, nibble, music):
        """A note's index into its pitch table (the octave, the transposition and the music's added to N)"""
        if not self.octave_set:
            self.unset_octave = True
        return (nibble + self.octave + self.transpose + music["transpose"]) & 0xFF

    def key(self, nibble, music):
        """A note's MIDI key, None for a rest"""
        if not nibble:
            return None
        if self.drums:
            return DRUM_BASE + nibble
        index = self.index(nibble, music)
        if index not in (PCM_INDEXES if self.pcm else FM_INDEXES):
            raise MusicError(f"a note's index {index} is past the {'PCM' if self.pcm else 'FM'} pitch table")
        return index + KEY_OFFSET

    def nibble(self, key, music):
        """The pitch nibble that gives 'key' (1-15), None if none does"""
        for nibble in range(1, 16):
            try:
                if self.key(nibble, music) == key:
                    return nibble
            except MusicError:
                continue
        return None

    def elapse(self, counted):
        """The ticks a step of 'counted' takes: every tick counts but where the period skips one (12A1, 40D3)"""
        if not self.period:
            return counted
        ticks = 0
        while counted:
            ticks += 1
            self.period_count = self.period_count - 1 & 0xFF
            if self.period_count == 0:
                self.period_count = self.period
                continue
            counted -= 1
        return ticks


    def count(self, ticks):
        """The way back of elapse: the ticks a step of 'ticks' counts, the period's skips left out; its last tick
        has to count (the counter reaches 0 on it)"""
        if not self.period:
            return ticks
        counted = 0
        for tick in range(ticks):
            self.period_count = self.period_count - 1 & 0xFF
            if self.period_count == 0:
                self.period_count = self.period
                if tick == ticks - 1:
                    raise MusicError(f"a step of {ticks} ticks ends on one the period skips")
                continue
            counted += 1
        return counted

    def step_data(self, kind, counted, key, held, music):
        """The way back of a step: its bytes from its kind ('note', 'rest' or 'held'), the ticks it counts, its
        key (None for a rest) and, for a tie, the bytes 'H' gives (D9s, then a byte, whose high nibble the key
        gives); the grace note's flags move on as counted() moves them. MusicError if no byte or more than one
        gives them"""
        nibble = 0
        if key is not None:
            nibble = self.nibble(key, music)
            if nibble is None:
                raise MusicError(f"no pitch nibble gives the key {key} ({self.describe(music)})")
        if kind == "held":
            if len(held) < 2 or any(byte != 0xD9 for byte in held[:-1]):
                raise MusicError("a tie's bytes ('H') are D9s and then a byte")
            candidates = [held[:-1] + bytes([nibble << 4 | held[-1] & 0x0F])]
        else:
            candidates = [bytes([nibble << 4 | low]) for low in range(16)]
        flags, grace = self.flags, self.grace
        found = []
        for data in candidates:
            if self.counted(data) == counted:
                found.append(data)
            self.flags, self.grace = flags, grace
        if len(found) != 1:
            lengths = "no length" if not found else "more than one length"
            raise MusicError(f"{lengths} of this channel's makes a step count {counted} ticks (unit {self.unit})")
        self.counted(found[0])
        return found[0]

    def describe(self, music):
        if self.drums:
            return f"drum kit {self.octave}"
        return f"octave {self.octave}, transpositions {self.transpose} and {music['transpose']}"


class Player:
    """A song's channels played pass by pass from their tracks ('tracks' [(kind, hardware, start)], in the pass's
    order: FM 0-7, then PCM 0-3), each read's commands and step kept"""

    def __init__(self, image, tracks):
        self.image = image
        self.music = {"transpose": 0, "divider": START_DIVIDER, "divider_count": START_DIVIDER}
        steps = image[OCTAVE_STEPS:OCTAVE_STEPS + 8]
        self.channels = [Channel(kind, hardware, start, image, steps) for kind, hardware, start in tracks]
        self.tick = 0               # the ticks so far: the passes the divider does not skip
        self.passes = 0
        self.tick_passes = []       # each tick's pass
        self.dividers = [(0, START_DIVIDER, 0)]     # (tick, divider, pass) where it changes
        self.seen = [dict() for _ in self.channels]
        self.again = [None] * len(self.channels)    # the tick where each channel first comes back to a state
        self.since = [None] * len(self.channels)    # and the tick it had that state first (its loop's start)

    def read(self, number):
        channel = self.channels[number]
        music = self.music
        seen = self.seen[number]
        if self.again[number] is None:
            state = channel.state() + (music["transpose"], music["divider"])
            if state in seen:
                self.again[number] = self.tick
                self.since[number] = seen[state]
            seen[state] = self.tick
        if channel.reads and channel.reads[-1][3] is None:
            channel.reads[-1][3] = self.tick - channel.reads[-1][0]
        at = channel.place
        items = []
        for _ in range(READ_LIMIT):
            command = self.image[at]
            if command < 0xD0 or command == 0xD9:
                break
            data = channel.command_bytes(at)
            divider = music["divider"]
            following = channel.execute(at, data, music)
            items.append((at, data, word(data, 1) if command == 0xF9 else None))
            if music["divider"] != divider:
                self.dividers.append((self.tick, music["divider"], self.passes))
            if following is None:
                channel.reads.append([self.tick, items, ("end",), None])
                if self.again[number] is None:
                    self.again[number] = self.tick
                return
            at = following
        else:
            raise MusicError(f"{channel.kind} channel {channel.hardware}: {READ_LIMIT} commands with no step from "
                             f"{channel.place:04X}")
        data = channel.step_bytes(at)
        nibble = data[-1] >> 4
        kind = "held" if len(data) > 1 else ("note" if nibble else "rest")
        counted = channel.counted(data)
        channel.place = at + len(data)
        channel.reads.append([self.tick, items, (kind, at, data, nibble, channel.key(nibble, music), counted), None])
        channel.counter = counted

    def step(self):
        """A pass: the divider's skip, or a tick of every channel (1289, 40C4: F699)"""
        self.passes += 1
        music = self.music
        if music["divider"]:
            music["divider_count"] = music["divider_count"] - 1 & 0xFF
            if music["divider_count"] == 0:
                music["divider_count"] = music["divider"]
                return
        self.tick_passes.append(self.passes)
        for number, channel in enumerate(self.channels):
            if not channel.active:
                continue
            if channel.period:
                channel.period_count = channel.period_count - 1 & 0xFF
                if channel.period_count == 0:
                    channel.period_count = channel.period
                    continue
            channel.counter -= 1
            if channel.counter == 0:
                self.read(number)
        self.tick += 1

    def run(self):
        """Plays until every channel has come back to a state it had or ended (or CAP_TICKS ticks), and then until
        each has read past that tick: the tick where the file stops showing the song"""
        end = None
        while True:
            self.step()
            if self.passes > 4 * CAP_TICKS:
                raise MusicError(f"{self.passes} passes and {self.tick} ticks: the divider ({self.music['divider']}) "
                                 f"skips every pass")
            if end is None and (all(again is not None for again in self.again) or self.tick >= CAP_TICKS):
                end = max(again if again is not None else self.tick for again in self.again)
            if end is not None and all(not channel.active or channel.reads[-1][0] >= end
                                       for channel in self.channels):
                return end


def shown(player, end):
    """Each channel's reads the file shows, as the Player keeps them ([tick, items, step, ticks]): those before
    'end', then the first one at or after it, its commands only and its step ("cut",), unless it ends the track
    (its step ("end",): an FF)"""
    tracks = []
    for channel in player.channels:
        reads = []
        for read in channel.reads:
            reads.append(list(read))
            if read[0] >= end:
                if read[2][0] != "end":
                    reads[-1][2] = ("cut",)
                    reads[-1][3] = None
                break
        tracks.append(reads)
    return tracks


def as_read(read):
    """A Player's read in unplay's form"""
    tick, items, step, _ = read
    commands = [data for _, data, _ in items]
    if step[0] == "end":
        return [tick, commands, None, None]
    if step[0] == "cut":
        return [tick, commands, ("cut",), None]
    kind, at, data, nibble, key, counted = step
    if kind == "held":
        return [tick, commands, ("held", data, key), None]
    return [tick, commands, ("note", key) if kind == "note" else ("rest",), None]


def unplay(tracks, reads, octave_steps):
    """The way back of a song: the bytes its channels' reads give. 'tracks' [(kind, hardware, start)] as
    song_tracks gives them; 'reads' a list a channel of [tick, [command bytes], step, Note Off tick] (midi.py's
    driver_tracks, an address's name already its address), the step ('note', key), ('rest',), ('held', bytes,
    key or None), ('cut',), or None after an FF. The channels go on together, by tick and then in the pass's order,
    as the driver reads them: the music's transposition (EC) one channel sets counts for the next. Returns [(place,
    bytes, (channel, tick))]; MusicError says what does not come back"""
    music = {"transpose": 0, "divider": START_DIVIDER, "divider_count": START_DIVIDER}
    channels = [Channel(kind, hardware, start, None, octave_steps) for kind, hardware, start in tracks]
    order = sorted((read[0], number, index) for number, channel_reads in enumerate(reads)
                   for index, read in enumerate(channel_reads))
    out = []
    for tick, number, index in order:
        channel = channels[number]
        where = f"{channel.kind} channel {channel.hardware}, tick {tick}"
        if not channel.active:
            raise MusicError(f"{where}: a read after the channel's end")
        _, commands, step, _ = reads[number][index]
        try:
            for data in commands:
                if not data or data[0] < 0xD0 or data[0] == 0xD9:
                    raise MusicError(f"{data.hex().upper() or 'nothing'} is no command")
                if channel.command_length(data) != len(data):
                    raise MusicError(f"the command {data[0]:02X} has {len(data)} bytes; the driver reads "
                                     f"{channel.command_length(data)} here")
                out.append((channel.place, bytes(data), (number, tick)))
                following = channel.execute(channel.place, data, music)
                if following is None:
                    break
                channel.place = following
            if not channel.active:
                if step is not None:
                    raise MusicError("a step after the channel's FF")
                continue
            if step is None:
                raise MusicError("commands with no step after them")
            if step[0] == "cut":
                channel.active = False
                continue
            if index + 1 >= len(reads[number]):
                raise MusicError("no step after it says how long it is")
            ticks = reads[number][index + 1][0] - tick
            counted = channel.count(ticks)
            key = step[1] if step[0] == "note" else step[2] if step[0] == "held" else None
            data = channel.step_data(step[0], counted, key, step[1] if step[0] == "held" else None, music)
            out.append((channel.place, data, (number, tick)))
            channel.place += len(data)
        except MusicError as error:
            raise MusicError(f"{where}: {error}") from None
    return out


def song_tracks(image, header):
    """A song header's layout and its tracks [(kind, hardware, start)]: FM 0 up, then PCM 0 up"""
    fm_count, pcm_count = sound_data_walk.SONG_LAYOUT[image[header]]
    starts = [word(image, header + 1 + 2 * number) for number in range(fm_count + pcm_count)]
    return [("fm", number, start) for number, start in enumerate(starts[:fm_count])] + \
        [("pcm", number, start) for number, start in enumerate(starts[fm_count:])]



# ---- the files ----

FM_BASS, FM_LEAD, PCM_BASS, PCM_LEAD = 38, 62, 33, 61   # General MIDI: synth bass 1, synth brass 1, electric bass,
#                                                         brass section
DRUM_CHANNEL = 9                # General MIDI's percussion channel (10 to people)
VELOCITY = 100                  # every note's (the volume commands are 'C' events)
# what the game plays each song for, its file's name: the attract scenario's sound commands (kref --sound-commands);
# a song no scenario plays yet is song_XX
SONGS = {
    0x93: ("attract", "the attract: frame 393 of the attract scenario, and again at 9771"),
}


def channel_name(kind, hardware):
    """The name of a music channel's track in the file"""
    return f"YM2151 channel {hardware + 1}" if kind == "fm" else f"K053260 channel {hardware + 1}"


def midi_channel(kind, hardware, drums):
    """The MIDI channel of a music channel: FM 0-7, PCM 10-13, drums 9"""
    if kind == "fm":
        return hardware
    return DRUM_CHANNEL if drums else 10 + hardware


def song_division(reads):
    """The file's ticks a quarter note for a song: 12 x L, L the length of the first E0 or E2 in the first
    track's reads, 96 when there is none; 'reads' in the Player's form (read[1] [(at, data, target)]) or
    unplay's (read[1] [data])"""
    for read in reads:
        for item in read[1]:
            data = item[1] if isinstance(item, tuple) else item
            if data and data[0] in (0xE0, 0xE2):
                if data[0] == 0xE2:
                    return 12 * data[1]
                if len(data) > 1 and data[1] != 0:
                    return 12 * data[1]
                if len(data) > 3:
                    return 12 * data[3]
    return 96


def tempo_events(player, end, division):
    """[(tick, microseconds a quarter)] from the divider's changes: one at tick 0 and one at each tick where the
    divider changes (the last when several share a tick), each stretch's value round(division * PASS_SECONDS *
    1e6 * passes / ticks), passes from tick_passes (player.passes past the end), skip 0-tick stretches"""
    changes = {}
    for tick, divider, _ in player.dividers:
        if tick <= end:
            changes[tick] = divider
    ticks = [0]
    for tick in sorted(changes):
        if tick not in ticks:
            ticks.append(tick)
    if end not in ticks:
        ticks.append(end)
    events = []
    for start, stop in zip(ticks, ticks[1:]):
        if stop == start:
            continue
        passes_stop = player.passes if stop == len(player.tick_passes) else player.tick_passes[stop]
        passes_start = player.tick_passes[start]
        passes = passes_stop - passes_start
        value = round(division * PASS_SECONDS * 1e6 * passes / (stop - start))
        events.append((start, min(0xFFFFFF, value)))
    return events


def replay_channels(image, tracks, reads):
    """The shown reads' voice and drums per step, replayed on fresh channels in tick order: {(number, index):
    (voice, drums)}"""
    octave_steps = image[OCTAVE_STEPS:OCTAVE_STEPS + 8]
    channels = [Channel(kind, hardware, start, None, octave_steps) for kind, hardware, start in tracks]
    music = {"transpose": 0, "divider": START_DIVIDER, "divider_count": START_DIVIDER}
    order = sorted((read[0], number, index) for number, channel_reads in enumerate(reads)
                   for index, read in enumerate(channel_reads))
    state = {}
    for tick, number, index in order:
        channel = channels[number]
        if not channel.active:
            continue
        for item in reads[number][index][1]:
            at, data, _ = item
            following = channel.execute(at, data, music)
            if following is None:
                break
            channel.place = following
        step = reads[number][index][2]
        if step and step[0] in ("note", "held"):
            state[(number, index)] = (channel.voice, channel.drums)
    return state


def song_file(name, numbers, header, tracks, reads, division, tempos, programs, names, unshown):
    """A song's Standard MIDI File: format 1, the driver's ticks the file's ticks, a channel a track"""
    songs = ", ".join(f"{FIRST_SONG + number:02X}" for number in numbers)
    first = midi.Track()
    first.add(0, midi.meta(0x03, f"Sunset Riders {name}: the song command{'' if len(numbers) == 1 else 's'} "
                              f"{songs}".encode("ascii")))
    first.add(0, midi.driver_event("N", names.name(header).encode("ascii") + b"\x00"
                                   + bytes(FIRST_SONG + number for number in numbers)))
    for tick, quarter in tempos:
        first.add(tick, midi.meta(0x51, min(quarter, 0xFFFFFF).to_bytes(3, "big")))
    for place, data in unshown:
        first.add(0, midi.driver_event("U", place.encode("ascii") + b"\x00" + data))
    chunks = [first.chunk()]
    for number, (kind, hardware, start) in enumerate(tracks):
        track = midi.Track()
        track.add(0, midi.meta(0x03, channel_name(kind, hardware).encode("ascii")))
        track.add(0, midi.driver_event("S", names.name(start).encode("ascii")))
        current = None
        for index, read in enumerate(reads[number]):
            tick, items, step, ticks = read[0], read[1], read[2], read[3]
            drums = read[4] if len(read) > 4 else False
            voice = read[5] if len(read) > 5 else None
            for at, data, target in items:
                if data[0] == 0xF9:
                    data = bytes([0xF9]) + names.name(target).encode("ascii")
                track.add(tick, midi.driver_event("C", data))
            if not step:
                continue
            kind_step = step[0]
            if kind_step == "rest":
                track.add(tick, midi.driver_event("R"))
            elif kind_step == "cut":
                track.add(tick, midi.driver_event("Z"))
            elif kind_step == "end":
                pass
            elif kind_step in ("note", "held"):
                if kind_step == "held":
                    track.add(tick, midi.driver_event("H", step[2]))
                key = step[4]
                if key is not None:
                    mch = midi_channel(kind, hardware, drums)
                    program = programs.get((kind, voice)) if not drums else None
                    if program is not None and (mch, program) != current:
                        current = (mch, program)
                        track.add(tick, bytes([0xC0 | mch, program]))
                    track.add(tick, bytes([0x90 | mch, key, VELOCITY]))
                    if ticks is not None:
                        track.add(tick + ticks, bytes([0x80 | mch, key, 0]), note_off=True)
        chunks.append(track.chunk())
    header_chunk = b"MThd" + (6).to_bytes(4, "big") + (1).to_bytes(2, "big") + len(chunks).to_bytes(2, "big") \
        + division.to_bytes(2, "big")
    return header_chunk + b"".join(chunks)


def song_list(image):
    """[(header, [numbers])]: the song table's entries, a header once, in the table's order"""
    found = {}
    for number in range(sound_data_walk.SONG_COUNT):
        header = word(image, sound_data_walk.SONG_TABLE + 2 * number)
        found.setdefault(header, []).append(number)
    return [(header, numbers) for header, numbers in found.items()]


def write(image, pieces, folder):
    """The songs of the sound program 'image' as MIDI files into 'folder' and its music.txt; 'pieces' [(name,
    kind, first, stop)] are the sound program's named regions. Returns the files' count"""
    names = midi.Names({first: (stop, name) for name, _, first, stop in pieces})
    octave_steps = image[OCTAVE_STEPS:OCTAVE_STEPS + 8]
    songs = []
    for header, numbers in song_list(image):
        tracks = song_tracks(image, header)
        player = Player(image, tracks)
        end = player.run()
        reads = shown(player, end)
        named = [FIRST_SONG + number for number in numbers if FIRST_SONG + number in SONGS]
        name = SONGS[named[0]][0] if named else f"song_{FIRST_SONG + numbers[0]:02X}"
        songs.append({"name": name, "numbers": numbers, "header": header, "tracks": tracks, "reads": reads,
                      "player": player, "end": end, "state": replay_channels(image, tracks, reads)})

    # the programs: a bass below key 48
    keys = defaultdict(list)
    for song in songs:
        for (number, index), (voice, drums) in song["state"].items():
            kind = song["tracks"][number][0]
            step = song["reads"][number][index][2]
            if step and step[0] in ("note", "held") and step[4] is not None and not drums:
                keys[(kind, voice)].append(step[4])
    programs = {}
    for (kind, voice), played in keys.items():
        low = sorted(played)[len(played) // 2] < 48
        programs[(kind, voice)] = (PCM_BASS if low else PCM_LEAD) if kind == "pcm" else (FM_BASS if low else FM_LEAD)

    # the bytes no file shows, in the file that shows the most of their piece
    file_shown = defaultdict(set)
    for song in songs:
        for number, channel_reads in enumerate(song["reads"]):
            for read in channel_reads:
                for at, data, _ in read[1]:
                    file_shown[song["name"]].update(range(at, at + len(data)))
                step = read[2]
                if step and step[0] in ("note", "rest", "held"):
                    file_shown[song["name"]].update(range(step[1], step[1] + len(step[2])))
        file_shown[song["name"]].update(range(song["header"], song["header"] + 1 + 2 * len(song["tracks"])))
    every = set().union(*file_shown.values()) if file_shown else set()
    unshown = defaultdict(list)
    owner = songs[0]["name"] if songs else None
    music_pieces = sorted((first, stop, name) for name, kind, first, stop in pieces
                          if kind in ("song header", "fm music", "pcm"))
    for first, stop, name in music_pieces:
        counts = Counter({song: sum(1 for place in range(first, stop) if place in places)
                          for song, places in file_shown.items()})
        if counts and counts.most_common(1)[0][1]:
            owner = counts.most_common(1)[0][0]
        run = None
        for place in list(range(first, stop)) + [None]:
            if place is not None and place not in every:
                run = run or [place, place]
                run[1] = place + 1
                continue
            if run:
                unshown[owner].append((names.name(run[0]), bytes(image[run[0]:run[1]])))
                run = None

    folder.mkdir(parents=True, exist_ok=True)
    for old in folder.glob("*.mid"):
        if old.stem not in {song["name"] for song in songs}:
            old.unlink()
    listing = ["# the songs (tools/sound_music.py): each MIDI file, the song commands that play it, and what the game",
               "# plays it for"]
    for song in songs:
        state = song["state"]
        annotated = []
        for number, channel_reads in enumerate(song["reads"]):
            track_reads = []
            for index, read in enumerate(channel_reads):
                voice, drums = state.get((number, index), (None, False))
                track_reads.append([read[0], read[1], read[2], read[3], drums, voice])
            annotated.append(track_reads)
        division = song_division(annotated[0]) if annotated else 96
        tempos = tempo_events(song["player"], song["end"], division)
        data = song_file(song["name"], song["numbers"], song["header"], song["tracks"], annotated, division,
                         tempos, programs, names, unshown.get(song["name"], []))
        (folder / f"{song['name']}.mid").write_bytes(data)
        uses = "; ".join(SONGS[FIRST_SONG + number][1] for number in song["numbers"] if FIRST_SONG + number in SONGS)
        listing.append(f"{song['name']}  " + " ".join(f"{FIRST_SONG + number:02X}" for number in song["numbers"])
                       + (f"  # {uses}" if uses else ""))
    (folder / "music.txt").write_text("\n".join(listing) + "\n", encoding="ascii")
    return len(songs)


def rebuild(files, names, octave_steps, out):
    """The way back: the bytes the MIDI files 'files' ([(name, bytes)]) give into 'out' (a Rebuilt); 'names' the
    layout's, 'octave_steps' the sound program's; a byte two places give differently is a MusicError"""
    for file_name, data in files:
        division, tracks = midi.parse(data, file_name)
        header, unshown, found = midi.driver_tracks(tracks, file_name)
        if header is None:
            raise MusicError(f"{file_name}: no 'N' event says its song header")
        n = len(found)
        layout = None
        for key, (fm, pcm) in sound_data_walk.SONG_LAYOUT.items():
            if fm + pcm == n:
                layout = key
                break
        if layout is None:
            raise MusicError(f"{file_name}: {n} tracks with a start ('S'); no layout has that many")
        fm_count = sound_data_walk.SONG_LAYOUT[layout][0]
        tracks_list = []
        for number, (start, reads, here) in enumerate(found):
            kind = "fm" if number < fm_count else "pcm"
            hardware = number if kind == "fm" else number - fm_count
            place = names.place(start, f"{here}, its start")
            tracks_list.append((kind, hardware, place))
        # the ticks: the file's division to the driver's
        song_div = song_division(found[0][1]) if found else 96
        for number, (start, reads, here) in enumerate(found):
            for read in reads:
                for slot in (0, 3):
                    if read[slot] is not None:
                        if read[slot] * song_div % division:
                            raise MusicError(f"{here}: the tick {read[slot]} is no whole driver's tick")
                        read[slot] = read[slot] * song_div // division
            # F9 commands: place name back to address bytes
            for read in reads:
                for i, cdata in enumerate(read[1]):
                    if cdata and cdata[0] == 0xF9:
                        text = cdata[1:].decode("ascii", "replace")
                        target = names.place(text, f"{here}, tick {read[0]}")
                        read[1][i] = bytes([0xF9]) + target.to_bytes(2, "little")
            # Note Off validation
            for index, read in enumerate(reads):
                step = read[2]
                if step and step[0] in ("note", "held") and step[2 if step[0] == "held" else 1] is not None:
                    next_tick = reads[index + 1][0] if index + 1 < len(reads) else None
                    if read[3] is None:
                        raise MusicError(f"{here}, tick {read[0]}: the note has no Note Off")
                    if next_tick is not None and read[3] != next_tick:
                        raise MusicError(f"{here}, tick {read[0]}: the note ends at tick {read[3]}; the "
                                         f"channel's next read is at {next_tick}")
        header_place = names.place(header[0], header[1])
        # the header
        out.put(header_place, bytes([layout]) + b"".join(
            place.to_bytes(2, "little") for _, _, place in tracks_list), f"{file_name}'s header")
        # the song table
        commands = header[2]
        for c in commands:
            if not FIRST_SONG <= c < FIRST_SONG + sound_data_walk.SONG_COUNT:
                raise MusicError(f"{header[1]}: the 'N' event's {c:02X} is no song command")
            out.put(sound_data_walk.SONG_TABLE + 2 * (c - FIRST_SONG), header_place.to_bytes(2, "little"),
                    f"{file_name}'s 'N'")
        # the tracks through unplay
        try:
            result = unplay(tracks_list, [reads for _, reads, _ in found], octave_steps)
        except MusicError as error:
            raise MusicError(f"{file_name}: {error}") from None
        for place, bytes_, (number, tick) in result:
            kind, hardware, _ = tracks_list[number]
            out.put(place, bytes_, f"{file_name}, {channel_name(kind, hardware)}, tick {tick}")
        # the unshown bytes
        for place, data_, here in unshown:
            out.put(names.place(place, here), data_, here)
    return out


def read(folder, names, octave_steps):
    """The music the MIDI files of music.txt in 'folder' give: a Rebuilt"""
    listing = folder / "music.txt"
    if not listing.exists():
        raise MusicError(f"no {listing.name} in {folder}")
    files = []
    for line in listing.read_text(encoding="ascii").splitlines():
        if line.strip() and not line.startswith("#"):
            name = line.split()[0]
            path = folder / f"{name}.mid"
            if not path.exists():
                raise MusicError(f"music.txt names {name}, and there is no {path.name}")
            files.append((path.name, path.read_bytes()))
    return rebuild(files, names, octave_steps, midi.Rebuilt(names))


def main():
    import game_profile
    image = game_profile.rom.build_sound(game_profile.rom.load_set(game_profile.ROOT / "rom"))
    for number in range(sound_data_walk.SONG_COUNT):
        header = word(image, sound_data_walk.SONG_TABLE + 2 * number)
        tracks = song_tracks(image, header)
        player = Player(image, tracks)
        try:
            end = player.run()
            reads = [[as_read(read) for read in channel_reads] for channel_reads in shown(player, end)]
            wrong = [(at, data.hex(), bytes(image[at:at + len(data)]).hex(), where)
                     for at, data, where in unplay(tracks, reads, image[OCTAVE_STEPS:OCTAVE_STEPS + 8])
                     if bytes(image[at:at + len(data)]) != data]
        except MusicError as error:
            print(f"song {FIRST_SONG + number:02X}: {error}")
            continue
        given = sum(len(data) for _, data, _ in unplay(tracks, reads, image[OCTAVE_STEPS:OCTAVE_STEPS + 8]))
        print(f"song {FIRST_SONG + number:02X}: shown to tick {end} ({player.tick_passes[end] * PASS_SECONDS:.1f} s), {given} bytes back, "
              f"{len(wrong)} wrong" + (f", the first {wrong[0]}" if wrong else ""))
        unset = [f"{channel.kind} {channel.hardware}" for channel in player.channels if channel.unset_octave]
        if unset:
            print(f"song {FIRST_SONG + number:02X}: a note before its octave on {unset}")


if __name__ == "__main__":
    sys.exit(main())
