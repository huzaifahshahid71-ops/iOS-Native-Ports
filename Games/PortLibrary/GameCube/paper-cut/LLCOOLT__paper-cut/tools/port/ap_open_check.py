#!/usr/bin/env python3
"""Archipelago's chapters in any order, checked: the TTYD apworld's logic regions against the game's real
ways in (docs/ARCHIPELAGO.md, "Chapters in any order"; port/include/port/open_world.h, portOpenApFile).

The built-in client plays a server's seed as an open world of Paper Cut's own (port/src/common/open_world_pc.c):
each chapter's story runs on its own, so a chapter opens by what its way in needs. The apworld's logic
(Regions.py's connections, StateLogic.py's rules) says what each way in needs in its world. For every one of
its connections, with every set of items that is just enough for it (each minimal set, found by tracing the
rule's own questions), the game's ways in must lead there too. A connection the apworld opens and the game
doesn't is a seed that can't be finished: the check fails on it.

The game's ways in are Paper Cut's open world's own (port/archipelago/pc_world.h's pcWorld() edges, written from
the decomp's map scripts), changed where an Archipelago file plays otherwise (AP_CONSTS, AP_EDGES, AP_EXTRA
below: each says what in the code makes it so). Every option that changes the world's shape is checked:
Blue Pipe Warp, Open West Side, Palace Skip, the goal (the Shadow Queen or Crystal Stars), the palace's and the
goal's stars and Star Shuffle.

Then every place (location) the game gives in an order of its own (pc_world.h's places: a chapter's scenes) or by
a scene the client checks (ttyd_ap.cpp's kScenePlaces): with every minimal set of items its apworld region and
rule (json/rules.json) need, the game must give it; and the one-way trips need their way back held (Fast travel).

  python3 tools/port/ap_open_check.py [--apworld ../ArchipelagoTTYD] [-v]
  python3 tools/port/ap_open_check.py --scenarios     also writes the test pass's scenarios (group ap_open):
      each chapter's way in on a stand-in server's seed (tools/port/ap_standin_server.py) that gives exactly
      the apworld's smallest set of items for it, chapters done out of order, and one per option

The apworld (github.com/jamesbrq/ArchipelagoTTYD) is MIT-licensed; its logic modules are run here with
stand-ins for Archipelago's own (BaseClasses, the option classes): nothing else of Archipelago is needed.
"""
import argparse
import ast
import itertools
import json
import os
import re
import sys
import types

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
PC_WORLD = os.path.join(ROOT, "port", "archipelago", "pc_world.h")
OUT = os.path.join(ROOT, "tests", "port", "testpass")

# --- the apworld's logic, run with stand-ins ---------------------------------------------------------------


def literal_tables(path, names):
    """module-level literal assignments of a source file, by name (not run)"""
    tree = ast.parse(open(path, encoding="utf-8").read())
    out = {}
    for node in tree.body:
        if isinstance(node, ast.Assign):
            for t in node.targets:
                if isinstance(t, ast.Name) and t.id in names:
                    out[t.id] = ast.literal_eval(node.value)
    return out


def class_options(path, cls):
    """a Choice class's option_* values (Options.py), not run"""
    tree = ast.parse(open(path, encoding="utf-8").read())
    for node in tree.body:
        if isinstance(node, ast.ClassDef) and node.name == cls:
            return {t.targets[0].id: ast.literal_eval(t.value) for t in node.body
                    if isinstance(t, ast.Assign) and isinstance(t.targets[0], ast.Name)
                    and t.targets[0].id.startswith("option_")}
    raise SystemExit(f"{path}: no class {cls}")


def load_apworld(apworld):
    """the apworld's StateLogic and Regions modules, run in a package of stand-ins"""
    pkg = types.ModuleType("apw")
    pkg.__path__ = []
    pkg.get_locations_by_tags = lambda tags: []
    data = types.ModuleType("apw.Data")
    data.star_locations = literal_tables(os.path.join(apworld, "Data.py"), {"star_locations"})["star_locations"]
    options = types.ModuleType("apw.Options")
    options.StarShuffle = type("StarShuffle", (), class_options(os.path.join(apworld, "Options.py"), "StarShuffle"))
    locations = types.ModuleType("apw.Locations")
    locations.TTYDLocation = type("TTYDLocation", (), {})
    locations.LocationData = type("LocationData", (), {})
    locations.shadow_queen = []
    base = types.ModuleType("BaseClasses")
    base.Region = type("Region", (), {})
    saved = {k: sys.modules.get(k) for k in ("apw", "apw.Data", "apw.Options", "apw.Locations", "BaseClasses")}
    sys.modules.update({"apw": pkg, "apw.Data": data, "apw.Options": options, "apw.Locations": locations,
                        "BaseClasses": base})
    try:
        mods = {}
        for name in ("StateLogic", "Regions"):
            m = types.ModuleType("apw." + name)
            m.__package__ = "apw"
            m.__file__ = os.path.join(apworld, name + ".py")
            sys.modules["apw." + name] = m
            setattr(pkg, name, m)
            exec(compile(open(m.__file__, encoding="utf-8").read(), m.__file__, "exec"), m.__dict__)
            mods[name] = m
        return mods["StateLogic"], mods["Regions"], options.StarShuffle
    finally:
        for k, v in saved.items():
            if v is None:
                sys.modules.pop(k, None)
            else:
                sys.modules[k] = v


class Opt:
    def __init__(self, value):
        self.value = value

    def __bool__(self):
        return bool(self.value)


class World:
    """the options Regions.get_region_connections_dict reads"""

    def __init__(self, o):
        self.player = 1
        self.options = types.SimpleNamespace(**{k: Opt(v) for k, v in o.items()})


def apworld_edges(regions, o):
    """Regions.py's connections for these options, as connect_regions makes them (__init__.generate_early's
    excluded regions: the palace with the palace skip, the Shadow Queen unless she's the goal)"""
    excluded = {"Tattlesanity"}  # (not a place: the tattles' own)
    if o["palace_skip"]:
        excluded |= {"Palace of Shadow", "Palace of Shadow (Post-Riddle Tower)"}
    if o["goal"] != 1:
        excluded.add("Shadow Queen")
    out = []
    for (a, b), rule in regions.get_region_connections_dict(World(o)).items():
        if a in excluded or b in excluded:
            continue
        if (a, b) == ("Rogueport", "Shadow Queen") and not o["palace_skip"]:
            continue
        if (a, b) == ("Menu", "Rogueport (Westside)") and not o["open_westside"]:
            continue
        out.append((a, b, rule if rule is not None else (lambda state: True)))
    return out


