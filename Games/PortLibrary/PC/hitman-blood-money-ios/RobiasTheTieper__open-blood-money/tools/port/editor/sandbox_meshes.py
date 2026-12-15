"""Procedural 3D meshes for Hitman stealth sandbox, accident, and elevator entities.

Bakes real, visible, multi-part 3D geometry into both:
  1. Campaign-patch builds (.PRM + ZSTDOBJ nodes in variant.compose)
  2. New-world custom builds (.GLB meshes in gallery.add_static_objects)
"""

import math

from tools.port.scene import prm, tex

# Palette of flat shaded RGBA colors for procedural sandbox props
PALETTE = {
    "cloth_main": (62, 118, 152, 255),
    "cloth_accent": (215, 224, 232, 255),
    "cam_body": (48, 54, 62, 255),
    "cam_mount": (92, 98, 106, 255),
    "cam_lens": (215, 48, 48, 255),
    "crate_wood": (132, 92, 54, 255),
    "crate_trim": (86, 58, 32, 255),
    "dumpster_green": (46, 98, 72, 255),
    "dumpster_lid": (32, 38, 42, 255),
    "closet_steel": (98, 108, 118, 255),
    "closet_trim": (58, 66, 74, 255),
    "freezer_white": (218, 224, 228, 255),
    "metal_dark": (66, 72, 78, 255),
    "metal_light": (162, 168, 174, 255),
    "brass": (196, 156, 68, 255),
    "hazard_yellow": (218, 174, 46, 255),
    "alert_red": (204, 48, 44, 255),
    "vcr_black": (30, 34, 40, 255),
    "led_green": (58, 206, 112, 255),
    "glass_amber": (206, 154, 58, 255),
    "water_blue": (72, 146, 198, 255),
}

SOLID_SANDBOX_KINDS = {"Container"}


def _box_part(x0, y0, z0, x1, y1, z1, color_key):
    """Return a local-space axis-aligned box primitive dict."""
    return dict(lo=(min(x0, x1), min(y0, y1), min(z0, z1)),
                hi=(max(x0, x1), max(y0, y1), max(z0, z1)),
                color=color_key)


def _box_mesh_data(lo, hi):
    x0, y0, z0 = lo
    x1, y1, z1 = hi
    corners = [
        (x0, y0, z0), (x1, y0, z0), (x1, y0, z1), (x0, y0, z1),
        (x0, y1, z0), (x1, y1, z0), (x1, y1, z1), (x0, y1, z1),
    ]
    faces = (
        ((0, 3, 2, 1), (0, -1, 0)),
        ((4, 5, 6, 7), (0, 1, 0)),
        ((0, 1, 5, 4), (0, 0, -1)),
        ((1, 2, 6, 5), (1, 0, 0)),
        ((2, 3, 7, 6), (0, 0, 1)),
        ((3, 0, 4, 7), (-1, 0, 0)),
    )
    positions, normals, uvs, tris = [], [], [], []
    for idx, n in faces:
        base = len(positions)
        for i in idx:
            positions.append(corners[i])
            normals.append(n)
        uvs.extend(((0.0, 0.0), (1.0, 0.0), (1.0, 1.0), (0.0, 1.0)))
        tris.extend(((base, base + 1, base + 2), (base, base + 2, base + 3)))
    return positions, normals, uvs, tris


