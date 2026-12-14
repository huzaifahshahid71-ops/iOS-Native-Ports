#!/usr/bin/env python3
"""Play as: every animation of Mario's has one of each pick's (docs/PLAY_AS.md).

Whoever Play as picks is drawn as a stand-in following Mario's own pose
(port/src/common/luigi_pc.c): each frame, Mario's current animation is looked
up for the pick, in the order charAnim() does it:

  own    an animation of ours of the same name in the pick's model (the packs,
         port/assets/luigi/*_anims.bin; "<name>@b" in battle), or in its
         back-facing model for Mario's R names. Our own take Mario's clock, so
         they have Mario's length and loop (checked here).
  disc   the pick's disc animation the map table (kLuigiMap, kPeachMap,
         kBowserMap) gives it: one deliberately chosen. standInClock() fits
         it to Mario's: where his ends, it is scaled to end on his last frame
         (a loop of its own in whole turns) and holds; where his loops, it
         loops on his clock. So a map can't give a one-shot for a loop.
  none   DELIBERATE below: Mario's model is drawn as it is.
  kind   none of those: the nearest plain move by the name's kind (Peach,
         Bowser), a stand-in nobody chose. A gap.
  mario  none of those for Luigi: Mario's own model in green. A gap.

Mario's scripts wait on Mario's pose, which always runs underneath, so a
stand-in never holds a scene up; the parity is that each pick really does
what Mario does, for as long as he does it.

  anim_parity.py check
      fails (exit 1) if any animation of Mario's has no own or disc
      counterpart for any pick (Luigi, Peach, Bowser), if a map names an animation the pick's model doesn't have, if
      one of ours doesn't loop or end as Mario's does, if a Play as pick of
      luigi.h isn't in PICKS, or if a Wardrobe look (Mr. L is Luigi's) carries
      more than colours; for Mario's Paper Mario 64 look, if any animation of
      his has no entry, is drawn as a stand-in (PM64's standing, walking or a
      mid-air frame for what isn't), or a paper form put on him is neither
      drawn as PM64's nor deliberately TTYD's (CI; needs no disc)
  anim_parity.py report [--md FILE]
      the whole inventory: every animation of Mario's, where it's played,
      and each pick's counterpart
  anim_parity.py disc ISO [ISO ...] [--write]
      Mario's set and the picks' disc sets as the discs have them, against
      the copy here (anim_parity_set.py: names, loop and length only, no
      pixels or models); --write refreshes that copy
  anim_parity.py model SRC NAME [--recipe FILE] [--md FILE]
      coverage for any model (a pick to be): each of Mario's animations is
      its own (the model has one of Mario's name, or the recipe makes one:
      anim_recipe.py), by kind (a retarget from its disc animation of the
      kind: anim_recipe.py --retarget), or by kind from a stand-in (the model
      has nothing of the kind: its stand); joints and vertex morphs come
      along either way
  anim_parity.py pack DIR [--base mario|luigi|peach|bowser] [--strict]
      a character pack (docs/CHARACTER_PACKS.md): for each of Mario's
      animations, the pack's own, a stand-in it declares, or its base's;
      "n of 196 animations" as the game counts them. --strict fails (exit 1)
      unless it has all 196 of its own
  anim_parity.py cnames [--write]
      Mario's animations as the game's count of a pack's reads them
      (port/src/common/play_as_mario_anims.inc); checks it is current, or
      writes it
  anim_parity.py pnames [--write]
      the partners' animations, for a partner's character pack's count
      (port/src/common/partner_anims.inc); checks it is current, or writes it

Mario's set is a_mario (the field), a_mario_r (from behind), e_mario (the
story's poses: every name evt_mario_set_pose plays that isn't in
a_mario_group) and b_mario (battle). a_mario_l/_w/_wl and their R and e_
files are the emblems' recolours with the same animations (checked by `disc`).
"""
import argparse
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)

LUIGI_PC = os.path.join(REPO, "port", "src", "common", "luigi_pc.c")
_RN = None


def remake_names_map():
    """{key: name} of the remake's names on this PC (tools/port/remake_names.py's local cache, made by its --dict from
    the player's own files; empty without it): the tables keep the remake's names as keys"""
    global _RN
    if _RN is None:
        _RN = {}
        try:
            import pickle
            import remake_names
            d = pickle.load(open(remake_names.CACHE, "rb"))
            _RN = {remake_names.key(t): t for t in d}
        except (Exception, SystemExit):  # (no cache, or no local paths: the keys stay keys)
            pass
    return _RN


def rn(s):
    """s with each remake-name key in it made the name again (as remake_names.py --resolve)"""
    if not s or "#h" not in s:
        return s
    m = remake_names_map()
    return re.sub(r"#h[0-9a-f]{16}", lambda k: m.get(k.group(0), k.group(0)), s)
# the picks' table (kLuigiMap, kPeachMap, kBowserMap): port/include/port/play_as_picks.h
PICKS_PC = os.path.join(REPO, "port", "src", "common", "play_as_picks_pc.c")
# Mario's animations, for the game's own count of a character pack's (char_pack_pc.c): `cnames --write`
CNAMES_INC = os.path.join(REPO, "port", "src", "common", "play_as_mario_anims.inc")
EVT_MARIO = os.path.join(REPO, "src", "event", "evt_mario.c")
PACKS = os.path.join(REPO, "port", "assets", "luigi")

MARIO_FILES = ["a_mario", "a_mario_r", "e_mario", "b_mario"]
EMBLEM_FILES = {"a_mario": ["a_mario_l", "a_mario_w", "a_mario_wl"],
                "a_mario_r": ["a_mario_lr", "a_mario_wr", "a_mario_wlr"],
                "e_mario": ["e_mario_l", "e_mario_w", "e_mario_wl"],
                "b_mario": ["b_mario_l", "b_mario_w", "b_mario_wl"]}
PICK_FILES = ["c_luigi", "c_peach", "c_peach_r", "c_koopa"]
# other characters' disc animations the Remake models' tables map (remake_3d_chars.inc): names only
REMAKE_FILES = ["c_pkr", "c_babyyoshi", "c_vivian", "c_pnk", "c_windy"] + ["c_babyyoshi%d" % i for i in range(2, 8)] + [
                "c_bomt_n", "c_tyutyu",
                # enemies and bosses, prologue to chapter 4 and the Pit's first (remake_3d_chars_en1.inc)
                "c_kuribo", "c_kuribo_h", "c_kuribo_y", "c_kuri_h", "c_nokoteki", "c_touginoko", "c_uranoko",
                "c_yaminoko", "c_chorobon", "c_chorobon_k", "c_chorobon_g", "c_chorobon_f", "c_sinnosuke",
                "c_sinnosuke_h", "c_sinemon", "c_sinemon_w", "c_sinemon_h", "c_sinemon_a", "c_sinemon_m", "c_met",
                "c_met_h", "c_togedaruma", "c_monban", "c_monban_t", "c_paid", "c_pakflwr", "c_pakflwr_t",
                "c_teresa", "c_teresa_p", "c_basabasa", "c_cyuru", "c_pansy", "c_bomhey", "c_togezo", "c_jugemu",
                "c_burosu_h", "c_burosu_b", "c_burosu_f", "c_sanbo", "c_borodo", "c_borodo_g", "c_borodo_t",
                "c_gonbaba", "c_gonbaba4", "c_mb_robo_1b", "c_bred_h", "c_m_gansu", "c_ranpel", "c_mario", "c_gesso",
                "c_gesso2", "c_gesso3"]

# who, their front and back models (disc files, then our packs), as the picks' table (play_as_picks_pc.c)
PICKS = {
    "Luigi": {"map": "kLuigiMap", "front": ("c_luigi", ["luigi"]), "back": None, "always": False},
    "Peach": {"map": "kPeachMap", "front": ("c_peach", ["peach"]), "back": ("c_peach_r", ["peach_r"]),
              "always": True},
    # (never from behind: luigi_pc.c frontOnly plays Mario's R names as the front ones, M_W_1R as M_W_1)
    "Bowser": {"map": "kBowserMap", "front": ("c_koopa", ["bowser"]), "back": None, "always": True,
               "front_only": True},
}


# Mario's animations deliberately without a counterpart of anyone's, and why
# (luigi_pc.c charAnim returns none for them)
DELIBERATE = {
    # battle: the hammer thrown (Hammer Throw's part 3): b_mario hides Mario's
    # whole body in it and draws only the flying hammer, so no pick has an
    # animation for it; luigi_pc.c (thrownDraw) draws the thrown thing as the
    # pick's instead: Luigi Mario's hammer, Peach her closed parasol on the
    # hammer's spin, Bowser nothing (his fireball flies, fire_breath_pc.c)
    "M_H_12": "the thrown hammer: Mario's, Peach's parasol, Bowser's fireball",
}


def is_back(name):
    """luigi_pc.c isBack: an a_mario_r name (M_S_1R, M_H_1R; not M_X_1)"""
    return len(name) > 4 and name[-1] == "R" and name[-2] != "_"


# ------------------------------------------------------------- sources ----

def _c_text(path):
    with open(path, encoding="utf-8") as f:
        return f.read()