class State:
    """a CollectionState stand-in: what's held, and the questions a rule asked that came out no"""

    def __init__(self, have):
        self.have = have
        self.asked = []

    def has(self, item, player=None, count=1):
        item = "stars" if item == "required_stars" else item  # (the required chapters' stars are stars)
        ok = self.have.get(item, 0) >= count
        if not ok:
            self.asked.append((item, count))
        return ok

    def can_reach(self, name, kind="Location", player=None):
        key = ("region:" if kind == "Region" else "loc:") + name
        ok = self.have.get(key, 0) >= 1
        if not ok:
            self.asked.append((key, 1))
        return ok


def minimal_sets(rule, cap=14):
    """every minimal set of items a monotone rule holds with ({item: count}): from nothing, each set the rule
    says no to grows by each thing it asked for and didn't get (a set it says yes to differs from it there)"""
    found, seen, todo = [], set(), [{}]
    while todo:
        have = todo.pop()
        key = tuple(sorted(have.items()))
        if key in seen or any(all(have.get(i, 0) >= c for i, c in f.items()) for f in found):
            continue
        seen.add(key)
        s = State(have)
        if rule(s):
            found.append(have)
            continue
        if sum(have.values()) >= cap:
            continue
        for item, count in set(s.asked):
            if have.get(item, 0) < count:
                todo.append(dict(have, **{item: count}))
    return [f for f in found if not any(g is not f and all(f.get(i, 0) >= c for i, c in g.items()) for g in found)]


# --- the game's ways in: pc_world.h, parsed ------------------------------------------------------------------

TOKEN = re.compile(r'"(?:\\.|[^"\\])*"|[A-Za-z_][A-Za-z0-9_:]*|-?\d+|[{}(),;=*]')


def tokens(text):
    text = re.sub(r"/\*.*?\*/", " ", text, flags=re.S)
    text = re.sub(r"//[^\n]*", " ", text)
    return TOKEN.findall(text)


class Parser:
    """pc_world.h's rule language: pcAll/pcAny({...}), pcHas("item"[, n]), pcReach(place), pcRegion("r"),
    pcGoal(), pcTrue(), pcNever(), named constants, initializer lists"""

    def __init__(self, toks, consts):
        self.t, self.i, self.consts = toks, 0, consts

    def peek(self):
        return self.t[self.i] if self.i < len(self.t) else None

    def take(self, want=None):
        tok = self.t[self.i]
        if want is not None and tok != want:
            raise SyntaxError(f"pc_world.h: {want!r} expected, {tok!r} found")
        self.i += 1
        return tok

    def value(self):
        tok = self.take()
        if tok == "{":
            items = []
            while self.peek() != "}":
                items.append(self.value())
                if self.peek() == ",":
                    self.take()
            self.take("}")
            return items
        if tok.startswith('"'):
            return bytes(tok[1:-1], "utf-8").decode("unicode_escape")
        if re.fullmatch(r"-?\d+", tok):
            return int(tok)
        if self.peek() == "(":
            self.take("(")
            args = []
            while self.peek() != ")":
                args.append(self.value())
                if self.peek() == ",":
                    self.take()
            self.take(")")
            return self.call(tok, args)
        if tok in ("nullptr", "true", "false"):
            return {"nullptr": None, "true": True, "false": False}[tok]
        if tok in self.consts:
            return self.consts[tok]
        return ("const", tok)

    @staticmethod
    def call(name, args):
        if name == "pcTrue":
            return ("all", [])
        if name == "pcNever":
            return ("any", [])
        if name == "pcHas":
            return ("has", args[0], args[1] if len(args) > 1 else 1)
        if name == "pcReach":
            return ("reach", args[0])
        if name == "pcRegion":
            return ("region", args[0])
        if name == "pcGoal":
            return ("goal",)
        if name in ("pcAll", "pcAny"):
            return ("all" if name == "pcAll" else "any", args[0])
        raise SyntaxError(f"pc_world.h: unknown {name}()")


def parse_rule(text, consts):
    return Parser(tokens(text), consts).value()


def pc_world_edges(consts_over):
    """pcWorld()'s ways between regions, its named constants replaced by consts_over's where given"""
    src = open(PC_WORLD, encoding="utf-8").read()
    body = src[src.index("inline const PcWorld& pcWorld()"):src.index("inline const char* const* pcGateRegions()")]
    consts = {}
    for m in re.finditer(r"static const (?:PcRule|char\* const) (k\w+) = (.*?);", body, re.S):
        consts[m.group(1)] = consts_over[m.group(1)] if m.group(1) in consts_over else parse_rule(m.group(2), consts)
    init = body[body.index("static const PcWorld w = ") + len("static const PcWorld w = "):]
    world = Parser(tokens(init), consts).value()
    return [(e[0], e[1], e[2]) for e in world[4]]


