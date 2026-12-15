import base64
import json
import shutil
import tempfile
import unittest
import uuid
from pathlib import Path

from tools.port.editor import blockout, gallery, imported, patrol, variant
from tools.port.scene import glb, gltf_level


def arch_model(path, color=(.7, .3, .1, 1)):
    writer = glb.GltfWriter()
    texture = writer.add_texture("Tile", 2, 2, bytes([210, 145, 89, 255, 150, 82, 54, 255] * 2))
    material = writer.add_material("Tile", texture, colour=color)
    corners = [(x, y, z) for z in (-.5, .5) for y in (0, 1) for x in (-.5, .5)]
    faces = [(0, 2, 3), (0, 3, 1), (4, 5, 7), (4, 7, 6), (0, 4, 6), (0, 6, 2),
             (1, 3, 7), (1, 7, 5), (2, 6, 7), (2, 7, 3), (0, 1, 5), (0, 5, 4)]
    uv = [(0, 0), (1, 0), (0, 1), (1, 1)] * 2
    mesh = writer.add_mesh("Cube", [(material, corners, None, uv, faces)], [[(.8, 1, 1, 1)] * 8])
    left = writer.add_node("Left", mesh=mesh, translation=(-.9, 0, 0), scale=(.2, 1.8, .4))
    right = writer.add_node("Right", mesh=mesh, translation=(.9, 0, 0), scale=(-.2, 1.8, .4))
    top = writer.add_node("Top", mesh=mesh, translation=(0, 1.8, 0), scale=(2., .3, .4))
    root = writer.add_node("Offset parent", translation=(13, -8, 19))
    writer.doc["nodes"][root]["children"] = [left, right, top]
    writer.doc["scenes"][0]["nodes"] = [root]
    writer.write(path)


def model_project(root):
    path = root / "Tiled arch.glb"
    arch_model(path)
    key, source, entry = imported.import_file(path, root / "cache")
    project = blockout.make_project()
    project.update(models={"Tiled arch": key}, modelSources={key: source})
    project["objects"].append(dict(kind="Prop", id=uuid.uuid4().hex, name="Tiled arch 1", asset="Tiled arch",
                                   x=0, y=0, z=200, yaw=0, length=200, width=40, height=210))
    return project, entry


def test_portable_model():
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        project, entry = model_project(root)
        assert all(abs(a - b) < .001 for a, b in zip(entry["size"], [200, 210, 40]))
        assert entry["triangles"] == 36
        key = project["models"]["Tiled arch"]
        saved = root / "mission.json"
        saved.write_bytes(json.dumps(project).encode())
        (root / "Tiled arch.glb").unlink()
        shutil.rmtree(root / "cache")
        project = json.loads(saved.read_text(encoding="utf-8"))
        variant.validate(project)
        entries = imported.previews(project, root / "new cache")
        assert entries[key]["modelUrl"].startswith("file:") and (root / "new cache" / key / "thumbnail.png").is_file()
        project["objects"].append(dict(project["objects"][-1], id=uuid.uuid4().hex, name="Tiled arch 2", x=230, yaw=90, collision="mesh"))
        gallery.export_recipe(project, root / "export")
        level = gltf_level.read_level(next((root / "export/levels").rglob("*.glb")))
        props = [m for m in level.meshes if m["name"].startswith("Prop_")]
        floor = gallery.recipe_map(level)
        assert patrol.floor_at(floor, 0, 0, 200) is None
        assert abs(patrol.floor_at(floor, 230, 0, 200)) < .01
        assert len(props) == 2 and all(len(m["triangles"]) == 36 and m["collide"] for m in props)
        nodes = [n for n in level.gltf.json["nodes"] if n["name"].startswith("Prop_")]
        assert nodes[0]["mesh"] == nodes[1]["mesh"]
        materials = [m for m in level.materials if m["name"] == "Tile"]
        assert len(materials) == 1 and materials[0]["pbrMetallicRoughness"]["baseColorFactor"] == [.7, .3, .1, 1]
        colors = [v[3] for _, tri in props[0]["triangles"] for v in tri]
        assert all(abs(c[0] - .8) < .001 for c in colors)
        for wrong in ({}, {key: base64.b64encode(b"bad").decode()}):
            with unittest.TestCase().assertRaises(ValueError):
                variant.validate(dict(project, modelSources=wrong))


def test_bad_model():
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        path = root / "bad.glb"
        arch_model(path)
        data = path.read_bytes()
        for bad in (b"", b"glTF", data[:-1], b"not a model"):
            with unittest.TestCase().assertRaises(ValueError):
                imported.read_model(bad)
        source = glb.Gltf.from_bytes(data)
        writer = gallery.scene_writer(source)
        writer.doc["animations"] = [{}]
        with unittest.TestCase().assertRaisesRegex(ValueError, "static mesh"):
            imported.read_model(writer.to_bytes())
        assert imported.short_name("Packing box", {}) == "Packing box 2"
        assert imported.short_name("arch", {"Arch": "x"}) == "arch 2"


def load_tests(loader, tests, pattern):
    return unittest.TestSuite(unittest.FunctionTestCase(f) for f in (test_portable_model, test_bad_model))