def entity_parts(item):
    """Return list of colored local-space box primitives describing the entity's 3D mesh."""
    kind = item.get("kind")
    parts = []

    if kind == "Disguise":
        parts.append(_box_part(-26, 0, -18, 26, 14, 18, "cloth_main"))
        parts.append(_box_part(-14, 14, -12, 14, 18, 12, "cloth_accent"))
        parts.append(_box_part(-4, 14, -16, 4, 19, 14, "alert_red"))

    elif kind == "SecurityCamera":
        # Mounting bracket + arm + body facing +Z (yaw=0)
        parts.append(_box_part(-8, -8, -28, 8, 8, -22, "cam_mount"))
        parts.append(_box_part(-4, -4, -22, 4, 4, -8, "cam_mount"))
        parts.append(_box_part(-10, -8, -8, 10, 8, 16, "cam_body"))
        parts.append(_box_part(-6, -5, 16, 6, 5, 22, "cam_lens"))
        parts.append(_box_part(-3, 8, 4, 3, 10, 12, "led_green"))

    elif kind == "Container":
        style = item.get("style", "Crate")
        if style == "Dumpster":
            parts.append(_box_part(-92, 0, -50, 92, 102, 50, "dumpster_green"))
            parts.append(_box_part(-95, 102, -52, 95, 114, 52, "dumpster_lid"))
            parts.append(_box_part(-96, 86, -53, 96, 94, 53, "metal_dark"))
        elif style == "Closet":
            parts.append(_box_part(-52, 0, -32, 52, 212, 32, "closet_steel"))
            parts.append(_box_part(-2, 10, 31, 2, 204, 34, "closet_trim"))
            parts.append(_box_part(-12, 95, 32, -6, 125, 36, "metal_light"))
            parts.append(_box_part(6, 95, 32, 12, 125, 36, "metal_light"))
        elif style == "Freezer":
            parts.append(_box_part(-86, 0, -42, 86, 86, 42, "freezer_white"))
            parts.append(_box_part(-88, 86, -44, 88, 96, 44, "metal_light"))
            parts.append(_box_part(-24, 88, 42, 24, 94, 47, "metal_dark"))
        else:  # Crate
            parts.append(_box_part(-86, 0, -46, 86, 86, 46, "crate_wood"))
            parts.append(_box_part(-90, 84, -48, 90, 94, 48, "crate_trim"))
            parts.append(_box_part(-90, 0, -48, -76, 84, 48, "crate_trim"))
            parts.append(_box_part(76, 0, -48, 90, 84, 48, "crate_trim"))

    elif kind == "Climbable":
        h = float(item.get("height", 340))
        w = float(item.get("width", 90))
        half = max(20.0, w / 2.0)
        ctype = item.get("climbType", "Ladder")
        if ctype == "Drainpipe":
            parts.append(_box_part(-8, 0, -8, 8, h, 8, "metal_dark"))
            y = 40.0
            while y < h - 10:
                parts.append(_box_part(-12, y - 4, -14, 12, y + 4, 10, "metal_light"))
                y += 90.0
        elif ctype in ("Balcony", "Window"):
            parts.append(_box_part(-half, 0, -6, half, 12, 6, "brass"))
            parts.append(_box_part(-half, h - 12, -6, half, h, 6, "brass"))
            parts.append(_box_part(-half, 0, -4, -half + 6, h, 4, "metal_dark"))
            parts.append(_box_part(half - 6, 0, -4, half, h, 4, "metal_dark"))
        else:  # Ladder
            parts.append(_box_part(-half, 0, -5, -half + 7, h, 5, "brass"))
            parts.append(_box_part(half - 7, 0, -5, half, h, 5, "brass"))
            y = 32.0
            while y < h - 10:
                parts.append(_box_part(-half + 6, y - 3, -3, half - 6, y + 3, 3, "metal_light"))
                y += 35.0

    elif kind == "Device":
        dtype = item.get("deviceType", "FuseBox")
        if dtype == "VCR":
            parts.append(_box_part(-28, 0, -20, 28, 18, 20, "vcr_black"))
            parts.append(_box_part(-18, 7, 19, 8, 12, 22, "metal_dark"))
            parts.append(_box_part(14, 10, 19, 22, 14, 22, "led_green"))
            parts.append(_box_part(14, 4, 19, 22, 8, 22, "alert_red"))
        elif dtype == "KeycardReader":
            parts.append(_box_part(-10, 105, -5, 10, 138, 6, "vcr_black"))
            parts.append(_box_part(-6, 126, 6, 6, 133, 8, "led_green"))
            parts.append(_box_part(-7, 110, 6, 7, 122, 8, "metal_light"))
        elif dtype == "SabotageRig":
            parts.append(_box_part(-20, 0, -18, 20, 44, 18, "hazard_yellow"))
            parts.append(_box_part(-14, 44, -12, 14, 54, 12, "metal_dark"))
            parts.append(_box_part(-18, 54, -4, 18, 60, 4, "alert_red"))
        elif dtype == "AlarmPanel":
            parts.append(_box_part(-12, 110, -5, 12, 142, 6, "alert_red"))
            parts.append(_box_part(-6, 118, 6, 6, 134, 10, "freezer_white"))
        else:  # FuseBox
            parts.append(_box_part(-22, 95, -10, 22, 155, 10, "closet_steel"))
            parts.append(_box_part(-18, 144, 10, 18, 152, 12, "hazard_yellow"))
            parts.append(_box_part(18, 115, -4, 28, 136, 4, "alert_red"))

    elif kind == "Accident":
        atype = item.get("accidentType", "FallingRig")
        if atype == "FallingRig":
            dh = float(item.get("dropHeight", 280))
            parts.append(_box_part(-4, dh, -4, 4, dh + 70, 4, "metal_dark"))
            parts.append(_box_part(-48, dh - 14, -48, 48, dh, 48, "brass"))
            parts.append(_box_part(-56, dh - 24, -10, 56, dh - 14, 10, "hazard_yellow"))
            parts.append(_box_part(-10, dh - 24, -56, 10, dh - 14, 56, "hazard_yellow"))
        elif atype == "PoisonSpot":
            parts.append(_box_part(-8, 76, -8, 8, 96, 8, "glass_amber"))
            parts.append(_box_part(-4, 96, -4, 4, 106, 4, "freezer_white"))
            parts.append(_box_part(-22, 0, -22, 22, 76, 22, "crate_trim"))
        elif atype == "PushLedge":
            parts.append(_box_part(-70, 86, -4, 70, 96, 4, "brass"))
            parts.append(_box_part(-66, 0, -4, -58, 86, 4, "metal_dark"))
            parts.append(_box_part(58, 0, -4, 66, 86, 4, "metal_dark"))
        elif atype == "GasLeak":
            parts.append(_box_part(-18, 0, -18, 18, 74, 18, "alert_red"))
            parts.append(_box_part(-10, 74, -10, 10, 86, 10, "brass"))
            parts.append(_box_part(-14, 86, -4, 14, 92, 4, "hazard_yellow"))
        elif atype == "ElectricPuddle":
            parts.append(_box_part(-58, 0, -58, 58, 3, 58, "water_blue"))
            parts.append(_box_part(48, 0, -14, 72, 34, 14, "hazard_yellow"))
            parts.append(_box_part(56, 34, -6, 66, 42, 6, "alert_red"))

    elif kind == "Elevator":
        floors = item.get("floors") or [0, 340]
        lo_y = min(floors) - item.get("y", 0)
        hi_y = max(floors) - item.get("y", 0) + 250
        w = float(item.get("width", 180)) / 2.0
        d = float(item.get("depth", 180)) / 2.0
        # Guide rails along shaft
        parts.append(_box_part(-w, lo_y, -d, -w + 10, hi_y, -d + 10, "metal_dark"))
        parts.append(_box_part(w - 10, lo_y, -d, w, hi_y, -d + 10, "metal_dark"))
        parts.append(_box_part(-w, lo_y, d - 10, -w + 10, hi_y, d, "metal_dark"))
        parts.append(_box_part(w - 10, lo_y, d - 10, w, hi_y, d, "metal_dark"))
        # Cab platform & walls at origin floor
        parts.append(_box_part(-w + 8, 0, -d + 8, w - 8, 10, d - 8, "closet_steel"))
        parts.append(_box_part(-w + 8, 10, -d + 8, w - 8, 235, -d + 16, "closet_trim"))
        parts.append(_box_part(-w + 8, 10, -d + 8, -w + 16, 235, d - 8, "closet_trim"))
        parts.append(_box_part(w - 16, 10, -d + 8, w - 8, 235, d - 8, "closet_trim"))
        # Cab roof with central hatch opening
        parts.append(_box_part(-w + 8, 235, -d + 8, w - 8, 244, -36, "metal_light"))
        parts.append(_box_part(-w + 8, 235, 36, w - 8, 244, d - 8, "metal_light"))
        # Call buttons on each floor
        for fy in floors:
            rel_y = fy - item.get("y", 0)
            parts.append(_box_part(w - 6, rel_y + 108, d - 6, w + 6, rel_y + 132, d + 4, "brass"))

    return parts


