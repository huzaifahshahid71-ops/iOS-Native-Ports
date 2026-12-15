import unittest

from tools.port.disc import default_iso
from tools.port.editor import catalog, furnishings, variant
from tools.port.scene import build_scene as scene
from tools.port.scene import gms, oct as octree, prm, prp, tex


def test_furniture_project_fields():
    project = dict(version=2, mission="M01", objects=[], stockFinishes={"ROOT\\Chair#12": {"432": {"image": "Oak planks"}}})
    variant.validate(project)
    for slot in ("", "001", "０１", "65536", "-1"):
        with unittest.TestCase().assertRaises(ValueError):
            furnishings.validate_slots({slot: {"image": "Oak planks"}})
    for brush in ({"image": "Unknown"}, {"image": "Oak planks", "angle": 20}):
        with unittest.TestCase().assertRaises(ValueError):
            furnishings.validate_slots({"432": brush})
    for mode in (dict(version=1), dict(mode="new-world")):
        with unittest.TestCase().assertRaises(ValueError):
            furnishings.validate(dict(project, **mode))
    source = 2, 1, bytes((0, 0, 0, 12, 0, 0, 0, 248))
    paint = 1, 1, bytes((20, 40, 60, 255))
    width, height, rgba = furnishings.replacement_pixels(source, paint)
    assert (width, height) == (2, 1)
    assert rgba == bytes((20, 40, 60, 12, 20, 40, 60, 248))


def test_local_furniture_edits():
    iso = default_iso()
    if not iso.is_file():
        raise unittest.SkipTest("Needs the vineyard disc")
    b = variant.read_scene(iso)
    entries = furnishings.inventory(b, {id(node): matrix for node, matrix in variant.world_matrices(b)})
    assert len(entries) == 36 and all(item["movable"] for _, item in entries.values())
    assert sum(item["name"] == "Hacienda rug" for _, item in entries.values()) == 4
    assert {item["name"] for _, item in entries.values()} == set(catalog.ASSETS) | {"Hacienda rug"}
    chairs = [(key, node) for key, (node, item) in entries.items() if item["name"] == "Dining chair"]
    handles = {node.compiled.prim for _, node in chairs}
    assert len(chairs) == 4 and len(handles) == 1
    old = handles.pop()
    assert {s["id"] for s in entries[chairs[0][0]][1]["slots"]} == {"362", "394", "432"}
    models = [block.data for block in b.prims.blocks]
    images = tex.images(b.textures, {362, 394, 432})
    stock_prp, stock_gms, stock_oct = prp.write(b.p), gms.write(b.g), octree.write(b.old_oct)
    first, second = chairs[:2]
    missing = {first[0]: {"432": {"image": "Oak planks"}}, second[0]: {"9999": {"image": "Oak planks"}}}
    with unittest.TestCase().assertRaisesRegex(ValueError, "missing"):
        furnishings.apply(b, {"stockFinishes": missing}, entries)
    assert [block.data for block in b.prims.blocks] == models and first[1].compiled.prim == old
    paint = {"432": {"image": "Oak planks"}}
    outputs = furnishings.apply(b, {"stockFinishes": {first[0]: paint, second[0]: paint}}, entries)
    assert outputs.keys() == {"PRP", "GMS", "PRM", "TEX"}
    assert octree.write(b.old_oct) == stock_oct
    assert [block.data for block in b.prims.blocks[:len(models)]] == models
    assert tex.images(b.textures, set(images)) == images
    new = first[1].compiled.prim
    assert new != old and second[1].compiled.prim == new and all(n.compiled.prim == old for _, n in chairs[2:])
    before = list(furnishings.chain(b.prims, old))
    after = list(furnishings.chain(b.prims, new))
    assert len(before) == len(after) == 4
    for (_, a), (_, c) in zip(before, after):
        assert {k for k in a if a[k] != c[k]} <= {"lTextureId", "lNextPrim"}
        assert (a["lTextureId"] != c["lTextureId"]) == (a["lTextureId"] == 432)
    for _, n in (first, second):
        assert scene.prop_int(n.geom.object, "Prim") == new
        n.compiled.prim = old
        scene.set_prop(n.geom.object, "Prim", old)
    assert prp.write(b.p) == stock_prp and gms.write(b.g) == stock_gms


def test_copy_native_materials_and_collision():
    iso = default_iso()
    if not iso.is_file():
        raise unittest.SkipTest("Needs the vineyard disc")
    b = variant.read_scene(iso)
    size, parts = catalog.read_asset(b, "Dining chair", include_collision=True)
    item = dict(name="Chair", length=size[0], height=size[1], width=size[2], yaw=37)
    visible = []
    for solid in (True, False):
        root = catalog.place_mesh(b.prims, size, parts, item, {}, solid)
        records = [record for _, record in furnishings.chain(b.prims, root)]
        assert len(records) == len(parts) == 4
        for part, placed in zip(parts, records):
            source = part["record"]
            for field in ("lTextureId", "lDrawMode", "lDiffuseColor", "lAlphaCutoff", "lBias", "lZOffset"):
                assert placed[field] == source[field]
            assert placed["lColiBits"] == (source["lColiBits"] if solid else 0)
        assert records[0]["lDrawMode"] & prm.PRIMDRAWMODE_ALPHA_BLEND
        assert records[-1]["lDrawMode"] & prm.PRIMDRAWMODE_HIDDEN
        visible.append([r["lTextureId"] for r in records])
    assert visible[0] == visible[1]


def load_tests(loader, tests, pattern):
    return unittest.TestSuite(unittest.FunctionTestCase(test) for test in
                              (test_furniture_project_fields, test_local_furniture_edits, test_copy_native_materials_and_collision))
