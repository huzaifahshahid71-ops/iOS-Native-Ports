#!/usr/bin/env python3
"""Check the port's replacements against the game source (docs/development/port/overrides.md).

    python -I tools/port/check_overrides.py            check
    python -I tools/port/check_overrides.py --update   record the current hashes

port/overrides.json lists the game functions and variables the port replaces. Each
one's definition in src/ must carry OBM_FN (OBM_VAR for a variable,
src/openblood/replaceable.h), and every marked definition in src/ must be listed.
A port version records the hash of the game's text it was made from (source_hash,
without the marker): when someone changes the function in src/, the hash no longer
matches and the port's version has to be looked at again, so this check fails and
names it.
"""
import hashlib
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "port/overrides.json"


def _ps2_braces(text):
    """TEXT with the braces of port-only branches (#if !defined(OPENBLOOD_TARGET_PS2) ...
    #else) blanked, so that braces balance when both branches open a block."""
    out = []
    stack = []   # [is a conditional on OPENBLOOD_TARGET_PS2, in its port-only branch]
    for line in text.split("\n"):
        stripped = line.strip()
        if stripped.startswith("#if"):
            ps2 = "OPENBLOOD_TARGET_PS2" in stripped
            port = ps2 and ("!" in stripped or stripped.startswith("#ifndef"))
            stack.append([ps2, port])
        elif stripped.startswith("#else") and stack and stack[-1][0]:
            stack[-1][1] = not stack[-1][1]
        elif stripped.startswith("#endif") and stack:
            stack.pop()
        if any(port for _, port in stack):
            line = line.replace("{", " ").replace("}", " ")
        out.append(line)
    return "\n".join(out)


def function_text(source, name, signature=None):
    """The text of the game function NAME ("ZScriptC::SchedUpdate") in SOURCE: from its
    signature line (or the address comment above it) to its closing brace, with line
    endings normalised. Of several definitions (one for the PS2, one portable) the
    one marked OBM_FN. SIGNATURE, for an overloaded name, is text only the wanted
    overload's declaration contains."""
    text = source.replace("\r\n", "\n")
    pattern = re.compile(r"^[^\n;{}]*\b" + re.escape(name) + r"\s*\([^;{]*\)\s*(const\s*)?\{", re.M)
    ps2_braces = _ps2_braces(text)
    pieces = []
    for match in pattern.finditer(text):
        # A definition inside a port-only branch has its braces blanked in the PS2
        # reading, so it is read as written.
        braces = ps2_braces if ps2_braces[match.end() - 1] == "{" else text
        depth = 0
        for i in range(match.end() - 1, len(text)):
            if braces[i] == "{":
                depth += 1
            elif braces[i] == "}":
                depth -= 1
                if depth == 0:
                    pieces.append(text[match.start():i + 1])
                    break
    if signature:
        pieces = [piece for piece in pieces if signature in piece.split("{", 1)[0]]
    if not pieces:
        raise KeyError(name)
    return next((piece for piece in pieces if MARKERS[0] in piece.split("{", 1)[0]), pieces[0])


def variable_text(source, name):
    """The definition of the game variable NAME in SOURCE, up to its semicolon."""
    text = source.replace("\r\n", "\n")
    match = re.compile(r"^[^\n;{}()]*\b" + re.escape(name) + r"\s*=", re.M).search(text)
    if not match:
        raise KeyError(name)
    end = text.index(";\n", match.end())
    return text[match.start():end + 1]


MARKERS = ("OBM_FN ", "OBM_VAR ")


def unmarked(piece):
    for marker in MARKERS:
        piece = piece.replace(marker, "")
    return piece


def main(argv):
    update = argv == ["--update"]
    manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
    problems = 0
    checked = 0
    for unit, entries in manifest["units"].items():
        text = (ROOT / unit).read_text(encoding="utf-8").replace("\r\n", "\n")
        for name, entry in entries.items():
            checked += 1
            if not (ROOT / entry["port"]).is_file():
                print(f"{unit}: {name}: no port source {entry['port']}")
                problems += 1
            try:
                # An overloaded function's entries are "Name#2" and so on, each with
                # the "signature" text that tells its overload apart.
                base = name.split("#", 1)[0]
                piece = variable_text(text, base) if entry.get("variable") else function_text(text, base, entry.get("signature"))
            except KeyError:
                print(f"{unit}: {name} not found (replaced in {entry['port']})")
                problems += 1
                continue
            marker = MARKERS[1] if entry.get("variable") else MARKERS[0]
            if marker not in piece.split("{", 1)[0].split("=", 1)[0]:
                print(f"{unit}: {name} is replaced in {entry['port']} but its definition has no {marker.strip()}")
                problems += 1
            current = hashlib.sha1(unmarked(piece).encode()).hexdigest()[:16]
            if current != entry.get("source_hash"):
                if update:
                    entry["source_hash"] = current
                else:
                    print(f"{unit}: {name} changed since its port version in {entry['port']} was made from it; "
                          "bring the port's up to date, then run tools/port/check_overrides.py --update")
                    problems += 1
    for path in sorted((ROOT / "src").rglob("*.c*")):
        if path.suffix not in (".c", ".cpp"):
            continue
        unit = path.relative_to(ROOT).as_posix()
        text = path.read_text(errors="replace")
        marked = len(re.findall(r"^(?:OBM_FN|OBM_VAR) ", text, re.M))
        listed = len(manifest["units"].get(unit, {}))
        if marked != listed:
            print(f"{unit}: {marked} definitions marked OBM_FN or OBM_VAR, {listed} listed in port/overrides.json")
            problems += 1
    if update:
        MANIFEST.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
        print("recorded the hashes of the port's versions")
        return 0
    print(f"{checked} replacements checked, {problems} problems")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
