import argparse
import json
import os
import subprocess
import sys
import shutil
import tempfile
import zipfile
from pathlib import Path
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))

from tools.port.disc import default_iso
from tools.port.editor import variant
from tools.port.scene import build_scene, glb, gms

PROBE = """
local batch = 1
obm.on("frame", function(dt)
  local player = obm.player.get()
  if dt <= 0 or not player then return end
  obm.camera.set_override(1045,-722,-1730,1130,-798,-1460,1,{move_camera=true})
  for i = batch, math.min(batch + 95, #owners) do
    local owner = owners[i]
    local links = obm.world.light_links(owner)
    if links then
      local ids = {}
      for _, link in ipairs(links) do ids[#ids+1] = numbers[link.ref] or -1 end
      table.sort(ids)
      obm.log(string.format("lighting_owner %d %d", numbers[owner], #ids))
      for first = 1, #ids, 12 do
        obm.log("lighting_members " .. numbers[owner] .. " " ..
          table.concat(ids," ", first, math.min(first+11,#ids)))
      end
    else
      obm.log("lighting_missing " .. numbers[owner])
    end
  end
  batch = batch + 96
end)
"""


def read_scene_file(folder):
    archive = next((folder / "mods/mission/raw").rglob("*.ZIP"))
    with zipfile.ZipFile(archive) as bundle:
        name = next(n for n in bundle.namelist() if n.upper().endswith(".GMS"))
        return gms.parse(bundle.read(name))


def split_cellar_range(layout, scene, root):
    room = next(node for _, node in root.walk() if node.name == "M01_WineCellar_MainRoom_03a")
    added = next(node for node in room.children if node.name == "Editor_Crate_1")
    room.children.remove(added)
    before = next(i for i, node in enumerate(room.children) if node.compiled.geom_nr == 4062)
    room.children.insert(before, added)
    return layout(scene, root)


def seed_wrong_link(folder):
    archive = next((folder / "mods/mission/raw").rglob("*.ZIP"))
    temp = archive.with_suffix(".pending")
    with zipfile.ZipFile(archive) as original, zipfile.ZipFile(temp, "w") as changed:
        for info in original.infolist():
            data = original.read(info)
            if info.filename.upper().endswith(".GMS"):
                scene = gms.parse(data)
                owner = next(g for g in scene.geoms if g.geom_nr == 4113)
                entries = scene.light_table.lists[owner.light_list].entries
                slots = dict(zip((g.geom_nr for g in scene.geoms), build_scene.simulate_refs(scene)))
                before = variant.light_offset(slots[4062])
                replacement = max(
                    (g for g in scene.geoms if g.geom_type == build_scene.GEOMCLASS_STDOBJ), key=lambda g: g.geom_nr
                )
                address = next(i for i, e in enumerate(entries) if e & ~7 == before)
                entries[address] = variant.light_offset(slots[replacement.geom_nr]) | (entries[address] & 7)
                data = gms.write(scene)
            changed.writestr(info, data)
    temp.replace(archive)


def build_case(folder, iso, mode):
    project = dict(version=2, mission="M01", objects=[])
    if mode != "stock":
        project["objects"].append(
            dict(
                kind="Crate",
                name="Cellar crate",
                x=650,
                y=-900,
                z=-1360,
                yaw=0,
                width=50,
                length=60,
                height=60,
                material="Timber",
            )
        )
    mission = folder / "mods/mission"
    if mode == "split":
        ordinary_layout = build_scene.layout_gms
        with patch.object(
            build_scene, "layout_gms", side_effect=lambda g, root: split_cellar_range(ordinary_layout, g, root)
        ):
            variant.build(iso, project, mission, start=[1115, -900, -1475])
    else:
        variant.build(iso, project, mission, start=[1115, -900, -1475])
    scene = read_scene_file(folder)
    slots = {slot: geom for slot, geom in zip(build_scene.simulate_refs(scene), scene.geoms)}
    numbers = [-1, *(slots[i].geom_nr for i in range(2, len(slots) + 2))]
    owners = [i for i, geom in sorted(slots.items()) if geom.light_list is not None]
    probe = folder / "mods/probe"
    probe.mkdir()
    (probe / "mod.json").write_text(
        json.dumps(
            dict(
                schema_version=1,
                id="editor.stock_lights",
                name="Stock lighting check",
                version="1",
                entry=dict(lua="probe.lua"),
            )
        )
    )
    (probe / "probe.lua").write_text(
        "local numbers={" + ",".join(map(str, numbers)) + "}\nlocal owners={" + ",".join(map(str, owners)) + "}\n" + PROBE
    )
    user = folder / "user"
    user.mkdir()
    (user / "obm.config.json").write_text(json.dumps({"game": {"disc": str(iso), "version": "ps2"}}), encoding="utf-8")
    return len(owners)