def c_array(text, name):
    """the body of `static const ... name[] = { ... };`"""
    m = re.search(r"\b%s\[\]\s*=\s*\{(.*?)\n\};" % re.escape(name), text, re.S)
    if not m:
        raise SystemExit("anim_parity: %s not found in luigi_pc.c" % name)
    return re.sub(r"/\*.*?\*/", "", m.group(1), flags=re.S)


def maps(text):
    """{pick: {mario: (to, back)}} from the map tables"""
    out = {}
    for who, p in PICKS.items():
        body = c_array(text, p["map"])
        out[who] = {m: (t, b == "1") for m, t, b in re.findall(r'\{\s*"([^"]+)"\s*,\s*"([^"]+)"\s*,\s*(\d)\s*\}', body)}
    return out


def same_in_battle(text):
    return re.findall(r'"([^"]+)"', c_array(text, "kSameInBattle"))


def a_mario_group():
    """evt_mario.c's a_mario_group (the EU-and-later list, with M_I_3)"""
    body = c_array(_c_text(EVT_MARIO), "a_mario_group")
    body = re.sub(r"#else.*?#endif", "", body, flags=re.S)
    return re.findall(r'"([^"]+)"', body)


def pack_anims(key):
    """{name: (loop, end)} of a committed pack"""
    import luigi_pack
    import ttyd_anim as T
    with open(os.path.join(PACKS, "%s_anims.bin" % key), "rb") as f:
        p = luigi_pack.read_pack(f.read())
    out = {}
    for name, blob in p["anims"]:
        a = T.Anim.parse(name, blob)
        out[name] = (a.loop, a.end)
    return out


def disc_set():
    import anim_parity_set as S
    import glob
    import importlib
    files, only = dict(S.FILES), dict(S.REGION_ONLY)
    # the Remake models' packets' own sets (anim_parity_set_<packet>.py, same layout), so packets never share a file
    for path in sorted(glob.glob(os.path.join(HERE, "anim_parity_set_*.py"))):
        X = importlib.import_module(os.path.basename(path)[:-3])
        files.update(X.FILES)
        only.update(X.REGION_ONLY)
    return {f: {n: (lp, e) for n, lp, e in v} for f, v in files.items()}, only


# -------------------------------------------------------------- inventory ----

def mario_set(files, group):
    """[(context, name, (loop, end), file)]: every animation Mario plays: in
    the field (a_mario's names; the rest of e_mario's, the second set, which
    evt_mario_set_pose plays for names outside a_mario_group), from behind,
    and in battle"""
    out = []
    seen = set()
    for f in ("a_mario", "a_mario_r", "e_mario"):
        for n, t in files[f].items():
            if f == "e_mario" and n in group:
                continue  # (a_mario_group's names play from a_mario)
            if n not in seen:
                seen.add(n)
                out.append(("field", n, t, f))
    for n, t in files["b_mario"].items():
        out.append(("battle", n, t, "b_mario"))
    return out


def resolve(who, ctx, name, files, packs, cmaps, sib):
    """(class, animation, model, (loop, end) or None) as charAnim() finds it"""
    p = PICKS[who]

    def model(spec):
        disc, keys = spec
        anims = dict(files[disc])
        for k in keys:
            anims.update(packs[k])  # (a pack's animation replaces the disc's of its name)
        return anims

    front = model(p["front"])
    if p.get("front_only") and is_back(name):
        # his front view's animation of the same name (M_W_1R as M_W_1): not Mario's own name, so
        # standInClock fits it to his as it does a disc one (an own one of a name shares his clock)
        cls, anim, where, t = resolve(who, ctx, name[:-1], files, packs, cmaps, sib)
        return ("disc" if cls == "own" else cls, anim, where, t)
    if p["back"] is not None and is_back(name):
        back = model(p["back"])
        if name in back:
            return ("own", name, "back", back[name])
    if ctx == "battle":
        if name + "@b" in front:
            return ("own", name + "@b", "front", front[name + "@b"])
        if name in sib and name in front:
            return ("own", name, "front", front[name])
    elif name in front:
        return ("own", name, "front", front[name])
    if name in cmaps[who]:
        to, back = cmaps[who][name]
        spec = p["back"] if back and p["back"] is not None else p["front"]
        anims = files[spec[0]]
        return ("disc", to, "back" if spec is p["back"] else "front", anims.get(to))
    if name in DELIBERATE:
        return ("none", None, None, None)
    if not p["always"]:
        return ("mario", None, None, None)
    return ("kind", None, None, None)


def inventory():
    text = _c_text(LUIGI_PC) + _c_text(PICKS_PC)
    files, region_only = disc_set()
    packs = {k: pack_anims(k) for p in PICKS.values() for spec in (p["front"], p["back"]) if spec for k in spec[1]}
    cmaps = maps(text)
    sib = same_in_battle(text)
    rows = []
    for ctx, name, timing, f in mario_set(files, a_mario_group()):
        res = {who: resolve(who, ctx, name, files, packs, cmaps, sib) for who in PICKS}
        rows.append((ctx, name, timing, f, region_only.get((f, name)), res))
    return rows, cmaps, files


def problems(rows, cmaps, files):
    """[(who, context, name, what)]"""
    out = []
    for ctx, name, (loop, end), f, _only, res in rows:
        for who, (cls, anim, _m, t) in res.items():
            if cls in ("kind", "mario"):
                out.append((who, ctx, name, "no counterpart (%s)" % ("plain move by kind" if cls == "kind"
                                                                     else "Mario's model in green")))
            elif cls == "disc" and t is None:
                out.append((who, ctx, name, "map names %s, which the model doesn't have" % anim))
            elif cls == "disc" and loop and not t[0]:
                # (standInClock fits a disc animation to Mario's one-shots; a
                # one-shot can't be made to loop as his does)
                out.append((who, ctx, name, "%s ends at %g where Mario's loops" % (anim, t[1])))
            elif cls == "own" and t != (loop, end):
                out.append((who, ctx, name, "ours %s %s, Mario's %s %s" % (
                    "loops" if t[0] else "ends", "%g" % t[1], "loops" if loop else "ends", "%g" % end)))
    # a map entry for a name Mario doesn't have is a typo
    known = {n for _c, n, _t, _f, _o, _r in rows}
    for who, m in cmaps.items():
        for n in m:
            if n not in known:
                out.append((who, "-", n, "map entry for a name Mario doesn't have"))
    return out


def _fmt(t):
    return "-" if t is None else ("loop %g" % t[1] if t[0] else "%g" % t[1])


def cell(r):
    cls, anim, model, t = r
    if cls == "own":
        return "own `%s`%s" % (anim, " (back)" if model == "back" else "")
    if cls == "disc":
        return "disc `%s`%s (%s)" % (anim, " (back)" if model == "back" else "", _fmt(t))
    return {"kind": "**MISSING** (by kind)", "mario": "**MISSING** (Mario)", "none": "hammer only (as Mario)"}[cls]


def cmd_report(a):
    rows, cmaps, files = inventory()
    pm64, _p = pm64_look_table()
    lines = ["| Where | Mario's | File | Length | " + " | ".join(PICKS) + " | PM64 look |",
             "|---|---|---|---|" + "---|" * len(PICKS) + "---|"]
    for ctx, name, timing, f, only, res in rows:
        note = " (%s only)" % only if only else ""
        lines.append("| %s | `%s`%s | %s | %s | %s | %s |" % (ctx, name, note, f, _fmt(timing),
                                                             " | ".join(cell(res[w]) for w in PICKS),
                                                             pm64_cell(pm64, ctx, name)))
    counts = {w: {} for w in PICKS}
    for row in rows:
        for w, r in row[5].items():
            counts[w][r[0]] = counts[w].get(r[0], 0) + 1
    summary = ["%s: %s" % (w, ", ".join("%s %d" % (k, v) for k, v in sorted(c.items()))) for w, c in counts.items()]
    probs = problems(rows, cmaps, files) + pm64_look_problems(rows)
    text = "\n".join(lines)
    out = "%d animations of Mario's (%d field, %d battle)\n%s\n%d problems\n" % (
        len(rows), sum(r[0] == "field" for r in rows), sum(r[0] == "battle" for r in rows),
        "\n".join(summary), len(probs))
    for p in probs:
        out += "  %s %s %s: %s\n" % p
    if a.md:
        with open(a.md, "w", encoding="utf-8", newline="\n") as f:
            f.write(text + "\n")
    else:
        print(text)
    print(out, end="")
    return 0


LUIGI_H = os.path.join(REPO, "port", "include", "port", "luigi.h")
COSMETICS_CPP = os.path.join(REPO, "port", "settings", "features", "cosmetics.cpp")


def coverage_problems():
    """every Play as pick (luigi.h's PORT_PLAY_AS_*) is one of PICKS, so a new pick can't skip the check; and
    the Wardrobe's looks (Mr. L among Luigi's) are colours only, no model of their own: the pick's row covers
    them. [(who, context, name, what)]"""
    out = []
    with open(LUIGI_H, encoding="utf-8") as f:
        picks = re.findall(r"#define PORT_PLAY_AS_([A-Z]+) \d+", f.read())
    for p in picks:
        if p in ("MARIO", "COUNT"):
            continue
        if p.capitalize() not in PICKS:
            out.append((p.capitalize(), "-", "-", "a Play as pick the check doesn't cover (add it to PICKS)"))
    with open(COSMETICS_CPP, encoding="utf-8") as f:
        src = f.read()
    m = re.search(r"struct Preset \{(.*?)\};", src, re.S)
    fields = re.findall(r"\b(\w+)(?:\s*=\s*[^;]*)?;", m.group(1)) if m else []
    if fields != ["label", "cap", "overalls", "overallsRgb"]:
        out.append(("Looks", "-", "-", "a Wardrobe look (Preset) carries more than colours %s: a model of its own "
                    "needs its own PICKS row" % fields))
    if '{"Mr. L", ' not in src:
        out.append(("Mr. L", "-", "-", "not among Luigi's looks any more: check where it went"))
    return out


