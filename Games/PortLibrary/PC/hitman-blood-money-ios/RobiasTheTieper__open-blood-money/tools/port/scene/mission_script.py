"""A level's mission as Lua that the port runs (docs/modding/levels/mission-script.md).

mission.py calls apply(builder, out_dir) when the spec's "mission" has a "lua" entry. No
script is compiled and no script module is shipped: the scene keeps the base mission's
module from the disc (its ScriptCModule is left alone), and the mission logic is a Lua
file in the mod that the port's mod runtime runs only while the level is loaded. This
module prepares the scene for it and puts the file in the mod:

1. the level control's ScriptC becomes alllevels\\levelcontrol, the shared base level
   control that every disc module has and that holds no mission logic (it only relays
   light-switch messages). The base mission's own level script (M01's registers Don and
   his son, hides and shows M01's exits) would otherwise fight the Lua. Messages the exits'
   actions send to the level control still reach a script there, where the Lua sees them
   (obm.scripts.on_message);
2. the Lua file is copied to levels/<level id>/mission.lua in the mod, and the level's
   mod.json entry gets "mission": "levels/<level id>/mission.lua";
3. sounds: those with emitters go into the scene's .SND/.WHD/.WAV and play from their
   ZSNDOBJ as before (mission.apply_sounds); the others are written as WAV files to
   levels/<level id>/sounds/<name>.wav for the Lua to play (obm.audio), and an "at"
   position puts a named marker object in the room there, which the Lua can name;
4. text: the objectives (targets 1..n, the exit n + 1, then the optional ones), the target
   pages, the briefing and the hints go into the scene's .LOC (mission.apply_text).

Spec keys under "mission" (beside level_control, targets, exit_objective, text, text_level,
sounds as for the compiled script): "lua" (the mission file, relative to the repository or
the spec) and "optional" (optional objectives' text: [{"text": {...}}], LOC type O).
"""
import json
import shutil
from pathlib import Path

from tools.port.scene import mission as mission_logic
from tools.port.scene import prp, snd, synth

ROOT = Path(__file__).resolve().parents[3]
BASE_LEVEL_CONTROL_SCRIPT = "alllevels\\levelcontrol"
DEFAULT_TEXT_LEVEL = "M01"


def _mission_file(builder, value):
    path = Path(value)
    if path.is_absolute():
        return path
    spec_path = getattr(builder, "spec_path", None)
    for base in ([Path(spec_path).parent] if spec_path else []) + [ROOT]:
        if (base / path).exists():
            return base / path
    raise ValueError(f"mission.lua: {value} not found")


def _level_entry(builder):
    """The mod.json level entry whose base_scene is this scene."""
    manifest = builder.spec["mod"]["manifest"]
    levels = manifest.get("levels") or []
    if not levels:
        raise ValueError("mission.lua needs a levels entry in mod.manifest")
    scene = builder.spec["scene"]["path"].replace("\\", "/").lower()
    for entry in levels:
        if scene.endswith(entry["base_scene"].replace("\\", "/").lower()):
            return entry
    return levels[0]


def _event_sound(entry, folder):
    """Writes an event sound's WAV into the level's sounds folder and returns its mod path."""
    dest = folder / "sounds" / f"{entry['name']}.wav"
    dest.parent.mkdir(parents=True, exist_ok=True)
    if "wav" in entry:
        source = Path(entry["wav"])
        shutil.copyfile(source if source.is_absolute() else ROOT / source, dest)
    else:
        params = dict(entry["synth"])
        kind = params.pop("kind")
        params.setdefault("rate", entry.get("rate", 22050))
        samples, rate = synth.make(kind, **params)
        synth.write_wav(dest, samples, rate)
    snd.read_pcm_wav(str(dest), entry.get("rate", 22050))   # the port's loader takes 16-bit PCM
    return dest


