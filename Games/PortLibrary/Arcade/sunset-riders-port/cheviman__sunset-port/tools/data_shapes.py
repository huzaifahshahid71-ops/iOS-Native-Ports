"""
Name:        data_shapes.py
Description: Sunset Riders' 68000 data kinds' formats: a stream a command a line, as tools/data_walk.py reads them
Version:     0.2.0
Created:     27-11-2026
Modified:    27-11-2026
Author:      Sebastian Toyos

tools/data_assets.py writes a piece of these kinds a command a line: SHAPES[kind](data, follows) splits the piece's
bytes into commands, [(label, [type, ...])], the types u8, s8, u16, s16, u32, ref (a long that is the address of a
piece or a function) and ("text", N) (N bytes as a text), each command's bytes its types' sizes, all of them the
piece's, in order ('follows': (kind, length) of the piece that ends where this one starts, or None); and lines()
says them in tools/core/data_text.py's items: "call_frame u8 0x00 0x20 ref func_013668 u16 0x0102 u8 0x04 0x12". A
piece's bytes that do not follow its kind's grammar stop the split with NotThis(offset, why): the piece is written
as bytes, and data_assets counts it. The grammars are the readers' in tools/data_walk.py; a piece may hold several
streams one after another (a stream another jumps into is one span), so the split goes on after an end to the
piece's last byte.

The tile maps (00C506 unpacks them) are written as what they give, their cells a row a line: tile_map_lines, and
tile_map_bytes (PACKERS, for data_text's read) packs them back by the game's packer's rule (pack_tile_map). The
areas' maps and map chunks, stored in chunks of 8 by 8 entries, are written as rows along the scroll, each the
entries across it (map_lines, and map_bytes puts them back); the metatiles and the pictures' tiles a 16 words a
line, the fonts a character a line (font: its size by the font table).
"""
import data_text
from data_walk import (BOOT_TEXT, CHILD_STEP, CHOICE_HANDLER, CYCLE_STEP, FADE_ENTRY, HANDLERS,
                       HANDLERS_WITHOUT_ARGUMENTS, PALETTES_BY_BIT, POSE_ENTRY, SPAWN_HEADER, SPRITE_STEP)

SIZES = {"u8": 1, "s8": 1, "u16": 2, "s16": 2, "u32": 4, "ref": 4}
POSE_INLINE_TYPES = ["u8", "u8", "u16", "u8", "u8", "u8", "u8", "u32"]  # POSE_INLINE's 1, 1, 2, 1, 1, 2 (two bytes), 4


class NotThis(Exception):
    """The bytes at 'offset' do not follow the kind's grammar"""

    def __init__(self, offset, why):
        super().__init__(f"+{offset:X}: {why}")
        self.offset = offset


def need(data, at, count, what):
    """NotThis unless 'count' bytes from 'at' are in the piece"""
    if at + count > len(data):
        raise NotThis(at, f"{what}: {count} bytes, {len(data) - at} left")


def r8(data, at):
    need(data, at, 1, "a byte")
    return data[at]


def r16(data, at):
    need(data, at, 2, "a word")
    return data[at] << 8 | data[at + 1]


def r32(data, at):
    need(data, at, 4, "a long")
    return int.from_bytes(data[at:at + 4], "big")


def size_of(type_name):
    return type_name[1] if isinstance(type_name, tuple) else SIZES[type_name]


def lines(fmt, data, commands, names):
    """The lines of 'commands' ([(label, [type, ...])]) over 'data', or None if their bytes are not data's"""
    out, at = [], 0
    for label, types in commands:
        items, kind = [label], None
        for type_name in types:
            size = size_of(type_name)
            if at + size > len(data):
                return None
            if isinstance(type_name, tuple):
                items += ["text", fmt.text_item(data[at:at + size])]
                at += size
                kind = None
                continue
            value = int.from_bytes(data[at:at + size], fmt.order, signed=data_text.TYPES.get(type_name, (0, False))[1])
            at += size
            if type_name == "ref":
                target = names.name(value)
                if target is not None:
                    items += ["ref", target]
                    kind = None
                    continue
                type_name = "u32"
            if type_name != kind:
                items.append(type_name)
                kind = type_name
            items.append(fmt.value_text(type_name, value))
        out.append(" ".join(items))
    return out if at == len(data) else None


