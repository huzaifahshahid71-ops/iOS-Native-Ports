import json
import unittest
import tempfile
from pathlib import Path

from tools.port.disc import default_iso
from tools.port.editor import architecture, diagnostics, patrol, project as documents, variant, zones
from tools.port.scene import gms, oct as octree, prp
from tools.port.scene.gms import LightList


def test_light_range_after_insert():
    offset = variant.light_offset
    light = LightList(0, [offset(5) | 2, offset(7) | 1])
    variant.remap_lights([light], {5: 5, 6: 8, 7: 9})
    assert light.entries == [offset(5), offset(8), offset(9) | 1]


def test_patrol_crosses_wall_on_same_floor():
    wall = dict(x=0, y=0, z=0, length=400, width=20, height=200, yaw=90)
    assert patrol.cuts(wall, [-100, 0, 0], [100, 0, 0])
    assert not patrol.cuts(wall, [-100, 0, 300], [100, 0, 300])
    assert not patrol.cuts(wall, [-100, 400, 0], [100, 400, 0])


def test_guard_post_project():
    path = Path(variant.__file__).parent / "examples/guard-post.json"
    project = json.loads(path.read_text())
    variant.validate(project)
    project["objects"].append(project["objects"][0])
    with unittest.TestCase().assertRaisesRegex(ValueError, "unique name"):
        variant.validate(project)


def test_stock_project_validation():
    item = dict(kind="Mission prop", name="Rug", source="one", x=0, y=0, z=0, yaw=0)
    project = dict(mission="M01", version=2, objects=[item])
    variant.validate(project)
    with unittest.TestCase().assertRaisesRegex(ValueError, "version 2"):
        variant.validate(dict(project, version=1))
    with unittest.TestCase().assertRaisesRegex(ValueError, "one placement"):
        variant.validate(dict(project, objects=[item, dict(item, name="Other")]))
    with unittest.TestCase().assertRaisesRegex(ValueError, "invalid x"):
        variant.validate(dict(project, objects=[dict(item, x=10**400)]))


def test_vineyard_rug_disc():
    iso = default_iso()
    if not iso.is_file():
        raise unittest.SkipTest("Needs the vineyard disc")
    b = variant.read_scene(iso)
    mission = variant.mission_map(b)
    assert mission["cellar"]["room"] in mission["roomNames"].values()
    assert all(len(link["end"]) == 3 for link in mission["navigationLinks"])
    assert mission["navigationLinks"]
    stock = mission["props"]
    assert len(stock) == 4 and len({p["source"] for p in stock}) == 4
    item = dict(stock[0], kind="Mission prop")
    project = dict(version=2, mission="M01", objects=[item])
    variant.validate(project)
    assert not variant.compose(b, project)
    old_lights = gms.parse(b.raw["GMS"]).light_table
    old_oct = octree.parse(b.raw["OCT"])
    item["x"] += 80
    item["yaw"] += 5
    changed = variant.compose(b, project)
    compiled = gms.parse(changed["GMS"])
    assert compiled.light_table == old_lights
    assert compiled.pathfinder == gms.parse(b.raw["GMS"]).pathfinder
    rebuilt = variant.scene.build_tree(compiled, prp.parse(changed["PRP"], prp.scene_geoms(changed["GMS"], b.buf)), b.buf)
    paths = variant.scene.path_index(rebuilt)
    for source in stock:
        node = paths[source["source"].rsplit("#", 1)[0].lower()]
        expected = item if source["source"] == item["source"] else source
        position = compiled.positions[node.compiled.position]
        assert abs(position[0] - expected["x"]) < .001
        assert abs(position[2] - expected["z"]) < .001
        assert list(position) == variant.scene.get_prop(node.geom.object, "Position").value
    new_oct = octree.parse(changed["OCT"])
    changed_groups = [i for i, old in enumerate(old_oct.groups) if old != new_oct.groups[i]]
    assert len(changed_groups) == 1
    i = changed_groups[0]
    old_bounds = {obj.id: (obj.min, obj.max) for obj in old_oct.groups[i][0].objects}
    new_bounds = {obj.id: (obj.min, obj.max) for obj in new_oct.groups[i][0].objects}
    assert old_bounds.keys() == new_bounds.keys()
    assert sum(old_bounds[ref] != new_bounds[ref] for ref in old_bounds) == 1


