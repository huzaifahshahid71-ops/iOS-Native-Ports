import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.diff_function import ensure_helpers, reference_code

ensure_helpers()

import debug_context as dc
from matching.disasm import render, symbol_table


def linemap(query):
    elf = dc.ELF(dc.REFERENCE)
    fn = dc.function_identity(query, elf)
    tables = dc.mdebug_tables(elf)
    unit, proc = dc.find_procedure(elf, tables, fn['address'], fn['symbol'])
    data = dc.unit_data(elf, tables, unit)
    symbols = data['symbols']
    extent = dc.function_extent(symbols, proc, fn['address'], fn['symbol'])
    start = fn['address']
    end = start + fn['size']
    cur = unit['name']
    out = {}
    for s in symbols[:extent['end']]:
        if s['stab'] == dc.N_SOL:
            cur = s['name']
        elif dc.is_line_label(s) and start <= s['value'] < end:
            out.setdefault(s['value'], []).append((cur.split('/')[-1].split('\\')[-1], s['index']))
    return fn, out, elf


def main():
    fn, lm, elf = linemap(sys.argv[1])
    for line in render(reference_code(elf, fn), fn['address'], symbol_table(elf)):
        tags = [f':{n}' if f.endswith('.cpp') else f'{f}:{n}' for f, n in lm.get(fn['address'] + line['offset'], [])]
        tag = '   ; ' + ' '.join(tags) if tags else ''
        print(f"{line['offset']:04x} {line['text']}{tag}")


main()
