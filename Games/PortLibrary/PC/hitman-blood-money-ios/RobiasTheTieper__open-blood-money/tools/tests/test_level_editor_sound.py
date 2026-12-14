import array
import base64
import copy
import io
import json
import tempfile
import unittest
import wave
from pathlib import Path

from tools.port.editor import blockout, diagnostics, gallery, prefabs, sound, triggers, variant
from tools.port.editor.project import release_names


def emitter(**values):
    item = dict(kind="Sound", name="Vent", id="a" * 32, x=0, y=125, z=0, yaw=0, spread="point", range=900,
                volume=.8, fade=.3, enabled=True, loop=True, clip="hum", clipName="Ventilation hum")
    return dict(item, **values)


def switch():
    return dict(kind="Trigger", name="Power", id="b" * 32, x=260, y=0, z=0, yaw=0, length=100, width=100,
                height=240, effect="sound_stop", soundId="a" * 32, message="Fan stopped")


def test_clip_recipe_and_references():
    project = blockout.make_project()
    project["objects"].extend([emitter(), switch()])
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        data = sound.preset_clip("alarm")
        source = root / "Bell.wav"
        source.write_bytes(data)
        key, encoded, seconds = sound.import_clip(source)
        assert 1 < seconds < 2
        item = project["objects"][-2]
        item.update(clip=key, clipName="Bell", spread="room")
        project["audioSources"] = {key: encoded}
        variant.validate(project)
        report = diagnostics.check_placements(project, gallery.gallery_map(project))
        assert not report["issues"] and report["soundRooms"][item["id"]] == blockout.key(project["objects"][0])
        gallery.export_recipe(project, root / "source")
        names = release_names(project)
        level = root / "source/levels" / names["level_id"]
        assert (level / "sounds" / sound.filename(key)).read_bytes() == data
        recipe = json.loads((level / "level.json").read_bytes())
        assert recipe["mission"]["sounds"][-1]["wav"] == "sounds/" + sound.filename(key)
        assert sound.filename(key) in (level / "mission.lua").read_text()
        only = copy.deepcopy(project)
        only["objects"].pop(-2)
        only.pop("audioSources")
        with unittest.TestCase().assertRaisesRegex(ValueError, "sound emitter"):
            triggers.trigger_script(only)
        assert any("sound emitter" in row["message"] for row in diagnostics.check_placements(only, gallery.gallery_map(only))["issues"])
        source.write_bytes(data[:-4])
        with unittest.TestCase().assertRaisesRegex(ValueError, "incomplete"):
            sound.import_clip(source)
        project["audioSources"][key] = base64.b64encode(sound.preset_clip("hum")).decode()
        with unittest.TestCase().assertRaisesRegex(ValueError, "fingerprint"):
            variant.validate(project)


def test_spatial_audition():
    item = emitter(volume=1, range=1000, x=500, y=0)
    left, right = sound.gains(item, [0, 0, 0], [1, 0, 0])
    assert abs(left - .0875) < 1e-8 and abs(right - .3125) < 1e-8
    assert sound.gains(item, [0, 0, 0], [-1, 0, 0]) == (right, left)
    assert sound.gains(item, [2000, 0, 0], [1, 0, 0]) == (0, 0)
    assert sound.gains(dict(item, spread="room"), [0, 0, 0], [1, 0, 0], False) == (0, 0)
    data = sound.preset_clip("hum")
    info = sound.clip_info(data)
    assert info["channels"] == 1 and info["seconds"] == 2 and len(info["peaks"]) == 128 and max(info["peaks"]) > .2
    with tempfile.TemporaryDirectory() as tmp:
        for width in (1, 2, 3, 4):
            source = io.BytesIO()
            with wave.open(source, "wb") as wav:
                wav.setparams((2, width, 22050, 0, "NONE", ""))
                wav.writeframes(bytes([192, 192]) * 100 if width == 1 else (1 << (width*8-2)).to_bytes(width, "little", signed=True) * 200)
            dest = Path(tmp) / "mix.wav"
            sound.audition_wav(source.getvalue(), (left, right), dest)
            with wave.open(str(dest)) as wav:
                assert wav.getnchannels() == 2 and wav.getsampwidth() == 2 and wav.getnframes() == 100
                samples = array.array("h", wav.readframes(1))
                assert list(samples) == [round(16384 * left), round(16384 * right)]


def test_sound_prefab():
    import hashlib
    data = sound.preset_clip("alarm")
    key = hashlib.sha256(data).hexdigest()
    project = blockout.make_project()
    project["audioSources"] = {key: base64.b64encode(data).decode()}
    project["objects"].extend([emitter(clip=key), switch()])
    ids = [o["id"] for o in project["objects"][-2:]]
    prefabs.create(project, ids, "Alarm panel")
    asset = next(iter(project["prefabs"]))
    bundle = prefabs.bundle(project, asset)
    assert list(bundle["audioSources"]) == [key]
    fresh = blockout.make_project()
    imported = prefabs.import_bundle(fresh, bundle)
    placed = prefabs.place(fresh, imported, [0, 0, 0, 90])
    variant.validate(fresh)
    panel = next(o for o in fresh["objects"] if o["id"] in placed and o["kind"] == "Trigger")
    assert panel["soundId"] in placed and panel["soundId"] != ids[0]
    bundle["audioSources"] = {}
    with unittest.TestCase().assertRaisesRegex(ValueError, "WAV source"):
        prefabs.import_bundle(blockout.make_project(), bundle)


def load_tests(loader, tests, pattern):
    return unittest.TestSuite(unittest.FunctionTestCase(test) for test in (test_clip_recipe_and_references, test_spatial_audition, test_sound_prefab))