def _rotate_xz(pt, yaw_deg):
    rad = math.radians(yaw_deg)
    s, c = math.sin(rad), math.cos(rad)
    return (pt[0] * c - pt[2] * s, pt[1], pt[0] * s + pt[2] * c)


def entity_bounds_world(item):
    """Return world-space (lo, hi) bounding box in cm for octree insertion."""
    parts = entity_parts(item)
    if not parts:
        x, y, z = item["x"], item["y"], item["z"]
        return (x - 40, y, z - 40), (x + 40, y + 80, z + 40)
    yaw = item.get("yaw", 0)
    ox, oy, oz = item["x"], item["y"], item["z"]
    pts = []
    for p in parts:
        x0, y0, z0 = p["lo"]
        x1, y1, z1 = p["hi"]
        for x in (x0, x1):
            for y in (y0, y1):
                for z in (z0, z1):
                    rx, ry, rz = _rotate_xz((x, y, z), yaw)
                    pts.append((ox + rx, oy + ry, oz + rz))
    lo = tuple(min(p[i] for p in pts) for i in range(3))
    hi = tuple(max(p[i] for p in pts) for i in range(3))
    return lo, hi


def _campaign_texture(builder, color_key, cache):
    key = "sandbox_" + color_key
    if key in cache:
        return cache[key]
    rgba = bytes(PALETTE.get(color_key, (160, 160, 160, 255))) * 64
    tid = tex.add_texture(builder.textures, rgba, 8, 8, f"OBM_SB_{color_key}", fmt="rgba32")
    cache[key] = tid
    return tid


