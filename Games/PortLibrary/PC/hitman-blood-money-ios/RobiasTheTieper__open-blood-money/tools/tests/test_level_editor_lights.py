import math
import tempfile
import unittest
from pathlib import Path

from tools.port.editor import blockout, diagnostics, gallery, lighting, triggers, variant
from tools.port.scene import gltf_level


def lamp(**settings):
    item = dict(kind="Light", id="a" * 32, name="Desk light", lighting="baked", lamp="spot", enabled=True,
                x=75, y=190, z=-100, yaw=35, pitch=67, cone=42, brightness=3, range=650, color=[.05, .2, 1])
    return dict(item, **settings)


def test_baked_room_and_preview():
    project = blockout.make_project()
    room = project["objects"][0]
    room.update(ambient=[.1, .12, .14], ceilingLight=False)
    light = lamp()
    project["objects"].append(light)
    variant.validate(project)
    with tempfile.TemporaryDirectory() as temp:
        root = Path(temp)
        gallery.export_recipe(project, root / "recipe")
        scene = gltf_level.read_level(next((root / "recipe/levels").rglob("*.glb")))
        assert scene.rooms[blockout.key(room)]["extras"]["ambient"] == room["ambient"]
        assert len(scene.lights) == 1
        actual = scene.lights[0]
        assert math.dist(actual["direction"], lighting.direction(light)) < 1e-6
        assert math.dist(actual["position"], (75, 190, -100)) < 1e-4
        assert abs(actual["cone"] - math.radians(42)) < 1e-6 and actual["intensity"] == 150


def test_edit_gallery_rig():
    project = gallery.make_project()
    with tempfile.TemporaryDirectory() as temp:
        root = Path(temp)
        gallery.model_file(root / "scene.glb")
        level = gltf_level.read_level(root / "scene.glb")
        rows = lighting.template_rows(level, 50)
        assert len(rows) > 1
        for n, row in enumerate(rows, 1):
            row["id"] = f"{n:032x}"
        project.update(editableLights=True, objects=project["objects"] + rows)
        variant.validate(project)
        writer = gallery.scene_writer(level.gltf)
        lighting.write_lights(writer, project, 50)
        writer.write(root / "editable.glb")
        adjusted = gltf_level.read_level(root / "editable.glb")
        assert len(adjusted.lights) == len(level.lights)
        for original, copy in zip(level.lights, adjusted.lights):
            assert original["colour"] == copy["colour"] and original["type"] == copy["type"]
            assert math.dist(original["position"], copy["position"]) < .001
            assert math.dist(original["direction"], copy["direction"]) < 1e-6


def test_light_switches():
    project = blockout.make_project()
    item = lamp(lighting="dynamic", enabled=False)
    switch = dict(kind="Trigger", id="b" * 32, name="Power", message="Lights on", effect="light_on", lightId=item["id"],
                  x=300, y=0, z=200, length=120, height=200, width=120, yaw=0)
    project["objects"].append(item)
    assert triggers.needs_script(project)
    script = triggers.trigger_script(project)
    assert "add_spot" in script and "lightStates" in script
    project["objects"].append(switch)
    variant.validate(project)
    assert not diagnostics.check_placements(project, gallery.gallery_map(project))["issues"]
    item["lighting"] = "baked"
    with unittest.TestCase().assertRaisesRegex(ValueError, "dynamic light"):
        triggers.trigger_script(project)
    assert any("dynamic light" in issue["message"] for issue in diagnostics.check_placements(project, gallery.gallery_map(project))["issues"])
    item.update(lighting="dynamic", lamp="sun")
    with unittest.TestCase().assertRaisesRegex(ValueError, "point or spot"):
        variant.validate(project)


def load_tests(loader, tests, pattern):
    return unittest.TestSuite(unittest.FunctionTestCase(case) for case in (test_baked_room_and_preview, test_edit_gallery_rig, test_light_switches))
