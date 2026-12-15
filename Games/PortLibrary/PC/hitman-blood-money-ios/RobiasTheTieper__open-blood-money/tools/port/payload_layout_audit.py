#!/usr/bin/env python3
"""List messages whose payload struct holds pointers or REFs.

Every payload with a native pointer is wider than the PS2 record the script
expects, so the message needs an SScriptMessageLayout entry (or the raw copy
path hands the script a shifted struct). Prints each such message with the
sending types, whether a layout table (scriptmessagessdl.cpp or
scriptmessagesrecovered.cpp) already covers it, and whether a scene script handles
it: a handler named after the message (_on_evm02_partydrink, _on_message_9a1) or
a case on its number (case MSG_evm02_partydrink:, case 0x9A1:). A script handler
without a layout reads the native record raw, every field after the first REF
four bytes early. Structs are taken from the headers and from the .cpp files, so
a payload type local to its sender (M02_PartyController.cpp's SDrink) counts.
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SKIP = ("build/", "asm/", "analysis/", "tools/third_party/")
LAYOUT_TABLE = ROOT / 'port/engine/zstdlib/_sdl/scriptmessagessdl.cpp'
RECOVERED_TABLE = ROOT / 'port/engine/zstdlib/_sdl/scriptmessagesrecovered.cpp'
ENGINE_HEADER = ROOT / 'port/scriptsdk/include/openblood/engine.h'

RESOLVER = re.compile(r'(?:ZMessageResolver\s+)?((?:[A-Za-z_]\w*::)*\w+)\s*(?:\(|=\s*ZMessageResolver\()\s*"([^"]+)"')
REGISTER = re.compile(r'(\w+)\s*=\s*[^;]*RegisterZMsg\(\s*"([^"]+)"')
SEND = re.compile(r'SendCommand\s*\(\s*[^,]+,\s*((?:[A-Za-z_]\w*::)*\w+)\s*,\s*&\s*([A-Za-z_]\w*)')
SEND2 = re.compile(r'SendCommand\s*\(\s*((?:[A-Za-z_]\w*::)*\w+)\s*,\s*&\s*([A-Za-z_]\w*)')


def blocks(text):
    for m in re.finditer(r'\b(struct|class)\s+(\w+)[^;{]*\{', text):
        start = m.end()
        depth = 1
        i = start
        while i < len(text) and depth:
            if text[i] == '{':
                depth += 1
            elif text[i] == '}':
                depth -= 1
            i += 1
        if depth == 0:
            yield m.group(2), text[start:i - 1]


def member_types(body):
    types = []
    for line in body.splitlines():
        line = line.split('//')[0].strip()
        if not line or '(' in line or line.startswith('static') or line.startswith('using'):
            continue
        m = re.match(r'((?:const\s+)?(?:unsigned\s+|signed\s+)?[A-Za-z_]\w*(?:::\w+)*(?:\s*<[^>]*>)?)\s*(\**)\s*\w+\s*(?:\[[^\]]*\])?\s*;', line)
        if m:
            types.append(m.group(1).strip() + (' *' if m.group(2) else ''))
        else:
            m = re.match(r'((?:const\s+)?(?:unsigned\s+|signed\s+)?[A-Za-z_]\w*(?:::\w+)*)\s+(\**)\s*\w+', line)
            if m:
                types.append(m.group(1).strip() + (' *' if m.group(2) else ''))
    return types


def main():
    structs = {}
    for pattern in ('src/**/*.h', 'src/**/*.cpp'):
        for path in ROOT.glob(pattern):
            if any(part in path.as_posix() for part in SKIP):
                continue
            text = path.read_text(errors='replace')
            for name, body in blocks(text):
                structs.setdefault(name, member_types(body))
    layouts = set(re.findall(r'\{\s*"(\w+)",\s*0x[0-9a-fA-F]+', LAYOUT_TABLE.read_text()))
    recovered = RECOVERED_TABLE.read_text() if RECOVERED_TABLE.exists() else ''
    layouts |= set(re.findall(r'REF_MESSAGE\(\s*"(\w+)"', recovered))
    layouts |= set(re.findall(r'RECORD_MESSAGE\(\s*(\w+)\s*,', recovered))
    numbers = {name.lower(): int(value, 16) for name, value in
               re.findall(r'#define\s+MSG_(\w+)\s+0x([0-9a-fA-F]+)', ENGINE_HEADER.read_text())}
    script_text = '\n'.join(path.read_text(errors='replace') for path in (ROOT / 'src/scripts').glob('*/*.c'))

    def handled_by_script(msg):
        name = msg.lower()
        if re.search(r'_on_' + re.escape(name) + r'\b|case\s+MSG_' + re.escape(name) + r'\s*:', script_text, re.I):
            return True
        number = numbers.get(name)
        return number is not None and bool(re.search(r'_on_message_%x\b|case\s+0x0*%X\s*:' % (number, number),
                                                      script_text, re.I))
    findings = {}
    for pattern in ('src/**/*.cpp', 'port/**/*.cpp'):
        for path in ROOT.glob(pattern):
            text = str(path)
            if any(part in text for part in SKIP):
                continue
            source = Path(text).read_text(errors='replace')
            names = {}
            for m in RESOLVER.finditer(source):
                names[m.group(1).split('::')[-1]] = m.group(2)
            for m in REGISTER.finditer(source):
                names[m.group(1)] = m.group(2)
            for regex in (SEND, SEND2):
                for m in regex.finditer(source):
                    symbol = m.group(1).split('::')[-1]
                    variable = m.group(2)
                    msg = names.get(symbol)
                    if not msg:
                        continue
                    start = max(0, m.start() - 4000)
                    function = source[start:m.start()]
                    t = None
                    for tp in (r'\b([A-Za-z_]\w*)\s+' + re.escape(variable) + r'\s*[;\[=]',
                               r'\b([A-Za-z_]\w*)\s+\*\s*' + re.escape(variable) + r'\b'):
                        tm = re.search(tp, function)
                        if tm:
                            t = tm.group(1)
                            break
                    if not t:
                        continue
                    members = structs.get(t, [])
                    if not any('REF' in mt or '*' in mt for mt in members):
                        continue
                    findings.setdefault(msg, set()).add(t)
    print(f'{len(findings)} message(s) send a payload with pointers/REFs')
    missing = 0
    for msg, types in sorted(findings.items()):
        cover = 'layout' if msg.lower() in {n.lower() for n in layouts} else 'NO LAYOUT'
        script = 'script handler' if handled_by_script(msg) else ''
        if cover == 'NO LAYOUT' and script:
            missing += 1
        print(f'  {msg:32} {cover:10} {script:15} {sorted(types)}')
    print(f'{missing} message(s) a script handles have no layout')
    return 1 if missing else 0


if __name__ == '__main__':
    sys.exit(main())
