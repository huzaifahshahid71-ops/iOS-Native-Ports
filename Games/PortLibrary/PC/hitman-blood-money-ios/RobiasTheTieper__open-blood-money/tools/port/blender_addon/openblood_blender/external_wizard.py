"""External map porting wizard (e.g. de_dust2, FBX/OBJ/glTF/BSP imports) for Open Blood Money.

Automates the heavy lifting of turning an arbitrary 3D map imported into Blender
into a playable Hitman: Blood Money level:
  1. Scale & ground alignment (with a 180 cm Agent 47 reference mannequin).
  2. Texture & material audit / packing / deduplication against Glacier's 2048 ID & 256px PoT limits.
  3. Auto-Navmesh extraction from walkable floor triangles (handling ramps, stairs,
     headroom checks, and multi-elevation overpasses via navmesh.py).
  4. Automatic enveloping room volume(s), sun/ambient lighting, and starter Spawn/Target/Exit.
"""

from __future__ import annotations

import math
from collections import defaultdict, deque
import bpy
import bmesh
from mathutils import Vector

from . import coords, ops_create, repo_bridge


def _iter_world_meshes(context):
    """Yield visible world geometry mesh objects suitable for map porting."""
    skip_roles = {
        "ROOM", "PORTAL", "NAV", "COL", "START", "EXIT", "GUARD", "WORKER", "TARGET",
        "PICKUP", "DISGUISE", "CCTV", "CONTAINER", "CLIMBABLE", "DEVICE", "ACCIDENT",
        "ELEVATOR", "TRIGGER", "LIGHT", "SOUND", "CAMERA", "PS2_DOOR", "PS2_GUARD",
    }
    for obj in context.scene.objects:
        if obj.type != "MESH" or not obj.visible_get():
            continue
        if obj.name == "OBM_Scale_Agent47":
            continue
        if obj.obm.role in skip_roles:
            continue
        if obj.obm.role == "MESH" and not obj.obm.collide:
            continue
        yield obj


def compute_world_bounds(objects) -> tuple[Vector, Vector] | None:
    mn = Vector((1e18, 1e18, 1e18))
    mx = Vector((-1e18, -1e18, -1e18))
    found = False
    for obj in objects:
        for corner in obj.bound_box:
            w = obj.matrix_world @ Vector(corner)
            mn.x = min(mn.x, w.x)
            mn.y = min(mn.y, w.y)
            mn.z = min(mn.z, w.z)
            mx.x = max(mx.x, w.x)
            mx.y = max(mx.y, w.y)
            mx.z = max(mx.z, w.z)
            found = True
    return (mn, mx) if found else None


def _collect_world_images(meshes) -> list:
    """Return unique Blender images referenced by materials on the given world meshes."""
    seen = set()
    result = []
    for obj in meshes:
        mesh = obj.data
        if mesh is None:
            continue
        for mat in mesh.materials:
            if mat is None or not mat.use_nodes or not mat.node_tree:
                continue
            for node in mat.node_tree.nodes:
                if node.type == "TEX_IMAGE" and node.image is not None and node.image.name not in seen:
                    seen.add(node.image.name)
                    result.append(node.image)
    return result


def audit_map_budget(context) -> dict:
    """Measure triangles, meshes, and unique image textures against Glacier's hard limits."""
    meshes = list(_iter_world_meshes(context))
    total_tris = 0
    over_4k_meshes = 0
    images = set()
    materials = set()
    for obj in meshes:
        mesh = obj.data
        mesh.calc_loop_triangles()
        ntris = len(mesh.loop_triangles)
        total_tris += ntris
        if ntris > 4000:
            over_4k_meshes += 1
        for mat in mesh.materials:
            if mat is None:
                continue
            materials.add(mat.name)
            if mat.use_nodes and mat.node_tree:
                for node in mat.node_tree.nodes:
                    if node.type == "TEX_IMAGE" and node.image is not None:
                        images.add(node.image.name)
    bounds = compute_world_bounds(meshes)
    size = (bounds[1] - bounds[0]) if bounds else Vector((0.0, 0.0, 0.0))
    return {
        "mesh_count": len(meshes),
        "triangles": total_tris,
        "over_4k_meshes": over_4k_meshes,
        "materials": len(materials),
        "images": len(images),
        "size_m": (round(size.x, 2), round(size.y, 2), round(size.z, 2)),
        "texture_budget_ok": len(images) < 1900,
    }


