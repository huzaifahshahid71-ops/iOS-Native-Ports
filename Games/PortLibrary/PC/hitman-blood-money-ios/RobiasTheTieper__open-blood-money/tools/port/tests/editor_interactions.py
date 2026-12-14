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

OBSERVE = """
local frame = 0
obm.on("frame",function(dt)
    local p = obm.player.get()
    if dt <= 0 or not p then return end
    frame = frame + 1
    if frame == 35 or frame == 95 or frame == 195 then obm.world.set_pos(p.ref,200,2,-185) end
    if frame == 75 then obm.world.set_pos(p.ref,-210,2,-185) end
    if frame == 155 then obm.world.set_pos(p.ref,0,2,215) end
    if obm.input.just_pressed("F") or obm.input.just_pressed("E") then
        obm.log(string.format("control_press %d %.0f %.0f %s", frame, p.x, p.z, obm.input.is_down("F") and "F" or "E"))
    end
end)
"""


def setup(folder, iso):
    doc = blockout.make_project()
    gate = dict(kind="Trigger", name="Enable terminal", id="3"*32, x=-210, y=0, z=-185, yaw=0, width=100,length=90,height=180,
                effect="info", message="Terminal available")
    lamp = dict(kind="Light", name="Terminal lamp", id="4"*32, x=170,y=145,z=-275,yaw=0,lighting="dynamic",lamp="point",
                color=[.2,1,.3],range=370,brightness=1,pitch=75,cone=32,enabled=False)
    tone = dict(kind="Sound",name="Terminal bell",id="5"*32,x=200,y=100,z=-200,yaw=0,spread="point",clip="alarm",clipName="Bell",
                volume=.8,range=850,enabled=False,loop=True,fade=0)
    use = dict(gate,id="6"*32,name="Terminal",x=200,edge="use",key="F",prompt="Test indicator",requires=gate["id"],
               frequency="repeat",outputs=[dict(effect="light_toggle",lightId=lamp["id"],delay=0),
                                          dict(effect="sound_play",soundId=tone["id"],delay=.45),
                                          dict(effect="sound_stop",soundId=tone["id"],delay=1.35)])
    decoy = dict(use,id="7"*32,name="Spare terminal",x=235,prompt="Use spare terminal",outputs=[])
    doc["objects"].extend([decoy,use,gate,lamp,tone])
    level = folder/"mods/mission"
    variant.build(iso,doc,level)
    observer = folder/"mods/probe"
    observer.mkdir()
    (observer/"mod.json").write_text(json.dumps(dict(schema_version=1,id="editor.use_test",name="Control observer",
                                                      version="1",entry=dict(lua="observe.lua"))))
    (observer/"observe.lua").write_text(OBSERVE)
    user = folder/"user"
    user.mkdir()
    (user / "obm.config.json").write_text(json.dumps({"game": {"disc": str(iso), "version": "ps2"}}), encoding="utf-8")
    (folder/"controls.txt").write_text("135 150 F\n320 338 E\n393 425 F\n435 450 F\n510 525 F\n615 640 F\n")
    return json.loads((level/"mod.json").read_bytes())["id"]


def verify(folder):
    rows = (folder/"game.log").read_text(errors="replace").splitlines()
    def marks(kind, id):
        return [r.split(id+" ")[1].split() for r in rows if "editor_event "+kind+" "+id+" " in r]
    gate = marks("trigger","3"*32)
    uses = marks("trigger","6"*32)
    outputs = marks("output","6"*32)
    keys = [r.split("control_press ")[1].split() for r in rows if "] control_press " in r]
    if len(gate)!=1 or len(uses)!=2 or len(outputs)!=6 or len(keys)!=6 or len(marks("trigger","7"*32))!=1:
        raise ValueError(f"Unexpected activations, keys {keys}, gate {gate}, uses {uses}, outputs {outputs}. See {folder}.")
    if [k[3] for k in keys] != ["F","E","F","F","F","F"] or int(gate[0][0]) >= int(uses[0][0]):
        raise ValueError(f"The terminal activated before its prerequisite. See {folder}.")
    if abs(int(marks("trigger","7"*32)[0][0])-int(keys[3][0])*33.2)>110:
        raise ValueError(f"The spare prompt did not wait for the main terminal to become busy. See {folder}.")
    for i, activation in enumerate(uses):
        ms = int(activation[0])
        press = int(keys[2 if i == 0 else 5][0])
        if abs(ms-press*33.2) > 110:
            raise ValueError(f"Terminal fired at {ms} outside the intended keypress at frame {press}. See {folder}.")
        for j, (time,slot,result) in enumerate(outputs[i*3:i*3+3]):
            if int(slot)!=j+1 or result!="applied" or abs(int(time)-ms-(0,450,1350)[j]) > 40:
                raise ValueError(f"The linked action sequence changed: {outputs}. See {folder}.")
    print("Two deliberate F presses ran all six outputs. The prerequisite, wrong key, overlapping prompt, held key, active sequence and out-of-range presses passed.",flush=True)


def main():
    parser = argparse.ArgumentParser(description="Play a native switch with a prerequisite and timed outputs.")
    parser.add_argument("--iso",default=default_iso(),type=Path)
    parser.add_argument("--game",required=True,type=Path)
    args = parser.parse_args()
    parent = ROOT/"build/level-editor/interaction-check"
    parent.mkdir(parents=True,exist_ok=True)
    folder = Path(tempfile.mkdtemp(dir=parent))
    print(folder,flush=True)
    mission = setup(folder,args.iso.resolve())
    game = args.game.resolve()
    env = dict(os.environ,SDL_VIDEODRIVER="offscreen",SDL_AUDIODRIVER="dummy",OPENBLOOD_FRAMES="285",OPENBLOOD_DETERMINISTIC="1",
               OPENBLOOD_MODS_DIR=str(folder/"mods"),OPENBLOOD_USER_DIR=str(folder/"user"),OPENBLOOD_ENABLE_MOD=mission+",editor.use_test",
               OPENBLOOD_ONLY_MODS="1",OPENBLOOD_LAUNCHER_PLAY="quick",OPENBLOOD_LAUNCHER_MISSION="13",OPENBLOOD_NO_MOVIES="1",
               OPENBLOOD_EDITOR_SKIP_BRIEFING="1",OPENBLOOD_INPUT_SCRIPT=str(folder/"controls.txt"),
               OPENBLOOD_CAPTURE_DIR=str(folder),OPENBLOOD_CAPTURE_EVERY="240",OPENBLOOD_CAPTURE_LIMIT="2")
    with (folder/"game.log").open("wb") as log:
        subprocess.run([game],cwd=game.parent,env=env,stdout=log,stderr=subprocess.STDOUT,timeout=240,check=True)
    verify(folder)


if __name__ == "__main__":
    main()
