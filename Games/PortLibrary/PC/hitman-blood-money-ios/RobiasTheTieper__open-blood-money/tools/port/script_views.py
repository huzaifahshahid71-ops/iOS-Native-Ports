#!/usr/bin/env python3
"""Check the scene scripts' views against the structs they overlay, on 32 and 64 bits.

A scene script function often reaches memory it does not own through a "view": a struct
declared in the function that lays out only the fields it touches, with byte padding in
between, or another function's frame type used for a callee's arguments. The views overlay
the script's variables (pSS->m_pScriptVariables), the state's variables
(pSS->m_pStateVariables), a callee's frame (pFrame->m_pNextVariables, a frame allocated with
SF.Alloc), the function's own frame (pFrame), a message payload (pData) or another script's
variables (x->m_pScriptVariables). On the EE every view lines up with the real struct, because
the PS2 modules rebuild byte for byte. On a 64-bit host the real struct grows wherever it holds
a pointer or a uptr slot, so a view whose padding is a byte count, or whose field is narrower
or wider than the real one, reaches the wrong bytes (docs/development/port/native-scripts.md).

  script_views.py [LEVEL ...] [--jobs N] [--unresolved [--unresolved]] [--clang CMD]

Each script file is compiled twice with clang's record layout dump (-fsyntax-only, so it is
quick): for mipsel, which is the EE layout (4-byte pointers, 8-byte aligned 64-bit types,
__mips__ defined, so uptr and SC_POINTER_SLOT are 32 bits), and for x86_64. Function-local
struct, union and typedef names are first made unique per function in a copy of the file
under build/script-views/, so every view's layout can be told apart. The dumps are cached.

Every use of a view is checked on its own: a cast followed by ->member, or a member reached
through a pointer variable typed as the view, from its assignment to the next. For the
member chain used (args.setIdle.idleSlot), each field is looked up in the real struct at the
same EE offset, and the use is a problem when

  [offset]   the field starts at another host offset than the real field (an offset inside an
             array of pointers scales with the element size),
  [narrow]   a store writes fewer host bytes than the real field holds (a u32 into a uptr or
             pointer slot leaves the upper half as it was; a load of the low half is fine),
  [wide]     the field is wider on the host than the real field (a uptr over a REF reads or
             writes the next field too), or
  [past end] the field lies past the end of the real struct.

A *(T *)&view->member access and a load converted at once to a 32-bit type ((REF)view->member)
are as wide as T. Two checks need no target:

  [narrow]   a *(s32 *)&p->member store (the original's int store to a pointer, for its alias
             set) to a member that is pointer-width on the host, whatever struct p is, and
  [fixup]    a save fixup range of code pointers, strings or script states (FIXUP_CODEPOINTERS,
             _ALT, FIXUP_STRINGS, FIXUP_SCRIPTSTATES) over a field that is not pointer-width on
             the host: the native fixup walker steps through it a pointer at a time, and the
             field holds a pointer.

The real struct is found from what the view points at:

  pSS->m_pScriptVariables    the variables struct named in the file's SCRIPTCREATOR; for a
                             module-support function, the variables of the scripts it runs on
                             (those whose function tables hold it, the files that call it, the
                             scripts an alien call to it is made on); a view padded with
                             SC_MEMBER_OFFSET(X_Variables, ...) overlays X_Variables
  pSS->m_pStateVariables     <State>_Variables, the longest prefix of the function's name
  next frame                 the frame of the callee: for a store, the first call after the use
                             in the same case; for a load, that one, the call just before it
                             (a message handler's calls return in place) and the calls made
                             with the resume index of the case labels leading to the use.
                             A callee is a &Controller_fc, a virtual slot
                             (SC_VIRTUAL_FUNCTION or m_pFunctionsVirtualTable[slot]) of the
                             file's table and of every table that extends it, an alien call's
                             SF.GetAlienVirtualTableEntry(script, offset) where the script was
                             found by name (SF.FindScriptStateByRef(..., "alllevels.human"),
                             directly or through a variable or a member stored elsewhere in the
                             level), or a controller held in a variable or a member that the
                             level stores &Controller_fc into. The use is fine when any of the
                             candidate callees' frames agrees.
  pFrame                     the function's own frame type (its controller's sizeof)
  pData                      MSG_<message>_Payload of an _on_<message> handler; a message with
                             no payload struct travels as EE words, so its view must have the
                             same layout on both; so must a view that reaches past the end of
                             a payload struct that names only the fields its handlers read
  x->m_pScriptVariables      another script's variables: the struct its fields agree with
                             (reported as a guess)

Views of SDK types and named views of *_Variables are taken as real. Uses whose target cannot
be found are counted by reason; --unresolved lists the local ones, twice also the named ones.
Exit status 1 when a problem is found.
"""
import argparse
import collections
from concurrent.futures import ThreadPoolExecutor
import hashlib
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parent))
import match_scripts  # noqa: E402

SOURCES = ROOT / 'src/scripts'
WORK = ROOT / 'build/script-views'
LEVELS = ('HIDEOUT', 'M00', 'M01', 'M02', 'M03', 'M04', 'M05', 'M06', 'M08', 'M09', 'M10', 'M11', 'M12', 'M13')
TARGETS = {32: 'mipsel-linux-gnu', 64: 'x86_64-linux-gnu', 'win': 'x86_64-windows-gnu'}
FLAGS = ['-fsyntax-only', '-nostdinc', '-std=gnu99', '-fsigned-char', '-w', '-DOPENBLOOD_ORIGINAL_SCRIPT_IMAGE',
         '-Xclang', '-fdump-record-layouts-canonical']
PAD_NAME = re.compile(r'pad|unknown|before|gap|skip|unused|reserved|filler|spacer', re.I)


def fail(message):
    sys.exit(f'script_views.py: {message}')


# ---------------------------------------------------------------- source text

def blank_comments_and_strings(text, directives=True, plain_strings=False):
    """The text with comments, the insides of string and character literals and (unless directives
    is False) preprocessor lines made spaces. With plain_strings, a string of only letters, digits,
    '_', '.' and '/' (a script name such as "alllevels.basefunc") is kept."""
    out = list(text)
    i, n = 0, len(text)
    while i < n:
        c = text[i]
        if text.startswith('//', i):
            j = text.find('\n', i)
            j = n if j < 0 else j
            out[i:j] = ' ' * (j - i)
            i = j
        elif text.startswith('/*', i):
            j = text.find('*/', i + 2)
            j = n if j < 0 else j + 2
            out[i:j] = [ch if ch == '\n' else ' ' for ch in text[i:j]]
            i = j
        elif c in '"\'':
            j = i + 1
            while j < n and text[j] != c:
                j += 2 if text[j] == '\\' else 1
            if not (plain_strings and c == '"' and re.fullmatch(r'[\w./]*', text[i + 1:j])):
                out[i + 1:j] = ' ' * (j - i - 1)
            i = j + 1
        elif directives and c == '#' and (i == 0 or text[i - 1] == '\n'):
            j = text.find('\n', i)
            while j > 0 and text[j - 1] == '\\':
                j = text.find('\n', j + 1)
            j = n if j < 0 else j
            out[i:j] = [ch if ch == '\n' else ' ' for ch in text[i:j]]
            i = j
        else:
            i += 1
    return ''.join(out)


FUNCTION_HEAD = re.compile(r'^[A-Za-z_][\w \t\*]*?\b([A-Za-z_]\w*)\s*\(([^;{}]*)\)\s*\{', re.M)


def functions(clean):
    """(name, body start, body end) of each function definition, from the blanked text."""
    result = []
    pos = 0
    while True:
        m = FUNCTION_HEAD.search(clean, pos)
        if not m:
            return result
        if m.group(1) in ('if', 'while', 'for', 'switch', 'sizeof'):
            pos = m.end()
            continue
        start = m.end() - 1
        depth, i = 0, start
        while i < len(clean):
            if clean[i] == '{':
                depth += 1
            elif clean[i] == '}':
                depth -= 1
                if depth == 0:
                    break
            i += 1
        result.append((m.group(1), start, i + 1))
        pos = i + 1


KEYWORDS = {'struct', 'union', 'enum', 'void', 'char', 'short', 'int', 'long', 'float', 'double', 'signed', 'unsigned',
            'const', 'volatile', '__attribute__'}
TAG_DEF = re.compile(r'\b(struct|union|enum)\s+(?!SC_GCC_LAYOUT\b)([A-Za-z_]\w*)\s*\{')


