"""Hitman: Blood Money stealth sandbox entities, mission rules, atmosphere, and actor overrides.

Supports both campaign-patch (all 14 disc missions) and new-world custom missions via obm Lua:
- Disguise: world-placed cloth bundle / outfit pickup
- SecurityCamera: sweeping CCTV camera with raycast detection, alarms, and VCR/FuseBox links
- Container: body storage crate / dumpster / hiding closet / freezer
- Climbable: vertical traversal guide (ladder, drainpipe, balcony, window)
- Device: FuseBox (blackout + camera shutdown), VCR (erase tape), KeycardReader, SabotageRig, AlarmPanel
- Actor gameplay overrides: role, enforcer, weapon, health
- Mission rules (Suit Only, No Witnesses, No Bodies Found, No Alarms, Time Limit), weather/atmosphere,
  per-room stealth zone enforcement in new-world, and optional custom Lua hook.
"""

import math
from pathlib import Path

from tools.port.editor import pickups
from tools.port.editor.mission_logic import lua_table
from tools.port.editor.project import valid_id
from tools.port.editor.zones import ROOM_ZONES

SANDBOX_KINDS = ("Disguise", "SecurityCamera", "Container", "Climbable", "Device", "Accident", "Elevator")

CONTAINER_STYLES = ("Crate", "Dumpster", "Closet", "Freezer")
CLIMB_TYPES = ("Ladder", "Drainpipe", "Balcony", "Window")
DEVICE_TYPES = ("FuseBox", "VCR", "KeycardReader", "SabotageRig", "AlarmPanel")
ACCIDENT_TYPES = ("FallingRig", "PoisonSpot", "PushLedge", "GasLeak", "ElectricPuddle")
CAMERA_ALERTS = ("alarm", "warning", "fail")
ACTOR_ROLES = ("guard", "police", "civilian", "vip", "target", "optional_target")
ACTOR_BEHAVIORS = ("patrol", "escort", "conversation", "schedule")
WEATHERS = ("none", "rain", "snow", "ash")
TIMES_OF_DAY = ("day", "sunset", "night", "overcast")
SHADER_PRESETS = ("none", "thermal", "nightvision", "sincity", "crt", "comic")

DEFAULT_ZONE_DISGUISES = {
    "Public": ["Suit", "Winery worker", "Television crew", "Vineyard guard", "Chilean militia"],
    "Staff": ["Winery worker", "Vineyard guard", "Chilean militia"],
    "Guarded": ["Vineyard guard", "Chilean militia"],
    "Restricted": ["Chilean militia"],
    "Forbidden": [],
}


def items(project):
    return [o for o in project["objects"] if o.get("kind") in SANDBOX_KINDS]


def _actor_scene_map(project):
    from tools.port.editor.gallery import actor_name
    new_world = project.get("mode") == "new-world"
    mapping = {}
    for index, item in enumerate(project["objects"], 1):
        if item.get("kind") in ("Guard", "Worker", "Target") and item.get("id"):
            mapping[item["id"]] = actor_name(item) if new_world else f"Editor_{item['kind']}_{index}"
    return mapping


def _actor_overrides(project):
    scene_map = _actor_scene_map(project)
    rows = []
    for item in project["objects"]:
        if item.get("kind") not in ("Guard", "Worker", "Target"):
            continue
        keys = ("role", "enforcer", "weapon", "health", "behavior", "escortTargetId", "partnerId", "dialogueTopic", "visionRange", "visionFov")
        if not any(k in item for k in keys):
            continue
        scene_name = scene_map.get(item.get("id", ""), item.get("name", ""))
        row = dict(id=item.get("id", ""), name=scene_name)
        if "role" in item:
            row["role"] = item["role"]
        if "enforcer" in item:
            row["enforcer"] = bool(item["enforcer"])
        if item.get("weapon"):
            row["weapon"] = item["weapon"]
        if "health" in item:
            row["health"] = int(item["health"])
        if item.get("behavior") and item["behavior"] != "patrol":
            row["behavior"] = item["behavior"]
        if item.get("escortTargetId"):
            row["escortTarget"] = scene_map.get(item["escortTargetId"], item["escortTargetId"])
        if item.get("partnerId"):
            row["partner"] = scene_map.get(item["partnerId"], item["partnerId"])
        if item.get("dialogueTopic"):
            row["dialogueTopic"] = item["dialogueTopic"]
        if "visionRange" in item:
            row["visionRange"] = float(item["visionRange"])
        if "visionFov" in item:
            row["visionFov"] = float(item["visionFov"])
        rows.append(row)
    return rows


