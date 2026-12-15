import copy
import json
import unittest
from pathlib import Path

from tools.port.editor import cameras, diagnostics, gallery, prefabs, triggers, variant


def project():
    return json.loads((Path(__file__).resolve().parents[1]/"port/editor/examples/night-shift.json").read_bytes())


def test_camera_validation():
    doc = project()
    first, tracked = cameras.shots(doc)
    variant.validate(doc)
    mission = gallery.gallery_map(doc)
    assert not diagnostics.check_placements(doc, mission)["issues"]
    for change in (dict(keys=[]), dict(keys=first["keys"]*17), dict(track="unknown"), dict(hideHud=1),
                   dict(keys=[dict(first["keys"][0], fov=180)]), dict(keys=[dict(first["keys"][0], seconds=float("nan"))])):
        with unittest.TestCase().assertRaises(ValueError):
            cameras.validate(dict(first, **change))
    tracked["autoplay"] = True
    with unittest.TestCase().assertRaisesRegex(ValueError, "one camera"):
        triggers.trigger_script(doc)
    tracked["autoplay"] = False
    tracked["track"] = "d"*32
    assert any("tracking" in issue["message"] for issue in diagnostics.check_placements(doc, mission)["issues"])
    with unittest.TestCase().assertRaisesRegex(ValueError, "existing actor"):
        triggers.trigger_script(doc)
    first["keys"][1]["x"] = 30000
    assert any("key 2" in issue["message"] for issue in diagnostics.check_placements(doc, mission)["issues"])
    doc["objects"].remove(tracked)
    with unittest.TestCase().assertRaisesRegex(ValueError, "Choose a camera"):
        triggers.trigger_script(doc)


def test_camera_prefab():
    doc = project()
    shot, tracked = cameras.shots(doc)
    actor = next(o for o in doc["objects"] if o["kind"] == "Guard")
    monitor = triggers.volumes(doc)[0]
    monitor.update(effect="camera_play", outputs=[])
    monitor["cameraId"], shot["track"] = shot["id"], actor["id"]
    prefabs.create(doc,[actor["id"],monitor["id"],shot["id"]],"Camera rig")
    asset = next(iter(doc["prefabs"]))
    ids = prefabs.place(doc, asset, [0,0,0,90])
    copies = {o["kind"]:o for o in doc["objects"] if o["id"] in ids}
    other = copies["Camera"]
    assert other["track"] == copies["Guard"]["id"] and copies["Trigger"]["cameraId"] == other["id"]
    assert not other.get("autoplay") and other["keys"] == shot["keys"]
    p = cameras.world_key(other, other["keys"][1])
    assert abs(p["x"]-45) < .001 and abs(p["z"]-85) < .001 and p["pan"] == -61
    first,second = doc["prefabInstances"]
    doc["objects"] = [dict(o, keys=copy.deepcopy(other["keys"])) if o["id"] == other["id"] else o for o in doc["objects"]]
    prefabs.update(doc, second)
    assert next(o for o in doc["objects"] if o["id"] == shot["id"])["autoplay"]
    prefabs.update(doc, first, True)
    assert next(o for o in doc["objects"] if o["id"] == shot["id"])["autoplay"]
    variant.validate(doc)


def load_tests(loader, tests, pattern):
    return unittest.TestSuite(unittest.FunctionTestCase(f) for f in (test_camera_validation, test_camera_prefab))