def animation(data, follows):
    """(animation) a stream's address a part, or a negative word for a part with none"""
    commands, at = [], 0
    while at < len(data):
        if r16(data, at) & 0x8000:
            commands.append(("none", ["u16"]))
            at += 2
        else:
            need(data, at, 4, "a stream's address")
            commands.append(("stream", ["ref"]))
            at += 4
    return commands


def animation_stream(data, follows):
    """(read_stream) a delay and a pose; or 0 and a command whose bits say its parts: restart (bit 3: a word, the
    animation the object starts over with, and nothing more), set (bit 4: a word, two bytes and a word, then two
    bytes for each of bits 7 and 6 of the word's low byte and a word if either), call (bit 5: a handler and its
    arguments, HANDLERS) or choose (CHOICE_HANDLER and its table: nothing more), goto (bit 6: the address the
    stream goes on from), else frame (a delay and a pose); hold (bit 7) as the label's first word"""
    commands, at = [], 0
    while at < len(data):
        delay, bits = r8(data, at), r8(data, at + 1)
        if delay:
            commands.append(("pose", ["u8", "u8"]))
            at += 2
            continue
        parts, types, where = [], ["u8", "u8"], at + 2
        if bits & 0x08:
            parts.append("restart")
            types.append("u16")
        else:
            if bits & 0x10:
                low = r8(data, where + 1)
                more = ["u8", "u8"] * (bool(low & 0x80) + bool(low & 0x40)) + ["u16"] * bool(low & 0xC0)
                parts.append("set")
                types += ["u16", "u8", "u8", "u16"] + more
                where += 6 + sum(SIZES[type_name] for type_name in more)
            if bits & 0x20:
                handler = r32(data, where) & 0xFFFFFF
                if handler == CHOICE_HANDLER:
                    parts.append("choose")
                    types += ["ref", "ref"]
                elif handler in HANDLERS or handler in HANDLERS_WITHOUT_ARGUMENTS:
                    arguments = {0: [], 2: ["u16"], 6: ["u16", "ref"]}.get(HANDLERS.get(handler, 0))
                    if arguments is None:
                        raise NotThis(where, f"handler {handler:06X}: {HANDLERS[handler]} bytes of arguments")
                    parts.append("call")
                    types += ["ref"] + arguments
                else:
                    raise NotThis(where, f"no handler {handler:06X}")
            if "choose" not in parts:
                parts.append("goto" if bits & 0x40 else "frame")
                types += ["ref"] if bits & 0x40 else ["u8", "u8"]
        size = sum(SIZES[type_name] for type_name in types)
        need(data, at, size, "a command")
        commands.append((("hold_" if bits & 0x80 else "") + "_".join(parts), types))
        at += size
    return commands


def pose(data, follows):
    """(walk_pose) a count and a byte, then its arrays' addresses, or the count's negation of entries inline"""
    commands, at = [], 0
    while at < len(data):
        count = r8(data, at)
        need(data, at, 2, "a pose's count")
        commands.append(("count", ["u8", "u8"]))
        at += 2
        if count & 0x80:
            for _ in range(-count & 0xFF):
                need(data, at, 12, "an entry")
                commands.append(("entry", POSE_INLINE_TYPES))
                at += 12
        else:
            for _ in POSE_ENTRY:
                need(data, at, 4, "an array's address")
                commands.append(("array", ["ref"]))
                at += 4
    return commands


