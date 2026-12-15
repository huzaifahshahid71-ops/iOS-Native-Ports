"""
Name:        sound_data_assets.py
Description: Sunset Riders' Z80 sound program's data as text by name, a track a command a line, the music as
             MIDI files, and back byte for byte
Version:     0.2.0
Created:     26-11-2026
Modified:    27-11-2026
Author:      Sebastian Toyos

Usage: python tools/sound_data_assets.py [rom folder or .zip] [--out FOLDER] [--check]
Writes assets/sound_data (tools/core/sound_data_text.py says the format): effects.txt (the effect table, the
effects' records, their FM tracks and their PCM sounds), instruments.txt (the FM voices, the PCM samples and drums,
the shapes, and the tables that point at them), tables.txt (the rest), layout.txt (where each piece is, the music's
too) and music/: the music (the song table, the songs' headers and tracks, and the bytes of their tracks no song
plays) as the songs' Standard MIDI Files, a file a song header, and music.txt, the files and their songs
(tools/sound_music.py). --check gives the pieces back from them, the music from the MIDI files, and compares them
with the ROM set's 064e01.2f: every byte that is not code.

Every byte of the ROM that is not code is in a piece: what sound_symbols.txt describes and what tools/sound_data_walk.py
walks (tools/core/sound_coverage.py's description), the fill, and the ROM above the program (F000-FFFF, where the Z80
sees its RAM). A piece is named by what reaches it first: a song's track (song_NN_fm_N, song_NN_pcm_N) or its header,
an effect's record or what its channel N starts (effect_NN_N), a part a jump or a call reaches (TRACK_part_N), a
table's entry (fm_voice_N, instrument_N, drum_0_N, fm_shape_N... as tools/sound_assets.py names the samples), or the
name sound_symbols.txt gives it. A record (fm_voice, pcm_sample, pcm_sound) is a line a field; a track is a line a
command (the walk's), its addresses as refs, with what the command does as a comment where the code says it. The
jump tables' entries are u16 values: no symbol names the places in the code they point at.
"""
import re
import sys
from bisect import bisect_right
from collections import defaultdict
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path[:0] = [str(TOOLS / "core"), str(TOOLS)]
import game_profile  # noqa: E402  (the game's: its root, its ROM set)
import sound_coverage  # noqa: E402  (the core's: the program, sound_symbols.txt, the description)
import sound_data_text  # noqa: E402  (the core's: the pieces as text and back)
import sound_data_walk  # noqa: E402  (the songs, the effects and their tracks, named, a command at a time)
import sound_music  # noqa: E402  (the music as MIDI files, and back)
from midi import MusicError, Names as PlaceNames  # noqa: E402  (the core's)

ROOT = game_profile.ROOT
OUT = ROOT / "assets" / "sound_data"
# a table of pointers whose entries name what they point at, by the name of their entries (sound_assets.py's too)
HOLDERS = {"fm_voice_pointers": "fm_voice", "effect_fm_voice_pointers": "effect_fm_voice",
           "pcm_sample_pointers": "instrument", "pcm_drums_0": "drum_0", "pcm_drums_1": "drum_1",
           "fm_shapes": "fm_shape", "pcm_shapes_60": "pcm_shape_60", "pcm_shapes_5e": "pcm_shape_5e",
           "pcm_shapes_62": "pcm_shape_62"}
TABLES = {"song table": "songs", "effect table": "effects"}
TRACKS = ("fm music", "fm effect", "pcm")
FAMILIES = {"song table": "music", "song header": "music", "fm music": "music", "pcm": "music",
            "effect table": "effects", "effect record": "effects", "fm effect": "effects", "pcm sound": "effects",
            "fm_voice record": "instruments", "pcm_sample record": "instruments", "pcm_sound record": "instruments",
            "shape": "instruments"}
INSTRUMENT_TABLES = {"pcm_drum_kits"}       # a u16 table of the instruments' with no target: it points at tables
POINTED = {"fm_voice", "pcm_sample", "pcm_sound", "shape"}  # a u16 table with one of these targets holds pointers
RECORDS = {"fm_voice record": "fm_voice", "pcm_sample record": "pcm_sample", "pcm_sound record": "pcm_sound",
           "pcm sound": "pcm_sound"}       # a piece's kind -> its struct (sound_symbols.txt's fields)
