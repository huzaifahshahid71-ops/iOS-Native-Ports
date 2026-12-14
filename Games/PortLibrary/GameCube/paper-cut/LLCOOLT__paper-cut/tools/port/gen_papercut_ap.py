#!/usr/bin/env python3
"""Generate the Paper Cut Archipelago world's tables from Paper Cut's own code:

- tools/archipelago/papercut/data.json: the apworld's items, locations and
  their logic (read by tools/archipelago/papercut/*.py);
- port/archipelago/papercut_ap_data.h: the same ids for the game side
  (port/archipelago/papercut_ap.cpp).

Read from the code, never written by hand:

- the achievements (port/src/common/achievements_pc.c, kList): each one a
  location, checked once the file earns it; its kind and group say what it
  needs (a story point, a mode, a linked game);
- the modes (port/settings/settings_layout.cpp, kModes): each one an item, the
  mode shown only once the slot has it;
- the Special places (port/src/common/special_places_pc.c, kPlaces): each one an
  item (the trip offered once the slot has it) and a location (its first visit);
- the Paper Mario 64 partners (port/src/common/pm64_partner_pc.c, kBossOf),
  the Super Paper Mario Pixls (port/src/common/spm_pixls_pc.c, kPixls) and
  Luigi's partners (port/include/port/superluigi.h, PORT_SL_FRIEND_*): items,
  each one able to join only once the slot has it.

Ids are kept stable: an id is the kind's base plus the row's own index or a
hash-free running number kept in data.json's "ids" (a row once given an id
keeps it; a new row takes the next one). --check fails when the outputs
differ from what would be written.

  gen_papercut_ap.py [--check] [--apworld out/papercut.apworld]

--apworld also packs tools/archipelago/papercut as an .apworld (a zip of the
folder) for Archipelago's custom_worlds.
"""
import argparse
import json
import os
import re
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
OUT_JSON = os.path.join(ROOT, "tools", "archipelago", "papercut", "data.json")
OUT_H = os.path.join(ROOT, "port", "archipelago", "papercut_ap_data.h")

GAME = "Paper Cut"
ITEM_BASE = 0x5043_0000  # "PC"
LOCATION_BASE = 0x5043_8000
APWORLD_CONTAINER_VERSION = 7  # worlds/Files.py's container_version (Archipelago 0.6.4 to 0.7)

# item kinds (papercut_ap_data.h PCAP_*; the game side's gates: ap_native.h PORT_PCAP_*, Luigi's partners 6)
KIND_FILLER, KIND_MODE, KIND_SPECIAL, KIND_PM64, KIND_PIXL, KIND_COINS, KIND_LUIGI = range(7)
# location kinds
LOC_ACHIEVEMENT, LOC_SPECIAL = range(2)


def read(rel):
    with open(os.path.join(ROOT, rel), encoding="utf-8") as f:
        return f.read()


def strip_comments(text):
    out, i, n = [], 0, len(text)
    while i < n:
        c = text[i]
        if c == '"' or c == "'":
            j = i + 1
            while j < n and text[j] != c:
                j += 2 if text[j] == "\\" else 1
            out.append(text[i:j + 1])
            i = j + 1
        elif text.startswith("/*", i):
            j = text.find("*/", i + 2)
            out.append(" ")
            i = n if j < 0 else j + 2
        elif text.startswith("//", i):
            j = text.find("\n", i)
            i = n if j < 0 else j
        else:
            out.append(c)
            i += 1
    return "".join(out)


def block(text, start_pattern):
    """The text inside the braces of the initializer starting at start_pattern."""
    m = re.search(start_pattern, text)
    if not m:
        raise SystemExit("gen_papercut_ap: not found: " + start_pattern)
    i = text.index("{", m.end() - 1)
    depth, j = 0, i
    while True:
        c = text[j]
        if c == '"':
            j += 1
            while text[j] != '"':
                j += 2 if text[j] == "\\" else 1
        elif c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                return text[i + 1:j]
        j += 1


