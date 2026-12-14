#!/usr/bin/env python3
"""Reader and writer for a scene's property file (`<scene>.PRP`).

A PRP is the level-file stream of the engine's packed serializer
(`ZPackedOutput`, `src/engine/serializerlib/packed_stream.cpp`): the signature
"IOPacked v0.1", a string table, the object count and a tagged token stream.
`ZEngineDataBase::CreateGeoms` (`src/engine/enginedata/enginedatabase.cpp`)
reads it as: the scene's ZDefines, one property object per geometry in the
order of the GMS packed geometry tree (each with its controllers and children),
the "SimpleRepack" flag and the end tag. docs/internals/formats/prp.md is the full
description.

    parse(data, geoms=None) -> PrpFile    geoms: scene_geoms(GMS, BUF) to name classes
    write(prp) -> bytes
    python -I tools/port/scene/prp.py dump <file.PRP> [--all] [--raw]   (--raw also lists SkipMarks)
    python -I tools/port/scene/prp.py roundtrip <dir or files...>
"""
from dataclasses import dataclass, field
from pathlib import Path
import struct
import sys
import zlib

if __package__ in (None, ""):
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    from binary import Reader, Writer
    import prp_schema
else:
    from .binary import Reader, Writer
    from . import prp_schema

SIGNATURE = b"IOPacked v0.1\0"

# ISerializerStream::EType bits and the values the level files use.
TYPE_Tags = 1
TYPE_Dictionary = 2
TYPE_StringEnums = 4
TYPE_StringTable = 8
TYPE_LevelFile = 13          # Tags | StringEnums | StringTable: every PRP on the disc
# ISerializerStream::EContent
CONTENT_LevelFile = 0

# ZPackedStream::ETag (packed_stream.h). A named tag (bit 7) is followed by a
# dictionary token; level files have no dictionary and use only unnamed tags.
TAG_Array = 1
TAG_BeginObject = 2
TAG_Reference = 3
TAG_Container = 4
TAG_Char = 5
TAG_Bool = 6
TAG_Int8 = 7
TAG_Int16 = 8
TAG_Int32 = 9
TAG_Float32 = 10
TAG_Float64 = 11
TAG_String = 12
TAG_RawData = 13
TAG_Enum = 14
TAG_Bitfield = 15
TAG_EndArray = 124
TAG_SkipMark = 125
TAG_EndObject = 126
TAG_EndOfStream = 127
TAG_FLAG_Named = 128

TAG_NAMES = {
    TAG_Array: "Array", TAG_BeginObject: "BeginObject", TAG_Reference: "Reference", TAG_Container: "Container",
    TAG_Char: "Char", TAG_Bool: "Bool", TAG_Int8: "Int8", TAG_Int16: "Int16", TAG_Int32: "Int32",
    TAG_Float32: "Float32", TAG_Float64: "Float64", TAG_String: "String", TAG_RawData: "RawData",
    TAG_Enum: "Enum", TAG_Bitfield: "Bitfield", TAG_EndArray: "EndArray", TAG_SkipMark: "SkipMark",
    TAG_EndObject: "EndObject", TAG_EndOfStream: "EndOfStream",
}

# CCOM_TYPE (src/engine/zstdlib/ccom.h) values LoadZDefines accepts.
CCOM_TYPE_INT32 = 2
CCOM_TYPE_FLOAT = 3
CCOM_TYPE_STRING = 12
CCOM_TYPE_FILE = 14
CCOM_TYPE_GEOMREF = 16
CCOM_TYPE_GEOMREFTAB = 17
CCOM_NAMES = {2: "INT32", 3: "FLOAT", 12: "STRING", 14: "FILE", 16: "GEOMREF", 17: "GEOMREFTAB"}


# ---------------------------------------------------------------- token values

@dataclass
class Scalar:
    """One tagged value: Bool/Char/Int8 (int), Int16, Int32 (signed int), Float32, Float64,
    String and Enum (str), Bitfield (list of str), RawData (bytes), Container (element count),
    Reference (serial number) or SkipMark (None)."""
    tag: int
    value: object = None

    def __repr__(self):
        return f"{TAG_NAMES.get(self.tag, self.tag)}({self.value!r})"


@dataclass
class Array:
    """BeginArray(size) ... EndArray. `size` is the count the writer passed, which is the
    element count except for arrays of flattened structures (SMonSeerInfo[32])."""
    items: list
    size: int | None = None

    def stored_size(self):
        return len(self.items) if self.size is None else self.size


@dataclass
class Property:
    """A run of tokens that one RTP property (or a ZDefine field) wrote, with its engine name."""
    name: str
    type: str
    values: list
    owner: str = ""

    @property
    def value(self):
        return python_value(self.values, self.type)


