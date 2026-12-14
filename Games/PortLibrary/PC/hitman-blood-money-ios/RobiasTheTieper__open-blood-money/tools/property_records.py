#!/usr/bin/env python3
import argparse
import json
from pathlib import Path
import re
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from matching.elf import ELF

REFERENCE = ROOT / "extracted/HITMAN3.ELF"
TYPES = ROOT / "analysis/recovered-types.h"
SOURCE = ROOT / "src/hitman3/hitman3/hm3properties.cpp"
HEADER = ROOT / "src/hitman3/hitman3/cproperties.h"
SCRATCH = ROOT / "build/properties"
NODE_PREFIX = "_ZN11cProperties"
HEADERS = []
SERIALIZABLE_ROOTS = ("cBase", "RTP::cBase", "ZSerializable", "ZSerializableBase", "ZStructureBase")
TAIL_START = re.compile(r"^(using namespace RTP;|tVirtualTable<|ZPropertyInfo \w)")
FILTERS = ((1, "FILTER_LevelFile"), (2, "FILTER_SavedGame"), (4, "FILTER_SimpleRepack"))
STORAGE = {
    "ZGEOMREF": "REF",
    "ZCOLOR": "uint32",
    "ZAUDIOREF": "uint32",
    "ZMESHVARIANT": "uint32",
    "ZANIM": "ZRTString",
    "ZFILENAME": "ZRTString",
    "ZMaster": "ZRTString",
    "ZMsg": "ZMSG",
}
VIRTUAL_STORAGE = {
    "ZGEOMREF": "REF",
    "ZCOLOR": "uint32",
    "ZANIM": "ZRTString",
    "ZFILENAME": "ZRTString",
}


def demangle(names):
    result = subprocess.run(["c++filt"], input="\n".join(names), capture_output=True, text=True, check=True)
    return dict(zip(names, result.stdout.split("\n")))


def load_reference():
    elf = ELF(REFERENCE)
    sections = [section for section in elf.sections if section.address and section.kind != 8]
    by_address = {}
    by_name = {}
    for symbol in elf.symbols:
        if not symbol.name or not 0 < symbol.section < len(elf.sections):
            continue
        by_name[symbol.name] = symbol
        if symbol.kind in (1, 2):
            by_address.setdefault(symbol.value, []).append(symbol)
    return {"elf": elf, "sections": sections, "by_address": by_address, "by_name": by_name}


def file_offset(reference, address):
    for section in reference["sections"]:
        if section.address <= address < section.address + section.size:
            return section.offset + address - section.address
    raise ValueError(f"address {address:#x} is not in a loaded section")


def word(reference, address):
    return struct.unpack_from("<I", reference["elf"].data, file_offset(reference, address))[0]


def signed_word(reference, address):
    return struct.unpack_from("<i", reference["elf"].data, file_offset(reference, address))[0]


def long_word(reference, address):
    return struct.unpack_from("<q", reference["elf"].data, file_offset(reference, address))[0]


def c_string(reference, address):
    data = reference["elf"].data
    start = file_offset(reference, address)
    return data[start:data.index(b"\0", start)].decode("latin-1")


def symbol_named(reference, address, prefix=""):
    for symbol in reference["by_address"].get(address, []):
        if symbol.name.startswith(prefix):
            return symbol.name
    return None


