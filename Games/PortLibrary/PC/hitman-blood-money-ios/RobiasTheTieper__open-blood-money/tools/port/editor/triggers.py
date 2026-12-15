import math
from pathlib import Path

from tools.port.editor.mission_logic import lua_table
from tools.port.editor import cameras, pickups, sound
from tools.port.editor.project import release_names, valid_id

EFFECTS = ("info", "warning", "required", "optional", "fail")
LIGHT_ACTIONS = ("light_on", "light_off", "light_toggle")
DOOR_ACTIONS = ("open", "close", "lock", "unlock")
OBJECTIVES = ("required", "optional")
ACTORS = ("Guard", "Worker", "Target")


def volumes(project):
    return [o for o in project["objects"] if o.get("kind") == "Trigger"]


def needs_script(project):
    from tools.port.editor import sandbox
    from tools.port.editor.lighting import dynamic
    return bool(pickups.items(project) or volumes(project) or dynamic(project) or sound.emitters(project) or cameras.shots(project) or sandbox.needs_script(project))


def validate_action(item, name, effects, new_world):
    from tools.port.editor.doors import source_path
    if item.get("effect", "info") not in effects:
        raise ValueError(f"{name} needs an action supported by this mission.")
    if item.get("effect") == "change_outfit":
        pickups.validate_choice(item, "outfit", pickups.OUTFITS, "an outfit")
    if "doorSource" in item and (new_world or not source_path(item["doorSource"]) or item.get("doorId")):
        raise ValueError(f"{name} needs one compatible mission door.")
    for field in ("doorId", "cameraId", "soundId", "lightId"):
        if field in item and not valid_id(item[field]):
            raise ValueError(f"{name} needs a valid linked object.")


def validate_trigger(item, new_world):
    name = item["name"]
    effect = item.get("effect", "info")
    linked = ("change_outfit", *cameras.ACTIONS, *sound.ACTIONS, *LIGHT_ACTIONS, *DOOR_ACTIONS)
    validate_action(item, name, (*linked, *(EFFECTS if new_world else EFFECTS[:2])), new_world)
    for field, choices in (("requiredItem", pickups.ITEMS), ("requiredOutfit", pickups.OUTFITS)):
        if field in item:
            pickups.validate_choice(item, field, choices, "a supported player requirement")
            if item.get("subject", "player") != "player":
                raise ValueError(f"Choose the player as the subject of the equipment check in {name}.")
    outputs = item.get("outputs", [])
    if not isinstance(outputs, list) or len(outputs) > 16:
        raise ValueError(f"{name} can run up to 16 linked actions.")
    if effect == "fail" and outputs:
        raise ValueError(f"{name} ends the mission before linked actions can run.")
    for slot, action in enumerate(outputs, 1):
        if not isinstance(action, dict):
            raise ValueError(f"Choose an action for output {slot} in {name}.")
        validate_action(action, f"{name} output {slot}", linked, new_world)
        delay = action.get("delay", 0)
        if type(delay) not in (int, float) or not 0 <= delay <= 300:
            raise ValueError(f"Choose an output delay of zero to 300 seconds in {name}.")
    if "requires" in item and not valid_id(item["requires"]):
        raise ValueError(f"Choose a prerequisite trigger for {name}.")
    if item.get("edge") == "use":
        if item.get("subject", "player") != "player":
            raise ValueError(f"Only the player can use the prompt in {name}.")
        prompt = item.get("prompt", name)
        if not isinstance(prompt, str) or not prompt.strip() or not prompt.isprintable() or len(prompt.encode("utf-8")) > 90:
            raise ValueError(f"Give {name} an interaction prompt of 1 to 90 UTF-8 bytes.")
        if item.get("key", "E") not in ("E", "F"):
            raise ValueError(f"Choose E or F for {name}.")
    for field, limit in (("message", 180), ("detail", 800)):
        value = item.get(field, "")
        if field == "detail" and not value:
            continue
        if not isinstance(value, str) or not value.strip() or not value.isprintable() or len(value.encode("utf-8")) > limit:
            raise ValueError(f"{item['name']} needs printable {field} text of up to {limit} UTF-8 bytes.")
    if item.get("subject", "player") != "player" and not valid_id(item.get("subject")):
        raise ValueError(f"{item['name']} needs a player or actor reference.")
    if item.get("edge", "enter") not in ("enter", "leave", "use") or item.get("frequency", "once") not in ("once", "repeat"):
        raise ValueError(f"{item['name']} needs an enter or leave event and a valid repeat setting.")
    if effect in (*OBJECTIVES, "fail") and item.get("frequency", "once") != "once":
        raise ValueError(f"{item['name']} can complete a mission action only once.")


