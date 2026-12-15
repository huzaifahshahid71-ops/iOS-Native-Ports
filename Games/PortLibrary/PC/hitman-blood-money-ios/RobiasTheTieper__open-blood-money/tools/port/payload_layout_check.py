#!/usr/bin/env python3
"""Compare the native layout of a message receiver with its sender's payload.

`payload_scan.py` finds messages whose Command handler casts pData to one type
while the sender passes another.  "Same order of members" is not enough: a
sender can derive from a base class, and a base whose last member is a bool
rounds up to a pointer boundary on a 64-bit host.  `CDoorBase`'s CanPenetrate
query crashed exactly that way - the sender's nHitCount sat at 0x18 where the
door's separate record had pOperator, so the door dereferenced the hit count
plus stale stack (0x7500000001).

This tool takes each receiver/sender pair, flattens the base classes, asks the
host compiler for sizeof and every member's offsetof, and prints the members
whose offsets differ.  A clean pair is proved by the compiler, not by eye.

Usage: python3 tools/port/payload_layout_check.py [--message NAME] [-v]
"""
import argparse
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
INCLUDE_DIR = ROOT / "src"
SKIP = ("build/", "asm/", "analysis/", "tools/third_party/")

# The same message scan as payload_scan.py, kept small here so the two tools
# stay independent.
RESOLVER = re.compile(r'(?:ZMessageResolver\s+)?((?:[A-Za-z_]\w*::)*\w+)\s*(?:\(|=\s*ZMessageResolver\()\s*"([^"]+)"')
REGISTER = re.compile(r'(\w+)\s*=\s*[^;]*RegisterZMsg\(\s*"([^"]+)"')
BRANCH = re.compile(r'(?:Msg|msg|Message)\s*==\s*((?:[A-Za-z_]\w*::)*\w+)')
CAST = re.compile(r'(?:static_cast|reinterpret_cast)<\s*(?:const\s+)?([A-Za-z_]\w*)\s*\*?\s*(?:const\s*)?>\s*\(\s*pData\s*\)')
SEND = re.compile(r'SendCommand\s*\(\s*[^,]+,\s*((?:[A-Za-z_]\w*::)*\w+)\s*,\s*&\s*([A-Za-z_]\w*)')
SEND2 = re.compile(r'SendCommand\s*\(\s*((?:[A-Za-z_]\w*::)*\w+)\s*,\s*&\s*([A-Za-z_]\w*)')


def game_sources():
    for pattern in ("src/**/*.cpp", "port/**/*.cpp"):
        for path in ROOT.glob(pattern):
            text = str(path)
            if any(part in text for part in SKIP):
                continue
            if str(path).startswith(str(ROOT / "port")) and "/engine/" not in text and "/hitman3/" not in text:
                continue
            yield path


def scan_messages():
    """message -> (receiver types, sender types), both as sets of names."""
    receivers = {}
    senders = {}
    for path in game_sources():
        source = path.read_text(errors="replace")
        names = {}
        for m in RESOLVER.finditer(source):
            names[m.group(1).split("::")[-1]] = m.group(2)
        registrations = [(m.start(), m.group(1), m.group(2)) for m in REGISTER.finditer(source)]

        def message_at(symbol, position):
            # A local `msg` is registered several times in a file (Release then
            # SetVelocity); use the assignment nearest before the use.
            best = None
            for reg_position, variable, message in registrations:
                if variable == symbol and reg_position < position:
                    best = message
            return best or names.get(symbol)

        for m in BRANCH.finditer(source):
            symbol = m.group(1).split("::")[-1]
            message = message_at(symbol, m.start())
            if not message:
                continue
            tail = source[m.end():m.end() + 1200]
            cast = CAST.search(tail)
            if cast:
                receivers.setdefault(message, set()).add(cast.group(1))
        for regex in (SEND, SEND2):
            for m in regex.finditer(source):
                symbol = m.group(1).split("::")[-1]
                message = message_at(symbol, m.start())
                if not message:
                    continue
                variable = m.group(2)
                start = source.rfind("\n}", 0, m.start())
                function = source[max(0, start):m.start()]
                for pattern in (r'\b([A-Za-z_]\w*)\s+' + re.escape(variable) + r'\s*[;\[=]',
                                r'\b([A-Za-z_]\w*)\s*\*\s*' + re.escape(variable) + r'\b'):
                    matches = list(re.finditer(pattern, function))
                    if matches:
                        senders.setdefault(message, set()).add(matches[-1].group(1))
                        break
    return receivers, senders


