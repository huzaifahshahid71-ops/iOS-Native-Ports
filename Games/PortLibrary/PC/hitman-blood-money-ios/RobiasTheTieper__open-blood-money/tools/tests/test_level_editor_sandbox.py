"""Tests for all-14-mission editing, multi-story PF4 navmesh, stealth sandbox entities,
per-room security zones, and Mission Studio rules/atmosphere.
"""

import json
import tempfile
import unittest
import uuid
import zipfile
from pathlib import Path

from tools.port.editor import (
    blockout,
    doors,
    gallery,
    imported,
    missions,
    project as project_mod,
    sandbox,
    sandbox_meshes,
    stock,
    triggers,
    variant,
    viewport,
    zones,
)
from tools.port.scene import build_scene as scene, glb, gms as gms_mod, navmesh, prp as prp_mod

ROOT = Path(__file__).resolve().parents[2]
ISO = ROOT / "Hitman - Blood Money (Europe).iso"


def _uid():
    return uuid.uuid4().hex


def _base_v2(mission="M01", mode="campaign-patch", **extra):
    doc = {
        "mission": mission,
        "mode": mode,
        "version": 2,
        "projectId": _uid(),
        "title": f"Test {mission}",
        "objects": [],
    }
    doc.update(extra)
    return doc


class MultiMissionRegistryTests(unittest.TestCase):
    def test_all_14_missions_registered(self):
        listed = missions.mission_list()
        codes = [m["code"] for m in listed]
        self.assertEqual(len(listed), 14)
        for expected in ("M00", "M01", "M02", "M03", "M04", "M05", "M06", "M08", "M09", "M10", "M11", "M12", "M13", "HIDEOUT"):
            self.assertIn(expected, codes)
            info = missions.mission_info(expected)
            self.assertTrue(info["title"])
            self.assertTrue(info["archive"].startswith("SCENES/"))
            self.assertTrue(info["playtest_stem"])

    def test_release_names_for_campaign_missions(self):
        doc = _base_v2(mission="M02", title="Opera Heist")
        names = project_mod.release_names(doc)
        self.assertEqual(names["mission_slot"], "M02")
        self.assertTrue(names["archive"].startswith("SCENES/M02/"))
        self.assertTrue(names["scene"].startswith("M02/"))

    @unittest.skipUnless(ISO.is_file(), "Requires Europe PS2 disc ISO")
    def test_disc_discovery_m02_m04_hideout(self):
        for code, min_rooms in (("M02", 20), ("M04", 20), ("HIDEOUT", 1)):
            builder = missions.read_mission_scene(ISO, code)
            rooms, zone_enums = missions.discover_rooms(builder)
            self.assertGreaterEqual(len(rooms), min_rooms, f"{code} rooms")
            outfits = missions.discover_outfits(builder)
            self.assertIn("Suit", outfits)
            if code in ("M02", "M04"):
                self.assertGreaterEqual(len(outfits), 5, f"{code} outfits")
                items = missions.discover_items(builder)
                self.assertGreaterEqual(len(items), 5, f"{code} items")
            sig = project_mod.disc_signature(ISO, code)
            self.assertIsInstance(sig, str)
            self.assertEqual(len(sig), 64)

    @unittest.skipUnless(ISO.is_file(), "Requires Europe PS2 disc ISO")
    def test_build_m02_with_room_zones_and_sandbox_entities(self):
        builder = missions.read_mission_scene(ISO, "M02")
        rooms, _ = missions.discover_rooms(builder)
        target_room = next(r for r in rooms if r["zoneEnum"] and r.get("position"))
        rx, ry, rz = target_room["position"]
        vcr_id = _uid()
        rig_dev_id = _uid()
        doc = _base_v2(
            mission="M02",
            title="Curtains Down Sandbox",
            roomZones={target_room["source"]: "Forbidden"},
            missionRules={"suitOnly": True, "noAlarms": True, "timeLimit": 600, "failOnRuleBreak": False},
            atmosphere={"weather": "rain", "weatherIntensity": 0.75, "shaderPreset": "sincity", "timeOfDay": "night"},
            intelHints=["Sabotage the light rig winch backstage", "Destroy CCTV tape in lobby VCR"],
            customLua="obm.ui.notify('M02 custom hook active')",
            objects=[
                {
                    "id": _uid(), "kind": "Disguise", "name": "Waiter Disguise",
                    "outfit": "Waiter", "x": rx, "y": ry, "z": rz, "yaw": 0, "oneShot": False,
                },
                {
                    "id": vcr_id, "kind": "Device", "name": "Stage VCR",
                    "deviceType": "VCR", "radius": 900, "x": rx + 20, "y": ry, "z": rz + 20, "yaw": 0,
                },
                {
                    "id": rig_dev_id, "kind": "Device", "name": "Winch Lever",
                    "deviceType": "SabotageRig", "radius": 500, "x": rx + 40, "y": ry, "z": rz + 10, "yaw": 0,
                },
                {
                    "id": _uid(), "kind": "SecurityCamera", "name": "Lobby CCTV",
                    "x": rx + 30, "y": ry + 240, "z": rz, "yaw": 90,
                    "range": 1000, "fov": 60, "pitch": 25, "sweepAngle": 40, "sweepSpeed": 20,
                    "alertDelay": 1.2, "alertAction": "alarm", "recorderId": vcr_id,
                },
                {
                    "id": _uid(), "kind": "Container", "name": "Backstage Crate",
                    "style": "Crate", "capacity": 2, "allowPlayerHide": False,
                    "x": rx - 20, "y": ry, "z": rz + 20, "yaw": 0,
                },
                {
                    "id": _uid(), "kind": "Climbable", "name": "Catwalk Ladder",
                    "climbType": "Ladder", "height": 340, "width": 90, "bidirectional": True,
                    "x": rx - 30, "y": ry, "z": rz, "yaw": 0,
                },
                {
                    "id": _uid(), "kind": "Accident", "name": "Chandelier Drop",
                    "accidentType": "FallingRig", "radius": 240, "dropHeight": 300,
                    "triggerDeviceId": rig_dev_id, "x": rx + 50, "y": ry, "z": rz, "yaw": 0,
                },
                {
                    "id": _uid(), "kind": "Elevator", "name": "Stage Lift",
                    "floors": [round(ry), round(ry + 340)], "width": 180, "depth": 180,
                    "speed": 220, "hasRoofHatch": True, "x": rx - 60, "y": ry, "z": rz - 40, "yaw": 0,
                },
            ],
        )
        variant.validate(doc)
        with tempfile.TemporaryDirectory() as tmp:
            out = Path(tmp) / "m02_mod"
            variant.build(ISO, doc, out)
            mod_json = json.loads((out / "mod.json").read_text(encoding="utf-8"))
            self.assertEqual(mod_json["levels"][0]["mission_slot"], "M02")
            archive_rel = missions.default_playtest_names("M02")["archive"]
            self.assertTrue(archive_rel.startswith("SCENES/M02/"))
            archive_path = out / "raw" / archive_rel
            self.assertTrue(archive_path.is_file())
            lua_path = out / mod_json["levels"][0]["mission"]
            lua_text = lua_path.read_text(encoding="utf-8")
            for token in (
                "Lobby CCTV", "Stage VCR", "Waiter Disguise", "Backstage Crate",
                "Catwalk Ladder", "Chandelier Drop", "Stage Lift",
                "sbTriggerAccident", "M02 custom hook active",
            ):
                self.assertIn(token, lua_text)
            with zipfile.ZipFile(archive_path) as zf:
                gms_names = [n for n in zf.namelist() if n.upper().endswith(".GMS")]
                buf_names = [n for n in zf.namelist() if n.upper().endswith(".BUF")]
                self.assertTrue(gms_names and buf_names)
                parsed_gms = gms_mod.parse(zf.read(gms_names[0]))
                buf_blob = zf.read(buf_names[0])
                # Verify real in-game 3D meshes were baked as ZSTDOBJ nodes in the mission BUF/GMS!
                for prefix in (
                    b"Editor_Disguise_", b"Editor_Device_", b"Editor_SecurityCamera_",
                    b"Editor_Container_", b"Editor_Climbable_", b"Editor_Accident_", b"Editor_Elevator_",
                ):
                    self.assertIn(prefix, buf_blob, f"Expected baked 3D mesh node starting with {prefix!r}")
                self.assertGreater(len(parsed_gms.geoms), 10)

    @unittest.skipUnless(ISO.is_file(), "Requires Europe PS2 disc ISO")
    def test_stock_prop_editing_m02(self):
        with tempfile.TemporaryDirectory() as tmp:
            # Verify stock.prop_instances discovers editable stock props in M02 and supports hidden=True
            builder = missions.read_mission_scene(ISO, "M02")
            editable = list(stock.prop_instances(builder))
            self.assertGreaterEqual(len(editable), 5)
            src, node, room = editable[0]
            doc = _base_v2(
                mission="M02",
                title="Hide Stock Prop M02",
                objects=[{
                    "id": _uid(), "kind": "Mission prop", "name": f"Hidden {node.name}"[:60],
                    "source": src, "x": 0, "y": 0, "z": 0, "yaw": 0, "hidden": True,
                }],
            )
            variant.validate(doc)
            out = Path(tmp) / "m02_hide_prop"
            variant.build(ISO, doc, out)
            self.assertTrue((out / "mod.json").is_file())


