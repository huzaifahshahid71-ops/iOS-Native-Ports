#!/usr/bin/env python3
import argparse
import json
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
HEADER = ROOT / "src/engine/ScriptInterfaces/scriptinterfaces.h"
OUTPUT = ROOT / "port/engine/ScriptInterfaces/_sdl/scriptthunkssdl.cpp"
GUARD = "#define OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_SCRIPTINTERFACES_H\n"
TABLE = "void *ScriptInterfaces["

INTEGER_REGISTERS = 8
FLOAT_REGISTERS = 8
REF_ARRAY_LIMIT = 256
TEXT_SIZE = 1024

ENUMS = [
    "eAttackStyle",
    "eAudioEvent",
    "eAudioType",
    "eCharacterType",
    "eDirection",
    "eEventCameraPosition",
    "eEventCameraType",
    "eFriskOp",
    "eInterestlevel",
    "eMeta",
    "eMood",
    "eMoveSet",
    "eNeed",
    "eScriptPathType",
    "eWeaponType",
]

ARGUMENT_KINDS = {
    "REF": "word",
    "int": "word",
    "unsigned char": "word",
    "char": "word",
    "anim": "word",
    "float": "float",
    "v3": "value",
    "sCover": "value",
    "v3 &": "reference",
    "sCover &": "reference",
    "int &": "reference",
    "const char *": "string",
    "REF &": "ref reference",
    "ZSC_EVENT": "event",
    "sGQCTask": "task",
}

RETURN_KINDS = {
    "void": "void",
    "REF": "ref",
    "int": "word",
    "unsigned char": "word",
    "anim": "word",
    "float": "float",
    "v3": "memory",
    "sCover": "memory",
    "sDifficultySettings": "memory",
}

REF_ARRAYS = {
    "Zhm3Actor__Getvisibleprojectileweapons": ("array", "capacity"),
    "Scene__Getgeomsinsidebox": ("GeomArray", "capacity"),
    "Scene__Getactorsinbox": ("ActorArray", "capacity"),
}

STRUCT_HEADERS = [
    "hitman3/background/hm3coverpoint.h",
    "hitman3/characters/guardquartercontroller.h",
    "hitman3/levelcontrol/levelcontrolbase.h",
]

SIZE_CHECKS = [
    ("v3", "0xc"),
    ("sCover", "0x24"),
    ("sDifficultySettings", "0xa4"),
]

RESERVED_NAMES = {"pCall", "Call", "result", "pResult", "szText", "Arguments"}

# The engine discards the text of these; the port also writes it to the log,
# which is where a script built with the SDK reports what it does.
LOGGED_TEXT = {"Print": "SDL_LOG_PRIORITY_INFO", "Warning": "SDL_LOG_PRIORITY_WARN", "Error": "SDL_LOG_PRIORITY_ERROR"}

PRELUDE = """
enum {
    SCRIPT_INTERFACE_COUNT = %(count)d,
    SCRIPT_REF_ARRAY_LIMIT = %(ref_array_limit)d
};

struct ScriptTask {
    uint32 m_lType;
    uint32 m_rTarget;
};

static void ScriptAbort(const char *pszName, const char *pszProblem, unsigned long long lValue)
{
    SDL_LogCritical(SDL_LOG_CATEGORY_APPLICATION, "%%s: %%s (0x%%llx)", pszName, pszProblem, lValue);
    abort();
}

static uint32 ScriptNarrowRef(REF rValue, const char *pszName)
{
    if (rValue > 0xffffffffu)
        ScriptAbort(pszName, "REF does not fit a script's 32-bit REF", rValue);
    return (uint32)rValue;
}

static int ScriptRefArrayCount(int lCapacity, const char *pszName)
{
    if (lCapacity > SCRIPT_REF_ARRAY_LIMIT)
        ScriptAbort(pszName, "REF array capacity exceeds the thunk limit", lCapacity);
    if (lCapacity < 0)
        return 0;
    return lCapacity;
}

static void ScriptRefsFromScript(REF *pRefs, const uint32 *pSlots, int lCount)
{
    for (int i = 0; i < lCount; i++)
        pRefs[i] = pSlots[i];
}

static void ScriptRefsToScript(uint32 *pSlots, const REF *pRefs, int lCount, const char *pszName)
{
    for (int i = 0; i < lCount; i++)
        pSlots[i] = ScriptNarrowRef(pRefs[i], pszName);
}

static ZSC_EVENT ScriptEventFromCall(const ScriptCall *pCall, int lSlot)
{
    ZSC_EVENT event;
    event.zmsg = (ZMSG)pCall->m_aIntegers[lSlot];
    event.pData = pCall->m_apData[lSlot];
    return event;
}

static sGQCTask ScriptTaskFromCall(const ScriptCall *pCall, int lSlot)
{
    sGQCTask task;
    task.type = (eGQCTaskType)(uint32)pCall->m_aIntegers[lSlot];
    task.rtarget = (uint32)(pCall->m_aIntegers[lSlot] >> 32);
    return task;
}
"""

