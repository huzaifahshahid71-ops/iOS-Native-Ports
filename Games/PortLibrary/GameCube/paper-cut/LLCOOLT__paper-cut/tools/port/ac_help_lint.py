#!/usr/bin/env python3
"""ac_help_lint: every PM64 partner and SPM Pixl move's action-command help text must name the command its
script really runs (the same kind of input: press A in time, hold A, hold R, the stick left, mash A, the
buttons in order, a signal, ...).

It reads the sources, no build or game: each move's script (and the events and macros it uses) for its
btlevtcmd_SetupAC calls, with the AcSetParamAll / AcSetFlag before each, and gives every command a kind.
  - Pixl moves (port/src/common/pixl_*_pc.c): the weapon's acHelpMsg ("pixl_ac_*") has one kind
    (HELP_KIND below); it must be a kind the script runs.
  - PM64 moves (pm64_partner_pc.c's sMoves rows, the scripts in pm64_moves/*.inc): the help is a TTYD
    move's acHelpMsg (the row's help weapon's, else the host weapon's own); that TTYD move's own script's
    commands give the kinds the text is about, and the PM64 script must run one of them.
Exit 1 on a mismatch (a move whose text names one command while it grades another), 0 when all agree.

  python tools/port/ac_help_lint.py [-v]
"""
import os
import re
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
COMMON = os.path.join(ROOT, "port", "src", "common")

# what each Pixl help text asks for
HELP_KIND = {
    "pixl_ac_press": "timing_a",
    "pixl_ac_signal_a": "signal_a",
    "pixl_ac_hold_a": "hold_a",
    "pixl_ac_hold_r": "hold_r",
    "pixl_ac_left_gauge": "left_gauge",
    "pixl_ac_left_lights": "left_lights",
    "pixl_ac_mash_a": "mash_a",
    "pixl_ac_buttons": "buttons",
    "pixl_ac_signal": "signal",
    "pixl_ac_aim": "aim",
    "pixl_ac_fill": "fill_a",
}
# What each PM64 move's command must be: PM64's own (its MSG_Menus_MoveTip_*, battle/action_cmd/*.c), or where
# TTYD has no such command the nearest it has (the help text then says what that one asks). Every PM64 move's
# script must run this kind and its help text must be about exactly this kind (no SAME stand-ins): a text that
# fits the command but not PM64's, or a command that isn't PM64's, both fail.
PM64_EXPECT = {
    # Press A right before striking / landing (action_cmd/jump.c)
    "sHeadbonkEvt": "timing_a", "sMultibonkEvt": "timing_a", "sSkyDiveEvt": "timing_a",
    # Push the stick left and release it when the star lights up (hammer.c); Shell Shot's push-left-to-aim
    # (TTYD has no aiming release: the same held-left gauge)
    "sShellTossEvt": "left_gauge", "sPowerShellEvt": "left_gauge", "sBellyFlopEvt": "left_gauge",
    "sShellShotEvt": "left_gauge",
    # Press A repeatedly (dizzy_shell.c, bomb.c, air_lift.c, power_shock.c)
    "sDizzyShellEvt": "mash_a", "sBombEvt": "mash_a", "sPowerBombEvt": "mash_a", "sMegaBombEvt": "mash_a",
    "sAirLiftEvt": "mash_a", "sPowerShockEvt": "mash_a",
    # Push the stick left repeatedly (fire_shell.c, air_raid.c, spiny_surge.c, smack.c, spook.c)
    "sFireShellEvt": "release_left", "sAirRaidEvt": "release_left", "sSpinySurgeEvt": "release_left",
    "sSmackEvt": "release_left", "sSpookEvt": "release_left",
    # Hold A down and release it when the star lights up (body_slam.c)
    "sBodySlamEvt": "hold_a", "sElectroDashEvt": "hold_a",
    # Hold then tap A to power up, but don't let it reach the edge (squirt.c)
    "sSquirtEvt": "fill_a",
    # Press A as the light lights up, three times (three_chances.c): Mini-Egg's three lights
    "sWaterBlockEvt": "ac20", "sTurboChargeEvt": "ac20", "sCloudNineEvt": "ac20",
    # Press the buttons as shown (tidal_wave.c)
    "sTidalWaveEvt": "buttons",
    # Press A and B together repeatedly (mega_shock.c, hurricane.c): TTYD's gauge has no together; A and B by turns
    "sMegaShockEvt": "mash_ab", "sHurricaneEvt": "mash_ab",
    # Move the cursor with the stick and aim at the target (lakilester.c's Spiny Flip)
    "sSpinyFlipEvt": "aim",
}

