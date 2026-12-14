import argparse
import json
import os
import subprocess
import sys
import tempfile
import uuid
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))

from tools.port.disc import default_iso
from tools.port.editor import blockout, gallery, variant
from tools.port.editor.project import authoring_project

OBSERVE = """
local frame = 0
local last_count = -1
local at_exit = false
local attempt = 0
local panel_ref = nil
obm.on("scene_loaded", function(name)
    obm.log("contract_scene " .. name)
    if string.lower(name):find("_main") then
        attempt = attempt + 1
        frame, last_count, at_exit, panel_ref = 0, -1, false, nil
    end
end)
obm.on("mission_outcome", function(result) obm.log("contract_outcome " .. result) end)
obm.scripts.on_message("M01_ExitPlane", function(ev) obm.log("contract_exit " .. ev.script) end)
obm.on("frame", function(dt)
    local p = obm.player.get()
    if not p or dt <= 0 or not string.lower(obm.scene.name()):find("main") then return end
    frame = frame + 1
    if night and frame == 90 then obm.world.set_pos(p.ref, 200, 2, -185) end
    if retry then
        if attempt == 1 then
            if frame == 65 then obm.world.set_pos(p.ref, 370, 2, -260) end
            return
        end
        if frame == 45 then obm.world.set_pos(p.ref, -280, 2, -160) end
        if frame == 85 then obm.world.set_pos(p.ref, -80, 2, 165) end
    end
    if desks and frame % 10 == 0 then
        for _, desk in ipairs(stations) do
            local ref = obm.mission.actor(desk[1])
            local actor = ref and obm.world.actor(ref)
            if actor and math.abs(actor.x - desk[2]) < 25 and math.abs(actor.z - desk[3]) < 25 then
                for _, icon in ipairs(obm.world.map_icons()) do
                    if icon.ref == ref and icon.fx * desk[4] > .85 then obm.log("contract_station " .. desk[1] .. " " .. frame) end
                end
            end
        end
    end
    if #patrol > 0 and frame % 10 == 0 then
        local ref = obm.mission.actor(patrol)
        local actor = ref and obm.world.actor(ref)
        if actor then
            obm.log("contract_room " .. tostring(actor.room))
            obm.log(string.format("contract_height %.0f", actor.y))
            if #panel > 0 then
                if not panel_ref then
                    for _, d in ipairs(obm.world.doors()) do
                        if d.name == panel then panel_ref = d.ref end
                    end
                end
                local door = panel_ref and obm.world.door(panel_ref)
                if door then obm.log(string.format("contract_door %.0f %.2f", actor.z, door.openness)) end
            end
        end
    end
    local rating = obm.rating.live()
    if rating and rating.targets_killed ~= last_count then
        last_count = rating.targets_killed
        obm.log("contract_targets " .. last_count)
    end
    if frame >= (desks and 1080 or #panel > 0 and 600 or 270) and frame % 45 == 0 and last_count < target_count then
        for _, actor in ipairs(obm.world.actors()) do
            if actor.alive and actor.role == "target" then
                obm.world.explode(actor.x, actor.y + 80, actor.z, 140, 3000, 2)
                break
            end
        end
    end
    if last_count == target_count and not at_exit then
        local exit = obm.world.ref(exit_path)
        if exit then
            local x, y, z = obm.world.get_pos(exit)
            at_exit = obm.world.set_pos(p.ref, x, y + 5, z)
        end
    end
end)
"""