def render(folder, game):
    env = dict(
        os.environ,
        SDL_VIDEODRIVER="offscreen",
        SDL_AUDIODRIVER="dummy",
        OPENBLOOD_FRAMES="245",
        OPENBLOOD_DETERMINISTIC="1",
        OPENBLOOD_MODS_DIR=str(folder / "mods"),
        OPENBLOOD_USER_DIR=str(folder / "user"),
        OPENBLOOD_ENABLE_MOD="openblood.vineyard_editor,editor.stock_lights",
        OPENBLOOD_ONLY_MODS="1",
        OPENBLOOD_LAUNCHER_PLAY="quick",
        OPENBLOOD_LAUNCHER_MISSION="13",
        OPENBLOOD_NO_MOVIES="1",
        OPENBLOOD_DEBUG_UI="closed",
        OPENBLOOD_CAPTURE_DIR=str(folder),
        OPENBLOOD_CAPTURE_EVERY="240",
        OPENBLOOD_CAPTURE_LIMIT="2",
    )
    with (folder / "game.log").open("wb") as log:
        subprocess.run([game], cwd=game.parent, env=env, stdout=log, stderr=subprocess.STDOUT, timeout=240, check=True)


def results(folder):
    rows = {}
    counts = {}
    for line in (folder / "game.log").read_text(errors="replace").splitlines():
        if "] lighting_owner " in line:
            number, count = map(int, line.split("] lighting_owner ")[1].split())
            counts[number] = count
            rows[number] = []
        elif "] lighting_members " in line:
            number, *members = map(int, line.split("] lighting_members ")[1].split())
            rows[number].extend(members)
    if any(len(rows[n]) != count for n, count in counts.items()):
        raise ValueError(f"An incomplete list was reported in {folder}.")
    return rows


def compare_images(original, changed):
    w, h, a = glb.png_decode(original.read_bytes())
    x, y, b = glb.png_decode(changed.read_bytes())
    if (w, h) != (x, y) or len(set(a)) < 128:
        raise ValueError("The fixed cellar camera did not produce a complete image.")
    pixels = w * h
    different = sum(any(abs(a[i + c] - b[i + c]) > 4 for c in range(3)) for i in range(0, len(a), 4))
    if different > pixels // 1000:
        raise ValueError(f"The cellar image changed at {different} pixels. See {changed}.")
    return different


def main():
    parser = argparse.ArgumentParser(description="Verify stock lighting in the running game after a campaign geometry edit.")
    parser.add_argument("--game", type=Path, required=True)
    parser.add_argument("--iso", type=Path, default=default_iso())
    args = parser.parse_args()
    parent = ROOT / "build/level-editor"
    parent.mkdir(parents=True, exist_ok=True)
    work = Path(tempfile.mkdtemp(prefix="stock-light-check-", dir=parent))
    print(work, flush=True)
    for mode in ("stock", "edited", "split", "wrong"):
        folder = work / mode
        if mode == "wrong":
            shutil.copytree(work / "split", folder, ignore=shutil.ignore_patterns("game.log", "frame*.png"))
            seed_wrong_link(folder)
        else:
            owners = build_case(folder, args.iso.resolve(), mode)
        render(folder, args.game.resolve())
        rows = results(folder)
        if len(rows) != owners or sum(bool(v) for v in rows.values()) < 2500:
            raise ValueError(f"Missing lighting observations in {folder}.")
        if mode == "stock":
            baseline = rows
            continue
        different = {key for key in rows.keys() | baseline.keys() if baseline.get(key) != rows.get(key)}
        if mode == "wrong":
            if different != {4113}:
                raise ValueError(f"The seeded cellar light error was not isolated: {different}")
            print("Detected the seeded link on cellar light Omni07.", flush=True)
        else:
            if different:
                raise ValueError(f"{len(different)} stock lighting lists changed. See {folder}.")
            pixels = compare_images(work / "stock/frame00240.png", folder / "frame00240.png")
            print(
                f"{mode}: {owners} native lists, {sum(map(len, rows.values()))} attachments, {pixels} changed pixels.",
                flush=True,
            )


if __name__ == "__main__":
    main()
