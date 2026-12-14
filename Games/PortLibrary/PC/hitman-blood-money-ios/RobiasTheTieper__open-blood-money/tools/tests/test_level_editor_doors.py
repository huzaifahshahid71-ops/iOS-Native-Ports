import math
import unittest
import uuid

from tools.port.editor import architecture, blockout, campaign_nav, diagnostics, doors, gallery, triggers, variant, walkable
from tools.port.scene import navmesh


def panel():
    return dict(panel="Cellar panel", hinge="Right", initial="Locked", swing="Inward", pick="Easy", autoClose=False)


def test_room_and_trigger_links():
    project = blockout.make_project()
    hall = project["objects"][0]
    archive = dict(hall, name="Archive", z=900, id=uuid.uuid4().hex)
    project["objects"].append(archive)
    link = dict(panel(), other=archive["id"], id=uuid.uuid4().hex)
    archive_id = link["id"]
    hall["doors"] = [link]
    project["objects"].append(dict(kind="Trigger", id=uuid.uuid4().hex, name="Unlock archive", x=30, y=0, z=50, yaw=0,
                                   length=100, width=120, height=220, effect="unlock", message="Archive unlocked", doorId=archive_id))
    variant.validate(project)
    fitted = doors.fitted(project)
    assert len(fitted) == 1 and fitted[0]["center"] == dict(x=0, y=0, z=450)
    assert fitted[0]["room"] == blockout.key(hall) and fitted[0]["id"] == archive_id
    assert "Door_" + archive_id in triggers.trigger_script(project)
    assert not diagnostics.check_placements(project, gallery.gallery_map(project))["issues"]
    archive["z"] = 1200
    assert any("fitted door" in i["message"] for i in blockout.layout_issues(project["objects"]))
    archive["doors"] = [dict(link, other=hall["id"], id=uuid.uuid4().hex)]
    with unittest.TestCase().assertRaisesRegex(ValueError, "one door"):
        variant.validate(project)
    del archive["doors"], hall["doors"]
    problem = diagnostics.check_placements(project, gallery.gallery_map(project))
    assert any("Choose a fitted door" in i["message"] for i in problem["issues"])


def test_rotated_door_actions():
    floor = [(-500, 0, -500), (-500, 0, 500), (500, 0, 500), (500, 0, -500)]
    for angle in (0, 17, 45, 90, -128):
        wall = dict(kind="Wall", name="Wall", x=10, y=0, z=40, yaw=angle, length=740, width=25, height=265,
                    door=panel(), id=uuid.uuid4().hex, opening=dict(offset=30, width=100, height=230))
        door = doors.fitted(dict(objects=[wall]))[0]
        center = list(door["center"].values())
        assert abs(math.dist(center, door["position"]) - 45) < .001
        solids = [s for _, s in architecture.wall_parts(wall)]
        faces = walkable.cut_floors([(floor[0], floor[1], floor[2]), (floor[2], floor[3], floor[0])], solids)
        pf, polys = navmesh.build(faces, doorways=[dict(center=center, yaw=angle, name="Door", controller=910)])
        links = pf.arrays["links"]
        assert len(links) >= 2 and all(link[3:] == (2, 7, 1, 0, 910) for link in links)
        for n in pf.arrays["nodes"]:
            for link in links[n[3]:n[4]]:
                target = pf.arrays["nodes"][link[1]]
                assert target[5] != n[5] and target[:3] == n[:3]
        assert len(navmesh.connected(pf)) == len(polys)


def test_exit_distance_actions():
    nodes = [(0, 0, 0, 0, 0, 0, 0), (40, 0, 0, 100, 101, 1, 0), (40, 0, 0, 101, 102, 0, 0)]
    groups = [[(0, -1, 0, -1), (2, -1, 0, -1)], [(1, -1, 1, -1)]]
    links = [(0, 2, 0, 2, 7, 1, 0, 1234), (0, 1, 0, 2, 7, 1, 0, 1234)]
    table = campaign_nav.exit_routes(nodes, groups, 100, links, 1, 600)
    added = campaign_nav.approach_nodes(table, nodes, 1, 603)
    assert added == [(3, -1, 1, -1)]
    assert table[3] == (603,) and table[7] == (-102,)
    assert len(table) == 2 * len(nodes)


def load_tests(loader, tests, pattern):
    return unittest.TestSuite(unittest.FunctionTestCase(f) for f in (test_room_and_trigger_links, test_rotated_door_actions, test_exit_distance_actions))