def _quad_tris(x0, z0, x1, z1, y0, y1=None):
    """Build two upward-facing triangles for a horizontal or X-sloped rectangle."""
    ya = y0
    yb = y0 if y1 is None else y1
    p00 = (x0, ya, z0)
    p10 = (x1, yb, z0)
    p11 = (x1, yb, z1)
    p01 = (x0, ya, z1)
    return [(p00, p01, p11), (p00, p11, p10)]


class MultiStoryNavmeshTests(unittest.TestCase):
    def test_two_story_stacked_navmesh_builds_linked_graphs(self):
        tris = []
        tris += _quad_tris(-400, -400, 400, 400, 0.0)
        tris += _quad_tris(400, -120, 800, 120, 0.0)
        tris += _quad_tris(800, -120, 1400, 120, 0.0, 340.0)
        tris += _quad_tris(1400, -120, 1700, 360, 340.0)
        tris += _quad_tris(400, 120, 1400, 360, 340.0)
        tris += _quad_tris(-400, -400, 400, 400, 340.0)
        pf, _ = navmesh.build(tris)
        self.assertGreaterEqual(len(pf.arrays["graphs"]), 2)
        self.assertGreaterEqual(len(pf.arrays["links"]), 2)
        self.assertGreater(len(pf.arrays["exit_dists"]), 0)
        self.assertEqual(len(navmesh.connected(pf)), len(pf.arrays["components"]))
        from tools.port.editor import patrol
        mission = {k: pf.arrays[k] for k in ("graphs", "split_trees", "height_trees", "plane_equations", "components")}
        self.assertAlmostEqual(patrol.floor_hit(mission, 0, 10, 0)[0], 0.0, places=1)
        self.assertAlmostEqual(patrol.floor_hit(mission, 0, 330, 0)[0], 340.0, places=1)

    def test_same_height_overlap_still_raises(self):
        tris = _quad_tris(-200, -200, 200, 200, 0.0) + _quad_tris(-100, -100, 300, 300, 10.0)
        with self.assertRaises(navmesh.NavError):
            navmesh.build(tris)

    def test_climbable_connects_stacked_rooms_in_blockout(self):
        doc = blockout.make_project()
        r1 = next(o for o in doc["objects"] if o["kind"] == "Room")
        r2 = {
            "id": _uid(), "kind": "Room", "name": "Upper Floor",
            "x": r1["x"], "y": r1["y"] + r1["height"], "z": r1["z"], "yaw": 0,
            "length": r1["length"], "width": r1["width"], "height": 340,
            "material": "Limestone", "zone": "Restricted",
        }
        doc["objects"].append(r2)
        issues_disconnected = blockout.layout_issues(doc["objects"])
        self.assertTrue(len(issues_disconnected) > 0)

        doc["objects"].append({
            "id": _uid(), "kind": "Climbable", "name": "Stairwell Ladder",
            "climbType": "Ladder", "x": r1["x"], "y": r1["y"], "z": r1["z"] + 150, "yaw": 0,
            "height": 340, "width": 90, "bidirectional": True,
        })
        issues_connected = blockout.layout_issues(doc["objects"])
        self.assertEqual(issues_connected, [])

    def test_elevator_outdoor_windows_and_glb_sandbox_meshes_in_blockout(self):
        doc = blockout.make_project()
        r1 = next(o for o in doc["objects"] if o["kind"] == "Room")
        # Add architectural windows on ground floor
        r1["windows"] = [{"side": "North", "offset": 0, "width": 160, "sill": 95, "height": 140}]
        # Stack an outdoor rooftop courtyard with parapet walls above r1
        r2 = {
            "id": _uid(), "kind": "Room", "name": "Roof Courtyard",
            "x": r1["x"], "y": r1["y"] + r1["height"], "z": r1["z"], "yaw": 0,
            "length": r1["length"], "width": r1["width"], "height": 340,
            "material": "Limestone", "outdoor": True, "parapet": True, "zone": "Guarded",
        }
        doc["objects"].append(r2)
        # Connect ground and roof using an Elevator (no ladder needed!)
        doc["objects"].append({
            "id": _uid(), "kind": "Elevator", "name": "Main Lift",
            "floors": [0, 340], "width": 180, "depth": 180, "speed": 220, "hasRoofHatch": True,
            "x": r1["x"], "y": 0, "z": r1["z"], "yaw": 0,
        })
        doc["objects"].append({
            "id": _uid(), "kind": "Accident", "name": "Courtyard Push",
            "accidentType": "PushLedge", "radius": 200, "x": r2["x"] + 100, "y": 340, "z": r2["z"], "yaw": 0,
        })
        doc["atmosphere"] = {"timeOfDay": "sunset", "weather": "rain", "weatherIntensity": 0.6}
        doc["intelHints"] = ["Elevator roof hatch lets you drop onto the rooftop guard"]
        variant.validate(doc)
        self.assertEqual(blockout.layout_issues(doc["objects"]), [])

        with tempfile.TemporaryDirectory() as tmp:
            recipe_dir = Path(tmp) / "recipe"
            gallery.export_recipe(doc, recipe_dir)
            glb_path = next(recipe_dir.rglob("*.glb"))
            map_path = next(recipe_dir.rglob("*.png"))
            level_json_path = next(recipe_dir.rglob("level.json"))
            recipe_json = json.loads(level_json_path.read_text(encoding="utf-8"))
            self.assertIn("Elevator roof hatch lets you drop onto the rooftop guard", recipe_json["mission"]["hints"])
            self.assertTrue(glb_path.is_file())
            self.assertTrue(map_path.is_file())
            # Inspect GLB JSON header to confirm Sandbox_* meshes and outdoor sky material were baked!
            raw = glb_path.read_bytes()
            chunk_len = int.from_bytes(raw[12:16], "little")
            gltf = json.loads(raw[20:20 + chunk_len].decode("utf-8"))
            node_names = {n.get("name", "") for n in gltf.get("nodes", [])}
            mat_names = {m.get("name", "") for m in gltf.get("materials", [])}
            self.assertTrue(any(n.startswith("Sandbox_Elevator_") for n in node_names), f"Missing Elevator GLB node in {node_names}")
            self.assertTrue(any(n.startswith("Sandbox_Accident_") for n in node_names), f"Missing Accident GLB node in {node_names}")
            self.assertIn("sky", mat_names)


