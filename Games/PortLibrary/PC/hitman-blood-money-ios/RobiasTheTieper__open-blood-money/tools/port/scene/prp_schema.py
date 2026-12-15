"""The property graph and class registries the PRP reader needs, read from the recovered sources.

The release ELF keeps no property names (every cNode::m_Name is 0, and the PRP
stream is written without a dictionary), so a property is named after the
member or accessor pair the graph points at: `m_fSpeed` for a ZDataProperty,
`Matrix` for a ZVirtualProperty with GetMatrix/SetMatrix.

Sources read (all generated from or matching the original ELF):
- src/hitman3/hitman3/hm3properties.cpp, the tail after `using namespace RTP;`:
  every `ZPropertyInfo X::Info`, every cProperties::NamespaceItem_N property,
  ZEnumEntry and ZEnumInfo (tools/property_records.py writes it).
- every `ZFactoryProducer<Class> Name_Producer(ID, ZGEOMCLASSINFO("Name", ...))`
  (geometry classes, keyed by the SCompiledGeom::lGeomType id) and every
  `ZFactoryProducer<Class> Name_Producer("ControllerName", ...)` (controllers,
  keyed by the ControllerName string ZGEOM::AddEvent looks up).
"""
from dataclasses import dataclass, field
import json
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[3]
PROPERTIES_SOURCE = ROOT / "src/hitman3/hitman3/hm3properties.cpp"

FILTER_LevelFile = 1
FILTER_SavedGame = 2
FILTER_SimpleRepack = 4
FILTER_NAMES = {"FILTER_LevelFile": FILTER_LevelFile, "FILTER_SavedGame": FILTER_SavedGame,
                "FILTER_SimpleRepack": FILTER_SimpleRepack}


@dataclass
class PropertyDef:
    """One cProperties::NamespaceItem_N node of a class's property list."""
    item: str            # NamespaceItem_N
    kind: str            # ZDataProperty, ZVirtualProperty, ZEnumProperty, ZVirtualEnumProperty
    type: str            # C++ template argument, e.g. "float[3]", "ZGEOMREF", "REFTAB32"
    name: str            # member (m_fSpeed) or accessor stem (Matrix)
    owner: str           # class that declares the member or accessors
    filter: int
    next_item: str | None
    enum: str | None = None   # NamespaceItem_K of the ZEnumInfo, for enum properties

    @property
    def in_level_file(self):
        return bool(self.filter & FILTER_LevelFile)


@dataclass
class ClassInfo:
    """One ZPropertyInfo: the head of a property list and the super class."""
    name: str
    first: str | None
    super: str | None


@dataclass
class EnumInfo:
    item: str
    name: str
    size: int
    values: list = field(default_factory=list)


@dataclass
class Schema:
    classes: dict          # class name -> ClassInfo
    properties: dict       # NamespaceItem_N -> PropertyDef
    enums: dict            # NamespaceItem_N -> EnumInfo
    geom_classes: dict     # lGeomType id -> (C++ class, ZGEOMCLASSINFO name)
    controllers: dict      # ControllerName -> C++ class

    def chain(self, class_name):
        """The level-file properties RTP::LoadSerializable visits for a class, super classes first."""
        info = self.classes.get(class_name)
        if info is None:
            return None
        result = self.chain(info.super) if info.super else []
        if result is None:
            result = []
        item = info.first
        while item:
            prop = self.properties[item]
            if prop.in_level_file:
                result.append(prop)
            item = prop.next_item
        return result

    def lineage(self, class_name):
        names = []
        while class_name:
            names.append(class_name)
            info = self.classes.get(class_name)
            class_name = info.super if info else None
        return names


_STATEMENT = re.compile(r"^([A-Za-z_][^\n=;]*?)\s+((?:cProperties::)?[\w:]+)\s*=\s*\{(.*?)\};[ \t]*$", re.M | re.S)
_MEMBER = re.compile(r"&([\w:]+)::(\w+)\)")
_ITEM = re.compile(r"&(?:cProperties::)?(NamespaceItem_\w+?)(?:\.m_Node)?\b")


def _split_top(text):
    """Split an initializer body on commas outside braces, parentheses and angle-free text."""
    parts, depth, start = [], 0, 0
    for i, ch in enumerate(text):
        if ch in "{(":
            depth += 1
        elif ch in "})":
            depth -= 1
        elif ch == "," and depth == 0:
            parts.append(text[start:i].strip())
            start = i + 1
    parts.append(text[start:].strip())
    return parts


def _parse_filter(text):
    value = 0
    for part in text.split("|"):
        part = part.strip()
        if part in FILTER_NAMES:
            value |= FILTER_NAMES[part]
        elif part and part != "0":
            value |= int(part, 0)
    return value


