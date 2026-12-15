#!/usr/bin/env python3
"""Fix-ups for code XenonRecomp generates wrongly. tools/recompile.sh runs
this on every output folder after recompiling; running it again is a no-op.

usage: fix_generated.py <folder with ppc_recomp.*.cpp> [...]

1. Fall-through into the next function. XenonRecomp sometimes ends a
   function at a conditional return, e.g. the CRT memset's tail
   `stb; bdzlr; stb; bdzlr; stb; blr` became three functions, and the
   first one returned (without storing the last 1-2 bytes) whenever the
   real code would have run on into the next. A function whose last
   instruction is a conditional return (b..lr) and that ends exactly where
   the next function starts now continues into it, as the hardware does.

2. Halo 3's 0x8258BDAC (second entry of the CRT routine at 0x8258BD98)
   branches back to 0x8258BDA0 (`li r3,0; b 0x8258C278`), which is before
   its own start, so XenonRecomp emitted `// ERROR 8258BDA0` + `return`:
   no result, no epilogue. That path now sets r3 and runs the epilogue
   (`addi r1,r31,272; b __restgprlr_21`).
"""
import glob
import os
import re
import sys

FUNC = re.compile(r'^PPC_FUNC_IMPL\(__imp__sub_([0-9A-F]{8})\) \{$')
INSN = re.compile(r'^\t// ([a-z0-9.]+)[+-]?(?: |$)')
CONDITIONAL_RETURN = re.compile(r'^b(dnz|dz|dnzt|dnzf|dzt|dzf|eq|ne|lt|le|gt|ge|so|ns|un|nu|t|f)lr$')
FIXED = '\t// (fix_generated.py) falls through into the next function\n'

BDA0_ERROR = re.compile(r'^(\t+)// ERROR 8258BDA0\n\t+return;\n', re.M)


def fix_bda0(text, function):
    if function != '8258BDAC':
        return text, 0
    def replace(match):
        indent = match.group(1)
        return (f'{indent}// ERROR 8258BDA0 (fix_generated.py: li r3,0; b 0x8258c278)\n'
                f'{indent}ctx.r3.s64 = 0;\n'
                f'{indent}ctx.r1.s64 = ctx.r31.s64 + 272;\n'
                f'{indent}__restgprlr_21(ctx, base);\n'
                f'{indent}return;\n')
    return BDA0_ERROR.subn(replace, text)


def main(folders):
    for folder in folders:
        files = sorted(glob.glob(os.path.join(folder, 'ppc_recomp.*.cpp')))
        # Pass 1: every function's start, size (one comment per 4-byte
        # word, jump table data included) and last instruction.
        functions = {}
        for path in files:
            current = None
            for line in open(path):
                match = FUNC.match(line)
                if match:
                    current = int(match.group(1), 16)
                    functions[current] = [0, None, path]
                    continue
                if current is None:
                    continue
                match = INSN.match(line)
                if match:
                    functions[current][0] += 4
                    functions[current][1] = match.group(1)
                elif line.startswith('}'):
                    current = None
        starts = set(functions)
        fallthrough = {start for start, (size, last, _) in functions.items()
                       if last and CONDITIONAL_RETURN.match(last) and start + size in starts}
        # Pass 2: rewrite.
        changed_files = 0
        counts = [0, 0]
        for path in files:
            lines = open(path).read().split('\n')
            out = []
            current = None
            body = []
            for line in lines:
                match = FUNC.match(line)
                if match:
                    current = match.group(1)
                if current is not None and line == '}':
                    start = int(current, 16)
                    if start in fallthrough and FIXED.strip() not in '\n'.join(body):
                        size = functions[start][0]
                        body.append(FIXED.rstrip('\n'))
                        body.append(f'\tsub_{start + size:08X}(ctx, base);')
                        counts[0] += 1
                    text = '\n'.join(body) + '\n'
                    text, n = fix_bda0(text, current)
                    counts[1] += n
                    out.extend(text.rstrip('\n').split('\n'))
                    out.append(line)
                    current = None
                    body = []
                    continue
                if current is not None:
                    body.append(line)
                else:
                    out.append(line)
            new = '\n'.join(out)
            if new != '\n'.join(lines):
                with open(path, 'w') as file:
                    file.write(new)
                changed_files += 1
        print(f'fix_generated.py {folder}: {len(functions)} functions, '
              f'{counts[0]} fall-throughs, {counts[1]} 8258BDA0 exits fixed, {changed_files} files changed')


if __name__ == '__main__':
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    main(sys.argv[1:])