INSTALLER = """
const ScriptInterface g_aScriptInterfaces[SCRIPT_INTERFACE_COUNT] = {
%(interfaces)s
};

const int g_lScriptInterfaces = SCRIPT_INTERFACE_COUNT;
"""


def fail(message):
    sys.exit(f"script_thunks.py: {message}")


def normalise_type(text):
    text = re.sub(r"\s+", " ", text.strip())
    text = re.sub(r"\s*([*&])", r" \1", text)
    return text


def split_header(source):
    if GUARD not in source or TABLE not in source:
        fail(f"{HEADER} does not have the expected guard and table")
    body = source.split(GUARD, 1)[1]
    declarations, table = body.split(TABLE, 1)
    return declarations, table


def parse_parameter(function, text):
    text = text.strip()
    if text == "...":
        return {"type": "...", "name": None}
    match = re.match(r"^(.*?[\s*&])(\w+)$", text)
    if not match or not match.group(1).strip():
        fail(f"{function}: cannot read parameter '{text}'")
    return {"type": normalise_type(match.group(1)), "name": match.group(2)}


def parse_declarations(text):
    functions = []
    for line in text.splitlines():
        line = line.strip()
        if not line or line.startswith("#") or line.startswith("struct ") or line.startswith("typedef "):
            continue
        match = re.match(r"^(.+?)\b(\w+)\s*\((.*)\);$", line)
        if not match:
            fail(f"cannot read declaration '{line}'")
        name = match.group(2)
        parameters = []
        if match.group(3).strip() not in ("", "void"):
            parameters = [parse_parameter(name, part) for part in match.group(3).split(",")]
        functions.append({"name": name, "return": normalise_type(match.group(1)), "parameters": parameters})
    return functions


def parse_table(text):
    match = re.match(r"^(\d+)\]\s*=\s*\{(.*?)\};", text, re.S)
    if not match:
        fail("cannot read the ScriptInterfaces table")
    entries = re.findall(r"\(void \*\)(\w+)", match.group(2))
    if len(entries) != int(match.group(1)):
        fail(f"table declares {match.group(1)} entries but lists {len(entries)}")
    return entries


def argument_kind(function, type_name):
    if type_name in ENUMS:
        return "enum"
    if type_name in ARGUMENT_KINDS:
        return ARGUMENT_KINDS[type_name]
    fail(f"{function}: no thunk rule for argument type '{type_name}'")


def return_kind(function, type_name):
    if type_name in ENUMS:
        return "word"
    if type_name in RETURN_KINDS:
        return RETURN_KINDS[type_name]
    fail(f"{function}: no thunk rule for return type '{type_name}'")


def assign_slots(function):
    name = function["name"]
    integer = 1 if return_kind(name, function["return"]) == "memory" else 0
    floating = 0
    slots = []
    for parameter in function["parameters"]:
        if parameter["type"] == "...":
            slots.append(("varargs", integer))
            continue
        if parameter["name"] in RESERVED_NAMES:
            fail(f"{name}: parameter name '{parameter['name']}' collides with a thunk local")
        if argument_kind(name, parameter["type"]) == "float":
            if floating >= FLOAT_REGISTERS:
                fail(f"{name}: float argument {floating} would be passed on the stack")
            slots.append(("float", floating))
            floating += 1
        else:
            slots.append(("integer", integer))
            integer += 1
    return slots


def base_type(type_name):
    return type_name[:-2] if type_name.endswith(" &") else type_name


def slot_name(name):
    return "p" + name[0].upper() + name[1:] + "Slot"


def array_name(name):
    return "a" + name[0].upper() + name[1:]


def count_name(name):
    return "l" + name[0].upper() + name[1:] + "Count"


