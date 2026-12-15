import copy
import math
import uuid

from tools.port.editor import sound, surfaces
from tools.port.editor.project import valid_id

KINDS = ("Pickup", "Camera", "Crate", "Guard", "Sound", "Light", "Prop", "Trigger", "Wall", "Worker")
MISSING = object()


def member_pose(item, pivot, local):
    x, y, z, yaw = pivot
    angle = math.radians(-yaw if local else yaw)
    cs, sn = math.cos(angle), math.sin(angle)

    def point(px, py, pz):
        if local:
            px, py, pz = px - x, py - y, pz - z
        tx, tz = px * cs - pz * sn, px * sn + pz * cs
        if not local:
            tx, py, tz = tx + x, py + y, tz + z
        return [round(tx, 7), round(py, 7), round(tz, 7)]

    item = copy.deepcopy(item)
    item["x"], item["y"], item["z"] = point(item["x"], item["y"], item["z"])
    item["yaw"] = round(item["yaw"] + (-yaw if local else yaw), 7)
    for action in item.get("stopActions", {}).values():
        if "yaw" in action:
            action["yaw"] = round(action["yaw"] + (-yaw if local else yaw), 7)
    if "route" in item:
        item["route"] = [point(*p) for p in item["route"]]
    return item


def remap_record(record, ids):
    for row in [record, *record.get("outputs", [])]:
        for field in ("id", "doorId", "lightId", "soundId", "cameraId", "track", "subject", "requires"):
            if row.get(field) in ids:
                row[field] = ids[row[field]]


def local_member(item, instance):
    ids = {identity: key for key, identity in instance["members"].items()}
    record = member_pose(item, instance["pivot"], True)
    remap_record(record, ids)
    record.pop("actorKey", None)
    record.pop("autoplay", None)
    record.pop("layer", None)
    return record


def world_member(record, instance):
    item = member_pose(record, instance["pivot"], False)
    remap_record(item, instance["members"])
    return item


def equal(previous, current):
    if isinstance(previous, list) and isinstance(current, list):
        return len(previous) == len(current) and all(equal(a, b) for a, b in zip(previous, current))
    if type(previous) in (int, float) and type(current) in (int, float):
        return abs(previous - current) < .00001
    return current == previous


def merge_overrides(previous, edited, current):
    if isinstance(previous, dict) and isinstance(edited, dict) and isinstance(current, dict):
        merged = {}
        for k in dict.fromkeys((*edited, *current)):
            result = merge_overrides(previous.get(k, MISSING), edited.get(k, MISSING), current.get(k, MISSING))
            if result is not MISSING:
                merged[k] = result
        return merged
    return edited if equal(previous, current) else current


def unique_name(label, used):
    name = label
    n = 2
    while name.casefold() in used:
        suffix = f" {n}"
        name = label[:64 - len(suffix)] + suffix
        n += 1
    used.add(name.casefold())
    return name


def check_name(name, library, skip=None):
    if not isinstance(name, str) or not name.strip() or not name.isprintable() or len(name) > 64:
        raise ValueError("Give the prefab a printable name of up to 64 characters.")
    if any(k != skip and a["name"].casefold() == name.casefold() for k, a in library.items()):
        raise ValueError("This project already has a prefab with that name.")


def validate(project):
    library = project.get("prefabs", {})
    instances = project.get("prefabInstances", {})
    if not isinstance(library, dict) or not isinstance(instances, dict):
        raise ValueError("The prefab library and its instances must be objects.")
    if not library and not instances:
        return
    if project["version"] != 2:
        raise ValueError("Prefabs require a version 2 project.")
    names, fields, bound = set(), {}, set()
    objects = {o.get("id"): o for o in project["objects"]}
    for key, asset in library.items():
        if not valid_id(key) or not isinstance(asset, dict):
            raise ValueError("Invalid prefab identity.")
        name, members = asset.get("name"), asset.get("members")
        check_name(name, {})
        if name.casefold() in names:
            raise ValueError("Prefab names must be unique.")
        names.add(name.casefold())
        if not isinstance(members, list) or not 1 <= len(members) <= 500:
            raise ValueError(f"{name} needs between 1 and 500 members.")
        fields[key] = {}
        for m in members:
            if (not isinstance(m, dict) or not valid_id(m.get("id")) or m["id"] in fields[key]
                    or m.get("kind") not in KINDS or "actorKey" in m or "source" in m):
                raise ValueError(f"{name} has an invalid member.")
            fields[key][m["id"]] = m["kind"]
    for key, instance in instances.items():
        if not valid_id(key) or not isinstance(instance, dict) or not valid_id(instance.get("prefab")) or instance["prefab"] not in fields:
            raise ValueError("An instance refers to a missing prefab.")
        pivot, mapping = instance.get("pivot"), instance.get("members")
        if not isinstance(pivot, list) or len(pivot) != 4 or any(type(v) not in (int, float) or not math.isfinite(v) for v in pivot):
            raise ValueError("A prefab instance needs a finite position and rotation.")
        types = fields[instance["prefab"]]
        if not isinstance(mapping, dict) or set(mapping) != set(types):
            raise ValueError("A prefab instance has inconsistent member IDs.")
        for member, identity in mapping.items():
            kind = objects[identity]["kind"] if valid_id(identity) and identity in objects else types[member]
            if not valid_id(identity) or identity in bound or kind != types[member] and {kind, types[member]} != {"Guard", "Worker"}:
                raise ValueError("A prefab member must belong to a single instance and retain its object type.")
            bound.add(identity)


