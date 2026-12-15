"""One-click Blender creation and editing operators for Open Blood Money levels."""

from __future__ import annotations

import json
import math
import bpy
import bmesh
from bpy.props import EnumProperty, FloatProperty, IntProperty, StringProperty
from mathutils import Vector

from . import coords, props


def ensure_object_mode(context):
    """Switch active object to OBJECT mode if needed; returns previous mode or None."""
    active = context.view_layer.objects.active if context and context.view_layer else None
    if active is not None and active.mode != "OBJECT":
        prev = active.mode
        try:
            bpy.ops.object.mode_set(mode="OBJECT")
        except RuntimeError:
            pass
        return prev
    return None


def select_only(context, obj):
    """Safely deselect all and select/activate a single object in the active view layer."""
    ensure_object_mode(context)
    for o in list(context.selected_objects):
        try:
            o.select_set(False)
        except RuntimeError:
            pass
    if obj is not None and obj.name in context.view_layer.objects:
        obj.select_set(True)
        context.view_layer.objects.active = obj


def clear_active_scene(context):
    """Remove only objects and child collections belonging to the active scene (preserving other scenes)."""
    ensure_object_mode(context)
    scene = context.scene
    root = scene.collection

    # Gather all sub-collections exclusively under this scene's root
    def _collect_subcols(col, out):
        for child in list(col.children):
            _collect_subcols(child, out)
            out.append(child)

    subcols = []
    _collect_subcols(root, subcols)

    # Unlink/remove objects linked to this scene
    scene_objs = list(scene.objects)
    for obj in scene_objs:
        for c in list(obj.users_collection):
            if c == root or c in subcols:
                c.objects.unlink(obj)
        if obj.users == 0:
            bpy.data.objects.remove(obj)

    # Unlink child collections from this scene's root and remove if unused elsewhere
    for child in list(root.children):
        root.children.unlink(child)
    for col in subcols:
        for child in list(col.children):
            col.children.unlink(child)
        if col.users == 0:
            bpy.data.collections.remove(col)

    try:
        bpy.data.orphans_purge(do_local_ids=True, do_linked_ids=False, do_recursive=True)
    except Exception:
        pass


def ensure_collection(name: str, parent=None):
    scene_root = bpy.context.scene.collection
    parent = parent or scene_root
    # Prefer an existing child collection already under parent (scene-scoped!)
    col = parent.children.get(name)
    if col is None:
        # Check if a matching collection already exists somewhere in the active scene
        def _find_in_tree(root_col):
            for ch in root_col.children:
                if ch.name == name:
                    return ch
                found = _find_in_tree(ch)
                if found is not None:
                    return found
            return None
        col = _find_in_tree(scene_root)
    if col is None:
        col = bpy.data.collections.new(name)
        parent.children.link(col)
    elif col.name not in parent.children and col != parent:
        try:
            parent.children.link(col)
        except RuntimeError:
            pass
    return col


def link_exclusively(obj, col):
    for existing in list(obj.users_collection):
        existing.objects.unlink(obj)
    col.objects.link(obj)


def get_or_make_material(name: str, rgba: tuple[float, float, float, float]):
    mat = bpy.data.materials.get(name)
    if mat is None:
        mat = bpy.data.materials.new(name=name)
        mat.use_nodes = True
        bsdf = mat.node_tree.nodes.get("Principled BSDF")
        if bsdf is not None:
            bsdf.inputs["Base Color"].default_value = rgba
            bsdf.inputs["Roughness"].default_value = 0.75
        mat.diffuse_color = rgba
    return mat


def _make_box_mesh(name: str, sx: float, sy: float, sz: float, origin_bottom: bool = True):
    mesh = bpy.data.meshes.new(name)
    bm = bmesh.new()
    bmesh.ops.create_cube(bm, size=1.0)
    for v in bm.verts:
        v.co.x *= sx
        v.co.y *= sy
        v.co.z = (v.co.z + 0.5) * sz if origin_bottom else v.co.z * sz
    bm.to_mesh(mesh)
    bm.free()
    mesh.update()
    return mesh


def _make_actor_proxy_mesh(name: str, height: float = 1.80, radius: float = 0.28):
    """Stylized 180 cm figure + forward (+Y) arrow so facing direction is unmistakable."""
    mesh = bpy.data.meshes.new(name)
    bm = bmesh.new()
    # Body cylinder
    ret = bmesh.ops.create_cone(
        bm,
        cap_ends=True,
        cap_tris=False,
        segments=12,
        radius1=radius,
        radius2=radius * 0.85,
        depth=height * 0.78,
    )
    for v in ret["verts"]:
        v.co.z += height * 0.39
    # Head
    ret_h = bmesh.ops.create_uvsphere(bm, u_segments=10, v_segments=8, radius=0.14)
    for v in ret_h["verts"]:
        v.co.z += height - 0.16
    # Forward nose/arrow along local +Y
    ret_a = bmesh.ops.create_cone(
        bm, cap_ends=True, cap_tris=False, segments=4, radius1=0.14, radius2=0.0, depth=0.45
    )
    for v in ret_a["verts"]:
        # Rotate +Z cone to point along +Y
        x, y, z = v.co.x, v.co.y, v.co.z
        v.co = Vector((x, z + radius + 0.22, y + height * 0.55))
    bm.to_mesh(mesh)
    bm.free()
    mesh.update()
    return mesh


