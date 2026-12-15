import base64
import hashlib
import math
import struct
import tempfile
import unittest
from pathlib import Path

from tools.port.editor import architecture, blockout, gallery, prefabs, surfaces, variant
from tools.port.scene import glb


def image_source():
    raw = struct.pack("<HH", 16, 16) + bytes((25, 70, 180, 255)) * 256
    return hashlib.sha256(raw).hexdigest(), base64.b64encode(raw).decode("ascii")


def wall():
    return dict(kind="Wall", id="a" * 32, name="Screen", length=400, width=30, height=280, yaw=35, x=20, y=0, z=-60,
                material="Brick", opening=dict(width=110, height=200, offset=-25))


def test_faces_and_continuity():
    item = wall()
    brush = dict(image="Red brick", tileU=64, tileV=90, angle=30, shiftU=7, shiftV=-11)
    item["finishes"] = {"south": brush}
    at_corner = {}
    matches = 0
    for _, part in architecture.wall_parts(item):
        for face, finish, points, uv in surfaces.solid_faces(part, item):
            if face != "south":
                assert finish is None
                continue
            assert finish == brush
            for p, coord in zip(points, uv):
                key = tuple(round(v, 5) for v in p)
                if key in at_corner:
                    assert math.dist(coord, at_corner[key]) < .000001
                    matches += 1
                at_corner[key] = coord
    assert matches == 2
    assert math.dist(surfaces.mapped_uv([(10, 20)], dict(angle=90, tileU=20, tileV=10))[0], (-1, 1)) < .000001
    world = dict(brush, alignment="world")
    other = dict(item, x=item["x"] + 130, y=40, z=item["z"] - 50)
    point = [(140,90,80)]
    assert surfaces.face_uv(point, item, "south", world) == surfaces.face_uv(point, other, "south", world)
    relative = [(point[0][0]-other["x"], point[0][1]-other["y"], point[0][2]-other["z"])]
    actual = surfaces.face_uv(relative, dict(other,x=0,y=0,z=0), "south", surfaces.local_brush(other,"south",world))[0]
    expected = surfaces.face_uv(point, other, "south", world)[0]
    assert all(abs((a-b)-round(a-b)) < .00001 for a,b in zip(actual,expected))
    for bad in (dict(tileU=0), dict(tileV=float("nan")), dict(image="Missing"), dict(shiftV=4000)):
        with unittest.TestCase().assertRaises(ValueError):
            surfaces.validate_faces(dict(item, finishes={"west": dict(brush, **bad)}))


def test_room_preview_ceilings():
    project = blockout.make_project()
    key, encoded = image_source()
    project["objects"][0]["finishes"] = {"floor": dict(image="Oak planks"), "ceiling": dict(image=key, label="Stone"),
                                           "east": dict(image=key, label="Stone", angle=90)}
    project["surfaceSources"] = {key: encoded}
    variant.validate(project)
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        gallery.prepare_gallery(root, project)
        opened, closed = [glb.Gltf.load(root / (name + ".glb")) for name in ("world", "enclosed")]
        for model, ceiling in ((opened, False), (closed, True)):
            doc = model.json
            node = next(n for n in doc["nodes"] if n["name"].startswith("Shell_R"))
            mats = [doc["materials"][p["material"]] for p in doc["meshes"][node["mesh"]]["primitives"]]
            assert any(surfaces.ceiling_material(m) for m in mats) == ceiling
            painted = [m for m in mats if m["name"] == "Stone"]
            assert len(painted) == (2 if ceiling else 1)
            assert len({m["pbrMetallicRoughness"]["baseColorTexture"]["index"] for m in painted}) == 1


def test_portable_surface_and_solid_preview():
    key, encoded = image_source()
    item = dict(wall(), finishes={"top":dict(image=key, label="Worktop")})
    project = blockout.make_project()
    project["surfaceSources"] = {key: encoded}
    project["objects"].append(item)
    prefabs.create(project, [item["id"]], "Doorframe")
    bundle = prefabs.bundle(project, next(iter(project["prefabs"])))
    target = blockout.make_project()
    asset = prefabs.import_bundle(target, bundle)
    placed = prefabs.place(target, asset, [200,0,0,90])
    variant.validate(target)
    assert target["surfaceSources"] == {key: encoded}
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        files = surfaces.preview_files(target["objects"], target["surfaceSources"], root)
        assert set(files) == set(placed)
        local = glb.Gltf.load(next(root.glob("*.glb")))
        assert len(local.nodes()) == 3
        assert len(local.json["images"]) == 1
        for o in target["objects"]:
            if o["id"] in placed:
                o["x"] -= 160
                o["yaw"] -= 45
        assert surfaces.preview_files(target["objects"], target["surfaceSources"], root) == files
    bundle["surfaceSources"] = {}
    with unittest.TestCase().assertRaisesRegex(ValueError, "painted image"):
        prefabs.import_bundle(blockout.make_project(), bundle)


def test_import_png_and_fingerprint():
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        file = root / "Slate.png"
        file.write_bytes(glb.png_encode(321, 75, bytes((0x35, 0x64, 0x5a, 0xff)) * (321 * 75)))
        key, encoded = surfaces.import_image(file)
        assert surfaces.pixels(key, {key: encoded})[:2] == (256, 64)
        project = blockout.make_project()
        project["objects"][0]["finishes"] = {"floor": dict(image=key, label="Slate")}
        project["surfaceSources"] = {key: encoded}
        variant.validate(project)
        project["surfaceSources"][key] = image_source()[1]
        with unittest.TestCase().assertRaisesRegex(ValueError, "fingerprint"):
            variant.validate(project)


def load_tests(loader, tests, pattern):
    return unittest.TestSuite(unittest.FunctionTestCase(test) for test in
                              (test_faces_and_continuity, test_room_preview_ceilings,
                               test_portable_surface_and_solid_preview, test_import_png_and_fingerprint))