def update_budget_cache(context) -> dict:
    """Compute and store budget metrics in scene.obm.budget_cache_json for zero-cost UI redraws."""
    import json
    budget = audit_map_budget(context)
    context.scene.obm.budget_cache_json = json.dumps(budget)
    return budget


def generate_walkable_navmesh(
    context,
    max_slope_deg: float = 46.0,
    min_tri_area: float = 0.08,
    min_island_area: float = 8.0,
    headroom_m: float = 1.75,
    weld_m: float = 0.25,
    check_headroom: bool = True,
):
    """Extract a clean, connected, multi-layer walkable navmesh from all visible world meshes.

    Uses a Recast-style multi-layer 2D heightfield (supporting ramps, stairs, tunnels, and
    stacked overpasses such as Dust2's Catwalk over CT Mid) while guaranteeing >= 1.65 m
    vertical separation between stacked layers so Glacier's Pathfinder4 never hits overlap errors.
    """
    ops_create.ensure_object_mode(context)
    context.view_layer.update()

    meshes = list(_iter_world_meshes(context))
    if not meshes:
        raise RuntimeError("No visible world meshes found to build a navmesh from.")

    bounds = compute_world_bounds(meshes)
    if bounds is None:
        raise RuntimeError("Could not compute bounds of visible world meshes.")
    mn, mx = bounds
    size_x = max(1.0, mx.x - mn.x)
    size_y = max(1.0, mx.y - mn.y)

    # Derive cell size from weld_m (Nav Simplify Grid) and map span
    min_cell = max(0.35, min(2.0, float(weld_m) * 3.2))
    cell = max(min_cell, min(2.0, max(size_x, size_y) / 60.0))
    nx = max(2, int(math.ceil(size_x / cell)))
    ny = max(2, int(math.ceil(size_y / cell)))

    skip_roles = {
        "ROOM", "PORTAL", "NAV", "COL", "START", "EXIT", "GUARD", "WORKER", "TARGET",
        "PICKUP", "DISGUISE", "CCTV", "CONTAINER", "CLIMBABLE", "DEVICE", "ACCIDENT",
        "ELEVATOR", "TRIGGER", "LIGHT", "SOUND", "CAMERA",
    }
    # Temporarily hide existing navmesh, rooms, and gameplay proxies so scene.ray_cast only
    # intersects actual world geometry (even when re-running Generate Auto-Navmesh).
    temp_hidden = []
    for o in context.scene.objects:
        if o.type == "MESH" and not o.hide_viewport:
            if o.obm.role in skip_roles or o.name in ("nav_Auto", "OBM_Scale_Agent47") or (o.obm.role == "MESH" and not o.obm.collide):
                o.hide_viewport = True
                temp_hidden.append(o)
    if temp_hidden:
        context.view_layer.update()

    try:
        depsgraph = context.evaluated_depsgraph_get()
        cos_slope = math.cos(math.radians(max_slope_deg))
        min_layer_gap = 1.65  # > 1.20 m Glacier Pathfinder4 stacked-story gap
        max_step_dz = max(0.75, cell * math.tan(math.radians(min(max_slope_deg, 45.0))) + 0.12)

        # 1. Multi-layer vertical ray-peel per cell center to capture floors, ramps, tunnels & overpasses
        cell_layers: dict[tuple[int, int], list[int]] = {}
        nodes_xy: list[tuple[int, int, float]] = []

        top_z = mx.z + 2.0
        bot_z = mn.z - 1.0
        down = Vector((0.0, 0.0, -1.0))

        for ix in range(nx):
            cx = mn.x + (ix + 0.5) * cell
            for iy in range(ny):
                cy = mn.y + (iy + 0.5) * cell
                hits: list[tuple[float, float]] = []
                cur_z = top_z
                for _ in range(16):
                    dist = cur_z - bot_z
                    if dist <= 0.05:
                        break
                    ok, loc, normal, _, hit_obj, _ = context.scene.ray_cast(
                        depsgraph, Vector((cx, cy, cur_z)), down, distance=dist
                    )
                    if not ok or hit_obj is None:
                        break
                    cur_z = loc.z - 0.06
                    if hit_obj.name == "OBM_Scale_Agent47" or hit_obj.obm.role in skip_roles:
                        continue
                    if hit_obj.obm.role == "MESH" and not hit_obj.obm.collide:
                        continue
                    hits.append((loc.z, normal.z))

                if not hits:
                    continue

                kept_z: list[float] = []
                for hi, (hz, nz) in enumerate(hits):
                    if nz < cos_slope:
                        continue
                    if check_headroom and hi > 0:
                        above_z = hits[hi - 1][0]
                        if (above_z - hz) < headroom_m:
                            continue
                    if any(abs(hz - prev) < min_layer_gap for prev in kept_z):
                        continue
                    kept_z.append(hz)

                if kept_z:
                    layer_ids = []
                    for hz in kept_z:
                        nid = len(nodes_xy)
                        nodes_xy.append((ix, iy, hz))
                        layer_ids.append(nid)
                    cell_layers[(ix, iy)] = layer_ids

        if not nodes_xy:
            raise RuntimeError("No walkable floor surfaces found in visible world meshes.")

        # 2. Build 4-neighbor walkability graph between cells within max_step_dz (and clear line between centers)
        adj: list[set[int]] = [set() for _ in range(len(nodes_xy))]
        for nid, (ix, iy, hz) in enumerate(nodes_xy):
            for dx, dy in ((1, 0), (0, 1)):
                nb_ids = cell_layers.get((ix + dx, iy + dy))
                if not nb_ids:
                    continue
                best_nb = None
                best_dz = max_step_dz
                for nbid in nb_ids:
                    dz = abs(nodes_xy[nbid][2] - hz)
                    if dz <= best_dz:
                        best_dz = dz
                        best_nb = nbid
                if best_nb is not None:
                    ax = mn.x + (ix + 0.5) * cell
                    ay = mn.y + (iy + 0.5) * cell
                    bx = mn.x + (ix + dx + 0.5) * cell
                    by = mn.y + (iy + dy + 0.5) * cell
                    mid_z = max(hz, nodes_xy[best_nb][2]) + 0.85
                    p_from = Vector((ax, ay, mid_z))
                    p_to = Vector((bx, by, mid_z))
                    vec = p_to - p_from
                    ok, _, _, _, hit_obj, _ = context.scene.ray_cast(depsgraph, p_from, vec.normalized(), distance=vec.length)
                    if ok and hit_obj is not None and hit_obj.obm.role not in skip_roles and hit_obj.name != "OBM_Scale_Agent47":
                        continue
                    adj[nid].add(best_nb)
                    adj[best_nb].add(nid)
    finally:
        for o in temp_hidden:
            o.hide_viewport = False
        if temp_hidden:
            context.view_layer.update()

    # 3. Connected-component flood fill: keep playable walkable islands (preserving multi-story/disconnected floors
    #    while discarding tiny rooftop/crate slivers smaller than min_island_area)
    visited = [False] * len(nodes_xy)
    islands: list[list[int]] = []
    for start in range(len(nodes_xy)):
        if visited[start]:
            continue
        q = deque([start])
        visited[start] = True
        comp = []
        while q:
            cur = q.popleft()
            comp.append(cur)
            for nb in adj[cur]:
                if not visited[nb]:
                    visited[nb] = True
                    q.append(nb)
        islands.append(comp)

    islands.sort(key=len, reverse=True)
    cell_area = cell * cell
    min_cells = max(2, int(math.ceil(max(min_island_area, min_tri_area * 12.0) / cell_area)))
    kept_islands = [comp for comp in islands if len(comp) >= min_cells]
    if not kept_islands and islands:
        kept_islands = [islands[0]]

    kept_set = {nid for comp in kept_islands for nid in comp}

    # 4. Build adjacency-safe shared corner vertices at each grid vertex (gx, gy):
    #    Only weld cells sharing a grid corner if they are mutually reachable in `adj` within the
    #    incident cells around (gx, gy), so thin walls are NEVER bridged across corners.
    corner_members: dict[tuple[int, int], list[int]] = defaultdict(list)
    for nid in kept_set:
        ix, iy, _ = nodes_xy[nid]
        for gx, gy in ((ix, iy), (ix + 1, iy), (ix + 1, iy + 1), (ix, iy + 1)):
            corner_members[(gx, gy)].append(nid)

    corner_clusters: dict[tuple[int, int], list[tuple[float, list[int]]]] = {}
    for (gx, gy), members in corner_members.items():
        mset = set(members)
        seen_local = set()
        clusters = []
        for m in members:
            if m in seen_local:
                continue
            q = deque([m])
            seen_local.add(m)
            comp = []
            while q:
                cur = q.popleft()
                comp.append(cur)
                for nb in adj[cur]:
                    if nb in mset and nb not in seen_local and abs(nodes_xy[nb][2] - nodes_xy[cur][2]) <= max_step_dz:
                        seen_local.add(nb)
                        q.append(nb)
            avg_z = sum(nodes_xy[k][2] for k in comp) / len(comp)
            clusters.append((avg_z, comp))
        corner_clusters[(gx, gy)] = clusters

    # Assign unique bmesh vertex per (gx, gy, cluster)
    old = context.scene.objects.get("nav_Auto")
    if old is not None:
        bpy.data.objects.remove(old, do_unlink=True)

    bm = bmesh.new()
    cluster_bvert: dict[tuple[int, int, int], object] = {}
    node_corner_vid: dict[tuple[int, int, int], int] = {}
    for (gx, gy), clusters in corner_clusters.items():
        vx = mn.x + gx * cell
        vy = mn.y + gy * cell
        for ci, (cz, members) in enumerate(clusters):
            bv = bm.verts.new((vx, vy, cz + 0.04))
            cluster_bvert[(gx, gy, ci)] = bv
            for nid in members:
                node_corner_vid[(nid, gx, gy)] = ci

    for nid in kept_set:
        ix, iy, _ = nodes_xy[nid]
        c00 = cluster_bvert[(ix, iy, node_corner_vid[(nid, ix, iy)])]
        c10 = cluster_bvert[(ix + 1, iy, node_corner_vid[(nid, ix + 1, iy)])]
        c11 = cluster_bvert[(ix + 1, iy + 1, node_corner_vid[(nid, ix + 1, iy + 1)])]
        c01 = cluster_bvert[(ix, iy + 1, node_corner_vid[(nid, ix, iy + 1)])]
        for tri in ((c00, c10, c11), (c00, c11, c01)):
            area = 0.5 * (tri[1].co - tri[0].co).cross(tri[2].co - tri[0].co).length
            if area < min_tri_area:
                continue
            try:
                bm.faces.new(tri)
            except ValueError:
                pass

    nav_mesh = bpy.data.meshes.new("nav_Auto_Mesh")
    bm.to_mesh(nav_mesh)
    bm.free()
    nav_mesh.materials.append(ops_create.get_or_make_material("OBM_Navmesh", (0.15, 0.78, 0.45, 0.45)))

    nav_obj = bpy.data.objects.new("nav_Auto", nav_mesh)
    nav_obj.obm.role = "NAV"
    ops_create.link_exclusively(nav_obj, ops_create.ensure_collection("Navmesh"))

    return nav_obj, {
        "raw_tris": len(nodes_xy) * 2,
        "kept_tris": len(nav_mesh.polygons),
        "islands": len(kept_islands),
        "cell_m": round(cell, 2),
    }


