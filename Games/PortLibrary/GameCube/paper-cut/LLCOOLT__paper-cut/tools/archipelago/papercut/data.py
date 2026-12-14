"""The world's tables (data.json, written by tools/port/gen_papercut_ap.py from Paper Cut's code)."""
import json
import pkgutil

DATA = json.loads(pkgutil.get_data(__name__, "data.json").decode("utf-8"))

GAME = DATA["game"]
ITEMS = DATA["items"]
LOCATIONS = DATA["locations"]

# item kinds (papercut_ap_data.h PCAP_*)
KIND_FILLER, KIND_MODE, KIND_SPECIAL, KIND_PM64, KIND_PIXL, KIND_COINS, KIND_LUIGI = range(7)
# location kinds
LOC_ACHIEVEMENT, LOC_SPECIAL = range(2)

ITEM_BY_NAME = {i["name"]: i for i in ITEMS}
LOCATION_BY_NAME = {loc["name"]: loc for loc in LOCATIONS}

# the story's stretches: "Chapter n done" opens with the story itself (nothing an item moves)
REGIONS = ["Menu", "Anywhere"] + ["Chapter %d done" % n for n in range(1, 9)]

CATEGORY_GROUPS = {
    "C_STORY": "Story", "C_EXPLORE": "Exploration", "C_COLLECT": "Collection", "C_BATTLE": "Battle",
    "C_PLAYAS": "Play as", "C_MODES": "Modes", "C_MULTI": "Multiplayer", "C_PM64": "Paper Mario 64",
    "C_SECRET": "Secrets",
}


def item_name_groups():
    groups = {}
    for i in ITEMS:
        groups.setdefault(i["group"], set()).add(i["name"])
    return groups


def location_name_groups():
    groups = {}
    for loc in LOCATIONS:
        group = "Special places" if loc["kind"] == LOC_SPECIAL else CATEGORY_GROUPS.get(loc["category"], "Other")
        groups.setdefault(group, set()).add(loc["name"])
    return groups
