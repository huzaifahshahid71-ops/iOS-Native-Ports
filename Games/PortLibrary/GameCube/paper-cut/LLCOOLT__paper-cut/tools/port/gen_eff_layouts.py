#!/usr/bin/env python3
"""The effects' data layouts for the in-between frames (docs/FRAME_INTERPOLATION.md, step 3).

Above 60 Hz the port blends each effect's own data (EffectEntry.userdata) between two game frames. Only the words
the game declares f32 (f32, Vec, Mtx, arrays and structs of them) may be blended: a packed colour, a flag word or
an id blended as a float draws garbage for an in-between frame. This reads each effect file's structs and the
code that sets an effect up (`e->userdata = work; e->callback = fn;`, the allocation's size) and writes, at the end
of the file, a table of the f32 runs per callback, built by the compiler with offsetof from the same structs, so it
can't drift from them (port/include/port/eff_layout.h, port/src/common/eff_layout_pc.c).

    python tools/port/gen_eff_layouts.py           # rewrite the blocks
    python tools/port/gen_eff_layouts.py --check   # fail if a block is out of date
    python tools/port/gen_eff_layouts.py --report  # list every callback and its layout

An effect the script can't place (a raw allocation it can't read, a callback it can't tie to a struct) gets no
table and is drawn as the game frame has it: never blended by guess.
"""
import argparse
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
EFFECT_DIRS = [ROOT / "src/effect", ROOT / "src/effect/n64"]

BEGIN = "/* gen_eff_layouts.py: begin */"
END = "/* gen_eff_layouts.py: end */"

FLOAT_TYPES = {"f32", "float", "Vec", "Mtx", "Mtx44", "Mtx43", "Quaternion", "Mtx23", "Vec2", "f32x2"}
NONFLOAT_TYPES = {
    "s8", "u8", "s16", "u16", "s32", "u32", "s64", "u64", "f64", "double", "int", "unsigned", "char", "short",
    "long", "BOOL", "bool", "GXColor", "GXColorS10", "GXTexObj", "GXTlutObj", "S16Vec", "CameraId", "size_t",
}
# (the type an effect's data is set up as, a type its callbacks read it as): checked by hand to hold their f32s at
# the same offsets (a header that mirrors the particles after it, an array of the elements, the same struct twice)
SAME_FLOATS = {
    ("EffSparkWork", "EffSparkParticle"),
    ("EffAkariChargeN64Work", "EffAkariChargeN64Elem"),
    ("effKemuri1EWork", "effKemuri1MWork"),
    ("effKemuri1EWork", "effKemuri1Work"),
    ("EffPeachDustWork", "EffPeachDustParticle"),
}
ALLOC_RE =re.compile(r"\b(__memAlloc|_mapAlloc|smartAlloc|effAlloc)\s*\(")


def strip_comments(text):
    text = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"), text, flags=re.S)
    text = re.sub(r"//[^\n]*", "", text)
    text = re.sub(r'"(?:\\.|[^"\\\n])*"', '""', text)
    return re.sub(r"'(?:\\.|[^'\\\n])+'", "' '", text)


def first_branches(text):
    """text with only the first branch of each #if kept (the functions' braces then balance)"""
    out, stack = [], []  # stack: is this level's current branch kept
    for line in text.split("\n"):
        s = line.strip()
        if re.match(r"#\s*if", s):
            stack.append(not stack or stack[-1])
            out.append("")
        elif re.match(r"#\s*(else|elif)", s):
            if stack:
                stack[-1] = False
            out.append("")
        elif re.match(r"#\s*endif", s):
            if stack:
                stack.pop()
            out.append("")
        else:
            out.append(line if not stack or stack[-1] else "")
    return "\n".join(out)


def match_brace(text, i, open_ch="{", close_ch="}"):
    """index just past the bracket matching text[i]"""
    depth = 0
    for j in range(i, len(text)):
        if text[j] == open_ch:
            depth += 1
        elif text[j] == close_ch:
            depth -= 1
            if depth == 0:
                return j + 1
    raise ValueError("unbalanced")


def split_top(s, sep=","):
    out, depth, cur = [], 0, ""
    for ch in s:
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth -= 1
        if ch == sep and depth == 0:
            out.append(cur)
            cur = ""
        else:
            cur += ch
    out.append(cur)
    return out


class Field:
    def __init__(self, kind, type_=None, name=None, array=False, directive=None):
        self.kind = kind  # "field" or "directive"
        self.type = type_
        self.name = name
        self.array = array
        self.directive = directive


