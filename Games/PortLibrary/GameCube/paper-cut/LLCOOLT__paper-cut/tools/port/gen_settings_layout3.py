#!/usr/bin/env python3
"""The settings table regrouped: 22 tabs -> 13 Settings tabs, then Modes, Journal and Wardrobe.

Two jobs, python only (no game build):

  gen_settings_layout3.py --generate OLD_LAYOUT.cpp MAP.json
      (Done once, for the regroup. kLayout is kept by hand from then on: rows added or moved since are
      listed in LATE and MOVED below so the check still knows them; do not generate over hand edits.)
      Rewrites kLayout's body in port/settings/settings_layout.cpp from the old table (the file as it
      was before the regroup: tabs, Enhancements' PAGE lines, groups) and map.json (one entry per shown
      row: old [tab, page, group], label, new "home" and "sub" page). Each row keeps its own line:
      its comment, .lab("id"), .fold() and NEW marker; only where it is listed changes, and the tab
      its feature names is said with FROM(label, "<that tab>") when it is no longer the tab it is
      under. Rows the map does not list (the rows folded into the Remake rules' categories) stay
      folded, under Adventure > Remake rules.

  gen_settings_layout3.py [--check] [MAP.json]
      Reads today's kLayout and checks it: every row once, (tab named, label) never twice, at most
      6 pages a Settings tab and 8 shown rows a page that are not inside another row's panel (the
      arithmetic of --settings-layout-check, port/settings/settings_ui.cpp, from the sources:
      portSettingsSetInside / SetInsideOnly / SetCovered calls and mode_panels.cpp's kInside), with
      the run-time Experimental switches kHome places. With MAP.json: every mapped row is on the page
      the map gives it. Exit code 1 and each offender named when something is off.
"""
import collections
import json
import os
import re
import sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
LAYOUT = os.path.join(ROOT, 'port', 'settings', 'settings_layout.cpp')
FEATURES = os.path.join(ROOT, 'port', 'settings', 'features')

# The 14 Settings tabs and their pages, in order (the plan's 2.3 with 9.1's names; Presets first, 0.7.0's setups),
# then the three that are not Settings categories in the Start menu.
TABS = [
    ('Presets', ['Presets']),
    ('Adventure', ['Style and hero', 'Difficulty and battle rules', 'Twists', 'Challenges', 'Randomizer',
                   'Remake rules']),
    ('Helpers', ['Speed', 'Skip and rewind', 'Travel and maps', 'Saving and collecting', 'Battle',
                 'Partners and badges']),
    ('Extras', ['Restored content', 'Story extras', 'After the story', 'New badges and dishes', 'Just for fun', 'Side jobs']),
    ('Multiplayer', ['Co-op', 'Brothers and teams', 'Notes and echoes', 'Online', 'Online rooms']),
    ('Games and mods', ['Your games', 'Remake', 'Paper Mario 64', 'PM64: foes and more', 'Super Paper Mario',
                        'Sticker Star', 'Mods']),
    ('Tools', ['Timer', 'Practice states', 'Debug', 'Edit the file', 'Editors', 'Streaming']),
    ('Display', ['Screen', 'Frame rate', 'Picture', 'HUD and pop-ups']),
    ('Graphics', ['Quality', 'Remake look and HD', 'Remaster and light', 'Paper and 3D', 'Loading and drivers']),
    ('Audio', ['Volume', 'Output', 'Soundtrack']),
    ('Controls', ['Controllers', 'Rumble and light', 'Touch layout', 'Touch play', 'Mouse and more']),
    ('Accessibility', ['Seeing', 'Hearing and reading', 'Finding your way', 'Action commands', 'Battle info', 'Ways to play']),
    ('Saves', ['Saving', 'Backups and sync', 'Move to another device']),
    ('General', ['Language', 'Starting', 'Updates and help', 'Your settings', 'Tips', 'More']),
    ('Modes', ['Party', 'Battles', 'Runs', 'Story', 'Daily', 'Shown']),
    ('Journal', ['Notes', 'Progress']),
    ('Wardrobe', ['Mario and Luigi', 'Peach', 'Bowser', 'Goombella and Koops', 'Flurrie and Bobbery', 'Mowz and Vivian',
                  'Status bar']),
]
SETTINGS_TABS = [t for t, _ in TABS[:14]]
# the 8-rows-a-page budget: the Settings tabs' pages and the Modes tab's (the Journal's and the Wardrobe's
# are pages of their own in the Start menu: lists, not Settings pages)
BUDGET_TABS = SETTINGS_TABS + ['Modes']
MAX_PAGES, MAX_ROWS = 6, 8
# (Games and mods: a page per game, Paper Mario 64's two: 7, settings_ui.cpp's kMaxPagesGames)
MAX_PAGES_OF = {'Games and mods': 7}

