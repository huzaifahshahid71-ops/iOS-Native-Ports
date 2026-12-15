#!/usr/bin/env python3
"""Controller parity of Paper Cut's actions (port/settings/features/bindings.cpp): everything a keyboard player
can do, a controller player can do too. testpass.py lint runs problems(); run alone it prints the table.

Each action in kActions needs a default controller binding, or a way to it in a menu (its kMenuWay line: the
settings page, the Start menu, a touch button). And the defaults must not clash: no two actions on one button or
combo, no action alone on one of the game's buttons (the face buttons, Start, the right shoulder (Z), the D-pad,
in the controllers' default layout), and no combo made of two of them (the game's would win: bindings.h).

And the port's own menus, drafts, shops and pickers (port/src, port/settings) turn with the stick as well as the
D-pad: the keyboard's arrows and WASD are the stick, and the D-pad has no keys by default, so a cursor that reads only
PAD_BUTTON_LEFT/RIGHT/UP/DOWN from the game's buttons (keyGetButtonTrg/Rep, portMenuButtons) is out of a keyboard
player's reach (0.6.0: the roguelike's pick, shop and events, Remix's badge draft). dpad_only() finds such a
function: it reads the D-pad from those and nothing of the stick (keyGetDir*, DEMO_STICK_*, stickX/Y, dirTrg/dirRep).
A function that truly wants the D-pad alone says so with a "pad_parity: dpad only" comment in it.

And the keyboard's defaults don't clash either: no two of the game's rows and Paper Cut's actions on one key
(key_problems)."""
import os
import re
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
BINDINGS = os.path.join(ROOT, "port", "settings", "features", "bindings.cpp")

# the game's buttons on a controller out of the box (Aurora's default mapping)
GAME = {"SOUTH", "EAST", "WEST", "NORTH", "START", "RIGHT_SHOULDER", "DPAD_UP", "DPAD_DOWN", "DPAD_LEFT",
        "DPAD_RIGHT"}
ROW = re.compile(r'^\s*\{"(\w+)", "([^"]+)", (k\w+), ([^,]+), (combo\([^)]*\)|[\w:]+)(?:, "\w+")?\},')
BUTTON = re.compile(r"SDL_GAMEPAD_BUTTON_(\w+)|\b(kBack)\b")


def _buttons(expr):
    out = []
    for m in BUTTON.finditer(expr):
        out.append("BACK" if m.group(2) else m.group(1))
    return out


def table():
    """[(id, name, key, pad expression, buttons, menu way)], or raises ValueError"""
    with open(BINDINGS, encoding="utf-8") as fh:
        src = fh.read()
    start = src.index("const ActionRow kActions[PORT_BIND_COUNT] = {")
    end = src.index("\n};", start)
    rows = []
    for line in src[start:end].splitlines()[1:]:
        m = ROW.match(line)
        if m:
            rows.append([m.group(1), m.group(2), m.group(4).strip(), m.group(5).strip()])
    start = src.index("const char* const kMenuWay[PORT_BIND_COUNT] = {")
    end = src.index("\n};", start)
    ways = re.findall(r'^\s*"((?:[^"\\]|\\.)*)",', src[start:end], re.M)
    if len(ways) != len(rows):
        raise ValueError(f"bindings.cpp: {len(rows)} actions in kActions but {len(ways)} kMenuWay lines")
    return [(r[0], r[1], r[2], r[3], _buttons(r[3]) if r[3] not in ("kPadNone",) else [], w)
            for r, w in zip(rows, ways)]


GAME_ROW = re.compile(r'^\s*\{"([^"]+)", (?:true|false), \w+, SDL_SCANCODE_(\w+), "\w+", SDL_SCANCODE_(\w+)\},')
# the old settings' first choices, an action's -1 and kPadLegacy (kWalkKeys[0], kRewindPads[0], kWalkPads[0])
LEGACY_KEY = "LSHIFT"
LEGACY_PAD = {"rewind": ["BACK", "EAST"], "walk_boost": ["RIGHT_STICK"]}


