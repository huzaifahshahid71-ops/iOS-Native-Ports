#!/usr/bin/env python3
import argparse
import re
import subprocess
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFINITION = re.compile(r'^(?:template\s*<[^>]*>\s*)?(class|struct)\s+(\w+)\s*(?::[^{;]*)?\{')
LAYOUT_FLAGS = ['-std=gnu++98', '-fsigned-char', '-fno-strict-aliasing', '-fno-exceptions', '-fno-rtti',
                '-nostdinc++', '-DNON_MATCHING', '-w', '-fsyntax-only',
                '-Xclang', '-fdump-record-layouts-simple']


def live_lines(text):
    dead_stack = []
    for number, line in enumerate(text.splitlines(), 1):
        stripped = line.strip()
        if stripped.startswith('#if'):
            dead_stack.append(stripped.startswith('#if 0') or (bool(dead_stack) and dead_stack[-1]))
            continue
        if stripped.startswith('#endif'):
            if dead_stack:
                dead_stack.pop()
            continue
        if stripped.startswith('#else') or stripped.startswith('#elif'):
            continue
        if dead_stack and dead_stack[-1]:
            continue
        yield number, line


def namespace_at(lines, number):
    open_namespaces = []
    depth = 0
    for line in lines[:number - 1]:
        match = re.match(r'\s*namespace\s+(\w+)\s*\{', line)
        if match:
            open_namespaces.append((match.group(1), depth))
        depth += line.count('{') - line.count('}')
        while open_namespaces and depth <= open_namespaces[-1][1]:
            open_namespaces.pop()
    return '::'.join(name for name, _ in open_namespaces)


def definitions(directories):
    found = defaultdict(list)
    for directory in directories:
        for path in sorted((ROOT / directory).rglob('*')):
            if path.suffix not in ('.h', '.c', '.cpp') or 'recovered' in path.parts or 'scripts' in path.parts:
                continue
            text = path.read_text(errors='replace')
            lines = text.splitlines()
            for number, line in live_lines(text):
                match = DEFINITION.match(line)
                if match:
                    qualified = '::'.join(filter(None, [namespace_at(lines, number), match.group(2)]))
                    found[qualified].append((path.relative_to(ROOT).as_posix(), number))
    return found


def native_layout(header, name):
    source = f'#include "openblood/engine_types.h"\n#include "{header}"\nint openblood_probe_size = sizeof({name});\n'
    result = subprocess.run(['clang++', '-x', 'c++', '-', '-I', str(ROOT / 'src')] + LAYOUT_FLAGS,
                            input=source, capture_output=True, text=True)
    if result.returncode != 0:
        return 'does not compile alone'
    short_name = name.rsplit('::', 1)[-1]
    match = re.search(rf'Type: (?:class|struct) (?:\w+::)*{short_name}\n\nLayout: <ASTRecordLayout\n(.*?)>',
                      result.stdout, re.S)
    if not match:
        return 'no layout'
    return ' '.join(line.strip() for line in match.group(1).splitlines())


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--sources', action='store_true')
    parser.add_argument('--layouts', action='store_true')
    arguments = parser.parse_args()
    directories = ['src'] if arguments.sources else ['src']
    for name, places in sorted(definitions(directories).items()):
        files = sorted({path for path, _ in places})
        if len(files) < 2:
            continue
        print(name, ' '.join(f'{path}:{number}' for path, number in places))
        if not arguments.layouts:
            continue
        for path in files:
            if path.startswith('src/') and path.endswith('.h'):
                print(f'    {path}: {native_layout(path.removeprefix("src/"), name)}')


if __name__ == '__main__':
    main()