@dataclass
class Object:
    """BeginObject ... EndObject: one ZSerializable. `items` holds Property groups (after
    decoding) and loose tokens: whatever the class's LoadObject/PostLoad reads beyond its
    property list (ZScriptC's script imports and SkipMark, for example)."""
    items: list
    class_name: str | None = None
    decode_error: str | None = None

    def properties(self):
        return [item for item in self.items if isinstance(item, Property)]

    def get(self, name, default=None):
        for item in self.items:
            if isinstance(item, Property) and item.name == name:
                return item.value
        return default

    def extra(self):
        return [item for item in self.items if not isinstance(item, Property)]


# ---------------------------------------------------------------- scene structure

@dataclass
class ZDefine:
    """One entry of the "ZDefines" container: a scene variable for CCom (GetSceneCom()->SetVal)."""
    name: str
    type: int
    data: object          # list of int/float (INT32/FLOAT), str (STRING/FILE/GEOMREF), list of str (GEOMREFTAB)
    size: int | None = None   # the stored "Size" of INT32/FLOAT defines (equals len(data))


@dataclass
class Controller:
    """One entry of a geometry's "Controllers" container: the factory name ZGEOM::AddEvent
    looks up and the controller's property object."""
    name: str
    object: Object


@dataclass
class Geom:
    """One geometry's record: its property object, controllers and children, in the order
    LoadPropertiesRecursive reads them. `geom_type`/`geom_name` come from the GMS and BUF
    when they were given to parse()."""
    object: Object
    controllers: list = field(default_factory=list)
    children: list = field(default_factory=list)
    geom_type: int | None = None
    geom_name: str | None = None

    def walk(self, depth=0):
        yield depth, self
        for child in self.children:
            yield from child.walk(depth + 1)


@dataclass
class PrpFile:
    defines: list
    root: Geom | None
    simple_repack: bool | None = None
    type: int = TYPE_LevelFile
    content: int = CONTENT_LevelFile
    big_endian: bool = False
    strings: list | None = None      # the stored string table; write() rebuilds it in first-use order
    object_count: int | None = None  # the stored count; write() recounts BeginObject tags

    def geoms(self):
        return [geom for _, geom in self.root.walk()] if self.root else []


# ---------------------------------------------------------------- token stream

class _TokenReader:
    def __init__(self, reader, strings, flags):
        self.r = reader
        self.strings = strings
        self.flags = flags

    def word(self, token):
        if not 0 <= token < len(self.strings):
            raise ValueError(f"string token {token} outside the table at {self.r.tell():#x}")
        return self.strings[token]

    def read_string_value(self):
        if self.flags & TYPE_StringTable:
            return self.word(self.r.u32())
        return self.r.read(self.r.u32()).decode("latin-1")

    def node(self):
        """Read one value: a Scalar, an Array, an Object, or None at TAG_EndOfStream.
        Returns ("end", tag) for EndArray/EndObject so the caller can close its scope."""
        r = self.r
        at = r.tell()
        tag = r.u8()
        if tag & TAG_FLAG_Named:
            raise ValueError(f"named tag {tag:#x} at {at:#x}: dictionary streams are not supported")
        if tag == TAG_BeginObject:
            items = []
            while True:
                item = self.node()
                if item == ("end", TAG_EndObject):
                    return Object(items)
                if isinstance(item, tuple) or item is None:
                    raise ValueError(f"object opened at {at:#x} closed by {item}")
                items.append(item)
        if tag == TAG_Array:
            size = r.u32()
            items = []
            while True:
                item = self.node()
                if item == ("end", TAG_EndArray):
                    return Array(items, None if size == len(items) else size)
                if isinstance(item, tuple) or item is None:
                    raise ValueError(f"array opened at {at:#x} closed by {item}")
                items.append(item)
        if tag in (TAG_EndArray, TAG_EndObject):
            return ("end", tag)
        if tag == TAG_EndOfStream:
            return None
        if tag == TAG_SkipMark:
            return Scalar(tag)
        if tag in (TAG_Bool, TAG_Char, TAG_Int8):
            value = r.u8()
            return Scalar(tag, bool(value) if tag == TAG_Bool and value in (0, 1) else value)
        if tag == TAG_Int16:
            return Scalar(tag, r.unpack("h")[0])
        if tag == TAG_Int32:
            return Scalar(tag, r.i32())
        if tag in (TAG_Container, TAG_Reference):
            return Scalar(tag, r.u32())
        if tag == TAG_Float32:
            return Scalar(tag, r.f32())
        if tag == TAG_Float64:
            return Scalar(tag, r.unpack("d")[0])
        if tag == TAG_String:
            return Scalar(tag, self.read_string_value())
        if tag == TAG_Enum:
            if self.flags & TYPE_StringEnums:
                return Scalar(tag, self.read_string_value())
            return Scalar(tag, r.i32())
        if tag == TAG_Bitfield:
            if self.flags & TYPE_StringEnums:
                return Scalar(tag, [self.read_string_value() for _ in range(r.u32())])
            return Scalar(tag, r.i32())
        if tag == TAG_RawData:
            return Scalar(tag, r.read(r.u32()))
        raise ValueError(f"unknown tag {tag} at {at:#x}")