def object_script(data, follows):
    """(object_script) flags and a delay, then the address it goes on from (bit 6), a sound's word (bit 5), and the
    frame's number unless it ends (bit 7)"""
    commands, at = [], 0
    while at < len(data):
        flags = r8(data, at)
        need(data, at, 2, "flags and a delay")
        at += 2
        if flags & 0x40:
            need(data, at, 4, "an address")
            commands.append(("goto", ["u8", "u8", "ref"]))
            at += 4
            continue
        types = ["u8", "u8"]
        if flags & 0x20:
            need(data, at, 2, "a sound's word")
            types.append("u16")
            at += 2
        sound = "sound_" if flags & 0x20 else ""
        if flags & 0x80:
            commands.append((sound + "end", types))
        else:
            need(data, at, 2, "a frame's number")
            commands.append((sound + "frame", types + ["u16"]))
            at += 2
    return commands


def player_script(data, follows):
    """(player_script) two words, the animation and a delay with flags: the address of the next step follows when
    bit 6 of the second's low byte is set, a 0 delay or bit 7 holds"""
    commands, at = [], 0
    while at < len(data):
        flags = r8(data, at + 3)
        if flags & 0x40:
            need(data, at, 8, "a step and an address")
            commands.append(("goto", ["u16", "u16", "ref"]))
            at += 8
        else:
            commands.append(("hold" if not flags or flags & 0x80 else "step", ["u16", "u16"]))
            at += 4
    return commands


def sprite_stream(data, follows):
    """(sprite_stream) FF the end, 80 a jump to the long after the two bytes, else a step of 8 bytes"""
    commands, at = [], 0
    while at < len(data):
        command = r8(data, at)
        if command == 0xFF:
            need(data, at, 2, "the end")
            commands.append(("end", ["u8", "u8"]))
            at += 2
        elif command == 0x80:
            need(data, at, 6, "a jump")
            commands.append(("goto", ["u8", "u8", "ref"]))
            at += 6
        else:
            need(data, at, SPRITE_STEP, "a step")
            commands.append(("step", ["u8", "u8", "u16", "u16", "u16"]))
            at += SPRITE_STEP
    return commands


def spawn_script(data, follows):
    """(spawn_script) a 0 word, or a header (flags, the steps' count, the first wait) and its steps a wait apart, a
    kind, a type and a place each, or a kind, 0 and a handler's number"""
    commands, at = [], 0
    while at < len(data):
        if r16(data, at) == 0:
            commands.append(("none", ["u16"]))
            at += 2
            continue
        count = r8(data, at + 3)
        need(data, at, SPAWN_HEADER, "a header")
        if count == 0:
            raise NotThis(at, "a header with no steps")
        commands.append(("header", ["u8", "u8", "u16", "u8"]))
        at += SPAWN_HEADER
        for number in range(count):
            if r8(data, at + 1) == 0:
                need(data, at, 3, "a handler's step")
                commands.append(("handler", ["u8", "u8", "u8"]))
                at += 3
            else:
                need(data, at, 5, "a spawn")
                commands.append(("spawn", ["u8", "u8", "u8", "u8", "u8"]))
                at += 5
            if number < count - 1:
                need(data, at, 1, "a wait")
                commands.append(("wait", ["u8"]))
                at += 1
    return commands


def child_script(data, follows):
    """(child_script) the end (bit 7, 2 bytes), a jump (bit 6, 6), or a step: flags, a wait, a kind, a type, a word
    and the child's offsets"""
    commands, at = [], 0
    while at < len(data):
        flags = r8(data, at)
        if flags & 0x80:
            need(data, at, 2, "the end")
            commands.append(("end", ["u8", "u8"]))
            at += 2
        elif flags & 0x40:
            need(data, at, 6, "a jump")
            commands.append(("goto", ["u8", "u8", "ref"]))
            at += 6
        else:
            need(data, at, CHILD_STEP, "a step")
            commands.append(("step", ["u8", "u8", "u8", "s8", "u16", "s8", "s8"]))
            at += CHILD_STEP
    return commands


