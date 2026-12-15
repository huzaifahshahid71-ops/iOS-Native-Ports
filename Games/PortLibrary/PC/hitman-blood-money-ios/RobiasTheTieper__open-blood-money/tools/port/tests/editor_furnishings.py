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
from tools.port.editor import variant
from tools.port.scene import glb

CHAIR = (2463, 100, -2251)
COPY = (-525, -113.5, 2750)
PEER = (2181.5, 0, 1173.2)
CAMERAS = {
    "chair": (CHAIR, (2554, 220, -2106), (2564, 100, -1955)),
    "copy": (COPY, (-435, 8, 2900), (-370, -111, 2970)),
    "peer": (PEER, (2270, 115, 1020), (2432, 0, 922)),
}


def sample(iso):
    mission = variant.mission_map(variant.read_scene(iso))
    source = next(p["source"] for p in mission["furnishings"] if p["source"].endswith("HF_ChairB_03#2488"))
    raw = struct.pack("<HH", 16, 16) + bytes((15, 95, 252, 255)) * 256
    key = hashlib.sha256(raw).hexdigest()
    chair = dict(
        kind="Prop",
        name="Copied dining chair",
        asset="Dining chair",
        x=COPY[0],
        y=COPY[1],
        z=COPY[2],
        yaw=180,
        length=62,
        width=77,
        height=101,
        id="b" * 32,
    )
    brush = dict(image=key, label="Blue upholstery")
    original = dict(version=2, mission="M01", objects=[chair])
    changed = dict(
        original,
        objects=[dict(chair, materialSlots={"432": brush})],
        stockFinishes={source: {"432": brush}},
        surfaceSources={key: base64.b64encode(raw).decode()},
    )
    return original, changed


def build_case(folder, iso, project):
    variant.build(iso, project, folder / "mods/mission", start=[2564, 100, -1955])
    probe = folder / "mods/probe"
    probe.mkdir()
    (probe / "mod.json").write_text(
        json.dumps(
            dict(
                schema_version=1,
                id="editor.furniture_check",
                name="Furniture check",
                version="1",
                entry=dict(lua="camera.lua"),
            )
        )
    )
    user = folder / "user"
    user.mkdir()
    (user / "obm.config.json").write_text(json.dumps({"game": {"disc": str(iso), "version": "ps2"}}), encoding="utf-8")


def set_view(folder, view):
    (x, y, z), eye, player = CAMERAS[view]
    text = f"""
local frame = 0
obm.on("frame", function(dt)
  local p = obm.player.get()
  if not p or dt<=0 then return end
  frame=frame+1
  if frame==2 then obm.world.set_pos(p.ref,{player[0]},{player[1] + 2},{player[2]}) end
  obm.lights.add_point("testLamp",{eye[0]},{eye[1]},{eye[2]},1,1,1,600,1.25,true)
  obm.camera.set_override({eye[0]},{eye[1]},{eye[2]},{x},{y + 48},{z},1,{{move_camera=true,horizontal_fov=55}})
  if frame==20 then
    local hit=obm.world.raycast({x},{y + 125},{z + 3},{x},{y + 6},{z + 3})
    obm.log("chair_ray down " .. tostring(hit and hit.name) .. " " .. tostring(hit and hit.dist))
    for _, height in ipairs({{30,48,68,80}}) do
      local hit = obm.world.raycast({x},{y}+height,{z + 90},{x},{y}+height,{z - 90})
      obm.log("chair_ray " .. height .. " " .. tostring(hit and hit.name) .. " " .. tostring(hit and hit.dist))
    end
  end
end)
"""
    (folder / "mods/probe/camera.lua").write_text(text)


def render(folder, view, game):
    out = folder / view
    out.mkdir()
    env = dict(
        os.environ,
        SDL_VIDEODRIVER="offscreen",
        SDL_AUDIODRIVER="dummy",
        OPENBLOOD_DETERMINISTIC="1",
        OPENBLOOD_USER_DIR=str(folder / "user"),
        OPENBLOOD_MODS_DIR=str(folder / "mods"),
        OPENBLOOD_ONLY_MODS="1",
        OPENBLOOD_ENABLE_MOD="openblood.vineyard_editor,editor.furniture_check",
        OPENBLOOD_LAUNCHER_PLAY="quick",
        OPENBLOOD_LAUNCHER_MISSION="13",
        OPENBLOOD_NO_MOVIES="1",
        OPENBLOOD_FRAMES="250",
        OPENBLOOD_DEBUG_UI="closed",
        OPENBLOOD_CAPTURE_DIR=str(out),
        OPENBLOOD_CAPTURE_EVERY="240",
        OPENBLOOD_CAPTURE_LIMIT="2",
    )
    with (out / "game.log").open("wb") as log:
        subprocess.run([game], cwd=game.parent, env=env, stdout=log, stderr=subprocess.STDOUT, timeout=180, check=True)


def measurements(folder):
    width, height, rgba = glb.png_decode((folder / "frame00240.png").read_bytes())
    blue = 0
    for y in range(height // 5, height * 4 // 5, 2):
        for x in range(width // 5, width * 4 // 5, 2):
            i = 4 * (y * width + x)
            r, g, b = rgba[i : i + 3]
            blue += b > max(r * 1.4 + 7, g * 1.4 + 6)
    rays = [
        s.split("] chair_ray ")[1]
        for s in (folder / "game.log").read_text(errors="replace").splitlines()
        if "] chair_ray " in s
    ]
    return blue, rays, hashlib.sha256(rgba).hexdigest()


def main():
    parser = argparse.ArgumentParser(
        description="Paint one stock chair and its placed copy, then check a second chair and game collision rays."
    )
    parser.add_argument("--game", required=True, type=Path)
    parser.add_argument("--iso", default=default_iso(), type=Path)
    args = parser.parse_args()
    parent = ROOT / "build/level-editor"
    parent.mkdir(parents=True, exist_ok=True)
    work = Path(tempfile.mkdtemp(dir=parent, prefix="furniture-check-"))
    print(work, flush=True)
    comparisons = {}
    for label, project in zip(("original", "painted"), sample(args.iso)):
        folder = work / label
        build_case(folder, args.iso.resolve(), project)
        for view in CAMERAS:
            set_view(folder, view)
            render(folder, view, args.game.resolve())
            values = measurements(folder / view)
            print(label, view, *values[:2], flush=True)
            expected = "Editor_Prop_1" if view == "copy" else "HF_ChairB_03"
            if not any(expected in ray for ray in values[1]):
                raise ValueError(f"The probes missed the {view}.")
            if label == "original":
                comparisons[view] = values
            else:
                previous = comparisons[view]
                if view == "peer" and previous != values:
                    raise ValueError("Another chair sharing the original mesh changed.")
                if view != "peer" and values[0] < previous[0] + 100:
                    raise ValueError(f"The new upholstery was not visible on the {view}.")
                if not values[1] or values[1] != previous[1]:
                    raise ValueError(f"The collision rays differed on the {view}.")


if __name__ == "__main__":
    main()
