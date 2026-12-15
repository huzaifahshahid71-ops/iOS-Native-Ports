"""Mission text and sound for a scene built by build_scene.py.

build_scene.py calls apply(builder, out_dir) after it has placed the actors and objects.
The mission logic is Lua that the port runs while the level is loaded: a spec's "mission"
names it with "lua", and mission_script.py prepares the scene and puts the file in the mod
(docs/modding/levels/mission-script.md). This module holds what both need:

- apply_text writes the objectives, the target names, the briefing and the location text
  into the scene's .LOC under the campaign slot's level name (M01 for a scene in SCENES/M01);
- apply_sounds synthesises or reads WAV files and appends them to the scene's
  .SND/.WHD/.WAV with snd.add_sound;
- _into_room and _level_child move cloned objects (sound emitters, markers) into rooms.

A level script compiled with the script SDK (the spec's "script", shipped as
raw/SCRIPTCS/_GAMEREL/<module>.PS2) no longer runs: since 24 November 2026 the port runs
the scene scripts as native code built from src/scripts, and it loads no script module
from a mod. apply refuses such a spec.

docs/modding/levels/new-scene.md, "Mission logic, text and sound", describes the spec keys.
"""
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "tools" / "port"))
sys.path.insert(0, str(ROOT / "tools"))

from tools.port.scene import loc, snd, synth  # noqa: E402

OBJECTIVE_FIELDS = {"type": "Type", "who": "WhoOrWhat", "objective": "Objective", "detail": "ObjectiveDetail",
                    "age": "Age", "height": "Height", "weight": "Weight", "hair": "Hair"}


# --------------------------------------------------------------------------- text

def _remove(folder, name):
    folder.children = [c for c in folder.children if c.name.lower() != name.lower()]


def _folder(root, key):
    node = loc.lookup(root, key)
    if node is None or node.children is None:
        raise ValueError(f"LOC has no folder {key}")
    return node


def apply_text(loc_bytes, level, text, log):
    """Objectives, briefing, location and hints of `level` (the campaign slot's level name),
    and any other strings, written into the scene's LOC."""
    root = loc.parse(loc_bytes)
    base = f"{level}/MissionObjectives"
    objectives = _folder(root, base)
    # Our objectives replace the base level's: every numbered folder and the hints go.
    for child in list(objectives.children):
        if child.children is not None and (child.name.isdigit() or child.name == "Hints"):
            _remove(objectives, child.name)
    for number, entry in enumerate(text["objectives"], 1):
        for key, field in OBJECTIVE_FIELDS.items():
            if key in entry:
                loc.set_text(root, f"{base}/{number}/{field}", entry[key])
    for k, hint in enumerate(text.get("hints", []), 1):
        loc.set_text(root, f"{base}/Hints/Hint{k}", hint)
    location = text.get("location", {})
    for key, field in (("brief", "LocationBrief"), ("detail", "LocationDetail"), ("time", "LocationTime")):
        if key in location:
            loc.set_text(root, f"{base}/{field}", location[key])
    if "briefing" in text:
        briefing = _folder(root, f"{level}/MissionBriefing")
        briefing.children = []
        # The pause menu's briefing page joins <level>_MB_01D, _02D, ... (ZHM3DianaSpeech); the
        # voice lines are the base level's, so ours have no sound.
        for k, line in enumerate(text["briefing"], 1):
            loc.set_text(root, f"{level}/MissionBriefing/{level}_MB_{k:02d}D", line)
    for key, value in text.get("strings", {}).items():
        loc.set_text(root, key, value)
    out = loc.write(root)
    for number, entry in enumerate(text["objectives"], 1):
        got = loc.engine_text(out, f"/{base}/{number}/Objective")
        if got != entry.get("objective", got):
            raise ValueError(f"LOC check: objective {number} reads {got!r}")
    log.append(f"text: {len(text['objectives'])} objectives, {len(text.get('briefing', []))} briefing lines, "
               f"{len(text.get('hints', []))} hints under {level}/ ({len(loc_bytes)} -> {len(out)} bytes)")
    return out


# --------------------------------------------------------------------------- sounds