class _TokenWriter:
    def __init__(self, flags):
        self.w = Writer()
        self.flags = flags
        self.tokens = {}
        self.objects = 0

    def token(self, text):
        if text not in self.tokens:
            self.tokens[text] = len(self.tokens)
        return self.tokens[text]

    def string_value(self, text):
        if self.flags & TYPE_StringTable:
            self.w.u32(self.token(text))
        else:
            raw = text.encode("latin-1")
            self.w.u32(len(raw))
            self.w.write(raw)

    def node(self, node):
        w = self.w
        if isinstance(node, Property):
            for value in node.values:
                self.node(value)
            return
        if isinstance(node, Object):
            self.objects += 1
            w.u8(TAG_BeginObject)
            for item in node.items:
                self.node(item)
            w.u8(TAG_EndObject)
            return
        if isinstance(node, Array):
            w.u8(TAG_Array)
            w.u32(node.stored_size())
            for item in node.items:
                self.node(item)
            w.u8(TAG_EndArray)
            return
        tag, value = node.tag, node.value
        w.u8(tag)
        if tag == TAG_SkipMark:
            pass
        elif tag in (TAG_Bool, TAG_Char, TAG_Int8):
            w.u8(int(value) & 0xff)
        elif tag == TAG_Int16:
            w.pack("h" if value < 0 else "H", value)
        elif tag == TAG_Int32:
            w.pack("i" if value < 0 else "I", value)
        elif tag in (TAG_Container, TAG_Reference):
            w.u32(value)
        elif tag == TAG_Float32:
            w.f32(value)
        elif tag == TAG_Float64:
            w.pack("d", value)
        elif tag == TAG_String:
            self.string_value(value)
        elif tag == TAG_Enum:
            if self.flags & TYPE_StringEnums:
                self.string_value(value)
            else:
                w.i32(value)
        elif tag == TAG_Bitfield:
            if self.flags & TYPE_StringEnums:
                w.u32(len(value))
                for name in value:
                    self.string_value(name)
            else:
                w.i32(value)
        elif tag == TAG_RawData:
            w.u32(len(value))
            w.write(value)
        else:
            raise ValueError(f"cannot write tag {tag}")


# ---------------------------------------------------------------- scene structure over tokens

class _Cursor:
    def __init__(self, nodes):
        self.nodes = nodes
        self.i = 0

    def take(self, kind=None, tag=None, what=""):
        if self.i >= len(self.nodes):
            raise ValueError(f"stream ended while reading {what}")
        node = self.nodes[self.i]
        if kind is not None and not isinstance(node, kind):
            raise ValueError(f"expected {kind.__name__} for {what}, found {node!r:.80}")
        if tag is not None and node.tag != tag:
            raise ValueError(f"expected {TAG_NAMES[tag]} for {what}, found {node!r:.80}")
        self.i += 1
        return node

    def scalar(self, tag, what):
        return self.take(Scalar, tag, what).value


def _read_defines(cur):
    defines = []
    for _ in range(cur.scalar(TAG_Container, "ZDefines")):
        name = cur.scalar(TAG_String, "ZDefine Name")
        ctype = cur.scalar(TAG_Int32, "ZDefine Type")
        size = None
        if ctype in (CCOM_TYPE_INT32, CCOM_TYPE_FLOAT):
            size = cur.scalar(TAG_Int32, "ZDefine Size")
            array = cur.take(Array, None, "ZDefine Data")
            data = [item.value for item in array.items]
        elif ctype in (CCOM_TYPE_STRING, CCOM_TYPE_FILE, CCOM_TYPE_GEOMREF):
            data = cur.scalar(TAG_String, "ZDefine Data")
        elif ctype == CCOM_TYPE_GEOMREFTAB:
            data = [cur.scalar(TAG_String, "ZDefine reference") for _ in range(cur.scalar(TAG_Container, name))]
        else:
            raise ValueError(f"ZDefine {name} has type {ctype}, which LoadZDefines rejects")
        defines.append(ZDefine(name, ctype, data, size))
    return defines


def _read_geom(cur):
    obj = cur.take(Object, None, "geometry properties")
    geom = Geom(obj)
    for _ in range(cur.scalar(TAG_Container, "Controllers")):
        name = cur.scalar(TAG_String, "ControllerName")
        geom.controllers.append(Controller(name, cur.take(Object, None, f"controller {name}")))
    for _ in range(cur.scalar(TAG_Container, "Children")):
        geom.children.append(_read_geom(cur))
    return geom