TAB_NOTES = {
    'Adventure': "// --- The game (the Settings home's left column) ---\n"
                 "    // This save file's rules: the hero, the difficulty, the twists, the remake's changes",
    'Helpers': '// Paper Cut\'s helpers: less waiting, less walking, less losing',
    'Extras': '// Added content: what the game cut, new scenes, new badges, toys',
    'Multiplayer': '// Playing together (its party games are on the Modes tab)',
    'Games and mods': '// The player\'s other games (the remake, Paper Mario 64, Super Paper Mario) and mods',
    'Tools': '// Speedrun, practice and streaming tools, the file editor and the makers',
    'Display': "// --- This device (the Settings home's right column) ---",
    'Modes': '// --- Not Settings categories in the Start menu: its Modes tab, the Journal and the Wardrobe. Their rows\n'
             '    // keep a place here for the full page, the launcher, search and tests. ---',
}

# the Start menu's Settings home shows these itself (the quick row, the actions): placed in General > More
# for the full page and the launcher, and not counted in that page's budget
HOME_ROWS = {'Photo mode': 1, 'Back to the launcher': 2}

# rows the two-row remake look added after map.json was made: where the one "Remake look" row went
LATE = {
    ('Graphics', 'Remake characters'): ('Settings > Graphics', 'Remake look and HD'),
    ('Graphics', 'Remake menus'): ('Settings > Graphics', 'Remake look and HD'),
    ('Graphics', 'Remake rooms'): ('Settings > Graphics', 'Remake look and HD'),
    # added by hand when the discoverability work was merged in (discover.cpp)
    ('General', 'Feature notices'): ('Settings > General', 'Updates and help'),
    ('General', 'Things to try'): ('Settings > General', 'Updates and help'),
}
# rows moved by hand since the map was made (label: where the table has it now), so the page keeps to 8 rows
MOVED = {'Setup codes': ('Settings > General', 'Your settings')}
GONE = {('Graphics', 'Remake look')}  # in the map, no longer a row

ROW = re.compile(r'^(\s*)(TAB|PAGE|GROUP|ITEM|FROM|NEW|NEW_FROM|REMAKE|REMAKE_NEW)\("((?:[^"\\]|\\.)*)"'
                 r'(?:\s*,\s*("[^"]*"|[A-Z_]+))?\)(.*)$')


def read_lines(path):
    return open(path, encoding='utf-8', newline='').read().replace('\r\n', '\n').split('\n')


def eol_of(path):
    return '\r\n' if '\r\n' in open(path, encoding='utf-8', newline='').read() else '\n'


def table_span(lines):
    start = next(i for i, l in enumerate(lines) if l.startswith('const Row kLayout[]'))
    end = next(i for i in range(start, len(lines)) if lines[i].startswith('};'))
    return start, end