def sound_samples(entry, out_dir):
    """The samples of one sound entry: a WAV file, or a synthesised one written as a WAV
    into the mod's sounds/ folder and read back from it."""
    rate = entry.get("rate", 22050)
    if "wav" in entry:
        path = Path(entry["wav"])
        if not path.is_absolute():
            path = ROOT / path
    else:
        params = dict(entry["synth"])
        kind = params.pop("kind")
        params.setdefault("rate", rate)
        samples, rate = synth.make(kind, **params)
        path = Path(out_dir) / "sounds" / f"{entry['name']}.wav"
        path.parent.mkdir(parents=True, exist_ok=True)
        synth.write_wav(path, samples, rate)
    samples, rate = snd.read_pcm_wav(str(path), rate)
    return samples, rate, path


def apply_sounds(builder, sounds, out_dir, log):
    """Appends the sounds to the scene's SND/WHD/WAV; returns {name: Sound packed index}."""
    base = builder.spec["base"]
    whd_name = next(n for n in builder.loose if n.upper().endswith(".WHD"))
    wav_name = next(n for n in builder.loose if n.upper().endswith(".WAV"))
    sound_data = snd.parse(builder.raw["SND"])
    whd = snd.parse_whd(builder.loose[whd_name])
    bank = snd.parse_wav(builder.loose[wav_name])
    ids = {}
    for entry in sounds:
        samples, rate, path = sound_samples(entry, out_dir)
        fields = dict(entry.get("fields", {}))
        index = snd.add_sound(sound_data, whd, bank, samples, rate, entry["name"], entry.get("template"), **fields)
        ids[entry["name"]] = index
        header = sound_data.record(sound_data.record(index)["m_lWaveOffset"])["m_lHeaderOffset"]
        log.append(f"sound: {entry['name']} from {path.relative_to(ROOT) if path.is_relative_to(ROOT) else path}: "
                   f"{len(samples)} samples at {rate} Hz, Sound {index:#x}, WHD record {header:06x}")
    problems = snd.check(sound_data)
    if problems:
        raise ValueError("SND: " + "; ".join(problems[:5]))
    builder.raw["SND"] = snd.write(sound_data)
    builder.loose[whd_name] = snd.write_whd(whd)
    builder.loose[wav_name] = snd.write_wav(bank)
    del base
    return ids


# --------------------------------------------------------------------------- the scene

def _bs(builder):
    """build_scene's module: __main__ when it runs as a script, and the builder may be a
    subclass defined elsewhere (gltf_level)."""
    for cls in type(builder).__mro__:
        module = sys.modules.get(cls.__module__)
        if module is not None and hasattr(module, "path_index") and hasattr(module, "set_prop"):
            return module
    raise RuntimeError("build_scene's module not found")


def _level_child(builder, name):
    for node in builder.level_group.children:
        if node.name == name:
            return node
    raise ValueError(f"no object {name} in the level group")


def _room_at(builder, position):
    """The spec room (and its ZROOM node) whose box holds a world position."""
    x, y, z = position
    for room, node, _, _, _ in builder.room_nodes:
        (cx, cy, cz), (w, d, h) = room["centre"], room["size"]
        if abs(x - cx) <= w / 2 and abs(z - cz) <= d / 2 and cy <= y <= cy + h:
            return room, node
    raise ValueError(f"{position} is in none of the rooms")


def _into_room(builder, bs, node, position):
    """Make `node` a child of the room that holds `position` (room-local position). The sound
    graph only lets a source be heard when its parent group is a room it knows
    (ZSoundGraph::GetAudiable); a sound in the level group stays silent."""
    room, room_node = _room_at(builder, position)
    local = [position[i] - room["centre"][i] for i in range(3)]
    bs.set_prop(node.geom.object, "Position", local)
    room_node.children.append(node)
    path = "\\".join((bs.ROOT_NAME, room["name"], node.name))
    builder.named["@" + node.name] = path
    return path, room["name"]


def apply(builder, out_dir):
    spec = builder.spec
    mission = spec.get("mission") or {}
    if mission.get("lua"):
        # A Lua mission that the port runs (mission_script.py, docs/modding/levels/mission-script.md).
        from tools.port.scene import mission_script
        return mission_script.apply(builder, out_dir)
    if mission.get("script"):
        raise ValueError("mission.script: a compiled level script no longer runs, because the port runs "
                         "the scene scripts as native code and loads no script module from a mod; "
                         "write the mission in Lua and name it with mission.lua "
                         "(docs/modding/levels/mission-script.md)")
    return None
