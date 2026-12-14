import argparse
import json
import os
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))

from tools.port.disc import default_iso
from tools.port.editor import variant

OBSERVER = """
local frame, escaped = 0, false
local stations = {[25]={200,-185}, [65]={-420,150}, [125]={200,-185}, [175]={-205,-209}, [230]={200,-185}}
obm.on("scene_loaded", function(scene) obm.log("access_scene " .. scene) end)
obm.on("mission_outcome", function(result) obm.log("access_outcome " .. result) end)
obm.on("frame", function(dt)
    if dt <= 0 or obm.scene.menu_open() then return end
    local p = obm.world.player()
    if not p then return end
    frame = frame + 1
    local station = stations[frame]
    if station then obm.world.set_pos(p.ref, station[1], 2, station[2]) end
    if frame == 134 or frame == 215 or frame == 260 then
        local count = 0
        for _, item in ipairs(obm.player.inventory()) do
            if item.template == "Item_KeyCard_Room_704" then count = count + 1 end
        end
        obm.log("access_inventory " .. frame .. " " .. count .. " " .. obm.player.outfit().name)
    end
    if frame >= 310 and frame % 40 == 0 then
        for _, a in ipairs(obm.world.actors()) do
            if a.alive and a.role == "target" then obm.world.explode(a.x,a.y+80,a.z,140,3000,2) end
        end
    end
    local rating = obm.rating.live()
    if not escaped and rating and rating.targets_killed == 1 then
        local ref = obm.world.ref("ROOT\\\\Level\\\\Exit")
        if ref then
            local x,y,z = obm.world.get_pos(ref)
            escaped = obm.world.set_pos(p.ref,x,y+5,z)
        end
    end
end)
"""


def setup(root, iso, project):
    level = root / "mods/mission"
    variant.build(iso, project, level)
    probe = root / "mods/probe"
    probe.mkdir()
    (probe / "mod.json").write_text(json.dumps(dict(schema_version=1, id="editor.access_test", name="Staff access check",
                                                    version="1", entry=dict(lua="check.lua"))))
    (probe / "check.lua").write_text(OBSERVER)
    user = root / "user"
    user.mkdir()
    (user / "obm.config.json").write_text(json.dumps({"game": {"disc": str(iso), "version": "ps2"}}), encoding="utf-8")
    (root / "controls.txt").write_text("135 148 E\n255 268 Space\n435 448 E\n575 588 E\n745 758 E\n805 818 E\n1100 6500 cross 1 105 9\n1100 6500 E 1 105 9\n")
    return json.loads((level / "mod.json").read_bytes())["id"]


def verify(root, project):
    text = (root / "game.log").read_text(errors="replace")
    ids = {o["name"]: o["id"] for o in project["objects"]}
    reader = ids["Staff reader"]
    key = ids["Reception keycard"]
    hook = ids["Uniform hook"]
    denied = [row for row in text.splitlines() if f"] editor_event denied {reader} " in row]
    if len(denied) != 2 or "Needs Hotel keycard 704" not in denied[0] or "Wear Vineyard guard" not in denied[1]:
        raise ValueError(f"The reader reported the wrong missing credentials: {denied}")
    for kind, id in (("placed", key), ("pickup", key), ("trigger", reader), ("trigger", hook)):
        if text.count(f"] editor_event {kind} {id} ") != 1:
            raise ValueError(f"Expected one {kind} event for {id}.")
    for state in ("134 1 HitmanTemplate", "215 1 Clothbundles!HMAS_ChileanGuard_01", "260 1 Clothbundles!HMAS_ChileanGuard_01"):
        if "] access_inventory " + state not in text:
            raise ValueError(f"Missing inventory observation {state}.")
    if text.count(f"] editor_event output {reader} ") != 3 or "] access_outcome complete" not in text:
        raise ValueError("The reader outputs or the completed contract are missing.")
    if not any("] access_scene " in row and row.lower().endswith("_news") for row in text.splitlines()):
        raise ValueError("The contract did not reach the newspaper.")
    if any(" failed" in row for row in text.splitlines() if f"] editor_event output {reader} " in row):
        raise ValueError("A staff reader action failed.")


def main():
    parser = argparse.ArgumentParser(description="Pick up a native keycard, change outfit and finish the Staff entrance contract.")
    parser.add_argument("--iso", type=Path, default=default_iso())
    parser.add_argument("--game", type=Path, required=True)
    args = parser.parse_args()
    parent = ROOT / "build/level-editor"
    parent.mkdir(parents=True, exist_ok=True)
    root = Path(tempfile.mkdtemp(dir=parent, prefix="staff-entrance-"))
    print(root, flush=True)
    project = json.loads((ROOT / "tools/port/editor/examples/staff-entrance.json").read_bytes())
    game = args.game.resolve()
    mod = setup(root, args.iso.resolve(), project)
    env = dict(os.environ, SDL_VIDEODRIVER="offscreen", SDL_AUDIODRIVER="dummy", OPENBLOOD_DETERMINISTIC="1",
               OPENBLOOD_USER_DIR=str(root / "user"), OPENBLOOD_MODS_DIR=str(root / "mods"), OPENBLOOD_ONLY_MODS="1",
               OPENBLOOD_ENABLE_MOD=mod + ",editor.access_test", OPENBLOOD_EDITOR_SKIP_BRIEFING="1", OPENBLOOD_NO_MOVIES="1",
               OPENBLOOD_LAUNCHER_PLAY="quick", OPENBLOOD_LAUNCHER_MISSION="13", OPENBLOOD_FRAMES="1150",
               OPENBLOOD_DEBUG_UI="closed", OPENBLOOD_INPUT_SCRIPT=str(root / "controls.txt"))
    with (root / "game.log").open("wb") as log:
        subprocess.run([game], cwd=game.parent, env=env, stdout=log, stderr=subprocess.STDOUT, check=True, timeout=180)
    verify(root, project)
    print("The reader denied two attempts, accepted the keycard and uniform, and the contract finished.")


if __name__ == "__main__":
    main()