# kinds a text fits as well as its own (the same thing to do on screen)
SAME = {
    ("signal_a", "timing_a"),  # "Press A when the light comes on": the timed A lit as the cue
}


def ac_kind(ac, p0, flag):
    """the kind of input action command ac asks for (p0: AcSetParamAll's first value, flag: AcSetFlag's)"""
    p0 = p0 if isinstance(p0, int) else None
    if ac in (1, 11):
        return "timing_a"
    if ac == 3:
        return "left_lights"
    if ac == 19:
        return "left_gauge"
    if ac == 10:
        return "buttons"
    if ac in (7, 8):
        return "aim"
    if ac == 18:
        # params[4] picks the buttons: 0 A only; 1 stick directions, 2 A/B/X/Y (p0 is not it: see sig4)
        return "signal"
    if ac == 15:
        return {0: "press_lr", 1: "press_a", 2: "hold_a", 3: "hold_r"}.get(p0, "power_gauge?")
    if ac in (5, 6):
        hold = isinstance(flag, int) and (flag & 0x20)
        if p0 in (None, 0, 1):
            return "fill_a" if hold else "mash_a"
        return {2: "mash_b", 3: "mash_x", 4: "mash_y", 5: "mash_r", 6: "mash_left", 7: "release_left",
                8: "release_left_hold_a", 11: "mash_ab", 12: "mash_xy", 13: "mash_updown", 14: "mash_leftright",
                15: "mash_lr"}.get(p0, "repeatedly?")
    return "ac%d" % ac


def desc_kind(desc):
    """the command a move's description names, if it names one (English)"""
    d = desc.lower()
    rules = [
        (r"\b(mash|tap)\b[^.!]*\ba\b", "mash_a"),
        (r"\bhold\b[^.!]*\bstick\b[^.!]*\bleft\b|\bstick left\b", "left_gauge|left_lights"),
        (r"\bhold (and release )?a\b", "hold_a|fill_a"),
        (r"\bhold r\b", "hold_r"),
        (r"\bbuttons?\b[^.!]*\b(in order|as they appear|shown)\b", "buttons"),
        (r"\bbutton that appears\b", "signal"),
        (r"\bpress the buttons\b", "buttons|signal"),
        (r"\bline up\b|\baim\b", "aim"),
        (r"\bpress a\b", "timing_a|signal_a"),
        (r"\bhold still\b", "none"),
    ]
    for pat, kind in rules:
        if re.search(pat, d):
            return kind
    return None


def split_args(s):
    """s split at its top-level commas"""
    out, cur, lvl = [], "", 0
    for c in s:
        if c in "([{":
            lvl += 1
        elif c in ")]}":
            lvl -= 1
        elif c == "," and lvl == 0:
            out.append(cur)
            cur = ""
            continue
        cur += c
    out.append(cur)
    return out


def read(path):
    with open(path, encoding="utf-8", errors="replace") as f:
        return f.read()


def strip_comments(s):
    s = re.sub(r"/\*.*?\*/", " ", s, flags=re.S)
    return re.sub(r"//[^\n]*", " ", s)


