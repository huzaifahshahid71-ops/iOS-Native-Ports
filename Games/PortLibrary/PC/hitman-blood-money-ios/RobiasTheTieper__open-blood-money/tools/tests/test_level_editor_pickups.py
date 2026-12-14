import copy
import json
import tempfile
import unittest
from pathlib import Path

from tools.port.disc import default_iso
from tools.port.editor import pickups, prefabs, triggers, variant
from tools.port.scene import glb

EXAMPLE = Path(variant.__file__).parent / "examples/staff-entrance.json"


def test_staff_reader_and_wardrobe():
    project = json.loads(EXAMPLE.read_bytes())
    variant.validate(project)
    objects = {o["name"]: o for o in project["objects"]}
    reader, locker, key = (objects[name] for name in ("Staff reader", "Uniform hook", "Reception keycard"))
    compiled = triggers.trigger_script(project, contract=True, rooms={o["id"]: "Service room" for o in project["objects"] if o["kind"] == "Sound"})
    for value in ('"Item_KeyCard_Room_704"', '"Clothbundles!HMAS_ChileanGuard_"', '"Clothbundles!HMAS_ChileanGuard_01"'):
        assert value in compiled
    assert triggers.needs_script(dict(objects=[key])) and not triggers.needs_script(dict(objects=[]))
    for item, field, invalid in ((reader, "requiredItem", "Unknown"), (reader, "requiredOutfit", False),
                                 (locker, "outfit", []), (key, "pickup", {}), (reader, "subject", "f"*32)):
        bad = copy.deepcopy(project)
        next(o for o in bad["objects"] if o["id"] == item["id"])[field] = invalid
        with unittest.TestCase().assertRaises(ValueError):
            variant.validate(bad)
    bad = dict(version=1, mission="M01", objects=[key])
    with unittest.TestCase().assertRaises(ValueError):
        variant.validate(bad)
    prefabs.create(project, [key["id"], locker["id"]], "Staff gear")
    asset = next(iter(project["prefabs"]))
    ids = prefabs.place(project, asset, [0,0,0,90])
    copies = [o for o in project["objects"] if o["id"] in ids]
    assert any(o.get("pickup") == key["pickup"] for o in copies)
    assert any(o.get("outfit") == locker["outfit"] for o in copies)
    variant.validate(project)
    campaign = dict(version=2, mission="M01", objects=[key, locker])
    variant.validate(campaign)
    assert "obm.world.spawn_item" in triggers.trigger_script(campaign)


def test_disc_pickup_models():
    iso = default_iso()
    if not iso.is_file():
        raise unittest.SkipTest("Needs the vineyard disc")
    with tempfile.TemporaryDirectory() as tmp:
        files = pickups.preview_files(iso, Path(tmp))
        assert set(pickups.ITEMS) == {k[7:] for k in files if k.startswith("pickup:")}
        for name in pickups.ITEMS:
            model = glb.Gltf.load(files["pickup:" + name])
            assert model.json["meshes"][0]["primitives"] and model.json["images"], name
        assert files == pickups.preview_files(iso, Path(tmp))


def load_tests(loader, tests, pattern):
    return unittest.TestSuite(unittest.FunctionTestCase(test) for test in (test_staff_reader_and_wardrobe, test_disc_pickup_models))