def _make_room_shell(
    name: str,
    width: float,
    length: float,
    height: float,
    center: Vector,
    outdoor: bool = False,
    open_sides: set[str] | None = None,
):
    """Build parametric floor, walls (inward-facing), optional ceiling, room volume, and navmesh."""
    open_sides = open_sides or set()
    geo_col = ensure_collection("Geometry")
    room_col = ensure_collection("Rooms")
    nav_col = ensure_collection("Navmesh")

    hx, hy = width * 0.5, length * 0.5
    thick = 0.25

    # Floor + Walls + Ceiling as a clean solid mesh
    bm = bmesh.new()

    def add_box(cx, cy, cz, sx, sy, sz):
        ret = bmesh.ops.create_cube(bm, size=1.0)
        for v in ret["verts"]:
            v.co.x = v.co.x * sx + cx
            v.co.y = v.co.y * sy + cy
            v.co.z = v.co.z * sz + cz

    # Floor slab
    add_box(0.0, 0.0, -0.15, width + thick * 2, length + thick * 2, 0.30)
    # Walls (or low parapets if outdoor)
    wh = 1.15 if outdoor else height
    if "north" not in open_sides:
        add_box(0.0, hy + thick * 0.5, wh * 0.5, width + thick * 2, thick, wh)
    if "south" not in open_sides:
        add_box(0.0, -hy - thick * 0.5, wh * 0.5, width + thick * 2, thick, wh)
    if "east" not in open_sides:
        add_box(hx + thick * 0.5, 0.0, wh * 0.5, thick, length, wh)
    if "west" not in open_sides:
        add_box(-hx - thick * 0.5, 0.0, wh * 0.5, thick, length, wh)
    if not outdoor:
        add_box(0.0, 0.0, height + 0.15, width + thick * 2, length + thick * 2, 0.30)

    # Generate simple box UVs so textures/materials render properly in Glacier
    uv_layer = bm.loops.layers.uv.new("UVMap")
    for face in bm.faces:
        n = face.normal
        ax, ay, az = abs(n.x), abs(n.y), abs(n.z)
        for loop in face.loops:
            p = loop.vert.co
            if az >= ax and az >= ay:
                loop[uv_layer].uv = (p.x * 0.5, p.y * 0.5)
            elif ax >= ay:
                loop[uv_layer].uv = (p.y * 0.5, p.z * 0.5)
            else:
                loop[uv_layer].uv = (p.x * 0.5, p.z * 0.5)

    shell_mesh = bpy.data.meshes.new(f"{name}_Shell")
    bm.to_mesh(shell_mesh)
    bm.free()
    shell_mesh.materials.append(get_or_make_material("OBM_Concrete", (0.62, 0.60, 0.56, 1.0)))
    shell_obj = bpy.data.objects.new(f"{name}_Geometry", shell_mesh)
    shell_obj.location = center
    shell_obj.obm.role = "MESH"
    shell_obj.obm.collide = True
    link_exclusively(shell_obj, geo_col)

    # Room bounding volume (wireframe box)
    vol_h = max(height, 8.0) if outdoor else height
    vol_mesh = _make_box_mesh(f"room_{name}_Mesh", width + 0.6, length + 0.6, vol_h + 0.6, origin_bottom=True)
    vol_obj = bpy.data.objects.new(f"room_{name}", vol_mesh)
    vol_obj.location = Vector((center.x, center.y, center.z - 0.3))
    vol_obj.display_type = "WIRE"
    vol_obj.obm.role = "ROOM"
    vol_obj.obm.room_outdoor = outdoor
    link_exclusively(vol_obj, room_col)

    # Walkable navmesh quad inset by 35 cm from walls
    inset = 0.35
    nw = max(0.8, width - inset * 2)
    nl = max(0.8, length - inset * 2)
    nav_bm = bmesh.new()
    v0 = nav_bm.verts.new((-nw * 0.5, -nl * 0.5, 0.02))
    v1 = nav_bm.verts.new((nw * 0.5, -nl * 0.5, 0.02))
    v2 = nav_bm.verts.new((nw * 0.5, nl * 0.5, 0.02))
    v3 = nav_bm.verts.new((-nw * 0.5, nl * 0.5, 0.02))
    nav_bm.faces.new((v0, v1, v2, v3))
    nav_mesh = bpy.data.meshes.new(f"nav_{name}_Mesh")
    nav_bm.to_mesh(nav_mesh)
    nav_bm.free()
    nav_mesh.materials.append(get_or_make_material("OBM_Navmesh", (0.15, 0.78, 0.45, 0.45)))
    nav_obj = bpy.data.objects.new(f"nav_{name}", nav_mesh)
    nav_obj.location = center
    nav_obj.obm.role = "NAV"
    link_exclusively(nav_obj, nav_col)

    return shell_obj, vol_obj, nav_obj