def has_new_world_zones(project):
    if project.get("mode") != "new-world":
        return False
    return any(o.get("kind") == "Room" and o.get("zone", "Public") != "Public" for o in project["objects"])


def needs_script(project):
    rules = project.get("missionRules") or {}
    atmo = project.get("atmosphere") or {}
    return bool(
        items(project)
        or _actor_overrides(project)
        or has_new_world_zones(project)
        or any(rules.get(k) for k in ("suitOnly", "noWitnesses", "noBodiesFound", "noAlarms", "timeLimit"))
        or (atmo.get("weather", "none") != "none")
        or (atmo.get("shaderPreset", "none") != "none")
        or (atmo.get("timeOfDay", "day") != "day")
        or atmo.get("ambientTint")
        or atmo.get("difficulty")
        or (project.get("customLua") or "").strip()
    )


def _valid_text(value, limit=90):
    return isinstance(value, str) and bool(value.strip()) and value.isprintable() and len(value.encode("utf-8")) <= limit


def validate_item(item, project):
    kind = item["kind"]
    name = item["name"]
    if project["version"] != 2 or not valid_id(item.get("id")):
        raise ValueError(f"{name} needs a version 2 project with stable object IDs.")

    if kind == "Disguise":
        outfit = item.get("outfit")
        if not isinstance(outfit, str) or not outfit.strip() or len(outfit) > 96:
            raise ValueError(f"{name} needs a disguise outfit.")
        if "oneShot" in item and not isinstance(item["oneShot"], bool):
            raise ValueError(f"{name} needs a valid single-use setting.")
        if "prompt" in item and not _valid_text(item["prompt"], 90):
            raise ValueError(f"{name} needs a printable prompt up to 90 bytes.")

    elif kind == "SecurityCamera":
        for field, lo, hi in (("range", 150, 4000), ("fov", 15, 120), ("pitch", -45, 80), ("sweepAngle", 0, 120),
                              ("sweepSpeed", 0, 90), ("alertDelay", 0.1, 15.0)):
            val = item.get(field)
            if val is not None and (type(val) not in (int, float) or not math.isfinite(val) or not lo <= val <= hi):
                raise ValueError(f"{name} {field} must be between {lo} and {hi}.")
        if item.get("alertAction", "alarm") not in CAMERA_ALERTS:
            raise ValueError(f"{name} needs a valid alert action (alarm, warning, or fail).")
        if item.get("recorderId") and not valid_id(item["recorderId"]):
            raise ValueError(f"{name} needs a valid linked device ID.")

    elif kind == "Container":
        if item.get("style", "Crate") not in CONTAINER_STYLES:
            raise ValueError(f"{name} needs a supported container style ({', '.join(CONTAINER_STYLES)}).")
        cap = item.get("capacity", 2)
        if type(cap) is not int or not 1 <= cap <= 4:
            raise ValueError(f"{name} capacity must be 1 to 4 bodies.")
        if "allowPlayerHide" in item and not isinstance(item["allowPlayerHide"], bool):
            raise ValueError(f"{name} needs a valid player-hide setting.")

    elif kind == "Climbable":
        if item.get("climbType", "Ladder") not in CLIMB_TYPES:
            raise ValueError(f"{name} needs a supported climbable type ({', '.join(CLIMB_TYPES)}).")
        h = item.get("height", 340)
        w = item.get("width", 90)
        if type(h) not in (int, float) or not 100 <= h <= 2000:
            raise ValueError(f"{name} climb height must be 100 to 2000 cm.")
        if type(w) not in (int, float) or not 40 <= w <= 600:
            raise ValueError(f"{name} width must be 40 to 600 cm.")
        if "bidirectional" in item and not isinstance(item["bidirectional"], bool):
            raise ValueError(f"{name} needs a valid bidirectional setting.")

    elif kind == "Device":
        dtype = item.get("deviceType", "FuseBox")
        if dtype not in DEVICE_TYPES:
            raise ValueError(f"{name} needs a supported device type ({', '.join(DEVICE_TYPES)}).")
        for field in ("targetDoorId", "targetLightId"):
            if item.get(field) and not valid_id(item[field]):
                raise ValueError(f"{name} needs a valid linked target ID.")
        if "radius" in item and (type(item["radius"]) not in (int, float) or not 50 <= item["radius"] <= 3000):
            raise ValueError(f"{name} effect radius must be 50 to 3000 cm.")
        if "requiredItem" in item and item["requiredItem"] and not _valid_text(item["requiredItem"], 96):
            raise ValueError(f"{name} needs a valid required key/item.")

    elif kind == "Accident":
        atype = item.get("accidentType", "FallingRig")
        if atype not in ACCIDENT_TYPES:
            raise ValueError(f"{name} needs a supported accident type ({', '.join(ACCIDENT_TYPES)}).")
        rad = item.get("radius", 220)
        if type(rad) not in (int, float) or not 60 <= rad <= 1200:
            raise ValueError(f"{name} hazard radius must be 60 to 1200 cm.")
        dh = item.get("dropHeight", 280)
        if type(dh) not in (int, float) or not 120 <= dh <= 1200:
            raise ValueError(f"{name} drop height must be 120 to 1200 cm.")
        for field in ("linkedTargetId", "triggerDeviceId"):
            if item.get(field) and not valid_id(item[field]):
                raise ValueError(f"{name} needs a valid linked object ID.")
        if "requiredItem" in item and item["requiredItem"] and not _valid_text(item["requiredItem"], 96):
            raise ValueError(f"{name} needs a valid required item.")
        if "armed" in item and not isinstance(item["armed"], bool):
            raise ValueError(f"{name} needs a valid armed state.")

    elif kind == "Elevator":
        floors = item.get("floors", [0, 340])
        if (not isinstance(floors, list) or not 2 <= len(floors) <= 12
                or any(type(f) not in (int, float) or not math.isfinite(f) or abs(f) > 50000 for f in floors)):
            raise ValueError(f"{name} needs between 2 and 12 finite floor elevations.")
        if len({round(f, 1) for f in floors}) < 2:
            raise ValueError(f"{name} needs at least two distinct floor elevations.")
        for field, lo, hi in (("width", 100, 500), ("depth", 100, 500), ("speed", 50, 800)):
            val = item.get(field)
            if val is not None and (type(val) not in (int, float) or not lo <= val <= hi):
                raise ValueError(f"{name} {field} must be between {lo} and {hi}.")
        if "hasRoofHatch" in item and not isinstance(item["hasRoofHatch"], bool):
            raise ValueError(f"{name} needs a valid roof hatch toggle.")
        if "lockedItem" in item and item["lockedItem"] and not _valid_text(item["lockedItem"], 96):
            raise ValueError(f"{name} needs a valid keycard/item name.")