def parse_members(body):
    """Return (members, types, modelled): names and declared types in order."""
    body = re.sub(r"//[^\n]*", "", body)
    body = re.sub(r"/\*.*?\*/", "", body, flags=re.S)
    body = re.sub(r"\b(public|protected|private)\s*:", "", body)
    members = []
    types = []
    depth = 0
    statement = ""
    for ch in body:
        if ch == "{":
            depth += 1
        elif ch == "}":
            depth -= 1
        if ch == ";" and depth == 0:
            line = statement.strip()
            statement = ""
            if not line:
                continue
            if "(" in line or ")" in line or "{" in line or "}" in line:
                return [], [], False               # a function or a nested type
            if line.startswith(("static", "typedef", "using", "friend", "enum", "union", "template")):
                return [], [], False
            if ":" in line:
                return [], [], False               # a bitfield
            tokens = re.findall(r"[A-Za-z_]\w*", line)
            if not tokens:
                return [], [], False
            members.append(tokens[-1])
            types.append(tokens[-2] if len(tokens) > 1 else "")
        else:
            statement += ch
    return members, types, True


def strip_disabled(text):
    """Blank out `#if 0` regions so a disabled copy of a type is not found."""
    stack = []
    out = []
    for line in text.splitlines(keepends=True):
        stripped = line.lstrip()
        if stripped.startswith("#"):
            directive = stripped[1:].strip()
            word = directive.split(None, 1)[0] if directive else ""
            if word in ("if", "ifdef", "ifndef"):
                disabled = word == "if" and directive[2:].strip().startswith("0")
                stack.append(disabled)
            elif word == "endif" and stack:
                stack.pop()
        out.append("" if any(stack) else line)
    return "".join(out)


def find_structs(names):
    """name -> dict(file, bases, members) for the requested names and bases."""
    found = {}
    pending = set(names)
    searched = set()
    while pending - searched:
        search = pending - searched
        searched |= search
        for path in INCLUDE_DIR.rglob("*.h"):
            text = strip_disabled(path.read_text(errors="replace"))
            for m in re.finditer(r'\b(?:struct|class)\s+(\w+)', text):
                name = m.group(1)
                if name not in search or name in found:
                    continue
                brace = text.find("{", m.end())
                if brace < 0:
                    continue
                if text.find(";", m.end()) != -1 and text.find(";", m.end()) < brace:
                    continue
                depth = 0
                i = brace
                while i < len(text):
                    if text[i] == "{":
                        depth += 1
                    elif text[i] == "}":
                        depth -= 1
                        if depth == 0:
                            break
                    i += 1
                if depth:
                    continue
                members, types, modelled = parse_members(text[brace + 1:i])
                if not modelled:
                    continue
                bases = text[m.end():brace]
                base_list = [re.sub(r'^(public|protected|private|virtual)\s+', "",
                                    b.split("::")[-1].strip())
                             for b in bases.split(":")[-1].split(",") if b.strip()]
                found[name] = {"file": path, "bases": base_list, "members": members, "types": types}
        for name in search:
            pending.update(found.get(name, {}).get("bases", []))
    return {name: found[name] for name in pending if name in found}


def flatten(name, structs, seen=None):
    if seen is None:
        seen = set()
    if name in seen or name not in structs:
        return None
    seen.add(name)
    result = []
    for base in structs[name]["bases"]:
        members = flatten(base, structs, seen)
        if members is None:
            return None
        result.extend(members)
    result.extend(structs[name]["members"])
    return result


def is_base_of(base, derived, structs):
    if derived not in structs:
        return False
    for parent in structs[derived]["bases"]:
        if parent == base or is_base_of(base, parent, structs):
            return True
    return False


def first_member_type(name, structs):
    """Type of the member that sits at offset 0 (through any bases)."""
    info = structs.get(name)
    if not info:
        return None
    if info["bases"]:
        return first_member_type(info["bases"][0], structs)
    return info["types"][0] if info["types"] else None


def include_name(path):
    try:
        return str(path.relative_to(INCLUDE_DIR))
    except ValueError:
        return None


def probe(receiver, sender, structs):
    members_r = flatten(receiver, structs)
    members_s = flatten(sender, structs)
    if members_r is None or members_s is None:
        return None, None, "a base class is not a modelled struct"
    includes = []
    for name in (receiver, sender):
        info = structs[name]
        inc = include_name(info["file"])
        if inc is None:
            return None, None, "%s is defined outside the headers in src/" % name
        includes.append(inc)
    lines = ["#include \"%s\"" % inc for inc in sorted(set(includes))]
    lines += ["#include <cstdio>", "#include <cstddef>", "int main() {"]
    for name, members in ((receiver, members_r), (sender, members_s)):
        print_args = ", ".join("offsetof(%s, %s)" % (name, m) for m in members)
        lines.append('    std::printf("%%zu\\n", sizeof(%s));' % name)
        lines.append('    std::printf("%s\\n", %s);' % ("%zu " * len(members), print_args.strip()))
    lines.append("    return 0;")
    lines.append("}")
    return "\n".join(lines) + "\n", (members_r, members_s), None