def spawn_entity(role: str, name: str, loc: Vector, yaw_deg: float = 180.0):
    """Spawn a typed Open Blood Money marker/entity in Blender with a clear visual representation."""
    col_map = {
        "START": "Actors",
        "EXIT": "Logic",
        "TARGET": "Actors",
        "GUARD": "Actors",
        "WORKER": "Actors",
        "PICKUP": "Pickups",
        "DISGUISE": "Stealth",
        "CCTV": "Stealth",
        "CONTAINER": "Stealth",
        "CLIMBABLE": "Stealth",
        "DEVICE": "Stealth",
        "ACCIDENT": "Stealth",
        "ELEVATOR": "Stealth",
        "TRIGGER": "Logic",
        "LIGHT": "Lights",
        "SOUND": "Logic",
        "CAMERA": "Logic",
    }
    col = ensure_collection(col_map.get(role, "Logic"))

    if role == "LIGHT":
        ldata = bpy.data.lights.new(name=name, type="POINT")
        ldata.energy = 120.0
        ldata.color = (1.0, 0.96, 0.88)
        obj = bpy.data.objects.new(name, ldata)
        obj.location = loc
        obj.obm.role = "LIGHT"
        link_exclusively(obj, col)
        return obj

    if role == "CAMERA":
        cdata = bpy.data.cameras.new(name=name)
        obj = bpy.data.objects.new(name, cdata)
        obj.location = loc + Vector((0.0, 0.0, 1.65))
        obj.rotation_euler = (math.radians(85.0), 0.0, coords.marker_blender_rz_from_glacier_yaw(yaw_deg))
        obj.obm.role = "CAMERA"
        link_exclusively(obj, col)
        return obj

    color_map = {
        "START": (0.12, 0.82, 0.35, 1.0),
        "EXIT": (0.68, 0.25, 0.92, 1.0),
        "TARGET": (0.92, 0.18, 0.18, 1.0),
        "GUARD": (0.95, 0.62, 0.14, 1.0),
        "WORKER": (0.28, 0.65, 0.95, 1.0),
        "PICKUP": (0.95, 0.88, 0.18, 1.0),
        "DISGUISE": (0.20, 0.76, 0.85, 1.0),
        "CCTV": (0.95, 0.22, 0.55, 1.0),
        "CONTAINER": (0.48, 0.34, 0.22, 1.0),
        "CLIMBABLE": (0.85, 0.85, 0.22, 1.0),
        "DEVICE": (0.25, 0.88, 0.72, 1.0),
        "ACCIDENT": (0.95, 0.38, 0.12, 1.0),
        "ELEVATOR": (0.55, 0.62, 0.72, 1.0),
        "TRIGGER": (0.18, 0.85, 0.95, 0.35),
        "SOUND": (0.78, 0.45, 0.95, 1.0),
    }

    if role in ("START", "TARGET", "GUARD", "WORKER"):
        mesh = _make_actor_proxy_mesh(f"{name}_Mesh")
    elif role == "EXIT":
        mesh = _make_box_mesh(f"{name}_Mesh", 1.1, 1.1, 2.2)
    elif role == "PICKUP":
        mesh = _make_box_mesh(f"{name}_Mesh", 0.42, 0.26, 0.16)
    elif role == "DISGUISE":
        mesh = _make_box_mesh(f"{name}_Mesh", 0.55, 0.40, 0.18)
    elif role == "CCTV":
        mesh = _make_box_mesh(f"{name}_Mesh", 0.24, 0.42, 0.20, origin_bottom=False)
    elif role == "CONTAINER":
        mesh = _make_box_mesh(f"{name}_Mesh", 1.80, 0.95, 1.05)
    elif role == "CLIMBABLE":
        mesh = _make_box_mesh(f"{name}_Mesh", 0.65, 0.14, 3.40)
    elif role == "DEVICE":
        mesh = _make_box_mesh(f"{name}_Mesh", 0.55, 0.35, 0.75)
    elif role == "ACCIDENT":
        mesh = _make_box_mesh(f"{name}_Mesh", 0.90, 0.90, 0.30)
    elif role == "ELEVATOR":
        mesh = _make_box_mesh(f"{name}_Mesh", 2.10, 2.10, 2.60)
    elif role == "TRIGGER":
        mesh = _make_box_mesh(f"{name}_Mesh", 2.0, 2.0, 2.2)
    else:
        mesh = _make_box_mesh(f"{name}_Mesh", 0.5, 0.5, 0.5)

    mesh.materials.append(get_or_make_material(f"OBM_Mat_{role}", color_map.get(role, (0.8, 0.8, 0.8, 1.0))))
    obj = bpy.data.objects.new(name, mesh)
    obj.location = loc
    obj.rotation_euler = (0.0, 0.0, coords.marker_blender_rz_from_glacier_yaw(yaw_deg))
    obj.obm.role = role
    if role in ("TRIGGER", "EXIT"):
        obj.display_type = "WIRE"
    if role == "TARGET":
        obj.obm.actor_role = "target"
        obj.obm.actor_template = "target_don"
    elif role == "GUARD":
        obj.obm.actor_role = "guard"
        obj.obm.actor_template = "guard_rifle"
    elif role == "WORKER":
        obj.obm.actor_role = "civilian"
        obj.obm.actor_template = "worker"
    elif role == "PICKUP":
        if not obj.obm.pickup_custom_template:
            obj.obm.pickup_custom_template = obj.obm.pickup_template or "Item_Coin_01"
    elif role == "DISGUISE":
        if not obj.obm.disguise_custom_outfit:
            obj.obm.disguise_custom_outfit = obj.obm.disguise_outfit or "Clothbundles!HMAS_ChileanGuard_01"
    link_exclusively(obj, col)
    return obj


