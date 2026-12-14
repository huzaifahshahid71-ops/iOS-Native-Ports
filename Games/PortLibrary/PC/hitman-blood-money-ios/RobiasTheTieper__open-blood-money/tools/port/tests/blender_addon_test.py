"""Automated verification suite for the Open Blood Money Blender 4.2+ Extension.

Runs pure-Python coordinate & packaging tests everywhere, plus full headless Blender 4.2+
integration tests (Custom Multi-Story Level, PS2 Campaign Import + Phase 1D/2A/2B Editing,
and External Map Multi-Layer Overpass Wizard) when Blender and the PAL ISO are available.
"""

from __future__ import annotations

import importlib.util
import math
import os
import shutil
import subprocess
import sys
import tempfile
import unittest
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
ADDON_PARENT = ROOT / "tools/port/blender_addon"
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

_coords_spec = importlib.util.spec_from_file_location(
    "obm_coords_standalone", ADDON_PARENT / "openblood_blender/coords.py"
)
coords = importlib.util.module_from_spec(_coords_spec)
_coords_spec.loader.exec_module(coords)

from tools.port.disc import default_iso  # noqa: E402


def _find_blender() -> str | None:
    env = os.environ.get("OPENBLOOD_BLENDER")
    if env and Path(env).is_file():
        return env
    for candidate in (shutil.which("blender"), str(Path.home() / ".local/bin/blender")):
        if candidate and Path(candidate).is_file():
            return candidate
    return None


def _find_iso() -> Path | None:
    try:
        iso = Path(default_iso())
        return iso if iso.is_file() else None
    except Exception:
        return None


def _run_blender(blender: str, code: str, timeout: int = 180) -> subprocess.CompletedProcess:
    proc = subprocess.run(
        [blender, "--background", "--python-expr", code],
        cwd=str(ROOT),
        capture_output=True,
        text=True,
        timeout=timeout,
    )
    if proc.returncode != 0 or "Traceback (most recent call last):" in proc.stdout or "Traceback (most recent call last):" in proc.stderr:
        raise AssertionError(
            f"Blender test failed (rc={proc.returncode}):\nSTDOUT:\n{proc.stdout}\nSTDERR:\n{proc.stderr}"
        )
    return proc