def argument_lines(function, parameter, slot, arrays):
    name = parameter["name"]
    type_name = parameter["type"]
    kind = argument_kind(function["name"], type_name)
    if kind == "float":
        return [f"float {name} = pCall->m_aFloats[{slot[1]}];"], name, []
    word = f"(uint32)pCall->m_aIntegers[{slot[1]}]"
    pointer = f"ScriptCallPointer(pCall, {slot[1]})"
    if kind == "word" and type_name == "REF":
        return [f"REF {name} = {word};"], name, []
    if kind in ("word", "enum"):
        return [f"{type_name} {name} = ({type_name}){word};"], name, []
    if kind == "value":
        return [f"{type_name} {name} = *(const {type_name} *){pointer};"], name, []
    if kind == "reference":
        base = base_type(type_name)
        return [f"{base} &{name} = *({base} *){pointer};"], name, []
    if kind == "string":
        return [f"const char *{name} = (const char *){pointer};"], name, []
    if kind == "event":
        payload = f"{name}Payload"
        return ([f"ScriptPayload {payload};", f"ZSC_EVENT {name} = ScriptEventFromCall(pCall, {slot[1]});",
                 f"{name}.pData = ScriptPayloadFromScript({name}.zmsg, {name}.pData, &{payload});"],
                name,
                [f"ScriptPayloadBackToScript(&{payload});"])
    if kind == "task":
        return [f"sGQCTask {name} = ScriptTaskFromCall(pCall, {slot[1]});"], name, []
    if kind == "ref reference" and name in arrays:
        return [f"uint32 *{slot_name(name)} = (uint32 *){pointer};"], f"{array_name(name)}[0]", []
    if kind == "ref reference":
        cell = slot_name(name)
        return ([f"uint32 *{cell} = (uint32 *){pointer};", f"REF {name} = *{cell};"],
                name,
                [f'*{cell} = ScriptNarrowRef({name}, "{function["name"]}");'])
    fail(f"{function['name']}: no thunk rule for argument kind '{kind}'")


def array_lines(function, arrays):
    before = []
    after = []
    quoted = '"' + function["name"] + '"'
    for name, capacity in arrays.items():
        before.append(f"REF {array_name(name)}[SCRIPT_REF_ARRAY_LIMIT];")
        before.append(f"int {count_name(name)} = ScriptRefArrayCount({capacity}, {quoted});")
        before.append(f"ScriptRefsFromScript({array_name(name)}, {slot_name(name)}, {count_name(name)});")
        after.append(f"ScriptRefsToScript({slot_name(name)}, {array_name(name)}, {count_name(name)}, {quoted});")
    return before, after


def function_arrays(function):
    if function["name"] not in REF_ARRAYS:
        return {}
    array, capacity = REF_ARRAYS[function["name"]]
    names = [parameter["name"] for parameter in function["parameters"]]
    types = {parameter["name"]: parameter["type"] for parameter in function["parameters"]}
    if types.get(array) != "REF &" or types.get(capacity) != "int":
        fail(f"{function['name']}: REF array rule does not match its parameters {names}")
    return {array: capacity}


def thunk(function):
    """The engine side of an interface: reads the arguments from the call record and calls the engine."""
    name = function["name"]
    kind = return_kind(name, function["return"])
    slots = assign_slots(function)
    arrays = function_arrays(function)
    lines = []
    after = []
    arguments = []
    for parameter, slot in zip(function["parameters"], slots):
        if slot[0] == "varargs":
            if not arguments or function["parameters"][len(arguments) - 1]["type"] != "const char *":
                fail(f"{name}: varargs must follow a const char * format")
            text = arguments.pop()
            if name in LOGGED_TEXT:
                lines.append(f'SDL_LogMessage(SDL_LOG_CATEGORY_APPLICATION, {LOGGED_TEXT[name]}, "script: %s", {text});')
            arguments += ['"%s"', text]
            continue
        declared, argument, restored = argument_lines(function, parameter, slot, arrays)
        lines += declared
        arguments.append(argument)
        after += restored
    before_call, after_call = array_lines(function, arrays)
    lines += before_call
    after = after_call + after
    call = f"{name}({', '.join(arguments)})"
    if kind == "memory":
        lines.append(f"*({function['return']} *)ScriptCallPointer(pCall, 0) = {call};")
        lines += after
        lines.append("pCall->m_lResult = pCall->m_aIntegers[0];")
    elif kind == "void":
        lines.append(f"{call};")
        lines += after
    elif not after:
        lines.append(result_statement(name, kind, call))
    else:
        lines.append(f"{function['return']} result = {call};")
        lines += after
        lines.append(result_statement(name, kind, "result"))
    body = "".join(f"    {line}\n" for line in lines)
    return f"static void ScriptThunk_{name}(ScriptCall *pCall)\n{{\n{body}}}\n"