def _accessor_stem(name):
    name = name.lstrip("_")
    for prefix in ("Get", "Set"):
        if name.startswith(prefix) and len(name) > 3:
            return name[3:]
    return name


def _load_properties(text):
    tail = text[text.index("using namespace RTP;"):]
    classes, properties, enums, entries = {}, {}, {}, {}
    classes["RTP::cBase"] = ClassInfo("RTP::cBase", None, None)
    for match in _STATEMENT.finditer(tail):
        ctype, name, body = match.group(1).strip(), match.group(2), match.group(3)
        if ctype == "ZPropertyInfo":
            cls = name[:-len("::Info")]
            first, sup, _ = _split_top(body)
            first_item = _ITEM.search(first)
            sup_match = re.match(r"&([\w:]+)::Info", sup)
            classes[cls] = ClassInfo(cls, first_item.group(1) if first_item else None,
                                     sup_match.group(1) if sup_match else None)
        elif ctype == "ZEnumEntry":
            prev, _value, label = _split_top(body)
            prev_item = _ITEM.search(prev)
            entries[name.split("::")[-1]] = (prev_item.group(1) if prev_item else None, label.strip('"'))
        elif ctype == "ZEnumInfo":
            last, label, size = _split_top(body)
            last_item = _ITEM.search(last)
            item = name.split("::")[-1]
            enums[item] = EnumInfo(item, label.strip('"'), int(size, 0), [last_item.group(1)] if last_item else [])
        elif name.startswith("cProperties::NamespaceItem_"):
            kind_match = re.match(r"(Z\w+Property)(?:<(.*)>)?$", ctype)
            if not kind_match:
                continue
            kind, ptype = kind_match.group(1), (kind_match.group(2) or "").strip()
            node, _table, *rest = _split_top(body)
            node_parts = _split_top(node.strip()[1:-1])
            next_item = _ITEM.search(node_parts[0])
            members = _MEMBER.findall(", ".join(rest))
            enum_item = None
            if kind in ("ZEnumProperty", "ZVirtualEnumProperty"):
                enum_ref = _ITEM.search(rest[-1])
                enum_item = enum_ref.group(1) if enum_ref else None
                ptype = ptype or "enum"
            if kind in ("ZVirtualProperty", "ZVirtualEnumProperty"):
                owner, accessor = members[-1] if members else ("?", "?")
                pname = _accessor_stem(accessor)
            else:
                owner, pname = members[-1] if members else ("?", "?")
            item = name.split("::")[-1]
            properties[item] = PropertyDef(item, kind, ptype, pname, owner, _parse_filter(node_parts[2]),
                                           next_item.group(1) if next_item else None, enum_item)
    for info in enums.values():
        values, item = [], info.values[0] if info.values else None
        while item:
            prev, label = entries[item]
            values.append(label)
            item = prev
        info.values = values[::-1]
    return classes, properties, enums


_GEOM_PRODUCER = re.compile(r"ZFactoryProducer<\s*([\w:]+)\s*>\s+\w+\s*\(\s*(0x[0-9a-fA-F]+|\w+)\s*,\s*"
                            r"ZGEOMCLASSINFO\(\s*\"([^\"]*)\"")
_ROUT_PRODUCER = re.compile(r"ZFactoryProducer<\s*([\w:]+)\s*>\s+\w+\s*\(\s*\"([^\"]*)\"")
_GEOMCLASS_ENUM = re.compile(r"\b(GEOMCLASS_\w+)\s*=\s*(0x[0-9a-fA-F]+|\d+)")


def _load_producers():
    geom, rout, symbols, pending = {}, {}, {}, []
    for path in list((ROOT / "src").rglob("*.h")) + list((ROOT / "src").rglob("*.cpp")):
        if "scripts" in path.parts:
            continue
        text = path.read_text(encoding="latin-1")
        if "GEOMCLASS_" in text:
            for sym, value in _GEOMCLASS_ENUM.findall(text):
                symbols[sym] = int(value, 0)
        if "ZFactoryProducer<" not in text:
            continue
        for cls, ident, label in _GEOM_PRODUCER.findall(text):
            pending.append((cls, ident, label))
        for cls, label in _ROUT_PRODUCER.findall(text):
            rout.setdefault(label, cls)
    for cls, ident, label in pending:
        value = int(ident, 0) if ident.startswith("0x") or ident.isdigit() else symbols.get(ident)
        if value is not None:
            geom.setdefault(value, (cls, label))
    return geom, rout


_SCHEMA = None