class OBM_OT_audit_map_budget(bpy.types.Operator):
    bl_idname = "obm.audit_map_budget"
    bl_label = "Refresh Map Budget"
    bl_description = "Measure mesh, triangle, texture, and world size budgets for the active scene"

    def execute(self, context):
        b = update_budget_cache(context)
        self.report(
            {"INFO"},
            f"Map budget: {b['mesh_count']} meshes, {b['triangles']:,} tris, {b['images']} textures, "
            f"{b['size_m'][0]}×{b['size_m'][1]}×{b['size_m'][2]} m",
        )
        return {"FINISHED"}


class OBM_OT_spawn_scale_reference(bpy.types.Operator):
    bl_idname = "obm.spawn_scale_reference"
    bl_label = "Toggle 180 cm Agent 47 Scale Guide"
    bl_description = "Spawn or remove an exact 180 cm Agent 47 reference mannequin at the 3D cursor to check map scale"
    bl_options = {"REGISTER", "UNDO"}

    def execute(self, context):
        existing = context.scene.objects.get("OBM_Scale_Agent47")
        if existing is not None:
            bpy.data.objects.remove(existing, do_unlink=True)
            self.report({"INFO"}, "Removed 180 cm Agent 47 scale guide")
            return {"FINISHED"}
        mesh = ops_create._make_actor_proxy_mesh("OBM_Scale_Agent47_Mesh", height=1.80, radius=0.28)
        mesh.materials.append(ops_create.get_or_make_material("OBM_Mat_ScaleRef", (0.95, 0.15, 0.55, 1.0)))
        obj = bpy.data.objects.new("OBM_Scale_Agent47", mesh)
        obj.location = context.scene.cursor.location.copy()
        obj.obm.role = "NONE"
        ops_create.link_exclusively(obj, ops_create.ensure_collection("Logic"))
        self.report({"INFO"}, "Placed 180 cm Agent 47 scale guide at 3D cursor")
        return {"FINISHED"}