def split_top(body):
    """Split an initializer list at its top-level commas; each part stripped."""
    parts, depth, cur, i = [], 0, [], 0
    while i < len(body):
        c = body[i]
        if c == '"':
            j = i + 1
            while body[j] != '"':
                j += 2 if body[j] == "\\" else 1
            cur.append(body[i:j + 1])
            i = j + 1
            continue
        if c in "{(":
            depth += 1
        elif c in "})":
            depth -= 1
        if c == "," and depth == 0:
            parts.append("".join(cur).strip())
            cur = []
        else:
            cur.append(c)
        i += 1
    if "".join(cur).strip():
        parts.append("".join(cur).strip())
    return parts


def cstring(field):
    """A C string literal (adjacent literals joined), or None for NULL / nullptr."""
    field = field.strip()
    if field in ("NULL", "nullptr", "0"):
        return None
    lits = re.findall(r'"((?:[^"\\]|\\.)*)"', field)
    if not lits:
        return None
    return bytes("".join(lits), "utf-8").decode("unicode_escape").encode("latin-1").decode("utf-8")


def rows(body):
    return [split_top(p.strip()[1:-1]) for p in split_top(body) if p.strip().startswith("{")]


def struct_fields(src, pattern, what):
    """The member names of the struct whose body follows pattern (a regex ending at or before its "{"), in order:
    the rows are read by these names, so a member added, dropped or moved is followed, never misread."""
    m = re.search(pattern, src)
    if not m:
        raise SystemExit("gen_papercut_ap: %s: its struct is not found (%s)" % (what, pattern))
    i = src.index("{", m.start())
    j = src.index("}", i)
    if "{" in src[i + 1:j]:
        raise SystemExit("gen_papercut_ap: %s: a nested struct in its members: teach struct_fields" % what)
    names = []
    for decl in src[i + 1:j].split(";"):
        decl = decl.strip()
        if not decl:
            continue
        for part in decl.split(","):
            n = re.search(r"([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*(?::\s*\d+\s*)?$", part.strip())
            if not n:
                raise SystemExit("gen_papercut_ap: %s: cannot read the member %r" % (what, part.strip()))
            names.append(n.group(1))
    if not names:
        raise SystemExit("gen_papercut_ap: %s: its struct has no members" % what)
    return names


STRING = "string"       # a C string literal
STRING_OR_NULL = "string or NULL"
INT = "integer literal"


def check_field(what, row, name, value, want):
    """Fail loudly when a field doesn't look like what its member holds (the table drifted from this script)."""
    v = value.strip()
    ok = True
    if want == STRING:
        ok = v.startswith('"')
    elif want == STRING_OR_NULL:
        ok = v.startswith('"') or v in ("NULL", "nullptr", "0")
    elif want == INT:
        ok = re.fullmatch(r"-?(0x[0-9A-Fa-f]+|\d+)", v) is not None
    elif want.endswith("*"):  # an identifier with this prefix
        ok = v.startswith(want[:-1])
    if not ok:
        raise SystemExit("gen_papercut_ap: %s row %d: %s is %r, not a %s: the table changed; update this script"
                         % (what, row, name, v[:60], want))


def named_rows(src, struct_pattern, table_pattern, what, want):
    """The table's rows as {member: field text}, by the struct's member names. want: member -> the check_field kind
    of the members this script reads; every one must be a member, and be given in every row (C's zero fill of the
    trailing members is allowed only for members not in want)."""
    fields = struct_fields(src, struct_pattern, what)
    missing = [n for n in want if n not in fields]
    if missing:
        raise SystemExit("gen_papercut_ap: %s: no member %s in its struct (%s): the table changed; update this "
                         "script" % (what, ", ".join(missing), ", ".join(fields)))
    last_needed = max(fields.index(n) for n in want)
    out = []
    for r, f in enumerate(rows(block(src, table_pattern))):
        if any(x.startswith(".") for x in f):
            raise SystemExit("gen_papercut_ap: %s row %d: designated initializers: teach named_rows" % (what, r))
        if len(f) > len(fields):
            raise SystemExit("gen_papercut_ap: %s row %d: %d fields, the struct has %d members (%s)"
                             % (what, r, len(f), len(fields), ", ".join(fields)))
        if len(f) <= last_needed:
            raise SystemExit("gen_papercut_ap: %s row %d: %d fields, %s (member %d) is needed"
                             % (what, r, len(f), fields[last_needed], last_needed + 1))
        row = dict(zip(fields, f))
        for n, kind in want.items():
            if kind is not None:
                check_field(what, r, n, row[n], kind)
        out.append(row)
    if not out:
        raise SystemExit("gen_papercut_ap: %s: no rows" % what)
    return out


