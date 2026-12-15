"""PS2 Campaign Mission Importer & Exporter for Blender (all 14 missions + Hideout).

Supports:
- Phase 1D: Import any PS2 mission (M00-M13 + HIDEOUT) into Blender in metres
  (1 m = 100 Glacier cm) with original PS2 textures, doors, props, guards,
  Pathfinder4 navmesh preview, and non-destructive export of edits + newly added
  Blender geometry, actors, weapons/pickups, stealth sandbox items, triggers, lights.
- Phase 2A: Vertex-level editing & safe per-instance hiding of PS2 building shell
  meshes (re-packs dirty PS2_SHELL meshes into .PRM and rebuilds room .OCT in-place).
- Phase 2B: Direct editing of stock PS2 campaign guard patrol routes (imports
  PathFollower -> ZLIST.GeomList waypoints as Blender Poly Curves and patches
  waypoint positions and pace/loop settings back on export).
"""

from __future__ import annotations

import json
import math
import os
import shutil
import tempfile
from pathlib import Path

import bpy
import bmesh
from mathutils import Matrix, Vector

from . import builder_custom, coords, ops_create, props, repo_bridge


def _make_blender_material_for_tex(mission_code: str, tex_id: int, rgba_map: dict, cache: dict):
    key = (mission_code, tex_id)
    if key in cache:
        return cache[key]
    mat_name = f"PS2_{mission_code}_Tex_{tex_id}"
    mat = bpy.data.materials.get(mat_name)
    if mat is None:
        mat = bpy.data.materials.new(name=mat_name)
        mat.use_nodes = True
        nodes = mat.node_tree.nodes
        links = mat.node_tree.links
        bsdf = nodes.get("Principled BSDF")
        if bsdf is not None:
            bsdf.inputs["Roughness"].default_value = 0.85
            if tex_id in rgba_map:
                w, h, rgba = rgba_map[tex_id]
                img_name = f"PS2_{mission_code}_Img_{tex_id}"
                img = bpy.data.images.get(img_name)
                if img is None:
                    img = bpy.data.images.new(img_name, width=w, height=h, alpha=True)
                    # PS2 texture rows are top-down; Blender images are bottom-up
                    stride = w * 4
                    flipped = bytearray(len(rgba))
                    for y in range(h):
                        src_row = (h - 1 - y) * stride
                        dst_row = y * stride
                        flipped[dst_row:dst_row + stride] = rgba[src_row:src_row + stride]
                    img.pixels.foreach_set([b / 255.0 for b in flipped])
                    img.pack()
                tex_node = nodes.new("ShaderNodeTexImage")
                tex_node.image = img
                tex_node.location = (-300, 300)
                links.new(tex_node.outputs["Color"], bsdf.inputs["Base Color"])
    cache[key] = mat
    return mat


def _build_blender_mesh_from_parts(
    mission_code: str,
    name: str,
    parts: list[dict],
    rgba_map: dict,
    mat_cache: dict,
) -> tuple[bpy.types.Mesh, list[dict]]:
    """Build a multi-material Blender mesh from decoded PS2 subprim dicts in Blender metres.
    Returns (mesh, subprims_meta) where subprims_meta is indexed by Blender material slot.
    """
    mesh = bpy.data.meshes.new(name)
    bm = bmesh.new()
    uv_layer = bm.loops.layers.uv.new("UVMap")
    col_layer = bm.loops.layers.float_color.new("Col")
    slot_map: dict[tuple[int, int, int, int], int] = {}
    subprims_meta: list[dict] = []

    for part in parts:
        faces = part["faces"]
        if not faces:
            continue
        tex_id = int(part["tex_id"])
        draw_mode = int(part["draw_mode"])
        coli_bits = int(part["coli_bits"])
        cutoff = int(part["cutoff"])
        slot_key = (tex_id, draw_mode, coli_bits, cutoff)
        if slot_key not in slot_map:
            slot_map[slot_key] = len(mesh.materials)
            mesh.materials.append(_make_blender_material_for_tex(mission_code, tex_id, rgba_map, mat_cache))
            subprims_meta.append({
                "tex_id": tex_id,
                "draw_mode": draw_mode,
                "coli_bits": coli_bits,
                "cutoff": cutoff,
            })
        slot = slot_map[slot_key]
        verts = part["verts"]
        uvs = part["uvs"]
        colors = part["colors"]
        bverts = [bm.verts.new(coords.glacier_to_blender(v)) for v in verts]
        for a, b, c in faces:
            if a == b or b == c or c == a:
                continue
            try:
                # Reverse winding because Glacier (x, y, z) -> Blender (x, z, y) flips handedness
                f = bm.faces.new((bverts[a], bverts[c], bverts[b]))
                f.material_index = slot
                tri_uvs = (uvs[a], uvs[c], uvs[b])
                tri_cols = (colors[a], colors[c], colors[b])
                for lp, uv, col in zip(f.loops, tri_uvs, tri_cols):
                    lp[uv_layer].uv = (float(uv[0]), 1.0 - float(uv[1]))
                    lp[col_layer] = (col[0] / 255.0, col[1] / 255.0, col[2] / 255.0, col[3] / 255.0)
            except ValueError:
                pass

    bm.to_mesh(mesh)
    bm.free()
    mesh.update()
    return mesh, subprims_meta


def _find_path_follower(node):
    pf = next((c for c in node.geom.controllers if c.name == "PathFollower"), None)
    if pf is not None:
        return pf
    for child in node.children:
        pf = next((c for c in child.geom.controllers if c.name == "PathFollower"), None)
        if pf is not None:
            return pf
    return None


def _extract_guard_patrol(node, nodes_by_path: dict, world_of: dict):
    """Extract (list_path, waypoint_paths, world_points_glacier, loop_mode, pace, raw_etype)
    from a stock guard's PathFollower.
    """
    from tools.port.scene import build_scene as scene

    pf = _find_path_follower(node)
    if pf is None:
        return "", [], [], "return", "walk", ""
    wp_lists = scene.get_prop(pf.object, "m_WayPointLists")
    e_type = scene.get_prop(pf.object, "m_eType")
    use_walk = scene.get_prop(pf.object, "m_bUseWalk")
    raw_etype = str(e_type.value) if e_type is not None else ""
    patrol_mode = "loop" if raw_etype.upper() == "LOOPING" else "return"
    pace = "walk" if (use_walk is None or bool(use_walk.value)) else "run"
    if not wp_lists or not wp_lists.value:
        return "", [], [], patrol_mode, pace, raw_etype

    list_path = str(wp_lists.value[0]).lower()
    zlist = nodes_by_path.get(list_path)
    if zlist is None:
        return list_path, [], [], patrol_mode, pace, raw_etype
    geom_list = scene.get_prop(zlist.geom.object, "GeomList")
    if not geom_list or not geom_list.value:
        return list_path, [], [], patrol_mode, pace, raw_etype

    wp_paths = []
    wp_points = []
    for raw_path in geom_list.value:
        key = str(raw_path).lower()
        wp_node = nodes_by_path.get(key)
        if wp_node is None or id(wp_node) not in world_of:
            continue
        wm = world_of[id(wp_node)]
        wp_paths.append(key)
        wp_points.append((wm[12], wm[13], wm[14]))
    return list_path, wp_paths, wp_points, patrol_mode, pace, raw_etype