def picture_script(data, follows):
    """(picture_script) the base, the long before the steps; a step a word, its sound's word (bit 13), a routine
    (bit 12, not in the first step) and the picture's offset from the base, or the end (bit 15; the first step's
    a jump) or a jump (bit 14) by an offset. The walk claims a base, 4 bytes, right before its first steps; a piece
    of steps of 4 bytes that follows no base would be taken for one (the ROM's 11 pieces of 4 bytes are all bases)"""
    if len(data) == 4 and follows != ("picture script", 4):
        return [("base", ["ref"])]
    commands, at, first = [], 0, follows == ("picture script", 4)
    while at < len(data):
        word = r16(data, at)
        if not first and word & 0x8000:
            commands.append(("end", ["u16"]))
            at += 2
        elif word & 0x8000 or not first and word & 0x4000:
            need(data, at, 4, "a jump")
            commands.append(("goto", ["u16", "s16"]))
            at += 4
        else:
            parts, types = [], ["u16"]
            if word & 0x2000:
                parts.append("sound")
                types.append("u16")
            if word & 0x1000 and not first:
                parts.append("call")
                types.append("ref")
            types.append("s16")
            size = sum(SIZES[type_name] for type_name in types)
            need(data, at, size, "a picture's step")
            commands.append(("_".join(parts + ["picture"]), types))
            at += size
        first = False
    return commands


def colour_cycle(data, follows):
    """(cycles, cycle_steps) a cycle's first word, a piece of its own; or its steps: a jump (bit 6), the end or a
    hold (bits 7, 5), else flags, a delay and a colour, the last one turning it around (bit 4)"""
    if len(data) == 2 and not data[0] & 0xA0:
        return [("colour", ["u16"])]
    commands, at = [], 0
    while at < len(data):
        flags = r8(data, at)
        if flags & 0x40:
            need(data, at, 6, "a jump")
            commands.append(("goto", ["u8", "u8", "ref"]))
            at += 6
        elif flags & 0xA0:
            need(data, at, 2, "the end")
            commands.append(("end", ["u8", "u8"]))
            at += 2
        else:
            need(data, at, CYCLE_STEP, "a step")
            commands.append(("turn" if flags & 0x10 else "step", ["u8", "u8", "u16"]))
            at += CYCLE_STEP
    return commands


def colour_cycles(data, follows):
    """(cycles) a count and the cycles' addresses"""
    commands, at = [], 0
    while at < len(data):
        count = r16(data, at)
        commands.append(("count", ["u16"]))
        at += 2
        for _ in range(count):
            need(data, at, 4, "a cycle's address")
            commands.append(("cycle", ["ref"]))
            at += 4
    return commands


def palette_record(data, follows):
    """(palette_record) a word of bits and a list's address for each of bits 0-3; a record of the table's fixed
    size may end before its addresses do (the rest)"""
    commands, at = [], 0
    while at < len(data):
        bits = r16(data, at)
        commands.append(("bits", ["u16"]))
        at += 2
        for bit in range(len(PALETTES_BY_BIT)):
            if bits & 1 << bit:
                if at + 4 > len(data):
                    if at < len(data):
                        commands.append(("rest", ["u8"] * (len(data) - at)))
                    return commands
                commands.append(("palettes", ["ref"]))
                at += 4
    return commands


def fade(data, follows):
    """(fade) a count, then if any a word and the count's entries, a word and a palette's address each"""
    commands, at = [], 0
    while at < len(data):
        count = r16(data, at)
        commands.append(("count", ["u16"]))
        at += 2
        if count:
            need(data, at, 2, "a word")
            commands.append(("word", ["u16"]))
            at += 2
            for _ in range(count):
                need(data, at, FADE_ENTRY, "an entry")
                commands.append(("entry", ["u16", "ref"]))
                at += FADE_ENTRY
    return commands


def word_map(data, follows):
    """(word_map) pairs of bytes a row, a value and 00-FD a cell, FE ends a row, FF the map"""
    commands, at, row = [], 0, []
    while at < len(data):
        mark = r8(data, at + 1)
        row.append("u16")
        at += 2
        if mark >= 0xFE:
            commands.append(("row" if mark == 0xFE else "last", row))
            row = []
    if row:
        raise NotThis(at, "the last row has no FE or FF")
    return commands


TILE_MAP_HEAD = 6                       # the destination long, the columns and rows bytes (0: 256)