def key_problems():
    """[problem] for each key two defaults share (the game's rows, both columns, and the actions' first keys): a key
    of the game's wins over an action's without modifiers (bindings.cpp actionKeyHeld), so that action never fires
    (0.6.0: Q was the game's Z and Partner quick-swap's, and Q never swapped)"""
    try:
        with open(BINDINGS, encoding="utf-8") as fh:
            src = fh.read()
        start = src.index("constexpr GameRow kGameRows[] = {")
        end = src.index("\n};", start)
        rows = table()
    except (OSError, ValueError) as e:
        return [str(e)]
    owners = []
    for line in src[start:end].splitlines()[1:]:
        m = GAME_ROW.match(line)
        if m:
            owners += [(m.group(2), f"the game's {m.group(1)}"), (m.group(3), f"the game's {m.group(1)}")]
    if not owners:
        return ["bindings.cpp: no kGameRows rows read (pad_parity.py's GAME_ROW out of date)"]
    for aid, _name, key, _pad, _buttons, _way in rows:
        k = LEGACY_KEY if key == "-1" else key[len("SDL_SCANCODE_"):] if key.startswith("SDL_SCANCODE_") else None
        owners.append((k, aid))
    bad, seen = [], {}
    for k, who in owners:
        if not k or k == "UNKNOWN":
            continue
        if k in seen:
            bad.append(f"{who}: its default key {k} is {seen[k]}'s too (one of them never fires)")
        seen.setdefault(k, who)
    return bad


PORT_DIRS = [os.path.join(ROOT, "port", "src"), os.path.join(ROOT, "port", "settings")]
DPAD = re.compile(r"PAD_BUTTON_(LEFT|RIGHT|UP|DOWN)\b")
BUTTONS_READ = re.compile(r"keyGetButton(Trg|Rep)\s*\(|portMenuButtons\s*\(")
STICK = re.compile(r"keyGetDir(Trg|Rep)|DEMO_STICK_|stick[XY]\b|dirTrg|dirRep|dirsNew|dirsRepeat")
# a function's start: a line at column 0 that isn't a preprocessor line or a comment and ends its head with "{"
FUNC = re.compile(r"^(?![#/ \t*}])[^;{}]*\)\s*\{\s*$", re.M)


def dpad_only(text, name="?"):
    """[problem] for each function of the source text that turns a cursor on the D-pad alone"""
    bad = []
    heads = [m.start() for m in FUNC.finditer(text)] + [len(text)]
    for a, b in zip(heads, heads[1:]):
        body = text[a:b]
        if DPAD.search(body) and BUTTONS_READ.search(body) and not STICK.search(body) and \
                "pad_parity: dpad only" not in body:
            a += len(body) - len(body.lstrip())  # (the match may start on blank lines before the head)
            head = body.strip().split("\n", 1)[0].strip()
            line = text.count("\n", 0, a) + 1
            bad.append(f"{name}:{line}: {head[:70]} reads the D-pad's directions from the game's buttons and "
                       f"not the stick: the keyboard's arrows (the stick) can't move it")
    return bad


def dpad_problems():
    bad = []
    for top in PORT_DIRS:
        for d, _sub, files in os.walk(top):
            for f in files:
                if f.endswith((".c", ".cpp")):
                    path = os.path.join(d, f)
                    with open(path, encoding="utf-8", errors="replace") as fh:
                        bad += dpad_only(fh.read(), os.path.relpath(path, ROOT).replace("\\", "/"))
    return bad


def problems():
    try:
        rows = table()
    except (OSError, ValueError) as e:
        return [str(e)]
    bad, seen = [], {}
    for aid, _name, _key, pad, buttons, way in rows:
        legacy = pad == "kPadLegacy"  # (the old setting's choice: rewind's Back + B, walk boost's right stick)
        if legacy:
            buttons = LEGACY_PAD.get(aid, [])
        if not buttons and not legacy and not way.strip():
            bad.append(f"{aid}: no controller binding by default and no menu way (kMenuWay): a controller or "
                       f"touch player can't do it")
        if len(buttons) == 1 and buttons[0] in GAME:
            bad.append(f"{aid}: its default button {buttons[0]} is one of the game's (it would never fire)")
        if len(buttons) == 2 and buttons[0] in GAME and buttons[1] in GAME:
            bad.append(f"{aid}: its default combo {buttons[0]} + {buttons[1]} is two of the game's buttons")
        if buttons:
            key = tuple(sorted(buttons))
            if key in seen:
                bad.append(f"{aid}: its default {' + '.join(buttons)} is {seen[key]}'s too")
            seen.setdefault(key, aid)
    return bad + key_problems() + dpad_problems()


def main():
    try:
        rows = table()
    except (OSError, ValueError) as e:
        print(e)
        return 1
    for aid, name, key, pad, buttons, way in rows:
        print(f"{aid:14} {key:24} {(' + '.join(buttons) if buttons else pad):22} {way}")
    bad = problems()
    for b in bad:
        print("problem:", b)
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
