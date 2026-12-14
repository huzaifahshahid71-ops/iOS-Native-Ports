"""Campaign mission registry and dynamic Glacier scene discovery across all 14 main-game levels."""

import io
import json
import math
import re
import zipfile
from pathlib import Path

from tools.port import disc
from tools.port.scene import build_scene as scene, rooms as scene_rooms

PRESET_M01 = Path(scene.__file__).parent / "bases/M01.json"

MISSIONS = {
    "M00": dict(
        code="M00",
        number=0,
        title="Death of a Showman",
        location="Baltimore Amusement Park",
        archive="SCENES/M00/M00_MAIN.ZIP",
        scene="Scenes/M00/M00_main",
        loose_dir="SCENES/M00",
        loose=("M00_MAIN.WAV", "M00_MAIN.WHD"),
        playtest_stem="M00EDIT",
    ),
    "M01": dict(
        code="M01",
        number=1,
        title="A Vintage Year",
        location="Chilean Vineyard",
        archive="SCENES/M01/M01_MAIN.ZIP",
        scene="Scenes/M01/M01_main",
        loose_dir="SCENES/M01",
        loose=("M01_MAIN.WAV", "M01_MAIN.WHD"),
        playtest_stem="VINEEDIT",
    ),
    "M02": dict(
        code="M02",
        number=2,
        title="Curtains Down",
        location="Paris Opera House",
        archive="SCENES/M02/M02_MAIN.ZIP",
        scene="Scenes/M02/M02_main",
        loose_dir="SCENES/M02",
        loose=("M02_MAIN.WAV", "M02_MAIN.WHD"),
        playtest_stem="M02EDIT",
    ),
    "M03": dict(
        code="M03",
        number=3,
        title="Flatline",
        location="Northern California Clinic",
        archive="SCENES/M03/M03_MAIN.ZIP",
        scene="Scenes/M03/M03_main",
        loose_dir="SCENES/M03",
        loose=("M03_MAIN.WAV", "M03_MAIN.WHD"),
        playtest_stem="M03EDIT",
    ),
    "M04": dict(
        code="M04",
        number=4,
        title="A New Life",
        location="San Diego Suburb",
        archive="SCENES/M04/M04_MAIN.ZIP",
        scene="Scenes/M04/M04_main",
        loose_dir="SCENES/M04",
        loose=("M04_MAIN.WAV", "M04_MAIN.WHD"),
        playtest_stem="M04EDIT",
    ),
    "M05": dict(
        code="M05",
        number=5,
        title="The Murder of Crows",
        location="New Orleans Mardi Gras",
        archive="SCENES/M05/M05_MAIN.ZIP",
        scene="Scenes/M05/M05_main",
        loose_dir="SCENES/M05",
        loose=("M05_MAIN.WAV", "M05_MAIN.WHD"),
        playtest_stem="M05EDIT",
    ),
    "M06": dict(
        code="M06",
        number=6,
        title="You Better Watch Out...",
        location="Rocky Mountains Residence",
        archive="SCENES/M06/M06_MAIN.ZIP",
        scene="Scenes/M06/M06_main",
        loose_dir="SCENES/M06",
        loose=("M06_MAIN.WAV", "M06_MAIN.WHD"),
        playtest_stem="M06EDIT",
    ),
    "M08": dict(
        code="M08",
        number=8,
        title="Death on the Mississippi",
        location="Mississippi Riverboat",
        archive="SCENES/M08/M08_MAIN.ZIP",
        scene="Scenes/M08/M08_main",
        loose_dir="SCENES/M08",
        loose=("M08_MAIN.WAV", "M08_MAIN.WHD"),
        playtest_stem="M08EDIT",
    ),
    "M09": dict(
        code="M09",
        number=9,
        title="Till Death Do Us Part",
        location="Mississippi Bayou Plantation",
        archive="SCENES/M09/M09_MAIN.ZIP",
        scene="Scenes/M09/M09_main",
        loose_dir="SCENES/M09",
        loose=("M09_MAIN.WAV", "M09_MAIN.WHD"),
        playtest_stem="M09EDIT",
    ),
    "M10": dict(
        code="M10",
        number=10,
        title="A House of Cards",
        location="Shamrock Casino, Las Vegas",
        archive="SCENES/M10/M10_MAIN.ZIP",
        scene="Scenes/M10/M10_main",
        loose_dir="SCENES/M10",
        loose=("M10_MAIN.WAV", "M10_MAIN.WHD"),
        playtest_stem="M10EDIT",
    ),
    "M11": dict(
        code="M11",
        number=11,
        title="A Dance with the Devil",
        location="Las Vegas High-Rise",
        archive="SCENES/M11/M11_MAIN.ZIP",
        scene="Scenes/M11/M11_main",
        loose_dir="SCENES/M11",
        loose=("M11_MAIN.WAV", "M11_MAIN.WHD"),
        playtest_stem="M11EDIT",
    ),
    "M12": dict(
        code="M12",
        number=12,
        title="Amendment XXV",
        location="The White House",
        archive="SCENES/M12/M12_MAIN.ZIP",
        scene="Scenes/M12/M12_main",
        loose_dir="SCENES/M12",
        loose=("M12_MAIN.WAV", "M12_MAIN.WHD"),
        playtest_stem="M12EDIT",
    ),
    "M13": dict(
        code="M13",
        number=13,
        title="Requiem",
        location="Cemetery Chapel",
        archive="SCENES/M13/M13_MAIN.ZIP",
        scene="Scenes/M13/M13_main",
        loose_dir="SCENES/M13",
        loose=("M13_MAIN.WAV", "M13_MAIN.WHD"),
        playtest_stem="M13EDIT",
    ),
    "HIDEOUT": dict(
        code="HIDEOUT",
        number=-1,
        title="Hideout",
        location="47's Safehouse",
        archive="SCENES/HIDEOUT/HIDEOUT_.ZIP",
        scene="Scenes/hideout/hideout_main",
        loose_dir="SCENES/HIDEOUT",
        loose=("HIDEOUT_.WAV", "HIDEOUT_.WHD"),
        playtest_stem="HIDEEDIT",
    ),
}