def load():
    """The schema, parsed once per process (about a second)."""
    global _SCHEMA
    if _SCHEMA is None:
        classes, properties, enums = _load_properties(PROPERTIES_SOURCE.read_text(encoding="latin-1"))
        geom, rout = _load_producers()
        _SCHEMA = Schema(classes, properties, enums, geom, rout)
    return _SCHEMA


# ---------------------------------------------------------------- script imports

SCRIPTS_SOURCE = ROOT / "src/scripts"
SIT_NAMES = ["byte", "short", "long", "float", "string", "ref"]   # SCRIPTIMPORT::m_SIT, scriptc.h (SIT_END = 6)


@dataclass
class ScriptInfo:
    """The import list of one SCRIPTCREATOR: what ZScriptC::PostLoad reads after the Name property."""
    name: str          # SCRIPTCREATOR::m_pName, e.g. M05_M05_Donutguard
    level: str         # src/scripts/<level> the module was found in
    imports: list      # (SIT type name, count) per SCRIPTIMPORT entry, SIT_END excluded
    names: list        # variable each SF.Input call fills, in read order (base scripts first)


_CREATOR = re.compile(r"const SCRIPTCREATOR __ob_script_\w+ = \{(.*?)\};", re.S)
_PROPERTIES = re.compile(r"static const SCRIPTIMPORT (\w+)\[\] = \{(.*?)\};", re.S)
_IMPORTS_FN = re.compile(r"^void (\w+)_Imports\(ScriptState \*pSS\) \{\n(.*?)^\}", re.S | re.M)
_SIT = re.compile(r"\{\s*SIT_(\w+)\s*,\s*(\d+)\s*\}")
_INPUT = re.compile(r"(\w+)_Imports\(pSS\);|SF\.Input\(([^;]*?),\s*(?:sizeof\([^;]*?\)|\d+)\);"
                    r"(?:\s*pScriptVariables->([\w\[\]]+) = importedValue;)?")


def script_key(name):
    """FindScript's comparison key: '/' and '\' become '_', case folded."""
    return name.replace("/", "_").replace("\\", "_").lower()


def _input_name(target, assigned):
    if assigned:
        return assigned
    match = re.search(r"->([\w]+(?:\[[^\]]*\])?)\s*$", target.strip().lstrip("&"))
    if match:
        return match.group(1)
    offset = re.search(r"\+\s*\(?(\d+)\)?", target)
    return f"var_{int(offset.group(1)) if offset else 0:x}"


def _load_scripts():
    scripts = {}
    manifest_path = SCRIPTS_SOURCE / "shared-scripts.json"
    shared = json.loads(manifest_path.read_text()) if manifest_path.exists() else {}
    for level_dir in sorted(p for p in SCRIPTS_SOURCE.iterdir() if p.is_dir() and p.name != "Alllevels"):
        functions, creators, properties = {}, [], {}
        paths = sorted(level_dir.glob("*.c")) + [
            SCRIPTS_SOURCE / "Alllevels" / f"{stem}.c" for stem in shared.get(level_dir.name, ())
        ]
        for path in paths:
            text = path.read_text(encoding="latin-1")
            for fname, body in _IMPORTS_FN.findall(text):
                functions[fname] = body
            for pname, body in _PROPERTIES.findall(text):
                properties[pname] = [(SIT_NAMES[["BYTE", "SHORT", "LONG", "FLOAT", "STRING", "REF"].index(t)], int(c))
                                     for t, c in _SIT.findall(body) if t != "END"]
            for body in _CREATOR.findall(text):
                fields = _split_top(body)
                creators.append(fields)

        def names_of(fname, depth=0):
            out = []
            for call, target, assigned in _INPUT.findall(functions.get(fname, "")):
                if call:
                    out.extend(names_of(call, depth + 1) if depth < 16 else [])
                else:
                    out.append(_input_name(target, assigned))
            return out

        for fields in creators:
            name = fields[0].strip('"')
            imports_fn = fields[9].strip()
            prop_list = properties.get(fields[13].strip(), []) if len(fields) > 13 else []
            fname = imports_fn[:-len("_Imports")] if imports_fn.endswith("_Imports") else None
            names, seen = [], {}
            for label in (names_of(fname) if fname else []):
                seen[label] = seen.get(label, 0) + 1
                names.append(label if seen[label] == 1 else f"{label}#{seen[label]}")
            info = ScriptInfo(name, level_dir.name, prop_list, names)
            scripts.setdefault(script_key(name), info)
    return scripts


_SCRIPTS = None


def scripts():
    """script_key(name) -> ScriptInfo for every SCRIPTCREATOR in src/scripts."""
    global _SCRIPTS
    if _SCRIPTS is None:
        _SCRIPTS = _load_scripts()
    return _SCRIPTS