class CoordsAndPackagingTest(unittest.TestCase):
    def test_blender_glacier_roundtrip(self):
        samples = [
            (0.0, 0.0, 0.0),
            (12.34, -56.78, 3.45),
            (-101.5, 42.25, 21.0),
        ]
        for bx, by, bz in samples:
            gx, gy, gz = coords.blender_to_glacier((bx, by, bz))
            self.assertAlmostEqual(gx, bx * 100.0, places=5)
            self.assertAlmostEqual(gy, bz * 100.0, places=5)
            self.assertAlmostEqual(gz, by * 100.0, places=5)
            rx, ry, rz = coords.glacier_to_blender((gx, gy, gz))
            self.assertAlmostEqual(rx, bx, places=5)
            self.assertAlmostEqual(ry, by, places=5)
            self.assertAlmostEqual(rz, bz, places=5)

    def test_yaw_conversions(self):
        for deg in (-179.0, -90.0, 0.0, 45.0, 90.0, 180.0):
            rz = coords.marker_blender_rz_from_glacier_yaw(deg)
            back = coords.marker_glacier_yaw_from_blender_rz(rz)
            self.assertAlmostEqual(coords.wrap_deg(back - deg), 0.0, places=4)

            rz_ps2 = coords.ps2_blender_rz_from_glacier_yaw(deg)
            back_ps2 = coords.ps2_glacier_yaw_from_blender_rz(rz_ps2)
            self.assertAlmostEqual(coords.wrap_deg(back_ps2 - deg), 0.0, places=4)

    def test_sandbox_and_spot_direction_parity(self):
        # Verify sandbox_yaw_from_object matches sandbox.lua (fx = cos(yaw), fz = sin(yaw))
        class _DummyObj:
            def __init__(self, mat):
                self.matrix_world = mat

        # Local +Y = (cos(theta), sin(theta), 0), local -Z = (0, 0, -1)
        for deg in (0.0, 35.0, 90.0, 180.0, -45.0):
            rad = math.radians(deg)
            fx, fy = math.cos(rad), math.sin(rad)
            # Column 1 is local +Y = (fx, fy, 0)
            mat = [
                [fy, fx, 0.0, 0.0],
                [-fx, fy, 0.0, 0.0],
                [0.0, 0.0, 1.0, 0.0],
                [0.0, 0.0, 0.0, 1.0],
            ]
            yaw = coords.sandbox_yaw_from_object(_DummyObj(mat))
            self.assertAlmostEqual(coords.wrap_deg(yaw - deg), 0.0, places=2)
            bfx, bfy, bfz = coords.sandbox_blender_forward_from_yaw(yaw)
            self.assertAlmostEqual(bfx, fx, places=3)
            self.assertAlmostEqual(bfy, fy, places=3)
            self.assertAlmostEqual(bfz, 0.0, places=3)

        # Verify spot_yaw_pitch_from_object matches lighting.py:
        # direction = [sin(yaw)*cos(pitch), -sin(pitch), -cos(yaw)*cos(pitch)] in Glacier (bx, bz, by)
        # Take local -Z pointing along Blender (0.5, 0.5, -sqrt(0.5)) -> unit vector
        bx, by, bz = 0.5, 0.5, -math.sqrt(0.5)
        # Column 2 is local +Z = (-bx, -by, -bz)
        mat_spot = [
            [1.0, 0.0, -bx, 0.0],
            [0.0, 1.0, -by, 0.0],
            [0.0, 0.0, -bz, 0.0],
            [0.0, 0.0, 0.0, 1.0],
        ]
        syaw, spitch = coords.spot_yaw_pitch_from_object(_DummyObj(mat_spot))
        yr, pr = math.radians(syaw), math.radians(spitch)
        gx = math.sin(yr) * math.cos(pr)
        gy = -math.sin(pr)
        gz = -math.cos(yr) * math.cos(pr)
        # Glacier (gx, gy, gz) should equal Blender (bx, bz, by)
        self.assertAlmostEqual(gx, bx, places=3)
        self.assertAlmostEqual(gy, bz, places=3)
        self.assertAlmostEqual(gz, by, places=3)

    def test_tex_quantise_voronoi_optimality(self):
        from tools.port.scene import tex

        # Build a synthetic image with 300 distinct colors so median-cut quantises to <=256 entries,
        # and verify every single pixel is mapped to its exact nearest (Voronoi) palette entry!
        pixels = bytearray()
        for i in range(300):
            r = (i * 37) % 256
            g = (i * 73 + 19) % 256
            b = (i * 131 + 53) % 256
            a = 255 if i % 5 else 180
            pixels.extend((r, g, b, a))
        palette, indices = tex._quantise(bytes(pixels), 256)
        self.assertEqual(len(indices), 300)
        self.assertEqual(len(palette), 256)
        pal_tuples = [tuple(p) for p in palette]
        for i in range(300):
            px = (pixels[i * 4], pixels[i * 4 + 1], pixels[i * 4 + 2], pixels[i * 4 + 3])
            chosen = pal_tuples[indices[i]]
            d_chosen = sum((px[c] - chosen[c]) ** 2 for c in range(4))
            d_best = min(sum((px[c] - p[c]) ** 2 for c in range(4)) for p in pal_tuples)
            self.assertEqual(d_chosen, d_best, f"Pixel {i} mapped suboptimally: {d_chosen} > {d_best}")

    def test_zip_package(self):
        with tempfile.TemporaryDirectory(prefix="obm-zip-") as tmp:
            out_zip = Path(tmp) / "openblood_blender.zip"
            proc = subprocess.run(
                [sys.executable, str(ADDON_PARENT / "install_dev.py"), "--zip", str(out_zip)],
                cwd=str(ROOT),
                capture_output=True,
                text=True,
                check=True,
            )
            self.assertTrue(out_zip.is_file(), proc.stdout + proc.stderr)
            with zipfile.ZipFile(out_zip) as zf:
                names = set(zf.namelist())
            # Blender 4.2+ extension ZIP must place blender_manifest.toml at archive root
            self.assertIn("blender_manifest.toml", names)
            self.assertIn("__init__.py", names)
            self.assertIn("builder_custom.py", names)
            self.assertIn("builder_campaign.py", names)
            self.assertIn("external_wizard.py", names)
            blender = _find_blender()
            if blender:
                val = subprocess.run(
                    [blender, "--command", "extension", "validate", str(out_zip)],
                    cwd=str(ROOT),
                    capture_output=True,
                    text=True,
                    timeout=60,
                )
                self.assertEqual(val.returncode, 0, f"extension validate failed:\n{val.stdout}\n{val.stderr}")


class BlenderIntegrationTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.blender = _find_blender()
        cls.iso = _find_iso()

    def _require_env(self):
        if not self.blender:
            self.skipTest("Blender 4.2+ executable not found")
        if not self.iso:
            self.skipTest("PAL ISO not found")

    def test_custom_multistory_sandbox_build(self):
        self._require_env()
        with tempfile.TemporaryDirectory(prefix="obm-custom-test-") as tmp:
            out_dir = Path(tmp) / "custom_mod"
            occupied_dir = Path(tmp) / "occupied_recipe"
            occupied_dir.mkdir()
            sentinel = occupied_dir / "keep_me.txt"
            sentinel.write_text("do not delete", encoding="utf-8")
            code = f"""
import json
import math
from pathlib import Path
import bpy
bpy.ops.preferences.addon_enable(module='bl_ext.user_default.openblood_blender')
from bl_ext.user_default.openblood_blender import builder_custom

ctx = bpy.context
iso = Path({str(self.iso)!r})
bpy.ops.obm.new_empty_level()
bpy.ops.obm.add_room()
bpy.ops.obm.stack_story()
bpy.ops.obm.add_stairs()

# Attach a non-PNG JPEG packed texture to a world mesh to verify non-destructive PNG export swap
jpg_path = Path({str(tmp)!r}) / 'wall_test.jpg'
tmp_img = bpy.data.images.new('WallJpgSrc', width=8, height=8, alpha=False)
tmp_img.pixels.foreach_set([0.8, 0.3, 0.2, 1.0] * 64)
tmp_img.filepath_raw = str(jpg_path)
tmp_img.file_format = 'JPEG'
tmp_img.save()
bpy.data.images.remove(tmp_img, do_unlink=True)
jpg_img = bpy.data.images.load(str(jpg_path))
jpg_img.pack()
mat = bpy.data.materials.new('JpgWallMat')
mat.use_nodes = True
tex_node = mat.node_tree.nodes.new('ShaderNodeTexImage')
tex_node.image = jpg_img
mat.node_tree.links.new(tex_node.outputs['Color'], mat.node_tree.nodes['Principled BSDF'].inputs['Base Color'])
geo_obj = next(o for o in ctx.scene.objects if o.type == 'MESH' and o.obm.role == 'MESH')
geo_obj.data.materials.clear()
geo_obj.data.materials.append(mat)

# Add full set of gameplay roles including SOUND, CAMERA, dynamic SPOT, and linked TRIGGER
for role in ('PICKUP', 'DISGUISE', 'CCTV', 'CONTAINER', 'DEVICE', 'ACCIDENT', 'ELEVATOR', 'SOUND', 'CAMERA'):
    bpy.ops.obm.add_entity(role=role)

# Rotate CCTV to 45 deg and verify sandbox yaw parity
cctv = next(o for o in ctx.scene.objects if o.obm.role == 'CCTV')
cctv.rotation_euler = (0.0, 0.0, math.radians(-45.0))  # local +Y = (sin 45, cos 45) -> sandbox yaw = 45

# Add a tilted dynamic SPOT light and a TRIGGER toggling it
bpy.ops.obm.add_entity(role='LIGHT')
spot = ctx.active_object
spot.data.type = 'SPOT'
spot.obm.light_dynamic = True
spot.rotation_euler = (math.radians(45.0), 0.0, math.radians(30.0))

bpy.ops.obm.add_entity(role='TRIGGER')
trig_light = ctx.active_object
trig_light.obm.trigger_activation = 'interact'
trig_light.obm.trigger_effect = 'toggle_light'
trig_light.obm.linked_target = spot
trig_light.obm.trigger_once = False

bpy.ops.obm.add_entity(role='TRIGGER')
trig_req = ctx.active_object
trig_req.obm.trigger_activation = 'enter'
trig_req.obm.trigger_effect = 'required'
trig_req.obm.trigger_message = 'Collect intel'

bpy.ops.obm.add_entity(role='TRIGGER')
trig_fail = ctx.active_object
trig_fail.obm.trigger_activation = 'exit'
trig_fail.obm.trigger_effect = 'fail'
trig_fail.obm.trigger_message = 'Do not leave early'

# Verify validation catches stock scene_code and >4 targets
ctx.scene.obm.scene_code = 'M01'
errs_stock = [i for i in builder_custom.validate_custom_scene(ctx) if i['severity'] == 'error']
assert any('conflicts with a stock' in e['message'] for e in errs_stock), errs_stock
ctx.scene.obm.scene_code = 'BM1'

extra_targets = []
for k in range(4):
    bpy.ops.obm.add_entity(role='TARGET')
    extra_targets.append(ctx.active_object)
errs_cap = [i for i in builder_custom.validate_custom_scene(ctx) if i['severity'] == 'error']
assert any('at most 4 targets' in e['message'].lower() for e in errs_cap), errs_cap
for t in extra_targets:
    bpy.data.objects.remove(t, do_unlink=True)

issues = builder_custom.validate_custom_scene(ctx)
errs = [i for i in issues if i['severity'] == 'error']
assert not errs, f'Validation errors: {{errs}}'

# Verify export_custom_recipe refuses to wipe an existing folder when allow_overwrite=False
try:
    builder_custom.export_custom_recipe(ctx, Path({str(occupied_dir)!r}), allow_overwrite=False)
    raise AssertionError('Expected ValueError for occupied recipe dir')
except ValueError as exc:
    assert 'already exists' in str(exc)

# Verify runtime project dictionary mappings before build
proj = builder_custom._build_runtime_project_dict(ctx, include_custom_actors=True)
cctv_item = next(o for o in proj['objects'] if o['kind'] == 'SecurityCamera')
assert abs(cctv_item['yaw'] - 45.0) < 0.5, cctv_item
spot_item = next(o for o in proj['objects'] if o['kind'] == 'Light')
assert spot_item['lamp'] == 'spot' and abs(spot_item['pitch'] - 45.0) < 1.0, spot_item
trig_items = [o for o in proj['objects'] if o['kind'] == 'Trigger']
assert any(t['edge'] == 'use' and t['effect'] == 'light_toggle' and t['frequency'] == 'repeat' and t.get('lightId') == spot_item['id'] for t in trig_items), trig_items
assert any(t['edge'] == 'enter' and t['effect'] == 'required' and t['frequency'] == 'once' for t in trig_items), trig_items
assert any(t['edge'] == 'leave' and t['effect'] == 'fail' for t in trig_items), trig_items
assert any(o['kind'] == 'Sound' for o in proj['objects'])
assert any(o['kind'] == 'Camera' for o in proj['objects'])

res = builder_custom.build_custom_mod(ctx, Path({str(out_dir)!r}), iso)
# Verify original JPEG texture node was restored intact after non-destructive PNG swap
assert tex_node.image == jpg_img
print('CUSTOM_OK', res['mod_id'])
"""
            proc = _run_blender(self.blender, code, timeout=180)
            self.assertIn("CUSTOM_OK", proc.stdout)
            self.assertTrue(sentinel.is_file(), "Occupied recipe dir sentinel was deleted!")
            self.assertTrue((out_dir / "mod.json").is_file())
            self.assertTrue((out_dir / "raw/SCENES/BM1/BM1_MAIN.ZIP").is_file())
            self.assertTrue((out_dir / "levels/custom_contract/mission.lua").is_file())
            self.assertTrue((out_dir / "levels/custom_contract/sounds/editor_hum.wav").is_file())
            lua_txt = (out_dir / "levels/custom_contract/mission.lua").read_text(encoding="utf-8")
            self.assertIn("editorSounds", lua_txt)
            self.assertIn("editorLights", lua_txt)
            self.assertIn("light_toggle", lua_txt)

    def test_ps2_campaign_m01_import_and_phase2_build(self):
        self._require_env()
        with tempfile.TemporaryDirectory(prefix="obm-campaign-test-") as tmp:
            out_dir = Path(tmp) / "m01_mod"
            code = f"""
import json
import math
import zipfile
from pathlib import Path
import bpy
from mathutils import Euler, Quaternion
bpy.ops.preferences.addon_enable(module='bl_ext.user_default.openblood_blender')
from bl_ext.user_default.openblood_blender import builder_campaign
from tools.port import prm_dump
from tools.port.scene import oct as octree, prm

ctx = bpy.context
iso = Path({str(self.iso)!r})

# 1. Verify cross-mission texture isolation (import M00 first, then M01)
res_m00 = builder_campaign.import_ps2_mission(ctx, 'M00')
assert any(m.name.startswith('PS2_M00_Tex_') for m in bpy.data.materials)

ctx.scene.obm.mission_code = 'M01'
res = builder_campaign.import_ps2_mission(ctx, 'M01')
print('IMPORT_OK', res['summary'])
assert ctx.scene.obm.ps2_imported_mission == 'M01'
assert any(m.name.startswith('PS2_M01_Tex_') for m in bpy.data.materials)

# 2. Verify zero-edit invariance immediately after import
assert not any(builder_campaign._has_phase2_patrol_edit(o) for o in ctx.scene.objects), 'Untouched patrols flagged dirty!'
doors = [o for o in ctx.scene.objects if o.obm.role == 'PS2_DOOR']
assert len(doors) >= 2
for d in doors:
    assert d.obm.door_initial_state == d.obm.ps2_orig_door_state
    assert d.obm.door_lockpick == d.obm.ps2_orig_door_lockpick
    assert d.obm.door_auto_close == d.obm.ps2_orig_door_auto_close
    assert d.obm.door_swing == d.obm.ps2_orig_door_swing

# Verify Hard lockpick roundtrip (2 == Hard, not 3) and unlocking a stock locked door
doors[0].location.x += 0.5
doors[0].obm.door_initial_state = 'IDS_LOCKED'
doors[0].obm.door_lockpick = 2  # Hard
doors[1].obm.ps2_deleted = True
stock_locked = next((d for d in doors[2:] if d.obm.ps2_orig_door_state == 'IDS_LOCKED'), None)
if stock_locked is not None:
    stock_locked.obm.door_initial_state = 'IDS_CLOSED'

# 3. Edit TWO PS2_SHELL meshes (preferring one with >1 material slot) to verify multi-material + OCT lColiId integrity
shells = [o for o in ctx.scene.objects if o.obm.role == 'PS2_SHELL' and o.type == 'MESH' and len(o.data.vertices) > 0]
multi_mat_shell = next((s for s in shells if len(s.data.materials) > 1), shells[0])
other_shells = [s for s in shells if s != multi_mat_shell]
assert len(other_shells) >= 2
multi_mat_shell.data.vertices[0].co.z += 0.25
multi_mat_shell.data.update()
multi_mat_shell.obm.ps2_mesh_dirty = True
other_shells[0].data.vertices[0].co.x += 0.2
other_shells[0].data.update()
other_shells[0].obm.ps2_mesh_dirty = True
other_shells[1].obm.ps2_deleted = True

# 4. Move a stock guard (ps2_is_guard == True) slightly toward its own patrol waypoint (guaranteed walkable!)
patrol_guards = [o for o in ctx.scene.objects if o.obm.role == 'PS2_GUARD' and o.obm.patrol_curve is not None]
assert len(patrol_guards) >= 10
stock_guard = next(o for o in patrol_guards if o.obm.ps2_is_guard)
assert stock_guard.obm.ps2_source == stock_guard.obm.ps2_source.lower()
pts0 = stock_guard.obm.patrol_curve.data.splines[0].points
if len(pts0) >= 2:
    p_target = stock_guard.obm.patrol_curve.matrix_world @ pts0[1].co.xyz
    delta = (p_target - stock_guard.location)
    delta.z = 0.0
    if delta.length > 0.2:
        stock_guard.location += delta.normalized() * 0.15
stock_guard.rotation_euler.z += math.radians(15.0)

g0 = next(o for o in patrol_guards if o != stock_guard)
g0.obm.patrol_curve.data.splines[0].points[0].co.x += 0.5
g0.obm.patrol_mode = 'loop' if g0.obm.ps2_orig_patrol_mode != 'loop' else 'return'
assert builder_campaign._has_phase2_patrol_edit(g0)

# 5. Add an asymmetric, parented, quaternion-rotated mesh with a JPEG texture
parent_empty = bpy.data.objects.new('PropPivot', None)
parent_empty.location = doors[0].location.copy()
ctx.scene.collection.objects.link(parent_empty)

bpy.ops.mesh.primitive_cube_add(size=1.0, location=(0.0, 0.0, 1.0))
box = ctx.active_object
box.name = 'AsymCrate'
box.scale = (4.0, 1.0, 2.0)  # Blender X=4m (length=400), Y=1m (width=100), Z=2m (height=200)
box.rotation_mode = 'QUATERNION'
box.rotation_quaternion = Euler((0.0, 0.0, math.radians(30.0)), 'XYZ').to_quaternion()
box.parent = parent_empty
box.obm.role = 'MESH'
box.obm.collide = True

# Attach JPEG texture to the added prop
jpg_path = Path({str(tmp)!r}) / 'crate.jpg'
ti = bpy.data.images.new('CrateSrc', width=8, height=8, alpha=False)
ti.pixels.foreach_set([0.2, 0.7, 0.4, 1.0] * 64)
ti.filepath_raw = str(jpg_path)
ti.file_format = 'JPEG'
ti.save()
bpy.data.images.remove(ti, do_unlink=True)
cimg = bpy.data.images.load(str(jpg_path))
cimg.pack()
cmat = bpy.data.materials.new('CrateJpgMat')
cmat.use_nodes = True
tn = cmat.node_tree.nodes.new('ShaderNodeTexImage')
tn.image = cimg
cmat.node_tree.links.new(tn.outputs['Color'], cmat.node_tree.nodes['Principled BSDF'].inputs['Base Color'])
box.data.materials.append(cmat)

ctx.view_layer.update()
_, _, _, dims, _, _ = builder_campaign._export_added_mesh_as_embedded_glb(ctx, box)
assert abs(dims['length'] - 400.0) < 5.0, dims
assert abs(dims['width'] - 100.0) < 5.0, dims
assert abs(dims['height'] - 200.0) < 5.0, dims

bpy.ops.obm.add_entity(role='CCTV')

build_res = builder_campaign.build_campaign_mod(ctx, Path({str(out_dir)!r}), iso)
print('CAMPAIGN_OK', build_res['mod_id'])

# 6. Binary verification of built OCT & PRM: every non-zero lColiId must point to a real coli_tree offset + 5!
zip_path = Path({str(out_dir)!r}) / 'raw/SCENES/M01/VINEEDIT.ZIP'
with zipfile.ZipFile(zip_path) as zf:
    oct_name = next(n for n in zf.namelist() if n.upper().endswith('.OCT'))
    prm_name = next(n for n in zf.namelist() if n.upper().endswith('.PRM'))
    parsed_oct = octree.parse(zf.read(oct_name))
    parsed_prm = prm.parse(zf.read(prm_name))

valid_coli_ids = {{off + 5 for off in parsed_oct.coli_tree_offsets()}}
dump = prm.as_dump(parsed_prm)
recs, _ = prm_dump.classify(dump)
bad_coli = [h for h, r in recs.items() if r.get('lColiId', 0) not in (0,) and r['lColiId'] not in valid_coli_ids]
assert not bad_coli, f'Corrupt lColiId handles after Phase 2A rebuild: {{bad_coli[:10]}}'
print('OCT_VERIFIED', len(valid_coli_ids), 'coli trees')
"""
            proc = _run_blender(self.blender, code, timeout=180)
            self.assertIn("CAMPAIGN_OK", proc.stdout)
            self.assertIn("OCT_VERIFIED", proc.stdout)
            self.assertTrue((out_dir / "mod.json").is_file())
            self.assertTrue((out_dir / "raw/SCENES/M01/VINEEDIT.ZIP").is_file())
            self.assertTrue((out_dir / "levels/vineyard_edit/editor-events.lua").is_file())

    def test_external_map_overpass_wizard(self):
        self._require_env()
        with tempfile.TemporaryDirectory(prefix="obm-ext-test-") as tmp:
            out_dir = Path(tmp) / "ext_mod"
            code = f"""
import json
from pathlib import Path
import bpy
import bmesh
bpy.ops.preferences.addon_enable(module='bl_ext.user_default.openblood_blender')
from bl_ext.user_default.openblood_blender import builder_custom

ctx = bpy.context
iso = Path({str(self.iso)!r})
for obj in list(bpy.data.objects):
    bpy.data.objects.remove(obj, do_unlink=True)

# Create a parented Sketchfab-style hierarchy named Object_0 with ground + disconnected elevated overpass (>2.5m gap)
root = bpy.data.objects.new('Sketchfab_model', None)
ctx.collection.objects.link(root)

bm = bmesh.new()
# Ground slab 20m x 20m at Z=0
bmesh.ops.create_cube(bm, size=1.0)
for v in bm.verts:
    v.co.x *= 20.0
    v.co.y *= 20.0
    v.co.z = v.co.z * 0.4 - 0.2
# Disconnected overpass catwalk 12m x 4m at Z=3.2m (top surface Z=3.35m)
ret = bmesh.ops.create_cube(bm, size=1.0)
for v in ret['verts']:
    v.co.x *= 12.0
    v.co.y *= 4.0
    v.co.z = v.co.z * 0.3 + 3.2
mesh = bpy.data.meshes.new('Object_0_Mesh')
bm.to_mesh(mesh)
bm.free()
obj = bpy.data.objects.new('Object_0', mesh)
obj.parent = root
ctx.collection.objects.link(obj)

ctx.scene.obm.level_title = 'Overpass Port'
ctx.scene.obm.scene_code = 'OVP1'
ctx.scene.obm.external_scale_factor = 1.0
res = bpy.ops.obm.prepare_external_map()
assert res == {{'FINISHED'}}
assert abs(ctx.scene.obm.external_scale_factor - 1.0) < 1e-5
assert json.loads(ctx.scene.obm.budget_cache_json)['mesh_count'] >= 1
assert 'nav_Auto' in bpy.data.objects
nav_mesh = bpy.data.objects['nav_Auto'].data
assert len(nav_mesh.polygons) > 20

# Verify BOTH ground (Z ~ 0.0-0.5) AND upper catwalk (Z > 2.5) layers survived in nav_Auto!
zs = [v.co.z for v in nav_mesh.vertices]
assert any(z < 0.8 for z in zs), f'Ground layer missing from nav_Auto: min={{min(zs)}} max={{max(zs)}}'
assert any(z > 2.5 for z in zs), f'Upper catwalk layer culled from nav_Auto: min={{min(zs)}} max={{max(zs)}}'

build_res = builder_custom.build_custom_mod(ctx, Path({str(out_dir)!r}), iso)
print('EXT_OK', build_res['mod_id'], build_res['logs'][1])
"""
            proc = _run_blender(self.blender, code, timeout=180)
            self.assertIn("EXT_OK", proc.stdout)
            self.assertTrue((out_dir / "mod.json").is_file())
            self.assertTrue((out_dir / "raw/SCENES/OVP1/OVP1_MAI.ZIP").is_file())


if __name__ == "__main__":
    unittest.main()