ZONE_ORDER = ("Public", "Staff", "Guarded", "Restricted", "Forbidden")
ZONE_ENUMS = {
    "Public": ("eZone1_PATCH", "eZone1"),
    "Staff": ("eZone2_PATCH", "eZone2", "eZone2A", "eZone2B"),
    "Guarded": ("eZone3_PATCH", "eZone3", "eZone3A"),
    "Restricted": ("eZone3B", "eZone4", "eZone4_PATCH"),
    "Forbidden": ("eZoneMegaForbidden", "eZoneForbidden", "eZone5"),
}


def valid_mission(code):
    return isinstance(code, str) and code in MISSIONS


def mission_info(code="M01"):
    if not valid_mission(code):
        raise ValueError(f"Unsupported campaign mission: {code}")
    return MISSIONS[code]


def mission_list():
    return [dict(info) for info in MISSIONS.values()]


def archive_for(code="M01"):
    return mission_info(code)["archive"]


def default_playtest_names(code="M01"):
    info = mission_info(code)
    if code == "M01":
        return dict(
            mod_id="openblood.vineyard_editor",
            level_id="vineyard_edit",
            title="A Vintage Year · Editor",
            scene="M01/VineEdit_main",
            archive="SCENES/M01/VINEEDIT.ZIP",
            mission_slot="M01",
            loose_prefix="VINEEDIT",
        )
    stem = info["playtest_stem"]
    return dict(
        mod_id=f"openblood.{code.lower()}_editor",
        level_id=f"{code.lower()}_edit",
        title=f"{info['title']} · Editor",
        scene=f"{code}/{stem}_main",
        archive=f"SCENES/{code}/{stem}.ZIP",
        mission_slot=code,
        loose_prefix=stem,
    )


def _discover_scene_stem(iso, archive, fallback):
    with open(iso, "rb") as source:
        raw = disc.read_file(source, archive)
    with zipfile.ZipFile(io.BytesIO(raw)) as zf:
        for name in zf.namelist():
            if name.upper().endswith(".GMS"):
                return name[:-4]
    return fallback


