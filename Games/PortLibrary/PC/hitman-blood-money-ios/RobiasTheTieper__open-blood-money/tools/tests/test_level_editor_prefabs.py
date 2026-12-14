import json
import tempfile
import unittest
from pathlib import Path
import uuid

from tools.port.editor import blockout, prefabs, variant


def checkpoint():
    project = blockout.make_project()
    wall = dict(name="Divider", kind="Wall", x=180, y=0, z=-30, yaw=35, length=320, height=270, width=25,
                material="Brick", opening=dict(offset=15, height=230, width=100),
                door=dict(panel="Cellar panel", hinge="Right", initial="Locked", swing="Inward", pick="None", autoClose=False))
    guard = dict(name="Reception", kind="Guard", x=200, y=0, z=-200, yaw=18, route=[[213.2, 0, -70.5]])
    for o in (wall, guard):
        o["id"] = uuid.uuid4().hex
    event = dict(name="Arrival", kind="Trigger", id=uuid.uuid4().hex, subject=guard["id"], effect="open", doorId=wall["id"],
                 x=200, y=0, z=-200, yaw=18, length=90, width=100, height=200, message="Reception is open")
    project["objects"].extend([wall, guard, event])
    ids = [o["id"] for o in (wall, guard, event)]
    prefabs.create(project, ids, "Reception desk")
    return project


def test_placed_overrides_and_revert():
    project = checkpoint()
    wall, guard, event = project["objects"][-3:]
    asset = next(iter(project["prefabs"]))
    original = next(iter(project["prefabInstances"]))
    prefabs.place(project, asset, [-150, 35, 125, 53])
    placed = list(project["prefabInstances"])[1]
    w, g, t = project["objects"][-3:]
    assert (t["doorId"], t["subject"]) == (w["id"], g["id"])
    assert t["x"] == -150 and t["y"] == 35 and t["z"] == 125 and t["yaw"] == 71
    assert t["name"] == "Arrival 2" and not prefabs.overrides(project, placed)
    w["door"]["pick"] = "Hard"
    wall["door"].update(initial="Open", pick="Easy")
    guard["route"][0][1] += 5
    prefabs.update(project, original)
    w, g, t = project["objects"][-3:]
    assert w["door"]["pick"] == "Hard" and w["door"]["initial"] == "Open"
    assert g["route"][0][1] == 40
    assert prefabs.overrides(project, placed) == [dict(name="Divider 2", fields=["door.pick"])]
    project["objects"].remove(g)
    variant.validate(project)
    prefabs.update(project, placed, revert=True)
    assert w["id"] in [o["id"] for o in project["objects"]]
    assert not prefabs.overrides(project, placed)
    assert any(o["id"] == t["subject"] for o in project["objects"])
    variant.validate(json.loads(json.dumps(project)))


def test_reject_invalid_library():
    project = checkpoint()
    asset = next(iter(project["prefabs"]))
    entry = next(iter(project["prefabInstances"].values()))
    entry["pivot"][0] = float("nan")
    with unittest.TestCase().assertRaisesRegex(ValueError, "finite"):
        variant.validate(project)
    entry["pivot"][0] = 0
    with unittest.TestCase().assertRaisesRegex(ValueError, "unlinked"):
        prefabs.create(project, list(entry["members"].values()), "Again")
    project["prefabs"][asset]["members"][0]["length"] = -140
    with unittest.TestCase().assertRaises(ValueError):
        variant.validate(project)


def test_portable_models_and_links():
    from tools.tests.test_level_editor_models import model_project
    with tempfile.TemporaryDirectory() as tmp:
        original, _ = model_project(Path(tmp))
        prop = original["objects"][-1]
        prefabs.create(original, [prop["id"]], "Archway")
        asset = next(iter(original["prefabs"]))
        package = json.loads(json.dumps(prefabs.bundle(original, asset)))
        destination = blockout.make_project()
        fresh = prefabs.import_bundle(destination, package)
        assert prefabs.import_bundle(destination, package) == fresh
        ids = prefabs.place(destination, fresh, [-40, 0, 50, -90])
        assert destination["objects"][-1]["id"] == ids[0]
        assert destination["modelSources"] == original["modelSources"]
        variant.validate(destination)
        destination["prefabs"][fresh]["members"][0]["width"] += 7
        fork = prefabs.import_bundle(destination, package)
        assert fork != fresh and prefabs.import_bundle(destination, package) == fork
        assert len(destination["prefabs"]) == 2
        destination["models"]["Renamed arch"] = destination["models"].pop(prop["asset"])
        for record in destination["prefabs"].values():
            record["members"][0]["asset"] = "Renamed arch"
        destination["objects"][-1]["asset"] = "Renamed arch"
        assert prefabs.import_bundle(destination, package) == fork
        variant.validate(destination)
    original = checkpoint()
    key = next(iter(original["prefabs"]))
    original["prefabs"][key]["members"][-1]["subject"] = uuid.uuid4().hex
    with unittest.TestCase().assertRaisesRegex(ValueError, "outside the prefab"):
        prefabs.bundle(original, key)


def load_tests(loader, tests, pattern):
    return unittest.TestSuite(unittest.FunctionTestCase(f) for f in (test_placed_overrides_and_revert, test_reject_invalid_library, test_portable_models_and_links))