def sample(mode):
    if mode == "night":
        project = json.loads((ROOT / "tools/port/editor/examples/night-shift.json").read_bytes())
        return project, "ROOT\\Level\\Exit", 1, ""
    if mode == "vineyard":
        project = json.loads((ROOT / "tools/port/editor/examples/cellar-passage.json").read_bytes())
        exit_path = json.loads(variant.PRESET.read_bytes())["templates"]["exit"]
        project = authoring_project(project, "Cellar passage")
        guard = next(o for o in project["objects"] if o["kind"] == "Guard")
        wall = project["objects"][0]
        wall["opening"].update(width=100, height=230)
        wall["door"] = dict(panel="Cellar panel", hinge="Right", initial="Locked", swing="Inward", pick="None", autoClose=False)
        guard["route"].append([1366, -900, -589])
        project["objects"].append(dict(kind="Trigger", id=uuid.uuid4().hex, name="Cellar post", x=guard["x"], y=guard["y"],
                                       z=guard["z"], yaw=0, length=130, width=130, height=210, effect="info",
                                       subject=guard["id"], message="Guard at the cellar post"))
        return project, exit_path, 2, "Editor_Guard_2"
    if mode == "desks":
        project = json.loads((ROOT / "tools/port/editor/examples/reception-desks.json").read_bytes())
        return project, "ROOT\\Level\\Exit", 1, ""
    if mode == "gallery":
        project = gallery.make_project()
        project["objects"][0]["x"] += 50
        return project, "ROOT\\Level\\Exit", 3, ""
    project = blockout.make_project()
    if mode == "restart":
        worker = dict(kind="Worker", name="Gallery worker", x=260, y=0, z=-215, yaw=90, route=[], id=uuid.uuid4().hex)
        project["objects"].append(worker)
        for effect, name, x, z in (("required", "Visit archive", -80, 165), ("optional", "Read guestbook", -280, -160),
                                   ("info", "Worker at station", 260, -215), ("fail", "Enter backstage", 370, -260)):
            trigger = dict(kind="Trigger", id=uuid.uuid4().hex, name=name, effect=effect, message=name, x=x, y=0, z=z,
                           yaw=25, length=100, width=100, height=190)
            if effect == "info":
                trigger["subject"] = worker["id"]
            project["objects"].append(trigger)
        return project, "ROOT\\Level\\Exit", 1, ""
    room = project["objects"][0]
    room["height"] = 430
    upper = dict(room, id=uuid.uuid4().hex, name="Office", x=1000, y=160, length=800, width=800,
                 entrance={"from": room["id"], "style": "Steps", "run": 360, "width": 180})
    project["objects"].append(upper)
    guard = dict(kind="Guard", id=uuid.uuid4().hex, name="Hall patrol", x=145, y=0, z=0, yaw=-90, route=[[925, 160, 0]])
    project["objects"].append(guard)
    project["objects"].append(dict(kind="Trigger", id=uuid.uuid4().hex, name="Upper landing", x=850, y=160, z=0,
                                   yaw=0, length=380, width=220, height=220, effect="required", subject=guard["id"],
                                   message="Wait for the patrol to reach the landing"))
    project["objects"][2].update(x=1230, y=160, z=-220)
    project["objects"][3].update(x=1075, y=160, z=50)
    return project, "ROOT\\Level\\Exit", 1, gallery.actor_name(guard)