def result_statement(name, kind, value):
    if kind == "ref":
        return f'pCall->m_lResult = ScriptNarrowRef({value}, "{name}");'
    if kind == "float":
        return f"pCall->m_fResult = {value};"
    return f"pCall->m_lResult = (uint32)({value});"


SCRIPT_TYPES = {"REF": "uint32", "int": "int", "unsigned char": "unsigned char", "char": "char", "anim": "anim",
                "float": "float", "const char *": "const char *", "v3": "const v3 *", "sCover": "const sCover *",
                "v3 &": "v3 *", "sCover &": "sCover *", "int &": "int *", "REF &": "uint32 *",
                "ZSC_EVENT": "ZSC_EVENT", "sGQCTask": "ScriptTask"}


def script_type(type_name):
    """A parameter's type as a native script passes it (decompiled.h's ScriptImportsTable)."""
    if type_name in ENUMS:
        return type_name
    return SCRIPT_TYPES[type_name]


def record_type(kind):
    if kind == "float":
        return "SCRIPT_TYPE_FLOAT"
    if kind in ("event", "task"):
        return "SCRIPT_TYPE_WIDE"
    if kind in ("value", "reference", "string", "ref reference"):
        return "SCRIPT_TYPE_POINTER"
    return "SCRIPT_TYPE_WORD"


def record_types(function):
    name = function["name"]
    types = ["SCRIPT_TYPE_POINTER"] if return_kind(name, function["return"]) == "memory" else []
    types += [record_type(argument_kind(name, parameter["type"]))
              for parameter in function["parameters"] if parameter["type"] != "..."]
    return types


def adapter(function, index):
    """The script side of an interface: what a script's ScriptImports entry calls."""
    name = function["name"]
    kind = return_kind(name, function["return"])
    slots = assign_slots(function)
    parameters = []
    lines = ["ScriptCall Call;", "memset(&Call, 0, sizeof(Call));"]
    if kind == "memory":
        parameters.append(f"{function['return']} *pResult")
        lines.append("ScriptCallAddress(&Call, 0, pResult);")
    previous = None
    for parameter, slot in zip(function["parameters"], slots):
        if slot[0] == "varargs":
            parameters.append("...")
            lines[2:2] = ["char szText[SCRIPT_TEXT_SIZE];", "va_list Arguments;"]
            lines += [f"va_start(Arguments, {previous['name']});",
                      f"vsnprintf(szText, sizeof(szText), {previous['name']}, Arguments);",
                      "va_end(Arguments);",
                      f"ScriptCallAddress(&Call, {previous_slot[1]}, szText);"]
            continue
        parameter_name = parameter["name"]
        parameters.append(f"{script_type(parameter['type'])} {parameter_name}")
        argument = argument_kind(name, parameter["type"])
        if argument == "float":
            lines.append(f"Call.m_aFloats[{slot[1]}] = {parameter_name};")
        elif argument == "event":
            lines.append(f"Call.m_aIntegers[{slot[1]}] = {parameter_name}.zmsg;")
            lines.append(f"Call.m_apData[{slot[1]}] = {parameter_name}.pData;")
        elif argument == "task":
            lines.append(f"Call.m_aIntegers[{slot[1]}] = {parameter_name}.m_lType | "
                         f"(uint64){parameter_name}.m_rTarget << 32;")
        elif record_type(argument) == "SCRIPT_TYPE_POINTER":
            lines.append(f"ScriptCallAddress(&Call, {slot[1]}, {parameter_name});")
        else:
            lines.append(f"ScriptCallWord(&Call, {slot[1]}, (int32){parameter_name});")
        previous, previous_slot = parameter, slot
    lines.append(f"ScriptDispatch(&g_aScriptInterfaces[{index}], &Call);")
    if kind == "float":
        result = "float"
        lines.append("return Call.m_fResult;")
    elif kind in ("void", "memory"):
        result = "void"
    else:
        result = script_type(function["return"])
        lines.append(f"return ({result})Call.m_lResult;")
    body = "".join(f"    {line}\n" for line in lines)
    return f"static {result} ScriptAdapter_{name}({', '.join(parameters) or 'void'})\n{{\n{body}}}\n"