# --- the code's tables ------------------------------------------------------------------------------------------

def achievements():
    src = strip_comments(read("port/src/common/achievements_pc.c"))
    want = {"num": INT, "slug": STRING, "name": STRING, "note": STRING, "kind": "K_*", "a": None, "cat": "C_*"}
    out, nums, slugs = [], set(), set()
    for r, f in enumerate(named_rows(src, r"typedef struct Achievement\s*\{", r"static const Achievement kList\[\]\s*=",
                                     "achievements_pc.c kList", want)):
        slug = cstring(f["slug"])
        if not slug or not re.fullmatch(r"[a-z0-9_]+", slug):
            raise SystemExit("gen_papercut_ap: kList row %d: slug %r is not a lower-case name" % (r, slug))
        num = int(f["num"], 0)
        if num in nums or slug in slugs:
            raise SystemExit("gen_papercut_ap: kList row %d: num %d or slug %s used twice" % (r, num, slug))
        nums.add(num)
        slugs.add(slug)
        lab = f.get("lab")
        if lab is not None:
            check_field("achievements_pc.c kList", r, "lab", lab, STRING_OR_NULL)
        flags = f.get("flags", "0").strip()
        out.append({
            "id": slug, "num": num, "name": cstring(f["name"]), "note": cstring(f["note"]), "kind": f["kind"].strip(),
            "a": f["a"].strip(), "key": cstring(f.get("key", "NULL")), "b": f.get("b", "0").strip(),
            "cat": f["cat"].strip(), "flags": flags, "lab": cstring(lab) if lab is not None else None,
        })
    return out


def modes():
    src = strip_comments(read("port/settings/settings_layout.cpp"))
    want = {"id": STRING, "label": STRING, "lab": STRING_OR_NULL}
    return [{"id": cstring(f["id"]), "label": cstring(f["label"]), "lab": cstring(f["lab"])}
            for f in named_rows(src, r"struct Mode\s*\{", r"const Mode kModes\[\]\s*=", "settings_layout.cpp kModes",
                                want)]


def special_places():
    src = strip_comments(read("port/src/common/special_places_pc.c"))
    want = {"name": STRING, "map": STRING, "seen": "STORY_*"}
    return [{"index": i, "name": cstring(f["name"]), "map": cstring(f["map"]), "seen": f["seen"].strip()}
            for i, f in enumerate(named_rows(src, r"typedef struct\s*\{(?=[^{}]*\}\s*Place\s*;)",
                                             r"static const Place kPlaces\[\]\s*=", "special_places_pc.c kPlaces",
                                             want))]


def pm64_partners():
    # pm64.h's PM64_PARTNER_* (1..), named as the sprites' (PM64_SPR_WORLD_*) in the same order, Bow last
    src = strip_comments(read("port/include/port/pm64.h"))
    names = re.findall(r"PM64_PARTNER_([A-Z]+)\s*=\s*(\d+)", src)
    out = [{"index": int(v), "name": n.title()} for n, v in names if n not in ("COUNT", "NONE")]
    out.sort(key=lambda p: p["index"])
    if not out:
        raise SystemExit("gen_papercut_ap: no PM64_PARTNER_* in pm64.h")
    return out


def luigi_partners():
    # superluigi.h's PORT_SL_FRIEND_* (1..), named as the enum names them (BLOOEY -> Blooey), in the enum's order
    src = strip_comments(read("port/include/port/superluigi.h"))
    body = block(src, r"enum\s*\{(?=\s*PORT_SL_FRIEND_NONE)")
    names = re.findall(r"PORT_SL_FRIEND_([A-Z]+)", body)
    out = [{"index": i, "name": n.title()} for i, n in enumerate(names) if n not in ("NONE",)]
    if not out:
        raise SystemExit("gen_papercut_ap: no PORT_SL_FRIEND_* in superluigi.h")
    return out


