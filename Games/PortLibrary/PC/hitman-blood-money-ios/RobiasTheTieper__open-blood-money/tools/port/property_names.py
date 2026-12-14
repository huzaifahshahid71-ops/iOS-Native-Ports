#!/usr/bin/env python3
import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SOURCE = ROOT / "src/hitman3/hitman3/hm3properties.cpp"
SOURCE_TREE = ROOT / "src"
OUTPUT = ROOT / "port/engine/mods/_sdl/modluaobjectprops.cpp"
LAST_INCLUDE = '#include "hitman3/hitman3/cproperties.h"'
# hm3properties.cpp builds as gnu++98, the table as gnu++14. GCC rejects these
# headers there (zcar.h reaches orgcarmovemodel.h's in-class float constants),
# and the table needs nothing from them: every node it names is in cproperties.h.
SKIPPED_INCLUDES = {'#include "engine/shared/vehicles/zcar.h"'}

DATA_KINDS = {
    "float": "MOD_PROP_FLOAT",
    "int": "MOD_PROP_INT",
    "unsigned int": "MOD_PROP_UINT",
    "bool": "MOD_PROP_BOOL",
    "unsigned char": "MOD_PROP_UINT8",
    "char": "MOD_PROP_INT8",
    "short": "MOD_PROP_INT16",
    "unsigned short": "MOD_PROP_UINT16",
    "ZCOLOR": "MOD_PROP_COLOR",
    "ZAUDIOREF": "MOD_PROP_AUDIOREF",
    "ZMsg": "MOD_PROP_MSG",
    "TIMETYPE": "MOD_PROP_TIME",
    "ZRTString": "MOD_PROP_STRING",
    "ZFILENAME": "MOD_PROP_FILENAME",
    "ZANIM": "MOD_PROP_FILENAME",
    "ZGEOMREF": "MOD_PROP_GEOMREF",
    "REFTAB": "MOD_PROP_REFTAB",
    "REFTAB32": "MOD_PROP_REFTAB32",
    "ZGEOM *": "MOD_PROP_PTR_GEOM",
    "ZGROUP *": "MOD_PROP_PTR_GROUP",
    "ZHM3Actor *": "MOD_PROP_PTR_ACTOR",
    "ZROOM *": "MOD_PROP_PTR_ROOM",
    "ZItem *": "MOD_PROP_PTR_ITEM",
    "ZHM3ItemWeapon *": "MOD_PROP_PTR_WEAPON",
}

DATA_ARRAY_KINDS = {
    "float": "MOD_PROP_FLOATS",
    "int": "MOD_PROP_INTS",
    "unsigned int": "MOD_PROP_UINTS",
    "ZGEOMREF": "MOD_PROP_GEOMREFS",
}

VIRTUAL_KINDS = {
    "bool": "MOD_PROP_VBOOL",
    "float": "MOD_PROP_VFLOAT",
    "int": "MOD_PROP_VINT",
    "unsigned int": "MOD_PROP_VUINT",
    "ZCOLOR": "MOD_PROP_VCOLOR",
    "ZGEOMREF": "MOD_PROP_VGEOMREF",
    "float[3]": "MOD_PROP_VFLOAT3",
    "float[4]": "MOD_PROP_VFLOAT4",
    "float[9]": "MOD_PROP_VFLOAT9",
    "ZRTString": "MOD_PROP_VSTRING",
    "ZFILENAME": "MOD_PROP_VSTRING",
    "ZANIM": "MOD_PROP_VSTRING",
}

DEFINITION = re.compile(r"^(?:RTP::)?(Z\w+Property)(?:<(.*?)>)? cProperties::NamespaceItem_(\d+) = (\{.*?\});", re.M | re.S)
MEMBER = re.compile(r"&(\w+(?:::\w+)*)::(\w+)\)")
ARRAY = re.compile(r"^(.+?)\[(\d+)\]$")
DEFINITION_START = re.compile(r"^void\s+(\w+)::(\w+)\(", re.M)
BASE_CLASS = re.compile(r"^(?:class|struct)\s+(\w+)\s*(?:final\s*)?:\s*(?:public|protected|private)?\s*(?:virtual\s+)?(\w+)", re.M)


def closing(text, start, opener, closer):
    depth = 0
    for index in range(start, len(text)):
        if text[index] == opener:
            depth += 1
        elif text[index] == closer:
            depth -= 1
            if depth == 0:
                return index
    return -1