PM64_PLAYER_C = os.path.join(REPO, "port", "src", "common", "pm64_player_pc.c")
# the look's ways of playing an entry (pm64_player_pc.c LK_*): each a real counterpart (the hammer's from hammerLook)
PM64_KINDS = {"LK_PLAIN", "LK_HAMMER", "LK_SPIN_JUMP", "LK_YOSHI", "LK_CELEBRATE", "LK_COMMAND", "LK_HOP",
              "LK_STY_FLIP", "LK_STY_TWIRL", "LK_STY_LAYOUT", "LK_STY_POSE", "LK_STY_ROLL", "LK_JUMP", "LK_STATUS",
              "LK_GUARD", "LK_KNOCKED"}
PM64_WHERE = {"AT_F": ("field",), "AT_B": ("battle",), "AT_FB": ("field", "battle")}
# A stand-in: his PM64 standing, walking or a mid-air frame drawn for a TTYD animation that is something else (a
# Crystal Star held high drawn as a frozen jump, a yawn as his idle). Right for TTYD's own standing, walking, running
# and jumping (PM64_PLAIN_NAMES); for any other name a gap that fails the check, unless PM64_STANDIN_DELIBERATE gives
# why it is right.
PM64_NEUTRAL = {"M1_Idle", "M1_Still", "M1_Jump", "M1_Fall", "M1_Walk", "M1_Run", "M1_Land"}
PM64_PLAIN_NAMES = re.compile(r"^M_(Z_1|S_1|W_1|R_1|J_1[A-D]|J_5A|W_4A)R?$")
PM64_STANDIN_DELIBERATE = {
    ("field", "M_W_4C"): "the throw's settle back to standing (M_W_4B is PM64's Throw)",
    ("field", "M_I_7"): "TTYD standing, arms at his sides",
    ("field", "M_I_N"): "TTYD standing, a hand half raised, at a scene's start (aaa_00, aji_17)",
    ("field", "M_I_M"): "no script plays it (src, rels)",
    ("field", "M_F_2"): "a two-frame cheering step, PM64's walk",
    ("battle", "M_A_3A"): "the hop of a Stylish's start: his Jump (SpinJump as it flips him)",
}
# Mario's paper forms ("p_" files: marioPaperOn, a battle unit's paper group or effect) the look draws as his PM64
# sprites (pm64_player_pc.c portPm64MarioPaperLook / portPm64MarioPaperOver, or the hammer's spin), or deliberately
# TTYD's folded model: PM64 has no frames of a plane, a boat, a tube or a paper-thin side.
PM64_PAPER_LOOKS = {"p_jyabara", "p_dokan_x", "p_dokan_y", "p_b_st", "p_bibi", "p_kaiten_h"}
PM64_PAPER_DELIBERATE = {
    "p_hikohki": "the plane: TTYD's fold, PM64 has none", "p_hune": "the boat: TTYD's fold, PM64 has none",
    "p_roll": "the tube: TTYD's fold, PM64 has none", "p_slit": "paper-thin, side on: TTYD's fold, PM64 has none",
}


def pm64_look_table():
    """{(context, name): (kind, sprite, anim)} of Mario's Paper Mario 64 look (pm64_player_pc.c kLook); [problems]"""
    body = c_array(_c_text(PM64_PLAYER_C), "kLook")
    out, probs = {}, []
    for name, where, kind, sprite, anim in re.findall(
            r'\{\s*"([^"]+)"\s*,\s*(\w+)\s*,\s*(\w+)\s*,\s*(\w+)\s*,\s*(\w+)\s*\}', body):
        if where not in PM64_WHERE or kind not in PM64_KINDS:
            probs.append(("PM64 look", "-", name, "unknown where/kind %s %s" % (where, kind)))
            continue
        for ctx in PM64_WHERE[where]:
            if (ctx, name) in out:
                probs.append(("PM64 look", ctx, name, "two entries"))
            out[(ctx, name)] = (kind, sprite, anim)
    return out, probs


def pm64_look_problems(rows):
    """Play as parity for Mario's Paper Mario 64 look: every animation of Mario's, field and battle, has an entry of
    its own in kLook (a PM64 sprite's animation, the hammer's moves, or a composed one: his Stylishes), and the table
    names nothing Mario doesn't play there. [(who, context, name, what)]"""
    table, probs = pm64_look_table()
    known = {(ctx, name) for ctx, name, _t, _f, _o, _r in rows}
    for ctx, name in sorted(known):
        if (ctx, name) not in table:
            probs.append(("PM64 look", ctx, name, "no counterpart (his Idle, standing still)"))
    for key in sorted(set(table) - known):
        probs.append(("PM64 look", key[0], key[1], "table entry for a name Mario doesn't play there"))
    for (ctx, name), (kind, _sprite, anim) in sorted(table.items()):
        if (ctx, name) not in known or kind not in ("LK_PLAIN", "LK_JUMP") or anim not in PM64_NEUTRAL:
            continue
        if not PM64_PLAIN_NAMES.match(name) and (ctx, name) not in PM64_STANDIN_DELIBERATE:
            probs.append(("PM64 look", ctx, name, "a stand-in: drawn as PM64's %s (standing, walking or a mid-air "
                          "frame); give it a pose of its own, or say why in PM64_STANDIN_DELIBERATE" % anim))
    for key in sorted(set(PM64_STANDIN_DELIBERATE) - set(table)):
        probs.append(("PM64 look", key[0], key[1], "PM64_STANDIN_DELIBERATE names an entry kLook hasn't"))
    probs += pm64_paper_problems()
    return probs


def pm64_paper_files():
    """{file: [where]} of the paper forms and effects Mario's own code puts on him (src/, rels/)"""
    found = {}
    for top in ("src", "rels"):
        for root, _dirs, files in os.walk(os.path.join(REPO, top)):
            for f in files:
                if not f.endswith(".c"):
                    continue
                path = os.path.join(root, f)
                with open(path, encoding="utf-8", errors="replace") as fh:
                    text = fh.read()
                if "p_" not in text:
                    continue
                for m in re.finditer(r'(?:marioPaperOn\(|PaperGroup,\s*BTL_UNIT_(?:SELF|MARIO)[^;]*?STRING\(|'
                                     r'PaperGroup,\s*LW\(10\)[^;]*?STRING\(|'
                                     r'animPoseSetEffect\(\s*part->poseId,\s*|animPoseSetEffect\(\s*pose,\s*)'
                                     r'"(p_[a-z_]+)"', text):
                    found.setdefault(m.group(1), []).append(os.path.relpath(path, REPO).replace(os.sep, "/"))
    # (the plane's and the boat's, picked from tables by the emblem: mot_plane.c / mot_ship.c)
    for name, src in (("p_hikohki", "src/motion/mot_plane.c"), ("p_hune", "src/motion/mot_ship.c")):
        if os.path.exists(os.path.join(REPO, src)):
            found.setdefault(name, []).append(src)
    return found


def pm64_paper_problems():
    """each paper form or effect put on Mario is drawn as PM64's sprites by the look (its name in
    pm64_player_pc.c), or deliberately TTYD's fold (PM64_PAPER_DELIBERATE)"""
    probs = []
    text = _c_text(PM64_PLAYER_C)
    enemy = _c_text(os.path.join(REPO, "port", "src", "common", "pm64_enemy_pc.c"))
    for name, where in sorted(pm64_paper_files().items()):
        if name in PM64_PAPER_DELIBERATE:
            continue
        if name not in PM64_PAPER_LOOKS:
            probs.append(("PM64 look", "paper", name, "a paper form of Mario's (%s) the look neither draws as PM64's "
                          "nor lists in PM64_PAPER_DELIBERATE: TTYD's model under a PM64 Mario" % where[0]))
        elif name.rstrip("xy") not in text and name not in enemy:
            probs.append(("PM64 look", "paper", name, "listed in PM64_PAPER_LOOKS, but the look's code doesn't name it"))
    return probs


def pm64_cell(table, ctx, name):
    t = table.get((ctx, name))
    if t is None:
        return "**MISSING**"
    kind, _sprite, anim = t
    if kind == "LK_HAMMER":
        return "hammer (PM64's swings)"
    return "%s `%s`" % ("own move" if kind.startswith("LK_STY") else kind[3:].lower().replace("_", " "), anim)