def create_patrol_curve_for_actor(actor_obj, points: list[Vector] | None = None):
    """Create a Blender Poly Curve linked as an actor's patrol spline."""
    patrol_col = ensure_collection("Patrols")
    cdata = bpy.data.curves.new(name=f"Patrol_{actor_obj.name}", type="CURVE")
    cdata.dimensions = "3D"
    cdata.bevel_depth = 0.035
    spline = cdata.splines.new("POLY")
    if not points:
        p0 = actor_obj.location.copy()
        fwd = Vector(coords.blender_forward_from_yaw(coords.marker_yaw_from_object(actor_obj)))
        points = [p0, p0 + fwd * 3.0, p0 + fwd * 3.0 + Vector((-fwd.y, fwd.x, 0.0)) * 2.5]
    spline.points.add(len(points) - 1)
    for i, pt in enumerate(points):
        spline.points[i].co = (pt.x, pt.y, pt.z + 0.08, 1.0)
    cobj = bpy.data.objects.new(f"Patrol_{actor_obj.name}", cdata)
    cobj.data.materials.append(get_or_make_material("OBM_Patrol", (1.0, 0.78, 0.12, 1.0)))
    link_exclusively(cobj, patrol_col)
    actor_obj.obm.patrol_curve = cobj
    return cobj


class OBM_OT_new_empty_level(bpy.types.Operator):
    bl_idname = "obm.new_empty_level"
    bl_label = "New Blood Money Level"
    bl_description = "Create a ready-to-play custom Blood Money level (room, navmesh, lighting, 47, guard, target, exit)"
    bl_options = {"REGISTER", "UNDO"}

    room_width: FloatProperty(name="Width (m)", default=12.0, min=4.0, max=60.0)
    room_length: FloatProperty(name="Length (m)", default=12.0, min=4.0, max=60.0)
    room_height: FloatProperty(name="Height (m)", default=3.6, min=2.4, max=16.0)

    def invoke(self, context, event):
        if len(context.scene.objects) > 0:
            return context.window_manager.invoke_confirm(self, event)
        return self.execute(context)

    def execute(self, context):
        clear_active_scene(context)

        scene = context.scene
        scene.obm.mode = "CUSTOM"
        scene.obm.level_title = "Custom Contract"
        scene.obm.scene_code = "BM1"
        scene.obm.ps2_imported_mission = ""
        scene.obm.budget_cache_json = ""
        scene.obm.diagnostics_json = "[]"

        _make_room_shell("MainHall", self.room_width, self.room_length, self.room_height, Vector((0.0, 0.0, 0.0)))

        # Lights: warm overhead point
        l1 = spawn_entity("LIGHT", "Light_Hall", Vector((0.0, 0.0, self.room_height - 0.5)))
        l1.data.energy = 160.0
        l1.obm.light_range = 16.0

        # Actors & markers
        spawn_entity("START", "Start_47", Vector((0.0, -4.0, 0.0)), yaw_deg=180.0)
        target = spawn_entity("TARGET", "Target_01", Vector((3.2, 3.2, 0.0)), yaw_deg=0.0)
        target.obm.objective_title = "Eliminate the Target"
        target.obm.objective_detail = "Eliminate Target 01 inside the main hall."
        guard = spawn_entity("GUARD", "Guard_01", Vector((-3.2, 1.5, 0.0)), yaw_deg=90.0)
        create_patrol_curve_for_actor(
            guard,
            [Vector((-3.2, 1.5, 0.0)), Vector((0.0, 1.5, 0.0)), Vector((0.0, -1.5, 0.0))],
        )
        ex = spawn_entity("EXIT", "Exit_Main", Vector((-4.2, -4.2, 0.0)), yaw_deg=180.0)
        ex.obm.objective_title = "Escape"
        ex.obm.objective_detail = "Reach the marked exit to complete the contract."

        scene.obm.last_status = "Created starter level (1 room, 47, 1 target, 1 patrolling guard, 1 exit)"
        self.report({"INFO"}, scene.obm.last_status)
        return {"FINISHED"}