def split_bases(text):
    parts = re.split(r"/\* 0x([0-9a-f]+) \*/", text)
    bases = []
    for index in range(1, len(parts), 2):
        bases.append((int(parts[index], 16) // 8, parts[index + 1].strip().rstrip(",").strip()))
    return bases


def field_name(declaration):
    declaration = re.sub(r"\[[^\]]*\]", "", declaration)
    match = re.search(r"\(\*(\w+)\)", declaration)
    if match:
        return match.group(1)
    match = re.search(r"(\w+)\s*(?::\s*\d+)?$", declaration)
    return match.group(1) if match else declaration


def parse_types():
    structures = {}
    current = None
    depth = 0
    for line in TYPES.read_text(errors="replace").split("\n"):
        if current is None:
            match = re.match(r"^(struct|class|union) (.+?)(?: : (.*))? \{ // 0x([0-9a-f]+)$", line)
            if match:
                current = {"kind": match.group(1), "name": match.group(2), "bases": split_bases(match.group(3) or ""),
                           "size": int(match.group(4), 16), "fields": [], "lines": []}
                depth = 1
            continue
        current["lines"].append(line)
        if line.startswith("\t") and not line.startswith("\t\t") and depth == 1:
            match = re.match(r"^\t/\* 0x([0-9a-f]+)(?::(\d+))? \*/ (.*);$", line)
            if match:
                declaration = match.group(3)
                current["fields"].append({"offset": int(match.group(1), 16), "bit": match.group(2),
                                          "declaration": declaration, "name": field_name(declaration)})
        depth += line.count("{") - line.count("}")
        if depth <= 0 or line == "};":
            structures.setdefault(current["name"], []).append(current)
            current = None
    return structures


def property_types(structures):
    result = {}
    for line in structures["cProperties"][0]["lines"]:
        match = re.match(r"^\tstatic (.*) (NamespaceItem_\w+);$", line)
        if match:
            result[match.group(2)] = match.group(1)
    return result


def node_kind(type_name):
    for kind in ("ZVirtualEnumProperty", "ZVirtualProperty", "ZDataProperty", "ZEnumProperty", "ZEnumInfo", "ZEnumEntry"):
        if type_name.startswith(kind):
            return kind
    raise ValueError(type_name)


def name_of_node(nodes, address):
    if not address:
        return None
    return nodes[address]["name"]


def read_records(reference, structures):
    types = property_types(structures)
    names = [symbol.name for symbol in reference["by_name"].values()
             if symbol.name.endswith("4InfoE") and symbol.size == 12 and symbol.name.startswith("_ZN")]
    pretty = demangle(names)
    nodes = {}
    for name in reference["by_name"]:
        if not name.startswith(NODE_PREFIX):
            continue
        symbol = reference["by_name"][name]
        short = re.match(NODE_PREFIX + r"\d+(\w+)E$", name).group(1)
        nodes[symbol.value] = {"name": short, "address": symbol.value, "type": types[short],
                               "kind": node_kind(types[short])}
    records = []
    for name in sorted(names, key=lambda n: reference["by_name"][n].value):
        symbol = reference["by_name"][name]
        super_address = word(reference, symbol.value + 4)
        record = {"class": pretty[name][:-len("::Info")], "address": symbol.value,
                  "super": pretty_info(reference, super_address), "name": word(reference, symbol.value + 8),
                  "nodes": []}
        address = word(reference, symbol.value)
        while address:
            record["nodes"].append(nodes[address]["name"])
            nodes[address]["owner"] = record["class"]
            address = word(reference, address)
        records.append(record)
    functions = set()
    for node in nodes.values():
        read_node(reference, nodes, node)
        functions.update(node[key] for key in ("get_symbol", "set_symbol") if node.get(key))
    pretty_functions = demangle(sorted(functions))
    for node in nodes.values():
        for key in ("get", "set"):
            if node.get(key + "_symbol"):
                node[key + "_pretty"] = pretty_functions[node[key + "_symbol"]]
    return records, list(nodes.values()), read_tables(reference)


def pretty_info(reference, address):
    if not address:
        return None
    name = symbol_named(reference, address, "_ZN")
    return demangle([name])[name][:-len("::Info")]


def read_node(reference, nodes, node):
    address = node["address"]
    kind = node["kind"]
    if kind == "ZEnumEntry":
        node["prev"] = name_of_node(nodes, word(reference, address))
        node["value"] = long_word(reference, address + 8)
        node["string"] = c_string(reference, word(reference, address + 16))
        return
    if kind == "ZEnumInfo":
        node["last"] = name_of_node(nodes, word(reference, address))
        node["string"] = c_string(reference, word(reference, address + 4))
        node["storage_size"] = word(reference, address + 8)
        return
    node["next"] = name_of_node(nodes, word(reference, address))
    node["node_name"] = word(reference, address + 4)
    node["filter"] = word(reference, address + 8)
    node["table"] = symbol_named(reference, word(reference, address + 12), "VirtualTable_")
    if kind in ("ZDataProperty", "ZEnumProperty"):
        node["offset"] = signed_word(reference, address + 16)
    if kind == "ZEnumProperty":
        node["enum"] = name_of_node(nodes, word(reference, address + 20))
    if kind in ("ZVirtualProperty", "ZVirtualEnumProperty"):
        for key, position in (("get", 16), ("set", 24)):
            pfn = word(reference, address + position)
            delta = signed_word(reference, address + position + 4)
            node[key] = [pfn, delta]
            node[key + "_symbol"] = None if delta & 1 else symbol_named(reference, pfn, "_Z")
    if kind == "ZVirtualEnumProperty":
        node["enum"] = name_of_node(nodes, word(reference, address + 32))


def read_tables(reference):
    tables = []
    for symbol in reference["by_name"].values():
        if symbol.name.startswith("VirtualTable_"):
            load = symbol_named(reference, word(reference, symbol.value), "_Z")
            tables.append({"name": symbol.name, "address": symbol.value, "load": load})
    pretty = demangle(sorted(table["load"] for table in tables))
    for table in tables:
        table["property"] = pretty[table["load"]].split("::Load(")[0]
    return tables


def find_structure(structures, name):
    candidates = structures.get(name) or structures.get(name.split("::")[-1]) or []
    with_info = [s for s in candidates if any("static ZPropertyInfo Info;" in line for line in s["lines"])]
    return (with_info or candidates or [None])[0]


def serializable_offset(structures, structure):
    if structure["name"] in SERIALIZABLE_ROOTS:
        return 0
    for offset, name in structure["bases"]:
        if name in SERIALIZABLE_ROOTS:
            return offset
        base = find_structure(structures, name)
        if base:
            inner = serializable_offset(structures, base)
            if inner is not None:
                return offset + inner
    return None


def field_at(structures, structure, offset):
    for field in structure["fields"]:
        if field["offset"] == offset and not field["name"].startswith("_vptr"):
            return structure, field
    for base_offset, name in structure["bases"]:
        base = find_structure(structures, name)
        if base and base_offset <= offset < base_offset + max(base["size"], 1):
            found = field_at(structures, base, offset - base_offset)
            if found:
                return found
    return None


def virtual_method(structures, structure, slot):
    pattern = re.compile(r"/\* vtable\[%d\] \*/ virtual .*? (\w+)\(" % slot)
    for line in structure["lines"]:
        match = pattern.search(line)
        if match:
            return match.group(1)
    for _, name in structure["bases"]:
        base = find_structure(structures, name)
        if base:
            found = virtual_method(structures, base, slot)
            if found:
                return found
    return None


def method_count(structures, structure, name):
    pattern = re.compile(r"[ *&]" + re.escape(name) + r"\(")
    count = sum(1 for line in structure["lines"] if pattern.search(line))
    for _, base_name in structure["bases"]:
        base = find_structure(structures, base_name)
        if base:
            count += method_count(structures, base, name)
    return count


def header_lines():
    if not HEADERS:
        for path in sorted((ROOT / "src").rglob("*.h")):
            HEADERS.append(path.read_text(errors="replace").split("\n"))
    return HEADERS


def class_body(name):
    short = name.split("::")[-1]
    pattern = re.compile(r"^\s*(class|struct) " + re.escape(short) + r"\b[^;]*$")
    for lines in header_lines():
        if short not in "\n".join(lines):
            continue
        for index, line in enumerate(lines):
            if not pattern.match(line) or "{" not in line:
                continue
            depth = 0
            for end in range(index, len(lines)):
                depth += lines[end].count("{") - lines[end].count("}")
                if depth <= 0:
                    return lines[index:end + 1]
    return []


def tree_method_count(owner, name):
    pattern = re.compile(r"[ *&]" + re.escape(name) + r"\s*\(")
    return sum(1 for line in class_body(owner) if pattern.search(line) and not line.strip().startswith("//"))


def resolve(structures, nodes):
    problems = []
    for node in nodes:
        if "owner" not in node:
            continue
        structure = find_structure(structures, node["owner"])
        if node["kind"] in ("ZDataProperty", "ZEnumProperty"):
            base = serializable_offset(structures, structure) or 0
            found = field_at(structures, structure, node["offset"] + base)
            if not found:
                problems.append(f"{node['name']}: no field at {node['offset']:#x} in {node['owner']}")
                continue
            declaring, field = found
            node["field"] = field["name"]
            node["field_type"] = field["declaration"][:field["declaration"].rindex(field["name"])].strip()
            node["serializable_field"] = serializable_offset(structures, declaring) is not None
            node["serializable_offset"] = base
        else:
            for key in ("get", "set"):
                pretty = node.get(key + "_pretty")
                if pretty:
                    node[key + "_method"] = pretty.split("(")[0].split("::")[-1]
                else:
                    node[key + "_method"] = virtual_method(structures, structure, node[key][0] // 4)
                if not node[key + "_method"]:
                    problems.append(f"{node['name']}: no method for {key} {node[key]} in {node['owner']}")
                    continue
                overloads = method_count(structures, structure, node[key + "_method"])
                overloads = max(overloads, tree_method_count(node["owner"], node[key + "_method"]))
                node[key + "_overloaded"] = overloads > 1
    return problems


def cxx_type(text):
    text = text.replace("short unsigned int", "unsigned short").replace("short int", "short")
    text = text.replace("long unsigned int", "unsigned long").replace("long int", "long")
    text = re.sub(r"\s*\*", " *", text)
    text = re.sub(r"\* \[", "*[", text)
    text = re.sub(r" \[", "[", text)
    while ">>" in text:
        text = text.replace(">>", "> >")
    return text


def template_argument(type_name):
    return type_name[type_name.index("<") + 1:type_name.rindex(">")].strip()


def split_array(type_name):
    match = re.match(r"^(.*?)((?:\[\d+\])+)$", type_name)
    if match:
        return match.group(1), match.group(2)
    return type_name, ""


def member_pointer_type(storage):
    base, suffix = split_array(storage)
    if suffix:
        return f"{base} (ZSerializableBase::*){suffix}"
    if base.endswith("*"):
        return f"{base}ZSerializableBase::*"
    return f"{base} ZSerializableBase::*"


def data_storage(argument):
    base, suffix = split_array(argument)
    return STORAGE.get(base, base) + suffix


def method_pointer_type(argument, constant):
    base, suffix = split_array(argument)
    base = VIRTUAL_STORAGE.get(base, base)
    prefix = "const " if constant else ""
    if suffix:
        return f"void (ZSerializableBase::*)({prefix}{base} (&){suffix})"
    return f"void (ZSerializableBase::*)({prefix}{base} &)"


def filter_expression(value):
    names = [name for bit, name in FILTERS if value & bit]
    if sum(bit for bit, _ in FILTERS if value & bit) != value or not names:
        raise ValueError(f"unknown filter {value}")
    return " | ".join(names)


def node_header(node):
    if node["node_name"]:
        raise ValueError(f"{node['name']} has a name pointer")
    following = f"&{node['next']}.m_Node" if node["next"] else "0"
    return f"{{ {following}, 0, {filter_expression(node['filter'])} }}"


def data_member(node):
    member = f"&{node['owner']}::{node['field']}"
    if node["kind"] == "ZEnumProperty":
        if not node["serializable_field"] or node["serializable_offset"]:
            field_type = node["field_type"]
            member = f"static_cast<{field_type} {node['owner']}::*>({member})"
            member = f"static_cast<{field_type} ZSerializableBase::*>({member})"
        return f"reinterpret_cast<EnumValue ZSerializableBase::*>({member})"
    target = member_pointer_type(data_storage(cxx_type(template_argument(node["type"]))))
    if not node["serializable_field"]:
        owner_target = target.replace("ZSerializableBase::*", f"{node['owner']}::*")
        member = f"static_cast<{owner_target}>({member})"
    return f"static_cast<{target}>({member})"


def method_member(node, key):
    argument = cxx_type(template_argument(node["type"]))
    target = method_pointer_type(argument, key == "set")
    member = f"&{node['owner']}::{node[key + '_method']}"
    if node[key + "_overloaded"]:
        member = f"static_cast<{target.replace('ZSerializableBase::*', node['owner'] + '::*')}>({member})"
    return f"static_cast<{target}>({member})"


def render_node(node, enum_values):
    kind = node["kind"]
    type_name = cxx_type(node["type"])
    head = f"{type_name} cProperties::{node['name']} = "
    if kind == "ZEnumEntry":
        previous = f"&{node['prev']}" if node["prev"] else "0"
        value = enum_values.get(node["name"], str(node["value"]))
        return [head + f"{{ {previous}, {value}, \"{node['string']}\" }};"]
    if kind == "ZEnumInfo":
        last = f"&{node['last']}" if node["last"] else "0"
        return [head + f"{{ {last}, \"{node['string']}\", {node['storage_size']} }};"]
    if kind == "ZDataProperty":
        return [head + f"{{ {node_header(node)}, &{node['table']}, {data_member(node)} }};"]
    if kind == "ZEnumProperty":
        return [head + f"{{ {node_header(node)}, &{node['table']}, {data_member(node)}, &{node['enum']} }};"]
    lines = [head + "{", f"    {node_header(node)}, &{node['table']},",
             f"    {method_member(node, 'get')},"]
    if kind == "ZVirtualEnumProperty":
        lines += [f"    {method_member(node, 'set')},", f"    &{node['enum']}"]
    else:
        lines += [f"    {method_member(node, 'set')}"]
    return lines + ["};"]


def render_record(record):
    if record["name"]:
        raise ValueError(f"{record['class']}::Info has a name pointer")
    first = f"&cProperties::{record['nodes'][0]}.m_Node" if record["nodes"] else "0"
    parent = f"&{record['super']}::Info" if record["super"] else "0"
    return [f"ZPropertyInfo {record['class']}::Info = {{ {first}, {parent}, 0 }};"]


def render_table(table):
    property_type = cxx_type(table["property"].replace("RTP::", ""))
    closing = " >" if property_type.endswith(">") else ">"
    return [f"tVirtualTable<{property_type}{closing} {table['name']} = {{ &{property_type}::Load, &{property_type}::Save }};"]


def render_tail(records, nodes, tables, enum_values, skipped):
    items = [(table["address"], "table", table) for table in tables]
    items += [(record["address"], "record", record) for record in records if record["class"] not in skipped]
    items += [(node["address"], "node", node) for node in nodes]
    lines = ["using namespace RTP;", ""]
    spans = []
    for _, kind, item in sorted(items, key=lambda entry: entry[0]):
        if kind == "table":
            rendered = render_table(item)
        elif kind == "record":
            lines.append("")
            rendered = render_record(item)
        else:
            rendered = render_node(item, enum_values)
        spans.append((len(lines) + 1, len(lines) + len(rendered), kind, item.get("name") or item.get("class")))
        lines += rendered
    return lines, spans


def render_header(nodes):
    lines = ["#ifndef OPENBLOOD_INCLUDE_HITMAN3_HITMAN3_CPROPERTIES_H",
             "#define OPENBLOOD_INCLUDE_HITMAN3_HITMAN3_CPROPERTIES_H", "",
             '#include "hitman3/hitman3/hm3properties.h"', "",
             "enum EPropertyFilter {"]
    lines += [f"    {name} = 1 << ISerializerStream::{content}," for (_, name), content in
              zip(FILTERS, ("CONTENT_LevelFile", "CONTENT_SavedGame", "CONTENT_SimpleRepack"))]
    lines[-1] = lines[-1].rstrip(",")
    lines += ["};", "", "struct cProperties {"]
    for node in sorted(nodes, key=lambda n: n["address"]):
        type_name = cxx_type(node["type"])
        if node["kind"] not in ("ZEnumEntry", "ZEnumInfo"):
            type_name = "RTP::" + type_name
        lines.append(f"    static {type_name} {node['name']};")
    lines += ["};", "", "#endif", ""]
    return "\n".join(lines)


def source_lines():
    lines = SOURCE.read_text().split("\n")
    for index, line in enumerate(lines):
        if TAIL_START.match(line):
            return lines[:index]
    return lines


def write_source(tail):
    head = source_lines()
    while head and not head[-1].strip():
        head.pop()
    text = "\n".join(head + [""] + tail).rstrip("\n") + "\n"
    SOURCE.write_text(text)
    return len(head) + 1


def include_lines():
    return [line for line in SOURCE.read_text().split("\n") if line.startswith("#include") and "cproperties.h" not in line]


def compile_probe(name, lines):
    SCRATCH.mkdir(parents=True, exist_ok=True)
    path = SCRATCH / name
    path.write_text("\n".join(lines) + "\n")
    output = SCRATCH / (name + ".o")
    result = subprocess.run([sys.executable, str(ROOT / "tools/compile_unit.py"), str(SOURCE.relative_to(ROOT)),
                             "--path", str(path.relative_to(ROOT)), "-o", str(output), "-v"],
                            cwd=ROOT, capture_output=True, text=True)
    return error_lines(result.stdout + result.stderr, path.name)


def joined_lines(log):
    lines = []
    for line in log.splitlines():
        if line.startswith("   ") and lines:
            lines[-1] += " " + line.strip()
        else:
            lines.append(line)
    return lines


def error_lines(log, file_name):
    failing = {}
    for line in joined_lines(log):
        match = re.match(r"^\S*?" + re.escape(file_name) + r":(\d+): (.*)$", line)
        if match and not match.group(2).startswith("warning"):
            failing.setdefault(int(match.group(1)), []).append(match.group(2))
    return failing


def enum_scopes(structures, info, owners):
    compiled = [name[len("TypeCompiler<"):-1] for name in structures if name.startswith("TypeCompiler<")]
    matches = [name for name in compiled if name == info or name.endswith("::" + info)]
    scoped = [name for name in matches if "::" in name and name.rsplit("::", 1)[0] in owners]
    chosen = scoped or [name for name in matches if name == info] or matches[:1]
    if chosen:
        return [chosen[0].rsplit("::", 1)[0] + "::" if "::" in chosen[0] else ""]
    return [""] + [owner + "::" for owner in owners]


def enumerator_counts():
    counts = {}
    inside = False
    for line in TYPES.read_text(errors="replace").split("\n"):
        if re.match(r"^enum \w+ \{$", line):
            inside = True
        elif line.startswith("};"):
            inside = False
        elif inside:
            match = re.match(r"^\t(\w+) = ", line)
            if match:
                counts[match.group(1)] = counts.get(match.group(1), 0) + 1
    return counts


def enum_entries(nodes):
    entries = {}
    for node in nodes:
        if node["kind"] == "ZEnumEntry":
            info = re.match(r"(NamespaceItem_\d+)_", node["name"]).group(1)
            entries.setdefault(info, []).append(node)
    return entries


def probe_enum_values(structures, nodes):
    counts = enumerator_counts()
    owners = {}
    for node in nodes:
        if node.get("enum") and node.get("owner"):
            owners.setdefault(node["enum"], []).append(node["owner"])
    infos = {node["name"]: node for node in nodes if node["kind"] == "ZEnumInfo"}
    plans = []
    for info, entries in sorted(enum_entries(nodes).items()):
        info_owners = list(dict.fromkeys(owners.get(info, [])))
        recorded = enum_scopes(structures, infos[info]["string"], info_owners)
        fallback = [scope for scope in [""] + [owner + "::" for owner in info_owners] if scope not in recorded]
        unique = any(counts.get(entry["name"][len(info) + 1:]) == 1 for entry in entries)
        plans.append((info, entries, recorded + (fallback if unique else [])))
    lines = include_lines() + [""]
    probes = {}
    for info, entries, scopes in plans:
        for scope in scopes:
            for entry in entries:
                expression = scope + entry["name"][len(info) + 1:]
                probes[(info, scope, entry["name"])] = len(lines) + 1
                lines.append(f"typedef char probe_{len(probes)}[({expression} == {entry['value']}) ? 1 : -1];")
    failing = compile_probe("enum_probe.cpp", lines)
    chosen = {}
    for info, entries, scopes in plans:
        for scope in scopes:
            if all(probes[(info, scope, entry["name"])] not in failing for entry in entries):
                for entry in entries:
                    chosen[entry["name"]] = scope + entry["name"][len(info) + 1:]
                break
    return chosen


def main():
    parser = argparse.ArgumentParser(description="Write the property records and nodes from the reference ELF")
    parser.add_argument("--dump", type=Path, help="write the records and nodes as JSON")
    parser.add_argument("--write", action="store_true", help="write cproperties.h and the hm3properties.cpp tail")
    parser.add_argument("--check", action="store_true", help="compile hm3properties.cpp and map errors to nodes")
    arguments = parser.parse_args()
    reference = load_reference()
    structures = parse_types()
    records, nodes, tables = read_records(reference, structures)
    problems = resolve(structures, nodes)
    if arguments.dump:
        arguments.dump.write_text(json.dumps({"records": records, "nodes": nodes, "tables": tables}, indent=1))
    for problem in problems:
        print(problem)
    print(f"{len(records)} records, {len(nodes)} nodes, {len(tables)} tables, {len(problems)} unresolved")
    if arguments.write:
        enum_values = probe_enum_values(structures, nodes)
        entries = sum(1 for node in nodes if node["kind"] == "ZEnumEntry")
        print(f"{len(enum_values)} of {entries} enum entries use a declared enumerator")
        skipped = {"RTP::cBase"}
        tail, spans = render_tail(records, nodes, tables, enum_values, skipped)
        HEADER.write_text(render_header(nodes))
        start = write_source(tail)
        (SCRATCH / "spans.json").write_text(json.dumps([[a + start - 1, b + start - 1, k, n] for a, b, k, n in spans]))
    if arguments.check:
        spans = json.loads((SCRATCH / "spans.json").read_text())
        log = subprocess.run([sys.executable, str(ROOT / "tools/compile_unit.py"), str(SOURCE.relative_to(ROOT)),
                              "-o", str(SCRATCH / "hm3properties.o"), "-v"], cwd=ROOT, capture_output=True, text=True)
        failing = error_lines(log.stdout + log.stderr, SOURCE.name)
        for line, messages in sorted(failing.items()):
            owner = next((f"{k} {n}" for a, b, k, n in spans if a <= line <= b), "")
            for message in messages:
                print(f"{line}: {owner}: {message}")
        print(f"{len(failing)} failing lines")


if __name__ == "__main__":
    main()