def parse_struct_body(body):
    fields = []
    stmt = ""
    for line in body.split("\n"):
        s = line.strip()
        if s.startswith("#"):
            fields.append(Field("directive", directive=s))
            continue
        stmt += " " + s
        while ";" in stmt:
            one, stmt = stmt.split(";", 1)
            one = one.strip()
            if not one:
                continue
            m = re.match(r"^((?:(?:const|volatile|struct|unsigned|signed)\s+)*)(\w+)\s*(.*)$", one, re.S)
            if not m:
                raise ValueError("field: " + one)
            base = m.group(2)
            if m.group(1).strip().startswith("unsigned") and base in ("int", "char", "short", "long"):
                base = "unsigned"
            for decl in split_top(m.group(3)):
                d = decl.strip()
                if not d:
                    continue
                if "(" in d or "*" in d or ":" in d:
                    continue  # a pointer, a function pointer or a bit field: never an f32
                nm = re.match(r"^(\w+)\s*(\[.*\])?$", d)
                if not nm:
                    raise ValueError("declarator: " + d)
                fields.append(Field("field", base, nm.group(1), bool(nm.group(2))))
    return fields


def structs_in(path):
    """name -> fields for each struct defined in path (None: one the script can't read)"""
    structs = {}
    text = strip_comments(path.read_text(encoding="utf-8", errors="replace"))
    for m in re.finditer(r"\b(typedef\s+)?struct\s+(\w+)?\s*\{", text):
        start = m.end() - 1
        try:
            end = match_brace(text, start)
        except ValueError:
            continue
        body = text[start + 1:end - 1]
        tail = re.match(r"\s*(\w+)?\s*;", text[end:])
        names = []
        if m.group(2):
            names.append(m.group(2))
        if m.group(1) and tail and tail.group(1):
            names.append(tail.group(1))
        try:
            fields = parse_struct_body(body)
        except ValueError:
            fields = None
        for n in names:
            structs.setdefault(n, fields)
    for m in re.finditer(r"typedef\s+(?:struct\s+)?(\w+)\s+(\w+)\s*;", text):
        if m.group(1) in structs and m.group(2) not in structs:
            structs[m.group(2)] = structs[m.group(1)]
    return structs


def collect_structs():
    """the headers' structs (an effect file's own are looked up in it first: analyse())"""
    structs = {}
    files = sorted((ROOT / "include").rglob("*.h"))
    for path in files:
        for n, f in structs_in(path).items():
            structs.setdefault(n, f)
    enums = set()
    for path in files:
        text = strip_comments(path.read_text(encoding="utf-8", errors="replace"))
        for m in re.finditer(r"\}\s*(\w+)\s*;", text):
            pre = text[:m.start()]
            k = pre.rfind("typedef enum")
            if k >= 0 and pre.rfind("typedef struct") < k:
                enums.add(m.group(1))
    return structs, enums


class Unknown(Exception):
    pass


def float_runs(type_name, structs, enums, prefix, top):
    """C initializer rows for the f32 words of type_name, as designators below top"""
    if structs.get(type_name) is None:
        raise Unknown(type_name)
    rows = []
    for f in structs[type_name]:
        if f.kind == "directive":
            rows.append(("#", f.directive))
            continue
        path = prefix + f.name
        if f.type in FLOAT_TYPES:
            rows.append(("run", f"offsetof({top}, {path})", f"PORT_EFF_WORDS({top}, {path})", "1", "0"))
        elif f.type in NONFLOAT_TYPES or f.type in enums or f.type.endswith("Id"):
            continue
        elif f.type in structs:
            if f.array:
                inner = float_runs(f.type, structs, enums, path + "[0].", top)
                for r in inner:
                    if r[0] == "#":
                        rows.append(r)
                    elif r[3] != "1":
                        raise Unknown(f"{type_name}.{f.name}: an array of structs holding arrays of structs")
                    else:
                        rows.append(("run", r[1], r[2], f"PORT_EFF_REPS({top}, {path}, {f.type})", f"sizeof({f.type})"))
            else:
                rows += float_runs(f.type, structs, enums, path + ".", top)
        else:
            raise Unknown(f"{type_name}.{f.name}: type {f.type}")
    return rows


def find_functions(text):
    """(name, body) for each top-level function definition"""
    out = []
    i, depth = 0, 0
    last = 0
    while i < len(text):
        ch = text[i]
        if ch == "{":
            header = text[last:i]
            end = match_brace(text, i)
            m = re.search(r"(\w+)\s*\(([^;{}]*)\)\s*$", header)
            if m and "=" not in header.split("\n")[-1] and not re.search(r"\b(struct|enum|union)\s*\w*\s*$", header):
                out.append((m.group(1), text[i:end]))
            i = end
            last = end
            continue
        if ch == ";":
            last = i + 1
        i += 1
    return out