# What an Archipelago file plays otherwise than Paper Cut's open world (open_world.h, portOpenApFile), each
# with the code that makes it so.
AP_CONSTS = {
    # gor_01's west gate: the Contact Lens in hand is Zess T.'s, delivered (open_world_pc.c apWays,
    # GSWF_GOR01_LENS_DELIVERED); Paper Cut's own world has the lens come once a chapter is done
    "kLens": ('pcHas("Contact Lens")', "open_world_pc.c apWays: the lens in hand, Zess T. stands aside"),
    # the train reaches Riverside once Zip Toad is caught: the night's scenes each ask for the item they
    # name (rsh_*'s item_tbl), so their items, not their places
    "kZipToad": ('pcAll({pcHas("Autograph"), pcHas("Vivian"), pcHas("Ragged Diary"), pcHas("Blanket"), '
                 'pcHas("Vital Paper")})', "rsh_*: each scene of the night asks for the item it names"),
}
AP_EDGES = {
    ("Petal Meadows (Left)", "Hooktail's Castle"): (
        'pcAll({pcHas("Sun Stone"), pcHas("Moon Stone"), pcAny({pcHas("Koops"), pcHas("Bobbery")})})',
        "open_world_pc.c apWays: the stones in hand show their sockets (GSWF_HEI_*_STONE_TAKEN)"),
    ("Boggly Woods", "Great Tree"): (
        'pcHas("Flurrie")',
        "mri_00: the clouds over the tree's door wait for Flurrie's gust up to story 87 (open_bigtree)"),
    ("Keelhaul Key", "Pirate's Grotto"): (
        'pcAll({pcHas("Yoshi"), pcHas("Bobbery"), pcHas("Skull Gem"), pcHas("Progressive Boots")})',
        "open_world_pc.c apWays: Bobbery and the Skull Gem in hand take the story to Skull Rock (241)"),
    ("Excess Express", "Riverside Station"): (
        'kZipToad', "rsh_02.c evt_toron_catch2: no Briefcase in hand, no hand-over"),
    ("Fahr Outpost", "X-Naut Fortress"): (
        'pcHas("Goldbob Guide")',
        "open_world_pc.c apWays: General White awake at the hunt, the Goldbob Guide in hand the go-ahead"),
    # the door with the slot's stars (portOpenApStamp: PORT_OPEN_GOAL); Rogueport's story stays at the
    # prologue's end (catchUpDue), so no stretch has to be played on the way (the paper gap, the west sewers)
    ("Rogueport Sewers", "Palace of Shadow"): (
        'pcAll({pcGoal(), pcAny({pcHas("Plane Mode"), pcHas("Progressive Hammer"), pcAll({pcHas("Flurrie"), '
        'pcAny({pcHas("Bobbery"), kTube, pcAll({kLens, pcHas("Paper Mode")})})})})})',
        "open_world_pc.c doorIsChapter8 and catchUpDue; tik_00.c evt_door_stg7_open (#65)"),
}
# ways an Archipelago file has besides (options: the slot's, o)
AP_EXTRA = [
    ("Menu", "Rogueport (Westside)", lambda o: o["open_westside"], "pcTrue()",
     "ttyd_ap.cpp applyRules: Open West Side, Zess T. stands aside from the start"),
    ("Rogueport Sewers", "Shadow Queen", lambda o: o["palace_skip"],
     'pcAll({pcGoal(), pcAny({pcHas("Plane Mode"), pcHas("Progressive Hammer"), pcAll({pcHas("Flurrie"), '
     'pcAny({pcHas("Bobbery"), kTube, pcAll({kLens, pcHas("Paper Mode")})})})})})',
     "ap_native_game_pc.c portApNativeMapChange: the palace skip, from the door (or its title card) to las_28"),
    # the blue pipes, the game's own whatever the option: tik_16's (a Lv1 block, the Super Hammer; its
    # tornado switches, a spin jump) to Petalburg and the Great Tree's gate, tik_17's (a Lv2 block) to
    # Keelhaul Key's jungle (apWays: landing as the ship does) and Poshley Heights
    ("Rogueport Sewers", "Petal Meadows (Right)", lambda o: True,
     'pcAll({pcHas("Progressive Hammer"), pcHas("Progressive Boots")})', "tik_16: the pipe to nok_01"),
    ("Rogueport Sewers", "Boggly Woods", lambda o: True,
     'pcAll({pcHas("Progressive Hammer"), pcHas("Progressive Boots")})', "tik_16: the pipe to mri_00"),
    ("Rogueport Sewers", "Keelhaul Key", lambda o: True,
     'pcAll({pcHas("Progressive Hammer", 2), pcHas("Progressive Boots")})',
     "tik_17: the pipe to muj_02 (open_world_pc.c apWays: landed by the sewers' pipe)"),
    # the Pit of 100 Trials: its way in isn't modelled from the game here: the apworld's, unchecked
    ("Rogueport Sewers", "Pit of 100 Trials", lambda o: True, 'pcAll({pcHas("Paper Mode"), pcHas("Plane Mode")})',
     "UNCHECKED: the apworld's own rule (the pit's way in isn't modelled from the game)"),
    ("Rogueport Sewers Westside Ground", "Pit of 100 Trials", lambda o: True,
     'pcAll({pcHas("Flurrie"), pcAny({pcAll({pcHas("Contact Lens"), pcHas("Paper Mode")}), pcHas("Bobbery"), '
     'kTube, pcHas("Progressive Hammer", 2)})})',
     "UNCHECKED: the apworld's own rule (the pit's way in isn't modelled from the game)"),
]


def pc_consts():
    """pcWorld()'s named constants (kTube, the places...), as pc_world.h has them"""
    src = open(PC_WORLD, encoding="utf-8").read()
    body = src[src.index("inline const PcWorld& pcWorld()"):src.index("static const PcWorld w = ")]
    consts = {}
    for m in re.finditer(r"static const (?:PcRule|char\* const) (k\w+) = (.*?);", body, re.S):
        consts[m.group(1)] = parse_rule(m.group(2), consts)
    return consts


def game_edges(o):
    """an Archipelago file's ways: pcWorld()'s, with AP_CONSTS and AP_EDGES in their places, and AP_EXTRA's"""
    consts = pc_consts()
    over = {name: parse_rule(text, consts) for name, (text, _why) in AP_CONSTS.items()}
    consts.update(over)
    edges = []
    for a, b, rule in pc_world_edges(over):
        if (a, b) in AP_EDGES:
            rule = parse_rule(AP_EDGES[(a, b)][0], consts)
        edges.append((a, b, rule))
    for a, b, when, text, _why in AP_EXTRA:
        if when(o):
            edges.append((a, b, parse_rule(text, consts)))
    return edges


def holds(rule, have, reached, door):
    op = rule[0]
    if op == "has":
        return have.get(rule[1], 0) >= rule[2]
    if op == "all":
        return all(holds(r, have, reached, door) for r in rule[1])
    if op == "any":
        return any(holds(r, have, reached, door) for r in rule[1])
    if op == "region":
        return rule[1] in reached or have.get("region:" + rule[1], 0) > 0
    if op == "reach":
        return have.get("loc:" + rule[1], 0) > 0
    if op == "goal":
        return have.get("stars", 0) >= door
    raise ValueError(rule)


def game_reaches(edges, start, have, door):
    reached = set(start) | {k[len("region:"):] for k in have if k.startswith("region:")}
    changed = True
    while changed:
        changed = False
        for a, b, rule in edges:
            if a in reached and b not in reached and holds(rule, have, reached, door):
                reached.add(b)
                changed = True
    return reached


def door_stars(o):
    goal = max(1, min(7, o["goal_stars"]))
    palace = max(1, min(7, o["palace_stars"]))
    return goal if o["palace_skip"] else min(palace, goal)


OPTION_SPACE = {
    "blue_pipe_toggle": [0, 1],
    "open_westside": [0, 1],
    "palace_skip": [0, 1],
    "goal": [1, 2],
    "stars": [(7, 7), (2, 4)],  # (palace_stars, goal_stars)
    "star_shuffle": [1, 3],
}


def option_sets():
    keys = list(OPTION_SPACE)
    for values in itertools.product(*(OPTION_SPACE[k] for k in keys)):
        o = dict(zip(keys, values))
        o["palace_stars"], o["goal_stars"] = o.pop("stars")
        yield o