class SandboxValidationAndLuaTests(unittest.TestCase):
    def test_validation_rejects_bad_sandbox_values(self):
        bad_cases = [
            {"id": _uid(), "kind": "Disguise", "name": "D1", "outfit": "", "x": 0, "y": 0, "z": 0, "yaw": 0},
            {"id": _uid(), "kind": "SecurityCamera", "name": "C1", "fov": 200, "x": 0, "y": 240, "z": 0, "yaw": 0},
            {"id": _uid(), "kind": "Container", "name": "B1", "style": "Crate", "capacity": 9, "x": 0, "y": 0, "z": 0, "yaw": 0},
            {"id": _uid(), "kind": "Climbable", "name": "L1", "climbType": "Ladder", "height": 20, "x": 0, "y": 0, "z": 0, "yaw": 0},
            {"id": _uid(), "kind": "Device", "name": "F1", "deviceType": "UnknownGizmo", "x": 0, "y": 0, "z": 0, "yaw": 0},
            {"id": _uid(), "kind": "Accident", "name": "A1", "accidentType": "LaserBeam", "x": 0, "y": 0, "z": 0, "yaw": 0},
            {"id": _uid(), "kind": "Elevator", "name": "E1", "floors": [0], "x": 0, "y": 0, "z": 0, "yaw": 0},
        ]
        for obj in bad_cases:
            doc = _base_v2(objects=[obj])
            with self.assertRaises(ValueError, msg=f"Should reject {obj}"):
                variant.validate(doc)

    def test_actor_extras_and_project_rules_validation(self):
        target_id = _uid()
        guard_id = _uid()
        dev_id = _uid()
        good = _base_v2(
            missionRules={"suitOnly": True, "noWitnesses": True, "noBodiesFound": True, "noAlarms": True, "timeLimit": 300, "failOnRuleBreak": True},
            atmosphere={"weather": "snow", "weatherIntensity": 0.5, "shaderPreset": "nightvision", "timeOfDay": "overcast"},
            zoneDisguises={"Restricted": ["Chilean militia"]},
            intelHints=["Poison the glass in the VIP suite"],
            customLua="-- custom hook",
            objects=[
                {"id": target_id, "kind": "Worker", "name": "VIP Guest", "x": 100, "y": 0, "z": 0, "yaw": 0, "route": [],
                 "behavior": "conversation", "dialogueTopic": "Wine harvest", "visionRange": 900, "visionFov": 95},
                {"id": guard_id, "kind": "Guard", "name": "Enforcer Guard", "x": 0, "y": 0, "z": 0, "yaw": 0, "route": [],
                 "role": "police", "enforcer": True, "weapon": "Silverballer", "health": 250,
                 "behavior": "escort", "escortTargetId": target_id, "visionRange": 1350, "visionFov": 105},
                {"id": dev_id, "kind": "Device", "name": "Valve Rig", "deviceType": "SabotageRig", "x": 50, "y": 0, "z": 50, "yaw": 0},
                {"id": _uid(), "kind": "Accident", "name": "Kitchen Gas Leak", "accidentType": "GasLeak",
                 "radius": 260, "triggerDeviceId": dev_id, "linkedTargetId": target_id, "x": 80, "y": 0, "z": 40, "yaw": 0},
            ],
        )
        variant.validate(good)
        self.assertTrue(sandbox.needs_script(good))
        lua = sandbox.script(good)
        self.assertIn("Editor_Worker_1", lua)
        self.assertIn("Editor_Guard_2", lua)
        self.assertIn("nightvision", lua)
        self.assertIn("suitOnly", lua)
        self.assertIn("escort", lua)
        self.assertIn("Kitchen Gas Leak", lua)
        self.assertIn("sbTriggerAccident", lua)
        self.assertIn("-- custom hook", lua)

        bad_guard = _base_v2(objects=[
            {"id": _uid(), "kind": "Guard", "name": "G1", "x": 0, "y": 0, "z": 0, "yaw": 0, "route": [], "health": 99999}
        ])
        with self.assertRaises(ValueError):
            variant.validate(bad_guard)

        bad_behavior = _base_v2(objects=[
            {"id": _uid(), "kind": "Guard", "name": "G2", "x": 0, "y": 0, "z": 0, "yaw": 0, "route": [], "behavior": "flying"}
        ])
        with self.assertRaises(ValueError):
            variant.validate(bad_behavior)

    def test_new_world_room_zones_and_disguises_compile_to_lua(self):
        doc = blockout.make_project()
        room = next(o for o in doc["objects"] if o["kind"] == "Room")
        room["zone"] = "Restricted"
        doc["zoneDisguises"] = {"Restricted": ["Chilean militia"]}
        variant.validate(doc)
        self.assertTrue(sandbox.has_new_world_zones(doc))
        lua = sandbox.script(doc)
        self.assertIn("Restricted", lua)
        self.assertIn("sbUpdateZones", lua)

    def test_all_7_sandbox_procedural_meshes_have_valid_geometry(self):
        samples = [
            {"kind": "Disguise", "outfit": "Guard", "x": 0, "y": 0, "z": 0, "yaw": 0},
            {"kind": "SecurityCamera", "x": 0, "y": 240, "z": 0, "yaw": 0},
            {"kind": "Container", "style": "Crate", "x": 0, "y": 0, "z": 0, "yaw": 0},
            {"kind": "Container", "style": "Closet", "x": 0, "y": 0, "z": 0, "yaw": 0},
            {"kind": "Climbable", "climbType": "Ladder", "height": 340, "x": 0, "y": 0, "z": 0, "yaw": 0},
            {"kind": "Device", "deviceType": "FuseBox", "x": 0, "y": 0, "z": 0, "yaw": 0},
            {"kind": "Device", "deviceType": "VCR", "x": 0, "y": 0, "z": 0, "yaw": 0},
            {"kind": "Accident", "accidentType": "FallingRig", "dropHeight": 280, "x": 0, "y": 0, "z": 0, "yaw": 0},
            {"kind": "Accident", "accidentType": "PoisonSpot", "x": 0, "y": 0, "z": 0, "yaw": 0},
            {"kind": "Accident", "accidentType": "GasLeak", "x": 0, "y": 0, "z": 0, "yaw": 0},
            {"kind": "Elevator", "floors": [0, 340], "width": 180, "depth": 180, "hasRoofHatch": True, "x": 0, "y": 0, "z": 0, "yaw": 0},
        ]
        for item in samples:
            parts = sandbox_meshes.entity_parts(item)
            self.assertTrue(len(parts) >= 1, f"No mesh parts for {item}")
            for part in parts:
                self.assertIn("lo", part)
                self.assertIn("hi", part)
                self.assertIn("color", part)