SPM_PIXL_PARTY_C = os.path.join(REPO, "port", "src", "common", "spm_pixl_party_pc.c")
# what every Pixl has (checked on a real US disc, SPM_LINK.md): the alias table may name only these (and A_*)
PIXL_COMMON = {"Z_1", "S_1", "W_1", "R_1", "N_1", "T_1", "O_1", "O_2"}
# the partners (party.h ids): the source files whose animation names their battle unit plays
PARTNER_SOURCES = {
    1: ("Goombella", ["src/unit/party/unit_party_christine.c"]),
    2: ("Koops", ["src/unit/party/unit_party_nokotarou.c"]),
    3: ("Bobbery", ["src/unit/party/unit_party_sanders.c"]),
    4: ("Yoshi", ["src/unit/party/unit_party_yoshi.c"]),
    5: ("Flurrie", ["src/unit/party/unit_party_clauda.c"]),
    6: ("Vivian", ["src/unit/party/unit_party_vivian.c"]),
    7: ("Ms. Mowz", ["src/unit/party/unit_party_chuchurina.c"]),
}
PARTNER_PREFIX = {1: ("PKR_",), 2: ("PNK_", "PKO_"), 3: ("",), 4: ("PYS_",), 5: ("PWD_",), 6: ("PTR_",), 7: ("PCH_",)}
SAC_BAKUGAME = "src/battle/sac/sac_bakugame.c"  # (Supernova: each partner's hurt pose by name)


def anim_kind(name):
    """spm_pixl_party_pc.c kindOf: the letter before the number, with or without "_" between, and after a digit for
    a second set (PKR_W_1, W_1, A_4A, PWD_A1_1, PKR_2A_1: W, W, A, A, A), None none"""
    m = re.search(r"(?:^|_)(?:([A-Z])_?[0-9]|[0-9]([A-Z])_[0-9])", name)
    if m:
        return m.group(1) or m.group(2)
    return None


def partner_battle_anims(host):
    """the animation names partner host's battle unit plays (its own model's: its prefixes; Bobbery's have none)"""
    out = set()
    for rel in PARTNER_SOURCES[host][1] + [SAC_BAKUGAME]:
        text = _c_text(os.path.join(REPO, rel))
        # (a prefixed name may run the letter into its number: PWD_A1_1, PTR_A1_2, PYS_A3_1; or have a second set's
        # digit before it: PKR_2A_1, Goombella's Tattle)
        for n in re.findall(r'"((?:[A-Z]{2,4}_[A-Z]_?[0-9]|[A-Z]{2,4}_[0-9][A-Z]_[0-9]|[A-Z]_[0-9])[0-9A-Za-z_]*)"', text):
            pre = re.match(r"([A-Z]{2,4}_)?", n).group(0)
            if pre in PARTNER_PREFIX[host] and not (rel == SAC_BAKUGAME and pre == ""):
                out.add(n)
    return out


# The Pixl party (0.6.0): the poses the partners play in the FIELD, by their own code and by story scenes. A Pixl
# in a partner's place follows every one of them (spm_pixl_party_pc.c), so each needs a kind in the alias table:
# one without would play the fallback (S_1) and, at worst, a scene would wait on a pose that never plays out (the
# class of the old Peach freeze).
PARTY_FIELD_SOURCES = ["src/data/party_data.c", "src/party.c"]  # (+ every src/party/*.c)
BOBBERY_UNPREFIXED = 3  # Bobbery's model (c_bomt_n) names its animations without a prefix
FIELD_PREFIX = {"PKR_": 1, "PNK_": 2, "PKO_": 2, "PYS_": 4, "PWD_": 5, "PTR_": 6, "PCH_": 7}
SCENE_CALLS = {"evt_party_set_pose": None, "evt_gra_vivian_pose_set": 6, "evt_jin_vivian_pose_set": 6}
ANIM_NAME = r"(?:[A-Z]{2,4}_)?(?:[A-Z]_?[0-9]|[0-9][A-Z]_[0-9])[0-9A-Za-z_]*"


def _host_of_name(n, default=None):
    """the partner (party.h id) whose model plays animation name n: by its prefix (another model's prefix, Mario's
    M_ or a follower's PAI_/PAN_/PKF_/PTP_: None); none: Bobbery's (or default)"""
    if re.match(r"^[A-Z]{1,4}_[A-Z0-9]", n) and not re.match(r"^[A-Z]_?[0-9]", n):
        return FIELD_PREFIX.get(n[:n.index("_") + 1])
    return default


_FIELD_CACHE = []


def partner_field_anims():
    """{host: {name: where}}: the field poses the partners' own code plays (party_data.c's pose tables, src/party)
    and the ones story scenes set (evt_party_set_pose on Mario's partner, the Vivian pose calls), from the sources"""
    if _FIELD_CACHE:
        return _FIELD_CACHE[0]
    out = {h: {} for h in range(1, 8)}
    files = PARTY_FIELD_SOURCES + sorted(os.path.relpath(os.path.join(REPO, "src", "party", f), REPO)
                                         for f in os.listdir(os.path.join(REPO, "src", "party")) if f.endswith(".c"))
    for rel in files:
        text = _c_text(os.path.join(REPO, rel))
        own = "src/party/party_bomhei.c" == rel.replace("\\", "/") or rel.endswith("party_data.c")
        for n in re.findall(r'"(%s)"' % ANIM_NAME, text):
            h = _host_of_name(n, BOBBERY_UNPREFIXED if own else None)
            if h:
                out[h].setdefault(n, rel.replace("\\", "/"))
    rels = os.path.join(REPO, "rels")
    for area in sorted(os.listdir(rels)):
        src = os.path.join(rels, area, "src")
        if not os.path.isdir(src):
            continue
        for root, _dirs, names in os.walk(src):
            for f in names:
                if not f.endswith(".c"):
                    continue
                text = _c_text(os.path.join(root, f))
                for call, host in SCENE_CALLS.items():
                    for who, n in re.findall(r"%s,\s*([^,]+),\s*STRING\(\"(%s)\"\)" % (call, ANIM_NAME), text):
                        if call == "evt_party_set_pose" and who.strip() != "0":
                            continue  # (1: the second party slot, a follower, never a Pixl's place)
                        h = host or _host_of_name(n, BOBBERY_UNPREFIXED)
                        if h:
                            out[h].setdefault(n, "%s/%s" % (area, f))
    _FIELD_CACHE.append(out)
    return out


def pixl_own_table():
    """spm_pixl_party_pc.c's kOwn [(file, partner animation, Pixl animation)]"""
    text = _c_text(SPM_PIXL_PARTY_C)
    body = text[text.index("} kOwn[] = {"):]
    body = body[:body.index("};")]
    return re.findall(r'\{"(FRY_\w+)",\s*"([^"]+)",\s*"([^"]+)"\}', body)


def pixl_tables():
    """spm_pixl_party_pc.c's alias table {kind: [Pixl names]} and its Pixls [(file, host)]"""
    text = _c_text(SPM_PIXL_PARTY_C)
    body = text[text.index("} kAlias[] = {"):]
    body = body[:body.index("};")]
    alias = {m.group(1): re.findall(r'"([^"]+)"', m.group(2))
             for m in re.finditer(r"\{'([A-Z])',\s*\{([^}]*)\}\}", body)}
    body = text[text.index("kPixls[PORT_SPM_PIXLS] = {"):]
    body = body[:body.index("};")]
    pixls = [(f, int(h) if h.isdigit() else {"HOST_GOOMBELLA": 1, "HOST_KOOPS": 2, "HOST_BOBBERY": 3,
                                              "HOST_YOSHI": 4, "HOST_FLURRIE": 5, "HOST_VIVIAN": 6,
                                              "HOST_MOWZ": 7}.get(h, -1))
             for f, h in re.findall(r'\{"(FRY_\w+)",\s*(?:"\w+"|NULL),\s*(\w+),', body)]
    return alias, pixls


def pixl_resolve(alias, want, have):
    """(Pixl animation, 'alias' or 'fallback') as spm_pixl_party_pc.c pixlAnim finds it in a model with names have"""
    for t in alias.get(anim_kind(want), []):
        if t == "A_*":
            hit = next((n for n in have if n.startswith("A_")), None)
            if hit:
                return hit, "alias"
        elif t in have:
            return t, "alias"
    return ("S_1" if "S_1" in have else (have[0] if have else None)), "fallback"