def apply(builder, out_dir):
    spec = builder.spec
    mission = spec["mission"]
    bs, log = mission_logic._bs(builder), builder.log
    out_dir = Path(out_dir)
    level = _level_entry(builder)
    folder_rel = f"levels/{level['id']}"
    folder = out_dir / folder_rel
    folder.mkdir(parents=True, exist_ok=True)
    report = {"mission": f"{folder_rel}/mission.lua", "level": level["id"], "sounds": {}, "targets": []}

    # 1. The level control runs the shared base script.
    index = bs.path_index(builder.root)
    node = index.get(mission["level_control"].lower())
    if node is None:
        raise ValueError(f"level control {mission['level_control']} was removed")
    controller = prp.Controller("ScriptC", prp.new_script(BASE_LEVEL_CONTROL_SCRIPT, {}))
    node.geom.controllers = [controller if c.name == "ScriptC" else c for c in node.geom.controllers]
    if not any(c is controller for c in node.geom.controllers):
        node.geom.controllers.append(controller)
    module = next((d.data for d in builder.p.defines if d.name == "ScriptCModule"), "")
    log.append(f"mission: level control runs {BASE_LEVEL_CONTROL_SCRIPT} from the disc module {module}; "
               f"the mission is Lua ({folder_rel}/mission.lua)")

    # 2. The Lua file and the manifest entry.
    source = _mission_file(builder, mission["lua"])
    (folder / "mission.lua").write_bytes(source.read_bytes().replace(b"\r\n", b"\n"))
    manifest = json.loads(json.dumps(spec["mod"]["manifest"]))
    for entry in manifest.get("levels", []):
        if entry["id"] == level["id"]:
            entry["mission"] = f"{folder_rel}/mission.lua"
    spec["mod"]["manifest"] = manifest
    log.append(f"mission: {source.name} -> {folder_rel}/mission.lua")

    # 3. Sounds.
    sounds = mission.get("sounds", [])
    emitted = [s for s in sounds if s.get("emitters")]
    sound_ids = mission_logic.apply_sounds(builder, emitted, out_dir, log) if emitted else {}
    for entry in emitted:
        for emitter in entry["emitters"]:
            obj = mission_logic._level_child(builder, emitter.lstrip("@"))
            builder.level_group.children.remove(obj)
            position = next(o["position"] for o in spec.get("objects", []) if o["name"] == obj.name)
            path, _ = mission_logic._into_room(builder, bs, obj, position)
            bs.set_prop(obj.geom.object, "m_AudioRef", sound_ids[entry["name"]])
            log.append(f"sound: {entry['name']} plays from the emitter {path}")
        report["sounds"][entry["name"]] = {"sound": sound_ids[entry["name"]], "emitters": entry["emitters"]}
    for entry in sounds:
        if entry.get("emitters"):
            continue
        wav = _event_sound(entry, folder)
        record = {"file": f"sounds/{wav.name}"}
        if entry.get("at"):
            name = entry.get("source_name", entry["name"] + "_Source")
            marker = builder.new_node(name, "ZSTDOBJ", {"Matrix": bs.IDENTITY, "Position": [0.0, 0.0, 0.0]},
                                      bs.GEOMCLASS_STDOBJ, 0x200000)
            path, room = mission_logic._into_room(builder, bs, marker, entry["at"])
            record["at"] = name
            log.append(f"sound: {entry['name']} -> {folder_rel}/sounds/{wav.name}, marker {path}")
        else:
            log.append(f"sound: {entry['name']} -> {folder_rel}/sounds/{wav.name}")
        report["sounds"][entry["name"]] = record

    # 4. Text.
    targets = mission.get("targets", [])
    if not 1 <= len(targets) <= 8:
        raise ValueError("a mission has 1 to 8 targets (ZHM3BriefingControl keeps 8 objectives)")
    objectives = [dict(t.get("text", {}), type="T") for t in targets]
    objectives.extend(mission.get("extra_objectives", []))
    objectives.append(dict(mission.get("exit_objective", {}), type="E"))
    objectives += [dict(o.get("text", {}), type="O") for o in mission.get("optional", [])]
    if len(objectives) > 8:
        raise ValueError(f"{len(objectives)} objectives; the briefing keeps at most 8")
    text = dict(mission.get("text", {}))
    text["objectives"] = objectives
    builder.raw["LOC"] = mission_logic.apply_text(builder.raw["LOC"], mission.get("text_level", DEFAULT_TEXT_LEVEL),
                                                  text, log)
    for t in targets:
        report["targets"].append({"actor": builder.resolve(t["actor"]), "name": t.get("text", {}).get("who", "")})
    (out_dir / "mission.json").write_text(json.dumps(report, indent=1) + "\n")
    return report