def parse(path):
    """kLayout's rows, in order: tab, page, group, label, the tab its feature names, and its own line's
    tail (.lab, .fold, .home, the comment) with the comment and #if lines that belong to it."""
    lines = read_lines(path)
    start, end = table_span(lines)
    rows = []
    tab = page = group = None
    lead = []  # comment and #if lines waiting for the row they stand before
    for i in range(start + 1, end):
        l = lines[i]
        s = l.strip()
        if not s:
            continue
        if s.startswith('#endif'):
            rows[-1]['after'].append(l)
            continue
        if s.startswith('#if'):
            lead.append(l)
            continue
        if s.startswith('//'):
            # (a comment set in past the rows' own column carries the last row's comment on)
            if rows and not lead and len(l) - len(l.lstrip()) > 4 and rows[-1]['line'] == i - 1 - len(rows[-1]['more']):
                rows[-1]['more'].append(l)
            else:
                lead.append(l)
            continue
        m = ROW.match(l)
        assert m, ('line %d not understood' % (i + 1), l)
        _, kind, text, frm, rest = m.groups()
        if kind in ('TAB', 'PAGE', 'GROUP'):
            if kind == 'TAB':
                tab, page, group = text, None, None
            elif kind == 'PAGE':
                page, group = text, None
            else:
                group = text
            lead = []  # (what stood before a heading was about the old heading)
            continue
        if frm is not None and frm.startswith('"'):
            frm = frm[1:-1]
        elif frm is not None:
            frm = '@' + frm  # (a macro's name: PORT_EXPERIMENTAL_TAB)
        if kind.startswith('REMAKE'):
            frm = 'Enhancements'
        lab = re.search(r'\.lab\("([^"]+)"\)', rest)
        rows.append(dict(line=i, tab=tab, page=page, group=group, label=text,
                         decl=frm if frm is not None else tab, on_page=page is not None and frm is None,
                         new=kind in ('NEW', 'NEW_FROM', 'REMAKE_NEW'), rest=rest, lead=lead, more=[], after=[],
                         lab=lab.group(1) if lab else None, fold='.fold()' in rest,
                         home=int(re.search(r'\.home\((\d)\)', rest).group(1)) if '.home(' in rest else 0))
        lead = []
    return lines, rows


def unescape(label):
    return label.replace('\\"', '"').replace('\\\\', '\\')


def destination(home, sub):
    if home.startswith('Settings > '):
        return home[len('Settings > '):], sub
    if home == 'Start menu > Modes':
        return 'Modes', sub
    if home == 'Start menu > Journal':
        return 'Journal', sub
    if home.startswith('Wardrobe'):
        return 'Wardrobe', sub
    if home == 'Settings home':
        return 'General', 'More'
    raise AssertionError(('no such home', home))


def generate(old_path, map_path):
    _, rows = parse(old_path)
    themap = json.load(open(map_path, encoding='utf-8'))
    by_old = {}
    for e in themap:
        k = (e['old'][0], e['old'][1], e['old'][2], e['label'])
        assert k not in by_old, ('twice in the map', k)
        by_old[k] = e
    pages = collections.OrderedDict(((t, g), []) for t, gs in TABS for g in gs)
    used = set()
    for r in rows:
        label = unescape(r['label'])
        k = (r['tab'], r['page'], r['group'], label)
        if k in by_old:
            dest = destination(*MOVED.get(label, (by_old[k]['home'], by_old[k]['sub'])))
            used.add(k)
        elif (r['tab'], label) in LATE:
            dest = destination(*LATE[(r['tab'], label)])
        elif r['fold'] and r['tab'] == 'Remake':
            dest = ('Adventure', 'Remake rules')
        else:
            raise AssertionError(('a row the map does not place', k))
        assert dest in pages, ('no such page', dest, label)
        pages[dest].append(r)
    left = [k for k in by_old if k not in used and (k[0], k[3]) not in GONE]
    assert not left, ('in the map, not in the table', left)
    assert sum(len(v) for v in pages.values()) == len(rows)

    out = []
    for tab, groups in TABS:
        out.append('')
        if tab in TAB_NOTES:
            out.append('    ' + TAB_NOTES[tab])
        out.append('    TAB("%s"),' % tab)
        for g in groups:
            out.append('    GROUP("%s"),' % g)
            for r in pages[(tab, g)]:
                out.extend(r['lead'])
                decl = r['decl']
                rest = r['rest']
                label = unescape(r['label'])
                if label in HOME_ROWS and '.home(' not in rest:
                    # after the closing parenthesis, before the comma
                    assert rest.lstrip().startswith(',') or rest.lstrip().startswith('.'), rest
                    cut = rest.index(',')
                    rest = rest[:cut] + '.home(%d)' % HOME_ROWS[label] + rest[cut:]
                if decl == tab:
                    macro, arg = ('NEW' if r['new'] else 'ITEM'), ''
                else:
                    macro = 'NEW_FROM' if r['new'] else 'FROM'
                    arg = ', %s' % (decl[1:] if decl.startswith('@') else '"%s"' % decl)
                out.append('    %s("%s"%s)%s' % (macro, r['label'], arg, rest))
                out.extend(r['more'])
                out.extend(r['after'])
    eol = eol_of(LAYOUT)
    lines = read_lines(LAYOUT)
    start, end = table_span(lines)
    lines[start + 1:end] = out[1:]
    with open(LAYOUT, 'w', encoding='utf-8', newline='') as f:
        f.write(eol.join(lines))
    print('kLayout: %d rows on %d pages of %d tabs written' % (len(rows), len(pages), len(TABS)))