class OBM_OT_add_room(bpy.types.Operator):
    bl_idname = "obm.add_room"
    bl_label = "Add Room"
    bl_description = "Add a new room (walls, floor, ceiling, room volume, and walkable navmesh) at the 3D cursor"
    bl_options = {"REGISTER", "UNDO"}

    room_name: StringProperty(name="Name", default="Room")
    width: FloatProperty(name="Width (m)", default=8.0, min=3.0, max=60.0)
    length: FloatProperty(name="Length (m)", default=8.0, min=3.0, max=60.0)
    height: FloatProperty(name="Height (m)", default=3.4, min=2.4, max=16.0)
    outdoor: bpy.props.BoolProperty(name="Outdoor Courtyard", default=False)

    def execute(self, context):
        idx = sum(1 for o in context.scene.objects if o.obm.role == "ROOM") + 1
        name = f"{self.room_name}_{idx:02d}"
        loc = context.scene.cursor.location.copy()
        rooms = [o for o in context.scene.objects if o.obm.role == "ROOM" and o.visible_get()]
        overlaps = any(
            abs(loc.z - (r.location.z + 0.3)) < 1.2
            and abs(loc.x - r.location.x) < (r.dimensions.x + self.width) * 0.45
            and abs(loc.y - r.location.y) < (r.dimensions.y + self.length) * 0.45
            for r in rooms
        )
        if overlaps:
            max_x = max(r.location.x + r.dimensions.x * 0.5 for r in rooms)
            loc.x = max_x + self.width * 0.5 + 0.5
        shell, vol, _ = _make_room_shell(name, self.width, self.length, self.height, loc, outdoor=self.outdoor)
        select_only(context, vol)
        self.report({"INFO"}, f"Added room {name}")
        return {"FINISHED"}


class OBM_OT_stack_story(bpy.types.Operator):
    bl_idname = "obm.stack_story"
    bl_label = "Stack Room Above"
    bl_description = "Stack an upper-story room directly above the selected ROOM and connect it with a climbable ladder"
    bl_options = {"REGISTER", "UNDO"}

    def execute(self, context):
        active = context.active_object
        if active is None or active.obm.role != "ROOM":
            self.report({"ERROR"}, "Select a ROOM volume first.")
            return {"CANCELLED"}
        dims = active.dimensions
        width = max(3.0, dims.x - 0.6)
        length = max(3.0, dims.y - 0.6)
        height = max(2.8, dims.z - 0.6)
        base_z = active.location.z + 0.3
        upper_center = Vector((active.location.x, active.location.y, base_z + height + 0.3))
        idx = sum(1 for o in context.scene.objects if o.obm.role == "ROOM") + 1
        name = f"Upper_{idx:02d}"
        _, vol, _ = _make_room_shell(name, width, length, height, upper_center)
        ladder_loc = Vector((active.location.x + width * 0.35, active.location.y, base_z))
        lad = spawn_entity("CLIMBABLE", f"Ladder_{idx:02d}", ladder_loc, yaw_deg=180.0)
        lad.obm.climb_type = "Ladder"
        lad.obm.climb_height = height + 0.3
        select_only(context, vol)
        self.report({"INFO"}, f"Stacked {name} above {active.name} with ladder")
        return {"FINISHED"}


class OBM_OT_add_stairs(bpy.types.Operator):
    bl_idname = "obm.add_stairs"
    bl_label = "Add Walkable Ramp / Stairs"
    bl_description = "Add a sloped walkable stair/ramp mesh + matching navmesh slope at the 3D cursor"
    bl_options = {"REGISTER", "UNDO"}

    width: FloatProperty(name="Width (m)", default=2.0, min=1.0, max=10.0)
    run: FloatProperty(name="Run (m)", default=4.5, min=1.5, max=20.0)
    rise: FloatProperty(name="Rise (m)", default=3.4, min=0.5, max=12.0)

    def execute(self, context):
        geo_col = ensure_collection("Geometry")
        nav_col = ensure_collection("Navmesh")
        idx = sum(1 for o in context.scene.objects if o.name.startswith("Stairs_")) + 1
        loc = context.scene.cursor.location.copy()
        rooms = [o for o in context.scene.objects if o.obm.role == "ROOM" and o.visible_get()]
        overlaps = any(
            abs(loc.z - (r.location.z + 0.3)) < 1.2
            and abs(loc.x - r.location.x) < (r.dimensions.x + self.width) * 0.5
            and abs((loc.y + self.run * 0.5) - r.location.y) < (r.dimensions.y + self.run) * 0.5
            for r in rooms
        )
        if overlaps:
            max_x = max(r.location.x + r.dimensions.x * 0.5 for r in rooms)
            loc.x = max_x + self.width * 0.5 + 1.0

        # Wedge mesh (ramp solid)
        bm = bmesh.new()
        w = self.width * 0.5
        v0 = bm.verts.new((-w, 0.0, 0.0))
        v1 = bm.verts.new((w, 0.0, 0.0))
        v2 = bm.verts.new((w, self.run, self.rise))
        v3 = bm.verts.new((-w, self.run, self.rise))
        v4 = bm.verts.new((w, self.run, 0.0))
        v5 = bm.verts.new((-w, self.run, 0.0))
        bm.faces.new((v0, v1, v2, v3))  # top slope
        bm.faces.new((v3, v2, v4, v5))  # back
        bm.faces.new((v0, v5, v4, v1))  # bottom
        bm.faces.new((v1, v4, v2))      # right
        bm.faces.new((v0, v3, v5))      # left
        bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
        uv_layer = bm.loops.layers.uv.new("UVMap")
        for f in bm.faces:
            for lp in f.loops:
                lp[uv_layer].uv = (lp.vert.co.x * 0.5, lp.vert.co.y * 0.5)
        mesh = bpy.data.meshes.new(f"Stairs_{idx:02d}_Mesh")
        bm.to_mesh(mesh)
        bm.free()
        mesh.materials.append(get_or_make_material("OBM_Stairs", (0.52, 0.50, 0.48, 1.0)))
        obj = bpy.data.objects.new(f"Stairs_{idx:02d}", mesh)
        obj.location = loc
        obj.obm.role = "MESH"
        obj.obm.collide = True
        link_exclusively(obj, geo_col)

        # Matching navmesh quad slightly above the slope
        nbm = bmesh.new()
        nw = max(0.6, w - 0.25)
        nv0 = nbm.verts.new((-nw, 0.0, 0.04))
        nv1 = nbm.verts.new((nw, 0.0, 0.04))
        nv2 = nbm.verts.new((nw, self.run, self.rise + 0.04))
        nv3 = nbm.verts.new((-nw, self.run, self.rise + 0.04))
        nbm.faces.new((nv0, nv1, nv2, nv3))
        nmesh = bpy.data.meshes.new(f"nav_Stairs_{idx:02d}_Mesh")
        nbm.to_mesh(nmesh)
        nbm.free()
        nmesh.materials.append(get_or_make_material("OBM_Navmesh", (0.15, 0.78, 0.45, 0.45)))
        nobj = bpy.data.objects.new(f"nav_Stairs_{idx:02d}", nmesh)
        nobj.location = loc
        nobj.obm.role = "NAV"
        link_exclusively(nobj, nav_col)

        self.report({"INFO"}, f"Added walkable stairs/ramp Stairs_{idx:02d}")
        return {"FINISHED"}