SIGNATURE_LETTERS = {"word": "w", "enum": "w", "float": "f", "string": "s", "value": "p", "reference": "p",
                     "ref reference": "p", "event": "p", "task": "p"}
RETURN_LETTERS = {"void": "v", "ref": "w", "word": "w", "float": "f", "memory": "m"}


def signature_letters(function):
    """The interface's signature as the Lua mod runtime reads it
    (ScriptInterface::m_pszSignature): the return, then one letter per
    parameter."""
    name = function["name"]
    letters = [RETURN_LETTERS[return_kind(name, function["return"])]]
    for parameter in function["parameters"]:
        if parameter["type"] == "...":
            letters.append("v")
        else:
            letters.append(SIGNATURE_LETTERS[argument_kind(name, parameter["type"])])
    return "".join(letters)


def interface_entry(function):
    name = function["name"]
    types = record_types(function)
    results = 0 if return_kind(name, function["return"]) in ("void", "memory") else 1
    result = ["SCRIPT_TYPE_FLOAT" if return_kind(name, function["return"]) == "float" else "SCRIPT_TYPE_WORD"]

    return (f'    {{"{name}", ScriptThunk_{name}, (void *)ScriptAdapter_{name}, s_aTypes_{name}, '
            f'{len(types)}, {results}, "{signature_letters(function)}"}}'), \
        f"static const uint8 s_aTypes_{name}[] = {{{', '.join(types + result)}}};"


def load_interfaces():
    declarations, table = split_header(HEADER.read_text())
    functions = parse_declarations(declarations)
    entries = parse_table(table)
    by_name = {}
    for function in functions:
        if function["name"] in by_name:
            fail(f"{function['name']} is declared twice")
        by_name[function["name"]] = function
    for entry in entries:
        if entry not in by_name:
            fail(f"table entry {entry} has no declaration")
    return declarations, [by_name[entry] for entry in entries]


def generate():
    declarations, interfaces = load_interfaces()
    parts = ['#include "engine/zstdlib/_sdl/scriptcallsdl.h"\n#include "openblood/crt.h"\n'
             '#include <SDL3/SDL.h>\n#include <stdarg.h>\n']
    parts.append("".join(f'#include "{header}"\n' for header in STRUCT_HEADERS))
    parts.append(declarations.strip() + "\n")
    parts.append("".join(f"typedef char check_script_{name.lower()}_size[(sizeof({name}) == {size}) ? 1 : -1];\n"
                         for name, size in SIZE_CHECKS))
    parts.append(PRELUDE % {"count": len(interfaces), "ref_array_limit": REF_ARRAY_LIMIT})
    parts.append("\n".join(thunk(function) for function in interfaces))
    parts.append("extern const ScriptInterface g_aScriptInterfaces[SCRIPT_INTERFACE_COUNT];\n")
    parts.append("\n".join(adapter(function, index) for index, function in enumerate(interfaces)))
    entries = [interface_entry(function) for function in interfaces]
    parts.append("\n".join(table for _, table in entries) + "\n")
    parts.append(INSTALLER % {"interfaces": ",\n".join(entry for entry, _ in entries)})
    return "\n".join(parts)


def debug_location(text):
    match = re.match(r"/\* (\w+) (\d+) \*/", text.strip())
    if not match:
        return None
    register = int(match.group(2))
    if 4 <= register <= 11:
        return ("integer", register - 4)
    if 50 <= register <= 57:
        return ("float", register - 50)
    return None