def local_type_names(body):
    """Tag and typedef names defined inside one function body."""
    names = {m.group(2): m.start() for m in TAG_DEF.finditer(body)}
    for m in re.finditer(r'\btypedef\b', body):
        depth, i = 0, m.end()
        while i < len(body):
            c = body[i]
            if c in '{([':
                depth += 1
            elif c in '})]':
                depth -= 1
            elif c == ';' and depth == 0:
                break
            i += 1
        tail = body[m.end():i]
        # the declarator name: the last identifier outside braces, brackets and parentheses
        flat, depth = [], 0
        for c in tail:
            if c in '{([':
                depth += 1
            elif c in '})]':
                depth -= 1
            elif depth == 0:
                flat.append(c)
        pointer = re.match(r'[^{]*?\(\s*\*\s*([A-Za-z_]\w*)\s*\)', tail)
        ids = [pointer.group(1)] if pointer else re.findall(r'[A-Za-z_]\w*', ''.join(flat))
        if ids and ids[-1] not in KEYWORDS:
            names.setdefault(ids[-1], m.start())
    return names


def rewrite(text, file_tag):
    """The source with each function-local type name made unique, and what was renamed.

    Returns (new text, {unique name: (original name, function, line)}). Preprocessor lines inside a
    function are renamed too (a local offset macro).
    Lengths change only inside identifiers, so line numbers stay the same.
    """
    clean = blank_comments_and_strings(text)
    with_directives = blank_comments_and_strings(text, directives=False)
    renames = {}
    edits = []
    funcs = functions(clean)
    for index, (name, start, end) in enumerate(funcs):
        body = clean[start:end]
        for local, at in local_type_names(body).items():
            unique = f'{local}__v{file_tag}_{index}'
            line = text.count('\n', 0, start + at) + 1
            renames[unique] = (local, name, line)
            scope = with_directives[start:end]
            for m in re.finditer(r'(?<![\w.>])' + re.escape(local) + r'\b', scope):
                edits.append((start + m.start(), start + m.end(), unique))
    edits.sort()
    out, last = [], 0
    for a, b, new in edits:
        out.append(text[last:a])
        out.append(new)
        last = b
    out.append(text[last:])
    return ''.join(out), renames


# ---------------------------------------------------------------- layout dumps

ROW = re.compile(r'^\s*(\d+)(?::(\d+)-(\d+))? \|( *)(.*?)\s*$')
SIZEOF = re.compile(r'\[sizeof=(\d+),')


class Record:
    def __init__(self, name, size, leaves):
        self.name = name
        self.size = size
        self.leaves = leaves  # [(path, offset, bits or None, ctype, field)]


def parse_dump(text):
    records = {}
    for block in text.split('*** Dumping AST Record Layout')[1:]:
        rows, size = [], None
        for line in block.splitlines()[1:]:
            m = ROW.match(line)
            if m:
                bits = (int(m.group(2)), int(m.group(3))) if m.group(2) is not None else None
                rows.append((int(m.group(1)), len(m.group(4)), m.group(5), bits))
                continue
            s = SIZEOF.search(line)
            if s:
                size = int(s.group(1))
                break
        if not rows:
            continue
        top = rows[0][2]
        name = re.sub(r'^(struct|union)\s+', '', top)
        leaves, stack = [], []
        for i, (off, depth, decl, bits) in enumerate(rows[1:], 1):
            nxt = rows[i + 1][1] if i + 1 < len(rows) else -1
            while stack and stack[-1][0] >= depth:
                stack.pop()
            ctype, field = split_decl(decl)
            stack.append((depth, field or '(anon)'))
            if nxt <= depth:
                leaves.append(('.'.join(f for _, f in stack), off, bits, ctype, field))
        if name not in records:
            records[name] = Record(name, size, leaves)
    return records


def split_decl(decl):
    """('unsigned int', 'firstPistol') from 'unsigned int firstPistol'; anonymous members have no name."""
    if decl.endswith(')') or ' ' not in decl:
        return decl, ''
    ctype, field = decl.rsplit(' ', 1)
    if field.startswith('*') or not re.fullmatch(r'[A-Za-z_]\w*', field):
        return decl, ''
    return ctype, field


BASE_SIZES = {'char': 1, 'signed char': 1, 'unsigned char': 1, '_Bool': 1, 'short': 2, 'unsigned short': 2,
              'int': 4, 'unsigned int': 4, 'float': 4, 'long long': 8, 'unsigned long long': 8, 'double': 8}


def type_size(ctype, bits, records):
    """Size in bytes of a canonical C type on the given target, or None."""
    t = re.sub(r'\b(const|volatile)\b', '', ctype).strip()
    t = re.sub(r'\s+', ' ', t)
    if t.endswith('*') or '(*)' in t:
        return bits // 8
    m = re.match(r'^(.*?)\[(\d+)\]$', t)
    if m:
        inner = type_size(m.group(1).strip(), bits, records)
        return None if inner is None else inner * int(m.group(2))
    if t in ('long', 'unsigned long'):
        return bits // 8
    if t in BASE_SIZES:
        return BASE_SIZES[t]
    if t.startswith('enum '):
        return 4
    name = re.sub(r'^(struct|union) ', '', t)
    if name in records and records[name].size is not None:
        return records[name].size
    return None


def element(ctype):
    """The element type of an array type, or None."""
    t = re.sub(r'\b(const|volatile)\b', '', ctype).strip()
    m = re.match(r'^(.*?)\[(\d+)\]$', t)
    return m.group(1).strip() if m else None


def clang_command(option):
    if option:
        return option.split()
    if os.environ.get('OPENBLOOD_CLANG'):
        return os.environ['OPENBLOOD_CLANG'].split()
    if shutil.which('clang'):
        return ['clang']
    if shutil.which('zig'):
        return ['zig', 'clang']
    fail('no clang found; pass --clang "zig clang" or set OPENBLOOD_CLANG')


def target_flags(bits):
    """The dump flags. Both dumps run the code generator (to an assembly file that is thrown away):
    with -fsyntax-only, clang computes a record's layout only when the front end needs it, which
    differs between the targets. On mipsel nothing needs the size of a frame union that only
    SF.Alloc(sizeof(...)) uses; on x86_64 the size_t-to-u32 conversion check does, and some views
    are laid out on one target only."""
    return ['-S', '-o', os.devnull] + [f for f in FLAGS if f != '-fsyntax-only']


def dump_file(path, level, file_tag, clang):
    """Rewrite one script file and dump its record layouts for both targets."""
    text = path.read_text(encoding='latin-1')
    new_text, renames = rewrite(text, file_tag)
    out_dir = WORK / level
    out_dir.mkdir(parents=True, exist_ok=True)
    copy = out_dir / path.name
    if not copy.exists() or copy.read_text(encoding='latin-1') != new_text:
        copy.write_text(new_text, encoding='latin-1')
    includes = ['-I' + str(SOURCES / level), '-I' + str(ROOT / 'port/scriptsdk/include'), '-I' + str(SOURCES),
                '-I' + str(ROOT / 'port')]
    key = hashlib.sha256((new_text + ' '.join(clang) + ' '.join(target_flags(64)) + ' codegen-dumps').encode('latin-1', 'replace'))
    for header in sorted((SOURCES / level).glob('*.h')) + sorted((SOURCES / 'Alllevels').glob('*.h')) + \
            [SOURCES / 'payloads.h', ROOT / 'port/scriptsdk/include/openblood/decompiled.h',
             ROOT / 'port/scriptsdk/include/openblood/script.h']:
        if header.exists():
            key.update(header.read_bytes())
    digest = key.hexdigest()[:16]
    dumps = {}
    for bits, target in TARGETS.items():
        out = out_dir / f'{path.stem}.{bits}.{digest}.txt'
        if not out.exists():
            for old in out_dir.glob(f'{path.stem}.{bits}.*.txt'):
                old.unlink()
            p = subprocess.run(clang + ['--target=' + target] + target_flags(bits) + includes + [str(copy)],
                               capture_output=True, text=True, errors='replace')
            if p.returncode != 0:
                errors = [l for l in p.stderr.splitlines() if 'error' in l][:5]
                fail(f'{path} does not compile for {target}:\n' + '\n'.join(errors))
            out.write_text(p.stdout)
        dumps[bits] = parse_dump(out.read_text())
    return new_text, renames, dumps


# ---------------------------------------------------------------- finding views

CREATOR = re.compile(r'SCRIPTCREATOR\s+__ob_script_\w+\s*=\s*\{\s*"(\w+)"\s*,\s*(?:sizeof\((\w+)\)|0(?:x0)?\s*,)')
CONTROLLER = re.compile(r'FUNCTIONCONTROLLER\s+(\w+)\s*=\s*\{\s*(\w+)\s*,\s*sizeof\((?:struct\s+|union\s+)?(\w+)\)')
CASE = re.compile(r'\bcase\s+(0x[0-9A-Fa-f]+|\d+)\s*:')
QUAL = r'(?:(?:const|volatile|struct|union)\s+)*'
POINTER_EXPR = (r'[A-Za-z_]\w*(?:\[\w+\])?(?:\s*(?:->|\.)\s*\w+(?:\[\w+\])?)*'
                r'(?:\s*\((?:[^()]|\([^()]*\))*\))?')