def source_pairs():
    """(row, holder) of every portSettingsSetInside / SetInsideOnly call and kInside line, and the covered rows."""
    inside, covered = {}, set()
    for name in sorted(os.listdir(FEATURES)):
        if not name.endswith('.cpp'):
            continue
        src = open(os.path.join(FEATURES, name), encoding='utf-8', errors='replace').read()
        # (a label may be a constant of the file's: constexpr const char* kCharsLabel = "Remake characters")
        consts = dict((m.group(1), m.group(2)) for m in re.finditer(
            r'(?:constexpr\s+)?const\s+char\s*\*\s*(?:const\s+)?(k\w+)\s*=\s*"((?:[^"\\]|\\.)*)"\s*;', src))
        arg = r'\s*("(?:[^"\\]|\\.)*"|k\w+)\s*'

        def text(a):
            return unescape(a[1:-1]) if a.startswith('"') else (unescape(consts[a]) if a in consts else None)

        for m in re.finditer(r'portSettingsSetInside(?:Only)?\(' + arg + ',' + arg + r'\)', src):
            row, holder = text(m.group(1)), text(m.group(2))
            if row is not None and holder is not None:
                inside[row] = holder
        # (rows set inside one by one from a list: remake_look.cpp's addPieces(kCharPieces, n, kCharsLabel, ...),
        # each Piece {key, label, ...} drawn inside its parent's panel)
        for m in re.finditer(r'addPieces\(\s*(k\w+)\s*,\s*\w+\s*,' + arg + r'[,)]', src):
            holder = text(m.group(2))
            body = re.search(r'\b' + m.group(1) + r'\[\]\s*=\s*\{(.*?)\n\};', src, re.S)
            if holder is None or body is None:
                continue
            for e in re.finditer(r'\{\s*"(?:[^"\\]|\\.)*"\s*,\s*"((?:[^"\\]|\\.)*)"', body.group(1)):
                inside[unescape(e.group(1))] = holder
        if name == 'mode_panels.cpp':
            body = src[src.index('kInside[]'):src.index('kCovered[]')]
            for m in re.finditer(r'\{\s*"((?:[^"\\]|\\.)*)"\s*,\s*"((?:[^"\\]|\\.)*)"\s*\}', body):
                inside[unescape(m.group(1))] = unescape(m.group(2))
            for m in re.finditer(r'"((?:[^"\\]|\\.)*)"', src[src.index('kCovered[]'):src.index('sAdded')]):
                covered.add(unescape(m.group(1)))
        if name == 'badge_presets.cpp':  # (a loop over its parts: for (part : {...}) portSettingsSetInside(part, kLabel))
            m = re.search(r'for \(const char\* part : \{([^}]*)\}\)\s*\{\s*portSettingsSetInside\(part, kLabel\)', src)
            if m:
                for p in re.finditer(r'"((?:[^"\\]|\\.)*)"', m.group(1)):
                    inside[unescape(p.group(1))] = 'Badge presets'
    return inside, covered


def block(src, head):
    body = src[src.index(head):]
    return body[:body.index('\n};')]