def _write_defines(tw, defines):
    tw.node(Scalar(TAG_Container, len(defines)))
    for define in defines:
        tw.node(Scalar(TAG_String, define.name))
        tw.node(Scalar(TAG_Int32, define.type))
        if define.type in (CCOM_TYPE_INT32, CCOM_TYPE_FLOAT):
            tag = TAG_Int32 if define.type == CCOM_TYPE_INT32 else TAG_Float32
            tw.node(Scalar(TAG_Int32, len(define.data) if define.size is None else define.size))
            tw.node(Array([Scalar(tag, value) for value in define.data]))
        elif define.type == CCOM_TYPE_GEOMREFTAB:
            tw.node(Scalar(TAG_Container, len(define.data)))
            for ref in define.data:
                tw.node(Scalar(TAG_String, ref))
        else:
            tw.node(Scalar(TAG_String, define.data))


def _write_geom(tw, geom):
    tw.node(geom.object)
    tw.node(Scalar(TAG_Container, len(geom.controllers)))
    for controller in geom.controllers:
        tw.node(Scalar(TAG_String, controller.name))
        tw.node(controller.object)
    tw.node(Scalar(TAG_Container, len(geom.children)))
    for child in geom.children:
        _write_geom(tw, child)


# ---------------------------------------------------------------- property decoding

_SCALAR_TAGS = {
    "bool": {TAG_Bool}, "char": {TAG_Char, TAG_Int8}, "unsigned char": {TAG_Int8, TAG_Char},
    "short": {TAG_Int16}, "unsigned short": {TAG_Int16}, "ZAnimVariationHandle": {TAG_Int16},
    "int": {TAG_Int32}, "unsigned int": {TAG_Int32}, "ZCOLOR": {TAG_Int32}, "ZAUDIOREF": {TAG_Int32},
    "ZMESHVARIANT": {TAG_Int32}, "TIMETYPE": {TAG_Int32}, "ZSDOwner": {TAG_Int32}, "REF": {TAG_Int32},
    "float": {TAG_Float32}, "double": {TAG_Float64},
    "ZRTString": {TAG_String}, "ZANIM": {TAG_String}, "ZFILENAME": {TAG_String}, "ZGEOMREF": {TAG_String},
    "ZMsg": {TAG_String}, "enum": {TAG_Enum},
}
_REFTABS = {"REFTAB", "REFTAB32", "REFTAB *"}


def _scalar_tags(ctype):
    ctype = ctype.strip()
    if ctype in _SCALAR_TAGS:
        return _SCALAR_TAGS[ctype]
    if ctype.endswith("*"):
        return {TAG_String}                 # pointers are stored as geometry paths
    if ctype.startswith("ZTypedef<"):
        return {TAG_Int32}
    if ctype.startswith("ZBitfield<"):
        return {TAG_Bitfield}
    return None


class _Mismatch(Exception):
    pass


def _template_args(ctype):
    inner = ctype[ctype.index("<") + 1:ctype.rindex(">")]
    depth, parts, start = 0, [], 0
    for i, ch in enumerate(inner):
        if ch == "<":
            depth += 1
        elif ch == ">":
            depth -= 1
        elif ch == "," and depth == 0:
            parts.append(inner[start:i].strip())
            start = i + 1
    parts.append(inner[start:].strip())
    return parts


def _consume(schema, ctype, items, i, kind="ZDataProperty"):
    """Return (tokens or Property groups the type wrote, next index), or raise _Mismatch."""
    def need(index):
        if index >= len(items):
            raise _Mismatch(f"{ctype}: object ends")
        return items[index]

    if kind in ("ZEnumProperty", "ZVirtualEnumProperty"):
        ctype = "enum"
    ctype = ctype.strip()
    if ctype.endswith("]"):
        node = need(i)
        if not isinstance(node, Array):
            raise _Mismatch(f"{ctype}: expected an array, found {node!r:.60}")
        return [node], i + 1
    tags = None if ctype in _REFTABS else _scalar_tags(ctype)
    if tags is not None:
        node = need(i)
        if not isinstance(node, Scalar) or node.tag not in tags:
            raise _Mismatch(f"{ctype}: found {node!r:.60}")
        return [node], i + 1
    if ctype in _REFTABS or ctype == "ZRawData" or ctype.startswith(("ZStackArray<", "ZSimpleArray<", "ZArray<")):
        node = need(i)
        if not isinstance(node, Scalar) or node.tag != TAG_Container:
            raise _Mismatch(f"{ctype}: expected a container, found {node!r:.60}")
        out, i, count = [node], i + 1, node.value
        if ctype in _REFTABS:
            element = "ZGEOMREF"
        elif ctype == "ZRawData":
            if count:
                raw = need(i)
                if not isinstance(raw, Scalar) or raw.tag != TAG_RawData or len(raw.value) != count:
                    raise _Mismatch(f"ZRawData: found {raw!r:.60}")
                out.append(raw)
                i += 1
            return out, i
        else:
            element = _template_args(ctype)[-1]
        for _ in range(count):
            values, i = _consume(schema, element, items, i)
            out.extend(values)
        return out, i
    if ctype in schema.classes:
        node = need(i)
        if isinstance(node, Object):
            return [node], i + 1
        # LoadSerializable straight into the parent stream (ZFurniture::ZBits, FrameInfo).
        out = []
        for prop in schema.chain(ctype):
            values, i = _consume(schema, prop.type, items, i, prop.kind)
            out.append(Property(prop.name, prop.type, values, prop.owner))
        return out, i
    raise _Mismatch(f"no encoding known for {ctype}")


