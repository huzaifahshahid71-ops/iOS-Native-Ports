"""Scene localisation table (`.LOC`): the tree of interface text, names, briefings and subtitles.

`ZEngineDataBase::AllocSequence` hands the member to `ResourceCollection::LoadFile`
(src/engine/enginedata/locale.cpp), which keeps the file as one buffer. Keys are paths
such as `AllLevels/Interface/Buttons/Yes`; `Lookup` walks one node per path segment with
a binary search (`strncasecmp`), `GetElementText`/`GetNumElements` enumerate a folder.
docs/internals/formats/loc.md describes the layout.

A node is a count byte, count-1 little-endian offsets of elements 1.. relative to the
end of the offset table, then the elements. An element is its name, a NUL, a mask byte
and the payload: a child node for a folder (mask 0x10), otherwise the strings and words
the mask names. `parse` builds the tree, `write` lays it out again and derives every
offset, so a round trip checks the layout rule.

    python -I tools/port/scene/loc.py roundtrip build/scene-corpus
    python -I tools/port/scene/loc.py dump FILE.LOC [PREFIX]
    python -I tools/port/scene/loc.py selftest FILE.LOC
"""
import glob
import os
import struct
import sys
from dataclasses import dataclass, field

_HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.dirname(_HERE))))

from tools.port.scene.binary import Reader, Writer  # noqa: E402

# Mask bits. Resource::GetText reads TEXT, GetSoundResourceId skips TEXT and TEXT2 and
# reads SOUND, LookupElement/GetNumElements require FOLDER. EXTRA is not read by the engine.
MASK_TEXT = 0x01
MASK_TEXT2 = 0x02
MASK_EXTRA = 0x08
MASK_FOLDER = 0x10
MASK_SOUND = 0x20
ENCODING = "utf-8"   # every string on the disc decodes as UTF-8 (see docs/internals/formats/loc.md)


def _decode(raw):
    return raw.decode(ENCODING, "surrogateescape")


def _encode(text):
    return text.encode(ENCODING, "surrogateescape")


@dataclass
class Element:
    name: str
    mask: int
    children: list = None      # folder: list of Element
    text: str = None           # MASK_TEXT
    text2: str = None          # MASK_TEXT2
    sound: int = None          # MASK_SOUND: u32, the sound resource id (Resource::GetSoundResourceId)
    extra: bytes = b""         # what follows: the MASK_EXTRA word when present

    def find(self, name):
        for child in self.children or ():
            if not isinstance(child, Alias) and child.name.lower() == name.lower():
                return child
        return None


@dataclass
class Alias:
    """A node entry whose offset repeats an earlier entry's (a key listed twice)."""
    target: "Element"

    @property
    def name(self):
        return self.target.name

    children = None


def _parse_node(data, pos, limit):
    count = data[pos]
    if count == 0:
        if pos + 1 != limit:
            raise ValueError(f"empty node at {pos:#x} does not end at {limit:#x}")
        return []
    offsets = [0] + list(struct.unpack_from(f"<{count - 1}I", data, pos + 1))
    base = pos + 1 + 4 * (count - 1)
    elements = []
    seen = {}
    for i in range(count):
        if offsets[i] in seen:
            # A repeated key: the packer points both entries at one body.
            elements.append(Alias(elements[seen[offsets[i]]]))
            continue
        if i and offsets[i] < offsets[i - 1]:
            raise ValueError(f"node {pos:#x}: element {i} lies before element {i - 1}")
        seen[offsets[i]] = i
        start = base + offsets[i]
        later = [o for o in offsets[i + 1:] if o != offsets[i]]
        end = base + later[0] if later else limit
        if not start < end <= limit:
            raise ValueError(f"element {i} of node {pos:#x} spans {start:#x}..{end:#x}")
        nul = data.index(b"\0", start)
        name = _decode(data[start:nul])
        mask = data[nul + 1]
        p = nul + 2
        element = Element(name, mask)
        if mask & MASK_FOLDER:
            if mask != MASK_FOLDER:
                raise ValueError(f"folder {name} has mask {mask:#x}")
            element.children = _parse_node(data, p, end)
        else:
            if mask & MASK_TEXT:
                q = data.index(b"\0", p)
                element.text = _decode(data[p:q])
                p = q + 1
            if mask & MASK_TEXT2:
                q = data.index(b"\0", p)
                element.text2 = _decode(data[p:q])
                p = q + 1
            if mask & MASK_SOUND:
                element.sound = struct.unpack_from("<I", data, p)[0]
                p += 4
            if p > end:
                raise ValueError(f"element {name} runs past {end:#x}")
            element.extra = data[p:end]
        elements.append(element)
    return elements