def alloc_size_expr(body, var):
    """the size argument of var's allocation in body"""
    for m in re.finditer(r"\b" + re.escape(var) + r"\s*=\s*(?:\([^()]*\)\s*)?", body):
        rest = body[m.end():]
        am = ALLOC_RE.match(rest)
        if not am:
            continue
        open_i = am.end() - 1
        close_i = match_brace(rest, open_i, "(", ")")
        args = split_top(rest[open_i + 1:close_i - 1])
        size = args[0] if am.group(1) == "smartAlloc" else args[-1]
        size = size.strip()
        if re.fullmatch(r"\w+", size) and not size.isdigit():
            sm = re.search(r"\b" + size + r"\s*=\s*([^;]+);", body)
            if sm:
                size = sm.group(1).strip()
        return size
    return None


def classify(size, type_name):
    """how many elements of type_name the block holds: ONE, COUNT (the effect's count) or BLOCK (as many as fit)"""
    if size is None:
        return None
    s = re.sub(r"\s+", "", size)
    sz = rf"sizeof\({re.escape(type_name)}\)"
    cnt = r"\(?(?:effect|entry|e|eff|ef)->count\)?"
    terms = split_top(s, "+")
    first = terms[0]
    if re.fullmatch(rf"{cnt}\*{sz}|{sz}\*{cnt}", first):
        return "PORT_EFF_ELEMS_COUNT"
    if len(terms) > 1:
        return None  # a block of mixed parts the script can't read
    if re.fullmatch(sz, s):
        return "PORT_EFF_ELEMS_ONE"
    if sz.replace("\\", "") in s.replace("\\", "") and "*" in s:
        return "PORT_EFF_ELEMS_BLOCK"
    if re.fullmatch(r"0x[0-9a-fA-F]+|\d+", s):
        return "PORT_EFF_ELEMS_ONE"
    if "*" in s:
        return "PORT_EFF_ELEMS_BLOCK"
    return None


def analyse(path, structs, enums):
    structs = {**structs, **structs_in(path)}
    text = first_branches(strip_comments(path.read_text(encoding="utf-8", errors="replace")))
    funcs = find_functions(text)
    struct_names = set(structs)
    cb_type = {}  # callback -> (type, elems)
    notes = []
    for fname, body in funcs:
        decl = {}
        for m in re.finditer(r"\b(\w+)\s*\*\s*(\w+)\s*(?=[=;,)\[])", body):
            if m.group(1) in struct_names:
                decl.setdefault(m.group(2), m.group(1))
        for m in re.finditer(r"\b(\w+)\s*\*\s*\w+\s*(?:=[^,;]*)?,\s*\*\s*(\w+)", body):
            if m.group(1) in struct_names:
                decl.setdefault(m.group(2), m.group(1))
        ents = {}
        for m in re.finditer(r"(\w+)->userdata\s*=\s*(?:\(\s*void\s*\*\s*\)\s*)?(\w+)\s*[;=]", body):
            var = m.group(2)
            if var == "NULL":
                continue
            ents[m.group(1)] = var
        for m in re.finditer(r"(\w+)->callback\s*=\s*(?:\(\s*EffectCallback\s*\)\s*)?(\w+)\s*;", body):
            ent, cb = m.group(1), m.group(2)
            if cb == "NULL" or ent not in ents:
                continue
            var = ents[ent]
            t = decl.get(var)
            if t is None:
                notes.append(f"{cb}: the type of {var} unknown")
                continue
            elems = classify(alloc_size_expr(body, var), t)
            if elems is None:
                notes.append(f"{cb}: {var}'s allocation ({alloc_size_expr(body, var)}) not read")
                continue
            cb_type[cb] = (t, elems)
    # callbacks a mapped callback (or any function of a file with one data type) moves its effect on to
    single = {v for v in cb_type.values()}
    changed = True
    while changed:
        changed = False
        for fname, body in funcs:
            for m in re.finditer(r"(\w+)->callback\s*=\s*(?:\(\s*EffectCallback\s*\)\s*)?(\w+)\s*;", body):
                cb = m.group(2)
                if cb == "NULL" or cb in cb_type:
                    continue
                if fname in cb_type:
                    cb_type[cb] = cb_type[fname]
                    changed = True
                elif len(single) == 1:
                    cb_type[cb] = next(iter(single))
                    changed = True
    # cross-check: each callback reads its data as the type it was set up with (or one checked by hand to put
    # its f32s in the same places)
    for fname, body in funcs:
        if fname not in cb_type:
            continue
        decl = {}
        for m in re.finditer(r"\b(\w+)\s*\*\s*(\w+)\s*(?=[=;,)\[])", body):
            if m.group(1) in struct_names:
                decl.setdefault(m.group(2), m.group(1))
        for m in re.finditer(r"\b(\w+)\s*=\s*(?:\(\s*\w+\s*\*\s*\)\s*)?\w+->userdata\b", body):
            read = decl.get(m.group(1))
            set_up = cb_type[fname][0]
            if read is None or read == set_up:
                continue
            if (set_up, read) in SAME_FLOATS:
                notes.append(f"{fname}: reads its data as {read}, set up as {set_up} (same f32s, checked)")
                continue
            notes.append(f"{fname}: reads its data as {read}, set up as {set_up}")
            del cb_type[fname]
            break
    all_cbs = {m.group(1) for _, b in funcs for m in re.finditer(r"->callback\s*=\s*(?:\(\s*EffectCallback\s*\)\s*)?(\w+)\s*;", b)} - {"NULL"}
    for cb in sorted(all_cbs - set(cb_type)):
        notes.append(f"{cb}: no layout (drawn as the game frame has it)")
    return cb_type, notes