class OBM_OT_prepare_external_map(bpy.types.Operator):
    bl_idname = "obm.prepare_external_map"
    bl_label = "Prepare External Map for Blood Money"
    bl_description = (
        "Scale & ground imported map meshes, optimize/pack textures, build enveloping room & sunlight, "
        "auto-generate walkable navmesh, and place starter Spawn/Target/Exit if missing"
    )
    bl_options = {"REGISTER", "UNDO"}

    def execute(self, context):
        ops_create.ensure_object_mode(context)
        context.view_layer.update()
        scene = context.scene
        scene.obm.mode = "CUSTOM"
        meshes = list(_iter_world_meshes(context))
        if not meshes:
            self.report({"ERROR"}, "Import a 3D map (.glb, .fbx, .obj, .blend) into the scene first.")
            return {"CANCELLED"}

        # 1. Scale about shared world pivot so sibling roots stay aligned, then reset scale multiplier to 1.0
        scale = float(scene.obm.external_scale_factor)
        bounds = compute_world_bounds(meshes)
        if bounds is None:
            self.report({"ERROR"}, "Could not compute bounds of imported meshes.")
            return {"CANCELLED"}
        mn, mx = bounds

        roots = set()
        for obj in meshes:
            cur = obj
            while cur.parent is not None:
                cur = cur.parent
            roots.add(cur)

        if abs(scale - 1.0) > 1e-4:
            pivot = (mn + mx) * 0.5
            for root in roots:
                root.scale = root.scale * scale
                root.location = pivot + (root.location - pivot) * scale
            scene.obm.external_scale_factor = 1.0
            context.view_layer.update()
            bounds = compute_world_bounds(meshes)
            mn, mx = bounds

        # Center XY and rest lowest point near Z = 0
        shift = Vector((-(mn.x + mx.x) * 0.5, -(mn.y + mx.y) * 0.5, -mn.z))
        if shift.length > 0.05:
            for root in roots:
                root.location += shift
            context.view_layer.update()
            bounds = compute_world_bounds(meshes)
            mn, mx = bounds

        # Mark all imported meshes cleanly as world geometry
        for obj in meshes:
            if obj.obm.role == "NONE":
                obj.obm.role = "MESH"
                obj.obm.collide = True

        # 2. Downscale ONLY textures used by visible world meshes to Glacier's native <= 256px PoT budget
        def _pow2_cap(v: int, limit: int = 256) -> int:
            v = max(8, min(limit, int(v)))
            p = 8
            while p * 2 <= v:
                p *= 2
            return p

        world_imgs = _collect_world_images(meshes)
        for img in world_imgs:
            if img.source not in ("FILE", "GENERATED") or img.size[0] <= 0 or img.size[1] <= 0:
                continue
            w, h = int(img.size[0]), int(img.size[1])
            nw, nh = _pow2_cap(w, 256), _pow2_cap(h, 256)
            if nw != w or nh != h:
                try:
                    img.scale(nw, nh)
                except Exception:
                    pass
            try:
                if img.packed_file is None:
                    img.pack()
            except Exception:
                pass

        # 3. Build/update enveloping outdoor room volume covering the whole map with margin
        pad = 3.0
        size = mx - mn
        center = (mn + mx) * 0.5
        old_room = scene.objects.get("room_Main")
        if old_room is not None:
            bpy.data.objects.remove(old_room, do_unlink=True)
        vol_mesh = ops_create._make_box_mesh(
            "room_Main_Mesh",
            size.x + pad * 2,
            size.y + pad * 2,
            size.z + pad * 4,
            origin_bottom=True,
        )
        room_obj = bpy.data.objects.new("room_Main", vol_mesh)
        room_obj.location = Vector((center.x, center.y, mn.z - pad))
        room_obj.display_type = "WIRE"
        room_obj.obm.role = "ROOM"
        room_obj.obm.room_outdoor = True
        ops_create.link_exclusively(room_obj, ops_create.ensure_collection("Rooms"))

        # 4. Ensure outdoor sunlight exists for crisp baked vertex lighting
        scene.obm.default_ambient = (0.42, 0.42, 0.46)
        if not any(o.type == "LIGHT" and o.visible_get() for o in scene.objects):
            sun_data = bpy.data.lights.new("Sun_Outdoor", type="SUN")
            sun_data.energy = 2.6
            sun_data.color = (1.0, 0.96, 0.88)
            sun_obj = bpy.data.objects.new("Sun_Outdoor", sun_data)
            sun_obj.location = Vector((0.0, 0.0, mx.z + 10.0))
            sun_obj.rotation_euler = (math.radians(42.0), math.radians(15.0), math.radians(-35.0))
            sun_obj.obm.role = "LIGHT"
            ops_create.link_exclusively(sun_obj, ops_create.ensure_collection("Lights"))

        # 5. Auto-generate walkable navmesh
        nav_obj, stats = generate_walkable_navmesh(
            context,
            max_slope_deg=scene.obm.nav_max_slope,
            min_tri_area=scene.obm.nav_min_tri_area,
            weld_m=scene.obm.nav_merge_cell,
        )

        # Pick clean walkable spawn/target/exit points directly from the generated navmesh
        nav_pts = [nav_obj.matrix_world @ v.co for v in nav_obj.data.vertices]
        if nav_pts:
            sorted_pts = sorted(nav_pts, key=lambda p: (p.x + p.y))
            p_start = sorted_pts[max(0, len(sorted_pts) // 8)]
            p_target = sorted_pts[min(len(sorted_pts) - 1, (len(sorted_pts) * 7) // 8)]
            p_exit = sorted_pts[max(0, len(sorted_pts) // 12)]
            if (p_exit - p_start).length < 3.0 and len(sorted_pts) > 4:
                p_exit = sorted_pts[len(sorted_pts) // 4]
        else:
            p_start = Vector((0.0, 0.0, mn.z + 0.1))
            p_target = Vector((4.0, 4.0, mn.z + 0.1))
            p_exit = Vector((-4.0, -4.0, mn.z + 0.1))

        if not any(o.obm.role == "START" and o.visible_get() for o in scene.objects):
            ops_create.spawn_entity("START", "Start_47", p_start, yaw_deg=180.0)
        if not any(o.obm.role == "TARGET" and o.visible_get() for o in scene.objects):
            t = ops_create.spawn_entity("TARGET", "Target_01", p_target, yaw_deg=0.0)
            t.obm.objective_title = "Eliminate the Target"
            t.obm.objective_detail = "Eliminate Target 01 in the map."
        if not any(o.obm.role == "EXIT" and o.visible_get() for o in scene.objects):
            ex = ops_create.spawn_entity("EXIT", "Exit_Main", p_exit, yaw_deg=180.0)
            ex.obm.objective_title = "Escape"
            ex.obm.objective_detail = "Reach the marked extraction point."

        budget = update_budget_cache(context)
        msg = (
            f"Prepared map ({budget['size_m'][0]}×{budget['size_m'][1]}×{budget['size_m'][2]} m, "
            f"{budget['triangles']} tris, {budget['images']} textures, "
            f"navmesh: {stats['kept_tris']} tris across {stats['islands']} island(s))"
        )
        scene.obm.last_status = msg
        self.report({"INFO"}, msg)
        return {"FINISHED"}


class OBM_OT_regenerate_navmesh(bpy.types.Operator):
    bl_idname = "obm.regenerate_navmesh"
    bl_label = "Auto-Generate Walkable Navmesh"
    bl_description = "Extract walkable floor triangles from all visible world meshes into an editable nav_Auto mesh"
    bl_options = {"REGISTER", "UNDO"}

    def execute(self, context):
        scene = context.scene
        nav_obj, stats = generate_walkable_navmesh(
            context,
            max_slope_deg=scene.obm.nav_max_slope,
            min_tri_area=scene.obm.nav_min_tri_area,
            weld_m=scene.obm.nav_merge_cell,
        )
        update_budget_cache(context)
        msg = f"Generated {nav_obj.name}: {stats['kept_tris']} walkable tris ({stats['islands']} island(s))"
        scene.obm.last_status = msg
        self.report({"INFO"}, msg)
        return {"FINISHED"}


CLASSES = (
    OBM_OT_audit_map_budget,
    OBM_OT_spawn_scale_reference,
    OBM_OT_prepare_external_map,
    OBM_OT_regenerate_navmesh,
)


def register():
    for cls in CLASSES:
        bpy.utils.register_class(cls)


def unregister():
    for cls in reversed(CLASSES):
        bpy.utils.unregister_class(cls)