class OBM_OT_add_portal(bpy.types.Operator):
    bl_idname = "obm.add_portal"
    bl_label = "Add Room Portal"
    bl_description = "Add a visibility portal quad linking two ROOM volumes at the 3D cursor"
    bl_options = {"REGISTER", "UNDO"}

    room_a: StringProperty(name="Room A", default="MainHall")
    room_b: StringProperty(name="Room B", default="Room_02")
    width: FloatProperty(name="Width (m)", default=1.4, min=0.8, max=12.0)
    height: FloatProperty(name="Height (m)", default=2.4, min=1.8, max=8.0)

    def execute(self, context):
        col = ensure_collection("Portals")
        bm = bmesh.new()
        w = self.width * 0.5
        v0 = bm.verts.new((-w, 0.0, 0.0))
        v1 = bm.verts.new((w, 0.0, 0.0))
        v2 = bm.verts.new((w, 0.0, self.height))
        v3 = bm.verts.new((-w, 0.0, self.height))
        bm.faces.new((v0, v1, v2, v3))
        mesh = bpy.data.meshes.new(f"portal_{self.room_a}_{self.room_b}_Mesh")
        bm.to_mesh(mesh)
        bm.free()
        mesh.materials.append(get_or_make_material("OBM_Portal", (0.20, 0.85, 0.95, 0.40)))
        obj = bpy.data.objects.new(f"portal_{self.room_a}_{self.room_b}", mesh)
        obj.location = context.scene.cursor.location.copy()
        obj.obm.role = "PORTAL"
        obj.obm.portal_room_a = self.room_a
        obj.obm.portal_room_b = self.room_b
        link_exclusively(obj, col)
        select_only(context, obj)
        self.report({"INFO"}, f"Added portal {obj.name}")
        return {"FINISHED"}


class OBM_OT_add_entity(bpy.types.Operator):
    bl_idname = "obm.add_entity"
    bl_label = "Place Blood Money Object"
    bl_description = "Spawn a Hitman actor, weapon/pickup, stealth sandbox item, trigger, light, sound, or camera at the 3D cursor"
    bl_options = {"REGISTER", "UNDO"}

    role: EnumProperty(name="Role", items=props.ROLE_ITEMS, default="GUARD")

    def execute(self, context):
        loc = context.scene.cursor.location.copy()
        count = sum(1 for o in context.scene.objects if o.obm.role == self.role) + 1
        prefix = self.role.title().replace("_", "")
        name = f"{prefix}_{count:02d}"
        obj = spawn_entity(self.role, name, loc)
        if self.role == "CCTV":
            obj.location.z += 2.6
        elif self.role == "LIGHT":
            obj.location.z += 2.5
        select_only(context, obj)
        self.report({"INFO"}, f"Placed {name} ({self.role})")
        return {"FINISHED"}


class OBM_OT_create_patrol_curve(bpy.types.Operator):
    bl_idname = "obm.create_patrol_curve"
    bl_label = "Create / Edit Patrol Spline"
    bl_description = "Create a Blender Poly Curve patrol route for the selected Guard/Worker/Target (use Tab + E to extend)"
    bl_options = {"REGISTER", "UNDO"}

    def execute(self, context):
        obj = context.active_object
        if obj is None or obj.obm.role not in ("GUARD", "WORKER", "TARGET", "PS2_GUARD"):
            self.report({"ERROR"}, "Select a Guard, Worker, Target, or PS2 Guard first.")
            return {"CANCELLED"}
        curve = obj.obm.patrol_curve
        if curve is None:
            curve = create_patrol_curve_for_actor(obj)
        select_only(context, curve)
        self.report({"INFO"}, f"Selected patrol spline {curve.name} — press Tab then E to add waypoints")
        return {"FINISHED"}