def render(path, cb_type, structs, enums, notes):
    structs = {**structs, **structs_in(path)}
    types = sorted({t for t, _ in cb_type.values()})
    lines = [
        BEGIN,
        "#ifdef TARGET_PC",
        "/* The f32 words of this file's effect data: the only words the in-between frames above 60 Hz blend",
        " * (port/src/aurora/interp_regions_aurora.c). Written by tools/port/gen_eff_layouts.py from the structs. */",
        '#include "port/eff_layout.h"',
    ]
    ok_types = []
    for t in types:
        try:
            rows = float_runs(t, structs, enums, "", t)
        except Unknown as e:
            notes.append(f"{t}: {e} (no layout)")
            continue
        ok_types.append(t)
        lines.append(f"static const PortEffRun sEffRuns_{t}[] = {{")
        for r in rows:
            if r[0] == "#":
                lines.append(r[1])
            else:
                lines.append(f"    {{{r[1]}, {r[2]}, {r[3]}, {r[4]}}},")
        lines.append("    {0, 0, 0, 0},")
        lines.append("};")
    entries = [(cb, t, e) for cb, (t, e) in sorted(cb_type.items()) if t in ok_types]
    if not entries:
        return None
    lines.append("static const PortEffLayout sEffLayouts[] = {")
    for cb, t, e in entries:
        lines.append(f"    {{{cb}, sizeof({t}), {e}, sEffRuns_{t}}},")
    lines.append("};")
    lines.append("PORT_EFF_LAYOUTS(sEffLayouts)")
    lines.append("#endif")
    lines.append(END)
    return "\n".join(lines) + "\n"


def apply(path, block):
    text = path.read_text(encoding="utf-8")
    i = text.find(BEGIN)
    if i >= 0:
        j = text.index(END, i) + len(END)
        if j < len(text) and text[j] == "\n":
            j += 1
        new = text[:i] + (block or "")
        new = new + text[j:] if text[j:].strip() else new
        if not block:
            new = new.rstrip("\n") + "\n"
    else:
        new = text if block is None else text.rstrip("\n") + "\n\n" + block
    return new


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--report", action="store_true")
    a = ap.parse_args()
    structs, enums = collect_structs()
    stale, total, files = [], 0, 0
    for d in EFFECT_DIRS:
        for path in sorted(d.glob("*.c")):
            cb_type, notes = analyse(path, structs, enums)
            block = render(path, cb_type, structs, enums, notes)
            if a.report:
                rel = path.relative_to(ROOT).as_posix()
                for cb, (t, e) in sorted(cb_type.items()):
                    print(f"{rel}: {cb} -> {t} ({e.replace('PORT_EFF_ELEMS_', '').lower()})")
                for n in notes:
                    print(f"{rel}: NOTE {n}")
            if block:
                total += block.count("    {") - block.count("{0, 0, 0, 0}")
                files += 1
            new = apply(path, block)
            if new != path.read_text(encoding="utf-8"):
                stale.append(path)
                if not a.check and not a.report:
                    crlf = b"\r\n" in path.read_bytes()
                    path.write_text(new, encoding="utf-8", newline="\r\n" if crlf else "\n")
    if a.check:
        for p in stale:
            print(f"out of date: {p.relative_to(ROOT).as_posix()} (run tools/port/gen_eff_layouts.py)")
        return 1 if stale else 0
    print(f"{files} files with layouts, {len(stale)} rewritten")
    return 0


if __name__ == "__main__":
    sys.exit(main())
