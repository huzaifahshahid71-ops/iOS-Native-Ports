import copy
import unittest

from tools.port.editor import blockout, diagnostics, gallery, prefabs, triggers, variant
from tools.tests.test_level_editor_events import volume


def test_control_model():
    doc = blockout.make_project()
    gate = volume(name="Enable desk")
    use = volume(name="Desk", edge="use", key="F", requires=gate["id"], prompt="Read log", frequency="repeat")
    doc["objects"].extend([gate, use])
    variant.validate(doc)
    mission = gallery.gallery_map(doc)
    assert not diagnostics.check_placements(doc, mission)["issues"]
    assert "Read log" in triggers.trigger_script(doc)
    for extra in (dict(prompt=""),dict(key="Q"),dict(subject=doc["objects"][3]["id"]),dict(outputs=17*[{}]),
                  dict(outputs=[dict(effect="required")]),dict(outputs=[dict(effect="open",delay=float("inf"))])):
        with unittest.TestCase().assertRaises(ValueError):
            triggers.validate_trigger(dict(use,**extra),True)
    gate["requires"] = use["id"]
    assert all("cycle" in i["message"] for i in diagnostics.check_placements(doc, mission)["issues"])
    with unittest.TestCase().assertRaisesRegex(ValueError, "cycle"):
        triggers.trigger_script(doc)
    del gate["requires"]
    doc["objects"].remove(gate)
    assert "removed" in diagnostics.check_placements(doc,mission)["issues"][0]["message"]
    with unittest.TestCase().assertRaisesRegex(ValueError, "removed"):
        triggers.trigger_script(doc)
    del use["requires"]
    use["outputs"] = [dict(effect="camera_play",cameraId="f"*32,delay=2)]
    assert "Output 1" in diagnostics.check_placements(doc,mission)["issues"][0]["message"]
    with unittest.TestCase().assertRaisesRegex(ValueError, "Choose a camera"):
        triggers.trigger_script(doc)


def test_wired_prefab():
    doc = blockout.make_project()
    a,b = volume(name="Arch"),volume(name="Panel",edge="use",key="F")
    lamp = dict(kind="Light",name="Lamp",id="1"*32,x=120,y=150,z=0,yaw=0,pitch=35,cone=40,
                lamp="spot",lighting="dynamic",color=[1,1,1],brightness=1,range=400,enabled=False)
    b.update(requires=a["id"],outputs=[dict(effect="light_on",lightId=lamp["id"],delay=1.2)])
    doc["objects"].extend([a,b,lamp])
    original = copy.deepcopy(b)
    ids = [a["id"], b["id"], lamp["id"]]
    prefabs.create(doc,ids,"Passage")
    asset = next(iter(doc["prefabs"]))
    payload = prefabs.bundle(doc,asset)
    fresh = blockout.make_project()
    asset = prefabs.import_bundle(fresh,payload)
    pasted = prefabs.place(fresh,asset,[200,0,200,90])
    entry,control,light = fresh["objects"][-3:]
    assert control["requires"] == entry["id"] and control["outputs"][0]["lightId"] == light["id"]
    assert control["outputs"][0]["delay"] == 1.2 and not set(pasted).intersection(ids) and b == original
    variant.validate(fresh)
    member = next(o for o in payload["prefab"]["members"] if o.get("outputs"))
    member["outputs"][0]["lightId"] = lamp["id"]
    with unittest.TestCase().assertRaisesRegex(ValueError,"outside"):
        prefabs.import_bundle(blockout.make_project(),payload)


def load_tests(loader, tests, pattern):
    return unittest.TestSuite(unittest.FunctionTestCase(f) for f in (test_control_model,test_wired_prefab))