CAST = re.compile(r'\(\s*' + QUAL + r'([A-Za-z_]\w*)(?:\s+(?:const|volatile))*\s*\*\s*\)\s*(&?\s*' + POINTER_EXPR + ')')
DECL = re.compile(r'(?:^|[;{}(]|\bcase\s+\d+\s*:)\s*' + QUAL + r'([A-Za-z_]\w*)(?:\s+(?:const|volatile))*\s*\*\s*'
                  r'(?:(?:const|volatile)\s+)*([A-Za-z_]\w*)\s*(=\s*[^;]*)?;', re.M)
ASSIGN = re.compile(r'(?<![\w.>])([A-Za-z_]\w*)\s*=\s*(?:\([^()]*\*\s*\)\s*)?(' + POINTER_EXPR + r')\s*;')


class View:
    def __init__(self, level, path, function, line, type_name, kind, detail, position, accessed):
        self.level, self.path, self.function, self.line = level, path, function, line
        self.type_name, self.kind, self.detail, self.position = type_name, kind, detail, position
        self.accessed = accessed  # the member names the function reaches through this view, or None for all
        self.guess = False
        self.access_type = None   # the type of a *(T *)&view->member access
        self.write = None         # True for a store to the member, False for a load, None when unknown


LEADING_CASTS = re.compile(r'^\s*(?:\(\s*[^()]*\*\s*\)\s*)*')


def classify(expr, aliases):
    """What a pointer expression points at: (kind, detail), or None."""
    e = re.sub(r'\s+', '', LEADING_CASTS.sub('', expr))
    kind_of = lambda name: aliases[name][0] if name in aliases else 'frame' if name == 'pFrame' else None
    if re.fullmatch(r'\w+', e) and e in aliases:
        return aliases[e]  # a message handler's pFrame may be a frame it allocated for its calls
    if e.startswith('&'):
        m = re.fullmatch(r'&(\w+)->header', e)
        return ('frame', None) if m and kind_of(m.group(1)) == 'frame' else None
    if e == 'pSS->m_pScriptVariables':
        return ('vars', None)
    if e == 'pSS->m_pStateVariables':
        return ('state', None)
    if e.startswith('SF.Alloc('):
        return ('next', None)
    if e in ('pFrame', '__ob_rt_frame(pSS)', 'pSS->m_pVariables'):
        return ('frame', None)
    m = re.fullmatch(r'(\w+)(?:->header\.|\.header\.|->)m_pNextVariables', e)
    if m and kind_of(m.group(1)) == 'frame':
        return ('next', None)
    if e == 'pData':
        return ('payload', None)
    m = re.fullmatch(r'(\w+(?:\[\w+\])?)->m_pScriptVariables', e)
    if m:
        return ('other', m.group(1))
    if re.fullmatch(r'\w+', e) and e in aliases:
        return aliases[e]
    return None


def member_uses(body, var, start, end):
    """(member or None, position) of each use of pointer var in body[start:end]; None: used whole."""
    uses = []
    for m in re.finditer(r'(?<![\w.>])' + re.escape(var) + r'\b', body[start:end]):
        at = start + m.start()
        after = body[start + m.end():start + m.end() + 200]
        before = body[max(0, at - 40):at]
        member = re.match(r'\s*->\s*(\w+(?:\s*\.\s*\w+)*)', after)
        if re.search(r'\*\s*\)\s*$', before):
            continue  # cast to another view: a view use of its own
        if re.search(r'\bgoto\s+$', before) or re.match(r'\s*:(?!:)', after):
            continue  # a label of the same name
        if member and re.match(r'header\b', member.group(1)):
            continue  # the LocalVarEntry every frame starts with
        if member:
            uses.append((re.sub(r'\s+', '', member.group(1)), at))
        elif re.match(r'\s*=[^=]', after) or re.match(r'\s*[,;)]', after) and re.search(r'\*\s*$', before):
            continue  # an assignment to the pointer, or its declaration
        elif re.search(r'[^=!<>]=\s*$', before) and re.match(r'\s*;', after):
            continue  # copied to another pointer, whose uses are views of their own
        elif re.match(r'\s*[!=]=\s*(NULL|0)\b', after) or re.match(r'\s*\)', after) and before.endswith('(!'):
            continue  # a null test
        elif re.search(r'__ob_rt_\w+\(\s*pSS\s*,(?:[^;]*,)?\s*$', before) or re.search(r'SF\.Free\(\s*$', before):
            continue  # passed as the frame of a call, or freed
        else:
            uses.append((None, at))
    return uses


ACCESS_SIZES = {'u8': 1, 's8': 1, 'char': 1, 'u16': 2, 's16': 2, 'anim': 2, 'u32': 4, 's32': 4, 'f32': 4, 'REF': 4,
                'int': 4, 'ScriptArgumentWord': 4}
ACCESS_CAST = re.compile(r'\*\s*\(\s*((?:const\s+|volatile\s+)*\w+)\s*(?:const\s+|volatile\s+)*\*\s*\)\s*&\s*\(?\s*$')
VALUE_CAST = re.compile(r'\(\s*(\w+)\s*\)\s*\(?\s*$')
WRITE = re.compile(r'\s*(?:(?:[-+*/%|&^]|<<|>>)?=(?!=)|\+\+|--)')


def access_at(body, start, end):
    """(type of a *(T *)& access or None, whether it stores) for a member access whose view expression
    starts at start and whose '->' follows end."""
    tail = re.match(r'\s*->\s*\w+(?:\s*(?:\.\s*\w+|\[[^\]]*\]))*', body[end:end + 300])
    after = body[end + tail.end():end + tail.end() + 20] if tail else ''
    before = body[max(0, start - 60):start]
    cast = ACCESS_CAST.search(before)
    access = re.sub(r'\b(?:const|volatile)\s+', '', cast.group(1)) if cast else None
    write = bool(WRITE.match(after)) or bool(re.search(r'(?:\+\+|--)\s*$', before))
    value = VALUE_CAST.search(before)
    if not cast and not write and value and value.group(1) in ACCESS_SIZES:
        access = value.group(1)  # a load converted to a 32-bit value at once: (REF)view->member
    return access, write


def find_views(level, path, text, renames, records32):
    """Every view use in a file's functions: what type, over what, and which members."""
    clean = blank_comments_and_strings(text, plain_strings=True)
    views = []
    line_at = lambda pos: clean.count('\n', 0, pos) + 1
    for name, start, end in functions(clean):
        body = clean[start:end]
        aliases = {}       # variable -> (kind, detail) of what it points at, at this point of the body
        declared = {}      # variable -> pointee type name
        events = []
        for m in DECL.finditer(body):
            init = m.group(3)
            events.append((m.start(2), 'decl', m.group(2), m.group(1), init[1:] if init else None, m.end()))
        for m in ASSIGN.finditer(body):
            events.append((m.start(), 'assign', m.group(1), None, m.group(2), m.end()))
        for m in CAST.finditer(body):
            events.append((m.start(), 'cast', None, m.group(1), m.group(2), m.end()))
        events.sort(key=lambda e: e[0])
        assignments = collections.defaultdict(list)
        for e in events:
            if e[1] in ('decl', 'assign'):
                assignments[e[2]].append(e[0])
        found = []
        for pos, what, var, type_name, expr, stop in events:
            target = classify(expr, aliases) if expr else None
            if what in ('decl', 'assign'):
                if what == 'decl':
                    declared[var] = type_name
                elif var not in declared:
                    continue
                aliases.pop(var, None)
                if target:
                    aliases[var] = target
                    later = [p for p in assignments[var] if p > pos]
                    for member, at in member_uses(body, var, stop, later[0] if later else len(body)):
                        found.append((at, declared[var], target, None if member is None else {member},
                                      access_at(body, at, at + len(var)) if member else (None, None)))
                elif expr and '__v' in declared[var]:
                    found.append((pos, declared[var], ('unclassified', expr.strip()), None, (None, None)))
            elif re.search(r'=\s*$', body[max(0, pos - 40):pos]):
                continue  # the source of an assignment: the variable's uses count
            elif target or '__v' in type_name:
                member = re.match(r'\s*\)\s*(?:->|\.)\s*(\w+(?:\s*\.\s*\w+)*)', body[stop:stop + 200])
                found.append((pos, type_name, target or ('unclassified', expr.strip()),
                              {re.sub(r'\s+', '', member.group(1))} if member else None,
                              access_at(body, pos, stop + body[stop:stop + 200].index(')') + 1) if member else (None, None)))
        for pos, type_name, (kind, detail), accessed, (access_type, write) in found:
            if type_name not in records32:
                continue
            view = View(level, path, name, line_at(start + pos), type_name, kind, detail, pos, accessed)
            view.access_type, view.write = access_type, write
            view.body = body
            views.append(view)
    return views


def resume_index(text):
    try:
        return int(text, 0)
    except ValueError:
        return -1  # an index held in a variable