def check(regions, verbose):
    bad, looked, sets_seen = [], 0, 0
    for o in option_sets():
        edges = game_edges(o)
        door = door_stars(o)
        for a, b, rule in apworld_edges(regions, o):
            looked += 1
            for m in minimal_sets(rule):
                sets_seen += 1
                if b not in game_reaches(edges, {"Menu", a}, m, door):
                    what = ", ".join(f"{k} x{v}" if v > 1 else k for k, v in sorted(m.items())) or "nothing"
                    bad.append(f"{a} -> {b} with {what} ({options_text(o)}): the apworld goes there, the game doesn't")
        if verbose:
            print(f"  {options_text(o)}: {len(edges)} ways in the game")
    return bad, looked, sets_seen


def options_text(o):
    return (f"blue pipes {o['blue_pipe_toggle']}, open west side {o['open_westside']}, palace skip "
            f"{o['palace_skip']}, goal {'Shadow Queen' if o['goal'] == 1 else 'stars'}, palace/goal stars "
            f"{o['palace_stars']}/{o['goal_stars']}, star shuffle {o['star_shuffle']}")



# --- the places: every location of the apworld's, by its own rule ------------------------------------------
#
# A region reached is not yet every place in it: a chapter's story gives some of its places only in its own order
# (Bobbery's rescue after Flavio's cola, the Skull Gem after Bobbery: pc_world.h's places, written from the
# decomp's scripts), where the apworld asks only for its own rule (json/rules.json). An Archipelago file gives
# those places by the apworld's rule instead (ttyd_ap.cpp's kScenePlaces: checked and given in their rooms once
# the rule holds), and a one-way trip has its way back (Fast travel, held on for the session: ttyd_ap.cpp's
# applyRules). For every location, with every minimal set of items its region and rule need, the game must give it.

APWORLD_REGION_TAGS = {
    "rogueport": "Rogueport", "rogueport_westside": "Rogueport (Westside)", "sewers": "Rogueport Sewers",
    "sewers_westside": "Rogueport Sewers Westside", "sewers_westside_ground": "Rogueport Sewers Westside Ground",
    "petal_left": "Petal Meadows (Left)", "petal_right": "Petal Meadows (Right)",
    "hooktails_castle": "Hooktail's Castle", "boggly_woods": "Boggly Woods", "great_tree": "Great Tree",
    "glitzville": "Glitzville", "twilight_town": "Twilight Town", "twilight_trail": "Twilight Trail",
    "creepy_steeple": "Creepy Steeple", "keelhaul_key": "Keelhaul Key", "pirates_grotto": "Pirate's Grotto",
    "excess_express": "Excess Express", "riverside": "Riverside Station", "poshley_heights": "Poshley Heights",
    "fahr_outpost": "Fahr Outpost", "xnaut_fortress": "X-Naut Fortress", "palace": "Palace of Shadow",
    "riddle_tower": "Palace of Shadow (Post-Riddle Tower)", "pit": "Pit of 100 Trials",
}  # (Regions.py's get_regions_dict, by tag)
TTYD_AP = os.path.join(ROOT, "port", "archipelago", "ttyd_ap.cpp")


def apworld_places(apworld):
    """{location: region} from the apworld's json/locations.json tags (Regions.get_regions_dict's order: a
    location's first tag that names a region)"""
    out = {}
    for loc in json.load(open(os.path.join(apworld, "json", "locations.json"), encoding="utf-8")):
        for tag in loc.get("tags", []):
            if tag in APWORLD_REGION_TAGS:
                out.setdefault(loc["name"], APWORLD_REGION_TAGS[tag])
    return out


def apworld_rule(req, state_logic):
    """json/rules.json's rule as a function of a State (Rules.py's _build_single_lambda's meaning)"""
    if "or" in req:
        kids = [apworld_rule(r, state_logic) for r in req["or"]]
        return lambda s: any(k(s) for k in kids)
    if "and" in req:
        kids = [apworld_rule(r, state_logic) for r in req["and"]]
        return lambda s: all(k(s) for k in kids)
    if "has" in req:
        h = req["has"]
        item, count = (h.get("item", ""), h.get("count", 1)) if isinstance(h, dict) else (str(h), req.get("count", 1))
        return lambda s: s.has(item, 1, count)
    if "function" in req:
        fn = req["function"]
        name, count = (fn.get("name", ""), fn.get("count")) if isinstance(fn, dict) else (fn, None)
        f = getattr(state_logic, name)
        return (lambda s: f(s, 1, int(count))) if count is not None else (lambda s: f(s, 1))
    if "can_reach" in req:
        where = req["can_reach"]
        return lambda s: s.can_reach(where, "Location", 1)
    return lambda s: False


def pc_places():
    """pcWorld()'s place rules ({location: rule}), with AP_CONSTS in their places"""
    consts = pc_consts()
    consts.update({name: parse_rule(text, consts) for name, (text, _why) in AP_CONSTS.items()})
    src = open(PC_WORLD, encoding="utf-8").read()
    body = src[src.index("inline const PcWorld& pcWorld()"):src.index("inline const char* const* pcGateRegions()")]
    init = body[body.index("static const PcWorld w = ") + len("static const PcWorld w = "):]
    world = Parser(tokens(init), consts).value()
    return {p[0]: p[1] for p in world[5]}


def ap_scene_places():
    """ttyd_ap.cpp's kScenePlaces: {location: (rooms, chapter, after)}"""
    src = open(TTYD_AP, encoding="utf-8").read()
    body = src[src.index("const ScenePlace kScenePlaces[] = {"):]
    body = body[:body.index("};")]
    body = re.sub(r"//[^\n]*", "", body)
    return {m.group(1).replace('\\"', '"'): (m.group(2), int(m.group(3)), int(m.group(4)))
            for m in re.finditer(r'\{"((?:\\.|[^"\\])*)",\s*"([^"]*)",\s*(\d+),\s*(\d+)\}', body)}