def _extract_curve_points_glacier(curve_obj) -> list[tuple[float, float, float]]:
    if curve_obj is None or curve_obj.type != "CURVE" or not curve_obj.data.splines:
        return []
    spline = curve_obj.data.splines[0]
    mw = curve_obj.matrix_world
    if spline.type == "BEZIER":
        raw_pts = [mw @ p.co for p in spline.bezier_points]
    else:
        raw_pts = [mw @ Vector((p.co.x, p.co.y, p.co.z)) for p in spline.points]
    return [coords.blender_to_glacier((bpt.x, bpt.y, bpt.z - 0.08)) for bpt in raw_pts]


def _has_phase2_patrol_edit(obj) -> bool:
    """Return True only if a stock PS2_GUARD's patrol waypoints, mode, or pace actually changed."""
    if obj.obm.role != "PS2_GUARD" or obj.obm.patrol_curve is None:
        return False
    try:
        wp_paths = json.loads(obj.obm.ps2_route_paths_json or "[]")
    except Exception:
        wp_paths = []
    if not wp_paths:
        return False
    if obj.obm.patrol_mode != obj.obm.ps2_orig_patrol_mode:
        return True
    if obj.obm.patrol_pace != obj.obm.ps2_orig_patrol_pace:
        return True
    try:
        orig_pts = json.loads(obj.obm.ps2_orig_route_pts_json or "[]")
    except Exception:
        orig_pts = []
    cur_pts = _extract_curve_points_glacier(obj.obm.patrol_curve)
    if not orig_pts:
        return bool(cur_pts)
    for cur_p, orig_p in zip(cur_pts, orig_pts):
        if any(abs(cur_p[i] - orig_p[i]) > 0.5 for i in range(3)):
            return True
    return False