class Src:
    def __init__(self, texts):
        self.macros = {}   # name -> (params or None, body)
        self.events = {}   # name -> body
        self.weapons = {}  # name -> initializer text
        self.texts = []
        for t in texts:
            t = strip_comments(t)
            t = re.sub(r"\\\r?\n", " ", t)
            self.texts.append(t)
            for m in re.finditer(r"^[ \t]*#define[ \t]+(\w+)(\(([^)]*)\))?[ \t]*(.*)$", t, re.M):
                params = [p.strip() for p in m.group(3).split(",")] if m.group(2) else None
                self.macros.setdefault(m.group(1), (params, m.group(4)))
            for m in re.finditer(r"EVT_BEGIN\((\w+)\)(.*?)EVT_END", t, re.S):
                self.events.setdefault(m.group(1), m.group(2))
            for m in re.finditer(r"BattleWeapon\s+(\w+)\s*=\s*(\{.*?\};|[A-Z_]\w*\([^;]*\);)", t, re.S):
                self.weapons.setdefault(m.group(1), m.group(2))

    def expand(self, text, depth=0):
        """text with its function-like and plain macros expanded (a few levels)"""
        if depth > 6:
            return text
        out, i, changed = [], 0, False
        for m in re.finditer(r"\b[A-Za-z_]\w*\b", text):
            name = m.group(0)
            if name not in self.macros or m.start() < i:
                continue
            params, body = self.macros[name]
            end = m.end()
            if params is not None:
                j = end
                while j < len(text) and text[j] in " \t\r\n":
                    j += 1
                if j >= len(text) or text[j] != "(":
                    continue
                args, cur, lvl, k = [], "", 0, j + 1
                while k < len(text):
                    c = text[k]
                    if c == "(":
                        lvl += 1
                    elif c == ")":
                        if lvl == 0:
                            break
                        lvl -= 1
                    elif c == "," and lvl == 0:
                        args.append(cur)
                        cur = ""
                        k += 1
                        continue
                    cur += c
                    k += 1
                args.append(cur)
                end = k + 1
                for p, a in zip(params, args):
                    if p:
                        body = re.sub(r"\b%s\b" % re.escape(p), a.strip(), body)
            out.append(text[i:m.start()])
            out.append(" " + body + " ")
            i = end
            changed = True
        out.append(text[i:])
        res = "".join(out)
        return self.expand(res, depth + 1) if changed else res

    def commands(self, event, seen=None):
        """the action commands event runs (it and the events it names): [(kind, ac, p0, flag)]"""
        seen = set() if seen is None else seen
        if event in seen or event not in self.events:
            return []
        seen.add(event)
        body = self.expand(self.events[event])
        found = []
        p0, flag, sig4 = None, None, None
        pos = 0
        pat = re.compile(r"btlevtcmd_(AcSetParamAll|AcSetFlag|SetupAC)\s*,\s*([^)]*)\)|\b(s?\w+Evt\w*|\w+_[Ee]vt\w*|partyWeapon\w*)\b")
        for m in pat.finditer(body):
            if m.group(1):
                args = [a.strip() for a in m.group(2).split(",")]
                lit = lambda a: int(a, 0) if re.fullmatch(r"-?(0x[0-9a-fA-F]+|\d+)", a) else a
                if m.group(1) == "AcSetParamAll":
                    p0 = lit(args[0])
                    sig4 = lit(args[4]) if len(args) > 4 else None
                elif m.group(1) == "AcSetFlag":
                    flag = lit(args[0]) if flag is None else flag
                else:
                    ac = lit(args[1]) if len(args) > 1 else None
                    if isinstance(ac, int):
                        k = ac_kind(ac, p0, flag)
                        if ac == 18 and sig4 == 0:
                            k = "signal_a"
                        found.append((k, ac, p0, flag))
                    p0, flag, sig4 = None, None, None
            else:
                name = m.group(3)
                if name in self.events and name != event:
                    found += self.commands(name, seen)
        return found

    def weapon_field(self, weapon, field):
        init = self.weapons.get(weapon)
        if init is None:
            # set up by the file's weapon(&w, tag, desc, fp, cls, prop, help, special, [counter,] script) helper
            for t in self.texts:
                m = re.search(r"\bweapon\(\s*&%s\s*,(.*?)\);" % re.escape(weapon), t, re.S)
                if m:
                    args = [a.strip() for a in split_args(m.group(1))]
                    if field == "attackEvtScript":
                        return args[-1]
                    if field == "acHelpMsg" and len(args) > 5:
                        return args[5].strip('"')
            return None
        init = self.expand(init)
        m = re.search(r"\.%s\s*=\s*(?:\(\s*\w+\s*\*\s*\)\s*)?(\"[^\"]*\"|\w+)" % field, init)
        if m:
            return m.group(1).strip('"')
        # the game's positional initializers: "value, // field" (comments are gone: the field's place)
        return None