def create(project, ids, name):
    library = project.setdefault("prefabs", {})
    instances = project.setdefault("prefabInstances", {})
    check_name(name, library)
    bound = {identity for instance in instances.values() for identity in instance["members"].values()}
    objects = {o["id"]: o for o in project["objects"]}
    if not ids or any(k not in objects or objects[k]["kind"] not in KINDS or k in bound for k in ids):
        raise ValueError("Choose unlinked walls, props, crates, lights, guards, workers or triggers.")
    pivot = objects[ids[-1]]
    asset, instance = uuid.uuid4().hex, uuid.uuid4().hex
    entry = dict(prefab=asset, members={uuid.uuid4().hex: k for k in ids}, pivot=[pivot["x"], pivot["y"], pivot["z"], 0])
    library[asset] = dict(name=name.strip(), members=[local_member(objects[k], entry) for k in ids])
    instances[instance] = entry
    return ids


def place(project, asset, pivot):
    record = project["prefabs"][asset]
    if len(project["objects"]) + len(record["members"]) > 500:
        raise ValueError("A project can hold up to 500 additions.")
    entry = dict(prefab=asset, pivot=pivot, members={m["id"]: uuid.uuid4().hex for m in record["members"]})
    project.setdefault("prefabInstances", {})[uuid.uuid4().hex] = entry
    used = {o["name"].casefold() for o in project["objects"]}
    for member in record["members"]:
        item = world_member(member, entry)
        item["name"] = unique_name(item["name"], used)
        project["objects"].append(item)
    return list(entry["members"].values())


def update(project, instance_id, revert=False):
    instances = project["prefabInstances"]
    source = instances[instance_id]
    definition = project["prefabs"][source["prefab"]]
    objects = project["objects"]
    by_id = {o["id"]: i for i, o in enumerate(objects)}
    used = {o["name"].casefold() for o in objects}
    for i, prev in enumerate(definition["members"]):
        member = prev["id"]
        original_id = source["members"][member]
        if not revert and original_id not in by_id:
            continue
        edited = prev if revert else local_member(objects[by_id[original_id]], source)
        edited["name"] = prev["name"]
        for key, target in instances.items():
            if target["prefab"] != source["prefab"] or (key == instance_id) != revert:
                continue
            object_id = target["members"][member]
            if object_id not in by_id:
                if revert:
                    restored = world_member(prev, target)
                    restored["name"] = unique_name(prev["name"], used)
                    objects.append(restored)
                continue
            index = by_id[object_id]
            current = objects[index]
            merged = edited if revert else merge_overrides(prev, edited, local_member(current, target))
            if not revert and prev["kind"] in ("Guard", "Worker") and (prev["kind"], prev.get("template")) != (current["kind"], current.get("template")):
                merged["kind"] = current["kind"]
                if "template" in current:
                    merged["template"] = current["template"]
                else:
                    merged.pop("template", None)
            item = world_member(merged, target)
            item["name"] = current["name"]
            if "layer" in current:
                item["layer"] = current["layer"]
            if "autoplay" in current:
                item["autoplay"] = current["autoplay"]
            if "actorKey" in current:
                item["actorKey"] = current["actorKey"]
            objects[index] = item
        definition["members"][i] = edited
    live = {o["id"] for o in objects}
    return [k for k in source["members"].values() if k in live]