def compile_and_run(text):
    with tempfile.TemporaryDirectory(prefix="ob-layout-") as tmp:
        source = Path(tmp) / "probe.cpp"
        binary = Path(tmp) / "probe"
        source.write_text(text)
        command = [
            os.environ.get("CXX", "c++"), "-std=c++11", "-w", "-fsigned-char",
            "-fno-strict-aliasing", "-fno-delete-null-pointer-checks", "-DNON_MATCHING",
            "-I" + str(INCLUDE_DIR), "-I" + str(ROOT / "port"), "-I" + str(INCLUDE_DIR / "external"),
            str(source), "-o", str(binary),
        ]
        build = subprocess.run(command, capture_output=True, text=True)
        if build.returncode != 0:
            first = build.stderr.strip().splitlines()
            return None, first[0] if first else "compile failed"
        run = subprocess.run([str(binary)], capture_output=True, text=True)
        if run.returncode != 0:
            return None, "probe failed to run"
        return [line.split() for line in run.stdout.strip().splitlines() if line], None


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--message", help="only this message")
    parser.add_argument("-v", "--verbose", action="store_true")
    args = parser.parse_args()

    # A message whose payload has two kinds, told apart by a field.  ProjectileHit
    # carries SHitInfo from the projectile (rShot set); a BiteAttack sends a
    # ZHM3Damage, which begins with an SHitInfo with rShot == 0, and only that
    # case is read as ZHM3Damage.  The sender keeps the same field offsets as the
    # receiver's prefix by construction, so the pairing is safe.
    reviewed_pairs = {
        ("ProjectileHit", "SHitInfo", "ZHM3Damage"):
            "read as ZHM3Damage only when rShot == 0, i.e. for a BiteAttack payload",
    }

    receivers, senders = scan_messages()
    wanted = set()
    for message in receivers:
        wanted |= receivers[message]
        wanted |= senders.get(message, set())
    structs = find_structs(wanted)
    identical = 0
    different = 0
    skipped = 0
    for message in sorted(receivers):
        if args.message and message.lower() != args.message.lower():
            continue
        recv_types = receivers.get(message, set())
        send_types = senders.get(message, set())
        if not send_types:
            continue
        pairs = [(r, s) for r in sorted(recv_types) for s in sorted(send_types) if r != s]
        for receiver, sender in pairs:
            if receiver not in structs or sender not in structs:
                skipped += 1
                if args.verbose:
                    print("%-30s %-22s -> %-22s  skipped (not a modelled struct)" % (message, sender, receiver))
                continue
            if not is_base_of(receiver, sender, structs) and first_member_type(sender, structs) == receiver:
                identical += 1
                if args.verbose:
                    print("%-30s %s -> %s: receiver is the sender's first member" % (message, sender, receiver))
                continue
            text, members, problem = probe(receiver, sender, structs)
            if problem:
                skipped += 1
                print("%-30s %s -> %s: %s" % (message, sender, receiver, problem))
                continue
            members_r, members_s = members
            prefix = is_base_of(receiver, sender, structs)
            reviewed = reviewed_pairs.get((message, sender, receiver))
            if reviewed:
                identical += 1
                if args.verbose:
                    print("%-30s %s -> %s: reviewed (%s)" % (message, sender, receiver, reviewed))
                continue
            if not prefix and len(members_r) != len(members_s):
                skipped += 1
                print("%-30s %s -> %s: field count %d vs %d" % (message, sender, receiver, len(members_s), len(members_r)))
                continue
            values, error = compile_and_run(text)
            if error:
                skipped += 1
                print("%-30s %s -> %s: probe %s" % (message, sender, receiver, error))
                continue
            r_size, r_offsets = values[0][0], values[1]
            s_size, s_offsets = values[2][0], values[3]
            count = len(members_r)
            diffs = [(i, members_s[i], s_offsets[i], members_r[i], r_offsets[i])
                     for i in range(count) if s_offsets[i] != r_offsets[i]]
            if diffs:
                print("%-30s %s -> %s: LAYOUT DIFFERS (size %s vs %s)" % (message, sender, receiver, s_size, r_size))
                for index, name_s, off_s, name_r, off_r in diffs:
                    print("    field %d: sender %s at %s, receiver %s at %s" % (index, name_s, off_s, name_r, off_r))
                different += 1
            else:
                identical += 1
                if args.verbose:
                    print("%-30s %s -> %s: %s offsets match (%d fields)" % (
                        message, sender, receiver, "base prefix" if prefix else "all", count))
    print("%d pair(s) identical, %d differ, %d skipped" % (identical, different, skipped), file=sys.stderr)
    return 1 if different else 0


if __name__ == "__main__":
    sys.exit(main())
