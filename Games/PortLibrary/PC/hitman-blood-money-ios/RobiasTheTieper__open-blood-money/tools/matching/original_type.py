import re

def debug_extent(rows, function, local):
    starts = [i for i, r in enumerate(rows) if r['is_stab'] and r['stab'] == 36
              and r['name'].startswith(function + ':F')]
    if len(starts) != 1:
        raise ValueError('missing or ambiguous original function scope')
    start = starts[0]
    ends = [i for i in range(start + 1, len(rows)) if rows[i]['is_stab'] and rows[i]['stab'] == 36]
    if not ends:
        raise ValueError('missing original function end')
    end = ends[0]
    if rows[end]['name']:
        raise ValueError('unterminated original function scope')
    records = [r for r in rows[start + 1:end] if r['name'].startswith(local + ':')]
    identities = {(r['name'], r['value'], r['st'], r['sc'], r['stab'], r['is_stab']) for r in records}
    if len(identities) != 1:
        raise ValueError('missing or ambiguous original local static debug')
    name, address, st, sc, stab, is_stab = identities.pop()
    match = re.fullmatch(re.escape(local) + r':V([0-9]+)', name)
    if not match or (st, sc, stab, is_stab) != (2, 3, 40, True):
        raise ValueError('wrong original local type or storage')
    type_id = match[1]
    definitions = []
    for r in rows:
        if r['is_stab'] and r['stab'] == 128:
            definitions += re.findall(r'(?<![0-9])' + type_id + r'=ar([0-9]+);(-?[0-9]+);(-?[0-9]+);([0-9]+)', r['name'])
    if len(definitions) != 1:
        raise ValueError('missing or ambiguous original array dimensions')
    index, lower, upper, element = definitions[0]
    lower, upper = int(lower), int(upper)
    chars = [r for r in rows if r['is_stab'] and r['stab'] == 128
             and r['name'] == 'char:t' + element + '=r' + element + ';0;127;']
    if len(chars) != 1:
        raise ValueError('original array element is not proven char')
    if lower != 0 or not 0 <= upper < 0xffffffff:
        raise ValueError('invalid or overflowing original array bounds')
    size = upper + 1
    if not 0 < address < address + size <= 0x100000000:
        raise ValueError('invalid or overflowing original array extent')
    return dict(address=address, size=size, start=rows[start]['value'], end=rows[end]['value'])