def check_places(state_logic, regions, apworld, verbose):
    """every location's minimal sets (its region reached, its rule): the game gives it with each"""
    where = apworld_places(apworld)
    rules_json = json.load(open(os.path.join(apworld, "json", "rules.json"), encoding="utf-8"))
    rules = {name: apworld_rule(r, state_logic) for name, r in rules_json.items()}
    extra = pc_places()
    scenes = ap_scene_places()
    o = dict(DEFAULT)
    edges = game_edges(o)
    door = door_stars(o)
    bad, looked, sets_seen = [], 0, 0

    def ap_rule(name):
        rule = rules.get(name, lambda s: True)
        region = where[name]
        return lambda s: s.can_reach(region, "Region") and rule(s)

    def game_gives(name, have, depth=0):
        """the game gives the place with these: its region reached, the apworld's rule, and the game's own
        order (pc_world.h's place rule) unless the Archipelago file gives it by the apworld's rule"""
        if depth > 12 or name not in where:
            return False
        if where[name] not in game_reaches(edges, {"Menu"}, have, door):
            return False
        s = State(have)
        if not rules.get(name, lambda st: True)(s):
            return False
        if name in scenes and scenes[name][1] == 0:
            return True  # (ttyd_ap.cpp apScenePlaces: in its rooms, by the apworld's rule)
        if name in scenes:
            return False  # (a chapter's story value besides: not the apworld's rule alone)
        if name in extra:
            return game_holds(extra[name], have, depth)
        return True

    def game_holds(rule, have, depth):
        op = rule[0]
        if op == "reach":
            return have.get("loc:" + rule[1], 0) > 0 or game_gives(rule[1], have, depth + 1)
        if op == "all":
            return all(game_holds(r, have, depth) for r in rule[1])
        if op == "any":
            return any(game_holds(r, have, depth) for r in rule[1])
        if op == "region":
            return rule[1] in game_reaches(edges, {"Menu"}, have, door) or have.get("region:" + rule[1], 0) > 0
        return holds(rule, have, set(), door)

    for name in sorted(where):
        if name not in extra and name not in scenes:
            continue  # (the game's place is its region's and the apworld's rule: the regions' check)
        looked += 1
        for m in minimal_sets(ap_rule(name)):
            sets_seen += 1
            if not game_gives(name, m):
                what = ", ".join(f"{k} x{v}" if v > 1 else k for k, v in sorted(m.items())) or "nothing"
                bad.append(f"{name} with {what}: the apworld gives it, the game doesn't")
    # the one-way trips (pc_world.h's trips): the apworld comes back from every region freely; an Archipelago
    # file's way back is Fast travel, held on for it (ttyd_ap.cpp applyRules)
    src = open(TTYD_AP, encoding="utf-8").read()
    if 'portOpenApFile() || optionOr("fast_travel"' not in src:
        bad.append("the one-way trips (Flavio's ship, the train's first ride, the cannon): no way back held for an "
                   "Archipelago file (ttyd_ap.cpp applyRules' Fast travel)")
    if verbose:
        print(f"  places: {len(extra)} of the game's own order, {len(scenes)} given by the apworld's rule")
    return bad, looked, sets_seen


# --- the scenarios ----------------------------------------------------------------------------------------

# each chapter's first region (pc_world.h's ways) and the apworld's smallest set of items to get there
CHAPTER_REGIONS = {1: "Petal Meadows (Left)", 2: "Boggly Woods", 3: "Glitzville", 4: "Twilight Town",
                   5: "Keelhaul Key", 6: "Excess Express", 7: "Fahr Outpost", 8: "Palace of Shadow"}
STAR_IDS = {1: 77772044, 2: 77772055, 3: 77772075, 4: 77772158, 5: 77772160, 6: 77772070, 7: 77772039}
DONE = {1: 63, 2: 119, 3: 172, 4: 219, 5: 268, 6: 346, 7: 377}  # open_world_pc.c's kChapterDone
SEED = "APWAYS"
DEFAULT = {"blue_pipe_toggle": 1, "open_westside": 0, "palace_skip": 0, "goal": 1, "palace_stars": 7,
           "goal_stars": 7, "star_shuffle": 1}


def region_sets(regions, o, target):
    """small sets of items that reach a region from the start in the apworld: along its connections, each
    region's smallest so far joined with each way's own minimal sets (each checked by the apworld's own reach)"""
    edges = [(a, b, minimal_sets(rule)) for a, b, rule in apworld_edges(regions, o)]
    best, tried = {"Menu": [{}]}, set()  # (tried: a set dropped once is never taken again)
    changed = True
    while changed:
        changed = False
        for a, b, sets in edges:
            for base in best.get(a, []):
                for m in sets:
                    u = dict(base)
                    for k, v in m.items():
                        u[k] = max(u.get(k, 0), v)
                    if any(k.startswith(("region:", "loc:")) for k in u):
                        continue
                    key = (b, tuple(sorted(u.items())))
                    have = best.setdefault(b, [])
                    if key in tried or any(all(u.get(i, 0) >= c for i, c in h.items()) for h in have):
                        continue
                    tried.add(key)
                    have[:] = [h for h in have if not all(h.get(i, 0) >= c for i, c in u.items())] + [u]
                    have.sort(key=lambda h: sum(h.values()))
                    del have[4:]
                    changed = True

    def reach(have):
        state, reached = State(have), {"Menu"}
        grew = True
        while grew:
            grew = False
            for a, b, rule in apworld_edges(regions, o):
                if a in reached and b not in reached and rule(state):
                    reached.add(b)
                    grew = True
        return target in reached
    return [m for m in best.get(target, []) if reach(m)]


def item_ids(apworld):
    items = json.load(open(os.path.join(apworld, "json", "items.json"), encoding="utf-8"))
    return {i["item_name"]: i["id"] for i in items}


def ids_of(m, ids, stars_order):
    out = []
    for name, n in sorted(m.items()):
        if name == "stars":
            out += [STAR_IDS[c] for c in stars_order[:n]]
        else:
            out += [ids[name]] * n
    return out


def standin(port, items, slot_data, missing="", placements=""):
    args = ["--spawn", "--port", "{aport}", "--slot", "Mario", "--seconds", "600", "--items",
            ",".join(str(i) for i in items), "--slot-data", json.dumps(slot_data, separators=(",", ":"))]
    if missing:
        args += ["--missing", missing]
    if placements:
        args += ["--placements", placements]
    return [{"script": "tools/port/ap_standin_server.py", "args": args, "dest": "ap_server.jsonl"}]


def base_env(port, story=21, extra=None):
    env = {
        "TTYD_STORY": str(story),
        "TTYD_PARTY": "1",
        "TTYD_NO_MODS": "1",
        "TTYD_AP_SERVER": "ws://127.0.0.1:{aport}",  # (testpass.py fills {aport}: a free port found when the row runs)
        "TTYD_AP_SLOT": "Mario",
        "TTYD_AP_SOCKET": "mbedtls",
        "TTYD_OPEN_SEED": SEED,
        "TTYD_OPEN_AP": "1",
        "TTYD_AUTO_TEXT": "1",
        "TTYD_GOD": "1",
        "TTYD_EXIT_FRAMES": 24000,
    }
    env.update(extra or {})
    return env