def objective_rows(project):
    rows = []
    for item in volumes(project):
        if item.get("effect") in OBJECTIVES:
            rows.append(dict(who=item["name"], objective=item["message"], detail=item.get("detail") or item["message"],
                             type="O" if item["effect"] == "optional" else "R"))
    return rows


def failure_key(project, item):
    return release_names(project)["code"] + "/Editor/Failures/" + item["id"]


def script_path(level_id):
    return "levels/" + level_id + "/editor-events.lua"


def prerequisite_issue(item, by_id):
    seen = set()
    ref = item
    while ref.get("requires"):
        if ref["id"] in seen:
            return "The prerequisite triggers form a cycle."
        seen.add(ref["id"])
        ref = by_id.get(ref["requires"])
        if not ref:
            return "The prerequisite trigger was removed."
    return ""


def action_link(action, panels, lamps, sounds, shots, stock=None):
    effect = action.get("effect", "info")
    if effect == "change_outfit":
        return dict(outfit=pickups.OUTFITS[action["outfit"]])
    if effect in DOOR_ACTIONS and action.get("doorSource"):
        if stock is not None and action["doorSource"] not in stock:
            raise ValueError("Choose a mission door on this disc.")
        return dict(door=action["doorSource"], stockDoor=True)
    for effects, field, values, label in ((DOOR_ACTIONS, "door", panels, "fitted door"), (LIGHT_ACTIONS, "light", lamps, "dynamic light"),
                                         (sound.ACTIONS, "sound", sounds, "sound emitter"), (cameras.ACTIONS, "camera", shots, "camera")):
        if effect in effects:
            key = action.get(field + "Id")
            if key not in values:
                raise ValueError("Choose a " + label + " for this action.")
            return {field: panels[key] if field == "door" and isinstance(panels, dict) else key}
    return {}


def trigger_script(project, contract=False, level_id=None, rooms=None, telemetry_file=""):
    from tools.port.editor.gallery import actor_name
    actors = {}
    for index, item in enumerate(project["objects"], 1):
        if item["kind"] in ACTORS and item.get("id"):
            actors[item["id"]] = actor_name(item) if project.get("mode") == "new-world" else f"Editor_{item['kind']}_{index}"
    objective = sum(o["kind"] == "Target" for o in project["objects"])
    from tools.port.editor.doors import fitted
    panels = {d["id"]: d["name"] for d in fitted(project)}
    from tools.port.editor import lighting
    lamps = {o["id"] for o in lighting.dynamic(project)}
    sounds = {o["id"] for o in sound.emitters(project)}
    shots = {o["id"] for o in cameras.shots(project)}
    entries = []
    by_id = {o["id"]: o for o in volumes(project)}
    for item in volumes(project):
        angle = math.radians(item["yaw"])
        ref = item.get("subject", "player")
        if ref != "player" and ref not in actors:
            raise ValueError(f"Choose an actor for {item['name']}. Its referenced actor was removed.")
        effect = item.get("effect", "info")
        row = dict(id=item["id"], subject=actors.get(ref, ""), effect=effect, text=item["message"],
                   leave=item.get("edge") == "leave", once=item.get("frequency", "once") == "once",
                   x=item["x"], y=item["y"], z=item["z"], width=item["width"]/2, length=item["length"]/2,
                   height=item["height"], cosine=math.cos(angle), sine=math.sin(angle))
        issue = prerequisite_issue(item, by_id)
        if issue:
            raise ValueError(f"{item['name']}: {issue}")
        row.update(action_link(item, panels, lamps, sounds, shots))
        row.update(pickups.conditions(item))
        if item.get("requires"):
            row["requires"] = item["requires"]
        if item.get("edge") == "use":
            row.update(prompt=item.get("prompt", item["name"]), key=item.get("key", "E"))
        if item.get("outputs"):
            row["outputs"] = [dict(effect=a["effect"], delay=a.get("delay", 0), **action_link(a, panels, lamps, sounds, shots)) for a in item["outputs"]]
        if effect == "fail":
            row["locale"] = failure_key(project, item)
        if effect in OBJECTIVES:
            objective += 1
            row["objective"] = objective
        entries.append(row)
    prefix = "" if contract else "local editorContract = nil\n"
    if pickups.items(project):
        prefix += pickups.script(project) + "\n"
    if shots:
        prefix += cameras.script(project, actors) + "\n"
    if sounds:
        prefix += sound.script(project, level_id or release_names(project)["level_id"], rooms or {}) + "\n"
    if lamps:
        prefix += lighting.script(project) + "\n"
    from tools.port.editor import sandbox
    if sandbox.needs_script(project):
        prefix += sandbox.script(project, telemetry_file=telemetry_file) + "\n"
    if not entries:
        return prefix
    body = Path(__file__).with_name("triggers.lua").read_text(encoding="utf-8")
    return prefix + "local triggers = " + lua_table(entries) + "\n" + body