def test_cellar_access_disc():
    iso = default_iso()
    if not iso.is_file():
        raise unittest.SkipTest("Needs the vineyard disc")
    b = variant.read_scene(iso)
    original = prp.write(b.p)
    nodes = variant.scene.path_index(b.root)
    room, tables, (_, group_path, group) = zones.cellar_membership(nodes)
    paths = variant.scene.node_paths(b.root)
    siblings = {paths[id(n)] for _, n in group.walk() if n is not room and n.geom_type == variant.scene.GEOMCLASS_ROOM}
    assert len(siblings) == 4
    override = dict(room=zones.CELLAR, access="Cellar")
    assert not zones.set_access(b, override)
    assert prp.write(b.p) == original
    original_zones = {k: obj.get("m_Rooms") for k, obj in tables.items()}
    assert zones.set_access(b, dict(override, access="Public"))
    assert set(tables[zones.ACCESS["Cellar"]].get("m_Rooms")) == set(original_zones[zones.ACCESS["Cellar"]]) - {group_path} | siblings
    assert tables[zones.ACCESS["Public"]].get("m_Rooms") == [*original_zones[zones.ACCESS["Public"]], zones.CELLAR]
    for k in tables.keys() - {zones.ACCESS["Cellar"], zones.ACCESS["Public"]}:
        assert tables[k].get("m_Rooms") == original_zones[k]
    assert prp.write(b.p) != original
    with unittest.TestCase().assertRaisesRegex(ValueError, "access setting"):
        variant.validate(dict(version=2, mission="M01", objects=[], roomAccess=dict(override, room="unknown")))


def test_project_identity():
    old = json.loads((Path(variant.__file__).parent / "examples/guard-post.json").read_text())
    upgraded = documents.authoring_project(old, "Night shift")
    assert upgraded == documents.authoring_project(old, "Night shift")
    variant.validate(upgraded)
    original_id = upgraded["objects"][0]["id"]
    upgraded["objects"][0]["name"] = "Entrance"
    upgraded["objects"].reverse()
    assert documents.authoring_project(upgraded, "Another filename")["objects"][-1]["id"] == original_id
    fork = documents.authoring_project(upgraded, "Fork", True)
    assert documents.release_names(fork)["mod_id"] != documents.release_names(upgraded)["mod_id"]
    assert documents.authoring_project(upgraded, "Another filename")["title"] == "Night shift"
    fork["objects"][0]["id"] = original_id
    with unittest.TestCase().assertRaisesRegex(ValueError, "own 32-character ID"):
        variant.validate(fork)