WALKED = set(TABLES) | set(TRACKS) | {"song header", "effect record", "pcm sound", "shape"}  # the walk's kinds
MUSIC = "music"                 # the family the MIDI files give back (MUSIC/ in the folder)
OCTAVE_STEPS = "octave_steps"   # the table the music's way back needs (tables.txt)


def comment(kind, command, length, delta):
    """What a track's command does, where the driver's code says it (build/round_analysis/z80_formats.md), or ''"""
    if delta:
        return "delta"
    effect = kind == "fm effect"
    if command < 0xD0:
        return "rest" if command < 0x10 and not effect else "note"
    if command <= 0xD7:
        return "volume"
    known = {0xF9: "jump", 0xFE: "first or second time", 0xFF: "end"}
    if effect:
        known.update({0xDD: "key off", 0xDF: "delta mode"})
    else:
        known[0xD9] = "tie"
    if kind == "fm music":
        known.update({0xE3: "voice", 0xE5: "shape"})
        known.update({value: "octave" for value in range(0xF0, 0xF8)})
    if command == 0xEE:
        return "loop" if length == 4 else "loop end"
    if command in (0xFA, 0xFB):
        return "repeat from here" if length == 1 else "repeat"
    if command in (0xFC, 0xFD):
        return "call" if length == 3 else "return"
    return known.get(command, "")


def track_lines(image, first, stop, kind, walk, names):
    """A track's piece a command a line: its bytes, a jump's or a call's address as a ref, and its comment"""
    starts = sorted(at for at in walk.command_at if first <= at < stop)
    if not starts or starts[0] != first:
        raise SystemExit(f"{kind} at {first:04X}: the walk read no command there")
    lines = []
    for index, at in enumerate(starts):
        end = starts[index + 1] if index + 1 < len(starts) else stop
        command = image[at]
        items = "u8 " + " ".join(f"0x{byte:02X}" for byte in image[at:end])
        if command in (0xF9, 0xFC, 0xFD) and end - at == 3 and at not in walk.delta_at:
            target = names.name(image[at + 1] | image[at + 2] << 8)
            if target:
                items = f"u8 0x{command:02X} ref {target}"
        note = comment(kind, command, end - at, at in walk.delta_at)
        lines.append(f"{items}  # {note}" if note else items)
    return lines


def struct_fields():
    """sound_symbols.txt's fields: {struct: [(offset, name, type)]}"""
    fields = defaultdict(list)
    for line in sound_coverage.SYMBOLS.read_text(encoding="utf-8").splitlines():
        parts = line.split("#", 1)[0].split()
        if len(parts) == 5 and parts[0] == "field":
            fields[parts[1]].append((int(parts[2], 16), parts[3], parts[4]))
    return {struct: sorted(found) for struct, found in fields.items()}


def holder_name(source):
    """'fm_voice_pointers[3]' -> 'fm_voice_3' (HOLDERS), another table's entry -> 'TABLE_N', anything else as it is"""
    entry = re.fullmatch(r"(\w+)\[(\d+)\]", source)
    if not entry:
        return source
    holder, index = entry.groups()
    return f"{HOLDERS.get(holder, holder)}_{index}"


def record_name(name):
    """A record's piece by what reaches it: the coverage names one 'STRUCT ADDRESS (SOURCE)', SOURCE the table entry
    that points at it or the functions that take it ('of NAME, ...': NAME_STRUCT)"""
    match = re.fullmatch(r"(\w+) [0-9A-F]{4} \((.*)\)", name)
    if not match:
        return name
    struct, source = match.groups()
    if source.startswith("of "):
        return f"{re.split(r'[ ,]+', source[3:])[0]}_{struct}"
    return holder_name(source)


def load(image):
    """The program, its description and the walk"""
    program = sound_coverage.analysis.load_program(image, sound_coverage.SYMBOLS)
    names = sound_coverage.disassemble.load_names(sound_coverage.SYMBOLS, sound_coverage.REGISTERS)
    tables, fills = sound_coverage.load_lines(sound_coverage.SYMBOLS)
    described = sound_coverage.Description(program, names, tables, fills)
    return program, described, sound_data_walk.walk_of(program, described.starts, image)


def code_bytes(program):
    return {byte for address, instruction in program.analysis.instructions.items()
            for byte in range(address, address + instruction.length)}