def import_ps2_mission(context, mission_code: str = "M01") -> dict:
    """Import a PS2 Blood Money mission directly from the PAL ISO into Blender (in metres)."""
    repo_bridge.ensure_sys_path(context)
    from tools.port.editor import doors, missions, stock, variant, viewport
    from tools.port.scene import build_scene as scene, glb, prm, tex

    iso = repo_bridge.resolve_iso(context)
    builder = missions.read_mission_scene(iso, mission_code)

    # Clear ONLY the active scene (preserves other Blender scenes/workspaces)
    ops_create.clear_active_scene(context)

    scene_b = context.scene
    scene_b.obm.mode = "CAMPAIGN"
    scene_b.obm.mission_code = mission_code
    scene_b.obm.ps2_imported_mission = mission_code
    info = missions.mission_info(mission_code)
    scene_b.obm.level_title = info.get("title", mission_code)

    nodes = scene.path_index(builder.root)
    paths = scene.node_paths(builder.root)
    world_of = {id(n): m for n, m in viewport.world_matrices(builder)}
    dump = prm.as_dump(builder.prims)
    records, _ = scene.prm_dump.classify(dump)
    decoded_cache = {}
    stats = scene.prm_dump.new_stats()

    def decode_prim_chain(handle) -> list[dict]:
        out = []
        h = handle
        while h in records:
            rec = records[h]
            cur = h
            h = rec["lNextPrim"]
            if rec["lType"] not in (0, 6, 7) or rec["lDrawMode"] & prm.PRIMDRAWMODE_HIDDEN:
                continue
            if cur not in decoded_cache:
                m = scene.prm_dump.decode_subprim(dump, cur, stats)
                decoded_cache[cur] = (
                    [v["p"] for v in m["vertices"]],
                    [v["uv"] for v in m["vertices"]],
                    [v.get("c", (0x80, 0x80, 0x80, 0x80)) for v in m["vertices"]],
                    m["triangles"],
                )
            verts, uvs, colors, faces = decoded_cache[cur]
            if faces:
                out.append({
                    "tex_id": int(rec["lTextureId"]),
                    "draw_mode": int(rec["lDrawMode"]),
                    "coli_bits": int(rec.get("lColiBits", 0x62)),
                    "cutoff": int(rec.get("lAlphaCutoff", 0)),
                    "verts": verts,
                    "uvs": uvs,
                    "colors": colors,
                    "faces": faces,
                })
        return out

    # Collect interactive doors, props, and shell nodes
    stock_door_list = doors.stock_doors(nodes, world_of, builder)
    door_nodes_by_source = {d["source"]: nodes[d["source"].lower()] for d in stock_door_list if d["source"].lower() in nodes}
    prop_list = list(stock.prop_instances(builder))
    prop_ids = {id(n) for _, n, _ in prop_list}

    separated_ids = set(prop_ids)
    for dnode in door_nodes_by_source.values():
        separated_ids.add(id(dnode))
        if scene.class_of(dnode) != "ZSTDOBJ":
            for child in dnode.children:
                if scene.class_of(child) == "ZSTDOBJ":
                    separated_ids.add(id(child))

    # Gather all shell ZSTDOBJ nodes and collect every referenced texture ID up front
    shell_nodes = []
    used_tex_ids = set()
    for _, node in builder.root.walk():
        if not node.compiled or not node.compiled.prim or id(node) not in world_of:
            continue
        key = paths[id(node)].lower()
        if id(node) in separated_ids:
            for part in decode_prim_chain(node.compiled.prim):
                if part["tex_id"]:
                    used_tex_ids.add(part["tex_id"])
            continue
        if scene.class_of(node) == "ZSTDOBJ" and missions.is_architecture_path(key, mission_code):
            parts = decode_prim_chain(node.compiled.prim)
            if parts:
                shell_nodes.append((node, key, parts))
                for part in parts:
                    if part["tex_id"]:
                        used_tex_ids.add(part["tex_id"])

    rgba_map = tex.images(builder.textures, used_tex_ids) if used_tex_ids else {}
    mat_cache = {}

    col_arch = ops_create.ensure_collection("PS2_Architecture")
    col_doors = ops_create.ensure_collection("PS2_Doors")
    col_props = ops_create.ensure_collection("PS2_Props")
    col_guards = ops_create.ensure_collection("PS2_Guards")
    col_patrols = ops_create.ensure_collection("PS2_Patrols")
    col_nav = ops_create.ensure_collection("PS2_Navmesh")
    ops_create.ensure_collection("Added_Objects")

    # 1. Import PS2 Building Shell meshes (grouped by room collection, editable in Phase 2A!)
    def enclosing_room_path(node):
        cur = paths[id(node)]
        while "\\" in cur:
            cur = cur.rsplit("\\", 1)[0]
            cand = nodes.get(cur.lower())
            if cand is not None and cand.geom_type == scene.GEOMCLASS_ROOM:
                return cur.lower(), cand.name
        return "", "World"

    room_cols = {}
    for node, key, parts in shell_nodes:
        wm = world_of[id(node)]
        rpath, rname = enclosing_room_path(node)
        if rname not in room_cols:
            room_cols[rname] = ops_create.ensure_collection(f"Room_{rname}", parent=col_arch)
        # Bake world transform into vertices so origin sits cleanly at mesh bbox bottom-center
        world_parts = []
        all_pts = []
        for part in parts:
            wpts = [glb.mat_point(wm, v) for v in part["verts"]]
            all_pts.extend(wpts)
            wp = dict(part)
            wp["verts"] = wpts
            world_parts.append(wp)
        if not all_pts:
            continue
        cx = (min(p[0] for p in all_pts) + max(p[0] for p in all_pts)) * 0.5
        cy = min(p[1] for p in all_pts)
        cz = (min(p[2] for p in all_pts) + max(p[2] for p in all_pts)) * 0.5
        local_parts = []
        for wp in world_parts:
            lp = dict(wp)
            lp["verts"] = [(p[0] - cx, p[1] - cy, p[2] - cz) for p in wp["verts"]]
            local_parts.append(lp)

        mesh, subprims_meta = _build_blender_mesh_from_parts(
            mission_code, f"Shell_{node.name}_{node.compiled.geom_nr}", local_parts, rgba_map, mat_cache
        )
        obj = bpy.data.objects.new(f"{node.name}", mesh)
        bloc = Vector(coords.glacier_to_blender((cx, cy, cz)))
        obj.location = bloc
        obj.obm.role = "PS2_SHELL"
        obj.obm.ps2_source = f"{paths[id(node)]}#{node.compiled.geom_nr}"
        obj.obm.ps2_geom_nr = int(node.compiled.geom_nr)
        obj.obm.ps2_room_path = rpath
        obj.obm.ps2_orig_loc = bloc
        obj.obm.ps2_orig_yaw = 0.0
        obj.obm.ps2_subprims_json = json.dumps(subprims_meta)
        ops_create.link_exclusively(obj, room_cols[rname])

    # 2. Import PS2 Doors (SingleDoor & MultiDoor)
    def _local_from_parent(parent_world, child_world, pt):
        wx, wy, wz = glb.mat_point(child_world, pt)
        dx, dy, dz = wx - parent_world[12], wy - parent_world[13], wz - parent_world[14]
        return (
            dx * parent_world[0] + dy * parent_world[1] + dz * parent_world[2],
            dx * parent_world[4] + dy * parent_world[5] + dz * parent_world[6],
            dx * parent_world[8] + dy * parent_world[9] + dz * parent_world[10],
        )

    st_map = {"Closed": "IDS_CLOSED", "Locked": "IDS_LOCKED", "Open": "IDS_OPEN"}
    pk_map = {"None": 0, "Easy": 1, "Hard": 2}
    valid_swings = set(doors.SWINGS.keys())

    door_count = 0
    for dinfo in stock_door_list:
        dnode = door_nodes_by_source.get(dinfo["source"])
        if dnode is None or not dnode.compiled or id(dnode) not in world_of:
            continue
        dm = world_of[id(dnode)]
        parts = []
        if scene.class_of(dnode) == "ZSTDOBJ" and dnode.compiled.prim:
            parts.extend(decode_prim_chain(dnode.compiled.prim))
        else:
            for ch in dnode.children:
                if scene.class_of(ch) == "ZSTDOBJ" and ch.compiled and ch.compiled.prim and id(ch) in world_of:
                    cm = world_of[id(ch)]
                    for part in decode_prim_chain(ch.compiled.prim):
                        lp = dict(part)
                        lp["verts"] = [_local_from_parent(dm, cm, v) for v in part["verts"]]
                        parts.append(lp)
        if not parts:
            continue
        mesh, _ = _build_blender_mesh_from_parts(
            mission_code, f"Door_{dinfo['name']}_{dnode.compiled.geom_nr}", parts, rgba_map, mat_cache
        )
        obj = bpy.data.objects.new(dinfo["name"], mesh)
        dpos = dinfo["position"]
        bloc = Vector(coords.glacier_to_blender((dpos[0], dpos[1], dpos[2])))
        obj.location = bloc
        obj.rotation_euler = (0.0, 0.0, coords.ps2_blender_rz_from_glacier_yaw(dinfo["yaw"]))
        obj.obm.role = "PS2_DOOR"
        obj.obm.ps2_source = dinfo["source"]
        obj.obm.ps2_geom_nr = int(dnode.compiled.geom_nr)
        obj.obm.ps2_orig_loc = bloc
        obj.obm.ps2_orig_yaw = float(dinfo["yaw"])
        dset = dinfo.get("settings") or {}
        d_state = st_map.get(dset.get("initial", "Closed"), "IDS_CLOSED")
        d_pick = pk_map.get(dset.get("pick", "None"), 0)
        d_auto = bool(dset.get("autoClose", True))
        raw_swing = dset.get("swing", "Away from operator")
        d_swing = raw_swing if raw_swing in valid_swings else "Away from operator"
        obj.obm.door_initial_state = d_state
        obj.obm.door_lockpick = d_pick
        obj.obm.door_auto_close = d_auto
        obj.obm.door_swing = d_swing
        # Store original stock settings so we emit doorOverrides only on actual user edits
        obj.obm.ps2_orig_door_state = d_state
        obj.obm.ps2_orig_door_lockpick = d_pick
        obj.obm.ps2_orig_door_auto_close = d_auto
        obj.obm.ps2_orig_door_swing = d_swing
        ops_create.link_exclusively(obj, col_doors)
        door_count += 1

    # 3. Import editable PS2 Props
    prop_count = 0
    for source, pnode, room in prop_list:
        if not pnode.compiled or not pnode.compiled.prim or id(pnode) not in world_of:
            continue
        pm = world_of[id(pnode)]
        parts = decode_prim_chain(pnode.compiled.prim)
        if not parts:
            continue
        yaw = math.degrees(math.atan2(pm[2], pm[0]))
        mesh, _ = _build_blender_mesh_from_parts(
            mission_code, f"Prop_{pnode.name}_{pnode.compiled.geom_nr}", parts, rgba_map, mat_cache
        )
        obj = bpy.data.objects.new(pnode.name, mesh)
        bloc = Vector(coords.glacier_to_blender((pm[12], pm[13], pm[14])))
        obj.location = bloc
        obj.rotation_euler = (0.0, 0.0, coords.ps2_blender_rz_from_glacier_yaw(yaw))
        obj.obm.role = "PS2_PROP"
        obj.obm.ps2_source = source
        obj.obm.ps2_geom_nr = int(pnode.compiled.geom_nr)
        obj.obm.ps2_room_path = paths[id(room)].lower()
        obj.obm.ps2_orig_loc = bloc
        obj.obm.ps2_orig_yaw = float(yaw)
        ops_create.link_exclusively(obj, col_props)
        prop_count += 1

    # 4. Import PS2 Campaign Guards + Phase 2B original patrol routes!
    actor_rows = missions.discover_actors(nodes, world_of, mission_code)
    guard_count = 0
    patrol_count = 0
    patrol_curves_by_list: dict[str, bpy.types.Object] = {}
    for ainfo in actor_rows:
        # variant.py / diagnostics.py expect the lowercase canonical path in item["source"]
        canon_path = ainfo["path"]
        gnode = nodes.get(canon_path)
        apos = ainfo["position"]
        bloc = Vector(coords.glacier_to_blender((apos[0], apos[1], apos[2])))
        gobj = ops_create.spawn_entity("GUARD", ainfo["name"], bloc, yaw_deg=ainfo["yaw"])
        gobj.obm.role = "PS2_GUARD"
        gobj.obm.ps2_source = canon_path
        gobj.obm.ps2_is_guard = bool(ainfo.get("isGuard"))
        gobj.obm.ps2_orig_loc = bloc
        gobj.obm.ps2_orig_yaw = float(ainfo["yaw"])
        ops_create.link_exclusively(gobj, col_guards)
        guard_count += 1

        if gnode is not None:
            list_path, wp_paths, wp_pts, pmode, ppace, raw_etype = _extract_guard_patrol(gnode, nodes, world_of)
            if wp_pts:
                gobj.obm.patrol_mode = pmode
                gobj.obm.patrol_pace = ppace
                gobj.obm.ps2_orig_patrol_mode = pmode
                gobj.obm.ps2_orig_patrol_pace = ppace
                gobj.obm.ps2_orig_patrol_etype = raw_etype
                gobj.obm.ps2_route_paths_json = json.dumps(wp_paths)
                gobj.obm.ps2_orig_route_pts_json = json.dumps(
                    [[round(p[0], 2), round(p[1], 2), round(p[2], 2)] for p in wp_pts]
                )
                # Share one Blender curve per identical ZLIST so shared routes never clobber each other
                if list_path and list_path in patrol_curves_by_list:
                    gobj.obm.patrol_curve = patrol_curves_by_list[list_path]
                else:
                    bpts = [Vector(coords.glacier_to_blender(p)) for p in wp_pts]
                    curve = ops_create.create_patrol_curve_for_actor(gobj, bpts)
                    ops_create.link_exclusively(curve, col_patrols)
                    if list_path:
                        patrol_curves_by_list[list_path] = curve
                patrol_count += 1

    # 5. Import PS2 Pathfinder4 Navmesh preview
    surfaces = variant.navigation_surfaces(builder.g.pathfinder)
    if surfaces:
        nbm = bmesh.new()
        for surf in surfaces:
            pts = surf if isinstance(surf, list) else (surf.get("points") or [])
            if len(pts) < 3:
                continue
            bverts = [nbm.verts.new(coords.glacier_to_blender((p[0], p[1] + 4.0, p[2]))) for p in pts]
            try:
                nbm.faces.new(list(reversed(bverts)))
            except ValueError:
                pass
        nmesh = bpy.data.meshes.new(f"PS2_Navmesh_{mission_code}")
        nbm.to_mesh(nmesh)
        nbm.free()
        nmesh.materials.append(ops_create.get_or_make_material("OBM_Navmesh", (0.15, 0.78, 0.45, 0.40)))
        nobj = bpy.data.objects.new(f"PS2_Navmesh_{mission_code}", nmesh)
        nobj.obm.role = "NONE"
        nobj.hide_viewport = True  # Toggle visible in Outliner when inspecting AI walkability
        ops_create.link_exclusively(nobj, col_nav)

    props.refresh_dynamic_catalogs(context)
    summary = (
        f"Imported {mission_code} ({scene_b.obm.level_title}): "
        f"{len(shell_nodes)} building meshes, {door_count} doors, {prop_count} props, "
        f"{guard_count} guards ({patrol_count} stock patrol routes)"
    )
    scene_b.obm.last_status = summary
    return {
        "mission": mission_code,
        "shells": len(shell_nodes),
        "doors": door_count,
        "props": prop_count,
        "guards": guard_count,
        "patrols": patrol_count,
        "summary": summary,
    }