def run(root, game, iso, mode):
    project, exit_path, count, actor = sample(mode)
    case = root / mode
    user = case / "user"
    probe = case / "mods/observe"
    user.mkdir(parents=True)
    probe.mkdir(parents=True)
    (user / "obm.config.json").write_text(json.dumps({"game": {"disc": str(iso), "version": "ps2"}}), encoding="utf-8")
    (probe / "mod.json").write_bytes(json.dumps(dict(schema_version=1, id="editor.contract_check", name="Contract check",
                                                    version="1", entry=dict(lua="check.lua"))).encode())
    panel = next(("Door_" + o["id"] for o in project["objects"] if o.get("door")), "") if mode == "vineyard" else ""
    guards = [o for o in project["objects"] if o["kind"] == "Guard"] if mode == "desks" else []
    from tools.port.editor.mission_logic import lua_table
    stations = [[gallery.actor_name(g), g["route"][-1][0], g["route"][-1][2], 1 if g["stopActions"]["1"]["yaw"] == 90 else -1] for g in guards]
    (probe / "check.lua").write_bytes((f"local exit_path = {json.dumps(exit_path)}\nlocal patrol = {json.dumps(actor)}\n"
                                       f"local night = {json.dumps(mode == 'night')}\nlocal panel = {json.dumps(panel)}\nlocal retry = {json.dumps(mode == 'restart')}\n"
                                       f"local desks = {json.dumps(mode == 'desks')}\nlocal stations = {lua_table(stations)}\n"
                                       f"local target_count = {count}\n" + OBSERVE).encode())
    level = case / "mods/level"
    variant.build(iso, project, level)
    manifest = json.loads((level / "mod.json").read_bytes())
    code = manifest["levels"][0].get("scene_code")
    controls = case / "controller.txt"
    buttons = "180 4000 start 1 220 12\n500 15000 cross 1 110 8\n" if code else "210 15000 cross 1 70 8\n"
    if mode == "night":
        buttons += "100 14000 E 1 150 8\n"
    if mode == "restart":
        buttons = "300 14000 cross 1 150 10\n340 750 left 1 150 8\n"
    controls.write_text("5 15000 pad 1\n" + buttons, encoding="ascii")
    env = dict(os.environ, SDL_VIDEODRIVER="offscreen", SDL_AUDIODRIVER="dummy", OPENBLOOD_USER_DIR=str(user),
               OPENBLOOD_MODS_DIR=str(case / "mods"), OPENBLOOD_ONLY_MODS="1",
               OPENBLOOD_ENABLE_MOD="editor.contract_check," + manifest["id"], OPENBLOOD_LAUNCHER_PLAY="quick",
               OPENBLOOD_LAUNCHER_MISSION="13", OPENBLOOD_NO_MOVIES="1", OPENBLOOD_FRAMES="1800",
               OPENBLOOD_DETERMINISTIC="1", OPENBLOOD_INPUT_SCRIPT=str(controls))
    if mode == "restart":
        env["OPENBLOOD_EDITOR_SKIP_BRIEFING"] = "1"
    log = case / "game.log"
    with log.open("wb") as output:
        subprocess.run([str(game)], cwd=game.parent, env=env, stdout=output, stderr=subprocess.STDOUT, timeout=240, check=True)
    output = log.read_text(errors="replace")
    for trigger in (o for o in project["objects"] if o["kind"] == "Trigger"):
        expected_count = 2 if mode == "restart" and trigger.get("subject") else 1
        if output.count("editor_event trigger " + trigger["id"] + " ") != expected_count:
            raise ValueError(f"{trigger['name']} fired an unexpected number of times. See {log}")
    rows = [line.split("] contract_", 1)[1] for line in output.splitlines() if "] contract_" in line]
    scenes = [r[6:].lower() for r in rows if r.startswith("scene ")]
    prefix = (code or "M01").lower()
    expected = [prefix + "_premission", prefix + "_main"] if code else ["vineedit_main"]
    if mode == "restart":
        expected = [prefix + "_main", prefix + "_main"]
        if [r for r in rows if r.startswith("outcome ")] != ["outcome fail", "outcome complete"]:
            raise ValueError(f"The failed contract did not restart and complete. See {log}")
    expected.extend([prefix + "_postmission", prefix + "_news"])
    if scenes[:len(expected)] != expected or "outcome complete" not in rows or not any(r.startswith("exit ") for r in rows):
        raise ValueError(f"{mode} did not complete through its exit and newspaper. See {log}")
    if [int(r[8:]) for r in rows if r.startswith("targets ")] != list(range(count + 1)):
        raise ValueError(f"{mode} objective counts differ. See {log}")
    if mode == "night":
        sound = next(o for o in project["objects"] if o["kind"] == "Sound" and not o["loop"])
        if not any("editor_event sound " + sound["id"] in line and line.endswith(" play") for line in output.splitlines()):
            raise ValueError(f"The console did not play its confirmation. See {log}")
        console = next(o for o in project["objects"] if o.get("edge") == "use")
        activation = next(int(line.split(console["id"] + " ")[1].strip()) for line in output.splitlines() if "editor_event trigger " + console["id"] + " " in line)
        actions = [line.split(console["id"] + " ")[1].split() for line in output.splitlines() if "editor_event output " + console["id"] + " " in line]
        if len(actions) != len(console["outputs"]):
            raise ValueError(f"The console ran {len(actions)} linked actions. See {log}")
        for step, (time, slot, result) in zip(console["outputs"], actions):
            if result != "applied" or abs(int(time)-activation-step["delay"]*1000) > 45 or console["outputs"][int(slot)-1] != step:
                raise ValueError(f"The service console timing differs at output {slot}. See {log}")
        for camera in (o for o in project["objects"] if o["kind"] == "Camera"):
            actions = [line.split(" " + camera["id"] + " ")[1].split(" ", 1)[1] for line in output.splitlines() if "editor_event camera " + camera["id"] + " " in line]
            if actions != ["start", "key 2", "end"]:
                raise ValueError(f"{camera['name']} playback differed: {actions}. See {log}")
    if panel:
        samples = [(float(z), abs(float(op))) for z, op in (r.split()[1:] for r in rows if r.startswith("door "))]
        if not samples or samples[0][1] > .05 or max(z for z, _ in samples) < -800:
            raise ValueError(f"The guard did not reach the original neighbouring navigation graph. See {log}")
        crossed = next((i for i, (z, op) in enumerate(samples) if z > -1400 and op > .9), None)
        if crossed is None or not any(z < -1500 for z, _ in samples[crossed:]):
            raise ValueError(f"The guard did not operate the fitted cellar door on its patrol. See {log}")
    for guard in guards:
        prefix = "station " + gallery.actor_name(guard) + " "
        times = [int(r[len(prefix):]) for r in rows if r.startswith(prefix)]
        if len(times) < 6 or not any(times[i + 5] - t == 50 for i, t in enumerate(times[:-5])):
            raise ValueError(f"{guard['name']} did not hold the authored facing at its far stop. See {log}")
    if mode == "rooms" and len({r for r in rows if r.startswith("room R")}) != 2:
        raise ValueError(f"{actor} did not patrol both rooms. See {log}")
    if mode == "rooms":
        heights = [int(r[7:]) for r in rows if r.startswith("height ")]
        if not heights or min(heights) > 5 or max(heights) < 155:
            raise ValueError(f"{actor} did not climb the 160 cm flight. See {log}")
    print(f"{mode} passed with {count} target{'s' if count != 1 else ''} and the normal exit action", flush=True)


def main():
    parser = argparse.ArgumentParser(description="Play editor missions through their native objectives, exit, debriefing and newspaper.")
    parser.add_argument("--game", type=Path, required=True)
    parser.add_argument("--iso", type=Path, default=default_iso())
    parser.add_argument("--mode", choices=("vineyard", "gallery", "rooms", "restart", "desks", "night"), action="append")
    args = parser.parse_args()
    folder = ROOT / "build/level-editor/acceptance"
    folder.mkdir(parents=True, exist_ok=True)
    root = Path(tempfile.mkdtemp(dir=folder))
    print(f"Game logs in {root}", flush=True)
    for mode in args.mode or ("vineyard", "gallery", "rooms", "restart", "desks", "night"):
        run(root, args.game.resolve(), args.iso.resolve(), mode)


if __name__ == "__main__":
    main()