def walk_names(walk, described):
    """{start: name} of the walk's pieces: the tables', the names sound_symbols.txt gives, then the parts by the
    track that reaches them, numbered in their order"""
    found = {}
    symbols = {address: holder_name(where) for starts in described.starts.values() for address, where in starts.items()}
    parts = defaultdict(list)
    for start, (_, kind) in sorted(walk.spans.items()):
        if kind in TABLES:
            found[start] = TABLES[kind]
        elif start in walk.names:
            found[start] = walk.names[start]
        elif start in symbols:
            found[start] = symbols[start]
        elif start in walk.reached:
            parts[walk.reached[start]].append(start)
        else:
            found[start] = f"{kind.replace(' ', '_')}_{start:04X}"
    for base, starts in parts.items():
        for number, start in enumerate(starts, 1):
            found[start] = f"{found.get(base, f'track_{base:04X}')}_part_{number}"
    return found


def runs_of(addresses, end):
    """The runs [(first, stop)] of the sorted 'addresses', broken at 'end' too (the program's end)"""
    runs = []
    for address in addresses:
        if runs and address == runs[-1][1] and address != end:
            runs[-1][1] = address + 1
        else:
            runs.append([address, address + 1])
    return [tuple(run) for run in runs]


def fill_name(image, first, stop, end):
    """A run of fill's name: the ROM above the program, the program's last bytes, or fill_PLACE"""
    if first >= end:
        return "rom_above_the_program"
    return "fill_to_the_program_end" if stop == end and set(image[first:stop]) == {0xFF} else f"fill_{first:04X}"


def pieces_of(image, program, described, walk):
    """[(name, kind, first, stop)] of every byte of the ROM that is no code, in order, named"""
    code = code_bytes(program)
    by_walk = walk_names(walk, described)
    walk_starts = sorted(by_walk)
    found, taken = [], set()

    def name_of(piece, first):
        if piece.kind in WALKED:
            return by_walk[walk_starts[bisect_right(walk_starts, first) - 1]]
        return record_name(piece.name) if piece.kind in RECORDS else piece.name

    for piece in described.pieces:
        if piece.code_read:
            found.append((piece.name, piece.kind, piece.first, min(piece.stop, len(image))))
            taken.update(range(piece.first, min(piece.stop, len(image))))
    for piece in sorted(described.pieces, key=lambda piece: (piece.first, piece.stop)):
        free = [address for address in range(piece.first, min(piece.stop, len(image)))
                if address not in code and address not in taken]
        for first, stop in runs_of(free, program.code_end):
            found.append((fill_name(image, first, stop, program.code_end) if piece.kind == "fill"
                          else name_of(piece, first), piece.kind, first, stop))
            taken.update(range(first, stop))
    rest = [address for address in range(len(image)) if address not in code and address not in taken]
    for first, stop in runs_of(rest, program.code_end):
        fill = set(image[first:stop]) == {0xFF}
        found.append((fill_name(image, first, stop, program.code_end) if fill else f"unexplained_{first:04X}",
                      "fill" if fill else "unexplained", first, stop))
    counts = defaultdict(int)
    unique = []
    for name, kind, first, stop in sorted(found, key=lambda piece: piece[2]):
        name = re.sub(r"[^0-9A-Za-z_]+", "_", name).strip("_")
        counts[name] += 1
        unique.append((name if counts[name] == 1 else f"{name}_{counts[name]}", kind, first, stop))
    return unique


def family_of(kind, name, target):
    if kind in FAMILIES:
        return FAMILIES[kind]
    return "instruments" if target in POINTED or name in INSTRUMENT_TABLES else "tables"


def lines_of(image, kind, first, stop, target, context):
    """A piece's lines, by its kind (and a u16 table's target); context: (names, fields, walk)"""
    names, fields, walk = context
    data = image[first:stop]
    if kind in TRACKS:
        return track_lines(image, first, stop, kind, walk, names)
    if kind in RECORDS:
        return sound_data_text.record_lines(data, fields[RECORDS[kind]])
    if kind in TABLES:
        return sound_data_text.word_lines(data, names)
    if kind == "song header":
        return [f"layout u8 0x{data[0]:02X}"] + sound_data_text.word_lines(data[1:], names)
    if kind == "effect record":
        return [f"kind u8 0x{data[0]:02X}", f"priority u8 0x{data[1]:02X}"] + \
            sound_data_text.word_lines(data[2:], names)
    if kind in ("u16", "code addresses"):
        return sound_data_text.word_lines(data, names if target in POINTED else None)
    return sound_data_text.byte_lines(data)