def _find_node_for_shell(builder, nodes: dict, obj):
    """Resolve a PS2_SHELL object to its exact scene node, verifying geom_nr against duplicate sibling names."""
    path = obj.obm.ps2_source.rsplit("#", 1)[0].lower()
    want_geom = int(obj.obm.ps2_geom_nr)
    node = nodes.get(path)
    if node is not None and node.compiled is not None and (want_geom < 0 or int(node.compiled.geom_nr) == want_geom):
        return node, path
    if want_geom >= 0:
        paths = None
        for _, cand in builder.root.walk():
            if cand.compiled is not None and int(cand.compiled.geom_nr) == want_geom:
                if paths is None:
                    from tools.port.scene import build_scene as scene
                    paths = scene.node_paths(builder.root)
                return cand, paths[id(cand)].lower()
    return None, path


def _apply_phase2_shell_and_route_patches(context, builder) -> tuple[bool, list[tuple[int, int]]]:
    """Apply Phase 2A (edited/deleted PS2 building shells) and Phase 2B (edited stock guard patrols)
    directly onto the live Glacier SceneBuilder before saving.

    Returns (changed, new_colliders) where new_colliders is a list of (new_prim_head, coli_tree_index)
    whose lColiId must be finalized AFTER all room OCT bound trees are rebuilt and original offsets remapped.
    """
    from tools.port.editor import variant, viewport
    from tools.port.scene import build_scene as scene, gltf_level, oct as octree, prm

    nodes = scene.path_index(builder.root)
    matrices = {id(n): m for n, m in viewport.world_matrices(builder)}
    changed = False
    new_colliders: list[tuple[int, int]] = []
    depsgraph = context.evaluated_depsgraph_get()

    # Phase 2B: Stock campaign guard patrol waypoint edits (delta-only so untouched patrols stay byte-identical)
    patched_wps: set[str] = set()
    for obj in context.scene.objects:
        if obj.obm.role != "PS2_GUARD" or obj.obm.patrol_curve is None:
            continue
        if not _has_phase2_patrol_edit(obj):
            continue
        try:
            wp_paths = json.loads(obj.obm.ps2_route_paths_json or "[]")
        except Exception:
            wp_paths = []
        if not wp_paths:
            continue
        try:
            orig_pts = json.loads(obj.obm.ps2_orig_route_pts_json or "[]")
        except Exception:
            orig_pts = []

        cur_pts = _extract_curve_points_glacier(obj.obm.patrol_curve)

        # Patch only waypoints whose position moved > 0.5 cm from their imported baseline
        for idx, (wp_path, gpos) in enumerate(zip(wp_paths, cur_pts)):
            wp_key = wp_path.lower()
            if wp_key in patched_wps:
                continue
            if idx < len(orig_pts) and all(abs(gpos[i] - orig_pts[idx][i]) <= 0.5 for i in range(3)):
                continue
            wp_node = nodes.get(wp_key)
            if wp_node is None or "\\" not in wp_path:
                continue
            parent = nodes.get(wp_path.rsplit("\\", 1)[0].lower())
            if parent is None or id(parent) not in matrices:
                continue
            local_p = variant.local_position(matrices[id(parent)], list(gpos))
            local_t = tuple(local_p)
            scene.set_prop(wp_node.geom.object, "Position", local_t)
            if wp_node.compiled is not None:
                wp_node.compiled.position = len(builder.g.positions)
                builder.g.positions.append(local_t)
            patched_wps.add(wp_key)
            changed = True

        # Update PathFollower loop/pace settings ONLY if actually changed by the user
        gnode = nodes.get(obj.obm.ps2_source.lower())
        if gnode is not None:
            pf = _find_path_follower(gnode)
            if pf is not None:
                if obj.obm.patrol_mode != obj.obm.ps2_orig_patrol_mode:
                    want_type = "LOOPING" if obj.obm.patrol_mode == "loop" else "PINGPONG"
                    scene.set_prop(pf.object, "m_eType", want_type)
                    changed = True
                if obj.obm.patrol_pace != obj.obm.ps2_orig_patrol_pace:
                    want_walk = obj.obm.patrol_pace != "run"
                    scene.set_prop(pf.object, "m_bUseWalk", want_walk)
                    changed = True

    # Phase 2A: PS2 Building Shell safe per-instance delete & multi-material vertex-level .PRM/.OCT rebuild
    for obj in context.scene.objects:
        if obj.obm.role != "PS2_SHELL" or not obj.obm.ps2_source:
            continue
        if not obj.obm.ps2_deleted and not obj.obm.ps2_mesh_dirty:
            continue
        node, path = _find_node_for_shell(builder, nodes, obj)
        room = nodes.get(obj.obm.ps2_room_path.lower()) if obj.obm.ps2_room_path else None
        if node is None or not node.compiled or room is None or id(room) not in builder.old_block_of:
            continue

        group = builder.old_block_of[id(room)]
        tree = group[0]
        ref = builder.old_ref_of.get(id(node.compiled))

        if obj.obm.ps2_deleted:
            node.compiled.prim = 0
            scene.set_prop(node.geom.object, "Prim", 0)
            if tree and ref is not None:
                kept = [o for o in tree.objects if o.id != ref]
                group[0] = octree.build_nodes(tree.origin, tree.scale, kept) if kept else None
            changed = True
            continue

        if obj.obm.ps2_mesh_dirty:
            # Extract edited Blender mesh triangles grouped by material slot in node's parent Glacier space
            parent_path = path.rsplit("\\", 1)[0] if "\\" in path else ""
            parent_node = nodes.get(parent_path) if parent_path else room
            pworld = matrices.get(id(parent_node), matrices[id(room)])
            rworld = matrices[id(room)]

            try:
                subprims_meta = json.loads(obj.obm.ps2_subprims_json or "[]")
            except Exception:
                subprims_meta = []

            fallback_meta = {
                "tex_id": 0,
                "draw_mode": gltf_level.DRAW_BASE,
                "coli_bits": 0x62,
                "cutoff": 0,
            }
            if node.compiled.prim:
                try:
                    orig_rec = prm.record(builder.prims, node.compiled.prim)
                    fallback_meta = {
                        "tex_id": int(orig_rec.get("lTextureId", 0)),
                        "draw_mode": int(orig_rec.get("lDrawMode", gltf_level.DRAW_BASE)),
                        "coli_bits": int(orig_rec.get("lColiBits", 0x62)),
                        "cutoff": int(orig_rec.get("lAlphaCutoff", 0)),
                    }
                except Exception:
                    pass

            eval_obj = obj.evaluated_get(depsgraph)
            mesh = eval_obj.to_mesh()
            try:
                mesh.calc_loop_triangles()
                mw = eval_obj.matrix_world
                uv_layer = mesh.uv_layers.active.data if mesh.uv_layers.active else None
                col_attr = mesh.color_attributes.get("Col")
                if col_attr is not None and col_attr.domain != "CORNER":
                    col_attr = None

                tris_by_slot: dict[int, list] = {}
                pts_room_local = []
                for lt in mesh.loop_triangles:
                    tri_v = []
                    for li in lt.loops:
                        vi = mesh.loops[li].vertex_index
                        wp_b = mw @ mesh.vertices[vi].co
                        wp_g = coords.blender_to_glacier(wp_b)
                        pts_room_local.append(variant.local_position(rworld, list(wp_g)))
                        lp = variant.local_position(pworld, list(wp_g))
                        uv = (uv_layer[li].uv.x, 1.0 - uv_layer[li].uv.y) if uv_layer else (0.0, 0.0)
                        if col_attr is not None:
                            rgba = col_attr.data[li].color
                            col = (
                                max(0, min(255, round(float(rgba[0]) * 255.0))),
                                max(0, min(255, round(float(rgba[1]) * 255.0))),
                                max(0, min(255, round(float(rgba[2]) * 255.0))),
                                max(0, min(255, round(float(rgba[3]) * 255.0))),
                            )
                        else:
                            col = (0x80, 0x80, 0x80, 0x80)
                        tri_v.append((lp, uv, col))
                    # Flip winding back from Blender to Glacier
                    tris_by_slot.setdefault(int(lt.material_index), []).append((tri_v[0], tri_v[2], tri_v[1]))
            finally:
                eval_obj.to_mesh_clear()

            if not tris_by_slot:
                continue

            # Emit one linked static prim chain across all material slots, preserving texture, draw mode & coli bits
            all_handles = []
            for slot_idx in sorted(tris_by_slot.keys()):
                meta = subprims_meta[slot_idx] if slot_idx < len(subprims_meta) else fallback_meta
                handles = gltf_level.add_static_prims(
                    builder.prims,
                    tris_by_slot[slot_idx],
                    (0.0, 0.0, 0.0),
                    int(meta.get("tex_id", fallback_meta["tex_id"])),
                    int(meta.get("draw_mode", fallback_meta["draw_mode"])),
                    int(meta.get("cutoff", fallback_meta["cutoff"])),
                    int(meta.get("coli_bits", fallback_meta["coli_bits"])),
                )
                all_handles.extend(handles)
            if not all_handles:
                continue
            prm.chain_bounds(builder.prims, all_handles)
            new_head = prm.link(builder.prims, all_handles)

            node.compiled.prim = new_head
            scene.set_prop(node.geom.object, "Prim", new_head)
            zero_pos = (0.0, 0.0, 0.0)
            ident_mat = tuple(scene.IDENTITY)
            scene.set_prop(node.geom.object, "Position", zero_pos)
            scene.set_prop(node.geom.object, "Matrix", ident_mat)
            node.compiled.position = len(builder.g.positions)
            builder.g.positions.append(zero_pos)
            node.compiled.matrix = len(builder.g.matrices)
            builder.g.matrices.append(ident_mat)

            # Append collision tree now, but finalize lColiId AFTER all room bound trees are rebuilt
            chain = scene.strips_of_prim(builder.prims, new_head)
            if chain:
                coli_idx = len(builder.old_oct.coli_trees)
                strips, coli = octree.build_coli_tree_for_chain(chain, len(builder.old_oct.substrips))
                builder.old_oct.substrips.extend(strips)
                builder.old_oct.coli_trees.append(octree.ColiTree(coli))
                new_colliders.append((new_head, coli_idx))

            # Update enclosing room's OCT bound tree for this ref using ROOM-LOCAL Glacier coords
            if tree and ref is not None and pts_room_local:
                lo = tuple(min(p[i] for p in pts_room_local) for i in range(3))
                hi = tuple(max(p[i] for p in pts_room_local) for i in range(3))
                qlo, qhi = octree.quantise_bounds(tree.origin, tree.scale, lo, hi)
                qlo = tuple(max(1, min(65533, v)) for v in qlo)
                qhi = tuple(max(qlo[i] + 1, min(65534, qhi[i])) for i in range(3))
                kept = [o for o in tree.objects if o.id != ref]
                kept.append(octree.TreeObject(ref, qlo, qhi))
                group[0] = octree.build_nodes(tree.origin, tree.scale, kept)
            changed = True

    return changed, new_colliders