def switches(src, rows):
    """The run-time Experimental switches (lab_<id>) as settings_layout.cpp's optIn() and switchAt() place them,
    every #if taken (the most there can be): (lab id, the switch's label, tab, page)."""
    labs = []
    for m in re.finditer(r'\b(LAB|EXPERIMENTAL|FEATURE|TAG)\("([^"]+)",\s*"((?:[^"\\]|\\.)*)",(.*?)\),[ \t]*(?://[^\n]*)?\n',
                         block(src, 'const Lab kLabs[]') + '\n', re.S):
        flags = m.group(4)[m.group(4).rfind('"') + 1:]
        labs.append(dict(kind=m.group(1), id=m.group(2), name=unescape(m.group(3)),
                         play='kPlay' in flags or 'kSaves' in flags))
    listed = len(re.findall(r'^\s*(?:LAB|EXPERIMENTAL|FEATURE|TAG)\("', block(src, 'const Lab kLabs[]'), re.M))
    assert len(labs) == listed, 'kLabs: %d lines understood of %d' % (len(labs), listed)
    ids = lambda head: set(re.findall(r'"([a-z0-9_]+)"', re.sub(r'//[^\n]*', '', block(src, head))))
    appear, opt_in = ids('const char* const kAppear[]'), ids('const char* const kOptIn[]')
    own = set(re.findall(r'\{"([a-z0-9_]+)",\s*\{', block(src, 'const OwnRow kOwnRow[]')))
    # a mode whose switch is its Lab's (Remix, Curtain call): the mode's own row, no switch here
    mode_labs = set(m.group(1) for m in re.finditer(r'\{"[^"]+",\s*"[^"]+",\s*"([^"]+)",\s*true,',
                                                    block(src, 'const Mode kModes[]')))
    home = dict((m.group(1), (m.group(2), m.group(3)))
                for m in re.finditer(r'\{"([^"]+)",\s*"([^"]+)",\s*"([^"]+)"\}', block(src, 'const Home kHome[]')))
    out = []
    for l in labs:
        tagged = l['kind'] in ('LAB', 'EXPERIMENTAL', 'TAG')
        if l['kind'] == 'TAG':
            continue  # (a TAG is the tag alone, never a switch: settings_layout.cpp's optIn)
        if l['id'] in mode_labs:
            continue
        if not tagged and l['id'] in own:
            continue
        if not (l['id'] in opt_in or (l['play'] and l['id'] not in appear)):
            continue
        if l['id'] in home:
            t, g = home[l['id']]
        else:
            first = next((r for r in rows if r['lab'] == l['id']), None)
            t, g = (first['tab'], first['group']) if first else ('General', 'More')
        out.append((l['id'], l['name'], t, g))
    return out


