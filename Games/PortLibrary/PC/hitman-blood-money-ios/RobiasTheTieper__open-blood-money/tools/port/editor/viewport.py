from tools.port.scene import build_scene as scene
from tools.port.scene import glb, prm, tex


def world_matrices(builder):
    matrices = [glb.mat_identity()]
    for depth, node in builder.root.walk():
        if not depth:
            continue
        m = scene.get_prop(node.geom.object, "Matrix")
        p = scene.get_prop(node.geom.object, "Position")
        basis = m.value if m else scene.IDENTITY
        offset = p.value if p else [0, 0, 0]
        local = [*basis[6:9], 0, *basis[3:6], 0, *basis[:3], 0, *offset, 1]
        world = glb.mat_mul(matrices[depth - 1], local)
        matrices[depth:] = [world]
        yield node, world


def write_worlds(builder, directory, rooms, excluded, mission_code="M01", interactive_doors=None, interactive_props=None):
    import math
    from tools.port.editor.missions import is_architecture_path
    dump = prm.as_dump(builder.prims)
    records, _ = scene.prm_dump.classify(dump)
    paths = scene.node_paths(builder.root)
    world_of = {id(n): m for n, m in world_matrices(builder)}

    # Build lookup of interactive PS2 doors and props that should be emitted as movable glTF nodes
    # instead of being baked flat into the static room shell mesh.
    door_nodes = list(interactive_doors or [])
    prop_nodes = list(interactive_props or [])
    separated_ids = set(excluded)
    for dnode in door_nodes:
        separated_ids.add(id(dnode))
        if scene.class_of(dnode) != "ZSTDOBJ":
            for child in dnode.children:
                if scene.class_of(child) == "ZSTDOBJ":
                    separated_ids.add(id(child))
    for pnode in prop_nodes:
        separated_ids.add(id(pnode))

    root = {}
    batches = {"world.glb": root}
    prefixes = {}
    for filename, room in rooms.items():
        batches[filename] = {}
        prefixes[room.lower() + "\\"] = batches[filename]
    meshes = {}
    stats = scene.prm_dump.new_stats()

    def decode_prim_chain(handle):
        out = []
        h = handle
        while h in records:
            rec = records[h]
            current = h
            h = rec["lNextPrim"]
            if rec["lType"] not in (0, 6, 7) or rec["lDrawMode"] & prm.PRIMDRAWMODE_HIDDEN:
                continue
            if current not in meshes:
                mesh = scene.prm_dump.decode_subprim(dump, current, stats)
                meshes[current] = ([v["p"] for v in mesh["vertices"]], [v["uv"] for v in mesh["vertices"]], mesh["triangles"])
            vertices, uvs, faces = meshes[current]
            if faces:
                out.append((rec["lTextureId"], vertices, uvs, faces))
        return out

    all_tex_ids = set()
    for node, matrix in world_of.items():
        pass  # world_of keyed by id(node)

    # Static architecture pass
    for node, matrix in world_matrices(builder):
        key = paths[id(node)].lower()
        if id(node) in separated_ids or not is_architecture_path(key, mission_code) or scene.class_of(node) != "ZSTDOBJ":
            continue
        targets = [root]
        if not any(word in node.name.lower() for word in ("ceiling", "cealing", "roof")):
            targets.extend(group for prefix, group in prefixes.items() if key.startswith(prefix))
        for texture, vertices, uvs, faces in decode_prim_chain(node.compiled.prim):
            if texture:
                all_tex_ids.add(texture)
            points = []
            for v in vertices:
                x, y, z = glb.mat_point(matrix, v)
                points.append((x, y, -z))
            for group in targets:
                pos, uv, triangles = group.setdefault(texture, ([], [], []))
                base = len(pos)
                pos.extend(points)
                uv.extend(uvs)
                triangles.extend((base + a, base + c, base + b) for a, b, c in faces)

    # Pre-decode interactive PS2 doors and props so we know every texture ID upfront
    def _local_from_parent(parent_world, child_world, pt):
        wx, wy, wz = glb.mat_point(child_world, pt)
        dx, dy, dz = wx - parent_world[12], wy - parent_world[13], wz - parent_world[14]
        return (
            dx * parent_world[0] + dy * parent_world[1] + dz * parent_world[2],
            dx * parent_world[4] + dy * parent_world[5] + dz * parent_world[6],
            dx * parent_world[8] + dy * parent_world[9] + dz * parent_world[10],
        )

    def _yaw_quat(yaw_deg):
        rad = math.radians(yaw_deg) / 2.0
        return (0.0, math.sin(rad), 0.0, math.cos(rad))

    prim_parts = {}
    door_instances = []
    for dnode in door_nodes:
        if not dnode.compiled or id(dnode) not in world_of:
            continue
        dm = world_of[id(dnode)]
        dkey = paths[id(dnode)].lower()
        yaw = math.degrees(math.atan2(dm[2], dm[0]))
        trans = (dm[12], dm[13], -dm[14])
        rot = _yaw_quat(yaw)
        node_name = f"PS2Door_{dnode.compiled.geom_nr}"
        if scene.class_of(dnode) == "ZSTDOBJ" and dnode.compiled.prim:
            h = dnode.compiled.prim
            if h not in prim_parts:
                parts = decode_prim_chain(h)
                prim_parts[h] = parts
                for t, _, _, _ in parts:
                    if t:
                        all_tex_ids.add(t)
            if prim_parts[h]:
                door_instances.append((node_name, dkey, trans, rot, ("prim", h)))
        else:
            # Multi-panel ZGROUP door: gather child ZSTDOBJ panels in the door's local space
            grouped_parts = []
            for ch in dnode.children:
                if scene.class_of(ch) != "ZSTDOBJ" or not ch.compiled or not ch.compiled.prim or id(ch) not in world_of:
                    continue
                cm = world_of[id(ch)]
                for t, verts, uvs, faces in decode_prim_chain(ch.compiled.prim):
                    if t:
                        all_tex_ids.add(t)
                    local_verts = [_local_from_parent(dm, cm, v) for v in verts]
                    grouped_parts.append((t, local_verts, uvs, faces))
            if grouped_parts:
                door_instances.append((node_name, dkey, trans, rot, ("custom", grouped_parts)))

    prop_instances_data = []
    for pnode in prop_nodes:
        if id(pnode) in excluded or not pnode.compiled or not pnode.compiled.prim or id(pnode) not in world_of:
            continue
        pm = world_of[id(pnode)]
        pkey = paths[id(pnode)].lower()
        yaw = math.degrees(math.atan2(pm[2], pm[0]))
        trans = (pm[12], pm[13], -pm[14])
        rot = _yaw_quat(yaw)
        h = pnode.compiled.prim
        if h not in prim_parts:
            parts = decode_prim_chain(h)
            prim_parts[h] = parts
            for t, _, _, _ in parts:
                if t:
                    all_tex_ids.add(t)
        if prim_parts[h]:
            prop_instances_data.append((f"PS2Prop_{pnode.compiled.geom_nr}", pkey, trans, rot, h))

    textures = tex.images(builder.textures, all_tex_ids - {0})
    images = {k: (glb.png_encode(w, h, rgba), "MASK" if min(rgba[3::4]) < 64 else "OPAQUE")
              for k, (w, h, rgba) in textures.items()}

    for filename, group in batches.items():
        writer = glb.GltfWriter("Open Blood Money level editor")
        mat_cache = {}

        def get_material(texture):
            if texture in mat_cache:
                return mat_cache[texture]
            handle = None
            alpha = "OPAQUE"
            if texture in images:
                png, alpha = images[texture]
                handle = writer.add_texture(str(texture), *textures[texture], png=png)
            mat = writer.add_material(str(texture), handle, alpha_mode=alpha)
            mat_cache[texture] = mat
            return mat

        primitives = []
        for texture, (pos, uv, triangles) in group.items():
            primitives.append((get_material(texture), pos, None, uv, triangles))
        if primitives:
            writer.add_node(mission_code, mesh=writer.add_mesh("Mission architecture", primitives))

        # Add interactive doors & props to world.glb (and matching room GLBs)
        room_prefix = next((pref for pref, grp in prefixes.items() if grp is group), None)
        shared_mesh_ids = {}

        def get_shared_mesh(prim_handle, label):
            if prim_handle in shared_mesh_ids:
                return shared_mesh_ids[prim_handle]
            batches_local = {}
            for t, verts, uvs, faces in prim_parts[prim_handle]:
                pos, uv, tris = batches_local.setdefault(t, ([], [], []))
                base = len(pos)
                pos.extend((x, y, -z) for x, y, z in verts)
                uv.extend(uvs)
                tris.extend((base + a, base + c, base + b) for a, b, c in faces)
            prims = [(get_material(t), pos, None, uv, tris) for t, (pos, uv, tris) in batches_local.items()]
            mid = writer.add_mesh(label, prims)
            shared_mesh_ids[prim_handle] = mid
            return mid

        for node_name, dkey, trans, rot, payload in door_instances:
            if room_prefix is not None and not dkey.startswith(room_prefix):
                continue
            if payload[0] == "prim":
                mid = get_shared_mesh(payload[1], f"DoorMesh_{payload[1]}")
            else:
                batches_local = {}
                for t, verts, uvs, faces in payload[1]:
                    pos, uv, tris = batches_local.setdefault(t, ([], [], []))
                    base = len(pos)
                    pos.extend((x, y, -z) for x, y, z in verts)
                    uv.extend(uvs)
                    tris.extend((base + a, base + c, base + b) for a, b, c in faces)
                prims = [(get_material(t), pos, None, uv, tris) for t, (pos, uv, tris) in batches_local.items()]
                mid = writer.add_mesh(node_name, prims)
            writer.add_node(node_name, mesh=mid, translation=trans, rotation=rot)

        for node_name, pkey, trans, rot, prim_handle in prop_instances_data:
            if room_prefix is not None and not pkey.startswith(room_prefix):
                continue
            mid = get_shared_mesh(prim_handle, f"PropMesh_{prim_handle}")
            writer.add_node(node_name, mesh=mid, translation=trans, rotation=rot)

        writer.write(directory / filename)