def extract(image, out):
    """The folder's files; (the pieces, the tracks)"""
    program, described, walk = load(image)
    pieces = pieces_of(image, program, described, walk)
    names = sound_data_text.Names({first: (stop, name) for name, _, first, stop in pieces}, {})
    context = (names, struct_fields(), walk)
    sections = []
    for name, kind, first, stop in pieces:
        target = described.tables.get(first, (None, None, None, None))[3]
        family = family_of(kind, name, target)
        lines = [] if family == MUSIC else lines_of(image, kind, first, stop, target, context)
        sections.append((family, name, kind, first, stop - first, lines))
    sound_data_text.write(out, sections, {MUSIC: f"{MUSIC}/, the songs' MIDI files (tools/sound_music.py)"})
    files = sound_music.write(image, pieces, Path(out) / MUSIC)
    return len(pieces), sum(1 for _, kind, _, _ in pieces if kind in TRACKS), files


def check(image, out):
    """What does not come back the same as the ROM set's sound program from the folder: [problem]"""
    pieces = sound_data_text.read(out, {}, elsewhere={MUSIC})
    problems = music_pieces(Path(out), pieces)
    code = code_bytes(sound_coverage.analysis.load_program(image, sound_coverage.SYMBOLS))
    wanted, first = [], None
    for address in range(len(image) + 1):
        free = address < len(image) and address not in code
        if free and first is None:
            first = address
        elif not free and first is not None:
            wanted.append((first, address))
            first = None
    return problems + sound_data_text.compare(image, pieces, wanted)


def music_pieces(out, pieces):
    """The music's pieces from the MIDI files of 'out'/MUSIC into 'pieces' ({name: (place, bytes)}, the text's),
    with the table they need from the text's (octave_steps): [problem]"""
    layout = sound_data_text.layout(out)
    music = {name: (place, length) for name, (place, length, family) in layout.items() if family == MUSIC}
    names = PlaceNames({place: (place + length, name) for name, (place, length, _) in layout.items()})
    if OCTAVE_STEPS not in pieces:
        return [f"the music: no {OCTAVE_STEPS} in the text's pieces"]
    try:
        rebuilt = sound_music.read(out / MUSIC, names, pieces[OCTAVE_STEPS][1])
    except MusicError as error:
        return [f"the music ({out / MUSIC}): {error}"]
    problems = []
    for name, (place, length) in music.items():
        missing = [at for at in range(place, place + length) if at not in rebuilt.bytes]
        if missing:
            problems.append(f"the music: no MIDI file gives {names.name(missing[0])} ({len(missing)} bytes of {name})")
            continue
        pieces[name] = (place, bytes(rebuilt.bytes[at][0] for at in range(place, place + length)))
    inside = {at for place, length in music.values() for at in range(place, place + length)}
    outside = sorted(set(rebuilt.bytes) - inside)
    if outside:
        problems.append(f"the music: the MIDI files give {len(outside)} bytes outside it, the first at "
                        f"{outside[0]:04X} ({rebuilt.bytes[outside[0]][1]})")
    return problems


def main():
    arguments = sys.argv[1:]
    checking = "--check" in arguments
    if checking:
        arguments.remove("--check")
    out = OUT
    if "--out" in arguments:
        position = arguments.index("--out")
        out = Path(arguments[position + 1])
        del arguments[position:position + 2]
    source = Path(arguments[0]) if arguments else ROOT / "rom"
    image = game_profile.rom.build_sound(game_profile.rom.load_set(source))
    if checking:
        problems = check(image, out)
        for problem in problems:
            print(problem)
        if problems:
            return 1
        print(f"the sound program's data ({out}): the same as the ROM set's, byte for byte")
        return 0
    pieces, tracks, files = extract(image, out)
    print(f"{out}: {pieces} pieces, {tracks} of them tracks; the music in {files} MIDI files")
    return 0


if __name__ == "__main__":
    sys.exit(main())