_NON_FLOOR_SNAP_ROLES = {
    "ROOM", "PORTAL", "NAV", "COL", "START", "EXIT", "GUARD", "WORKER", "TARGET",
    "PICKUP", "DISGUISE", "CCTV", "CONTAINER", "CLIMBABLE", "DEVICE", "ACCIDENT",
    "ELEVATOR", "TRIGGER", "LIGHT", "SOUND", "CAMERA", "PS2_DOOR", "PS2_GUARD",
}


class OBM_OT_snap_patrol_to_floor(bpy.types.Operator):
    bl_idname = "obm.snap_patrol_to_floor"
    bl_label = "Snap Patrol Points to Floor"
    bl_description = "Raycast every waypoint of the active patrol curve down onto walkable geometry"
    bl_options = {"REGISTER", "UNDO"}

    def execute(self, context):
        obj = context.active_object
        if obj is None:
            return {"CANCELLED"}
        curve = obj if obj.type == "CURVE" else obj.obm.patrol_curve
        if curve is None or curve.type != "CURVE":
            self.report({"ERROR"}, "Select a patrol curve or an actor with a patrol curve.")
            return {"CANCELLED"}

        temp_hidden = []
        for o in context.scene.objects:
            if o.type == "MESH" and not o.hide_viewport:
                if o.obm.role in _NON_FLOOR_SNAP_ROLES or o.name == "OBM_Scale_Agent47" or (o.obm.role == "MESH" and not o.obm.collide):
                    o.hide_viewport = True
                    temp_hidden.append(o)
        if temp_hidden:
            context.view_layer.update()

        snapped = 0
        try:
            depsgraph = context.evaluated_depsgraph_get()
            inv = curve.matrix_world.inverted()
            for spline in curve.data.splines:
                if spline.type == "BEZIER":
                    for bp in spline.bezier_points:
                        w = curve.matrix_world @ bp.co
                        origin = w + Vector((0.0, 0.0, 1.5))
                        hit, loc, _, _, hit_obj, _ = context.scene.ray_cast(depsgraph, origin, Vector((0.0, 0.0, -1.0)), distance=25.0)
                        if hit and hit_obj is not None:
                            delta = (inv @ (loc + Vector((0.0, 0.0, 0.08)))) - bp.co
                            bp.co += delta
                            bp.handle_left += delta
                            bp.handle_right += delta
                            snapped += 1
                else:
                    for pt in spline.points:
                        w = curve.matrix_world @ Vector((pt.co.x, pt.co.y, pt.co.z))
                        origin = w + Vector((0.0, 0.0, 1.5))
                        hit, loc, _, _, hit_obj, _ = context.scene.ray_cast(depsgraph, origin, Vector((0.0, 0.0, -1.0)), distance=25.0)
                        if hit and hit_obj is not None:
                            local = inv @ (loc + Vector((0.0, 0.0, 0.08)))
                            pt.co.x, pt.co.y, pt.co.z = local.x, local.y, local.z
                            snapped += 1
        finally:
            for o in temp_hidden:
                o.hide_viewport = False
            if temp_hidden:
                context.view_layer.update()

        self.report({"INFO"}, f"Snapped {snapped} waypoint(s) to floor")
        return {"FINISHED"}


class OBM_OT_set_stop_action(bpy.types.Operator):
    bl_idname = "obm.set_stop_action"
    bl_label = "Set Patrol Stop Action"
    bl_description = "Assign a Wait, Look Around, or Arrive action to a patrol stop on the selected actor"
    bl_options = {"REGISTER", "UNDO"}

    stop_index: IntProperty(name="Stop Index (0=first waypoint)", default=0, min=0, max=63)
    action_type: EnumProperty(
        name="Action",
        items=[
            ("none", "Clear Action", "Remove stop action"),
            ("wait", "Wait", "Pause at waypoint"),
            ("look", "Look Around", "Play look-around animation"),
            ("arrive", "Arrive / Notify", "Reach waypoint accurately"),
        ],
        default="wait",
    )
    seconds: FloatProperty(name="Wait Seconds", default=4.0, min=0.5, max=120.0)
    turns: IntProperty(name="Look Turns", default=2, min=1, max=8)

    def execute(self, context):
        obj = context.active_object
        if obj is None or obj.obm.role not in ("GUARD", "WORKER", "TARGET"):
            self.report({"ERROR"}, "Select a Guard, Worker, or Target.")
            return {"CANCELLED"}
        try:
            actions = json.loads(obj.obm.patrol_stop_actions_json or "{}")
        except Exception:
            actions = {}
        key = str(self.stop_index)
        if self.action_type == "none":
            actions.pop(key, None)
        elif self.action_type == "wait":
            actions[key] = {"type": "wait", "seconds": round(self.seconds, 2)}
        elif self.action_type == "look":
            actions[key] = {"type": "look", "turns": int(self.turns)}
        else:
            actions[key] = {"type": "arrive"}
        obj.obm.patrol_stop_actions_json = json.dumps(actions)
        self.report({"INFO"}, f"Updated stop {key} action on {obj.name}")
        return {"FINISHED"}


