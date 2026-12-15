"""Paper Cut: Paper Mario: The Thousand-Year Door on PC and phones, with Paper Cut's own features as an Archipelago
world. Its checks are the game's achievements and its Special places' first visits; its items open Paper Cut's
modes, Special places, Paper Mario 64 partners, Super Paper Mario Pixls and Luigi's partners, with the game's own
items as filler.
The story plays as the game has it (nothing in it is moved), so every check is reachable by playing on.

Written from Archipelago's public world API and Paper Cut's own code: the tables (data.json) are generated from
the game's source by tools/port/gen_papercut_ap.py; the game side is built into Paper Cut
(port/archipelago/papercut_ap.cpp)."""
from typing import Any, Dict, List

from BaseClasses import Item, ItemClassification, Location, Region, Tutorial
from worlds.AutoWorld import WebWorld, World

from .data import (GAME, ITEM_BY_NAME, ITEMS, KIND_FILLER, KIND_COINS, KIND_LUIGI, KIND_MODE, KIND_PIXL, KIND_PM64,
                   KIND_SPECIAL, LOC_ACHIEVEMENT, LOC_SPECIAL, LOCATIONS, REGIONS, item_name_groups,
                   location_name_groups)
from .options import Goal, PaperCutOptions

VICTORY = "Victory"


class PaperCutItem(Item):
    game = GAME


class PaperCutLocation(Location):
    game = GAME


class PaperCutWeb(WebWorld):
    theme = "partyTime"
    tutorials = [Tutorial(
        "Setup Guide",
        "Joining a multiworld with Paper Cut's built-in client.",
        "English",
        "setup_en.md",
        "setup/en",
        ["Paper Cut"],
    )]


class PaperCutWorld(World):
    """Paper Mario: The Thousand-Year Door, as Paper Cut plays it: the achievements are the checks, and Paper
    Cut's modes, Special places and linked games' partners are the items."""
    game = GAME
    web = PaperCutWeb()
    options_dataclass = PaperCutOptions
    options: PaperCutOptions
    topology_present = False

    item_name_to_id = {i["name"]: i["id"] for i in ITEMS}
    location_name_to_id = {loc["name"]: loc["id"] for loc in LOCATIONS}
    item_name_groups = item_name_groups()
    location_name_groups = location_name_groups()

    def generate_early(self) -> None:
        o = self.options
        kinds = {KIND_FILLER, KIND_COINS}
        if o.modes_as_items:
            kinds.add(KIND_MODE)
        if o.special_places:
            kinds.add(KIND_SPECIAL)
        if o.paper_mario_64:
            kinds.add(KIND_PM64)
        if o.super_paper_mario:
            kinds.add(KIND_PIXL)
        if o.luigis_partners:
            kinds.add(KIND_LUIGI)
        self.unlocks = [i for i in ITEMS if i["kind"] in kinds and i["kind"] not in (KIND_FILLER, KIND_COINS)]
        unlock_names = {i["name"] for i in self.unlocks}
        self.checks = []
        for loc in LOCATIONS:
            if loc["kind"] == LOC_SPECIAL and not o.special_places:
                continue
            if loc["pm64"] and not o.paper_mario_64:
                continue
            if loc["spm"] and not o.super_paper_mario:
                continue
            if loc["multiplayer"] and not o.multiplayer_checks:
                continue
            if loc["long"] and not o.long_checks:
                continue
            self.checks.append(loc)
        # what a check needs, among the items this slot has (an item that's no item here is always had: the
        # mode is simply shown, the partner joins as the game has it)
        self.needs = {}
        for loc in self.checks:
            self.needs[loc["name"]] = ([n for n in loc["needs"] if n in unlock_names],
                                       [n for n in loc["needs_any"] if n in unlock_names])
        self.progression = set()
        for every, anyof in self.needs.values():
            self.progression.update(every)
            self.progression.update(anyof)
        achievements = sum(1 for loc in self.checks if loc["kind"] == LOC_ACHIEVEMENT)
        self.goal_count = min(int(o.achievement_goal.value), achievements)

    def create_item(self, name: str) -> PaperCutItem:
        row = ITEM_BY_NAME[name]
        if name in getattr(self, "progression", ()):
            cls = ItemClassification.progression
        elif row["kind"] in (KIND_FILLER, KIND_COINS):
            cls = ItemClassification.filler
        else:
            cls = ItemClassification.useful
        return PaperCutItem(name, cls, row["id"], self.player)

    def get_filler_item_name(self) -> str:
        fillers = [i["name"] for i in ITEMS if i["kind"] in (KIND_FILLER, KIND_COINS)]
        return self.random.choice(fillers)

    def create_regions(self) -> None:
        regions = {name: Region(name, self.player, self.multiworld) for name in REGIONS}
        regions["Menu"].connect(regions["Anywhere"])
        prev = regions["Anywhere"]
        for n in range(1, 9):
            # the story's own order: each chapter done opens with the one before (no item moves it)
            here = regions["Chapter %d done" % n]
            prev.connect(here)
            prev = here
        for loc in self.checks:
            region = regions[loc["region"]]
            region.locations.append(PaperCutLocation(self.player, loc["name"], loc["id"], region))
        goal_region = regions["Anywhere"] if self.options.goal == Goal.option_achievements else regions["Chapter 8 done"]
        victory = PaperCutLocation(self.player, VICTORY, None, goal_region)
        victory.place_locked_item(PaperCutItem(VICTORY, ItemClassification.progression, None, self.player))
        goal_region.locations.append(victory)
        self.multiworld.regions += regions.values()

    def create_items(self) -> None:
        pool = [self.create_item(i["name"]) for i in self.unlocks]
        if len(pool) > len(self.checks):
            # (never with the generated tables: more checks than unlocks in every mix of options)
            raise Exception("%s: %d items for %d checks" % (self.player_name, len(pool), len(self.checks)))
        while len(pool) < len(self.checks):
            pool.append(self.create_item(self.get_filler_item_name()))
        self.multiworld.itempool += pool

    def set_rules(self) -> None:
        player = self.player
        for loc in self.checks:
            every, anyof = self.needs[loc["name"]]
            if not every and not anyof:
                continue
            location = self.multiworld.get_location(loc["name"], player)
            location.access_rule = (lambda state, every=tuple(every), anyof=tuple(anyof):
                                    state.has_all(every, player) and (not anyof or state.has_any(anyof, player)))
        if self.options.goal == Goal.option_achievements:
            achievement_locations = [self.multiworld.get_location(loc["name"], player)
                                     for loc in self.checks if loc["kind"] == LOC_ACHIEVEMENT]
            count = self.goal_count
            self.multiworld.get_location(VICTORY, player).access_rule = (
                lambda state: sum(1 for x in achievement_locations if x.can_reach(state)) >= count)
        self.multiworld.completion_condition[player] = lambda state: state.has(VICTORY, player)

    def fill_slot_data(self) -> Dict[str, Any]:
        o = self.options
        return {
            "goal": int(o.goal.value),
            "achievement_goal": self.goal_count,
            "modes_as_items": int(o.modes_as_items.value),
            "special_places": int(o.special_places.value),
            "paper_mario_64": int(o.paper_mario_64.value),
            "super_paper_mario": int(o.super_paper_mario.value),
            "luigis_partners": int(o.luigis_partners.value),
            "death_link": int(o.death_link.value),
            "tables": len(ITEMS) * 1000 + len(LOCATIONS),  # (the game side warns when its tables differ)
        }