def build_campaign_prim(builder, item, texture_cache, solid=False, coli_bits=246):
    """Build a linked .PRM primitive chain for a sandbox/accident/elevator item in a campaign scene."""
    parts = entity_parts(item)
    if not parts:
        return None
    yaw = item.get("yaw", 0)
    handles = []
    coli = coli_bits if solid else 0
    for p in parts:
        positions, normals, uvs, tris = _box_mesh_data(p["lo"], p["hi"])
        rot_pos = [_rotate_xz(pt, yaw) for pt in positions]
        rot_nrm = [_rotate_xz(n, yaw) for n in normals]
        tid = _campaign_texture(builder, p["color"], texture_cache)
        handle = prm.add_mesh(
            builder.prims,
            rot_pos,
            uvs,
            tris,
            normals=rot_nrm,
            colors=[(128, 128, 128, 128)] * len(rot_pos),
            texture_id=tid,
            draw_mode=prm.PRIMDRAWMODE_LIT,
            coli_bits=coli,
        )
        handles.append(handle)
    prm.chain_bounds(builder.prims, handles)
    return prm.link(builder.prims, handles)


def add_gltf_sandbox_meshes(writer, project, materials):
    """Append visible 3D meshes for all Sandbox/Accident/Elevator entities into a new-world GLB writer."""
    from tools.port.editor.gallery import gltf_position
    from tools.port.editor.sandbox import SANDBOX_KINDS

    solids = []
    for item in project["objects"]:
        kind = item.get("kind")
        if kind not in SANDBOX_KINDS:
            continue
        parts = entity_parts(item)
        if not parts:
            continue
        yaw = item.get("yaw", 0)
        ox, oy, oz = item["x"], item["y"], item["z"]
        batches = {}
        for p in parts:
            ckey = "sb_" + p["color"]
            if ckey not in materials:
                rgba = PALETTE.get(p["color"], (160, 160, 160, 255))
                materials[ckey] = writer.add_material(ckey, colour=tuple(v / 255.0 for v in rgba))
            mat = materials[ckey]
            positions, _, uvs, tris = _box_mesh_data(p["lo"], p["hi"])
            pos_list, uv_list, tri_list = batches.setdefault(mat, ([], [], []))
            base = len(pos_list)
            for pt in positions:
                rx, ry, rz = _rotate_xz(pt, yaw)
                pos_list.append(gltf_position((ox + rx, oy + ry, oz + rz)))
            uv_list.extend(uvs)
            tri_list.extend((base + a, base + c, base + b) for a, b, c in tris)
        primitives = [(mat, pos, None, uv, tri) for mat, (pos, uv, tri) in batches.items()]
        mesh = writer.add_mesh(f"Sandbox_{kind}_{item['id']}", primitives)
        is_solid = kind in SOLID_SANDBOX_KINDS
        writer.add_node(f"Sandbox_{kind}_{item['id']}", mesh=mesh, extras=dict(collide=is_solid))
        if is_solid:
            lo, hi = entity_bounds_world(item)
            solids.append(dict(
                name=item["name"], x=(lo[0] + hi[0]) / 2, y=lo[1], z=(lo[2] + hi[2]) / 2,
                yaw=0, length=max(40, hi[0] - lo[0]), width=max(40, hi[2] - lo[2]),
                height=max(40, hi[1] - lo[1]),
            ))
    return solids