def _discover_templates(builder):
    """Find usable Hero start groups, guard quarters, and actor templates dynamically."""
    nodes = scene.path_index(builder.root)
    paths = scene.node_paths(builder.root)
    hero_path = None
    start_groups = []
    for path, node in nodes.items():
        if node.name == "Hero":
            hero_path = paths[id(node)]
            parent = nodes.get(path.rsplit("\\", 1)[0])
            if parent:
                for child in parent.children:
                    if child.name in ("HitmanCloth", "HitmanTemplate", "Hero") or "herocutscenes" in child.name.lower():
                        start_groups.append(paths[id(child)])
            break
    if hero_path and hero_path not in start_groups:
        start_groups.append(hero_path)

    guards = []
    workers = []
    targets = []
    quarters = None
    for path, node in nodes.items():
        if "guardquarters" in node.name.lower() or "guardquaters" in path:
            if any(c.name == "GuardQuarters" for c in node.geom.controllers):
                quarters = quarters or paths[id(node)]
        if any(scene.class_of(child) == "ZHM3Actor" for child in node.children):
            full = paths[id(node)]
            low = path
            if "!guards!" in low or "guard" in node.name.lower() or "police" in low or "secretservice" in low:
                guards.append(full)
            elif "special" in low or "target" in low or "vip" in low:
                targets.append(full)
            else:
                workers.append(full)

    all_actors = guards + workers + targets
    fallback = all_actors[0] if all_actors else None
    templates = {}
    if guards:
        templates["guard_rifle"] = guards[0]
        templates["guard_smg"] = guards[min(1, len(guards) - 1)]
    elif fallback:
        templates["guard_rifle"] = fallback
        templates["guard_smg"] = fallback
    if workers:
        templates["worker"] = workers[0]
    elif fallback:
        templates["worker"] = fallback
    if targets:
        templates["target_older"] = targets[0]
        templates["target_younger"] = targets[min(1, len(targets) - 1)]
        templates["target_agent"] = targets[min(2, len(targets) - 1)]
    if quarters:
        templates["guard_quarters"] = quarters

    return start_groups, templates


def read_mission_scene(iso, code="M01"):
    """Load any main-game mission archive into a Glacier SceneBuilder."""
    info = mission_info(code)
    if code == "M01":
        preset = json.loads(PRESET_M01.read_text(encoding="utf-8"))
        return scene.Builder(dict(preset, rooms=[]), iso, [])
    stem = _discover_scene_stem(iso, info["archive"], info["scene"])
    spec = {
        "level": code,
        "level_number": info["number"],
        "base": {
            "archive": info["archive"],
            "scene": stem,
            "loose_dir": info["loose_dir"],
            "loose": list(info["loose"]),
        },
        "rooms": [],
        "templates": {},
        "start_groups": [],
    }
    builder = scene.Builder(spec, iso, [])
    start_groups, templates = _discover_templates(builder)
    builder.spec["start_groups"] = start_groups
    builder.spec["templates"] = templates
    return builder


def is_architecture_path(path, mission_code="M01"):
    low = path.lower()
    if mission_code == "M01":
        return "/m01_locations.zip" in low
    marker = f"/{mission_code.lower()}_locations.zip"
    if marker in low:
        return True
    # Hideout and some secondary archives store location meshes under room folders directly
    if mission_code == "HIDEOUT":
        excluded = ("herosetup", "items!", "controllers!", "audio", "map.zip", "characters!", "weapons")
        return not any(token in low for token in excluded)
    return "_locations.zip" in low or "_loc_" in low


def _human_label(raw_name):
    cleaned = re.sub(r"^(?:Item_|Equip_|Weapon_|HMAS_|M\d+_)", "", raw_name)
    cleaned = re.sub(r"_\d+[a-z]?$", "", cleaned)
    cleaned = cleaned.replace("_", " ").strip()
    cleaned = re.sub(r"([a-z])([A-Z])", r"\1 \2", cleaned)
    return cleaned or raw_name