def pixls():
    src = strip_comments(read("port/src/common/spm_pixls_pc.c"))
    return [{"index": i + 1, "name": cstring(f["name"])}
            for i, f in enumerate(named_rows(src, r"static const struct\s*\{(?=[^{}]*\}\s*kPixls)",
                                             r"kPixls\[PORT_SPM_PIXLS\]\s*=", "spm_pixls_pc.c kPixls",
                                             {"name": STRING}))]


# --- the world -------------------------------------------------------------------------------------------------

# the story's chapters by the story value an achievement's K_STORY row waits for (evt_story.h's names): the
# chapter whose end reaches it. The logic's "chapter n done" is an event of the vanilla story (no items move it).
STORY_CHAPTER = [
    ("STORY_STG1_", 0), ("STORY_STG2_", 1), ("STORY_STG3_", 2), ("STORY_STG4_", 3), ("STORY_STG5_", 4),
    ("STORY_STG6_", 5), ("STORY_STG7_", 6), ("STORY_STG8_00", 7), ("STORY_STG8_", 8), ("STORY_STG9_", 8),
]

# achievement kinds that are long collections: left out unless the slot asks for them (long_checks)
LONG_KINDS = {"K_STAR_PIECES", "K_SHINES", "K_RECIPES", "K_BADGES", "K_TATTLES", "K_TROUBLES", "K_ROOMS", "K_GOLD",
              "K_COINS", "K_PM64_DISHES", "K_PM64_FOES", "K_EMAILS", "K_STAT", "K_WORN"}
# and these, by count (hours of play for one check)
LONG_IDS = {"level_50", "level_99", "coins_10000", "coins_spent", "photo_25", "daily_7", "skips_50", "legend_rank",
            "pm64_spirits_all", "pm64_bosses_all", "pm64_rowf_all", "bros_attacks_all", "specials_all", "playas_all",
            "card_all", "card_grandmaster", "box_superstar", "pit1000_100", "pit1000_won", "rogue_encore", "gc_hall",
            "gc_sponsors", "gc_fast", "tower_fast", "mq_done"}
# earned only on another kind of file than the slot's (a randomizer file, a hardcore one, Master Quest's, a quick
# start's): never in the world
OTHER_FILE_IDS = {"rando_file", "rando_3", "rando_7", "rando_everything", "hardcore_ch1", "hardcore_game",
                  "mq_chapter", "mq_done", "quick_start_ch1"}
# an achievement earned in a mode with no Lab of its own (its counter is the mode's): the mode it needs (kModes' id)
MODE_OF_ACHIEVEMENT = [
    (r"tower_", "paper_tower"), (r"bossrush_", "boss_rush"), (r"glitz_10$", "endless_pit"),
    (r"refight_", "refights"), (r"chapter_replay$", "chapters"), (r"remix_", "remix"), (r"daily_(done|7)$",
                                                                                         "daily_seed"),
    (r"card_", "cards"), (r"cards_won$", "cards"), (r"trophy_", "trophy_room"), (r"pitcoop_", "pit_coop"),
    (r"raid_", "raid"), (r"versus_", "versus"), (r"quiz_", "quiz"), (r"bingo_", "bingo"),
]


def chapter_of_story(value):
    for prefix, ch in STORY_CHAPTER:
        if value.startswith(prefix):
            return ch
    return None


def item_types():
    """mario_pouch.h's ItemType: name -> value (the enum counted, as the compiler does)."""
    src = strip_comments(read("include/mario/mario_pouch.h"))
    body = block(src, r"typedef enum ItemType[^{]*\{")
    body = "\n".join(l for l in body.split("\n") if not l.strip().startswith("#"))
    out, value = {}, -1
    for part in split_top(body):
        if not part:
            continue
        name, _, expr = part.partition("=")
        name = name.strip()
        value = int(expr.strip(), 0) if expr.strip() else value + 1
        out[name] = value
    return out


def ap_rom(name):
    """ap_native.h's PORT_AP_ROM_* value."""
    m = re.search(name + r"\s*=\s*(0x[0-9A-Fa-f]+|\d+)", read("port/include/port/ap_native.h"))
    if not m:
        raise SystemExit("gen_papercut_ap: no %s in ap_native.h" % name)
    return int(m.group(1), 0)