def tile_map_cells(data):
    """(00C506) a tile map's (destination, columns, rows, cells: columns * rows words, overrun: its last words
    command counts one cell more than the map holds, the packer having read past its end) from its commands: 1 COUNT
    WORD a fill, 4 BYTE the high byte of what follows, 5 FIRST COUNT the low bytes counting up from FIRST, 2 COUNT
    BYTES the low bytes, 3 COUNT WORDS (a count 0 is 256); NotThis where the bytes are not those commands to the
    map's last cell and no further"""
    columns, rows = r8(data, 4) or 256, r8(data, 5) or 256
    total, at, high, cells, overrun = columns * rows, TILE_MAP_HEAD, None, [], False
    while len(cells) < total:
        command = r8(data, at)
        if command == 4:
            high = r8(data, at + 1)
            at += 2
            continue
        if command not in (1, 2, 3, 5) or command in (2, 5) and high is None:
            raise NotThis(at, f"command {command:02X}")
        count = r8(data, at + (2 if command == 5 else 1)) or 256
        if command == 1:
            words = [r16(data, at + 2)] * count
            at += 4
        elif command == 5:
            words = [high << 8 | (data[at + 1] + step) & 0xFF for step in range(count)]
            at += 3
        else:
            size = 1 if command == 2 else 2
            given = min(count, total - len(cells))
            if count != given and not (command == 3 and count == given + 1):
                raise NotThis(at, f"{count} cells, {total - len(cells)} left")
            overrun = count != given
            need(data, at + 2, size * given, "the cells")
            words = [high << 8 | data[at + 2 + step] if size == 1 else r16(data, at + 2 + 2 * step)
                     for step in range(given)]
            at += 2 + size * given
        if len(cells) + len(words) > total:
            raise NotThis(at, "past the map's last cell")
        cells += words
    if at != len(data):
        raise NotThis(at, "bytes after the map's last cell")
    return r32(data, 0), columns, rows, cells, overrun


def tile_map_runs(cells, at):
    """What starts at cells[at]: equal cells, cells counting up under its high byte, cells under its high byte, and
    cells whose low bytes count up whatever their high bytes; a count does not go from FF to 00"""
    word, end = cells[at], len(cells)
    runs = []
    for same in (lambda step, other: other == word,
                 lambda step, other: other >> 8 == word >> 8 and other & 0xFF == (word & 0xFF) + step,
                 lambda step, other: other >> 8 == word >> 8,
                 lambda step, other: other & 0xFF == (word & 0xFF) + step):
        step = 1
        while at + step < end and same(step, cells[at + step]):
            step += 1
        runs.append(step)
    return runs


def pack_tile_map(destination, columns, rows, cells, overrun=False):
    """The bytes of a tile map as the game's packer made them (35 maps of 35): at each cell, by what starts there
    (tile_map_runs), 2 equal cells or more a fill (255 at most), 2 counting a count, 2 under one high byte bytes, and
    what goes on while no run of 3 starts (equal, or low bytes counting even under another high byte), else words,
    to the next cell that would not start words; 'overrun': the last words command counts a cell more"""
    out = bytearray(destination.to_bytes(4, "big") + bytes([columns & 0xFF, rows & 0xFF]))
    at, total = 0, len(cells)
    while at < total:
        equal, counting, under, _ = tile_map_runs(cells, at)
        high, low = cells[at] >> 8, cells[at] & 0xFF
        if equal >= 2:
            count = min(equal, 255)
            out += bytes([1, count, high, low])
        elif counting >= 2:
            count = min(counting, 255)
            out += bytes([4, high, 5, low, count])
        elif under >= 2:
            count = 1
            while at + count < total and cells[at + count] >> 8 == high:
                equal, _, _, lows = tile_map_runs(cells, at + count)
                if equal >= 3 or lows >= 3:
                    break
                count += 1
            out += bytes([4, high, 2, count]) + bytes(word & 0xFF for word in cells[at:at + count])
        else:
            count = 1
            while at + count < total and tile_map_runs(cells, at + count)[:3] == [1, 1, 1]:
                count += 1
            out += bytes([3, (count + (overrun and at + count == total)) & 0xFF])
            out += b"".join(word.to_bytes(2, "big") for word in cells[at:at + count])
        at += count
    return bytes(out)