def pixl_problems():
    """the Pixls-in-battle table (no disc needed): every animation each partner's battle unit plays has a kind in
    the alias table, each name there is one every Pixl has (or A_*: its ability's), and each Pixl's partner is one"""
    probs = []
    if not os.path.exists(SPM_PIXL_PARTY_C):
        return probs
    alias, pixls = pixl_tables()
    for k, v in alias.items():
        for t in v:
            if t != "A_*" and t not in PIXL_COMMON:
                probs.append(("pixl", "alias", k, "%s isn't one every Pixl has" % t))
    if len(pixls) != 13:
        probs.append(("pixl", "table", "-", "13 Pixls expected, %d" % len(pixls)))
    for f, h in pixls:
        if h < 0 or h > 7:
            probs.append(("pixl", f, "-", "partner %s isn't one" % h))
    for host in sorted({h for _f, h in pixls if h > 0}):
        names = partner_battle_anims(host)
        if not names:
            probs.append(("pixl", PARTNER_SOURCES[host][0], "-", "no battle animations found"))
        for n in sorted(names):
            if anim_kind(n) not in alias:
                probs.append(("pixl", PARTNER_SOURCES[host][0], n, "no kind %s in the alias table: falls back to "
                              "S_1" % anim_kind(n)))
            else:
                _t, how = pixl_resolve(alias, n, sorted(PIXL_COMMON) + ["A_1"])
                if how != "alias":
                    probs.append(("pixl", PARTNER_SOURCES[host][0], n, "the alias table's names for it are none "
                                  "every Pixl has"))
    # the field and the story's scenes (the Pixl party)
    field = partner_field_anims()
    for host in sorted(field):
        if not field[host]:
            probs.append(("pixl", PARTNER_SOURCES[host][0], "-", "no field animations found"))
        for n, where in sorted(field[host].items()):
            if anim_kind(n) not in alias:
                probs.append(("pixl", PARTNER_SOURCES[host][0], n, "(field, %s) no kind %s in the alias table: "
                              "falls back to S_1" % (where, anim_kind(n))))
            elif pixl_resolve(alias, n, sorted(PIXL_COMMON) + ["A_1"])[1] != "alias":
                probs.append(("pixl", PARTNER_SOURCES[host][0], n, "(field, %s) the alias table's names for it are "
                              "none every Pixl has" % where))
    files = {f for f, _h in pixls}
    for f, want, _t in pixl_own_table():
        if f not in files:
            probs.append(("pixl", f, want, "kOwn names a Pixl that isn't one"))
        if anim_kind(want.split("+")[0]) is None:
            probs.append(("pixl", f, want, "kOwn's partner animation has no kind"))
    return probs


def cmd_spm_pixls(adir):
    """each Pixl in battle on a real disc: every animation its partner's battle unit plays, answered by the alias
    table in the Pixl's own model, or by the fallback (S_1)"""
    alias, pixls = pixl_tables()
    probs = []
    for f, host in pixls:
        path = os.path.join(adir, f)
        if host == 0:
            continue
        if not os.path.exists(path):
            print("anim_parity: spm pixl: no a/%s" % f)
            probs.append(("pixl", f, "-", "missing"))
            continue
        have = sorted(model_anims(path))
        names = sorted(partner_battle_anims(host))
        res = {n: pixl_resolve(alias, n, have) for n in names}
        fall = [n for n, (_t, how) in res.items() if how != "alias"]
        abil = sorted({t for t, how in res.values() if t and t.startswith("A_")})
        print("anim_parity: spm pixl a/%s for %s: %d animations; %d of the partner's %d by the alias table%s%s" % (
            f, PARTNER_SOURCES[host][0], len(have), len(names) - len(fall), len(names),
            " (ability %s)" % ",".join(abil) if abil else "",
            "; by the fallback: " + ", ".join(fall) if fall else ""))
        if any(t is None for t, _h in res.values()):
            probs.append(("pixl", f, "-", "nothing to play"))
        # the field and the story's scenes (the Pixl party)
        fnames = sorted(partner_field_anims()[host])
        fres = {n: pixl_resolve(alias, n, have) for n in fnames}
        ffall = [n for n, (_t, how) in fres.items() if how != "alias"]
        print("anim_parity: spm pixl a/%s in %s's field place: %d of the partner's %d field and scene poses by the "
              "alias table%s" % (f, PARTNER_SOURCES[host][0], len(fnames) - len(ffall), len(fnames),
                                 "; by the fallback: " + ", ".join(ffall) if ffall else ""))
        if any(t is None for t, _h in fres.values()):
            probs.append(("pixl", f, "-", "nothing to play in the field"))
    for f, want, t in pixl_own_table():
        path = os.path.join(adir, f)
        if os.path.exists(path) and t not in model_anims(path):
            print("anim_parity: spm pixl a/%s: kOwn's %s for %s isn't one of its animations" % (f, t, want))
            probs.append(("pixl", f, want, "kOwn's %s missing" % t))
    return probs


def cmd_spm(a):
    """the Pixls in battle (pixl_problems); with DIR, a real disc's files folder (DATA/files or its a/): each
    Pixl's model against the partner's animations (cmd_spm_pixls)"""
    probs = pixl_problems()
    for p in probs:
        print("anim_parity: %s, %s %s: %s" % p)
    if not a.dir:
        print("anim_parity: spm table, %d problems" % len(probs))
        return 1 if probs else 0
    adir = a.dir if os.path.basename(os.path.normpath(a.dir)) == "a" else os.path.join(a.dir, "a")
    probs += cmd_spm_pixls(adir)
    return 1 if probs else 0


def cmd_check(_a):
    rows, cmaps, files = inventory()
    probs = problems(rows, cmaps, files) + coverage_problems() + pixl_problems() + pm64_look_problems(rows)
    for p in probs:
        print("anim_parity: %s, %s %s: %s" % p)
    print("anim_parity: %d animations of Mario's x %d picks, %d problems" % (len(rows), len(PICKS), len(probs)))
    return 1 if probs else 0


def read_disc(iso):
    import gcdisc
    import ttyd_anim as T
    d = gcdisc.Disc(iso)
    out = {}
    for f in MARIO_FILES + PICK_FILES + REMAKE_FILES + [e for v in EMBLEM_FILES.values() for e in v]:
        p = T.PoseFile.parse(d.read("a/" + f))
        out[f] = [(an.name, an.loop, round(an.end, 3)) for an in p.anims]
    return d.game_id, out


def cmd_disc(a):
    discs = [read_disc(iso) for iso in a.iso]
    bad = 0
    for gid, d in discs:
        for f, emblems in EMBLEM_FILES.items():
            for e in emblems:
                if [x[0] for x in d[e]] != [x[0] for x in d[f]]:
                    print("%s: %s's animations aren't %s's" % (gid, e, f))
                    bad += 1
    # the union over the discs, in the first's order; names only some regions have
    files, only = {}, {}
    for f in MARIO_FILES + PICK_FILES + REMAKE_FILES:
        merged = []
        for gid, d in discs:
            for x in d[f]:
                if x[0] not in [m[0] for m in merged]:
                    merged.append(x)
        files[f] = merged
        for x in merged:
            have = [gid for gid, d in discs if x[0] in [y[0] for y in d[f]]]
            if len(have) != len(discs):
                only[(f, x[0])] = "/".join(have)
    if a.write:
        with open(os.path.join(HERE, "anim_parity_set.py"), "w", encoding="utf-8", newline="\n") as o:
            o.write('"""Mario\'s animations and the Play as picks\' disc animations, as the discs\n'
                    'have them: names, loop and length only (anim_parity.py disc --write; %s)."""\n\n'
                    % ", ".join(g for g, _ in discs))
            o.write("FILES = {\n")
            for f, v in files.items():
                o.write("    %r: [\n" % f)
                for n, lp, e in v:
                    o.write("        (%r, %r, %r),\n" % (n, lp, e))
                o.write("    ],\n")
            o.write("}\n\n# names only some discs have: (file, name) -> the discs that do\nREGION_ONLY = {\n")
            for k, v in only.items():
                o.write("    %r: %r,\n" % (k, v))
            o.write("}\n")
        print("anim_parity_set.py written from %s" % ", ".join(g for g, _ in discs))
        return 1 if bad else 0
    have, _only = disc_set()
    for f in MARIO_FILES + PICK_FILES + REMAKE_FILES:
        mine = {n: (lp, e) for n, lp, e in files[f]}
        if mine != have.get(f):
            print("%s differs from anim_parity_set.py (anim_parity.py disc --write)" % f)
            bad += 1
    print("%d discs, %s" % (len(discs), "the set here matches" if not bad else "%d differences" % bad))
    return 1 if bad else 0


def model_coverage(pose, recipe=None):
    """[(context, Mario's name, class, what)] for any model: class "own" (the model's own of the name,
    or the recipe's), "kind" (its disc animation of the kind) or "stand-in" (its stand: nothing of the
    kind); and {slot: (animation, whether it is of the kind)}"""
    import anim_recipe as AR
    files, _only = disc_set()
    rows = mario_set(files, a_mario_group())
    sib = set(same_in_battle(_c_text(LUIGI_PC)))
    have = {a.name for a in pose.anims if a.keys}
    ours = set(((recipe or {}).get("anims") or {}).keys())
    slots = AR.kinds(pose)
    stand = slots["stand"]
    own_kind = {s: (n, n is not None and (s in ("stand", "idle") or n != stand)) for s, n in slots.items()}
    out = []
    for ctx, name, _t, _f in rows:
        cands = [name + "@b", name] if ctx == "battle" else [name]
        if ctx == "battle" and name not in sib:
            cands = [name + "@b"]
        hit = next((c for c in cands if c in have or c in ours), None)
        if hit is not None:
            out.append((ctx, name, "own", hit + (" (recipe)" if hit in ours else "")))
            continue
        slot = AR.mario_slot(name[:-1] if is_back(name) else name)
        src, real = own_kind[slot]
        out.append((ctx, name, "kind" if real else "stand-in", "%s: %s" % (slot, src)))
    return out, own_kind