def build():
    ach = achievements()
    mode_rows = modes()
    places = special_places()
    partners = pm64_partners()
    pixl_rows = pixls()
    luigi_rows = luigi_partners()

    # labs -> the mode that has it (an achievement earned in a Lab's mode needs that mode)
    mode_of_lab = {}
    for m in mode_rows:
        if m["lab"]:
            mode_of_lab.setdefault(m["lab"], m["id"])
    mode_ids = {m["id"] for m in mode_rows}

    items = []
    types = item_types()

    def item(kind, index, name, cls, group, tag):
        rom = types[tag] if kind == KIND_FILLER else ap_rom("PORT_AP_ROM_TEN_COINS") if kind == KIND_COINS else 0
        items.append({"kind": kind, "index": index, "name": name, "classification": cls, "group": group,
                      "tag": tag, "rom": rom})

    for m in mode_rows:
        item(KIND_MODE, mode_rows.index(m), "Mode: " + m["label"], "progression", "Modes", m["id"])
    for p in places:
        if p["map"] == "dig_00":
            continue  # (special_places_pc.c's listed(): no disc can play it)
        item(KIND_SPECIAL, p["index"], "Special place: " + p["name"], "progression", "Special places",
             str(p["index"]))
    for p in partners:
        item(KIND_PM64, p["index"], "PM64 partner: " + p["name"], "useful", "Paper Mario 64 partners",
             str(p["index"]))
    for p in pixl_rows:
        item(KIND_PIXL, p["index"], "Pixl: " + p["name"], "useful", "Pixls", str(p["index"]))
    for p in luigi_rows:
        item(KIND_LUIGI, p["index"], "Luigi's partner: " + p["name"], "useful", "Luigi's partners", str(p["index"]))
    # filler: the game's own items (mario_pouch.h's ItemType names), given through the pouch
    for name, ty in [("Mushroom", "ITEM_MUSHROOM"), ("Super Shroom", "ITEM_SUPER_SHROOM"),
                     ("Honey Syrup", "ITEM_HONEY_SYRUP"), ("Maple Syrup", "ITEM_MAPLE_SYRUP"),
                     ("Fire Flower", "ITEM_FIRE_FLOWER"), ("Thunder Rage", "ITEM_THUNDER_RAGE"),
                     ("Life Shroom", "ITEM_LIFE_SHROOM"), ("Star Piece", "ITEM_STAR_PIECE"),
                     ("Shine Sprite", "ITEM_SHINE_SPRITE")]:
        item(KIND_FILLER, 0, name, "filler", "Filler", ty)
    item(KIND_COINS, 10, "10 Coins", "filler", "Filler", "10")

    label_of = {m["id"]: m["label"] for m in mode_rows}
    for pattern, mid in MODE_OF_ACHIEVEMENT:
        if mid not in label_of:
            raise SystemExit("gen_papercut_ap: MODE_OF_ACHIEVEMENT names no mode: " + mid)
    partner_of = {p["name"].lower(): p["name"] for p in partners}

    locations = []
    for i, a in enumerate(ach):
        if a["id"] in OTHER_FILE_IDS:
            continue
        flags = a["flags"]
        needs, needs_any = [], []  # all of the first; one of the second
        region = "Anywhere"
        if a["kind"] == "K_STORY":
            ch = chapter_of_story(a["a"])
            if ch is not None and ch > 0:
                region = "Chapter %d done" % ch
        mode = None
        if a["lab"] and a["lab"] in mode_of_lab:
            mode = mode_of_lab[a["lab"]]
        elif a["lab"] and a["lab"] in label_of:
            mode = a["lab"]
        for pattern, mid in MODE_OF_ACHIEVEMENT:
            if mode is None and re.match(pattern, a["id"]):
                mode = mid
        if mode is not None:
            needs.append("Mode: " + label_of[mode])
        m = re.match(r"pm64_(?:move_)?([a-z]+)$", a["id"])
        if m and m.group(1) in partner_of:
            needs.append("PM64 partner: " + partner_of[m.group(1)])
        if a["id"] == "pm64_party_all":
            needs += ["PM64 partner: " + p["name"] for p in partners]
        if a["lab"] == "spm_pixls":
            needs_any += ["Pixl: " + p["name"] for p in pixl_rows]
        locations.append({
            "kind": LOC_ACHIEVEMENT, "index": i, "tag": a["id"], "name": a["name"],
            "note": a["note"], "region": region, "needs": needs, "needs_any": needs_any, "category": a["cat"],
            "pm64": "F_PM64" in flags or a["cat"] == "C_PM64", "spm": "F_SPM" in flags,
            "secret": "F_SECRET" in flags, "multiplayer": a["cat"] == "C_MULTI",
            "long": a["kind"] in LONG_KINDS or a["id"] in LONG_IDS, "lab": a["lab"],
        })
    for p in places:
        if p["map"] == "dig_00":
            continue
        ch = chapter_of_story(p["seen"])
        locations.append({
            "kind": LOC_SPECIAL, "index": p["index"], "tag": str(p["index"]), "name": "Visit " + p["name"],
            "note": "", "region": "Chapter %d done" % ch if ch else "Anywhere",
            "needs": ["Special place: " + p["name"]], "needs_any": [], "category": "C_EXPLORE", "pm64": False, "spm": False,
            "secret": False, "multiplayer": False, "long": False, "lab": None,
        })
    return items, locations


