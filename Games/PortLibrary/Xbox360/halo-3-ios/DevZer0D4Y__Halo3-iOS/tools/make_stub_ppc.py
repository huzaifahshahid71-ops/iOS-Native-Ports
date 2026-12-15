#!/usr/bin/env python3
"""Writes a stand-in for XenonRecomp's output, so the runtime builds and links
without a game: every recompiled function the runtime names becomes a weak
stub that reports itself and aborts (the runtime's own definitions win).

Usage: tools/make_stub_ppc.py <output dir>
then configure with -DH3_PPC_DIR=<output dir> (ios/build.sh: STUB=1 PPC=...).
Nothing in it comes from the game; it's for checking that ports compile.
"""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NAME = re.compile(r'\b(sub_[0-9A-F]{8}|__imp__[A-Za-z0-9_]+)\b')


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    out = sys.argv[1]
    os.makedirs(out, exist_ok=True)
    names = {'_xstart'}
    for top in ('H3Recomp', 'H3Native'):
        for directory, _, files in os.walk(os.path.join(ROOT, top)):
            for name in files:
                if name.endswith(('.cpp', '.h', '.inl', '.mm')):
                    with open(os.path.join(directory, name), errors='ignore') as f:
                        names |= set(NAME.findall(f.read()))
    # XenonRecomp emits each function as __imp__sub_X (the code) and a weak
    # sub_X; replacements reach the original through the pasted __imp__ name.
    names |= {'__imp__' + n for n in names if n.startswith('sub_')}
    names = sorted(names)

    def write(name, text):
        with open(os.path.join(out, name), 'w') as f:
            f.write(text)

    write('ppc_config.h', '#pragma once\n// Stand-in (tools/make_stub_ppc.py): no game code.\n'
          '#ifndef PPC_CONFIG_H_INCLUDED\n#define PPC_CONFIG_H_INCLUDED\n'
          '#define PPC_IMAGE_BASE 0x82000000ull\n#define PPC_IMAGE_SIZE 0x1000000ull\n'
          '#define PPC_CODE_BASE 0x82100000ull\n#define PPC_CODE_SIZE 0x800000ull\n#endif\n')
    write('ppc_recomp_shared.h', '#pragma once\n#include "ppc_config.h"\n#include "ppc_context.h"\nextern "C" {\n'
          + ''.join(f'PPC_EXTERN_FUNC({n});\n' for n in names) + '}\n')
    write('ppc_recomp.0.cpp', '#include "ppc_recomp_shared.h"\n')
    write('ppc_func_mapping.cpp', '#include "ppc_recomp_shared.h"\nPPCFuncMapping PPCFuncMappings[] = { { 0, nullptr } };\n')
    write('import_stubs.cpp', '#include "ppc_recomp_shared.h"\n#include <cstdio>\n#include <cstdlib>\nextern "C" {\n'
          + ''.join(f'__attribute__((weak)) PPC_FUNC({n}) {{ fprintf(stderr, "[stub] {n}: no game code linked\\n"); abort(); }}\n'
                    for n in names) + '}\n')
    print(f'{out}: {len(names)} stand-in functions')


if __name__ == '__main__':
    main()