def decode_object(obj, class_name, schema=None):
    """Group an object's tokens into named properties of `class_name` (and its supers).
    Tokens past the property list stay loose; a mismatch stops decoding and is recorded."""
    schema = schema or prp_schema.load()
    flat = []
    for item in obj.items:
        flat.extend(item.values if isinstance(item, Property) else [item])
    obj.class_name = class_name
    obj.decode_error = None
    chain = schema.chain(class_name)
    if chain is None:
        obj.items = flat
        obj.decode_error = f"no property list for {class_name}"
        return obj
    items, i = [], 0
    for prop in chain:
        try:
            values, j = _consume(schema, prop.type, flat, i, prop.kind)
        except _Mismatch as error:
            obj.decode_error = f"{prop.owner}::{prop.name}: {error}"
            break
        items.append(Property(prop.name, prop.type, values, prop.owner))
        i = j
    obj.items = items + flat[i:]
    return obj


def _array_shape(ctype):
    """('float', 9) for 'float[9]', ('float', 32) for 'float[8][4]'."""
    base, count = ctype[:ctype.index("[")].strip(), 1
    for dim in ctype[ctype.index("["):].strip("[]").split("]["):
        count *= int(dim)
    return base, count


def default_value(ctype, kind="ZDataProperty", schema=None):
    """The value new_object uses for a property it is not given."""
    if kind in ("ZEnumProperty", "ZVirtualEnumProperty"):
        return None                       # replaced by the enum's first value
    ctype = ctype.strip()
    if ctype.endswith("]"):
        base, count = _array_shape(ctype)
        return [default_value(base)] * count
    if ctype in _REFTABS:
        return []
    if ctype == "ZRawData":
        return b""
    tags = _scalar_tags(ctype) or set()
    if tags == {TAG_Bool}:
        return False
    if tags & {TAG_Float32, TAG_Float64}:
        return 0.0
    if tags == {TAG_String}:
        return ""
    if tags == {TAG_Bitfield}:
        return []
    if tags:
        return 0
    raise ValueError(f"no default for {ctype}")


def encode_value(ctype, value, kind="ZDataProperty", schema=None):
    """The tokens a level-file stream holds for one property of C++ type `ctype`
    (the inverse of python_value for every type a PRP on the disc uses)."""
    schema = schema or prp_schema.load()
    if kind in ("ZEnumProperty", "ZVirtualEnumProperty"):
        return [Scalar(TAG_Enum, value)]
    ctype = ctype.strip()
    if ctype.endswith("]"):
        base, count = _array_shape(ctype)
        if len(value) != count:
            raise ValueError(f"{ctype} needs {count} values, got {len(value)}")
        return [Array([encode_value(base, item, schema=schema)[0] for item in value])]
    if ctype in _REFTABS:
        return [Scalar(TAG_Container, len(value))] + [Scalar(TAG_String, ref) for ref in value]
    if ctype == "ZRawData":
        return [Scalar(TAG_Container, len(value))] + ([Scalar(TAG_RawData, bytes(value))] if value else [])
    tags = _scalar_tags(ctype)
    if not tags:
        raise ValueError(f"no level-file encoding for {ctype}")
    tag = TAG_Int8 if tags == {TAG_Char, TAG_Int8} or tags == {TAG_Int8, TAG_Char} else min(tags)
    if tag == TAG_Bool:
        value = bool(value)
    elif tag == TAG_Float32:
        value = float(value)
    elif tag == TAG_Bitfield:
        value = list(value)
    return [Scalar(tag, value)]


def new_object(class_name, values=None, schema=None):
    """A property object for `class_name` with every level-file property of its chain, in
    RTP::LoadSerializable order. `values` maps a property name (or "Owner::name" where a
    chain repeats a name, as ZHM3LevelControl subclasses do) to its Python value; the rest
    take default_value (False, 0, 0.0, "", [] or the enum's first value)."""
    schema = schema or prp_schema.load()
    values = dict(values or {})
    chain = schema.chain(class_name)
    if chain is None:
        raise ValueError(f"{class_name} has no property list")
    items, used = [], set()
    for prop in chain:
        qualified = f"{prop.owner}::{prop.name}"
        if qualified in values:
            value, used = values[qualified], used | {qualified}
        elif prop.name in values:
            value, used = values[prop.name], used | {prop.name}
        else:
            value = default_value(prop.type, prop.kind)
            if value is None:
                value = schema.enums[prop.enum].values[0]
        items.append(Property(prop.name, prop.type, encode_value(prop.type, value, prop.kind, schema), prop.owner))
    unknown = set(values) - used
    if unknown:
        raise ValueError(f"{class_name} has no level-file properties {sorted(unknown)}")
    return Object(items, class_name)


