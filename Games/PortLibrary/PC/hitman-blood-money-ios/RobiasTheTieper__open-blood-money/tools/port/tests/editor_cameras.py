import argparse
import json
import math
import os
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))

from tools.port.disc import default_iso
from tools.port.editor import blockout, variant
from tools.port.scene import glb
from tools.port.tests.editor_surfaces import striped_image

OBSERVE = """
local frame = 0
obm.on("frame", function(dt)
    local p = obm.player.get()
    if dt <= 0 or not p then return end
    frame = frame + 1
    if frame == 190 or frame == 300 then obm.world.set_pos(p.ref,210,2,-185) end
    if frame == 258 then obm.world.set_pos(p.ref,-210,2,-185) end
    if frame % 5 ~= 0 then return end
    local c = obm.camera.get_pose()
    if not c then return end
    local d = {p.x-c.x, p.y+135-c.y, p.z-c.z}
    local dot = (d[1]*c.fx + d[2]*c.fy + d[3]*c.fz) / math.sqrt(d[1]^2+d[2]^2+d[3]^2)
    obm.log(string.format("camera_sample %d %.2f %.2f %.2f %.2f %.2f %s",frame,c.x,c.y,c.z,c.fx,dot,tostring(obm.hud.osd_visible())))
end)
"""


def build_case(folder, iso):
    project = blockout.make_project()
    project["objects"][0].update(ambient=[.85,.85,.85], ceilingLight=False)
    key, source = striped_image()
    project["surfaceSources"] = {key: source}
    crate = dict(kind="Crate", name="Lens chart", id="1"*32, x=0, y=0, z=0, yaw=0, length=115, width=80, height=160,
                 material="Limestone", finishes=dict(south=dict(image=key)))
    pose = dict(x=0,y=0,z=0,pan=0,tilt=-9,fov=40,seconds=1.5,blend="cut")
    opening = dict(kind="Camera", id="a"*32, name="Lens test", x=0, y=160, z=-330, yaw=0, autoplay=True, hideHud=True,
                   keys=[pose, dict(pose, fov=85), dict(pose, fov=85, blend="linear"), dict(pose, fov=74, x=150, pan=25, seconds=.5)])
    tracking = dict(kind="Camera", id="b"*32, name="Follow player", x=400, y=260, z=310, yaw=0, track="player",
                    hideHud=True, keys=[dict(pose, seconds=20)])
    play = dict(kind="Trigger", id="c"*32, name="Monitor on", x=210,y=0,z=-185, yaw=0, length=90,width=90,height=220,
                effect="camera_play", cameraId=tracking["id"], frequency="repeat", message="Monitor on")
    stop = dict(play, id="d"*32, name="Monitor off", x=-210, effect="camera_stop", message="Monitor off")
    project["objects"].extend((crate, opening, tracking, play, stop))
    mod = folder / "mods/mission"
    variant.build(iso, project, mod)
    probe = folder / "mods/probe"
    probe.mkdir()
    (probe / "mod.json").write_text(json.dumps(dict(schema_version=1, id="editor.shot_test",name="Camera observer",
                                                     version="1",entry=dict(lua="observer.lua"))))
    (probe / "observer.lua").write_text(OBSERVE)
    user = folder / "user"
    user.mkdir()
    (user / "obm.config.json").write_text(json.dumps({"game": {"disc": str(iso), "version": "ps2"}}), encoding="utf-8")
    (folder / "controls.txt").write_text("965 995 Backspace\n")
    return json.loads((mod / "mod.json").read_bytes())["id"]


