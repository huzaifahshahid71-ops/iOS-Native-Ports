import argparse
import base64
import hashlib
import json
import os
import struct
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


def striped_image():
    pixels = bytes(c for y in range(64) for x in range(64) for c in ((24, 45, 242, 255) if x < 32 else (22, 132, 235, 255)))
    raw = struct.pack("<HH", 64, 64) + pixels
    return hashlib.sha256(raw).hexdigest(), base64.b64encode(raw).decode("ascii")


def build_case(folder, iso, campaign, angle):
    project = authoring_project(dict(mission="M01", version=2, objects=[]), "Vineyard finishes", True) if campaign else blockout.make_project()
    x, y, z = (-525, -113.5, 2750) if campaign else (0, 0, 0)
    key, source = striped_image()
    project["surfaceSources"] = {key: source}
    project["objects"].append(dict(kind="Crate", name="Paint sample", id="1"*32, material="Limestone",
                                   x=x, y=y, z=z, yaw=0, length=210, width=140, height=100,
                                   finishes=dict(top=dict(image="Red brick"), south=dict(image=key, tileU=60, tileV=60, angle=angle))))
    if not campaign:
        project["objects"][0].update(ambient=[.85, .85, .85], ceilingLight=False,
                                     finishes=dict(floor=dict(image="Ceramic tile"), ceiling=dict(image="Cast concrete")))
    mod = folder / "mods/mission"
    variant.build(iso, project, mod)
    manifest = json.loads((mod / "mod.json").read_bytes())
    probe = folder / "mods/probe"
    probe.mkdir()
    (probe / "mod.json").write_text(json.dumps(dict(schema_version=1, id="editor.surface_test", name="Surface camera",
                                                     version="1", entry=dict(lua="camera.lua"))))
    coords = (x, y+220, z-400, x, y+52, z)
    camera = "obm.camera.set_override(" + ",".join(map(str, coords)) + ",1,{move_camera=true})"
    (probe / "camera.lua").write_text('obm.on("frame", function(dt) if dt > 0 and obm.player.get() then ' + camera + ' end end)')
    user = folder / "user"
    user.mkdir()
    (user / "obm.config.json").write_text(json.dumps({"game": {"disc": str(iso), "version": "ps2"}}), encoding="utf-8")
    return manifest["id"]


def render(folder, game, mission):
    env = dict(os.environ, SDL_VIDEODRIVER="offscreen", SDL_AUDIODRIVER="dummy", OPENBLOOD_FRAMES="245",
               OPENBLOOD_DETERMINISTIC="1", OPENBLOOD_MODS_DIR=str(folder / "mods"), OPENBLOOD_USER_DIR=str(folder / "user"),
               OPENBLOOD_ENABLE_MOD=mission + ",editor.surface_test", OPENBLOOD_ONLY_MODS="1", OPENBLOOD_LAUNCHER_PLAY="quick",
               OPENBLOOD_LAUNCHER_MISSION="13", OPENBLOOD_NO_MOVIES="1", OPENBLOOD_EDITOR_SKIP_BRIEFING="1",
               OPENBLOOD_CAPTURE_DIR=str(folder), OPENBLOOD_CAPTURE_EVERY="240", OPENBLOOD_CAPTURE_LIMIT="2")
    with (folder / "game.log").open("w") as log:
        subprocess.run([game], env=env, cwd=game.parent, stdout=log, stderr=subprocess.STDOUT, timeout=240, check=True)


def measure(path):
    w, h, rgba = glb.png_decode(path.read_bytes())
    blue = set()
    red = 0
    gr = {}
    for y in range(h//5, h*4//5, 2):
        for x in range(w//6, w*5//6, 2):
            at = (y*w+x)*4
            r, g, b = rgba[at:at+3]
            if b > max(r+25, g+15) and b > 65:
                blue.add((x, y))
                gr[x,y] = g
            if y < h//2 and r > max(g*1.28, b*1.4) and r > 65:
                red += 1
    gradients = []
    for dx, dy in ((4,0), (0,4)):
        diffs = [abs(g-gr[x+dx,y+dy]) for (x,y), g in gr.items() if (x+dx,y+dy) in blue]
        gradients.append(sum(diffs)/max(1,len(diffs)))
    if min(len(blue), red) < 100:
        raise ValueError(f"Missing painted face in {path}. Blue {len(blue)}, red {red}.")
    return gradients


def main():
    parser = argparse.ArgumentParser(description="Check native per-face texturing and a 90-degree UV rotation in both mission writers.")
    parser.add_argument("--game", type=Path, required=True)
    parser.add_argument("--iso", type=Path, default=default_iso())
    args = parser.parse_args()
    parent = ROOT / "build/level-editor/finish-check"
    parent.mkdir(parents=True, exist_ok=True)
    work = Path(tempfile.mkdtemp(dir=parent))
    print(work, flush=True)
    for mode in ("rooms", "vineyard"):
        directions = []
        for angle in (0,90):
            folder = work / f"{mode}-{angle}"
            mission = build_case(folder, args.iso.resolve(), mode == "vineyard", angle)
            render(folder, args.game.resolve(), mission)
            directions.append(measure(folder / "frame00240.png"))
        horizontal, vertical = directions
        print(mode, directions, flush=True)
        if horizontal[0] < 2*horizontal[1] or vertical[1] < 2*vertical[0]:
            raise ValueError(f"The texture failed to rotate on the {mode} crate.")


if __name__ == "__main__":
    main()