def new_script(name, imports=None):
    """A ZScriptC controller object ("ScriptC") running script `name` (as in the Name property,
    e.g. "m05\\\\m05_guard"), with its imports from src/scripts filled from `imports`
    (byte/short/long/float/string imports take a list of `count` values or one value, REF
    imports a list of geometry paths or one path), then the SkipMark."""
    info = prp_schema.scripts().get(prp_schema.script_key(name))
    if info is None:
        raise ValueError(f"no SCRIPTCREATOR named {name} in src/scripts")
    imports = dict(imports or {})
    obj = new_object("ZScriptC", {"Name": name})
    for index, (sit, count) in enumerate(info.imports):
        label = info.names[index]
        value = imports.pop(label, None)
        if value is None:
            value = [""] * count if sit in ("ref", "string") else [0.0 if sit == "float" else 0] * count
        elif not isinstance(value, (list, tuple)):
            value = [value]
        if len(value) != count:
            raise ValueError(f"{info.name} import {label} takes {count} values")
        if sit == "ref":
            tokens = [Scalar(TAG_String, ref) for ref in value]
        else:
            tag = _SIT_TAGS[sit]
            tokens = [Array([Scalar(tag, float(v) if tag == TAG_Float32 else v) for v in value])]
        obj.items.append(Property(label, f"SIT_{sit.upper()}[{count}]", tokens, info.name))
    if imports:
        raise ValueError(f"{info.name} has no imports {sorted(imports)}")
    obj.items.append(Scalar(TAG_SkipMark))
    return obj


def python_value(values, ctype=""):
    """A plain Python view of the tokens of one property."""
    def view(node):
        if isinstance(node, Scalar):
            return node.value
        if isinstance(node, Array):
            return [view(item) for item in node.items]
        if isinstance(node, Property):
            return {node.name: node.value}
        return node
    if values and isinstance(values[0], Scalar) and values[0].tag == TAG_Container:
        rest = [view(item) for item in values[1:]]
        if ctype == "ZRawData":
            return rest[0] if rest else b""
        return rest
    if len(values) == 1:
        return view(values[0])
    if values and all(isinstance(item, Property) for item in values):
        return {item.name: item.value for item in values}
    return [view(item) for item in values]


# ---------------------------------------------------------------- GMS and BUF (class names)

def scene_geoms(gms, buf=None):
    """(lGeomType, name) for every SPackedGeomsTree entry, in CreateGeoms order, from the
    scene's GMS (ZPackedDataChunk: raw length, packed length, stored flag, raw deflate at 9)
    and optionally its BUF (static buffer holding the names at SCompiledGeom::lOffsetName)."""
    raw_length, packed_length = struct.unpack_from("<ii", gms)
    data = gms[9:9 + raw_length] if gms[8] else zlib.decompress(gms[9:9 + packed_length], -15)
    tree = struct.unpack_from("<I", data, 0)[0]            # SPackedGeomsHeader::StartQuad[0]
    count = struct.unpack_from("<I", data, tree)[0]
    result = []
    for a in range(count):
        offset, _light_list = struct.unpack_from("<II", data, tree + 4 + a * 8)
        compiled = (offset & 0xffffff) * 4
        name_offset, = struct.unpack_from("<I", data, compiled)
        geom_type, = struct.unpack_from("<I", data, compiled + 0x14)
        name = None
        if buf is not None and name_offset < len(buf):
            end = buf.find(b"\0", name_offset)
            name = buf[name_offset:end].decode("latin-1")
        result.append((geom_type, name))
    return result


ROOT_GEOM_TYPE = 0x100021      # AllocRootGroup: ZGeomBuffer::AllocGeom("ROOT", 0x100021, 0), a ZROOM


def decode(prp, geoms=None, schema=None):
    """Name every property object. With `geoms` (scene_geoms output) geometry classes come
    from lGeomType; without it each geometry decodes as its ZGEOM base only."""
    schema = schema or prp_schema.load()
    if prp.root is None:
        return prp
    nodes = prp.geoms()
    if geoms is not None and len(geoms) != len(nodes) - 1:
        raise ValueError(f"GMS lists {len(geoms)} geometries, PRP holds {len(nodes) - 1}")
    for index, geom in enumerate(nodes):
        if index == 0:
            geom.geom_type, geom.geom_name = ROOT_GEOM_TYPE, "ROOT"
        elif geoms is not None:
            geom.geom_type, geom.geom_name = geoms[index - 1]
        cls = schema.geom_classes.get(geom.geom_type, (None,))[0] if geom.geom_type is not None else None
        decode_object(geom.object, cls or "ZGEOM", schema)
        if cls is None:
            geom.object.class_name = None
        for controller in geom.controllers:
            cls = schema.controllers.get(controller.name)
            if cls is None:
                # ZGEOM::AddEvent finds no producer: LoadPropertiesRecursive skips the object.
                controller.object.class_name = None
                controller.object.decode_error = f"no controller factory named {controller.name}; the loader skips it"
            else:
                decode_object(controller.object, cls, schema)
                if cls == "ZScriptC" and not controller.object.decode_error:
                    decode_script_imports(controller.object)
    return prp