def validate_actor_extras(item):
    name = item["name"]
    if "role" in item and item["role"] not in ACTOR_ROLES:
        raise ValueError(f"{name} needs a valid actor role ({', '.join(ACTOR_ROLES)}).")
    if "enforcer" in item and not isinstance(item["enforcer"], bool):
        raise ValueError(f"{name} needs a valid enforcer toggle.")
    if "weapon" in item and item["weapon"] is not None:
        if not isinstance(item["weapon"], str) or len(item["weapon"]) > 96:
            raise ValueError(f"{name} needs a valid weapon template name.")
    if "health" in item:
        hp = item["health"]
        if type(hp) is not int or not 1 <= hp <= 5000:
            raise ValueError(f"{name} health must be between 1 and 5000.")
    if "behavior" in item and item["behavior"] not in ACTOR_BEHAVIORS:
        raise ValueError(f"{name} needs a valid AI behavior ({', '.join(ACTOR_BEHAVIORS)}).")
    for field in ("escortTargetId", "partnerId"):
        if item.get(field) and not valid_id(item[field]):
            raise ValueError(f"{name} needs a valid linked actor ID.")
    if "dialogueTopic" in item and item["dialogueTopic"] and not _valid_text(item["dialogueTopic"], 120):
        raise ValueError(f"{name} dialogue topic must be printable text up to 120 bytes.")
    if "visionRange" in item:
        vr = item["visionRange"]
        if type(vr) not in (int, float) or not 100 <= vr <= 3000:
            raise ValueError(f"{name} vision range must be 100 to 3000 cm.")
    if "visionFov" in item:
        vf = item["visionFov"]
        if type(vf) not in (int, float) or not 20 <= vf <= 160:
            raise ValueError(f"{name} vision FOV must be 20 to 160 degrees.")