def parse(data):
    """The root folder (an Element named '' whose children are the top-level entries)."""
    return Element("", MASK_FOLDER, _parse_node(data, 0, len(data)))


def _write_element(element):
    out = bytearray(_encode(element.name) + b"\0" + bytes((element.mask,)))
    if element.mask & MASK_FOLDER:
        out += _write_node(element.children)
        return bytes(out)
    if element.mask & MASK_TEXT:
        out += _encode(element.text) + b"\0"
    if element.mask & MASK_TEXT2:
        out += _encode(element.text2) + b"\0"
    if element.mask & MASK_SOUND:
        out += struct.pack("<I", element.sound)
    out += element.extra
    return bytes(out)


def _write_node(elements):
    if len(elements) > 255:
        raise ValueError("a node holds at most 255 elements (count is one byte)")
    if not elements:
        return b"\0"
    bodies = []
    offsets = []
    position = 0
    for element in elements:
        if isinstance(element, Alias):
            offsets.append(offsets[next(j for j, e in enumerate(elements) if e is element.target)])
            continue
        offsets.append(position)
        body = _write_element(element)
        bodies.append(body)
        position += len(body)
    return bytes((len(elements),)) + struct.pack(f"<{len(offsets) - 1}I", *offsets[1:]) + b"".join(bodies)


def write(root):
    return _write_node(root.children)


# ---------------------------------------------------------------------------
# Editing

def _sort_key(name):
    # Lookup's binary search compares with strncasecmp over the key segment's length.
    return _encode(name).lower()


def lookup(root, key):
    node = root
    for part in [p for p in key.split("/") if p]:
        if node is None or node.children is None:
            return None
        node = node.find(part)
    return node


def set_text(root, key, text, sound=None):
    """Adds or replaces the string at a path, creating folders on the way, kept sorted.

    sound is the u32 Resource::GetSoundResourceId returns: the packed index (byte offset)
    of a Sound record in the same scene's .SND, for a subtitle's voice line. Leave it
    None for plain text. New strings follow the disc's usual shapes: mask 0x09 with a
    zero trailing word, or mask 0x29 with the sound id repeated in the trailing word.
    """
    parts = [p for p in key.split("/") if p]
    node = root
    for part in parts[:-1]:
        child = node.find(part)
        if child is None:
            child = Element(part, MASK_FOLDER, [])
            _insert(node, child)
        elif child.children is None:
            raise ValueError(f"{part} is a string, not a folder")
        node = child
    leaf = node.find(parts[-1])
    mask = MASK_TEXT | MASK_EXTRA | (MASK_SOUND if sound is not None else 0)
    extra = struct.pack("<I", sound or 0)
    if leaf is None:
        _insert(node, Element(parts[-1], mask, None, text, None, sound, extra))
    else:
        if leaf.children is not None:
            raise ValueError(f"{key} is a folder")
        leaf.mask = (leaf.mask & MASK_TEXT2) | mask
        leaf.text = text
        leaf.sound = sound
        leaf.extra = extra
    return root


def _insert(folder, element):
    folder.children.append(element)
    folder.children.sort(key=lambda e: _sort_key(e.name))


def _parent(root, key):
    parts = [p for p in key.split("/") if p]
    folder = lookup(root, "/".join(parts[:-1])) if len(parts) > 1 else root
    if folder is None or folder.children is None:
        raise KeyError(f"no folder for {key}")
    return folder, parts[-1]


def remove(root, key):
    """Removes the string or folder at a path (and any alias of it); False if absent."""
    folder, name = _parent(root, key)
    target = folder.find(name)
    if target is None:
        return False
    folder.children = [c for c in folder.children
                       if c is not target and not (isinstance(c, Alias) and c.target is target)]
    return True


def copy_folder(root, source, dest):
    """Copies a folder (deep, without its aliases: a repeated key) to a new path, replacing
    what is there."""
    import copy as _copy
    element = lookup(root, source)
    if element is None or element.children is None:
        raise KeyError(f"no folder {source}")

    def clone(e, name=None):
        out = _copy.copy(e)
        if name is not None:
            out.name = name
        if e.children is not None:
            out.children = [clone(c) for c in e.children if not isinstance(c, Alias)]
        return out
    remove(root, dest)
    folder, name = _parent(root, dest)
    _insert(folder, clone(element, name))
    return root


def is_sorted(elements):
    keys = [_sort_key(e.name) for e in elements]
    return keys == sorted(keys)


def walk(element, prefix=""):
    for child in element.children or ():
        if isinstance(child, Alias):
            continue
        path = f"{prefix}/{child.name}" if prefix else child.name
        yield path, child
        if child.children is not None:
            yield from walk(child, path)