def entry_reads(code):
    import rabbitizer
    words = [word for (word,) in struct.iter_unpack("<I", code)]
    written = {"integer": set(), "float": set()}
    read = {"integer": set(), "float": set()}
    clobber = False
    for word in words:
        instruction = rabbitizer.Instruction(word, vram=0, category=rabbitizer.InstrCategory.R5900)
        operands = [("Rs", "integer"), ("Rt", "integer"), ("Rd", "integer"), ("Fs", "float"), ("Ft", "float"), ("Fd", "float")]
        for operand, bank in operands:
            if getattr(instruction, "reads" + operand)():
                register = getattr(instruction, operand.lower()).value
                if register not in written[bank]:
                    read[bank].add(register)
        for operand, bank in operands:
            if getattr(instruction, "modifies" + operand)():
                written[bank].add(getattr(instruction, operand.lower()).value)
        if clobber:
            written["integer"].update(range(1, 16))
            written["integer"].update((24, 25, 31))
            written["float"].update(range(0, 20))
        clobber = instruction.isFunctionCall()
    return {"integer": {register - 4 for register in read["integer"] if 4 <= register <= 11},
            "float": {register - 12 for register in read["float"] if 12 <= register <= 19}}


def expected_slots(function):
    slots = {"integer": set(), "float": set()}
    if return_kind(function["name"], function["return"]) == "memory":
        slots["integer"].add(0)
    for slot in assign_slots(function):
        if slot[0] == "varargs":
            slots["integer"].update(range(slot[1], INTEGER_REGISTERS))
        else:
            slots[slot[0]].add(slot[1])
    return slots


def check_function(function, row, code, problems, totals):
    name = function["name"]
    match = re.match(r"^(.*?)\b" + name + r"\((.*)\)$", row["signature"])
    if not match:
        problems.append(f"{name}: cannot read debug signature {row['signature']}")
        return
    debug_return = normalise_type(match.group(1))
    if debug_return != function["return"]:
        problems.append(f"{name}: header returns {function['return']}, debug record {debug_return}")
    debug_parameters = [part for part in re.split(r",\s*(?=/\*)", match.group(2)) if part.strip()]
    named = [parameter for parameter in function["parameters"] if parameter["type"] != "..."]
    if len(debug_parameters) != len(named):
        problems.append(f"{name}: header has {len(named)} parameters, debug record {len(debug_parameters)}")
        return
    reads = entry_reads(code)
    expected = expected_slots(function)
    for bank in ("integer", "float"):
        for slot in sorted(reads[bank] - expected[bank]):
            problems.append(f"{name}: reads {bank} argument register {slot} that no parameter uses")
        totals["read"] += len(reads[bank] & expected[bank])
        totals["unread"] += len(expected[bank] - reads[bank])
    if return_kind(name, function["return"]) == "memory" and 0 not in reads["integer"]:
        problems.append(f"{name}: returns {function['return']} but never reads the result pointer in $4")
    for parameter, slot, debug in zip(named, assign_slots(function), debug_parameters):
        location = debug_location(debug)
        if location is None:
            continue
        if location == slot:
            totals["debug"] += 1
        elif slot[1] in reads[slot[0]] and location[0] == slot[0] and location[1] > slot[1]:
            totals["moved"] += 1
        else:
            problems.append(f"{name}: {parameter['name']} assigned {slot}, debug record {location}")


def check_interfaces(interfaces):
    sys.path.insert(0, str(ROOT / "tools"))
    from matching.elf import ELF
    from matching.hybrid import text_section
    tree = json.loads((ROOT / "tools/config/source-tree.json").read_text())
    reference = ELF(ROOT / tree["reference"])
    text = text_section(reference)
    rows = {}
    for row in tree["ranges"] + tree["reference_ranges"]:
        if row["kind"] == "function":
            rows.setdefault(row["display_name"], []).append(row)
    problems = []
    totals = {"read": 0, "unread": 0, "debug": 0, "moved": 0}
    for function in interfaces:
        found = rows.get(function["name"], [])
        if len(found) != 1 or not found[0].get("signature"):
            problems.append(f"{function['name']}: {len(found)} reference functions with a debug signature")
            continue
        code = reference.slice(text.offset + found[0]["address"] - text.address, found[0]["size"])
        check_function(function, found[0], code, problems, totals)
    for problem in problems:
        print(problem)
    print(f"{len(interfaces)} interfaces: {totals['read']} argument registers read at entry by the original, "
          f"{totals['unread']} never read, {totals['debug']} placed by the debug record, "
          f"{totals['moved']} recorded after a move to a later register, {len(problems)} problems")
    return 1 if problems else 0


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--check", action="store_true")
    parser.add_argument("--output", type=Path, default=OUTPUT)
    args = parser.parse_args()
    if args.check:
        return check_interfaces(load_interfaces()[1])
    text = generate()
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(text)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