CALL_START = re.compile(r'__ob_rt_(call|call_any|call_state|alien_call)\s*\(')
VIRTUAL = re.compile(r'^(?:SC_VIRTUAL_FUNCTION\(\s*pSS\s*,\s*(\w+)\s*\)|'
                     r'\(\([^()]*\)\s*pSS->m_pFunctionsVirtualTable\)\[\s*(\w+)\s*\])$')


def call_arguments(body, open_paren):
    """The top-level arguments of the call whose '(' is at open_paren."""
    args, depth, start = [], 0, open_paren + 1
    for i in range(open_paren, len(body)):
        c = body[i]
        if c in '([{':
            depth += 1
        elif c in ')]}':
            depth -= 1
            if depth == 0:
                args.append(body[start:i].strip())
                return args
        elif c == ',' and depth == 1:
            args.append(body[start:i].strip())
            start = i + 1
    return args


def constant_value(name, body, text):
    """The value of an enumeration constant or macro named name, from the function or the file."""
    if re.fullmatch(r'0x[0-9A-Fa-f]+|\d+', name):
        return int(name, 0)
    for scope in (body, text):
        # an enumerator may be an expression (SlotMoveToPos = 0x70 / 4)
        m = re.search(r'\b' + re.escape(name) + r'\s*=\s*((?:0x[0-9A-Fa-f]+|\d+)(?:\s*[-+*/]\s*(?:0x[0-9A-Fa-f]+|\d+))*)\s*[,}\n]', scope)
        if m:
            flat = re.sub(r'\b0x[0-9A-Fa-f]+\b', lambda h: str(int(h.group(0), 16)), m.group(1))
            return int(eval(flat.replace('/', '//'), {'__builtins__': {}}))
        m = re.search(r'\b' + re.escape(name) + r'\s*=\s*(0x[0-9A-Fa-f]+|\d+)\b', scope) or \
            re.search(r'#define\s+' + re.escape(name) + r'\s+\(?(0x[0-9A-Fa-f]+|\d+)\)?', scope)
        if m:
            return int(m.group(1), 0)
    return None


def constant_expression(expr, body, text):
    """The value of a small constant expression of literals and named constants, or None."""
    names = {}
    for name in set(re.findall(r'\b[A-Za-z_]\w*\b', expr)):
        value = constant_value(name, body, text)
        if value is None:
            return None
        names[name] = value
    flat = re.sub(r'\b[A-Za-z_]\w*\b', lambda m: str(names[m.group(0)]), expr)
    flat = re.sub(r'\b0x[0-9A-Fa-f]+\b', lambda m: str(int(m.group(0), 16)), flat)
    if not re.fullmatch(r'[\d\s+*/()-]+', flat):
        return None
    try:
        return int(eval(flat, {'__builtins__': {}}))
    except Exception:
        return None


def last_assignment(target, body, pos):
    """The expression last assigned to target (a name or member expression) before pos, and where."""
    pattern = r'(?<![\w.>])' + re.escape(target).replace(r'\-\>', r'\s*->\s*') + r'\s*=\s*([^;=][^;]*);'
    found = list(re.finditer(pattern, body[:pos]))
    return (found[-1].group(1), found[-1].start()) if found else (None, None)


def script_table(expr, body, pos, context):
    """The virtual function table of the script a ScriptState expression was found by name as."""
    name = script_name(expr, body, pos, context.get('found_by_field', {}))
    return context['tables'].get(name) if name else None


def slot_overrides(table, slot, context):
    """The controllers a virtual slot can hold: the table's own and those of every table that extends it.

    A script running a base script's function, or found as its base script, may be a derived script
    whose table overrides the slot. A table extends another when it is at least as long and agrees
    with it in most slots.
    """
    names = {table[slot]} if table[slot] else set()
    for other in context.get('tables', {}).values():
        if other is table or len(other) < len(table) or not other[slot]:
            continue
        same = sum(1 for a, b in zip(table, other) if a == b)
        if same * 2 >= len(table):
            names.add(other[slot])
    if not names:
        return None
    return names.pop() if len(names) == 1 else tuple(sorted(names))