def render(folder, game, mission):
    env = dict(os.environ, SDL_VIDEODRIVER="offscreen", SDL_AUDIODRIVER="dummy", OPENBLOOD_FRAMES="365",
               OPENBLOOD_DETERMINISTIC="1", OPENBLOOD_MODS_DIR=str(folder / "mods"), OPENBLOOD_USER_DIR=str(folder / "user"),
               OPENBLOOD_ENABLE_MOD=mission + ",editor.shot_test", OPENBLOOD_ONLY_MODS="1", OPENBLOOD_LAUNCHER_PLAY="quick",
               OPENBLOOD_LAUNCHER_MISSION="13", OPENBLOOD_NO_MOVIES="1", OPENBLOOD_EDITOR_SKIP_BRIEFING="1",
               OPENBLOOD_CAPTURE_DIR=str(folder), OPENBLOOD_CAPTURE_EVERY="30", OPENBLOOD_CAPTURE_LIMIT="7",
               OPENBLOOD_INPUT_SCRIPT=str(folder/"controls.txt"))
    with (folder / "game.log").open("wb") as log:
        subprocess.run([game], env=env, cwd=game.parent, stdout=log, stderr=subprocess.STDOUT, timeout=240, check=True)


def chart_width(path):
    w,h,rgba = glb.png_decode(path.read_bytes())
    xs = []
    for y in range(h//3, h*2//3, 4):
        for x in range(w//12, w*11//12):
            i = (y*w+x)*4
            r,g,b = rgba[i:i+3]
            if b > max(r+40,g+30) and b > 85:
                xs.append(x)
    if not xs:
        raise ValueError(f"Lens chart is missing in {path}.")
    return max(xs)-min(xs)+1


def verify(folder):
    rows = (folder/"game.log").read_text(errors="replace").splitlines()
    for identity, expected in (("a"*32, ["start","key 2","key 3","key 4","end"]), ("b"*32, ["start","stop","start","skip"])):
        events = [row.split(identity+" ")[1].split(" ",1)[1] for row in rows if "editor_event camera "+identity+" " in row]
        if events != expected:
            raise ValueError(f"Expected {expected}, recorded {events}. See {folder}.")
    samples = [row.split("camera_sample ")[1].split() for row in rows if "] camera_sample " in row]
    by_frame = {int(n):(float(x),float(y),float(z),float(fx),float(dot),hud=="true") for n,x,y,z,fx,dot,hud in samples}
    position = by_frame[30]
    if position[:4] != (0,160,-330,0) or position[5] or by_frame[70][:3] != position[:3]:
        raise ValueError(f"Camera moved or showed the HUD during the lens cut. See {folder}.")
    if not 30 < by_frame[120][0] < 135 or not -.4 < by_frame[120][3] < -.06:
        raise ValueError(f"Camera did not travel and turn between keys. See {folder}.")
    if min(by_frame[n][4] for n in (205,220,230,310)) < .995 or not all(by_frame[n][5] for n in (175,280,355)):
        raise ValueError(f"Player tracking or HUD restoration failed. See {folder}.")
    narrow,wide = (chart_width(folder/f"frame{n:05}.png") for n in (150,180))
    expected = math.tan(math.radians(85/2))/math.tan(math.radians(40/2))
    if abs(narrow/wide-expected) > .09:
        raise ValueError(f"Expected a {expected:.2f} lens ratio. Measured widths {narrow}, {wide}.")
    print(f"40° and 85° chart widths {narrow} and {wide} px. Interpolated travel, player tracking, stop, skip and HUD restoration passed.",flush=True)


def main():
    parser = argparse.ArgumentParser(description="Measure native cinematic lenses, interpolated poses and trigger playback.")
    parser.add_argument("--game",required=True,type=Path)
    parser.add_argument("--iso",type=Path,default=default_iso())
    args = parser.parse_args()
    work = ROOT/"build/level-editor/camera-check"
    work.mkdir(parents=True,exist_ok=True)
    folder = Path(tempfile.mkdtemp(dir=work))
    print(folder,flush=True)
    mission = build_case(folder,args.iso.resolve())
    render(folder,args.game.resolve(),mission)
    verify(folder)


if __name__ == "__main__":
    main()
