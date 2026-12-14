import argparse
import array
import json
import math
import os
import struct
import subprocess
import sys
import tempfile
import wave
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))

from tools.port.disc import default_iso
from tools.port.editor import blockout, sound, variant


def tone(folder, hz):
    path = folder / f"{hz}Hz.wav"
    samples = [round(11000 * math.sin(2 * math.pi * hz * i / 48000)) for i in range(48000)]
    with wave.open(str(path), "wb") as wav:
        wav.setparams((1, 2, 48000, 0, "NONE", ""))
        wav.writeframes(struct.pack("<48000h", *samples))
    return sound.import_clip(path)[:2]


def amplitudes(samples, hz):
    size = 4800
    cosine = [math.cos(2 * math.pi * hz * t / 48000) for t in range(size)]
    sine = [math.sin(2 * math.pi * hz * t / 48000) for t in range(size)]
    windows = []
    for start in range(0, len(samples) // 2 - size, 12000):
        gains = []
        for channel in (0, 1):
            values = samples[2*start+channel:2*(start+size)+channel:2]
            gains.append(2 * math.hypot(sum(v*c for v, c in zip(values, cosine)), sum(v*s for v, s in zip(values, sine))) / size)
        windows.append(gains)
    return windows


def main():
    parser = argparse.ArgumentParser(description="Walk through a doorway and measure both speakers in the game's stereo output.")
    parser.add_argument("--game", type=Path, required=True)
    parser.add_argument("--iso", type=Path, default=default_iso())
    args = parser.parse_args()
    parent = ROOT / "build/level-editor/audio-check"
    parent.mkdir(parents=True, exist_ok=True)
    folder = Path(tempfile.mkdtemp(dir=parent))
    print(folder, flush=True)
    project = blockout.make_project()
    room = project["objects"][0]
    project["objects"].append(dict(room, id="d"*32, name="Workshop", x=1200))
    project["objects"][1].update(x=430, z=0)
    project["audioSources"] = {}
    for hz, spread, key in ((997, "point", "a"), (1733, "room", "b")):
        clip, data = tone(folder, hz)
        project["audioSources"][clip] = data
        project["objects"].append(dict(kind="Sound", id=key*32, name=spread, clip=clip, clipName=f"{hz} Hz",
                                       x=430, y=135, z=210, yaw=0, spread=spread, volume=.8, range=1100, fade=.12, loop=True, enabled=True))
    for x, action, key in ((800, "sound_play", "e"), (1130, "sound_stop", "f")):
        project["objects"].append(dict(kind="Trigger", id=key*32, name=action, soundId="a"*32, effect=action, message=action,
                                       x=x, y=0, z=0, yaw=0, width=240, length=120, height=240, frequency="repeat"))
    mod = folder / "mods/mission"
    variant.build(args.iso.resolve(), project, mod)
    manifest = json.loads((mod / "mod.json").read_bytes())
    probe = folder / "mods/probe"
    probe.mkdir()
    (probe / "mod.json").write_text(json.dumps(dict(schema_version=1, id="editor.ears", name="Room probe", version="1", entry=dict(lua="check.lua"))))
    (probe / "check.lua").write_text('local last="" obm.on("frame",function(dt) local p=obm.player.get()\n'
                                     'if p and p.room~=last then last=p.room obm.log("editor_ears "..last) end end)')
    controls = folder / "pad.txt"
    controls.write_text("0 540 pad 1\n128 290 lefty -1\n320 510 lefty 1\n")
    user = folder / "user"
    user.mkdir()
    (user / "obm.config.json").write_text(json.dumps({"game": {"disc": str(args.iso.resolve()), "version": "ps2"}}), encoding="utf-8")
    capture = folder / "mixed.s16le"
    env = dict(os.environ, SDL_VIDEODRIVER="offscreen", SDL_AUDIODRIVER="dummy", OPENBLOOD_MODS_DIR=str(folder / "mods"),
               OPENBLOOD_USER_DIR=str(user), OPENBLOOD_ENABLE_MOD=manifest["id"]+",editor.ears", OPENBLOOD_ONLY_MODS="1",
               OPENBLOOD_LAUNCHER_PLAY="quick", OPENBLOOD_LAUNCHER_MISSION="13", OPENBLOOD_NO_MOVIES="1",
               OPENBLOOD_EDITOR_SKIP_BRIEFING="1", OPENBLOOD_FRAMES="525", OPENBLOOD_INPUT_SCRIPT=str(controls),
               OPENBLOOD_SOUND_DUMP=str(capture), OPENBLOOD_SOUND_DUMP_SECONDS="45")
    env.pop("OPENBLOOD_DETERMINISTIC", None)
    game = args.game.resolve()
    log = folder / "game.log"
    with log.open("wb") as file:
        subprocess.run([game], cwd=game.parent, env=env, stdout=file, stderr=subprocess.STDOUT, timeout=240, check=True)
    lines = log.read_text(errors="replace").splitlines()
    rooms = [l.split("editor_ears ")[1] for l in lines if "] editor_ears R" in l]
    if rooms[:3] != [blockout.key(room), "R"+"d"*32, blockout.key(room)]:
        raise ValueError(f"47 did not cross and return through the doorway. {rooms}")
    for key in "ab":
        states = [l.split()[-1] for l in lines if "editor_event sound " + key*32 in l]
        if "stop" not in states or states.count("play") < 2 or "unavailable" in states:
            raise ValueError(f"Missing emitter transitions. {states}")
    samples = array.array("h")
    samples.frombytes(capture.read_bytes())
    if sys.byteorder != "little":
        samples.byteswap()
    point, ambient = (amplitudes(samples, hz) for hz in (997, 1733))
    if not any(max(l, r) > 1500 and max(l, r) > 1.3 * min(l, r) for l, r in point):
        raise ValueError("The imported point source did not pan.")
    if not any(min(l, r) > 4000 and abs(l-r) < .06 * l for l, r in ambient):
        raise ValueError("The room ambience did not play equally in both channels.")
    if not any(max(ambient[i]) < 150 and max(ambient[i+1]) < 150 for i in range(3, len(ambient)-2)):
        raise ValueError("The room ambience remained audible beyond the doorway.")
    if not any(max(pair) < 120 for pair in point[3:]):
        raise ValueError("The switch did not silence the point source.")
    print(f"Measured {len(samples)/96000:.1f} seconds of stereo PCM. Both named sources stopped and resumed.", flush=True)


if __name__ == "__main__":
    main()
