import json


def lua_table(values, depth=0):
    if isinstance(values, str):
        return json.dumps(values, ensure_ascii=False)
    if isinstance(values, bool):
        return "true" if values else "false"
    if isinstance(values, (int, float)):
        return repr(values)
    if isinstance(values, list):
        return "{ " + ", ".join(lua_table(v, depth + 1) for v in values) + " }"
    pad = "  " * depth
    lines = ["{"]
    for key, value in values.items():
        lines.append(pad + "  [" + lua_table(key) + "] = " + lua_table(value, depth + 1) + ",")
    return "\n".join(lines + [pad + "}"])


def write_logic(path, targets, gallery, goals=(), required=False):
    events = dict(target_killed=dict(text="Target down: {killed} of {total}"))
    if gallery:
        events["all_targets_killed"] = dict(sound=dict(file="sounds/openblood_alarm.wav", at="AlarmSpeaker"),
                                           warning="Alarm! Get to the loading door in the storeroom.")
        events["enter_room"] = [dict(room="Office", text="The gallery office."), dict(room="Storage", text="The storeroom.")]
    else:
        events["all_targets_killed"] = dict(text="The exit is open.")
    mission = dict(targets=targets, exit=dict(objects=["Exit"], message="M01_ExitPlane", cutsequence="Controllers!EscapeCut"), on=events)
    if goals:
        mission["exit"]["objective"] = len(targets) + len(goals) + 1
    if required:
        mission["exit"].update(show="never", message=[])
        events["all_targets_killed"]["text" if not gallery else "warning"] = "All targets are down."
    prefix = "local editorContract = " if goals else ""
    path.write_bytes((prefix + "obm.mission.define " + lua_table(mission) + "\n").encode())


def append_playtest_script(folder, script):
    path = folder / "mod.json"
    manifest = json.loads(path.read_bytes())
    level = manifest["levels"][0]
    if level.get("mission"):
        with (folder / level["mission"]).open("ab") as output:
            output.write(b"\ndo\n" + script.encode() + b"\nend\n")
    else:
        level["mission"] = "editor-playtest.lua"
        (folder / level["mission"]).write_bytes(script.encode())
        path.write_bytes(json.dumps(manifest).encode())