def _export_added_mesh_as_embedded_glb(context, obj) -> tuple[str, str, str, dict, tuple[float, float, float], float]:
    """Export a newly added Blender mesh into a base64-encoded .glb entry for variant.py.

    Evaluates modifiers, parent hierarchy, non-uniform scale, and quaternion/axis-angle/Euler
    rotations into a temporary mesh with world translation & Z-yaw factored out cleanly, so
    variant.py's placement + yaw rotation lands every vertex at its exact Blender world position.
    Returns (asset_name, key, b64_glb, dims_cm, anchor_glacier_xyz, yaw_deg).
    """
    from tools.port.editor import imported

    prev_sel = list(context.selected_objects)
    prev_active = context.view_layer.objects.active
    vl_names = set(context.view_layer.objects.keys())

    depsgraph = context.evaluated_depsgraph_get()
    eval_obj = obj.evaluated_get(depsgraph)
    mw = obj.matrix_world.copy()
    yaw_deg = coords.ps2_yaw_from_object(obj)
    rz = math.radians(yaw_deg)

    # Bake full world transform minus world translation and world Z-yaw into a clean temporary mesh
    tmp_mesh = bpy.data.meshes.new_from_object(eval_obj)
    rot_cancel = Matrix.Rotation(-rz, 4, "Z")
    bake_mat = rot_cancel @ Matrix.Translation(-mw.translation) @ mw
    tmp_mesh.transform(bake_mat)
    tmp_mesh.update()

    # Compute the bottom-center of tmp_mesh (matching imported.read_model's recentering)
    # and map it back into world coordinates so variant.py places vertices identically to Blender!
    if tmp_mesh.vertices:
        xs = [v.co.x for v in tmp_mesh.vertices]
        ys = [v.co.y for v in tmp_mesh.vertices]
        zs = [v.co.z for v in tmp_mesh.vertices]
        c_local = Vector(((min(xs) + max(xs)) * 0.5, (min(ys) + max(ys)) * 0.5, min(zs)))
        fallback_size = [
            max(10.0, (max(xs) - min(xs)) * 100.0),
            max(10.0, (max(zs) - min(zs)) * 100.0),
            max(10.0, (max(ys) - min(ys)) * 100.0),
        ]
    else:
        c_local = Vector((0.0, 0.0, 0.0))
        fallback_size = [100.0, 100.0, 100.0]
    anchor_world_b = mw.translation + (Matrix.Rotation(rz, 4, "Z") @ c_local)
    anchor_g = coords.blender_to_glacier(anchor_world_b)

    tmp_obj = bpy.data.objects.new(f"__obm_tmp_{obj.name}"[:60], tmp_mesh)
    context.scene.collection.objects.link(tmp_obj)

    with tempfile.TemporaryDirectory(prefix="obm-prop-") as tmp:
        glb_path = Path(tmp) / "prop.glb"
        try:
            bpy.ops.object.select_all(action="DESELECT")
            tmp_obj.select_set(True)
            context.view_layer.objects.active = tmp_obj
            with builder_custom.temporary_png_textures([tmp_obj]):
                bpy.ops.export_scene.gltf(
                    filepath=str(glb_path),
                    export_format="GLB",
                    use_selection=True,
                    export_apply=True,
                    export_yup=True,
                    export_texcoords=True,
                    export_normals=True,
                    export_materials="EXPORT",
                    export_image_format="AUTO",
                )
        finally:
            bpy.data.objects.remove(tmp_obj, do_unlink=True)
            bpy.data.meshes.remove(tmp_mesh, do_unlink=True)
            bpy.ops.object.select_all(action="DESELECT")
            for o in prev_sel:
                if o.name in vl_names:
                    o.select_set(True)
            if prev_active and prev_active.name in vl_names:
                context.view_layer.objects.active = prev_active

        cache_dir = Path(tmp) / "cache"
        cache_dir.mkdir(parents=True, exist_ok=True)
        key, b64_glb, entry = imported.import_file(glb_path, cache_dir)
        asset_name = f"blender_{builder_custom._sanitize_ident(obj.name)}"[:48]
        # imported.read_model returns size = [X_length, Y_height, Z_width] in cm
        size = entry.get("size") or fallback_size
        dims = {"length": float(size[0]), "height": float(size[1]), "width": float(size[2])}
        return asset_name, key, b64_glb, dims, anchor_g, yaw_deg