class OBM_OT_refresh_catalog(bpy.types.Operator):
    bl_idname = "obm.refresh_catalog"
    bl_label = "Load Disc Weapons & Outfits"
    bl_description = "Scan the PAL PS2 ISO for all ZHM3ItemTemplate weapons/items and outfits in the active base mission"

    def execute(self, context):
        try:
            props.refresh_dynamic_catalogs(context, raise_on_error=True)
        except Exception as exc:
            self.report({"ERROR"}, f"Could not load disc catalog: {exc}")
            return {"CANCELLED"}
        self.report({"INFO"}, f"Loaded {len(props._DYNAMIC_ITEM_ENUM)} items/weapons and {len(props._DYNAMIC_OUTFIT_ENUM)} outfits")
        return {"FINISHED"}


class OBM_OT_reset_ps2_object(bpy.types.Operator):
    bl_idname = "obm.reset_ps2_object"
    bl_label = "Reset to PS2 Original"
    bl_description = "Restore the selected PS2 door, prop, or guard to its original disc position, rotation, and visibility"
    bl_options = {"REGISTER", "UNDO"}

    def execute(self, context):
        obj = context.active_object
        if obj is None or obj.obm.role not in ("PS2_DOOR", "PS2_PROP", "PS2_GUARD", "PS2_SHELL"):
            self.report({"ERROR"}, "Select an imported PS2 object first.")
            return {"CANCELLED"}
        obj.location = Vector(obj.obm.ps2_orig_loc)
        if obj.obm.role == "PS2_GUARD":
            obj.rotation_euler = (0.0, 0.0, coords.marker_blender_rz_from_glacier_yaw(obj.obm.ps2_orig_yaw))
        else:
            obj.rotation_euler = (0.0, 0.0, coords.ps2_blender_rz_from_glacier_yaw(obj.obm.ps2_orig_yaw))
        if obj.obm.role == "PS2_DOOR":
            obj.obm.door_initial_state = obj.obm.ps2_orig_door_state or "IDS_CLOSED"
            obj.obm.door_lockpick = int(obj.obm.ps2_orig_door_lockpick)
            obj.obm.door_auto_close = bool(obj.obm.ps2_orig_door_auto_close)
            if obj.obm.ps2_orig_door_swing:
                obj.obm.door_swing = obj.obm.ps2_orig_door_swing
        obj.obm.ps2_deleted = False
        obj.obm.ps2_mesh_dirty = False
        obj.hide_viewport = False
        try:
            obj.hide_set(False)
        except RuntimeError:
            pass
        self.report({"INFO"}, f"Restored {obj.name} to PS2 original")
        return {"FINISHED"}


class OBM_OT_delete_ps2_object(bpy.types.Operator):
    bl_idname = "obm.delete_ps2_object"
    bl_label = "Delete PS2 Object Safely"
    bl_description = "Hide/remove only this single PS2 instance from the scene and collision octree without affecting shared .PRM siblings"
    bl_options = {"REGISTER", "UNDO"}

    def execute(self, context):
        obj = context.active_object
        if obj is None or obj.obm.role not in ("PS2_DOOR", "PS2_PROP", "PS2_SHELL"):
            self.report({"ERROR"}, "Select a PS2 Door, Prop, or Building Shell first.")
            return {"CANCELLED"}
        obj.obm.ps2_deleted = True
        obj.hide_viewport = True
        self.report({"INFO"}, f"Marked {obj.name} deleted (per-instance safe hide; Undo or Reset to restore)")
        return {"FINISHED"}


class OBM_OT_mark_ps2_mesh_dirty(bpy.types.Operator):
    bl_idname = "obm.mark_ps2_mesh_dirty"
    bl_label = "Mark PS2 Shell Mesh Edited (Rebuild .PRM/.OCT)"
    bl_description = "Flag this edited PS2 building mesh so its modified Blender vertices are re-packed into .PRM and .OCT on export"
    bl_options = {"REGISTER", "UNDO"}

    def execute(self, context):
        obj = context.active_object
        if obj is None or obj.obm.role != "PS2_SHELL":
            self.report({"ERROR"}, "Select an imported PS2 Building Shell mesh.")
            return {"CANCELLED"}
        obj.obm.ps2_mesh_dirty = True
        self.report({"INFO"}, f"{obj.name} flagged for Phase 2A .PRM/.OCT rebuild on export")
        return {"FINISHED"}


CLASSES = (
    OBM_OT_new_empty_level,
    OBM_OT_add_room,
    OBM_OT_stack_story,
    OBM_OT_add_stairs,
    OBM_OT_add_portal,
    OBM_OT_add_entity,
    OBM_OT_create_patrol_curve,
    OBM_OT_snap_patrol_to_floor,
    OBM_OT_set_stop_action,
    OBM_OT_refresh_catalog,
    OBM_OT_reset_ps2_object,
    OBM_OT_delete_ps2_object,
    OBM_OT_mark_ps2_mesh_dirty,
)


def register():
    for cls in CLASSES:
        bpy.utils.register_class(cls)


def unregister():
    for cls in reversed(CLASSES):
        bpy.utils.unregister_class(cls)