def assign_ids(items, locations, old):
    """Stable ids: by (kind, tag), kept from the last data.json; a new row takes the next id after every id ever
    given. A row that is gone keeps its id in data.json's "retired" (never given to another row; the same row coming
    back gets it again), so a shipped id is never renumbered nor reused: ids are only ever appended."""
    retired = {}

    def go(rows, base, key):
        before = old.get(key, []) + old.get("retired", {}).get(key, [])
        known = {}
        for r in before:
            k = (r["kind"], r["tag"])
            if k in known and known[k] != r["id"]:
                raise SystemExit("gen_papercut_ap: data.json gives %s %s two ids" % (key, k))
            known[k] = r["id"]
        ids_known = list(known.values())
        if len(ids_known) != len(set(ids_known)):
            raise SystemExit("gen_papercut_ap: data.json gives one %s id to two rows" % key)
        nxt = max(set(ids_known) | {base - 1}) + 1
        for r in rows:
            k = (r["kind"], r["tag"])
            if k in known:
                r["id"] = known[k]
            else:
                r["id"] = nxt
                nxt += 1
        ids = [r["id"] for r in rows]
        if len(ids) != len(set(ids)):
            raise SystemExit("gen_papercut_ap: duplicate %s ids" % key)
        live = {(r["kind"], r["tag"]) for r in rows}
        names = {(r["kind"], r["tag"]): r.get("name", "") for r in before}
        retired[key] = [{"kind": k[0], "tag": k[1], "id": i, "name": names.get(k, "")}
                        for k, i in sorted(known.items(), key=lambda e: e[1]) if k not in live]
    go(items, ITEM_BASE, "items")
    go(locations, LOCATION_BASE, "locations")
    return retired