def test_placement_diagnostics():
    graph = [0] * 18
    graph[12:18] = [-1000, -100, -1000, 1000, 100, 1000]
    mission = dict(props=[], actors=[], roomBoxes=[(1, 17, [-1000] * 3, [1000] * 3)],
                   graphs=[graph], split_trees=[(-2, -2, 0, 0, 0)], components=[[0] * 10],
                   height_trees=[(-1, -1, 0, 0, 0)], plane_equations=[(0, 0, 0)])
    wall = dict(name="Divider", kind="Wall", x=0, y=0, z=0, length=100, width=20, height=180, yaw=90)
    guard = dict(name="Patrol", kind="Guard", x=-450, y=0, z=0, route=[[450, 0, 0]])
    project = dict(objects=[wall, guard])
    report = diagnostics.check_placements(project, mission)
    assert not report["issues"]
    assert len(report["routes"]["1"]) > 2
    for a, b in zip(report["routes"]["1"], report["routes"]["1"][1:]):
        assert not patrol.cuts(wall, a, b)
    loop = dict(guard, kind="Worker", template="worker", patrolMode="loop", pace="run", yaw=0)
    variant.validate(dict(mission="M01", version=2, objects=[loop]))
    with unittest.TestCase().assertRaisesRegex(ValueError, "template"):
        variant.validate(dict(mission="M01", version=2, objects=[dict(loop, template="guard_smg")]))
    loop_report = diagnostics.check_placements(dict(objects=[wall, loop]), mission)
    closed = loop_report["routes"]["1"]
    assert not loop_report["issues"] and closed[0] == closed[-1]
    assert not any(patrol.cuts(wall, a, b) for a, b in zip(closed, closed[1:]))
    guard["route"] = [[0, 0, 0], [1200, 0, 0]]
    report = diagnostics.check_placements(project, mission)
    assert [(r["index"], r["point"]) for r in report["issues"]] == [(1, 0), (1, 1)]
    assert "Divider" in report["issues"][0]["message"]
    assert not report["routes"]
    guard["route"] = []
    wall["x"] = 1100
    assert diagnostics.check_placements(project, mission)["issues"][0]["index"] == 0


def test_wall_openings():
    wall = dict(kind="Wall", name="Passage", x=200, y=0, z=300, yaw=90, length=400, height=250,
                width=20, material="Brick", opening=dict(width=140, height=200, offset=20))
    doc = dict(version=2, mission="M01", objects=[wall])
    variant.validate(doc)
    left, right, lintel = [piece for _, piece in architecture.wall_parts(wall)]
    assert (left["length"], right["length"], lintel["length"]) == (150, 110, 140)
    assert (left["z"], right["z"], lintel["z"]) == (175, 445, 320)
    assert lintel["y"] == 200 and lintel["height"] == 50
    assert not any(patrol.cuts(p, [100, 0, 320], [300, 0, 320]) for p in (left, right, lintel))
    assert patrol.cuts(left, [100, 0, 175], [300, 0, 175])
    assert len(architecture.wall_parts(dict(wall, opening=dict(wall["opening"], height=250)))) == 2
    for opening in (dict(width=40, height=200, offset=0), dict(width=100, height=240, offset=151),
                    dict(width=120, height=100, offset=0), dict(width=120, height=249, offset=0)):
        with unittest.TestCase().assertRaisesRegex(ValueError, "passage"):
            variant.validate(dict(doc, objects=[dict(wall, opening=opening)]))


def test_gallery_authoring():
    from tools.port.editor import gallery
    from tools.port.scene import build_level, gltf_level
    from tools.port.editor.walkable import cut_floors
    project = gallery.make_project()
    variant.validate(project)
    assert project["mode"] == "new-world" and len(project["objects"]) == 8
    assert len({item["id"] for item in project["objects"]}) == 8
    assert documents.authoring_project(project, "Gallery") == project
    broken = dict(project, objects=project["objects"][:-1])
    with unittest.TestCase().assertRaisesRegex(ValueError, "one exit"):
        variant.validate(broken)
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        path = root / "gallery.glb"
        gallery.model_file(path)
        level = gltf_level.read_level(path)
        mission = gallery.recipe_map(level)
        assert not diagnostics.check_placements(project, mission)["issues"]
        wall = dict(x=100, y=0, z=0, yaw=0, kind="Wall", length=460, width=25, height=260,
                    opening=dict(width=155, height=210, offset=0))
        level.nav = cut_floors(level.nav, [part for _, part in architecture.wall_parts(wall)])
        cut = gallery.recipe_map(level)
        for x in (-100, 100, 300, 400):
            assert bool(patrol.floor_hit(cut, x, 0, 0)) == (x in (100, 400))
        recipe = gallery.read_recipe()
        recipe["scene_code"] = "G1B1E"
        script = root / recipe["mission"]["script"]
        script.touch()
        for sound in recipe["mission"]["sounds"]:
            file = root / sound["wav"]
            file.parent.mkdir(exist_ok=True)
            file.touch()
        spec = build_level.recipe_spec(recipe, build_level.load_base("M01"), root, {}, level.empties)
        assert spec["scene"]["archive"] == "SCENES/G1B1E/G1B1E_MA.ZIP"
        assert spec["scene"]["path"] == "Scenes/G1B1E/G1B1E_main"