_SIT_TAGS = {"byte": TAG_Int32, "short": TAG_Int32, "long": TAG_Int32, "float": TAG_Float32, "string": TAG_String}


def decode_script_imports(obj):
    """Name what ZScriptC::PostLoad read after the Name property: one ExchangeArray per
    byte/short/long/float/string SCRIPTIMPORT, `count` bare strings per REF import, then
    the SkipMark that IInputSerializerStream::Skip stops at. Names come from the script's
    Imports function in src/scripts (the SF.Input targets, base scripts first)."""
    name = obj.get("Name")
    info = prp_schema.scripts().get(prp_schema.script_key(name)) if isinstance(name, str) else None
    head = [item for item in obj.items if isinstance(item, Property)]
    rest = [value for item in obj.items if not isinstance(item, Property) for value in [item]]
    if info is None:
        if rest != [Scalar(TAG_SkipMark)]:
            obj.decode_error = f"script {name!r} is not in src/scripts; imports left unnamed"
        return obj
    groups, i = [], 0
    for index, (sit, count) in enumerate(info.imports):
        label = info.names[index] if index < len(info.names) else f"import{index}"
        if sit == "ref":
            values = rest[i:i + count]
            ok = len(values) == count and all(isinstance(v, Scalar) and v.tag == TAG_String for v in values)
            i += count
        else:
            values = rest[i:i + 1]
            ok = (len(values) == 1 and isinstance(values[0], Array) and values[0].stored_size() == count
                  and all(isinstance(v, Scalar) and v.tag == _SIT_TAGS[sit] for v in values[0].items))
            i += 1
        if not ok:
            obj.decode_error = f"script {info.name}: import {label} ({sit}[{count}]) does not match the stream"
            return obj
        groups.append(Property(label, f"SIT_{sit.upper()}[{count}]", values, info.name))
    obj.items = head + groups + rest[i:]
    if rest[i:] != [Scalar(TAG_SkipMark)]:
        obj.decode_error = f"script {info.name}: {len(rest) - i} values after the imports"
    return obj


# ---------------------------------------------------------------- file level

def parse(data, geoms=None, decode_properties=True):
    r = Reader(data)
    if r.read(len(SIGNATURE)) != SIGNATURE:
        raise ValueError("not an IOPacked v0.1 stream")
    big_endian = r.u8() != 0
    if big_endian:
        raise ValueError("big-endian streams are not supported")
    stype, content = r.i32(), r.i32()
    if stype & TYPE_Dictionary:
        raise ValueError("dictionary streams are not supported (no PRP on the disc uses one)")
    strings = []
    if stype & TYPE_StringTable:
        largest, length = r.u32(), r.u32()
        words = r.read(length)
        strings = [word.decode("latin-1") for word in words.split(b"\0")[:-1]]
        if len(strings) != largest + 1 or not words.endswith(b"\0"):
            raise ValueError("string table length and largest token disagree")
    object_count = r.u32()
    tokens = _TokenReader(r, strings, stype)
    nodes = []
    while True:
        node = tokens.node()
        if node is None:
            break
        if isinstance(node, tuple):
            raise ValueError(f"unbalanced {TAG_NAMES[node[1]]} at top level")
        nodes.append(node)
    if r.remaining():
        raise ValueError(f"{r.remaining()} bytes after TAG_EndOfStream")
    cur = _Cursor(nodes)
    defines = _read_defines(cur)
    root = simple_repack = None
    if cur.i < len(nodes):
        root = _read_geom(cur)
        simple_repack = cur.scalar(TAG_Bool, "SimpleRepack")
    if cur.i != len(nodes):
        raise ValueError(f"{len(nodes) - cur.i} values after SimpleRepack")
    prp = PrpFile(defines, root, simple_repack, stype, content, big_endian, strings, object_count)
    if decode_properties:
        decode(prp, geoms)
    return prp


def write(prp):
    tw = _TokenWriter(prp.type)
    _write_defines(tw, prp.defines)
    if prp.root is not None:
        _write_geom(tw, prp.root)
        tw.node(Scalar(TAG_Bool, bool(prp.simple_repack)))
    tw.w.u8(TAG_EndOfStream)
    out = Writer()
    out.write(SIGNATURE)
    out.u8(1 if prp.big_endian else 0)
    out.i32(prp.type)
    out.i32(prp.content)
    if prp.type & TYPE_StringTable:
        words = list(tw.tokens)
        blob = b"".join(word.encode("latin-1") + b"\0" for word in words)
        out.u32(len(words) - 1 if words else 0xffffffff)
        out.u32(len(blob))
        out.write(blob)
    out.u32(tw.objects)
    out.write(tw.w.getvalue())
    return out.getvalue()