def cmd_model(a):
    import json
    import character_tool as C
    import ttyd_anim as T
    pose = T.PoseFile.parse(C.open_source(a.src).read("a/" + a.name))
    recipe = json.load(open(a.recipe, encoding="utf-8")) if a.recipe else None
    rows, slots = model_coverage(pose, recipe)
    counts = {}
    for r in rows:
        counts[r[2]] = counts.get(r[2], 0) + 1
    if a.md:
        with open(a.md, "w", encoding="utf-8", newline="\n") as f:
            f.write("| Where | Mario's | %s |\n|---|---|---|\n" % a.name)
            for ctx, name, cls, what in rows:
                f.write("| %s | `%s` | %s %s |\n" % (ctx, name, cls, what))
    print("%s: %d animations of Mario's: %s" % (a.name, len(rows), ", ".join("%s %d" % kv for kv in sorted(counts.items()))))
    print("its plain moves: %s" % ", ".join("%s %s%s" % (s, n, "" if real else " (no %s: a stand-in)" % s)
                                             for s, (n, real) in slots.items()))
    return 0


# --------------------------------------------------------- character packs ----

def _cnames_text():
    files, _only = disc_set()
    rows = mario_set(files, a_mario_group())
    out = ["/* Mario's animations (field, then battle), for the game's count of a character pack's own",
           " * (char_pack_pc.c): made by tools/port/anim_parity.py cnames --write. Names only. */"]
    out += ['{"%s", %d},' % (n, 1 if ctx == "battle" else 0) for ctx, n, _t, _f in rows]
    return "\n".join(out) + "\n"


# the partners' models (party.h's ids 1 Goombella .. 7 Ms. Mowz) and their packs' base names (char_pack_pc.c kBases)
PARTNER_FILES = [(1, "goombella", "c_pkr"), (2, "koops", "c_pnk"), (3, "bobbery", "c_bomt_n"), (4, "yoshi", "c_babyyoshi"),
                 (5, "flurrie", "c_windy"), (6, "vivian", "c_vivian"), (7, "mowz", "c_tyutyu")]
PNAMES_INC = os.path.join(REPO, "port", "src", "common", "partner_anims.inc")


def _pnames_text():
    files, _only = disc_set()
    out = ["/* The partners' animations (party.h's id, the name), for the game's count of a partner's character pack's",
           " * own (char_pack_pc.c): made by tools/port/anim_parity.py pnames --write. Names only. */"]
    for party, _base, f in PARTNER_FILES:
        out += ['{%d, "%s"},' % (party, n) for n in files[f]]
    return "\n".join(out) + "\n"


def cmd_pnames(a):
    text = _pnames_text()
    if a.write:
        with open(PNAMES_INC, "w", encoding="utf-8", newline="\n") as f:
            f.write(text)
        print("anim_parity: %s written" % os.path.relpath(PNAMES_INC, REPO))
        return 0
    have = open(PNAMES_INC, encoding="utf-8").read() if os.path.exists(PNAMES_INC) else ""
    if have != text:
        print("anim_parity: %s is out of date (pnames --write)" % os.path.relpath(PNAMES_INC, REPO))
        return 1
    print("anim_parity: %s is current" % os.path.relpath(PNAMES_INC, REPO))
    return 0


def partner_own(man, model_names):
    """a partner's pack ([(the partner's name, how: own|standin|partner, what)]) as the game counts it
    (char_pack_pc.c loadPack; skin_pc.c skinAnim plays the rest from the nearest it has)"""
    files, _only = disc_set()
    f = {b: fl for _p, b, fl in PARTNER_FILES}[man["base"]]
    stand = {m: to for m, to, _b in man["_standins"]}
    rows = []
    for n in files[f]:
        bare = n.split("_", 1)[1] if n.count("_") >= 2 else n
        if n in model_names:
            rows.append((n, "own", n))
        elif bare in model_names:
            rows.append((n, "own", bare))
        elif n in stand:
            rows.append((n, "standin", stand[n]))
        else:
            rows.append((n, "partner", "-"))
    return rows


def cmd_cnames(a):
    text = _cnames_text()
    if a.write:
        with open(CNAMES_INC, "w", encoding="utf-8", newline="\n") as f:
            f.write(text)
        print("anim_parity: %s written" % os.path.relpath(CNAMES_INC, REPO))
        return 0
    have = open(CNAMES_INC, encoding="utf-8").read() if os.path.exists(CNAMES_INC) else ""
    if have != text:
        print("anim_parity: %s is out of date (cnames --write)" % os.path.relpath(CNAMES_INC, REPO))
        return 1
    print("anim_parity: %s is current" % os.path.relpath(CNAMES_INC, REPO))
    return 0


def read_manifest(path):
    """character.txt: {key: value} (the last of a key wins; standin.* kept in order as a list)"""
    out, standins = {}, []
    with open(path, encoding="utf-8-sig") as f:
        for line in f:
            line = line.strip()
            if not line or line.startswith("#") or "=" not in line:
                continue
            k, v = (s.strip() for s in line.split("=", 1))
            if k.startswith("standin."):
                to, _, back = v.partition(",")
                standins.append((k[8:], to, back == "back"))
            out[k] = v
    out["_standins"] = standins
    return out


def model_anims(path):
    """the animation names of a model file (a/<name>), read from its table alone"""
    import struct
    data = open(path, "rb").read()
    n = struct.unpack_from(">I", data, 0xE8 + 4 * 24)[0]
    at = struct.unpack_from(">I", data, 0x14C + 4 * 24)[0]
    return {data[at + 0x40 * i:at + 0x40 * i + 0x3C].split(b"\0")[0].decode("latin-1") for i in range(n)}


def pack_inventory(d):
    """[(context, Mario's name, how: own|standin|base, what)] as the game resolves a pack (luigi_pc.c charAnim,
    char_pack_pc.c countAnims)"""
    man = read_manifest(os.path.join(d, "character.txt"))
    front = model_anims(os.path.join(d, "a", man["model"]))
    back = model_anims(os.path.join(d, "a", man["back"])) if man.get("back") else None
    front_only = man.get("front_only") in ("1", "on")
    stand = {m: (to, b) for m, to, b in man["_standins"]}
    sib = set(same_in_battle(_c_text(LUIGI_PC)))
    files, _only = disc_set()
    out = []
    for ctx, name, _t, _f in mario_set(files, a_mario_group()):
        n = name[:-1] if front_only and is_back(name) else name
        if back is not None and is_back(n) and n in back:
            out.append((ctx, name, "own", n + " (back)"))
        elif ctx == "battle" and n + "@b" in front:
            out.append((ctx, name, "own", n + "@b"))
        elif (ctx != "battle" or n in sib) and n in front:
            out.append((ctx, name, "own", n))
        elif name in stand:
            out.append((ctx, name, "standin", stand[name][0] + (" (back)" if stand[name][1] else "")))
        else:
            out.append((ctx, name, "base", man.get("base", "?")))
    return man, out


def cmd_pack(a):
    man0 = read_manifest(os.path.join(a.dir, "character.txt"))
    if man0.get("base") in {b for _p, b, _f in PARTNER_FILES}:
        names = model_anims(os.path.join(a.dir, "a", man0["model"]))
        rows = partner_own(man0, names)
        problems = ["standin.%s: %s has no animation of that name" % (m, man0["base"]) for m, _t, _b in man0["_standins"]
                    if m not in {r[0] for r in rows}]
        problems += ["standin.%s: the model has no %s" % (m, to) for m, to, _b in man0["_standins"] if to not in names]
        if a.list:
            for n, how, what in rows:
                print("%-12s %-8s %s" % (n, how, what))
        own = sum(1 for r in rows if r[1] != "partner")
        for p in problems:
            print("anim_parity: %s" % p)
        print("anim_parity: %s: %d of %d animations of its own (the rest: the nearest it has)" % (
            man0.get("id", a.dir), own, len(rows)))
        return 1 if problems or (a.strict and own < len(rows)) else 0
    man, rows = pack_inventory(a.dir)
    problems = []
    front = model_anims(os.path.join(a.dir, "a", man["model"]))
    back = model_anims(os.path.join(a.dir, "a", man["back"])) if man.get("back") else set()
    known = {n for _c, n, _h, _w in rows}
    for m, to, b in man["_standins"]:
        if m not in known:
            problems.append("standin.%s: Mario has no animation of that name" % m)
        if to not in (back if b and back else front):
            problems.append("standin.%s: the model has no %s" % (m, to))
    if a.list:
        for ctx, name, how, what in rows:
            print("%-6s %-10s %-8s %s" % (ctx, name, how, what))
    own = sum(1 for r in rows if r[2] != "base")
    for p in problems:
        print("anim_parity: %s" % p)
    print("anim_parity: %s: %d of %d animations of its own (the rest: %s's)" % (man.get("id", a.dir), own, len(rows),
                                                                               man.get("base", "?")))
    return 1 if problems or (a.strict and own < len(rows)) else 0


REMAKE_INC = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "port", "src", "common",
                          "remake_3d_anims.inc")
REMAKE_KIND = {"W": "#h83f8958fca94a795", "R": "#h7e2726eb49dfb9fd", "J": "N_JumpA1", "H": "#hfe9e1404c0ac6500", "D": "#h4beebfd0860d9b79",
               "I": "#h6d2446296d90eb43", "N": "#h7bffb49cf9be6499"}  # (remake_3d.cpp's kindStandIn; else N_WaitA1)