def tile_map_lines(fmt, data):
    """A tile map's lines: its destination, columns and rows, its cells a row a line, and overrun if it has one;
    NotThis if the packer would not give its bytes back"""
    destination, columns, rows, cells, overrun = tile_map_cells(data)
    if pack_tile_map(destination, columns, rows, cells, overrun) != data:
        raise NotThis(0, "the packer gives other bytes")
    out = [f"destination u32 0x{destination:08X}", f"columns u8 0x{data[4]:02X}", f"rows u8 0x{data[5]:02X}"]
    for first in range(0, len(cells), columns):
        out.append("row u16 " + " ".join(fmt.value_text("u16", word) for word in cells[first:first + columns]))
    if overrun:
        out.append("overrun  # the last words command counts a cell more than the map has: the packer read past it")
    return out


def tile_map_bytes(data, lines, where):
    """(data_text's packer of the tile maps) the bytes of a tile map from what its lines give, the destination,
    columns, rows and cells, and whether one says overrun (a map with no rows: what its lines give)"""
    if not any(line.split("#", 1)[0].split()[:1] == ["row"] for line in lines):
        return data                 # written as bytes
    columns, rows = (data[4] or 256, data[5] or 256) if len(data) >= TILE_MAP_HEAD else (0, 0)
    if len(data) != TILE_MAP_HEAD + 2 * columns * rows:
        raise SystemExit(f"{where}: {(len(data) - TILE_MAP_HEAD) // 2} cells, want {columns} x {rows}")
    cells = [data[at] << 8 | data[at + 1] for at in range(TILE_MAP_HEAD, len(data), 2)]
    overrun = any(line.split("#", 1)[0].split() == ["overrun"] for line in lines)
    return pack_tile_map(int.from_bytes(data[:4], "big"), columns, rows, cells, overrun)


def step(data, follows):
    """(step, unused step) a step a list names: its handler (013022 "movea.l (A2)+, A6", 013024 "jsr (A6)") and the
    bytes the handler reads from A2 after it, as many as it takes (each handler its own)"""
    if len(data) < 4:
        raise NotThis(0, f"{len(data)} bytes, no handler")
    return [("handler", ["ref"])] + ([("arguments", ["u8"] * (len(data) - 4))] if len(data) > 4 else [])