@unittest.skipUnless(ISO.is_file(), "PS2 ISO required for real PS2 map editing tests")
class DirectPs2MapEditingTests(unittest.TestCase):
    def test_move_rotate_and_per_instance_hide_ps2_doors_and_props(self):
        builder = missions.read_mission_scene(ISO, "M01")
        paths = scene.node_paths(builder.root)
        nodes = {paths[id(n)].lower(): n for _, n in builder.root.walk()}
        matrices = {id(n): m for n, m in viewport.world_matrices(builder)}

        stock_doors = doors.stock_doors(nodes, matrices, builder)
        self.assertGreaterEqual(len(stock_doors), 5, "M01 should expose editable PS2 doors")
        self.assertTrue(all("geom_nr" in d for d in stock_doors))
        self.assertGreaterEqual(sum("bounds" in d for d in stock_doors), 40)

        single_doors = [d for d in stock_doors if scene.class_of(nodes[d["source"].lower()]) == "ZSTDOBJ"]
        group_doors = [d for d in stock_doors if scene.class_of(nodes[d["source"].lower()]) != "ZSTDOBJ"]
        self.assertTrue(single_doors, "Expected at least one single ZSTDOBJ PS2 door in M01")

        # Find two doors sharing the same PRM handle so we prove hiding one leaves its sibling intact
        by_prim = {}
        for d in single_doors:
            p = nodes[d["source"].lower()].compiled.prim
            if p:
                by_prim.setdefault(p, []).append(d)
        shared_pair = next((pair for pair in by_prim.values() if len(pair) >= 2), None)
        self.assertIsNotNone(shared_pair, "Expected at least two M01 doors sharing a PRM handle")
        hide_door, sibling_door = shared_pair[0], shared_pair[1]
        move_door = next(d for d in single_doors if d["source"] not in (hide_door["source"], sibling_door["source"]))

        # Also pick two non-rug M01 props (ideally sharing a PRM handle) to move in 3D and hide
        props = [row for row in stock.prop_instances(builder) if not stock.is_rug(row[1])]
        self.assertGreaterEqual(len(props), 5)
        prop_by_prim = {}
        for src, node, room in props:
            prop_by_prim.setdefault(node.compiled.prim, []).append((src, node, room))
        shared_props = next((pair for pair in prop_by_prim.values() if len(pair) >= 2), None)
        self.assertIsNotNone(shared_props, "Expected at least two M01 props sharing a PRM handle")
        hide_prop_src, hide_prop_node, _ = shared_props[0]
        sibling_prop_src, sibling_prop_node, _ = shared_props[1]
        move_prop_src, move_prop_node, _ = next(
            row for row in props if row[0] not in (hide_prop_src, sibling_prop_src)
        )
        move_prop_pos = matrices[id(move_prop_node)][12:15]

        items = [
            {
                "id": _uid(), "kind": "Mission door", "name": "Moved Door",
                "source": move_door["source"],
                "x": move_door["position"][0] + 80.0,
                "y": move_door["position"][1] + 10.0,
                "z": move_door["position"][2] - 60.0,
                "yaw": (move_door["yaw"] + 90.0) % 360.0,
            },
            {
                "id": _uid(), "kind": "Mission door", "name": "Removed Door",
                "source": hide_door["source"],
                "x": hide_door["position"][0],
                "y": hide_door["position"][1],
                "z": hide_door["position"][2],
                "yaw": hide_door["yaw"],
                "hidden": True,
            },
            {
                "id": _uid(), "kind": "Mission prop", "name": "Moved Prop",
                "source": move_prop_src,
                "x": move_prop_pos[0] + 45.0,
                "y": move_prop_pos[1] + 25.0,
                "z": move_prop_pos[2] - 35.0,
                "yaw": 45.0,
            },
            {
                "id": _uid(), "kind": "Mission prop", "name": "Removed Prop",
                "source": hide_prop_src,
                "x": 0.0, "y": 0.0, "z": 0.0, "yaw": 0.0,
                "hidden": True,
            },
        ]
        if group_doors:
            gd = group_doors[0]
            items.append({
                "id": _uid(), "kind": "Mission door", "name": "Moved Group Door",
                "source": gd["source"],
                "x": gd["position"][0] + 50.0,
                "y": gd["position"][1],
                "z": gd["position"][2] + 50.0,
                "yaw": (gd["yaw"] + 45.0) % 360.0,
            })

        doc = _base_v2(mission="M01", title="Direct PS2 Map Edit Build", objects=items)
        variant.validate(doc)

        with tempfile.TemporaryDirectory() as tmp:
            out = Path(tmp) / "m01_ps2_edit"
            variant.build(ISO, doc, out)
            zips = [p for p in out.rglob("*") if p.suffix.upper() == ".ZIP"]
            self.assertEqual(len(zips), 1, f"Expected one built scene ZIP in {out}")
            with zipfile.ZipFile(zips[0]) as zf:
                gms_member = next(name for name in zf.namelist() if name.upper().endswith(".GMS"))
                built_gms = gms_mod.parse(zf.read(gms_member))
            self.assertEqual(gms_mod.check(built_gms), [], "Built M01_MAIN.GMS must pass structural integrity checks")

            # Verify per-instance hiding: hidden door/prop have prim == 0, siblings keep original prim != 0
            by_nr = {n.geom_nr: n for n in built_gms.geoms}
            self.assertEqual(by_nr[hide_door["geom_nr"]].prim, 0)
            self.assertNotEqual(by_nr[sibling_door["geom_nr"]].prim, 0)
            self.assertEqual(by_nr[hide_prop_node.compiled.geom_nr].prim, 0)
            self.assertNotEqual(by_nr[sibling_prop_node.compiled.geom_nr].prim, 0)

    def test_viewport_emits_interactive_ps2_door_and_prop_gltf_nodes(self):
        builder = missions.read_mission_scene(ISO, "M01")
        paths = scene.node_paths(builder.root)
        nodes = {paths[id(n)].lower(): n for _, n in builder.root.walk()}
        matrices = {id(n): m for n, m in viewport.world_matrices(builder)}
        door_nodes = [nodes[d["source"].lower()] for d in doors.stock_doors(nodes, matrices, builder)]
        prop_nodes = [node for _, node, _ in stock.prop_instances(builder)]

        with tempfile.TemporaryDirectory() as tmp:
            out = Path(tmp)
            viewport.write_worlds(
                builder, out, {}, set(), mission_code="M01",
                interactive_doors=door_nodes, interactive_props=prop_nodes,
            )
            parsed = glb.Gltf.load(out / "world.glb")
            node_names = {n.get("name", "") for n in parsed.json.get("nodes", [])}
            door_gltf = [n for n in node_names if n.startswith("PS2Door_")]
            prop_gltf = [n for n in node_names if n.startswith("PS2Prop_")]
            self.assertGreaterEqual(len(door_gltf), 5)
            self.assertGreaterEqual(len(prop_gltf), 5)


if __name__ == "__main__":
    unittest.main()