def remake_model_anims(path):
    """a remake BFRES's skeletal animation names (the player's own extracted file, .zst or not): names only"""
    import struct
    data = open(path, "rb").read()
    if path.endswith(".zst"):
        from compression import zstd
        data = zstd.decompress(data)

    def s(o):
        n = struct.unpack_from("<H", data, o)[0]
        return data[o + 2:o + 2 + n].decode("latin-1")
    d = struct.unpack_from("<Q", data, 0x60)[0]
    if not d:
        return set()
    n = struct.unpack_from("<I", data, d + 4)[0]
    return {s(struct.unpack_from("<Q", data, d + 8 + 16 * (i + 1) + 8)[0]) for i in range(n)}

REMAKE_DIR = os.path.dirname(REMAKE_INC)
REMAKE_CHARS = os.path.join(REMAKE_DIR, "remake_3d_chars.inc")
# a row: REMAKE_CHAR(...), _BACK, _AS, _PRE (gc, prefix, code, ...), _PRE_BACK; inside the table (",") or a
# packet's row macro (", \\")
REMAKE_ROW = re.compile(r'^(REMAKE_CHAR(?:_BACK|_AS|_PRE|_PRE_BACK)?)\((.*)\),?\s*(?:\\)?\s*$')


REMAKE_RETARGET = os.path.join(REMAKE_DIR, "remake_retarget_maps.inc")


def remake_retarget_moves():
    """{GameCube file: {move names}} of remake_retarget_maps.inc (the retarget, on unless $TTYD_REMAKE_RETARGET=0):
    a name there is posed on the remake model from our GameCube pose, so rowCovered counts it (field or battle)"""
    if not os.path.exists(REMAKE_RETARGET):
        return {}
    src = open(REMAKE_RETARGET, encoding="utf-8").read()
    tables = {m.group(1): set(re.findall(r'\{"(M_\w+)",', m.group(2)))
              for m in re.finditer(r"rtgt::MoveRow (kRetargetMoves\w+)\[\] = \{(.*?)\n\};", src, re.S)}
    chars = src[src.find("kRetargetChars[]"):]
    return {gc: tables.get(t, set()) for gc, t in re.findall(r'"(c_\w+)",[^"]*?(kRetargetMoves\w+)', chars, re.S)}


def remake_alias(path):
    """[(gc, remake, guess)] of an alias .inc (a row whose comment has "?" is a guess)"""
    out = []
    for l in open(path, encoding="utf-8"):
        if l.startswith('{"'):
            q = l.split('"')
            out.append((q[1], rn(q[3]), "?" in l.split("}", 1)[1]))
    return out


def remake_chars():
    """remake_3d_chars.inc's rows and the packets' (remake_3d_chars_<packet>.inc): [{gc, pre, code, back, table,
    fit, as, id}]; table: the alias .inc's rows; pre: the animations' prefix a _PRE row draws ("" for the whole file);
    code / back: the remake's model names (the rows' keys made names on this PC); id: the table's name (kAnims_<id>)"""
    tables, rows = {}, []
    import glob
    files = [REMAKE_CHARS] + sorted(f for f in glob.glob(os.path.join(REMAKE_DIR, "remake_3d_chars_*.inc")))
    lines = [l for f in files for l in open(f, encoding="utf-8")]
    for l in lines:
        m = re.search(r'kAnims(\w+)\[\]', l)
        if m:
            cur = m.group(1)
        m = re.match(r'#include "(remake_3d_anims_\w+\.inc)"', l.strip())
        if m:
            tables["kAnims" + cur] = remake_alias(os.path.join(REMAKE_DIR, m.group(1)))
        m = REMAKE_ROW.match(l.strip())
        if m:
            args = [x.strip() for x in m.group(2).split(",")]
            # a macro's template row (remake_3d_chars_c3.inc's d_mario rows: "Z_" #n, code "_Dot"): no literal
            # names to check, so it's left out (the 8-bit rows aren't Play-as rows)
            if any(not re.fullmatch(r'"[^"]*"', x) for x in args[:3 if m.group(1).startswith("REMAKE_CHAR_PRE")
                                                                   else 2]):
                continue
            kind = m.group(1)
            pre = args.pop(1).strip('"') if kind.startswith("REMAKE_CHAR_PRE") else ""
            gc, code = args[0].strip('"'), rn(args[1].strip('"'))
            back, rest = None, args[2:]
            if kind not in ("REMAKE_CHAR", "REMAKE_CHAR_PRE"):
                b = rest.pop(0)
                back = rn(re.sub(r'REMAKE_PC\((.*)\)', r'\1', b).strip('"')) if b != "nullptr" else None
            rows.append({"gc": gc, "pre": pre, "code": code, "back": back, "table": tables.get(rest[0], []),
                         "id": rest[0][len("kAnims_"):] if rest[0].startswith("kAnims_") else rest[0],
                         "fit": float(rest[1].rstrip("f")), "as": kind == "REMAKE_CHAR_AS",
                         "also": rest[2].strip('"') if kind == "REMAKE_CHAR_AS" and len(rest) > 2 else None})
    return rows


def remake_kind(name):
    """the stand-in of a name's kind (its letter before the number: PTR_W_1, W_1, M_W_1: W), else N_WaitA1"""
    k = anim_kind(name.replace("@b", ""))
    return rn(REMAKE_KIND.get(k, "N_WaitA1")) if k else "N_WaitA1"


def remake_resolve(name, tables, have, back_have, is_back):
    """(picked, how) for one name: the tables in order (the name, then without its R), then the kind's stand-in,
    then N_WaitA1; a table's pick counts only if the model drawing it has it"""
    model = back_have if is_back and back_have is not None else have
    # as remake_3d.cpp pickAnim: "M_X@b" in battle, then "M_X", then without a back "R"
    plain = name[:-2] if name.endswith("@b") else name
    bare = plain[:-1] if plain.endswith("R") and not plain.endswith("_R") else plain
    keys = list(dict.fromkeys((name, plain, bare)))
    for how, t in tables:
        for key in keys:
            for gc, rk, guess in t:
                if gc == key and (model is None or rk in model):
                    return rk, how + ("?" if guess else "")
    for pick in (remake_kind(bare), "N_WaitA1"):
        if model is None or pick in model:
            return pick, "kind"
    return None, "none"


def rmtab_maps(path, code, have=None, gc=None):
    """the remake's own GameCube->remake tables for one model code, from rmtab.json (the player's dump's
    data/model/data_model_*.elf read by rmtab.py; kept outside the repo): (field, battle), each {gc: [remake...]},
    from every table whose first model file is the code; picks the model lacks left out, the plain size first"""
    d = json.load(open(path, encoding="utf-8"))
    out = ({}, {})
    battle_sec = rn("#h53de05ed623c43e6")  # (the remake's battle model table)
    own = gc is not None and gc in d.get(battle_sec, {})  # the GameCube file's own battle table
    for sec, tabs in d.items():
        m = out[1] if sec == battle_sec else out[0]
        for key, t in tabs.items():
            if not t["files"] or t["files"][0] != code:
                continue
            if own and sec == battle_sec and key != gc:
                continue
            for name, rk in t["pairs"]:
                if re.match(r"^\w+$", name, re.ASCII) and (have is None or rk in have) and rk not in m.setdefault(name, []):
                    m[name].append(rk)
    for m in out:
        for v in m.values():
            v.sort(key=lambda r: bool(re.match(r"N_(Small|Big|Oversized)_", r)))
    return out + (own,)


def rmtab_check(path, code, table, have=None, gc=None):
    """rows of an alias table ([(gc, remake, guess)]) of GameCube file gc against the remake's own tables: prints
    each row that differs and each guess they settle; returns the count of differing rows. A battle file whose
    own table lacks a name is only noted where a field table (another model's: an NPC's head, an event pose)
    differs"""
    field, battle, own = rmtab_maps(path, code, have, gc)
    bad = settled = notes = 0
    for row, rk, guess in table:
        name = row[:-2] if row.endswith("@b") else row
        src = (battle.get(name) or field.get(name)) if row.endswith("@b") else (field.get(name) or battle.get(name))
        if not src:
            continue
        # one code can serve several GameCube files (a head, an event model): any of its tables' picks agrees
        if rk not in src and rk not in field.get(name, []) + battle.get(name, []):
            if own and name not in battle:
                notes += 1
                print("anim_parity: remake: (note) %s %s %s -> %s; a field table of %s has %s" % (
                    gc, code, row, rk, code, "/".join(src)))
                continue
            bad += 1
            print("anim_parity: remake: %s %s %s -> %s, the remake's table says %s%s" % (
                gc or "", code, row, rk, "/".join(src), " (a guess)" if guess else ""))
        elif guess:
            settled += 1
    print("anim_parity: remake: %s %s against the remake's own tables: %d rows differ, %d notes, %d guesses they "
          "confirm (drop their \"?\")" % (gc or "", code, bad, notes, settled))
    return bad


