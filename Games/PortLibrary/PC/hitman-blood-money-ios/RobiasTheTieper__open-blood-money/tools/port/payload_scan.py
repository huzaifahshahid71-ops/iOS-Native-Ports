#!/usr/bin/env python3
"""Find message payload structs whose sender and receiver layouts disagree.

A message is often sent with one struct and read by a Command handler through
a different one (the door's CanPenetrate query kept PS2 offsets while the
projectile sent the native SHM3ProjectilePenetrate). This scans the game and
port sources for:

  ZMessageResolver <symbol>("Name");            resolver name per file
  if (Msg == <symbol>) { ... static_cast<T *>(pData) ... }   receiver type
  SendCommand(<symbol>, &<variable>...)          sender payload

and prints every message whose receiver and sender types differ, together with
the two struct definitions. It is a heuristic: it follows the resolver symbol
in the same file, then matches the message name across files.
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SKIP = ("build/", "asm/", "analysis/", "tools/third_party/")

RESOLVER = re.compile(r'(?:ZMessageResolver\s+)?((?:[A-Za-z_]\w*::)*\w+)\s*(?:\(|=\s*ZMessageResolver\()\s*"([^"]+)"')
REGISTER = re.compile(r'(\w+)\s*=\s*[^;]*RegisterZMsg\(\s*"([^"]+)"')
BRANCH = re.compile(r'(?:Msg|msg|Message)\s*==\s*((?:[A-Za-z_]\w*::)*\w+)')
CAST = re.compile(r'(?:static_cast|reinterpret_cast)<\s*(?:const\s+)?([A-Za-z_]\w*)\s*\*?\s*(?:const\s*)?>\s*\(\s*pData\s*\)')
SEND = re.compile(r'SendCommand\s*\(\s*([^,]+),\s*((?:[A-Za-z_]\w*::)*\w+)\s*,\s*&\s*([A-Za-z_]\w*)')
SEND2 = re.compile(r'SendCommand\s*\(\s*((?:[A-Za-z_]\w*::)*\w+)\s*,\s*&\s*([A-Za-z_]\w*)')
LOCAL = re.compile(r'\b([A-Za-z_]\w*)\s+&?\s*(\w+)\s*(?:;|\[|=|\))')


def sources():
    for pattern in ('src/**/*.cpp', 'port/**/*.cpp'):
        for path in ROOT.glob(pattern):
            text = str(path)
            if any(part in text for part in SKIP):
                continue
            yield path


def resolver_names(text):
    """symbol -> message name for one file"""
    names = {}
    for m in RESOLVER.finditer(text):
        names[m.group(1).split('::')[-1]] = m.group(2)
    for m in REGISTER.finditer(text):
        names[m.group(1)] = m.group(2)
    return names


def handler_types(text, names):
    """message name -> list of (file, receiver struct)"""
    result = {}
    for m in BRANCH.finditer(text):
        symbol = m.group(1).split('::')[-1]
        name = names.get(symbol)
        if not name:
            continue
        tail = text[m.end():m.end() + 1600]
        cast = CAST.search(tail)
        if cast:
            result.setdefault(name, []).append(cast.group(1))
    return result


def function_of(text, pos):
    start = text.rfind('\n}', 0, pos)
    if start < 0:
        start = 0
    end = text.find('\n}', pos)
    return text[start:end if end > 0 else len(text)]


def sender_types(text, names):
    """message name -> list of (variable type, variable)"""
    result = {}
    for m in SEND.finditer(text):
        symbol = m.group(2).split('::')[-1]
        name = names.get(symbol)
        if not name:
            continue
        result.setdefault(name, []).append((m.group(3), function_of(text, m.start())))
    for m in SEND2.finditer(text):
        symbol = m.group(1).split('::')[-1]
        name = names.get(symbol)
        if not name:
            continue
        result.setdefault(name, []).append((m.group(2), function_of(text, m.start())))
    return result


def variable_type(function, variable):
    for pattern in (r'\b([A-Za-z_]\w*)\s+' + re.escape(variable) + r'\s*[;\[=]',
                    r'\b([A-Za-z_]\w*)\s*\*\s*' + re.escape(variable) + r'\b',
                    r'\(\s*([A-Za-z_]\w*)\s*\*\s*' + re.escape(variable) + r'\s*\)'):
        m = re.search(pattern, function)
        if m:
            return m.group(1)
    return None


def main():
    receivers = {}
    senders = {}
    for path in sources():
        text = path.read_text(errors='replace')
        names = resolver_names(text)
        for name, types in handler_types(text, names).items():
            receivers.setdefault(name, []).extend((str(path.relative_to(ROOT)), t) for t in types)
        for name, entries in sender_types(text, names).items():
            for variable, function in entries:
                t = variable_type(function, variable)
                if t:
                    senders.setdefault(name, []).append((str(path.relative_to(ROOT)), t, variable))
    out = []
    for name in sorted(receivers):
        recv = sorted(set(t for _, t in receivers[name]))
        sent = sorted(set(t for _, t, _ in senders.get(name, []) if t not in recv))
        if not sent:
            continue
        out.append((name, recv, sorted(set(t for _, t, _ in senders.get(name, []))), receivers[name], senders.get(name, [])))
    for name, recv, allsent, recv_sites, send_sites in out:
        if set(recv) & set(allsent):
            continue
        print(f'== {name}: receiver {recv} sender {allsent}')
        for site, t in recv_sites:
            print(f'   recv {t:40} {site}')
        for site, t, v in send_sites:
            print(f'   send {t:40} {site} ({v})')
    print(f'{len(out)} differing message(s)', file=sys.stderr)


if __name__ == '__main__':
    main()