def scenario(desc, port, env, items, slot_data, inp, must, file_must=None, missing="", placements=""):
    s = {
        "desc": desc + " (tools/port/ap_open_check.py)",
        "groups": ["archipelago", "ap_open"],
        "versions": ["us"],
        "backend": "offscreen",
        "new": True,
        "user_gen": standin(port, items, slot_data, missing, placements),
        "env": env,
        "input": inp,
        "log_must": ["\\[open\\] archipelago file: seed '" + SEED + "'", "archipelago: connected as Mario",
                     "archipelago: the game's side built in"] + must,
        "log_must_not": ["walk_to \\S+: not reached", "\\*\\*\\* crash", "\\[input\\] FAIL",
                         "archipelago: the server refused", "archipelago: can't connect"],
        "timeout": 480,
    }
    if items:
        n = len(items)
        s["log_must"].append(f"archipelago: gave item \\d+ \\(game item 0x[0-9A-F]+\\), {n} of {n}")
    if file_must:
        s["file_must"] = {"user/ap_server.jsonl": file_must}
    return s


def way_input(way, wait, reenter=None):
    """the way's walk, after waiting for the server's items; reenter: the room again once they're in hand (its
    scripts set up its scene as it's entered: the Thousand-Year Door's Frankly)"""
    lines = way["input"]
    if isinstance(lines, str):
        lines = [re.sub(r"\s+#.*$", "", ln).strip() for ln in open(os.path.join(ROOT, lines), encoding="utf-8")]
        lines = [ln for ln in lines if ln and not ln.startswith("#")]
    out = list(lines)
    at = out.index("press_until_control a 3000") + 1 if "press_until_control a 3000" in out else 1
    again = [f"practice warp {reenter}", "wait 240", "press_until_control a 3000"] if reenter else []
    return out[:at] + [f"wait {wait}", "where items"] + again + out[at:]