def validate_project_extras(project):
    rules = project.get("missionRules")
    if rules is not None:
        if not isinstance(rules, dict):
            raise ValueError("Mission rules must be a mapping.")
        for flag in ("suitOnly", "noWitnesses", "noBodiesFound", "noAlarms", "failOnRuleBreak"):
            if flag in rules and not isinstance(rules[flag], bool):
                raise ValueError(f"Mission rule {flag} must be true or false.")
        if "timeLimit" in rules:
            tl = rules["timeLimit"]
            if type(tl) not in (int, float) or not 0 <= tl <= 7200:
                raise ValueError("Mission time limit must be between 0 and 7200 seconds.")

    atmo = project.get("atmosphere")
    if atmo is not None:
        if not isinstance(atmo, dict):
            raise ValueError("Atmosphere settings must be a mapping.")
        if atmo.get("weather", "none") not in WEATHERS:
            raise ValueError("Choose none, rain, snow, or ash for mission weather.")
        if atmo.get("timeOfDay", "day") not in TIMES_OF_DAY:
            raise ValueError("Choose day, sunset, night, or overcast for time of day.")
        wi = atmo.get("weatherIntensity", 0.6)
        if type(wi) not in (int, float) or not 0 <= wi <= 1:
            raise ValueError("Weather intensity must be between 0 and 1.")
        if atmo.get("shaderPreset", "none") not in SHADER_PRESETS:
            raise ValueError("Choose a supported visual shader preset.")
        if "ambientTint" in atmo and atmo["ambientTint"] is not None:
            tint = atmo["ambientTint"]
            if not isinstance(tint, list) or len(tint) != 3 or any(type(v) not in (int, float) or not 0 <= v <= 2 for v in tint):
                raise ValueError("Ambient tint must be three RGB multipliers between 0 and 2.")
        if "difficulty" in atmo and atmo["difficulty"] is not None:
            if not isinstance(atmo["difficulty"], dict):
                raise ValueError("Difficulty tuning must be a mapping.")

    if "zoneDisguises" in project and project["zoneDisguises"] is not None:
        zd = project["zoneDisguises"]
        if not isinstance(zd, dict):
            raise ValueError("Zone disguise rules must map zone names to outfit lists.")
        for z, outfits in zd.items():
            if z not in ROOM_ZONES or not isinstance(outfits, list) or any(not isinstance(o, str) for o in outfits):
                raise ValueError(f"Zone disguise rule for {z} needs a valid zone and list of outfits.")

    if "intelHints" in project and project["intelHints"] is not None:
        hints = project["intelHints"]
        if not isinstance(hints, list) or len(hints) > 12 or any(not _valid_text(h, 240) for h in hints):
            raise ValueError("Intel hints must be up to 12 printable lines of 240 bytes each.")

    if "customLua" in project and project["customLua"] is not None:
        if not isinstance(project["customLua"], str) or len(project["customLua"].encode("utf-8")) > 65536:
            raise ValueError("Custom mission Lua hook must be UTF-8 text up to 64 KB.")


def _resolve_outfit_template(label, mission_outfits=None):
    if label in pickups.OUTFITS:
        return pickups.OUTFITS[label]
    if mission_outfits and label in mission_outfits:
        entry = mission_outfits[label]
        return entry["template"] if isinstance(entry, dict) else entry
    return label


def _resolve_item_template(label, mission_items=None):
    if not label:
        return ""
    if label in pickups.ITEMS:
        return pickups.ITEMS[label]
    if mission_items and label in mission_items:
        entry = mission_items[label]
        return entry["template"] if isinstance(entry, dict) else entry
    return label