def ttyd_weapons():
    """the game's own party and Mario weapons: name -> (acHelpMsg, attackEvtScript)"""
    out = {}
    dirs = [os.path.join(ROOT, "src", "unit", "party"), os.path.join(ROOT, "src", "battle")]
    for d in dirs:
        for dp, _, files in os.walk(d):
            for fn in files:
                if not fn.endswith(".c"):
                    continue
                t = read(os.path.join(dp, fn))
                for m in re.finditer(r"BattleWeapon\s+(\w+)\s*=\s*\{(.*?)\n\};", t, re.S):
                    body = m.group(2)
                    h = re.search(r"(\"msg_ac_\w*\"|NULL|0),\s*//\s*acHelpMsg", body)
                    s = re.search(r"(\w+),\s*//\s*attackEvtScript", body)
                    out[m.group(1)] = (h.group(1).strip('"') if h and h.group(1).startswith('"') else None,
                                       s.group(1) if s else None)
    return out


def main():
    verbose = "-v" in sys.argv
    bad = []
    rows = []

    # ---- the SPM Pixls
    pixl_files = sorted(f for f in os.listdir(COMMON) if f.startswith("pixl_") and f.endswith("_pc.c"))
    for fn in pixl_files:
        text = read(os.path.join(COMMON, fn))
        src = Src([text])
        menu = []
        mm = re.search(r"\.moves\s*=\s*\{", strip_comments(text))
        if mm:
            body, lvl = strip_comments(text)[mm.end():], 1
            for k, c in enumerate(body):
                lvl += (c == "{") - (c == "}")
                if lvl == 0:
                    break
            menu = re.findall(r"\{\s*\"(\w+)\"\s*,\s*\"((?:[^\"\\]|\\.)*)\"\s*,\s*\"((?:[^\"\\]|\\.)*)\"\s*,\s*&(\w+)\s*\}",
                              body[:k])
        if mm and len(menu) != len(re.findall(r"&\w+\s*\}", body[:k])):
            rows.append((fn, "(moves)", None, [], False, "a move entry this lint can't read"))
        for tag, name, desc, w in menu:
            script = src.weapon_field(w, "attackEvtScript")
            help_ = src.weapon_field(w, "acHelpMsg")
            if script is None or script == "NULL":
                rows.append((fn, w, help_, [], False, "no script found"))
                continue
            # the battle menu's description, when it names what to press, must name the same command
            dk = desc_kind(desc)
            dkinds = sorted({c[0] for c in src.commands(script)})
            alts = dk.split("|") if dk else []
            if dk is not None and not any(a in dkinds or (a == "none" and not dkinds) for a in alts):
                rows.append((fn, w + " (description)", desc, dkinds, False,
                             "description names %s, runs %s" % (dk, ",".join(dkinds) or "none")))
            cmds = src.commands(script)
            kinds = sorted({c[0] for c in cmds})
            want = HELP_KIND.get(help_) if help_ not in (None, "NULL") else None
            ok = True
            why = ""
            if help_ not in (None, "NULL") and want is None:
                ok, why = False, "unknown help tag"
            elif want is None and kinds:
                ok, why = False, "no help text, runs " + ",".join(kinds)
            elif want is not None and not kinds:
                ok, why = False, "help names %s, runs no command" % want
            elif want is not None and want not in kinds and not any((want, k) in SAME for k in kinds):
                ok, why = False, "help names %s, runs %s" % (want, ",".join(kinds))
            rows.append((fn, w, help_, kinds, ok, why))

    # ---- the PM64 partners
    pm_texts = [read(os.path.join(COMMON, "pm64_partner_pc.c"))]
    mv = os.path.join(COMMON, "pm64_moves")
    pm_texts += [read(os.path.join(mv, f)) for f in sorted(os.listdir(mv)) if f.endswith(".inc")]
    src = Src(pm_texts)
    game = ttyd_weapons()
    game_src = None
    party = os.path.join(ROOT, "src", "unit", "party")
    game_src = Src([read(os.path.join(party, f)) for f in sorted(os.listdir(party)) if f.endswith(".c")])

    def game_kinds(weapon):
        h, s = game.get(weapon, (None, None))
        if s is None:
            return h, []
        return h, sorted({c[0] for c in game_src.commands(s)})

    # the help tag -> the kinds the game's moves with that text run
    tag_kinds = {}
    for w, (h, s) in game.items():
        if h and s:
            tag_kinds.setdefault(h, set()).update(k for k in game_kinds(w)[1])

    table = strip_comments(src.expand(re.search(r"static MoveMap sMoves\[\] = \{(.*?)\n\};",
                                                 strip_comments(pm_texts[0]), re.S).group(1)))
    for m in re.finditer(r"\{\s*(PM64_PARTNER_\w+)\s*,\s*&(\w+)\s*,\s*\d+\s*,\s*\{[^}]*\}\s*,([^{}]*)\}", table):
        p, weapon, rest = m.group(1), m.group(2), [x.strip() for x in m.group(3).split(",")]
        # fx, base, buff, script, help, targets
        script = rest[3] if len(rest) > 3 else "NULL"
        helpw = rest[4] if len(rest) > 4 else "NULL"
        if script in ("NULL", "", "0"):
            continue
        cmds = src.commands(script)
        kinds = sorted({c[0] for c in cmds})
        if helpw not in ("NULL", "0", ""):
            hw = helpw.lstrip("&")
            if hw in game:
                tag = game[hw][0]
            else:
                tag = src.weapon_field(hw, "acHelpMsg")
        else:
            tag = game.get(weapon, (None, None))[0]
        # Bow's (wearBow) put their own help on
        if p == "PM64_PARTNER_BOW":
            wb = re.search(r"m->script == %s\)(.*?)\}" % re.escape(script), strip_comments(pm_texts[0]), re.S)
            if wb and "acHelpMsg = NULL" in wb.group(1):
                tag = None
            elif wb and "helpOf(&partyWeapon_NokotarouTsuranukiKoura)" in wb.group(1):
                tag = game["partyWeapon_NokotarouTsuranukiKoura"][0]
        want = sorted(tag_kinds.get(tag, set())) if tag else []
        ok, why = True, ""
        pm = PM64_EXPECT.get(script)
        if kinds and pm is None:
            ok, why = False, "runs %s; PM64_EXPECT has no command for it" % ",".join(kinds)
        elif pm is not None and pm not in kinds:
            ok, why = False, "runs %s, not PM64's %s" % (",".join(kinds), pm)
        elif pm is not None and pm not in want:
            ok, why = False, "help %s (%s) is not about PM64's %s" % (tag, ",".join(want) or "?", pm)
        elif tag is None and kinds:
            ok, why = False, "no help text, runs " + ",".join(kinds)
        elif tag is not None and not kinds:
            ok, why = False, "help %s, runs no command" % tag
        elif tag is not None and not (set(want) & set(kinds)) and not any((w, k) in SAME for w in want
                                                                             for k in kinds):
            ok, why = False, "help %s (%s), runs %s" % (tag, ",".join(want) or "?", ",".join(kinds))
        rows.append(("pm64 " + p[13:].lower(), "%s/%s" % (weapon, script), tag, kinds, ok, why))

    for fn, w, h, kinds, ok, why in rows:
        if not ok:
            bad.append((fn, w, why))
        if verbose or not ok:
            print("%-4s %-22s %-48s %-26s %s" % ("ok" if ok else "BAD", fn, w, h, why or ",".join(kinds)))
    print("ac_help_lint: %d moves, %d mismatched" % (len(rows), len(bad)))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
