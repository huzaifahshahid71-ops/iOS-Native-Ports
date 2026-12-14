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
from tools.port.editor.variant import build

OBSERVE = """
local frame = 0
obm.on("frame", function(dt)
    local p = obm.player.get()
    if not p or dt <= 0 then return end
    frame = frame + 1
    if frame == 3 then
        for _, ray in ipairs({{"left", 950, -800}, {"right", 1250, -800}, {"clear", 1115, -780}, {"lintel", 1115, -660}}) do
            local hit = obm.world.raycast(ray[2], ray[3], -1515, ray[2], ray[3], -1435)
            obm.log("passage_ray " .. ray[1] .. " " .. tostring(hit and hit.name))
        end
    end
    if frame % 10 == 0 then
        obm.log(string.format("passage_player %.1f %.1f", p.x, p.z))
        local ref = obm.mission.actor("Editor_Guard_2")
        local a = ref and obm.world.actor(ref)
        if a then obm.log(string.format("passage_patrol %.1f %.1f", a.x, a.z)) end
    end
end)
"""


def run_case(root, iso, game, project, case, start):
    work = root / case
    user = work / "user"
    probe = work / "mods/probe"
    probe.mkdir(parents=True)
    user.mkdir()
    (user / "obm.config.json").write_text(json.dumps({"game": {"disc": str(iso), "version": "ps2"}}), encoding="utf-8")
    build(iso, project, work / "mods/passage", start=start)
    manifest = dict(schema_version=1, id="editor.passage_check", name="Passage check", version="1", entry=dict(lua="check.lua"))
    (probe / "mod.json").write_bytes(json.dumps(manifest).encode())
    (probe / "check.lua").write_text(OBSERVE, encoding="utf-8")
    env = dict(os.environ, SDL_VIDEODRIVER="offscreen", SDL_AUDIODRIVER="dummy", OPENBLOOD_DETERMINISTIC="1",
               OPENBLOOD_USER_DIR=str(user), OPENBLOOD_MODS_DIR=str(work / "mods"), OPENBLOOD_ONLY_MODS="1",
               OPENBLOOD_ENABLE_MOD="openblood.vineyard_editor,editor.passage_check", OPENBLOOD_LAUNCHER_PLAY="quick",
               OPENBLOOD_LAUNCHER_MISSION="13", OPENBLOOD_NO_MOVIES="1",
               OPENBLOOD_FRAMES="500" if case == "patrol" else "200")
    if case != "patrol":
        inputs = work / "controller.txt"
        inputs.write_text("35 2000 pad 1\n35 2000 lefty -1\n", encoding="ascii")
        env["OPENBLOOD_INPUT_SCRIPT"] = str(inputs)
    log = work / "game.log"
    with log.open("wb") as output:
        subprocess.run([str(game)], cwd=game.parent, env=env, stdout=output, stderr=subprocess.STDOUT, timeout=180, check=True)
    lines = log.read_text(errors="replace").splitlines()
    rays = dict(line.split("] passage_ray ")[1].split() for line in lines if "] passage_ray " in line)
    expected = dict(left="Editor_Wall_1_Left", right="Editor_Wall_1_Right", clear="nil", lintel="Editor_Wall_1_Lintel")
    if rays != expected:
        raise RuntimeError(f"{case} collision rays {rays}, see {log}")
    marker = "] passage_patrol " if case == "patrol" else "] passage_player "
    points = [list(map(float, line.split(marker)[1].split())) for line in lines if marker in line]
    if not points:
        raise RuntimeError(f"{case} produced no positions, see {log}")
    if case == "patrol":
        crossed = any(a[1] < -1475 <= b[1] and abs(b[0] - 1115) < 65 for a, b in zip(points, points[1:]))
        passed = crossed and max(p[1] for p in points) > -1405
    elif case == "walk":
        passed = points[-1][1] < -1675
    else:
        passed = -1460 < points[-1][1] < -1400
    if not passed:
        raise RuntimeError(f"{case} failed at {points[-1]}, see {log}")
    print(f"{case} passed ({len(points)} samples)", flush=True)


def main():
    parser = argparse.ArgumentParser(description="Exercise the editor's cellar passage in the native game.")
    parser.add_argument("--iso", type=Path, default=default_iso())
    parser.add_argument("--game", type=Path, required=True)
    args = parser.parse_args()
    project = json.loads((ROOT / "tools/port/editor/examples/cellar-passage.json").read_bytes())
    directory = ROOT / "build/level-editor/acceptance"
    directory.mkdir(parents=True, exist_ok=True)
    root = Path(tempfile.mkdtemp(dir=directory))
    print(f"Game logs in {root}", flush=True)
    run_case(root, args.iso.resolve(), args.game.resolve(), project, "patrol", [1210, -900, -1355])
    walls = dict(project, objects=project["objects"][:1])
    run_case(root, args.iso.resolve(), args.game.resolve(), walls, "walk", [1115, -900, -1300])
    run_case(root, args.iso.resolve(), args.game.resolve(), walls, "jamb", [940, -900, -1300])


if __name__ == "__main__":
    main()