def write_header(items, locations):
    lines = [
        "/* GENERATED by tools/port/gen_papercut_ap.py from Paper Cut's own tables (the achievements, the modes,",
        " * the Special places, the Paper Mario 64 partners, the Pixls). Do not edit. The Paper Cut Archipelago",
        " * world's ids (tools/archipelago/papercut), for the game side (papercut_ap.cpp). */",
        "#pragma once",
        "",
        "#include <stdint.h>",
        "",

        "#define PCAP_GAME \"%s\"" % GAME,
        "enum { PCAP_FILLER = %d, PCAP_MODE = %d, PCAP_SPECIAL = %d, PCAP_PM64 = %d, PCAP_PIXL = %d, PCAP_COINS = %d, "
        "PCAP_LUIGI = %d };"
        % (KIND_FILLER, KIND_MODE, KIND_SPECIAL, KIND_PM64, KIND_PIXL, KIND_COINS, KIND_LUIGI),
        "enum { PCAP_LOC_ACHIEVEMENT = %d, PCAP_LOC_SPECIAL = %d };" % (LOC_ACHIEVEMENT, LOC_SPECIAL),
        "",
        "typedef struct PcApItem {",
        "    int64_t id;",
        "    uint8_t kind;      /* PCAP_* */",
        "    uint8_t index;     /* the mode's row, the place's, the partner's, the Pixl's; PCAP_COINS: how many */",
        "    const char* tag;   /* the mode's id (\"\" for the others) */",
        "    int rom;           /* the game's item it gives (mario_pouch.h's ItemType, ap_native.h's PORT_AP_ROM_*), 0 none */",
        "    const char* name;",
        "} PcApItem;",
        "",
        "typedef struct PcApLocation {",
        "    int64_t id;",
        "    uint8_t kind;      /* PCAP_LOC_* */",
        "    uint8_t index;     /* the place's row; achievements are found by tag */",
        "    const char* tag;   /* the achievement's id */",
        "    const char* name;",
        "} PcApLocation;",
        "",
        "static const PcApItem kPcApItems[] = {",
    ]
    for r in items:
        tag = r["tag"] if r["kind"] == KIND_MODE else ""
        rom = r["rom"]
        lines.append("    {%d, %d, %d, %s, 0x%X, %s}," % (r["id"], r["kind"], r["index"], json.dumps(tag), rom,
                                                          json.dumps(r["name"], ensure_ascii=False)))
    lines.append("};")
    lines.append("")
    lines.append("static const PcApLocation kPcApLocations[] = {")
    for r in locations:
        lines.append("    {%d, %d, %d, %s, %s}," % (r["id"], r["kind"], r["index"], json.dumps(r["tag"]),
                                                    json.dumps(r["name"], ensure_ascii=False)))
    lines.append("};")
    lines.append("")
    return "\n".join(lines)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--check", action="store_true", help="fail if an output differs instead of writing it")
    ap.add_argument("--apworld", help="also pack the world into this .apworld file")
    args = ap.parse_args()
    old = {}
    if os.path.exists(OUT_JSON):
        with open(OUT_JSON, encoding="utf-8") as f:
            old = json.load(f)
    items, locations = build()
    retired = assign_ids(items, locations, old)
    data = {"game": GAME, "generated_by": "tools/port/gen_papercut_ap.py", "items": items, "locations": locations}
    if retired["items"] or retired["locations"]:
        data["retired"] = retired
    out_json = json.dumps(data, indent=1, ensure_ascii=False) + "\n"
    out_h = write_header(items, locations)
    bad = False
    for path, text in ((OUT_JSON, out_json), (OUT_H, out_h)):
        cur = open(path, encoding="utf-8").read() if os.path.exists(path) else None
        if cur == text:
            continue
        if args.check:
            print("gen_papercut_ap: %s is out of date" % os.path.relpath(path, ROOT))
            bad = True
        else:
            os.makedirs(os.path.dirname(path), exist_ok=True)
            with open(path, "w", encoding="utf-8", newline="\n") as f:
                f.write(text)
    if bad:
        return 1
    if args.apworld:
        import zipfile
        world = os.path.dirname(OUT_JSON)
        with zipfile.ZipFile(args.apworld, "w", zipfile.ZIP_DEFLATED) as z:
            for base, dirs, files in os.walk(world):
                dirs[:] = sorted(d for d in dirs if d != "__pycache__")
                for name in sorted(files):
                    full = os.path.join(base, name)
                    arc = os.path.join("papercut", os.path.relpath(full, world)).replace(os.sep, "/")
                    if arc == "papercut/archipelago.json":
                        # the packed manifest (worlds/Files.py's APWorldContainer, Archipelago 0.6.4 on): the
                        # container's version and the oldest container version that reads it, both 7; without
                        # them Archipelago warns that the apworld stops working in 0.7.0 and shows it as v0.0.0
                        with open(full, encoding="utf-8") as f:
                            manifest = json.load(f)
                        for k in ("game", "world_version", "minimum_ap_version"):
                            if k not in manifest:
                                raise SystemExit("gen_papercut_ap: archipelago.json has no " + k)
                        manifest["version"] = APWORLD_CONTAINER_VERSION
                        manifest["compatible_version"] = APWORLD_CONTAINER_VERSION
                        z.writestr(arc, json.dumps(manifest, indent=4) + "\n")
                    else:
                        z.write(full, arc)
        print("gen_papercut_ap: packed " + args.apworld)
    print("gen_papercut_ap: %d items, %d locations" % (len(items), len(locations)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