def _item_category(name):
    low = name.lower()
    if any(k in low for k in ("key", "card", "pass", "invit", "ticket", "badge")):
        return "Key & Pass"
    if any(k in low for k in ("poison", "sedative", "syringe", "ether")):
        return "Poison"
    if any(k in low for k in ("mine", "bomb", "c4", "detonator", "explos")):
        return "Explosive"
    if any(k in low for k in ("pistol", "gun", "rifle", "shotgun", "smg", "mp5", "m4", "ak47", "sniper", "desert", "silverballer", "slp", "revolver", "uzi", "tmp")):
        return "Firearm"
    if any(k in low for k in ("knife", "hammer", "cleaver", "wire", "bat", "shovel", "cane", "hedge", "scissors", "screwdriver", "stiletto", "meat")):
        return "Melee"
    if any(k in low for k in ("coin", "binoc", "radio", "tape", "video", "photo", "case", "briefcase", "lockpick")):
        return "Tool"
    return "Item"


def discover_items(builder):
    """Discover all ZHM3ItemTemplate items/weapons available in the loaded mission."""
    found = {}
    used_labels = set()
    for _, node in builder.root.walk():
        if scene.class_of(node) != "ZHM3ItemTemplate":
            continue
        has_ground = any(child.compiled and child.compiled.prim for child in node.children)
        label = _human_label(node.name)
        if label.casefold() in used_labels:
            label = f"{label} ({node.name})"
        used_labels.add(label.casefold())
        found[label] = dict(
            label=label,
            template=node.name,
            category=_item_category(node.name),
            hasGroundModel=has_ground,
        )
    return dict(sorted(found.items(), key=lambda kv: (kv[1]["category"], kv[0].lower())))


def discover_outfits(builder, nodes=None):
    """Discover all disguises/cloth bundles available in the loaded mission."""
    outfits = {"Suit": dict(label="Suit", template="HitmanTemplate", group="Default")}
    seen_templates = {"HitmanTemplate"}
    seen_families = set()
    # First pass: explicit ZHM3HmAs outfit templates (preferred runtime templates)
    for _, node in builder.root.walk():
        if scene.class_of(node) != "ZHM3HmAs":
            continue
        template = node.name
        if template in seen_templates:
            continue
        raw = template.rsplit("!", 1)[-1]
        base = re.sub(r"^(?:HMAS_|TEMPL_)", "", raw, flags=re.IGNORECASE)
        family = re.sub(r"(?:_M\d+)?(?:_\d+)+(?:#\d+)?$", "", base, flags=re.IGNORECASE)
        seen_templates.add(template)
        seen_families.add(family.casefold())
        label = _human_label(raw)
        if label in outfits:
            suffix = raw.rsplit("_", 1)[-1]
            label = f"{label} ({suffix})"
        if label not in outfits:
            outfits[label] = dict(label=label, template=template, group="Mission")
    # Second pass: ZHM3ClothBundle ground pickups for missions that store outfits in ClothBundle groups (e.g. M02)
    for _, node in builder.root.walk():
        if scene.class_of(node) != "ZHM3ClothBundle":
            continue
        raw = re.sub(r"#\d+$", "", node.name)
        family = re.sub(r"(?:_M\d+)?(?:_\d+)+$", "", raw, flags=re.IGNORECASE)
        if not family or family.casefold() in seen_families:
            continue
        seen_families.add(family.casefold())
        label = _human_label(family)
        if label and label not in outfits:
            outfits[label] = dict(label=label, template=node.name, group="Mission")
    return outfits


def _actor_role(path, name):
    low = path.lower()
    nlow = name.lower()
    if any(k in low for k in ("!guards!", "guardhouse", "security", "bodyguard")) or "guard" in nlow:
        return "Guard"
    if any(k in low for k in ("police", "swat", "fbi", "secretservice", "marine")):
        return "Police"
    if any(k in low for k in ("special_characters", "target", "vip", "boss", "don")):
        return "Target / VIP"
    return "Civilian"