def scenarios(regions, apworld):
    sys.path.insert(0, HERE)
    import gen_open_world_ways as ways  # (each way in's room and walk: the open world's own scenarios)
    ids = item_ids(apworld)
    out = {}
    port = 38310
    # chapters done out of order before each one: the stars are of those chapters, not 1, 2, 3...
    # (chapter 8 without chapter 7 done: #65)
    order = [5, 2, 3, 6, 7, 1, 4]
    for c, region in CHAPTER_REGIONS.items():
        o = dict(DEFAULT)
        done = [d for d in order if d != c][:3]
        if c == 8:
            o["palace_stars"] = o["goal_stars"] = 3
        if c == 5:
            o["blue_pipe_toggle"] = 0  # (Flavio's ship, the way the scenario walks: the pipe has its own)
        sets = region_sets(regions, o, region)
        best = min(sets, key=lambda m: (sum(m.values()), sorted(m.items())))
        items = ids_of(best, ids, done)
        w = ways.WAYS[c]
        if c == 5:
            # (an Archipelago file's trips are the player's: the apworld has no one-way trips, so the guard says
            # "can be finished" (open_world_trips.cpp's portOpenTripCanEnd) and Flavio sails; the voyage, the
            # logbook and the Embers' attack play through to the island, Keelhaul Key's way in. The open world's
            # own scenario, where the guard holds the ship at 228, is gen_open_world_ways.py's)
            w = dict(w, what="the harbor with the Old Letter: Flavio waits to sail (story 228) and asks; the trip "
                             "is the player's in an Archipelago file, so the ship sails and the voyage plays through "
                             "to Keelhaul Key (muj_00, story 232)",
                     input=["wait 900", "press_until_map a muj_00 15000", "press_until_control a 6000", "where",
                            "end"],
                     log_must=["\\[open\\] trip 0 \\(the ship\\): can be finished",
                               "\\[open\\] chapter 5: story 231 -> 232 \\(map 'muj_00'\\)",
                               "\\[input\\] where: map 'muj_00', Mario at -?\\d+ -?\\d+ -?\\d+, story 232,"])
        extra = {"TTYD_MAP": w["map"], "TTYD_OPEN_TRACKS": ",".join(f"{d}:{DONE[d]}" for d in done)}
        if c == 8:
            extra["TTYD_OPEN_GOAL"] = "3"
        if w.get("kick"):
            # (the talk starts once Mario has had control a while, before the server's items may be in: the
            # way's own item is in hand from the start too, as the open world's own scenario has it)
            extra["TTYD_STORY_KICK"] = w["kick"]
            extra["TTYD_STORY_KICK_AFTER"] = "600"
            extra["TTYD_OPEN_ITEMS"] = ",".join(hex(i) for i in w["items"])
        what = ", ".join(f"{k} x{v}" if v > 1 else k for k, v in sorted(best.items()))
        slot = {"goal": o["goal"], "goal_stars": o["goal_stars"], "palace_stars": o["palace_stars"],
                "palace_skip": 0, "westside": 0, "remote_items": 0, "death_link": 0,
                "blue_pipe_toggle": o["blue_pipe_toggle"]}
        out[f"ap_open_way_ch{c}"] = scenario(
            f"Archipelago, chapters in any order: chapter {c}'s way in on a server's seed, chapters "
            f"{', '.join(map(str, done))} done first; the server gives the apworld's smallest set of items for "
            f"{region} ({what}), and {w['what']}", port, base_env(port, extra=extra), items, slot,
            way_input(w, 300 + 60 * len(items), "tik_00" if c == 8 else None), [m for m in w["log_must"]])
        port += 1
    # the seed played to its goal out of order: three Crystal Stars of chapters 5, 2 and 6 (the slot's goal),
    # the Thousand-Year Door with them, and the goal reported
    stars = [STAR_IDS[c] for c in (5, 2, 6)]
    slot = {"goal": 2, "goal_stars": 3, "palace_stars": 3, "palace_skip": 0, "westside": 0, "remote_items": 0,
            "death_link": 0}
    w = ways.WAYS[8]
    out["ap_open_seed_goal"] = scenario(
        "Archipelago, chapters in any order, played to the goal: the slot's goal is three Crystal Stars and the "
        "server gives those of chapters 5, 2 and 6 (done in that order); the goal is reported (StatusUpdate) and "
        "the Thousand-Year Door's way in opens with them: " + w["what"], port,
        base_env(port, extra={"TTYD_MAP": w["map"], "TTYD_OPEN_TRACKS": "5:268,2:119,6:346", "TTYD_OPEN_GOAL": "3"}),
        stars, slot, way_input(w, 600, "tik_00"), w["log_must"] + ["archipelago: goal reached"],
        ['"cmd": "StatusUpdate"'])
    port += 1
    # Open West Side: Zess T. stands aside from the start
    out["ap_open_option_westside"] = scenario(
        "Archipelago, chapters in any order, Open West Side: Zess T. stands aside from the west gate from the "
        "start (GSWF_GOR01_LENS_DELIVERED), no Contact Lens", port, base_env(port, extra={"TTYD_MAP": "gor_01"}), [],
        {"goal": 1, "westside": 1, "remote_items": 0, "death_link": 0},
        ["wait 120", "press_until_control a 3000", "wait 300", "where flag GSWF_GOR01_LENS_DELIVERED", "end"],
        ["\\[ap\\] open Westside: Zess T\\. stands aside",
         "\\[input\\] where flag GSWF_GOR01_LENS_DELIVERED \\(1188\\) = 1"])
    port += 1
    # without it, the Contact Lens from the server opens the gate
    out["ap_open_option_lens"] = scenario(
        "Archipelago, chapters in any order, the west side closed: the Contact Lens the server gives is Zess T.'s "
        "(the apworld's way west), and she stands aside", port, base_env(port, extra={"TTYD_MAP": "gor_01"}),
        [ids["Contact Lens"]], {"goal": 1, "westside": 0, "remote_items": 0, "death_link": 0},
        ["wait 120", "press_until_control a 3000", "wait 400", "where flag GSWF_GOR01_LENS_DELIVERED", "end"],
        ["\\[open\\] archipelago: the Contact Lens: Zess T\\. stands aside",
         "\\[input\\] where flag GSWF_GOR01_LENS_DELIVERED \\(1188\\) = 1"])
    port += 1
    # Palace Skip: the door (after its pedestal scene, chapter 8 at 380) leads past the palace to las_28
    out["ap_open_option_palace_skip"] = scenario(
        "Archipelago, chapters in any order, Palace Skip: with the goal's two Crystal Stars (chapters 6 and 3) the "
        "Thousand-Year Door, open (chapter 8 at story 380), leads through chapter 8's title card to the throne "
        "room's antechamber (las_28), not the palace's first hall", port,
        base_env(port, extra={"TTYD_MAP": "tik_05", "TTYD_OPEN_TRACKS": "6:346,3:172,8:380", "TTYD_OPEN_GOAL": "2"}),
        [STAR_IDS[6], STAR_IDS[3]], {"goal": 1, "goal_stars": 2, "palace_stars": 2, "palace_skip": 1, "westside": 0,
                                     "remote_items": 0, "death_link": 0},
        ["wait 120", "press_until_control a 3000", "wait 400", "where", "walk_to n_bero stop 900", "hold up 90",
         "press_until_map a las_28 9000", "where", "end"],
        ["\\[ap\\] palace skip: las_00 -> las_28", "\\[input\\] where: map 'las_28'"])
    port += 1
    # Disable Intermissions: the slot's option on (the game's interlude skip, every time)
    out["ap_open_option_intermissions"] = scenario(
        "Archipelago, chapters in any order, Disable Intermissions: chapter 1 at Koops's father's reunion (story 56, "
        "Hooktail beaten, gon_11), the map change to Peach's (aji_10, here a practice warp) is skipped on to "
        "Petalburg with chapter 1's story past the intermission", port,
        base_env(port, extra={"TTYD_MAP": "gon_11", "TTYD_OPEN_TRACKS": "1:56"}), [],
        {"goal": 1, "disable_intermissions": 1, "remote_items": 0, "death_link": 0},
        ["wait 120", "press_until_control a 3000", "wait 300", "practice warp aji_10", "wait 600",
         "press_until_control a 6000", "where", "end"],
        ["\\[qol\\] interlude 1 skipped"])
    port += 1
    # chapter 7's hunt: the Goldbob Guide from the server is Goldbob's go-ahead, General White awake
    out["ap_open_moon_goldbob"] = scenario(
        "Archipelago, chapters in any order, the moon's way: chapter 7 at Mayor Dour's hunt (354) and the Goldbob "
        "Guide from the server: General White is awake, the Guide is Goldbob's go-ahead and the story moves to the "
        "cannon's (355) as the next room is entered (bom_01: a way in's story jump is made as a room is entered, never "
        "under its running scenes); the apworld's moon needs no visit to other chapters' towns", port,
        base_env(port, extra={"TTYD_MAP": "bom_02", "TTYD_OPEN_TRACKS": "7:354"}), [ids["Goldbob Guide"]],
        {"goal": 1, "remote_items": 0, "death_link": 0},
        ["wait 120", "press_until_control a 3000", "wait 400", "practice warp bom_01", "wait 240",
         "press_until_control a 3000", "where", "end"],
        ["\\[open\\] archipelago: General White's hunt: he's awake",
         "\\[open\\] archipelago: chapter 7: story 354 -> 355 \\(the cannon's go-ahead\\)"])
    port += 1
    # Pirate's Grotto: Bobbery and the Skull Gem from the server take Keelhaul Key's story to Skull Rock
    out["ap_open_grotto_skull_gem"] = scenario(
        "Archipelago, chapters in any order, Pirate's Grotto's way: chapter 5 on the island (232) with Yoshi, "
        "Bobbery and the Skull Gem from the server: the story is at Skull Rock (241), where the gem goes in (on the "
        "beach, muj_00, come from the camp: the camp at 232 plays the crew's split and the Embers' fight as Mario "
        "walks in, before the server's items are in); the jump is made as the camp is entered next, and the camp "
        "at 241 has no crew split", port,
        base_env(port, extra={"TTYD_MAP": "muj_00,e_bero", "TTYD_OPEN_TRACKS": "5:232"}),
        [ids["Yoshi"], ids["Bobbery"], ids["Skull Gem"]], {"goal": 1, "remote_items": 0, "death_link": 0},
        ["wait 120", "press_until_control a 3000", "wait 500", "where items", "practice warp muj_01 w_bero",
         "wait 240", "press_until_control a 3000", "where", "end"],
        ["\\[open\\] archipelago: chapter 5: story 232 -> 241 \\(Bobbery and the Skull Gem: Skull Rock\\)",
         "\\[input\\] where: map 'muj_01', Mario at -?\\d+ -?\\d+ -?\\d+, story 241,"])
    port += 1
    # the blue pipe to Keelhaul Key, chapter 5 not begun: Mario lands as the ship leaves him
    out["ap_open_keelhaul_pipe"] = scenario(
        "Archipelago, chapters in any order, Keelhaul Key by the sewers' pipe (tik_17, its block broken and its "
        "tornado switch pressed: GSWF_TIK17_BIG_BLOCK_BROKEN, GSWF_TIK17_PIPE_MUJ_OPEN): "
        "chapter 5 not begun, Mario lands on the island's story as the ship leaves him there (232)", port,
        base_env(port, extra={"TTYD_MAP": "tik_17", "TTYD_OPEN_FLAGS": "1349,1350"}),
        [ids["Progressive Hammer"], ids["Progressive Hammer"], ids["Progressive Boots"]],
        {"goal": 1, "blue_pipe_toggle": 1, "remote_items": 0, "death_link": 0},
        ["wait 120", "press_until_control a 3000", "wait 500", "where",
         # (dokan_2 is up on the east ledge (a_dai_2, top 100) and raised 30 more: no walk_to comes up to it (it
         # goes straight, jumping when stuck); onto it as the open world's pipe ways go (gen_open_world_ways.pipe))
         "goto dokan_2", "wait 30", "hold down 40",
         "press_until_map a muj_02 6000", "press_until_control a 6000", "where", "end"],
        ["\\[open\\] archipelago: chapter 5: story \\d+ -> 232 \\(landed by the sewers' pipe\\)",
         "\\[input\\] where: map 'muj_02'"])
    port += 1
    # Hooktail's Castle: the stones from the server show their sockets
    out["ap_open_hooktail_stones"] = scenario(
        "Archipelago, chapters in any order, Hooktail's Castle's way: the Sun and Moon Stones from the server show "
        "their sockets in hei_00 (as if taken where the game has them)", port,
        base_env(port, extra={"TTYD_MAP": "hei_00,dokan_2"}), [ids["Sun Stone"], ids["Moon Stone"]],
        {"goal": 1, "remote_items": 0, "death_link": 0},
        ["wait 120", "press_until_control a 3000", "wait 500", "where flag GSWF_HEI_SUN_STONE_TAKEN",
         "where flag GSWF_HEI_MOON_STONE_TAKEN", "end"],
        ["\\[open\\] archipelago: the Sun Stone in hand: its socket shows",
         "\\[open\\] archipelago: the Moon Stone in hand: its socket shows"])
    port += 1
    # a scene that never plays: Don Pianta's Blimp Ticket, checked in his room
    blimp = 78780069
    out["ap_open_scene_place"] = scenario(
        "Archipelago, chapters in any order, a place of a scene the world never plays: Rogueport's story stays at "
        "the prologue's end, so Don Pianta's Blimp Ticket scene (after a second chapter) never comes; in his room "
        "(gor_03, the west side open) its location is checked, its item another player's", port,
        base_env(port, extra={"TTYD_MAP": "gor_03"}), [],
        {"goal": 1, "westside": 1, "remote_items": 0, "death_link": 0},
        ["wait 120", "press_until_control a 3000", "wait 600", "where", "end"],
        ["archipelago: Rogueport Westside: Blimp Ticket: its scene doesn't play in this world; checked here"],
        [f'"cmd": "LocationChecks", "locations": \\[{blimp}\\]'], missing=str(blimp), placements=f"{blimp}:1:2")
    port += 1
    # the grotto's way with the items coming while Mario is in the camp at 232, its crew split waiting for him to
    # walk in: no jump under the room's running scenes (the scene would play its Embers' fight at 241 and write
    # 233, the story dropping back); out on the beach the story is at 241, and the camp again has no crew split
    s = scenario(
        "Archipelago, chapters in any order, a way in's story jump never mid-room: chapter 5 on the island (232), "
        "Mario in the camp by its west door (muj_01, its crew split waiting for him to walk in) as Yoshi, Bobbery "
        "and the Skull Gem come from the server: the camp stays at 232; out on the beach (muj_00) the story is at "
        "Skull Rock's (241), and back in the camp it stays there: no Embers' fight, no drop back", port,
        base_env(port, extra={"TTYD_MAP": "muj_01,w_bero", "TTYD_OPEN_TRACKS": "5:232"}),
        [ids["Yoshi"], ids["Bobbery"], ids["Skull Gem"]], {"goal": 1, "remote_items": 0, "death_link": 0},
        ["wait 120", "press_until_control a 3000", "wait 500", "where", "walk_to w_bero 900",
         "press_until_control a 3000", "where", "walk_to e_bero 1200", "press_until_control a 3000", "wait 300",
         "where", "end"],
        ["\\[input\\] where: map 'muj_01', Mario at -?\\d+ -?\\d+ -?\\d+, story 232,",
         "\\[open\\] archipelago: chapter 5: story 232 -> 241 \\(Bobbery and the Skull Gem: Skull Rock\\)",
         "\\[input\\] where: map 'muj_00', Mario at -?\\d+ -?\\d+ -?\\d+, story 241,",
         "\\[input\\] where: map 'muj_01', Mario at -?\\d+ -?\\d+ -?\\d+, story 241,"])
    s["log_must_not"] += ["battle music: BGM_CHUBOSS_BATTLE1", "\\[open\\] chapter 5: story 241 -> "]
    out["ap_open_camp_no_dropback"] = s
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--apworld", default=os.path.join(os.path.dirname(ROOT), "ArchipelagoTTYD"),
                    help="a checkout of ArchipelagoTTYD (default: beside this repository)")
    ap.add_argument("--scenarios", action="store_true", help="write the test pass's ap_open_* scenarios")
    ap.add_argument("-v", "--verbose", action="store_true")
    a = ap.parse_args()
    state_logic, regions, _star_shuffle = load_apworld(a.apworld)
    bad, looked, sets_seen = check(regions, a.verbose)
    pbad, plooked, psets = check_places(state_logic, regions, a.apworld, a.verbose)
    unchecked = sorted({f"{x[0]} -> {x[1]}" for x in AP_EXTRA if x[4].startswith("UNCHECKED")})
    print(f"ap_open_check: {looked} apworld connections over {sum(1 for _ in option_sets())} option sets, "
          f"{sets_seen} minimal item sets: {len(bad)} the game doesn't follow")
    for u in unchecked:
        print(f"  (taken from the apworld, not from the game: {u})")
    for b in bad:
        print("  MISMATCH: " + b)
    print(f"ap_open_check: {plooked} places the game gives in an order of its own or by a scene, {psets} minimal "
          f"item sets: {len(pbad)} the game doesn't give")
    for b in pbad:
        print("  MISMATCH: " + b)
    bad = bad + pbad
    if a.scenarios:
        written = scenarios(regions, a.apworld)
        for name, s in written.items():
            with open(os.path.join(OUT, name + ".json"), "w", encoding="utf-8", newline="\n") as f:
                json.dump(s, f, indent=1, ensure_ascii=False)
                f.write("\n")
        print(f"{len(written)} scenarios written to {os.path.relpath(OUT, ROOT)}")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