def cmd_remake_char(a):
    """each GameCube animation of a remake character's files (remake_3d_chars.inc) as the remake's: by its table,
    for a Play-as file (Mario's names) then Mario's table, else the kind's stand-in; --root checks the names"""
    files, _ = disc_set()
    mario_tab = remake_alias(REMAKE_INC)
    retarget = remake_retarget_moves()
    pera = os.path.join(a.root, "character", "pera") if a.root else None
    all_rows = remake_chars()
    rows = [r for r in all_rows if a.char in ("all", r["code"], r["id"], r["gc"])]
    if not rows:
        print("anim_parity: remake: no character %s in remake_3d_chars.inc" % a.char)
        return 1
    bad = 0
    rm_done = set()
    for r in rows:
        have = back_have = None
        if pera:
            have = remake_model_anims(os.path.join(pera, r["code"] + ".bfres.zst"))
            if r["back"]:
                back_have = remake_model_anims(os.path.join(pera, r["back"] + ".bfres.zst"))
        if r["as"]:
            # a Play-as row: Mario's names; its own table, then its "also" row's (Mario's). remake_3d.cpp rowCovered: one name by the kind's stand-in keeps the whole row
            # GameCube all session
            names = [(n + "@b" if ctx == "battle" else n) for ctx, n, _t, _f in mario_set(files, a_mario_group())]
            also = r.get("also") or "a_mario"
            also_tab = mario_tab if also == "a_mario" else next(
                (o["table"] for o in all_rows if o["gc"] == also and not o["pre"]), [])
            tables = [("own", r["table"]), ("mario" if also == "a_mario" else "also", also_tab)]
        else:
            # a name of the port's own for one disc file drawn as another remake model (remake_3d_pc.c)
            gcf = {"#h1fd698720cd2d710": "c_vivian"}.get(r["gc"], r["gc"])  # (Vivian's enemy row: remake_3d_pc.c)
            if gcf not in files:
                print("anim_parity: remake: %s: not in anim_parity_set.py (REMAKE_FILES, then disc --write)" % gcf)
                bad += 1
                continue
            # a _PRE row: its prefix's names; a file's plain row: the names under none of its _PRE rows' prefixes
            pres = [o["pre"] for o in all_rows if o["gc"] == gcf and o["pre"]]
            names = [n for n in files[gcf] if (n.startswith(r["pre"]) if r["pre"] else
                                               not any(n.startswith(p) for p in pres))]
            tables = [("own", r["table"])]
        count, guesses, missing = {}, [], []
        for n in names:
            is_back = (n.endswith("R") and not n.endswith("_R")) or r["gc"].endswith("_r")
            if r["as"] and n.replace("@b", "") in DELIBERATE:
                # never drawn as the pick (luigi_pc.c thrownDraw): rowCovered skips it too
                count["never drawn"] = count.get("never drawn", 0) + 1
                if a.list:
                    print("  %-14s %-12s -> %-22s (%s)" % (r["gc"], n, "-", "never drawn"))
                continue
            pick, how = remake_resolve(n, tables, have, back_have, is_back)
            if r["as"] and how == "kind" and n.replace("@b", "") in retarget.get(r["gc"], ()):
                pick, how = "(our pose)", "retarget"
            count[how.rstrip("?")] = count.get(how.rstrip("?"), 0) + 1
            if how.endswith("?"):
                guesses.append(n)
            if pick is None:
                missing.append(n)
            if a.list:
                print("  %-14s %-12s -> %-22s (%s)" % (r["gc"], n, pick, how))
        if pera:
            for gc, rk, _g in r["table"]:
                if rk not in have and (back_have is None or rk not in back_have):
                    print("anim_parity: remake: %s's table names %s, which %s hasn't" % (r["code"], rk, r["code"]))
                    bad += 1
        real = (count.get("own", 0) + count.get("mario", 0) + count.get("also", 0) + count.get("never drawn", 0) +
                count.get("retarget", 0))
        print("anim_parity: remake: %s (%s): %d of %d animations real (%d by its table, %d by %s, %d never drawn), "
              "%d by the kind's stand-in, %d with nothing; %d guesses%s%s" % (
                  r["gc"] + (" " + r["pre"] + "*" if r["pre"] else ""), r["code"], real, len(names), count.get("own", 0),
                  count.get("mario", 0) + count.get("also", 0),
                  "Mario's" if not r["as"] or (r.get("also") or "a_mario") == "a_mario" else r["also"] + "'s",
                  count.get("never drawn", 0), count.get("kind", 0), len(missing), len(guesses),
                  ("; Play as: GameCube model all session (rowCovered)" if r["as"] and count.get("kind", 0) else
                   "; Play as: remake model" if r["as"] else ""),
                  "" if pera else " (names of the tables only; --root checks them against the models)"))
        if count.get("retarget", 0):
            print("    (of the real ones, %d posed by the retarget from our GameCube motion: remake_retarget_maps.inc)"
                  % count["retarget"])
        if a.guesses and guesses:
            print("    guesses: " + " ".join(guesses))
        bad += len(missing)
        if a.rmtab and (r["code"], r["gc"]) not in rm_done:
            rm_done.add((r["code"], r["gc"]))
            both = (have | back_have) if have is not None and back_have is not None else have
            bad += rmtab_check(a.rmtab, r["code"], r["table"], both, r["gc"])
    return 1 if bad else 0


def cmd_remake(a):
    """Remake models: each of Mario's animations as remake_3d.cpp picks the remake's: by the table
    (remake_3d_anims.inc; "@b" for battle), else the stand-in of its kind; with --root (the player's extracted
    folder), each picked name checked against the remake Mario's front and back models' own. --char NAME (a
    GameCube file, a table's name kAnims_<name>, or all): another character of remake_3d_chars.inc"""
    if a.char:
        return cmd_remake_char(a)
    table = {}
    for l in open(REMAKE_INC, encoding="utf-8"):
        if l.startswith('{"'):
            k, v = l.split('"')[1], l.split('"')[3]
            table[k] = rn(v)
    files, _ = disc_set()
    rows = mario_set(files, a_mario_group())
    front = back = None
    if a.root:
        pera = os.path.join(a.root, "character", "pera")
        front = remake_model_anims(os.path.join(pera, "MAR.bfres.zst"))
        back = remake_model_anims(os.path.join(pera, "MAR_Back.bfres.zst"))
    by_table = by_kind = missing = 0
    probs = []
    for ctx, name, _t, f in rows:
        bare = name[:-1] if f == "a_mario_r" and name.endswith("R") else name
        pick = table.get(bare + "@b") if ctx == "battle" else None
        how = "table"
        if pick is None:
            pick = table.get(name) or table.get(bare)
        if pick is None:
            pick, how = rn(REMAKE_KIND.get(name[2:3], "N_WaitA1")), "kind"
        have = back if f == "a_mario_r" else front
        if have is not None and pick not in have:
            # the model lacks it: the kind's, then the stand
            alt = rn(REMAKE_KIND.get(name[2:3], "N_WaitA1"))
            pick, how = (alt, "kind") if alt in have else ("N_WaitA1", "kind")
            if pick not in have:
                missing += 1
                probs.append("%s %s: nothing to play" % (f, name))
        if how == "table":
            by_table += 1
        else:
            by_kind += 1
        if a.list:
            print("%-7s %-10s %-9s -> %-20s (%s)" % (ctx, f, name, pick, how))
    for p in probs:
        print("anim_parity: remake:", p)
    print("anim_parity: remake: %d of Mario's %d animations: %d by the table, %d by the kind's stand-in, %d with "
          "nothing%s" % (len(rows), len(rows), by_table, by_kind, missing,
                         "" if a.root else " (names of the table only; --root checks them against the models)"))
    if a.rmtab:
        missing += rmtab_check(a.rmtab, "MAR", remake_alias(REMAKE_INC),
                               (front | back) if front is not None else None)
    return 1 if missing else 0


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("check")
    r = sub.add_parser("report")
    r.add_argument("--md")
    d = sub.add_parser("disc")
    d.add_argument("iso", nargs="+")
    d.add_argument("--write", action="store_true")
    m = sub.add_parser("model")
    m.add_argument("src")
    m.add_argument("name")
    m.add_argument("--recipe")
    m.add_argument("--md")
    k = sub.add_parser("pack")
    k.add_argument("dir")
    k.add_argument("--strict", action="store_true")
    k.add_argument("--list", action="store_true", help="every animation of Mario's and what plays it")
    c = sub.add_parser("cnames")
    c.add_argument("--write", action="store_true")
    pn = sub.add_parser("pnames")
    pn.add_argument("--write", action="store_true")
    s = sub.add_parser("spm", help="Super Paper Mario's Pixls: the alias table; with DIR, a real disc's files")
    s.add_argument("dir", nargs="?")
    rk = sub.add_parser("remake", help="Remake models: Mario's animations to the remake's (remake_3d_anims.inc)")
    rk.add_argument("--root", help="the extracted remake folder (character/pera inside)")
    rk.add_argument("--list", action="store_true")
    rk.add_argument("--char", help="a character of remake_3d_chars.inc (its GameCube file: c_vivian, c_peach ...), or all")
    rk.add_argument("--guesses", action="store_true", help="name each row marked as a guess")
    rk.add_argument("--rmtab", help="rmtab.json (the remake's own GameCube->remake tables, made by rmtab.py from "
                    "the player's dump; never committed): every row must agree with it where it has the name")
    a = ap.parse_args(argv)
    return {"remake": cmd_remake, "check": cmd_check, "report": cmd_report, "disc": cmd_disc, "pack": cmd_pack,
            "cnames": cmd_cnames, "pnames": cmd_pnames, "model": cmd_model, "spm": cmd_spm}[a.cmd](a)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