def discover_actors(nodes, world, mission_code="M01"):
    """Discover ALL stock actors in a campaign mission (guards, civilians, VIPs, targets)."""
    paths = scene.node_paths(nodes["root"])
    actors = []
    for path, node in nodes.items():
        if not any(scene.class_of(child) == "ZHM3Actor" for child in node.children):
            continue
        matrix = world.get(id(node))
        if not matrix:
            continue
        role = _actor_role(path, node.name)
        is_guard = ("!guards!" in path) if mission_code == "M01" else (role in ("Guard", "Police"))
        actors.append(dict(
            name=node.name,
            position=list(matrix[12:15]),
            path=path,
            source=paths[id(node)],
            yaw=math.degrees(math.atan2(matrix[2], matrix[0])),
            role=role,
            isGuard=is_guard,
        ))
    return actors


def discover_rooms(builder, nodes=None):
    """Discover all rooms, their world bounds, floor elevations, and current ZoneControl zone."""
    if nodes is None:
        nodes = scene.path_index(builder.root)
    paths = scene.node_paths(builder.root)
    room_zones = {}
    zone_enums = []
    control = nodes.get("root\\zonecontrol")
    if control:
        for event in control.geom.controllers:
            if event.name != "ZoneControl":
                continue
            z_enum = event.object.get("Zone")
            links = event.object.get("m_Rooms") or []
            if z_enum and z_enum not in zone_enums:
                zone_enums.append(z_enum)
            for link_path in links:
                target = nodes.get(link_path.lower())
                if target is None:
                    continue
                if target.geom_type == scene.GEOMCLASS_ROOM:
                    room_zones[paths[id(target)].lower()] = z_enum
                else:
                    for _, child in target.walk():
                        if child.geom_type == scene.GEOMCLASS_ROOM:
                            room_zones[paths[id(child)].lower()] = z_enum

    boxes_by_room = {}
    for box in builder.old_rmi.boxes:
        boxes_by_room.setdefault(box.room, []).append(scene_rooms.box_world_bounds(box))

    result = []
    for path, node in nodes.items():
        if node.geom_type != scene.GEOMCLASS_ROOM or node.compiled is None:
            continue
        ref = builder.old_ref_of.get(id(node.compiled))
        bounds = boxes_by_room.get(ref, [])
        if bounds:
            lo = [min(b[0][i] for b in bounds) for i in range(3)]
            hi = [max(b[1][i] for b in bounds) for i in range(3)]
            center = [(lo[0] + hi[0]) / 2, lo[1], (lo[2] + hi[2]) / 2]
        else:
            lo, hi, center = [0, 0, 0], [0, 0, 0], [0, 0, 0]
        full_path = paths[id(node)]
        raw_zone = room_zones.get(full_path.lower(), "")
        has_local_ctrl = any(c.name == "SecurityZone" for c in node.geom.controllers)
        result.append(dict(
            name=node.name,
            label=_human_label(node.name),
            source=full_path,
            ref=ref,
            zoneEnum=raw_zone,
            hasLocalSecurity=has_local_ctrl,
            position=center,
            bounds=bounds,
            floorY=round(lo[1], 1),
        ))
    result.sort(key=lambda r: (round(r["floorY"] / 250), r["label"].lower()))
    return result, zone_enums


def discover_floors(room_boxes, step=240.0):
    """Cluster room floor elevations into distinct story bands (e.g. Basement, 1F, 2F)."""
    if not room_boxes:
        return []
    ys = sorted(round(lo[1], 1) for _, _, lo, _ in room_boxes)
    clusters = []
    for y in ys:
        if not clusters or y - clusters[-1][-1] >= step:
            clusters.append([y])
        else:
            clusters[-1].append(y)
    # Name stories relative to the floor closest to 0 (or lowest floor if all >= 0)
    medians = [round(sum(c) / len(c), 1) for c in clusters]
    ground_idx = min(range(len(medians)), key=lambda i: abs(medians[i]))
    floors = []
    for i, med in enumerate(medians):
        level = i - ground_idx + 1
        label = f"B{1 - level}" if level <= 0 else f"{level}F"
        floors.append(dict(
            index=i,
            level=level,
            label=label,
            minY=min(clusters[i]) - 60,
            maxY=max(clusters[i]) + step - 40,
            elevation=med,
        ))
    return floors