def callee_name(expr, body, pos, context, depth=0):
    """The controller a call's controller argument names, or None when it is not known statically."""
    e = re.sub(r'\s+', ' ', expr).strip()
    m = re.fullmatch(r'&\s*(\w+)', e)
    if m:
        return m.group(1)
    m = VIRTUAL.match(e)
    if m and context.get('table'):
        slot = constant_value(m.group(1) or m.group(2), body, context['text'])
        table = context['table']
        if slot is not None and 0 <= slot < len(table):
            return slot_overrides(table, slot, context)
        return None
    m = re.fullmatch(r'SF\.GetAlienVirtualTableEntry\((.*),(.*)\)(?:->\w+)?', e)
    if m:
        table = script_table(m.group(1), body, pos, context)
        offset = constant_expression(m.group(2), body, context['text'])
        if table and offset is not None and offset % 4 == 0 and 0 <= offset // 4 < len(table):
            return slot_overrides(table, offset // 4, context)
        return None
    if re.fullmatch(r'[\w>.-]+', e.replace(' ', '')) and depth < 2:
        source, at = last_assignment(e.replace(' ', ''), body, pos)
        if source:
            return callee_name(source, body, at, context, depth + 1)
        member = re.fullmatch(r'.*(?:->|\.)(\w+)', e.replace(' ', ''))
        stored = context.get('controllers_by_field', {}).get(member.group(1), ()) if member else ()
        if stored:  # a controller the caller stored in a frame member: hold->whileHeld
            return stored[0] if len(stored) == 1 else tuple(sorted(stored))
    return None


def calls_in(body, context):
    """(position, controller name or None, resume index) of each runtime call in a function body."""
    calls = []
    for m in CALL_START.finditer(body):
        args = call_arguments(body, m.end() - 1)
        if m.group(1) == 'alien_call':
            index = args[3] if len(args) > 4 else ''
            callee = callee_name(args[4], body, m.start(), context) if len(args) > 4 else None
        else:
            index = args[2] if len(args) > 3 else ''
            callee = callee_name(args[3], body, m.start(), context) if len(args) > 3 else None
        calls.append((m.start(), callee, resume_index(index)))
    return calls


def callees_at(body, pos, context, write=None):
    """The controllers whose frame the next-frame pointer can hold at pos.

    A store fills the arguments of the first call after pos in the same case. A load reads that
    frame too, or the results of the call that returned there: the last call before pos in the
    same case (a message handler's calls return in place) or a call made with the resume index of
    a case label that leads to pos. A name of None stands for a call whose callee is not known
    statically (an alien call, a controller held in a variable).
    """
    cases = [(m.start(), m.end(), int(m.group(1), 0)) for m in CASE.finditer(body)]
    before = [c for c in cases if c[0] <= pos]
    later = [c for c in cases if c[0] > pos]
    region_end = later[0][0] if later else len(body)
    found = []
    calls = calls_in(body, context)
    region_start = before[-1][0] if before else 0
    following = [c for c in calls if pos <= c[0] < region_end]
    if following:
        found.append(following[0][1])
        if write:
            return [name for callee in found for name in (callee if isinstance(callee, tuple) else (callee,))]
    preceding = [c for c in calls if region_start <= c[0] < pos]
    if preceding:
        found.append(preceding[-1][1])  # a call that returned in place (a message handler's)
    labels = []
    for i in range(len(before) - 1, -1, -1):
        labels.append(before[i][2])
        if i == 0 or body[before[i - 1][1]:before[i][0]].strip():
            break
    for index in labels:
        found += [c[1] for c in calls if c[2] == index]
    return [name for callee in found for name in (callee if isinstance(callee, tuple) else (callee,))]


# ---------------------------------------------------------------- comparing

def named_path(path):
    """A leaf's path without its anonymous unions and structs: the member chain the source writes."""
    return '.'.join(part for part in path.split('.') if part != '(anon)')


def reaches(path, accessed):
    """Whether a use of one of the member chains in accessed reads or writes the leaf at path."""
    if accessed is None:
        return True
    name = named_path(path)
    return any(name == chain or name.startswith(chain + '.') for chain in accessed)


def compare(view_name, real_name, r32, r64, accessed=None, access_type=None, write=None):
    """Problems of one view against one real record, as strings.

    A field that is narrower on the host than the real one is a problem only for a store (it leaves
    the upper half of the real slot as it was); a load of the low half is the same value. A
    *(T *)&view->member access is as wide as T."""
    v32, v64, R32, R64 = r32[view_name], r64[view_name], r32[real_name], r64[real_name]
    problems = []
    real = list(zip(R32.leaves, R64.leaves))
    for (path, o32, bits, t32, field), (_, o64, bits64, t64, _) in zip(v32.leaves, v64.leaves):
        if not field or (PAD_NAME.search(field) and element(t32) and type_size(element(t32), 32, r32) == 1):
            continue
        if not reaches(path, accessed):
            continue
        s32 = type_size(t32, 32, r32) if not bits else None
        s64 = type_size(t64, 64, r64) if not bits else None
        best = None
        for (rp, ro32, rbits, rt32, rf), (_, ro64, _, rt64, _) in real:
            rs32 = type_size(rt32, 32, r32) if not rbits else None
            if rbits:
                if bits and ro32 == o32 and rbits == bits:
                    best = (rp, ro32, ro64, rbits, rt32, rt64, rs32)
                continue
            if rs32 is None:
                continue
            if ro32 <= o32 < ro32 + rs32:
                if best is None or ro32 >= best[1]:
                    best = (rp, ro32, ro64, rbits, rt32, rt64, rs32)
        if best is None:
            if o32 >= R32.size:
                problems.append(f'[past end] {path} at EE {o32:#x} lies past the end of {real_name} ({R32.size:#x})')
            continue
        rp, ro32, ro64, rbits, rt32, rt64, rs32 = best
        delta = o32 - ro32
        expected = ro64 + delta
        el32, el64 = element(rt32), element(rt64)
        if el32 is not None:
            e32, e64 = type_size(el32, 32, r32), type_size(el64, 64, r64)
            if e32 and e64 and e32 != e64:
                expected = ro64 + (delta // e32) * e64 + delta % e32
        if o64 != expected:
            problems.append(f'[offset] {path} ({t32}) at EE {o32:#x}: host {o64:#x}, but {rp} ({rt64}) is at host '
                            f'{expected:#x}')
            continue
        if access_type in ACCESS_SIZES and accessed is not None and named_path(path) in accessed:
            s32 = s64 = ACCESS_SIZES[access_type]
        if delta == 0 and not bits and not rbits and s32 is not None and s32 <= rs32:
            rs64 = type_size(rt64, 64, r64)
            if s64 is not None and rs64 is not None and s64 < rs64 and write is False:
                continue
            if s64 is not None and rs64 is not None and (s64 > rs64 or s64 < rs64 and s32 == rs32):
                problems.append(f'[{"wide" if s64 > rs64 else "narrow"}] {path} ({t64}) at EE {o32:#x} is {s64} bytes on the host, but {rp} ({rt64}) is '
                                f'{rs64}')
    return problems


def same_on_both(view_name, r32, r64, accessed):
    """Whether the fields a view use reaches have the same offsets and sizes on the EE and the host."""
    for (path, o32, bits, t32, field), (_, o64, _, t64, _) in zip(r32[view_name].leaves, r64[view_name].leaves):
        if not reaches(path, accessed):
            continue
        if o32 != o64 or (not bits and type_size(t32, 32, r32) != type_size(t64, 64, r64)):
            return False
    return True


def accessed_leaves(view_name, r32, accessed):
    return [l for l in r32[view_name].leaves
            if l[4] and not (PAD_NAME.search(l[4]) and element(l[3]) and type_size(element(l[3]), 32, r32) == 1)
            and reaches(l[0], accessed)]


def agreement(view_name, real_name, r32, accessed):
    """How many of the view's used fields start where a real field of the same EE size or name starts."""
    real = {}
    for path, off, bits, ctype, field in r32[real_name].leaves:
        real.setdefault(off, []).append((field.lower(), None if bits else type_size(ctype, 32, r32)))
    score = 0
    leaves = accessed_leaves(view_name, r32, accessed)
    for path, off, bits, ctype, field in leaves:
        size = None if bits else type_size(ctype, 32, r32)
        if any(f == field.lower() or (size is not None and s == size) or (bits and s is None)
               for f, s in real.get(off, ())):
            score += 1
    return score, len(leaves)


def guess_variables(view, r32, all_vars):
    """The script variables struct another script's view most likely overlays, or None.

    The candidate must hold every field the view uses, and most of those fields must start where a
    field of the same EE size or the same name starts. Among the best, the smallest struct wins: a
    base script's struct, which its derived scripts share.
    """
    leaves = accessed_leaves(view.type_name, r32, view.accessed)
    if not leaves:
        return None
    end = max(l[1] for l in leaves)
    best = None
    for name in all_vars:
        rec = r32[name]
        if rec.size is None or rec.size <= end:
            continue
        score, total = agreement(view.type_name, name, r32, view.accessed)
        key = (score, -rec.size)
        if score * 4 >= total * 3 and (best is None or key > best[0]):
            best = (key, name)
    return best[1] if best else None


# ---------------------------------------------------------------- driver

def script_name(expr, body, pos, found_by_field, depth=0):
    """The script name a ScriptState expression was found by ("alllevels_basefunc"), or None.

    A variable is traced to its last assignment in the function; a member that the function does
    not assign is looked up among the level's stores of a found script into a member of that name.
    """
    e = re.sub(r'\s+', ' ', expr).strip()
    e = re.sub(r'\(\s*\([^()]*\*\s*\)\s*(\w+)\s*\)', r'\1', e)  # ((volatile Frame *)frame)->member
    m = re.fullmatch(r'SF\.FindScriptStateByRef\(.*,\s*"([\w.]+)"\s*\)', e)
    if m:
        return m.group(1).replace('.', '_').lower()
    m = re.fullmatch(r'SF\.FindScriptStateByRef\(.*,\s*(\w+)\s*\)', e)
    if m:  # the name held in a variable: const char *humanClass = "alllevels.human";
        named = re.search(r'\b' + m.group(1) + r'\s*(?:\[\s*\])?\s*=\s*"([\w.]+)"', body)
        return named.group(1).replace('.', '_').lower() if named else None
    if depth < 3 and re.fullmatch(r'[\w>.-]+', e.replace(' ', '')):
        source, at = last_assignment(e.replace(' ', ''), body, pos)
        if source:
            return script_name(source, body, at, found_by_field, depth + 1)
        m = re.fullmatch(r'.*(?:->|\.)(\w+)', e.replace(' ', ''))
        if m and len(found_by_field.get(m.group(1), ())) == 1:
            return next(iter(found_by_field[m.group(1)]))
    return None


def controllers_by_field(results):
    """{member: controllers}: the level's stores of &Controller_fc into a member of that name."""
    stored = collections.defaultdict(set)
    for path, text, renames, dumps in results:
        for m in re.finditer(r'(?:->|\.)\s*(\w+)\s*=\s*&\s*(\w+_fc)\b', text):
            stored[m.group(1)].add(m.group(2))
    return {member: sorted(names) for member, names in stored.items()}


def fields_found_by_name(results):
    """{member: script names}: the level's stores of SF.FindScriptStateByRef(..., "name") into a member."""
    found_by_field = collections.defaultdict(set)
    for path, text, renames, dumps in results:
        for m in re.finditer(r'(?:->|\.)\s*(\w+)\s*=\s*SF\.FindScriptStateByRef\([^;]*"([\w.]+)"\s*\)', text):
            found_by_field[m.group(1)].add(m.group(2).replace('.', '_').lower())
    return found_by_field


def scripts_running(results, creators, tables, controllers, found_by_field, stored_controllers):
    """{controller: set of script variables structs it can run on}, for every controller of a level.

    A controller runs on the scripts whose virtual function tables hold it, on the script of a file
    that calls it, and, for an alien call, on the script the call's target was found as. A
    module-support function called from another one runs on that one's scripts as well.
    """
    script_vars = {script.lower(): variables for path in creators for script, variables in creators[path] if variables}
    runs_on = collections.defaultdict(set)
    calls_from = collections.defaultdict(set)  # controller -> controllers whose functions call it
    fc_of = collections.defaultdict(list)
    for fc, (function, _) in controllers.items():
        if function:
            fc_of[function].append(fc)
    for script, table in tables.items():
        for name in table:
            if name and script in script_vars:
                runs_on[name].add(script_vars[script])
    for path, text, renames, dumps in results:
        own = creators[path][0][1] if len(creators[path]) == 1 else None
        context = {'text': text, 'tables': tables, 'found_by_field': found_by_field,
                   'controllers_by_field': stored_controllers,
                   'table': functions_table(text, creators[path][0][0]) if len(creators[path]) == 1 else None}
        clean = blank_comments_and_strings(text, plain_strings=True)
        for function, start, end in functions(clean):
            body = clean[start:end]
            for m in CALL_START.finditer(body):
                args = call_arguments(body, m.end() - 1)
                if m.group(1) == 'alien_call':
                    if len(args) < 5:
                        continue
                    callee = callee_name(args[4], body, m.start(), context)
                    script = script_name(args[1], body, m.start(), found_by_field)
                    for name in (callee if isinstance(callee, tuple) else (callee,)):
                        if name and script in script_vars:
                            runs_on[name].add(script_vars[script])
                elif len(args) > 3:
                    callee = callee_name(args[3], body, m.start(), context)
                    for name in (callee if isinstance(callee, tuple) else (callee,)):
                        if name and own:
                            runs_on[name].add(own)
                        elif name:
                            calls_from[name].update(fc_of.get(function, ()))
    changed = True
    while changed:
        changed = False
        for callee, callers in calls_from.items():
            for caller in callers:
                if not runs_on[caller] <= runs_on[callee]:
                    runs_on[callee] |= runs_on[caller]
                    changed = True
    return runs_on


# Problems left on purpose (docs/development/port/native-scripts.md, "Left as they are"): the text
# of the problem names them. M09_M09_Civilian_Variables.savedResult made pointer-width overran a
# variables block in M09 at frame 1; the handle is only ever compared with 0.
KNOWN = ()  # fields left as they are on purpose; none since savedResult was widened (25 November 2026)
FIXUP_ARRAY = re.compile(r'unsigned\s+short\s+(\w+)\[\]\s*=\s*\{([^}]*)\}')
POINTER_FIXUPS = ('FIXUP_CODEPOINTERS', 'FIXUP_CODEPOINTERS_ALT', 'FIXUP_STRINGS', 'FIXUP_SCRIPTSTATES')


def fixup_ranges(text):
    """(array, kind, struct, first member, last member) of each save fixup range in a file."""
    for m in FIXUP_ARRAY.finditer(text):
        kind = None
        for entry in re.finditer(r'(FIXUP_\w+)|SC_MEMBER_OFFSET\(\s*(\w+)\s*,\s*([\w.]+)\s*\)\s*,\s*'
                                 r'SC_MEMBER_END\(\s*(\w+)\s*,\s*([\w.]+)\s*\)', m.group(2)):
            if entry.group(1):
                kind = entry.group(1)
            elif kind:
                yield m.group(1), kind, entry.group(2), entry.group(3), entry.group(5)


def fixup_problems(text, r32, r64):
    """A save fixup range of pointers (code pointers, strings, script states) over a field that is
    not pointer-width on the host: the native fixup walker steps through the range a pointer at a time."""
    problems = []
    for array, kind, struct, first, last in fixup_ranges(text):
        if kind not in POINTER_FIXUPS or struct not in r32 or struct not in r64:
            continue
        leaves = list(zip(r32[struct].leaves, r64[struct].leaves))
        inside = lambda path, name: named_path(path) == name or named_path(path).startswith(name + '.')
        start = [l for l in leaves if inside(l[0][0], first)]
        end = [l for l in leaves if inside(l[0][0], last)]
        if not start or not end:
            continue
        lo = start[0][0][1]
        hi = end[-1][0][1] + (type_size(end[-1][0][3], 32, r32) or 4)
        for (path, o32, bits, t32, field), (_, o64, _, t64, _) in leaves:
            if lo <= o32 < hi and not bits:
                s64 = type_size(t64, 64, r64)
                element64 = type_size(element(t64), 64, r64) if element(t64) else s64
                if element64 != 8:
                    problems.append(f'[fixup] {array}: {kind} over {struct}.{named_path(path)} ({t64}), '
                                    f'{element64} bytes on the host')
    return problems


ALLOC = re.compile(r'(?<![\w.>])([A-Za-z_][\w.>\-\s]*?)\s*=\s*(?:\([^()]*\)\s*)?SF\.Alloc(?:NM)?\s*\(')
SIZEOF_EXPR = re.compile(r'sizeof\s*\(\s*(\*?)\s*(?:struct\s+|union\s+)?([A-Za-z_]\w*)\s*\)')


def frame_type_size(name, bits, records):
    """type_size, also for a typedef of a tagged struct (LocalVarEntry for struct _LocalVarEntry)."""
    size = type_size(name, bits, records)
    return size if size is not None else type_size('_' + name, bits, records)


ENUMERATORS = {}
ENUM_VALUES = {}
ENUMERATOR = re.compile(r'(?<![\w.>])([A-Za-z_]\w*)\s*=\s*([^,;{}=]+?)\s*[,}]')


def enumerators(scope):
    """name -> expression of each `name = expression` followed by ',' or '}' in a scope (enumerators), first
    definition first; cached by the scope string's identity."""
    key = id(scope)
    if key not in ENUMERATORS or ENUMERATORS[key][0] is not scope:
        table = {}
        for m in ENUMERATOR.finditer(scope):
            table.setdefault(m.group(1), m.group(2))
        ENUMERATORS[key] = (scope, table)
    return ENUMERATORS[key][1]


def size_value(expr, body, pos, bits, records, depth=0, text=''):
    """The smallest value a frame size expression has on the given target, from its literals and
    sizeof terms, or None when it has none (a size read only from a controller at run time).

    A size held in a variable takes the constants the function assigns to it before pos (a
    minimum the code then raises to a virtual slot's m_lInputSize); a term read at run time
    counts as 0."""
    e = re.sub(r'\(\s*(?:u16|u32|s32|int|unsigned(?:\s+int)?|unsigned\s+short)\s*\)', '', expr).strip()
    e = re.sub(r'\b(0x[0-9A-Fa-f]+|\d+)[uU]\b', r'\1', e)
    known = [False]

    def sized(m):
        name = m.group(2)
        if m.group(1):
            # sizeof(*frame): the type frame points to, from its declaration
            decl = re.search(r'(?:struct\s+|union\s+)?([A-Za-z_]\w*)\s*\*\s*(?:const\s+|volatile\s+)*' +
                             re.escape(name) + r'\b', body)
            if not decl:
                raise ValueError(name)
            name = decl.group(1)
        size = frame_type_size(name, bits, records)
        if size is None:
            raise ValueError(name)
        known[0] = True
        return str(size)

    try:
        flat = SIZEOF_EXPR.sub(sized, e)
    except ValueError:
        return None
    flat = re.sub(r'\b[\w.>\-\[\]]*m_lInputSize\b', '0', flat.replace(' ', ''))
    if re.fullmatch(r'[A-Za-z_]\w*', flat) and depth < 3:
        values = []
        for m in re.finditer(r'(?<![\w.>])' + re.escape(flat) + r'\s*=\s*([^;=][^;]*);', body[:pos]):
            v = size_value(m.group(1), body, m.start(), bits, records, depth + 1, text)
            if v:
                values.append(v)
        if values:
            return min(values)
    if depth < 3:
        # enumerators (enum { ChildFrameSize = sizeof(...) }) of the function or the file
        def constant(m):
            for scope in (body, text):
                expr = enumerators(scope).get(m.group(0))
                if expr is not None:
                    key = (id(scope), m.group(0), bits)
                    if key not in ENUM_VALUES:
                        ENUM_VALUES[key] = None  # a constant defined from itself stays unknown
                        ENUM_VALUES[key] = size_value(expr, scope, len(scope), bits, records, depth + 1, text)
                    v = ENUM_VALUES[key]
                    if v is not None:
                        known[0] = True
                        return str(v)
            return m.group(0)
        flat = re.sub(r'(?<![\w])(?!0x)[A-Za-z_]\w*', constant, flat)
    flat = re.sub(r'\b0x[0-9A-Fa-f]+\b', lambda m: str(int(m.group(0), 16)), flat)
    if not re.fullmatch(r'[\d+*()-]+', flat):
        return None
    if not known[0] and not re.search(r'[1-9]', flat):
        return None
    try:
        value = int(eval(flat, {'__builtins__': {}}))
    except Exception:
        return None
    return value or None


def frame_size_problems(text, r32, r64, controllers, context):
    """[frame size] a frame allocated for a callee (pFrame->m_pNextVariables = SF.Alloc(...), or a
    message handler's own call frame) that is big enough for the callee's frame on the EE but not
    on the host. The size is a byte count (0x18, sizeof(LocalVarEntry) + 4) or the sizeof of a view
    that is smaller than the callee's frame on the host; the callee then writes past the block."""
    problems = []
    clean = blank_comments_and_strings(text, plain_strings=True)
    for name, start, end in functions(clean):
        body = clean[start:end]
        allocs = []
        found = []
        callees_of = {}
        for m in ALLOC.finditer(body):
            target = re.sub(r'\s+', '', m.group(1))
            args = call_arguments(body, m.end() - 1)
            if not args:
                continue
            base = re.fullmatch(r'(.+?)(?:->header\.|\.header\.|->)m_pNextVariables', target)
            if not base and re.fullmatch(r'\w+', target):
                # child = SF.Alloc(size); pFrame->m_pNextVariables = child;
                stored = re.search(r'(?<![\w.>])([\w>.-]+?)\s*(?:->header\.|\.header\.|->)m_pNextVariables\s*=\s*' +
                                   re.escape(target) + r'\s*;', body[m.end():])
                base = stored
            frame = re.sub(r'\s+', '', base.group(1)) if base else target
            allocs.append((m.start(), frame, args[0]))
        if not allocs:
            continue
        for m in CALL_START.finditer(body):
            args = call_arguments(body, m.end() - 1)
            alien = m.group(1) == 'alien_call'
            if len(args) < (5 if alien else 4):
                continue
            frame_arg = re.sub(r'\s+', '', args[2] if alien else args[1])
            frame_arg = re.sub(r'^\(LocalVarEntry\*\)', '', frame_arg)
            frame_arg = re.sub(r'^&(.+)->header$', r'\1', frame_arg)
            controller = args[4] if alien else args[3]
            candidates = [a for a in allocs if a[1] == frame_arg or
                          (a[1] in ('pFrame', '__ob_rt_frame(pSS)') and frame_arg in ('pFrame', 'pSS->m_pVariables'))]
            if not candidates:
                continue
            before = [a for a in candidates if a[0] < m.start()]
            at, frame, size_expr = (before or candidates)[-1]
            # a virtual slot or a controller held in a variable is sized at run time from its own
            # m_lInputSize when the allocation reads one
            dynamic = re.sub(r'\s+', '', controller) + '->m_lInputSize' in re.sub(r'\s+', '', body)
            slot = VIRTUAL.match(re.sub(r'\s+', ' ', controller).strip())
            if slot and not dynamic:
                # the same slot read through the table: controllers[Slot]->m_lInputSize
                name = re.escape(slot.group(1) or slot.group(2))
                dynamic = bool(re.search(r'(?:\[\s*' + name + r'\s*\]|SC_VIRTUAL_FUNCTION\(\s*pSS\s*,\s*' + name +
                                         r'\s*\))\s*->\s*m_lInputSize', body))
            callee = callee_name(controller, body, m.start(), context)
            names = callee if isinstance(callee, tuple) else (callee,)
            for c in names:
                if c is None or c not in controllers or dynamic:
                    continue
                frame_type = controllers[c][1]
                need32, need64 = frame_type_size(frame_type, 32, r32), frame_type_size(frame_type, 64, r64)
                have32 = size_value(size_expr, body, at, 32, r32, text=clean)
                have64 = size_value(size_expr, body, at, 64, r64, text=clean)
                if None in (need32, need64, have32, have64):
                    if os.environ.get('SCRIPT_VIEWS_FRAME_SKIPPED'):
                        print(f'skipped: {name}: SF.Alloc({size_expr}) -> {have32}/{have64}; {c} {need32}/{need64}')
                    continue
                callees_of.setdefault(at, {})[c] = (frame_type, need32, need64)
                if need64 > have64 and need32 <= have32:
                    line = text.count('\n', 0, start + at) + 1
                    found.append((line, name, f'[frame size] SF.Alloc({re.sub(chr(10) + r"\s*", " ", size_expr)}) '
                                     f'is {have32} bytes on the EE and {have64} on the host; {c} needs '
                                     f'{need32} and {need64} ({frame_type})', at))
        for line, fn, p, at in found:
            if os.environ.get('SCRIPT_VIEWS_FRAME_CALLEES'):
                # every callee the allocation serves, for the union of their frames
                p += ' [callees: ' + ', '.join(f'{t} {a}/{b}' for c, (t, a, b) in sorted(callees_of[at].items())) + ']'
            problems.append((line, fn, p))
    return problems


def windows_layout_problems(linux, windows, renames):
    """[windows layout] a record laid out differently for x86_64-windows-gnu than for x86_64-linux-gnu.
    MinGW (like MSVC) starts a field that follows bitfields of another type in a new storage unit
    (struct { s32 a : 1; u8 count; } puts count at 4, not 1), so a view that lines up on Linux reads
    other fields on Windows. SC_GCC_LAYOUT on the struct gives it GCC's layout there."""
    problems = []
    for name, rec in linux.items():
        other = windows.get(name)
        if other is None:
            continue
        if rec.size != other.size or [(l[0], l[1], l[2]) for l in rec.leaves] != [(l[0], l[1], l[2]) for l in other.leaves]:
            shown = renames.get(name, (name,))[0]
            moved = next(((a[0], a[1], b[1]) for a, b in zip(rec.leaves, other.leaves) if a[1] != b[1]), None)
            where = f'; {named_path(moved[0])} at {moved[1]:#x}, on Windows {moved[2]:#x}' if moved else ''
            problems.append(f'[windows layout] {shown}: {rec.size} bytes on Linux, {other.size} on Windows{where}')
    return problems


def narrow_access(view, r32, r64):
    """A *(T *)&p->member store whose T is the member's EE width but narrower than the member on the host.

    The original stored some pointers through an int (*(s32 *)&args->followUp = 0, for its alias set).
    The store is right on the EE whatever the struct, so it is checked against the view's own member.
    """
    if not view.write or view.access_type not in ACCESS_SIZES or view.accessed is None:
        return []
    size = ACCESS_SIZES[view.access_type]
    problems = []
    for (path, o32, bits, t32, field), (_, o64, _, t64, _) in zip(r32[view.type_name].leaves, r64[view.type_name].leaves):
        if bits or named_path(path) not in view.accessed:
            continue
        s32, s64 = type_size(t32, 32, r32), type_size(t64, 64, r64)
        if s32 == size and s64 is not None and s64 > size:
            problems.append(f'[narrow] *({view.access_type} *)& store to {path} ({t64}), {s64} bytes on the host')
    return problems


def sdk_types():
    names = set()
    for header in (ROOT / 'port/scriptsdk/include/openblood').glob('*.h'):
        text = header.read_text(encoding='latin-1')
        names.update(re.findall(r'\}\s*(?:__attribute__\(\(.*?\)\)\s*)?([A-Za-z_]\w*)\s*;', text))
        names.update(re.findall(r'\b(?:struct|union)\s+([A-Za-z_]\w*)\s*\{', text))
    return names


def functions_table(text, script):
    """The controller names of a script's virtual function table, by slot (None for an empty slot)."""
    m = re.search(r'FUNCTIONCONTROLLER\s*\*\s*const\s+' + re.escape(script) + r'_functions\[\]\s*=\s*\{([^}]*)\}', text)
    if not m:
        return None
    entries = [e.strip() for e in m.group(1).split(',') if e.strip()]
    return [e[1:].strip() if e.startswith('&') else None for e in entries]


def survey(levels, jobs, clang, show_unresolved):
    problems, unresolved, checked, flat_payloads = set(), collections.Counter(), 0, 0
    sdk = sdk_types()
    unresolved_list = []
    for level in levels:
        files = match_scripts.level_script_sources(level, SOURCES)
        shared_flags = match_scripts.load_shared_flags(SOURCES / level)
        with ThreadPoolExecutor(max_workers=jobs) as pool:
            raw_results = list(pool.map(lambda a: (a[1],) + dump_file(a[1], level, a[0], clang), enumerate(files)))
        results = [
            (path, match_scripts.apply_shared_flags(text, shared_flags)
             if path.parent.name == 'Alllevels' else text, renames, dumps)
            for path, text, renames, dumps in raw_results
        ]
        r32, r64, controllers, creators = {}, {}, {'__ob_rt_change_state': (None, 'ScriptStateChangeArguments')}, {}
        local_names = {}
        for path, text, renames, dumps in results:
            local_names.update(renames)
            for name, rec in dumps[32].items():
                r32.setdefault(name, rec)
            for name, rec in dumps[64].items():
                r64.setdefault(name, rec)
            for m in CONTROLLER.finditer(text):
                controllers[m.group(1)] = (m.group(2), m.group(3))
            creators[path] = CREATOR.findall(text)
        aliases = {}  # typedef M09_M09_Civilian_X_Frame M09_M09_Postweddingshooter_X_Frame;
        for path, text, renames, dumps in results:
            aliases.update({new: old for old, new in re.findall(r'^typedef\s+(\w+)\s+(\w+)\s*;', text, re.M)})
        for fc, (fn, frame) in list(controllers.items()):
            while frame in aliases and frame not in r32:
                frame = aliases[frame]
            controllers[fc] = (fn, frame)
        frame_of_function = {fn: frame for fc, (fn, frame) in controllers.items() if fn}
        all_vars = sorted(n for n in r32 if n.endswith('_Variables') and '__v' not in n)
        tables = {}
        for path, text, renames, dumps in results:
            for script, _ in creators[path]:
                table = functions_table(text, script)
                if table is not None:
                    tables[script.lower()] = table
        found_by_field = fields_found_by_name(results)
        referenced = set()
        for path, text, renames, dumps in results:
            referenced.update(re.findall(r'&\s*(\w+_fc)\b', text))
        stored_controllers = controllers_by_field(results)
        script_of_vars = {variables: script.lower() for p_ in creators for script, variables in creators[p_] if variables}
        runs_on = scripts_running(results, creators, tables, controllers, found_by_field, stored_controllers)
        fc_of = collections.defaultdict(list)
        for fc, (function, _) in controllers.items():
            fc_of[function].append(fc)
        for path, text, renames, dumps in results:
            context = {'text': text, 'table': None, 'tables': tables, 'runs_on': runs_on, 'fc_of': fc_of,
                       'found_by_field': found_by_field, 'referenced': referenced,
                       'controllers_by_field': stored_controllers}
            if len(creators[path]) == 1:
                context['table'] = functions_table(text, creators[path][0][0])
            for p in windows_layout_problems(dumps[64], dumps['win'], renames):
                problems.add(f'{path.relative_to(ROOT).as_posix()}:1: (Windows layout): {p}')
            for p in fixup_problems(text, r32, r64):
                problems.add(f'{path.relative_to(ROOT).as_posix()}:1: (save fixups): {p}')
            for line, function, p in frame_size_problems(text, r32, r64, controllers, context):
                problems.add(f'{path.relative_to(ROOT).as_posix()}:{line}: {function}: {p}')
            for view in find_views(level, path, text, renames, dumps[32]):
                view.context = context
                if context['table'] is None:
                    # a module-support function: its virtual calls go through the table of a
                    # script it runs on (the smallest, a base whose derived tables extend it)
                    running = set()
                    for fc in fc_of.get(view.function, ()):
                        running |= runs_on.get(fc, set())
                    scripts = sorted((r32[v].size if v in r32 else 0, script_of_vars[v])
                                     for v in running if v in script_of_vars)
                    if scripts and scripts[0][1] in tables:
                        view.context = dict(context, table=tables[scripts[0][1]])
                where = f'{path.relative_to(ROOT).as_posix()}:{view.line}: {view.function}: '
                shown = local_names.get(view.type_name, (view.type_name,))[0]
                local = view.type_name in local_names
                for p in narrow_access(view, r32, r64):
                    problems.add(f'{where}{shown}: {p}')
                if view.type_name in sdk or (not local and view.kind in ('vars', 'state', 'other') and
                                             view.type_name.endswith('_Variables')):
                    continue
                reals, why = resolve(view, creators[path], controllers, frame_of_function, r32, all_vars)
                if view.type_name in reals:
                    continue
                unknown = None in reals
                reals = [r for r in reals if r in r64]
                if not reals and view.kind == 'payload' and same_on_both(view.type_name, r32, r64, view.accessed):
                    flat_payloads += 1  # a message with no payload struct is copied as EE words
                    continue
                if not reals:
                    why = why or 'alien call or controller held in a variable'
                    unresolved[(view.kind, why, local)] += 1
                    unresolved_list.append((where, shown, view.kind, why, local))
                    continue
                results_by_real = sorted(((compare(view.type_name, r, r32, r64, view.accessed, view.access_type, view.write), r) for r in reals),
                                         key=lambda x: len(x[0]))
                found, real = results_by_real[0]
                if view.kind in ('vars', 'other', 'state') and any('past the end' in p for p in found):
                    # a function that runs on another script's variables (a useable's function
                    # called on the actor), or a view padded from a base script's struct that
                    # reaches into a derived script's fields: find the struct the fields agree with
                    other = guess_variables(view, r32, all_vars)
                    if other and other in r64:
                        found, real, view.guess = compare(view.type_name, other, r32, r64, view.accessed, view.access_type, view.write), other, True
                if (view.kind == 'payload' and found and all('past the end' in p for p in found) and
                        same_on_both(view.type_name, r32, r64, view.accessed)):
                    # a payload struct names only the fields its handlers read (MSG_perception_Payload
                    # holds the event code of a whole perception record): past its end the message
                    # is EE words, as for a message with no payload struct
                    flat_payloads += 1
                    continue
                if found and unknown:
                    why = 'alien call or controller held in a variable'
                    unresolved[(view.kind, why, local)] += 1
                    unresolved_list.append((where, shown, view.kind, why, local))
                    continue
                checked += 1
                note = ' (target guessed from field names)' if view.guess else ''
                for p in found:
                    problems.add(f'{where}view {shown} of {view.kind} {real}{note}: {p}')
    known = {p for p in problems if any(k in p for k in KNOWN)}
    problems -= known
    for p in sorted(problems, key=lambda s: (s.split(':')[0], int(s.split(':')[1]), s)):
        print(p)
    print(f'{checked} view uses checked, {len(problems)} problems')
    for p in sorted(known):
        print(f'known, left as it is: {p}')
    if flat_payloads:
        print(f'{flat_payloads} payload view uses of messages with no payload struct have the same layout on both')
    if unresolved:
        print('view uses with no known target:')
        for (kind, why, local), n in sorted(unresolved.items(), key=lambda x: (not x[0][2], x[0][0], str(x[0][1]))):
            print(f'  {n:5} {"local" if local else "named"} views of {kind}: {why}')
    if show_unresolved:
        for where, shown, kind, why, local in unresolved_list:
            if local or show_unresolved > 1:
                print(f'  {where}{shown} of {kind}: {why}')
    return 1 if problems else 0


def view_basis(body, type_name):
    """The struct names a local view sizes its padding from (SC_MEMBER_OFFSET/SC_MEMBER_END), if any."""
    m = re.search(r'\b(?:struct|union)\s+' + re.escape(type_name) + r'\s*\{', body)
    if m:
        start = m.end() - 1
    else:
        m = re.search(r'\}\s*(?:__attribute__\(\([^;]*\)\)\s*)?' + re.escape(type_name) + r'\s*;', body)
        if not m:
            return set()
        depth, start = 0, None
        for i in range(m.start(), -1, -1):
            if body[i] == '}':
                depth += 1
            elif body[i] == '{':
                depth -= 1
                if depth == 0:
                    start = i
                    break
        if start is None:
            return set()
    depth = 0
    for end in range(start, len(body)):
        if body[end] == '{':
            depth += 1
        elif body[end] == '}':
            depth -= 1
            if depth == 0:
                break
    return set(re.findall(r'SC_MEMBER_(?:OFFSET|END)\(\s*(\w+)\s*,', body[start:end]))


def resolve(view, creators, controllers, frame_of_function, r32, all_vars):
    """([candidate real record names], reason when there are none)."""
    kind = view.kind
    if kind in ('vars', 'other', 'state'):
        basis = [b for b in view_basis(view.body, view.type_name) if b.endswith('_Variables') and b in r32]
        if len(basis) == 1:
            return basis, None  # the view says which script's variables it lays out
    if kind == 'vars':
        owners = [v for name, v in creators if view.function.startswith(name + '_') or view.function == name]
        if len(creators) == 1:
            owners = [creators[0][1]]
        if owners:
            return owners[:1], None
        running = set()
        for fc in view.context['fc_of'].get(view.function, ()):
            running |= view.context['runs_on'].get(fc, set())
        if running:
            # a module-support function: the scripts it runs on, smallest first (a base script's
            # struct, which its derived scripts share)
            return sorted(running, key=lambda n: (r32[n].size if n in r32 else 0, n))[:1], None
        if not any(fc in view.context['referenced'] for fc in view.context['fc_of'].get(view.function, ())):
            return [], 'a function nothing calls'
        best = guess_variables(view, r32, all_vars)
        if best:
            view.guess = True
            return [best], None
        return [], 'not one creator in the file, and no struct agrees with the fields'
    if kind == 'state':
        own = {v for _, v in creators}
        parts = view.function.split('_')
        for n in range(len(parts) - 1, 0, -1):
            name = '_'.join(parts[:n]) + '_Variables'
            if name in r32 and name not in own:
                return [name], None
        return [], 'no state variables struct'
    if kind == 'frame':
        frame = frame_of_function.get(view.function)
        return ([frame], None) if frame else ([], 'function has no controller')
    if kind == 'next':
        callees = callees_at(view.body, view.position, view.context, view.write)
        if not callees:
            return [], 'no call found'
        if any(c is not None and c not in controllers for c in callees):
            return [], 'controller not in the level'
        return [controllers[c][1] if c else None for c in callees], None
    if kind == 'payload':
        m = re.search(r'_on_(\w+)$', view.function)
        if m and f'MSG_{m.group(1)}_Payload' in r32:
            return [f'MSG_{m.group(1)}_Payload'], None
        return [], 'payload struct unknown'
    if kind == 'other':
        best = guess_variables(view, r32, all_vars)
        if best:
            view.guess = True
            return [best], None
        return [], 'another script; no struct agrees with the fields'
    if kind == 'unclassified':
        return [], 'source is not a known pointer: ' + re.sub(r'\s+', ' ', view.detail)
    return [], 'unknown'


def main():
    parser = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    parser.add_argument('levels', nargs='*', default=LEVELS)
    parser.add_argument('--jobs', type=int, default=os.cpu_count() or 4)
    parser.add_argument('--clang', help='the clang command (default: $OPENBLOOD_CLANG, clang, or zig clang)')
    parser.add_argument('--unresolved', action='count', default=0,
                        help='list the local views whose target is not known (twice: the named ones too)')
    args = parser.parse_args()
    for level in args.levels:
        if level not in LEVELS:
            fail(f'unknown level {level}')
    sys.exit(survey(args.levels, args.jobs, clang_command(args.clang), args.unresolved))


if __name__ == '__main__':
    main()