def function_bodies(text):
    bodies = {}
    for match in DEFINITION_START.finditer(text):
        end = closing(text, match.end() - 1, "(", ")")
        if end < 0:
            continue
        if "&" not in text[match.end():end] or "," in text[match.end():end]:
            continue
        rest = text[end + 1:end + 64]
        header = re.match(r"\s*(?:const\s*)?\{", rest)
        if not header:
            continue
        open_brace = end + 1 + header.end() - 1
        close_brace = closing(text, open_brace, "{", "}")
        if close_brace > 0:
            bodies[f"{match.group(1)}::{match.group(2)}"] = text[open_brace + 1:close_brace]
    return bodies


def source_index():
    bodies = {}
    bases = {}
    for path in sorted(SOURCE_TREE.rglob("*")):
        if path.suffix not in (".cpp", ".h"):
            continue
        text = path.read_text(errors="ignore")
        bodies.update(function_bodies(text))
        bases.update(BASE_CLASS.findall(text))
    return bodies, bases


def is_stub(owner, method, bodies, bases):
    while owner:
        body = bodies.get(f"{owner}::{method}")
        if body is not None:
            return body.split() == ["ZDebugBreak();"]
        owner = bases.get(owner)
    return False


def kind_of(template, type_name):
    if template == "ZEnumProperty":
        return "MOD_PROP_ENUM", 0
    if template == "ZVirtualProperty":
        return VIRTUAL_KINDS.get(type_name, "MOD_PROP_OTHER"), 0
    if template != "ZDataProperty":
        return "MOD_PROP_OTHER", 0
    if type_name in DATA_KINDS:
        return DATA_KINDS[type_name], 0
    array = ARRAY.match(type_name)
    if array and array.group(1) in DATA_ARRAY_KINDS:
        return DATA_ARRAY_KINDS[array.group(1)], int(array.group(2))
    return "MOD_PROP_OTHER", 0


def property_name(template, member):
    if template.startswith("ZVirtual"):
        return re.sub(r"^_?Get", "", member)
    return member


def entries(text, bodies=None, bases=None):
    if bodies is None:
        bodies, bases = source_index()
    rows = []
    for template, type_name, number, body in DEFINITION.findall(text):
        type_name = " ".join(type_name.split())
        accessors = MEMBER.findall(body)
        owner, member = accessors[0]
        kind, count = kind_of(template, type_name)
        no_getter = template == "ZVirtualProperty" and is_stub(owner, member, bodies, bases)
        no_setter = template == "ZVirtualProperty" and len(accessors) > 1 and is_stub(*accessors[1], bodies, bases)
        rows.append((int(number), owner, property_name(template, member), type_name or "enum", kind, count, no_getter, no_setter))
    return rows


def cpp_bool(value):
    return "true" if value else "false"


def includes(text):
    head = text[:text.index(LAST_INCLUDE) + len(LAST_INCLUDE)]
    return [line for line in head.splitlines() if line.startswith("#include") and line not in SKIPPED_INCLUDES]


def render(text):
    lines = includes(text)
    lines.append('#include "engine/mods/_sdl/modluaobject.h"')
    lines.append("")
    lines.append("const SModProperty g_aModProperties[] = {")
    rows = entries(text)
    for number, owner, name, type_name, kind, count, no_getter, no_setter in rows:
        lines.append(f'    {{ &cProperties::NamespaceItem_{number}.m_Node, "{owner}", "{name}", "{type_name}", {kind}, {count}, {cpp_bool(no_getter)}, {cpp_bool(no_setter)} }},')
    lines.append("};")
    lines.append("")
    lines.append(f"const int32 g_lModPropertyCount = {len(rows)};")
    return "\n".join(lines) + "\n"


def main():
    parser = argparse.ArgumentParser(description="Generates the property name table obm.world.props reads.")
    parser.add_argument("--check", action="store_true", help="fail when the table is out of date")
    args = parser.parse_args()
    content = render(SOURCE.read_text())
    if args.check:
        if OUTPUT.read_text() != content:
            print(f"{OUTPUT.relative_to(ROOT)} is out of date; run tools/port/property_names.py")
            sys.exit(1)
        return
    OUTPUT.write_text(content)
    print(f"wrote {OUTPUT.relative_to(ROOT)}")


if __name__ == "__main__":
    main()