def validate_campaign_scene(context) -> list[dict]:
    """Validate a Campaign-mode Blender scene for mismatches, broken links, and unsupported roles."""
    context.view_layer.update()
    scene = context.scene
    obm_s = scene.obm
    issues: list[dict] = []

    if obm_s.ps2_imported_mission and obm_s.ps2_imported_mission != obm_s.mission_code:
        issues.append({
            "severity": "error",
            "object": "",
            "message": (
                f"Scene was imported from {obm_s.ps2_imported_mission}, but Mission is set to "
                f"{obm_s.mission_code}. Switch Mission back or re-import."
            ),
        })

    for obj in scene.objects:
        if not obj.visible_get():
            continue
        role = obj.obm.role
        if role in ("START", "EXIT", "TARGET"):
            issues.append({
                "severity": "warning",
                "object": obj.name,
                "message": f"{role} marker '{obj.name}' is ignored in Campaign Edit mode (only used in Custom Level mode).",
            })
        elif role == "PS2_GUARD" and obj.obm.ps2_source and not obj.obm.ps2_is_guard:
            gx, gy, gz = coords.blender_to_glacier(obj.matrix_world.translation)
            ox, oy, oz = coords.blender_to_glacier(obj.obm.ps2_orig_loc)
            if abs(gx - ox) > 0.5 or abs(gy - oy) > 0.5 or abs(gz - oz) > 0.5:
                issues.append({
                    "severity": "warning",
                    "object": obj.name,
                    "message": f"'{obj.name}' is a non-guard campaign actor; moving its spawn is skipped on export.",
                })
        elif role == "TRIGGER":
            eff = builder_custom._TRIGGER_EFFECT_MAP.get(obj.obm.trigger_effect, "info")
            linked = obj.obm.linked_target
            if eff == "light_toggle" and (linked is None or linked.obm.role != "LIGHT"):
                issues.append({
                    "severity": "error",
                    "object": obj.name,
                    "message": f"Trigger '{obj.name}' (Toggle Light) requires a linked LIGHT object.",
                })
            elif eff == "unlock" and (linked is None or linked.obm.role != "PS2_DOOR"):
                issues.append({
                    "severity": "error",
                    "object": obj.name,
                    "message": f"Trigger '{obj.name}' (Unlock Door) requires a linked PS2_DOOR.",
                })
        elif role == "SOUND" and obj.obm.sound_preset == "wav":
            wav_path = repo_bridge._resolve_blender_path(obj.obm.sound_wav)
            if wav_path is None or not wav_path.is_file():
                issues.append({
                    "severity": "error",
                    "object": obj.name,
                    "message": f"Sound '{obj.name}' uses Custom WAV but file does not exist.",
                })

    scene.obm.diagnostics_json = json.dumps(issues)
    return issues