def script(project, mission_items=None, mission_outfits=None, telemetry_file=""):
    """Compile stealth sandbox entities, accidents, elevators, actor AI, rules, zones, and atmosphere to Lua."""
    from tools.port.editor.doors import fitted
    panels = {d["id"]: d["name"] for d in fitted(project)}
    scene_map = _actor_scene_map(project)

    disguises = []
    sec_cams = []
    containers = []
    climbables = []
    devices = []
    accidents = []
    elevators = []

    for o in items(project):
        kind = o["kind"]
        if kind == "Disguise":
            tpl = _resolve_outfit_template(o["outfit"], mission_outfits)
            disguises.append(dict(
                id=o["id"], name=o["name"], x=o["x"], y=o["y"], z=o["z"], yaw=o["yaw"],
                outfit=tpl, outfitLabel=o["outfit"], oneShot=bool(o.get("oneShot", False)),
                prompt=o.get("prompt") or f"Wear {o['outfit']}",
            ))
        elif kind == "SecurityCamera":
            sec_cams.append(dict(
                id=o["id"], name=o["name"], x=o["x"], y=o["y"], z=o["z"], yaw=o["yaw"],
                range=o.get("range", 900), fov=o.get("fov", 55), pitch=o.get("pitch", 25),
                sweepAngle=o.get("sweepAngle", 35), sweepSpeed=o.get("sweepSpeed", 18),
                alertDelay=o.get("alertDelay", 1.5), alertAction=o.get("alertAction", "alarm"),
                recorderId=o.get("recorderId", ""),
            ))
        elif kind == "Container":
            containers.append(dict(
                id=o["id"], name=o["name"], x=o["x"], y=o["y"], z=o["z"], yaw=o["yaw"],
                style=o.get("style", "Crate"), capacity=int(o.get("capacity", 2)),
                allowPlayerHide=bool(o.get("allowPlayerHide", o.get("style") == "Closet")),
            ))
        elif kind == "Climbable":
            climbables.append(dict(
                id=o["id"], name=o["name"], x=o["x"], y=o["y"], z=o["z"], yaw=o["yaw"],
                climbType=o.get("climbType", "Ladder"), height=o.get("height", 340),
                width=o.get("width", 90), bidirectional=bool(o.get("bidirectional", True)),
            ))
        elif kind == "Device":
            req_label = o.get("requiredItem", "")
            devices.append(dict(
                id=o["id"], name=o["name"], x=o["x"], y=o["y"], z=o["z"], yaw=o["yaw"],
                deviceType=o.get("deviceType", "FuseBox"),
                radius=o.get("radius", 600),
                requiredItem=_resolve_item_template(req_label, mission_items),
                requiredLabel=req_label,
                targetDoor=panels.get(o.get("targetDoorId", ""), o.get("targetDoorSource", "")),
                targetLightId=o.get("targetLightId", ""),
                lethal=bool(o.get("lethal", o.get("deviceType") == "SabotageRig")),
            ))
        elif kind == "Accident":
            req_label = o.get("requiredItem", "")
            accidents.append(dict(
                id=o["id"], name=o["name"], x=o["x"], y=o["y"], z=o["z"], yaw=o["yaw"],
                accidentType=o.get("accidentType", "FallingRig"),
                radius=float(o.get("radius", 220)),
                dropHeight=float(o.get("dropHeight", 280)),
                linkedTarget=scene_map.get(o.get("linkedTargetId", ""), ""),
                triggerDeviceId=o.get("triggerDeviceId", ""),
                requiredItem=_resolve_item_template(req_label, mission_items),
                requiredLabel=req_label,
                armed=bool(o.get("armed", False)),
            ))
        elif kind == "Elevator":
            lock_label = o.get("lockedItem", "")
            elevators.append(dict(
                id=o["id"], name=o["name"], x=o["x"], y=o["y"], z=o["z"], yaw=o["yaw"],
                floors=sorted(float(f) for f in (o.get("floors") or [o["y"], o["y"] + 340])),
                width=float(o.get("width", 180)),
                depth=float(o.get("depth", 180)),
                speed=float(o.get("speed", 220)),
                hasRoofHatch=bool(o.get("hasRoofHatch", True)),
                lockedItem=_resolve_item_template(lock_label, mission_items),
                lockedLabel=lock_label,
            ))

    room_zones = []
    if has_new_world_zones(project):
        zd = project.get("zoneDisguises") or DEFAULT_ZONE_DISGUISES
        for o in project["objects"]:
            if o.get("kind") != "Room":
                continue
            zname = o.get("zone", "Public")
            if zname == "Public":
                continue
            allowed_labels = zd.get(zname, [])
            allowed_prefixes = []
            for lbl in allowed_labels:
                tpl = _resolve_outfit_template(lbl, mission_outfits)
                allowed_prefixes.append(tpl if lbl == "Suit" else (tpl[:-2] if tpl.endswith(("_01", "_02")) else tpl))
            room_zones.append(dict(
                name=o["name"], zone=zname,
                x0=o["x"] - o["length"] / 2, x1=o["x"] + o["length"] / 2,
                z0=o["z"] - o["width"] / 2, z1=o["z"] + o["width"] / 2,
                y0=o["y"] - 10, y1=o["y"] + o["height"],
                allowed=allowed_prefixes,
            ))

    config = dict(
        disguises=disguises,
        cameras=sec_cams,
        containers=containers,
        climbables=climbables,
        devices=devices,
        accidents=accidents,
        elevators=elevators,
        actorOverrides=_actor_overrides(project),
        roomZones=room_zones,
        rules=project.get("missionRules") or {},
        atmosphere=project.get("atmosphere") or {},
        telemetryFile=str(telemetry_file or ""),
    )

    body = Path(__file__).with_name("sandbox.lua").read_text(encoding="utf-8")
    out = "local editorSandbox = " + lua_table(config) + "\n" + body
    custom = (project.get("customLua") or "").strip()
    if custom:
        out += "\n-- Custom mission Lua hook\n" + custom + "\n"
    return out