# A reader that follows locale.cpp step by step, used to check written files.
def engine_lookup(data, key):
    """Resource data pointer offset (the mask byte) as ResourceCollection::Lookup finds it."""
    pos = 0
    parts = [p for p in key.split("/") if p]
    for index, part in enumerate(parts):
        seg = _encode(part).lower()
        count = data[pos]
        base = pos + count * 4 - 3
        first, length = 0, count

        def at(i):
            if i == 0:
                return base
            return base + struct.unpack_from("<I", data, pos + 1 + 4 * (i - 1))[0]
        while length > 0:
            half = length >> 1
            middle = first + half
            if data[at(middle):at(middle) + len(seg)].lower() < seg:
                first = middle + 1
                length = length - half - 1
            else:
                length = half
        if first >= count:
            return None
        offset = at(first)
        if data[offset:offset + len(seg)].lower() != seg:
            return None
        pos = offset + len(seg) + 2
        if index == len(parts) - 1:
            return pos - 1
    return None


def engine_text(data, key):
    p = engine_lookup(data, key)
    if p is None:
        return None
    if not data[p] & MASK_TEXT:
        return ""
    return _decode(data[p + 1:data.index(b"\0", p + 1)])


# ---------------------------------------------------------------------------
# Command line

def corpus_files(corpus):
    return sorted(glob.glob(os.path.join(corpus, "**", "*.LOC"), recursive=True))


def first_difference(a, b):
    for i in range(min(len(a), len(b))):
        if a[i] != b[i]:
            return i
    return min(len(a), len(b))


def cmd_roundtrip(corpus):
    files = corpus_files(corpus)
    same = 0
    for path in files:
        data = open(path, "rb").read()
        try:
            out = write(parse(data))
        except Exception as exc:
            print(f"FAIL {path}: {exc}")
            continue
        if out == data:
            same += 1
        else:
            print(f"DIFF {path}: first difference at {first_difference(out, data):#x}")
    print(f"{same}/{len(files)} identical")
    return same == len(files)


def cmd_dump(path, prefix=""):
    root = parse(open(path, "rb").read())
    for key, element in walk(root):
        if not key.lower().startswith(prefix.lower()) or element.children is not None:
            continue
        sound = f" [sound {element.sound:#x}]" if element.sound is not None else ""
        extra = f" [extra {element.extra.hex()}]" if element.extra else ""
        print(f"{key} = {element.text!r}{sound}{extra}")


def selftest(path):
    data = open(path, "rb").read()
    root = parse(data)
    keys = [(k, e) for k, e in walk(root) if e.children is None and e.text is not None]
    set_text(root, "MyLevel/Briefing/Title", "The Lighthouse")
    set_text(root, "MyLevel/Briefing/Text", "Eliminate the keeper.\nLeave no trace.")
    set_text(root, "MyLevel/Names/Target", "Victor Gräf")
    set_text(root, "AllLevels/Interface/Buttons/ZZNew", "A new button")
    set_text(root, "AllLevels/Interface/Buttons/aaNew", "Another, sorted first", sound=0x1234)
    first = keys[0]
    set_text(root, first[0], "Replaced text")
    out = write(root)
    again = parse(out)
    assert write(again) == out
    checks = {"MyLevel/Briefing/Title": "The Lighthouse", "MyLevel/Briefing/Text": "Eliminate the keeper.\nLeave no trace.",
              "mylevel/names/TARGET": "Victor Gräf", "AllLevels/Interface/Buttons/ZZNew": "A new button",
              "AllLevels/Interface/Buttons/aaNew": "Another, sorted first", first[0]: "Replaced text"}
    for key, want in checks.items():
        assert engine_text(out, key) == want, (key, engine_text(out, key))
    # every old string still found by the engine's lookup
    for key, element in keys[1:]:
        assert engine_text(out, key) == element.text, key
    ok_sorted = all(is_sorted(e.children) for _, e in walk(again) if e.children is not None)
    print(f"{len(keys)} existing strings and 6 new or changed ones read back through the engine's lookup;"
          f" folders sorted: {ok_sorted}; {len(out) - len(data):+d} bytes")
    return True


def main(argv):
    if len(argv) >= 2 and argv[0] == "roundtrip":
        return 0 if cmd_roundtrip(argv[1]) else 1
    if len(argv) >= 2 and argv[0] == "dump":
        cmd_dump(argv[1], argv[2] if len(argv) > 2 else "")
        return 0
    if len(argv) >= 2 and argv[0] == "selftest":
        return 0 if selftest(argv[1]) else 1
    print(__doc__)
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