def build_campaign_mod(context, mod_dir: Path, iso: Path, start_override=None) -> dict:
    """Compile all Blender campaign edits (Phase 1D + 2A + 2B) into a playable Open Blood Money mod."""
    repo_bridge.ensure_sys_path(context)
    from tools.port.editor import missions, variant
    from tools.port.scene import build_scene as scene_mod, gms, oct as octree, prm, prp

    context.view_layer.update()
    ops_create.ensure_object_mode(context)

    issues = validate_campaign_scene(context)
    errors = [i for i in issues if i["severity"] == "error"]
    if errors:
        raise ValueError("; ".join(e["message"] for e in errors[:4]))

    scene = context.scene
    mission = scene.obm.mission_code
    project = builder_custom._build_runtime_project_dict(context, include_custom_actors=False)
    project["mode"] = "campaign-patch"
    project["mission"] = mission
    project["models"] = {}
    project["modelSources"] = {}
    project.pop("briefing", None)
    project["objects"] = [o for o in project["objects"] if o["kind"] != "Room"]

    state_map = {"IDS_CLOSED": "Closed", "IDS_OPEN": "Open", "IDS_LOCKED": "Locked"}
    pick_map = {0: "None", 1: "Easy", 2: "Hard"}
    used_asset_ids: set[str] = set()

    # Collect PS2 doors, props, guards, newly added guards/workers, and newly added Blender meshes
    for obj in scene.objects:
        role = obj.obm.role
        if role == "PS2_DOOR" and obj.obm.ps2_source:
            gx, gy, gz = coords.blender_to_glacier(obj.matrix_world.translation)
            yaw = coords.ps2_yaw_from_object(obj)
            ox, oy, oz = coords.blender_to_glacier(obj.obm.ps2_orig_loc)
            moved = (
                abs(gx - ox) > 0.5 or abs(gy - oy) > 0.5 or abs(gz - oz) > 0.5
                or abs(coords.wrap_deg(yaw - obj.obm.ps2_orig_yaw)) > 0.25
                or obj.obm.ps2_deleted
            )
            if moved:
                project["objects"].append({
                    "id": builder_custom._stable_id(obj.name),
                    "name": obj.name[:64],
                    "kind": "Mission door",
                    "source": obj.obm.ps2_source,
                    "x": round(gx, 2),
                    "y": round(gy, 2),
                    "z": round(gz, 2),
                    "yaw": yaw,
                    "hidden": bool(obj.obm.ps2_deleted),
                })
            door_changed = (
                obj.obm.door_initial_state != obj.obm.ps2_orig_door_state
                or int(obj.obm.door_lockpick) != int(obj.obm.ps2_orig_door_lockpick)
                or bool(obj.obm.door_auto_close) != bool(obj.obm.ps2_orig_door_auto_close)
                or obj.obm.door_swing != obj.obm.ps2_orig_door_swing
            )
            if not obj.obm.ps2_deleted and door_changed:
                project.setdefault("doorOverrides", {})[obj.obm.ps2_source] = {
                    "initial": state_map.get(obj.obm.door_initial_state, "Closed"),
                    "swing": obj.obm.door_swing or "Away from operator",
                    "pick": pick_map.get(int(obj.obm.door_lockpick), "None"),
                    "autoClose": bool(obj.obm.door_auto_close),
                }
        elif role == "PS2_PROP" and obj.obm.ps2_source:
            gx, gy, gz = coords.blender_to_glacier(obj.matrix_world.translation)
            yaw = coords.ps2_yaw_from_object(obj)
            ox, oy, oz = coords.blender_to_glacier(obj.obm.ps2_orig_loc)
            moved = (
                abs(gx - ox) > 0.5 or abs(gy - oy) > 0.5 or abs(gz - oz) > 0.5
                or abs(coords.wrap_deg(yaw - obj.obm.ps2_orig_yaw)) > 0.25
                or obj.obm.ps2_deleted
            )
            if moved:
                project["objects"].append({
                    "id": builder_custom._stable_id(obj.name),
                    "name": obj.name[:64],
                    "kind": "Mission prop",
                    "source": obj.obm.ps2_source,
                    "x": round(gx, 2),
                    "y": round(gy, 2),
                    "z": round(gz, 2),
                    "yaw": yaw,
                    "hidden": bool(obj.obm.ps2_deleted),
                })
        elif role == "PS2_GUARD" and obj.obm.ps2_source and obj.obm.ps2_is_guard and obj.visible_get():
            gx, gy, gz = coords.blender_to_glacier(obj.matrix_world.translation)
            yaw = coords.marker_yaw_from_object(obj)
            ox, oy, oz = coords.blender_to_glacier(obj.obm.ps2_orig_loc)
            if (
                abs(gx - ox) > 0.5 or abs(gy - oy) > 0.5 or abs(gz - oz) > 0.5
                or abs(coords.wrap_deg(yaw - obj.obm.ps2_orig_yaw)) > 0.5
            ):
                project["objects"].append({
                    "id": builder_custom._stable_id(obj.name),
                    "name": obj.name[:64],
                    "kind": "Mission guard",
                    "source": obj.obm.ps2_source.lower(),
                    "x": round(gx, 2),
                    "y": round(gy, 2),
                    "z": round(gz, 2),
                    "yaw": yaw,
                })
        elif role in ("GUARD", "WORKER") and obj.visible_get():
            gx, gy, gz = coords.blender_to_glacier(obj.matrix_world.translation)
            yaw = coords.marker_yaw_from_object(obj)
            pts = builder_custom.extract_patrol_points(obj)
            item = {
                "id": builder_custom._stable_id(obj.name),
                "name": obj.name[:64],
                "kind": "Worker" if role == "WORKER" else "Guard",
                "template": "worker" if role == "WORKER" else obj.obm.actor_template,
                "x": round(gx, 2),
                "y": round(gy, 2),
                "z": round(gz, 2),
                "yaw": yaw,
                "patrolMode": obj.obm.patrol_mode,
                "pace": obj.obm.patrol_pace,
                "route": [[round(p[0], 2), round(p[1], 2), round(p[2], 2)] for p in pts],
            }
            try:
                sa = json.loads(obj.obm.patrol_stop_actions_json or "{}")
                if sa and pts:
                    item["stopActions"] = sa
            except Exception:
                pass
            project["objects"].append(item)
        elif role in ("NONE", "MESH") and obj.type == "MESH" and obj.visible_get():
            if obj.name.startswith("PS2_Navmesh_") or obj.name == "OBM_Scale_Agent47":
                continue
            # Newly added Blender mesh in a campaign mission!
            base_asset_id, key, b64_glb, record, anchor_g, yaw = _export_added_mesh_as_embedded_glb(context, obj)
            asset_id = base_asset_id
            suffix = 2
            while asset_id.casefold() in used_asset_ids:
                asset_id = f"{base_asset_id[:43]}_{suffix}"
                suffix += 1
            used_asset_ids.add(asset_id.casefold())
            project["models"][asset_id] = key
            project["modelSources"][key] = b64_glb
            gx, gy, gz = anchor_g
            project["objects"].append({
                "id": builder_custom._stable_id(obj.name),
                "name": obj.name[:64],
                "kind": "Prop",
                "asset": asset_id,
                "x": round(gx, 2),
                "y": round(gy, 2),
                "z": round(gz, 2),
                "yaw": yaw,
                "length": max(10.0, min(5000.0, round(record["length"], 1))),
                "width": max(10.0, min(5000.0, round(record["width"], 1))),
                "height": max(10.0, min(5000.0, round(record["height"], 1))),
                "collision": "mesh" if obj.obm.collide else "visual",
            })

    # Check if we actually have a Phase 2A (shell edit/delete) or Phase 2B (edited stock guard route) delta
    has_phase2 = any(
        (o.obm.role == "PS2_SHELL" and (o.obm.ps2_deleted or o.obm.ps2_mesh_dirty))
        or _has_phase2_patrol_edit(o)
        for o in scene.objects
    )

    mod_dir = Path(mod_dir)
    mod_dir.parent.mkdir(parents=True, exist_ok=True)
    staging = mod_dir.parent / f".{mod_dir.name}.staging-{os.getpid()}"
    if staging.exists():
        shutil.rmtree(staging)
    staging.mkdir(parents=True, exist_ok=True)

    try:
        if not has_phase2:
            variant.build(iso, project, staging, start=list(start_override) if start_override else None)
        else:
            # Hook into variant.read_scene so Phase 2A/2B patches apply cleanly even if project["objects"] is empty!
            orig_read_scene = variant.read_scene

            def _read_scene_with_phase2(iso_path, m_code="M01"):
                builder = orig_read_scene(iso_path, m_code)
                orig_offsets = builder.old_oct.coli_tree_offsets()
                p2_changed, new_colliders = _apply_phase2_shell_and_route_patches(context, builder)
                if p2_changed:
                    final_offsets = builder.old_oct.coli_tree_offsets()
                    variant.update_collision_offsets(builder, orig_offsets, final_offsets)
                    for new_head, coli_idx in new_colliders:
                        rec = prm.record(builder.prims, new_head)
                        rec["lColiId"] = final_offsets[coli_idx] + 5
                        prm.set_record(builder.prims, new_head, rec)
                    builder.p.root = scene_mod.rebuild_prp(builder.root)
                    builder.raw.update(
                        GMS=gms.write(builder.g),
                        PRP=prp.write(builder.p),
                        OCT=octree.write(builder.old_oct),
                        PRM=prm.write(builder.prims),
                    )
                return builder

            variant.read_scene = _read_scene_with_phase2
            try:
                variant.build(iso, project, staging, start=list(start_override) if start_override else None)
            finally:
                variant.read_scene = orig_read_scene

        builder_custom._swap_dir_atomically(staging, mod_dir)
    except Exception:
        if staging.exists():
            shutil.rmtree(staging, ignore_errors=True)
        raise

    manifest = json.loads((mod_dir / "mod.json").read_bytes())
    info = missions.mission_info(mission)
    return {
        "mod_id": manifest["id"],
        "out_dir": mod_dir,
        "mission_slot": info.get("slot", 13),
    }


class OBM_OT_import_ps2_mission(bpy.types.Operator):
    bl_idname = "obm.import_ps2_mission"
    bl_label = "Import PS2 Mission from ISO"
    bl_description = "Import any of the 14 PS2 Hitman: Blood Money missions (architecture, doors, props, guards, stock patrols, navmesh)"
    bl_options = {"REGISTER", "UNDO"}

    def invoke(self, context, event):
        if len(context.scene.objects) > 0:
            return context.window_manager.invoke_confirm(self, event)
        return self.execute(context)

    def execute(self, context):
        try:
            res = import_ps2_mission(context, context.scene.obm.mission_code)
            self.report({"INFO"}, res["summary"])
            return {"FINISHED"}
        except Exception as exc:
            self.report({"ERROR"}, str(exc))
            return {"CANCELLED"}


CLASSES = (
    OBM_OT_import_ps2_mission,
)


def register():
    for cls in CLASSES:
        bpy.utils.register_class(cls)


def unregister():
    for cls in reversed(CLASSES):
        bpy.utils.unregister_class(cls)