def differences(previous, current, path=""):
    if isinstance(previous, dict) and isinstance(current, dict):
        fields = []
        for key in sorted(previous.keys() | current.keys()):
            if not path and key in ("id", "name"):
                continue
            fields.extend(differences(previous.get(key, MISSING), current.get(key, MISSING), path + "." + key if path else key))
        return fields
    return [] if equal(previous, current) else [path]


def overrides(project, instance_id):
    instance = project["prefabInstances"][instance_id]
    objects = {o["id"]: o for o in project["objects"]}
    rows = []
    for member in project["prefabs"][instance["prefab"]]["members"]:
        item = objects.get(instance["members"][member["id"]])
        fields = differences(member, local_member(item, instance)) if item else ["removed from this instance"]
        if fields:
            rows.append(dict(name=item["name"] if item else member["name"], fields=fields))
    return rows


def check_portable(asset):
    members = {m["id"] for m in asset["members"]}
    for m in asset["members"]:
        for row in [m, *m.get("outputs", [])]:
            for field in ("doorId","lightId","soundId","cameraId","track","subject","requires"):
                if row.get(field) not in (None, "player") and row[field] not in members:
                    raise ValueError(f'{m["name"]} has a link outside the prefab.')
            if row.get("doorSource"):
                raise ValueError(f'{m["name"]} refers to a mission door outside the prefab.')


def collect_assets(project, members):
    models = {
        o["asset"]: project["models"][o["asset"]]
        for o in members
        if o["kind"] == "Prop" and o["asset"] in project.get("models", {})
    }
    clips = {o["clip"] for o in members if o["kind"] == "Sound" and sound.content_key(o["clip"])}
    images = surfaces.image_keys(dict(objects=members))
    return dict(
        surfaceSources={k: project["surfaceSources"][k] for k in images},
        audioSources={k: project["audioSources"][k] for k in clips},
        models=models,
        modelSources={k: project["modelSources"][k] for k in models.values()},
    )


def bundle(project, key):
    asset = project["prefabs"][key]
    check_portable(asset)
    return dict(
        format="OpenBlood prefab", version=1, prefabId=key, prefab=asset, **collect_assets(project, asset["members"])
    )


def merge_assets(project, data, members):
    from tools.port.editor import imported

    imported.validate_library(data)
    images = data.get("surfaceSources", {})
    for member in members:
        surfaces.validate_faces(member)
    surfaces.validate_library(dict(objects=members, surfaceSources=images))
    audio = data.get("audioSources", {})
    sound.validate_library(dict(objects=members, audioSources=audio))
    models = project.get("models", {}).copy()
    sources = project.get("modelSources", {}).copy()
    aliases = {}
    referenced = {m.get("asset") for m in members if m["kind"] == "Prop"}
    if referenced - set(imported.ASSETS) != set(data.get("models", {})):
        raise ValueError("The file must contain the imported models used by these objects.")
    for name, checksum in data.get("models", {}).items():
        alias = next((k for k, v in models.items() if v == checksum), None)
        if not alias:
            alias = imported.short_name(name, models)
            models[alias] = checksum
            sources[checksum] = data["modelSources"][checksum]
        aliases[name] = alias
    for member in members:
        if member["kind"] == "Prop" and member.get("asset") in aliases:
            member["asset"] = aliases[member["asset"]]
    if images:
        project.setdefault("surfaceSources", {}).update(images)
    if audio:
        project.setdefault("audioSources", {}).update(audio)
    if models:
        project.update(models=models, modelSources=sources)


def import_bundle(project, data):
    if (
        not isinstance(data, dict)
        or data.get("format") != "OpenBlood prefab"
        or data.get("version") != 1
        or not valid_id(data.get("prefabId"))
        or not isinstance(data.get("prefab"), dict)
    ):
        raise ValueError("Choose a supported Open Blood Money prefab file.")
    key = data["prefabId"]
    asset = copy.deepcopy(data["prefab"])
    validate(dict(version=2, objects=[], prefabs={key: asset}))
    check_portable(asset)
    merge_assets(project,data,asset["members"])
    library = project.setdefault("prefabs", {})
    for existing, entry in library.items():
        if entry["members"] == asset["members"]:
            return existing
    if key in library:
        key = uuid.uuid4().hex
    asset["name"] = unique_name(asset["name"], {a["name"].casefold() for a in library.values()})
    library[key] = asset
    return key
