import tempfile
import unittest
from pathlib import Path

from tools.port.editor import blockout, diagnostics, gallery, variant
from tools.port.scene import gltf_level, waypoints


def test_stop_routes():
    project = blockout.make_project()
    guard = project["objects"][3]
    guard.update(x=-320, y=0, z=-180, route=[[320, 0, -180], [320, 0, 160]], patrolMode="loop",
                 stopActions={"0": dict(type="arrive"), "2": dict(type="wait", seconds=4.5, yaw=90)})
    project["objects"].append(dict(id="1" * 32, kind="Crate", name="Obstacle", x=0, y=0, z=-180, length=95,
                                   width=80, height=130, yaw=0, material="Brick"))
    variant.validate(project)
    report = diagnostics.check_placements(project, gallery.gallery_map(project))
    assert not report["issues"]
    stops = report["routeStops"]["3"]
    assert stops[0] == 0 and stops[1] > 1 and stops[2] == stops[1] + 1
    offsets = waypoints.compiled_actions(guard, stops)
    assert offsets == {"0": dict(type="arrive"), str(stops[2]): dict(type="wait", seconds=4.5, yaw=90)}
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp) / "recipe"
        gallery.export_recipe(project, path)
        model = gltf_level.read_level(next((path / "levels").rglob("*.glb")))
        actions = model.route_actions[gallery.actor_name(guard)]
        assert actions[1]["type"] == "arrive" and actions[stops[2] + 1] == dict(type="wait", seconds=4.5, yaw=90)
    guard["stopActions"]["4"] = dict(type="look", yaw=0, turns=1)
    with unittest.TestCase().assertRaisesRegex(ValueError, "missing stop"):
        variant.validate(project)


def load_tests(loader, tests, pattern):
    return unittest.TestSuite([unittest.FunctionTestCase(test_stop_routes)])