def check(map_path):
    bad = []
    lines, rows = parse(LAYOUT)
    src = '\n'.join(lines)
    assert not any(r['page'] for r in rows), 'a PAGE line is left in kLayout'
    # the tabs and pages, in order
    start, end = table_span(lines)
    seen = collections.OrderedDict()
    tab = None
    for l in lines[start + 1:end]:
        m = ROW.match(l)
        if m and m.group(2) == 'TAB':
            tab = m.group(3)
            seen[tab] = []
        elif m and m.group(2) == 'GROUP':
            seen[tab].append(m.group(3))
    if list(seen.items()) != [(t, g) for t, g in TABS]:
        bad.append('the tabs and pages are not the plan\'s: %s' % json.dumps(seen))
    for t in SETTINGS_TABS:
        most = MAX_PAGES_OF.get(t, MAX_PAGES)
        if len(seen.get(t, [])) > most:
            bad.append('%s: %d pages (at most %d)' % (t, len(seen[t]), most))
    # every row once: (the tab its feature names, label) finds one row
    # (a row written twice, once under #ifdef X and once under #ifndef X, is one row on any one platform)
    def branch(r):
        for l in r['lead']:
            m = re.match(r'\s*#if(n?)def\s+(\w+)', l)
            if m:
                return m.group(2), bool(m.group(1))
        return None
    keys = collections.Counter((r['decl'], unescape(r['label'])) for r in rows
                               if not (branch(r) and branch(r)[1] and any(
                                   branch(o) == (branch(r)[0], False) and o['label'] == r['label'] for o in rows)))
    for k, n in keys.items():
        if n > 1:
            bad.append('listed %d times: %s (%s)' % (n, k[1], k[0]))
    for r in rows:
        if r['group'] is None:
            bad.append('under no page: %s (%s)' % (r['label'], r['tab']))
    labels = collections.Counter(unescape(r['label']) for r in rows)
    twice = sorted(l for l, n in labels.items() if n > 1)
    # the map: every row on its page
    if map_path:
        at = dict(((r['decl'], unescape(r['label'])), (r['tab'], r['group'])) for r in rows)
        old_decl = lambda e: e['old'][0]  # (the old table's tab; FROM rows are found by label below)
        by_label = collections.defaultdict(list)
        for r in rows:
            by_label[unescape(r['label'])].append(r)
        n = 0
        for e in json.load(open(map_path, encoding='utf-8')):
            if (e['old'][0], e['label']) in GONE:
                continue
            want = destination(*MOVED.get(e['label'], (e['home'], e['sub'])))
            have = [(r['tab'], r['group']) for r in by_label.get(e['label'], [])]
            if want not in have:
                bad.append('%s (was %s): the map says %s > %s, the table %s' % (e['label'], old_decl(e), want[0], want[1], have))
            n += 1
        shown = sum(1 for r in rows if not r['fold'])
        if n + len(LATE) != shown:
            bad.append('the map places %d rows (+%d since), the table shows %d' % (n, len(LATE), shown))
    # the budget (--settings-layout-check's own sums): shown rows of a page that are not in another row's panel
    inside, covered = source_pairs()
    have = set(labels)
    names = set(have)
    for m in re.finditer(r'\b(?:LAB|EXPERIMENTAL|FEATURE|TAG)\("([^"]+)",\s*"((?:[^"\\]|\\.)*)"', src):
        names.add(unescape(m.group(2)))  # (a feature's own switch is a row named after the feature)
    for row, holder in sorted(inside.items()):
        if holder not in names:
            bad.append('"%s" is drawn inside "%s", which is no row' % (row, holder))
    # (the table's own pages: one the plan above doesn't know yet is named by the plan's check, not a crash here)
    count = collections.OrderedDict(((t, g), []) for t, gs in seen.items() for g in gs)
    # (a row is inside its holder only on the holder's own tab, as settings_ui.cpp's sameTab: Tools' Items is no
    # piece of Graphics' Remake characters; a holder that is no row, a feature's switch, keeps any tab)
    tabs_of = collections.defaultdict(set)
    for r in rows:
        tabs_of[unescape(r['label'])].add(r['tab'])

    def drawn_inside(label, tab):
        holder = inside.get(label)
        return holder in names and (holder not in tabs_of or tab in tabs_of[holder])

    for r in rows:
        label = unescape(r['label'])
        if r['fold'] or r['home'] or drawn_inside(label, r['tab']) or (label in covered and 'Link your games' in have):
            continue
        count[(r['tab'], r['group'])].append(label)
    sw = switches(src, rows)
    for lab, name, t, g in sw:
        if (t, g) not in count:
            bad.append('kHome: %s names %s > %s, which is no page' % (lab, t, g))
        elif not (name in inside and inside[name] in names):
            count[(t, g)].append('[switch] ' + name)
    print('switches at run time: ' + '; '.join('%s (%s > %s%s)' % (n, t, g, ', in ' + inside[n] if n in inside else '')
                                                for _, n, t, g in sw))
    for (t, g), ls in count.items():
        if t in BUDGET_TABS and len(ls) > MAX_ROWS:
            bad.append('%s > %s: %d rows (at most %d): %s' % (t, g, len(ls), MAX_ROWS, '; '.join(ls)))
    for (t, g), ls in count.items():
        print('%-15s %-34s %2d%s' % (t, g, len(ls), '' if t in BUDGET_TABS else '  (no budget)'))
    print('%d rows (%d folded) on %d pages of %d tabs; labels used more than once: %s' %
          (len(rows), sum(r['fold'] for r in rows), len(count), len(seen), ', '.join(twice) or 'none'))
    for b in bad:
        print('FAIL: ' + b)
    print('settings layout: %s' % ('%d problem(s)' % len(bad) if bad else 'ok'))
    return 1 if bad else 0


if __name__ == '__main__':
    args = sys.argv[1:]
    if args and args[0] == '--generate':
        generate(args[1], args[2])
        sys.exit(0)
    if args and args[0] == '--check':
        args = args[1:]
    sys.exit(check(args[0] if args else None))