def load(path, decode_properties=True):
    """Parse a PRP and name its classes from the GMS and BUF next to it, when present."""
    path = Path(path)
    data = path.read_bytes()
    geoms = None
    gms, buf = path.with_suffix(".GMS"), path.with_suffix(".BUF")
    if decode_properties and gms.exists():
        geoms = scene_geoms(gms.read_bytes(), buf.read_bytes() if buf.exists() else None)
    return parse(data, geoms, decode_properties)


def parse_with_context(data, path):
    """parse() with geometry classes and names from the scene's GMS and BUF (roundtrip.py)."""
    path = Path(path)
    gms, buf = path.with_suffix(".GMS"), path.with_suffix(".BUF")
    geoms = scene_geoms(gms.read_bytes(), buf.read_bytes() if buf.exists() else None) if gms.exists() else None
    return parse(data, geoms)


# ---------------------------------------------------------------- CLI

def _format_value(value, limit=12):
    if isinstance(value, float):
        return f"{value:g}"
    if isinstance(value, bytes):
        return f"<{len(value)} bytes>"
    if isinstance(value, list):
        shown = ", ".join(_format_value(item) for item in value[:limit])
        return f"[{shown}{', ...' if len(value) > limit else ''}]"
    if isinstance(value, dict):
        return "{" + ", ".join(f"{k}={_format_value(v)}" for k, v in value.items()) + "}"
    if isinstance(value, Object):
        return f"<object {value.class_name or '?'}>"
    if isinstance(value, Scalar):
        return f"{TAG_NAMES.get(value.tag)}:{_format_value(value.value)}"
    return repr(value) if isinstance(value, str) else str(value)


def _dump_object(obj, indent, show_all, raw):
    pad = "  " * indent
    for item in obj.items:
        if isinstance(item, Property):
            if not show_all and item.owner == "ZGEOM" and item.name in ("BoundingBox", "Inactive", "Prim"):
                continue
            print(f"{pad}{item.name} = {_format_value(item.value)}")
            for value in item.values:
                if isinstance(value, Object):
                    print(f"{pad}  object:")
                    _dump_object(value, indent + 2, show_all, raw)
        elif raw or not isinstance(item, Scalar) or item.tag != TAG_SkipMark:
            print(f"{pad}+ {_format_value(item if isinstance(item, Scalar) else python_value([item]))}")
    if obj.decode_error:
        print(f"{pad}! {obj.decode_error}")


def dump(path, show_all=False, raw=False):
    prp = load(path)
    print(f"{path}: type {prp.type} content {prp.content}, {len(prp.strings or [])} strings, "
          f"{prp.object_count} objects, SimpleRepack {prp.simple_repack}")
    print(f"ZDefines ({len(prp.defines)}):")
    for define in prp.defines:
        print(f"  {define.name} {CCOM_NAMES.get(define.type, define.type)} = {_format_value(define.data)}")
    for depth, geom in (prp.root.walk() if prp.root else []):
        pad = "  " * depth
        cls = geom.object.class_name or (f"type {geom.geom_type:#x}" if geom.geom_type is not None else "?")
        print(f"{pad}{geom.geom_name or '?'} [{cls}]")
        _dump_object(geom.object, depth + 1, show_all, raw)
        for controller in geom.controllers:
            print(f"{pad}  controller {controller.name} [{controller.object.class_name}]")
            _dump_object(controller.object, depth + 2, show_all, raw)


def roundtrip(paths):
    files = []
    for path in map(Path, paths):
        files.extend(sorted(p for p in path.rglob("*") if p.suffix.upper() == ".PRP") if path.is_dir() else [path])
    same, failures = 0, []
    for path in files:
        data = path.read_bytes()
        try:
            out = write(parse(data, decode_properties=False))
        except Exception as error:      # report and continue with the rest of the corpus
            failures.append(f"{path}: {error}")
            continue
        if out == data:
            same += 1
        else:
            first = next((i for i, (a, b) in enumerate(zip(out, data)) if a != b), min(len(out), len(data)))
            failures.append(f"{path}: differs at {first:#x} ({len(out)} vs {len(data)} bytes)")
    for line in failures:
        print(line)
    print(f"{same}/{len(files)} identical")
    return not failures


def main(argv):
    if len(argv) >= 2 and argv[0] == "dump":
        dump(argv[1], "--all" in argv, "--raw" in argv)
        return 0
    if len(argv) >= 2 and argv[0] == "roundtrip":
        return 0 if roundtrip(argv[1:]) else 1
    print(__doc__)
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