def step_list(data, follows):
    """(step list) the base of its steps' records, then a word a step: its record's offset from the base (013016
    "move.w ($4,A6,D7.w), D7" by the object's +71)"""
    if len(data) < 4 or len(data) % 2:
        raise NotThis(0, f"{len(data)} bytes, not a base and words")
    return [("base", ["ref"])] + ([("offsets", ["u16"] * ((len(data) - 4) // 2))] if len(data) > 4 else [])


def metatiles(data, follows):
    """(metatiles) 32 bytes a metatile, an area map's entry: 16 words, 4 for each of its 4 columns (04EF20)"""
    if not data or len(data) % 32:
        raise NotThis(0, f"{len(data)} bytes, not whole metatiles of 32")
    return [("metatile", ["u16"] * 16)] * (len(data) // 32)


def tiles(data, follows):
    """(tiles) 32 bytes a picture's tile: 4 rows of 4 cells' words, which 05A682 copies a row of 8 bytes at a time"""
    if not data or len(data) % 32:
        raise NotThis(0, f"{len(data)} bytes, not whole tiles of 32")
    return [("tile", ["u16"] * 16)] * (len(data) // 32)


def font(data, size):
    """(font) 'size' bytes a character, a word a cell: 4, the cell and the one under it (009046); 8, two such
    columns (009072)"""
    if not data or len(data) % size:
        raise NotThis(0, f"{len(data)} bytes, not whole characters of {size}")
    return [("char", ["u16"] * (size // 2))] * (len(data) // size)


def map_index(row, place, across):
    """Where an area map stores its entry at 'row' along the scroll and 'place' across it: in chunks of 8 by 8
    entries, 'across' // 8 of them a row of chunks, a chunk's 8 entries along the scroll one after another
    (04F3C2 builds the map in RAM so: 04F43A-04F454)"""
    return (row // 8 * (across // 8) + place // 8) * 64 + place % 8 * 8 + row % 8


def map_lines(fmt, data, size, across):
    """An area's map (or its chunks, 8 across) of entries of 'size' bytes as rows, a line a row: the 'across' entries
    at one place along the scroll (what the engine draws as it passes it), "row u8 ..." or "row u16 ..." """
    if size not in (1, 2) or not across or across % 8 or len(data) % size \
            or not data or len(data) // size % (8 * across):
        raise NotThis(0, f"{len(data)} bytes, not whole rows of chunks of {across} entries of {size} bytes")
    entries = [int.from_bytes(data[at:at + size], "big") for at in range(0, len(data), size)]
    kind = "u8" if size == 1 else "u16"
    return [f"row {kind} " + " ".join(fmt.value_text(kind, entries[map_index(row, place, across)])
                                      for place in range(across))
            for row in range(len(entries) // across)]


def map_bytes(data, lines, where):
    """(data_text's packer of the areas' maps) the stored bytes of a map from what its rows give, row by row; its
    entries' size the rows' type and 'across' the first row's values (a map with no rows: what its lines give)"""
    rows = [line.split("#", 1)[0].split() for line in lines]
    rows = [tokens for tokens in rows if tokens[:1] == ["row"]]
    if not rows:
        return data                 # written as bytes
    if len(rows[0]) < 3 or rows[0][1] not in ("u8", "u16"):
        raise SystemExit(f"{where}: no 'row u8' or 'row u16' line")
    kind, across = rows[0][1], len(rows[0]) - 2
    size = 1 if kind == "u8" else 2
    if any(tokens[1] != kind or len(tokens) != len(rows[0]) for tokens in rows):
        raise SystemExit(f"{where}: every row is {kind} with {across} values, as the first")
    if across % 8 or len(rows) % 8 or len(data) != len(rows) * across * size:
        raise SystemExit(f"{where}: {len(rows)} rows of {across} entries, want rows of chunks of 8 by 8")
    out = bytearray(len(data))
    for number in range(len(data) // size):
        at = map_index(number // across, number % across, across) * size
        out[at:at + size] = data[number * size:number * size + size]
    return bytes(out)


def text(data, form):
    """(text) segments of the first's 'form' (data_walk's: 0 an address in the layers and a byte, 1 an address and
    two bytes, 2 the two bytes, BOOT_TEXT a word of place and one of attribute; every segment after the first is
    form 0, or BOOT_TEXT's), then the characters to a 2F (another segment follows) or a 3F (the end), with it"""
    commands, at = [], 0
    while at < len(data):
        head = {0: ["u32", "u8"], 1: ["u32", "u8", "u8"], 2: ["u8", "u8"], BOOT_TEXT: ["u16", "u16"]}[form]
        at += sum(SIZES[type_name] for type_name in head)
        stop = at
        while r8(data, stop) not in (0x2F, 0x3F):
            stop += 1
        commands.append(("segment", head + [("text", stop + 1 - at)]))
        at = stop + 1
        if data[stop] == 0x3F and at < len(data):
            raise NotThis(at, "bytes after the end")
        form = BOOT_TEXT if form == BOOT_TEXT else 0
    return commands


SHAPES = {"animation": animation, "animation stream": animation_stream, "pose": pose, "object script": object_script, "player script": player_script,
          "sprite stream": sprite_stream, "spawn script": spawn_script, "child script": child_script,
          "picture script": picture_script, "colour cycle": colour_cycle, "colour cycles": colour_cycles,
          "palette record": palette_record, "fade": fade, "word map": word_map, "metatiles": metatiles,
          "tiles": tiles, "step": step, "unused step": step, "step list": step_list}
# the kinds whose lines are not their bytes in order: data_text's read packs them
PACKERS = {"tile map": tile_map_bytes, "map": map_bytes, "map chunks": map_bytes}
