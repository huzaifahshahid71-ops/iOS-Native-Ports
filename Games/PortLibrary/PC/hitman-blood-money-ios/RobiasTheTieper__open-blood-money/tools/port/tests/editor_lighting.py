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
from tools.port.editor import blockout, variant
from tools.port.editor.project import authoring_project
from tools.port.scene import glb


def capture(folder, game, iso, vineyard, mode):
    folder.mkdir()
    if vineyard:
        project = authoring_project(dict(mission="M01", version=2, objects=[]), "Cellar lights", True)
        x, y, z = 1115, -900, -1475
        start = [x, y, z - 210]
    else:
        project = blockout.make_project()
        project["objects"][0].update(ambient=[.15, .15, .15], ceilingLight=False)
        project["objects"][1].update(x=-460, z=-290)
        x, y, z = 0, 0, 0
        start = None
    project["objects"].append(dict(kind="Crate", name="Sample", id="1"*32, x=x, y=y, z=z, yaw=0,
                                   length=150, height=95, width=150, material="Limestone"))
    lamp = dict(kind="Light", name="Desk lamp", id="a"*32, x=x+40, y=y+155, z=z-105, yaw=180, pitch=43, cone=40,
                lamp="spot" if mode == "spot" else "point", lighting="dynamic" if vineyard or mode in ("switch", "spot") else "baked",
                color=[.04, .2, 1], brightness=6, range=650, enabled=mode in ("on", "baked"))
    project["objects"].append(lamp)
    if mode in ("switch", "spot"):
        project["objects"].append(dict(kind="Trigger", id="b"*32, name="Wall switch", x=-460, y=0, z=-290, yaw=0,
                                       length=130, width=130, height=220, effect="light_on", message="Desk lamp on", lightId=lamp["id"]))
    mod = folder / "mods/mission"
    variant.build(iso, project, mod, start=start)
    manifest = json.loads((mod / "mod.json").read_bytes())
    probe = folder / "mods/probe"
    probe.mkdir()
    (probe / "mod.json").write_text(json.dumps(dict(schema_version=1, id="editor.lighting_test", name="Test camera",
                                                     version="1", entry=dict(lua="camera.lua"))))
    camera = "" if vineyard else "obm.camera.set_override(0, 160, -350, 0, 60, 30)"
    (probe / "camera.lua").write_text('obm.on("frame", function(dt) if dt > 0 and obm.player.get() then ' + camera + ' end end)')
    user = folder / "user"
    user.mkdir()
    (user / "obm.config.json").write_text(json.dumps({"game": {"disc": str(iso), "version": "ps2"}}), encoding="utf-8")
    env = dict(os.environ, SDL_VIDEODRIVER="offscreen", SDL_AUDIODRIVER="dummy", OPENBLOOD_FRAMES="245",
               OPENBLOOD_DETERMINISTIC="1", OPENBLOOD_MODS_DIR=str(folder / "mods"), OPENBLOOD_USER_DIR=str(user),
               OPENBLOOD_ENABLE_MOD=manifest["id"] + ",editor.lighting_test", OPENBLOOD_ONLY_MODS="1",
               OPENBLOOD_LAUNCHER_PLAY="quick", OPENBLOOD_LAUNCHER_MISSION="13", OPENBLOOD_NO_MOVIES="1",
               OPENBLOOD_EDITOR_SKIP_BRIEFING="1", OPENBLOOD_CAPTURE_DIR=str(folder), OPENBLOOD_CAPTURE_EVERY="240",
               OPENBLOOD_CAPTURE_LIMIT="2")
    with (folder / "game.log").open("w") as log:
        subprocess.run([game], env=env, cwd=game.parent, stdout=log, stderr=subprocess.STDOUT, check=True, timeout=240)
    if mode in ("switch", "spot"):
        events = [l for l in (folder / "game.log").read_text().splitlines() if "editor_event trigger " in l]
        if len(events) != 1 or not events[0].endswith(" applied"):
            raise ValueError(f"Expected one successful light switch in {folder}.")
    width, height, rgba = glb.png_decode((folder / "frame00240.png").read_bytes())
    blue = [rgba[(row * width + column) * 4 + 2] for row in range(height // 4, 3 * height // 4, 8)
            for column in range(width // 8, 7 * width // 8, 8)]
    return sum(blue) / len(blue)


def main():
    parser = argparse.ArgumentParser(description="Render and compare authored lights in the native room and vineyard.")
    parser.add_argument("--game", type=Path, required=True)
    parser.add_argument("--iso", type=Path, default=default_iso())
    args = parser.parse_args()
    parent = ROOT / "build/level-editor/lighting-check"
    parent.mkdir(parents=True, exist_ok=True)
    folder = Path(tempfile.mkdtemp(dir=parent))
    print(folder, flush=True)
    for vineyard, name, modes in ((False, "room", ("base", "baked", "switch", "spot")), (True, "cellar", ("base", "on"))):
        values = {}
        for mode in modes:
            values[mode] = capture(folder / (name + "-" + mode), args.game.resolve(), args.iso.resolve(), vineyard, mode)
        print(name, {key: round(v, 1) for key, v in values.items()}, flush=True)
        if any(v < values["base"] + 12 for key, v in values.items() if key != "base"):
            raise ValueError(f"{name} did not brighten its visible surfaces.")
        if not vineyard and values["spot"] > values["switch"] - 10:
            raise ValueError("The spot failed to narrow the pool of light.")


if __name__ == "__main__":
    main()
