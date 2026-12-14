import json
import tempfile
import unittest
import uuid
from pathlib import Path

from tools.port.editor import blockout, diagnostics, gallery, mission_logic, triggers, variant
from tools.port.scene import build_level


def volume(effect="info", **fields):
    return dict(dict(kind="Trigger", id=uuid.uuid4().hex, name="Archive", x=30, y=0, z=150, yaw=45,
                     length=110, width=85, height=220, message="Visit the archive", effect=effect), **fields)


def test_mission_volumes():
    project = blockout.make_project()
    target = next(o for o in project["objects"] if o["kind"] == "Target")
    required = volume("required", subject=target["id"])
    optional = volume("optional", name="Desk", message="Read the guest book")
    project["objects"].extend([required, optional])
    variant.validate(project)
    area = gallery.gallery_map(project)
    assert not diagnostics.check_placements(project, area)["issues"]
    required["subject"] = uuid.uuid4().hex
    assert "linked actor" in diagnostics.check_placements(project, area)["issues"][0]["message"]
    required["subject"] = "player"
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp) / "recipe"
        gallery.export_recipe(project, path)
        recipe = json.loads(next(path.rglob("level.json")).read_bytes())
        items = build_level.mission_text(recipe)["objectives"]
        assert [o["type"] for o in items] == ["T", "R", "O", "E"]
        assert items[1]["objective"] == required["message"] and items[2]["detail"] == optional["message"]
        code = next(path.rglob("mission.lua")).read_text()
        assert all(o["id"] in code for o in (required, optional)) and "local editorContract =" in code
    for i in range(5):
        project["objects"].append(volume("optional", name="Goal " + str(i)))
    with unittest.TestCase().assertRaisesRegex(ValueError, "eight objectives"):
        variant.validate(project)


def test_campaign_trigger_rules():
    row = volume()
    project = dict(mission="M01", version=2, objects=[row])
    variant.validate(project)
    assert "local editorContract = nil" in triggers.trigger_script(project)
    for field, value in (("effect", "required"), ("edge", "actor"), ("message", ""), ("frequency", "occasionally")):
        with unittest.TestCase().assertRaises(ValueError):
            variant.validate(dict(project, objects=[dict(row, **{field: value})]))
    named = mission_logic.lua_table({"end": True, "yes": 3})
    assert '["end"] = true' in named and '["yes"] = 3' in named


def load_tests(loader, tests, pattern):
    return unittest.TestSuite(unittest.FunctionTestCase(f) for f in (test_mission_volumes, test_campaign_trigger_rules))