def test_authored_rooms():
    from tools.port.editor import blockout, gallery
    from tools.port.scene import gltf_level, navmesh
    project = blockout.make_project()
    variant.validate(project)
    room = project["objects"][0]
    second = dict(room, id="1" * 32, name="Office", length=800, width=800, x=1000, material="Brick")
    project["objects"].append(second)
    assert not blockout.layout_issues(project["objects"])
    assert "overlap" in blockout.layout_issues([room, dict(second, x=700)])[0]["message"]
    assert "Join" in blockout.layout_issues([room, dict(second, z=1000)])[0]["message"]
    with unittest.TestCase().assertRaisesRegex(ValueError, "axis-aligned"):
        variant.validate(dict(project, objects=[*project["objects"][:-1], dict(second, yaw=45)]))
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp) / "rooms.glb"
        blockout.make_model(path, project)
        level = gltf_level.read_level(path)
        assert set(level.rooms) == {blockout.key(room), blockout.key(second)}
        assert len(level.portals) == 1
        pf, polygons = navmesh.build(level.nav)
        assert len(navmesh.connected(pf)) == len(polygons)
        mission = gallery.recipe_map(level)
        assert patrol.floor_hit(mission, 600, 0, 0) is not None
        assert patrol.floor_hit(mission, 600, 0, 200) is None
    target = project["objects"][3]
    for i in range(3):
        project["objects"].append(dict(target, id=str(i + 2) * 32, name=f"Target {i}"))
    variant.validate(project)
    project["objects"].append(dict(target, id="f" * 32, name="Fifth target"))
    with unittest.TestCase().assertRaisesRegex(ValueError, "one to four"):
        variant.validate(project)


def test_raised_connections():
    from tools.port.editor import blockout, gallery
    from tools.port.scene import gltf_level, navmesh
    project = blockout.make_project()
    lower = project["objects"][0]
    lower.update(height=430, length=1200, width=1200)
    with tempfile.TemporaryDirectory() as tmp:
        model = Path(tmp) / "level.glb"
        for side in range(4):
            dx, dz = ((1, 0), (0, 1), (-1, 0), (0, -1))[side]
            above = dict(lower, id="1" * 32, name="Landing", x=1000 * dx, z=1000 * dz, y=160, length=800, width=800,
                         entrance={"from": lower["id"], "style": "Ramp" if side % 2 else "Steps", "run": 360, "width": 180})
            items = [*project["objects"], above]
            assert not blockout.layout_issues(items)
            blockout.make_model(model, dict(project, objects=items))
            level = gltf_level.read_level(model)
            pf, polys = navmesh.build(level.nav)
            assert len(navmesh.connected(pf)) == len(polys)
            scene = gallery.recipe_map(level)
            for offset, height in ((100, 0), (402.5, 80), (700, 160)):
                assert abs(patrol.floor_at(scene, offset * dx, height, offset * dz) - height) < .1
            assert any("headroom" in i["message"] for i in blockout.layout_issues([dict(lower, height=340), above]))


def load_tests(loader, tests, pattern):
    for function in (test_raised_connections, test_authored_rooms, test_gallery_authoring, test_light_range_after_insert, test_patrol_crosses_wall_on_same_floor, test_guard_post_project,
                     test_stock_project_validation, test_vineyard_rug_disc,
                     test_placement_diagnostics, test_cellar_access_disc, test_project_identity,
                     test_wall_openings):
        tests.addTest(unittest.FunctionTestCase(function))
    return tests
