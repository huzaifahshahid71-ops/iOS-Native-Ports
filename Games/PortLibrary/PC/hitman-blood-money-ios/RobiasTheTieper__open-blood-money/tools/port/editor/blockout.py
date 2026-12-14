from tools.port.editor import flights, surfaces
from tools.port.editor.project import authoring_project
from tools.port.scene import glb, make_showcase_glb as geometry, paint

TEMPLATE = "rooms-v1"


def make_project():
    objects = [
        dict(kind="Room", name="Hall", x=0, y=0, z=0, yaw=0, length=1200, width=900, height=340, material="Limestone"),
        dict(kind="Start", name="Player start", x=-380, y=0, z=-160, yaw=90),
        dict(kind="Exit", name="Exit", x=-410, y=0, z=240, yaw=90, objective="Leave the building",
             detail="Use the exit after completing the contract."),
        dict(kind="Target", name="The Collector", x=340, y=0, z=130, yaw=90, template="target_agent", route=[],
             objective="Eliminate the Collector", detail="The Collector is meeting a contact in the hall."),
    ]
    return authoring_project(dict(mode="new-world", template=TEMPLATE, mission="M01", objects=objects,
                                  briefing=["The Collector is in the hall. Complete the contract and reach the exit."]),
                             "Untitled contract", True)


def bounds(room):
    x, y, z = room["x"] / 100, room["y"] / 100, room["z"] / 100
    u, v = room["length"] / 200, room["width"] / 200
    return x - u, z - v, x + u, z + v, y, y + room["height"] / 100


def key(room):
    return "R" + room["id"]


def shared_edge(a, b):
    for axis in (0, 1):
        along = 1 - axis
        lo, hi = max(a[along], b[along]), min(a[along + 2], b[along + 2])
        if hi - lo < 1.30:
            continue
        if abs(a[axis + 2] - b[axis]) < .01:
            return axis, a[axis + 2], lo, hi, 1
        if abs(b[axis + 2] - a[axis]) < .01:
            return axis, a[axis], lo, hi, -1
    return None


def connections(rooms):
    doors = []
    for i, first in enumerate(rooms):
        a = bounds(first)
        for second in rooms[i + 1:]:
            b = bounds(second)
            edge = shared_edge(a, b)
            if not edge:
                continue
            axis, plane, lo, hi, direction = edge
            lower, upper = (first, second) if a[4] <= b[4] else (second, first)
            bottom, floor = min(a[4], b[4]), max(a[4], b[4])
            rise = floor - bottom
            height = min(2.4, min(a[5], b[5]) - floor)
            if height < 2.1:
                continue
            width = min(1.8, hi - lo - .2)
            flight = {}
            if rise > .01:
                entrance = upper.get("entrance", {})
                if entrance.get("from") != lower["id"]:
                    continue
                run = entrance["run"] / 100
                width = entrance["width"] / 100
                if (width > hi - lo - .2 or run < .35 + 1.5 * rise or
                        run + .7 > lower["length" if axis == 0 else "width"] / 100):
                    continue
                flight = dict(style=entrance["style"], bottom=bottom, run=run, lower=key(lower), upper=key(upper),
                              direction=direction if lower is first else -direction)
            panel = next((d for a_room, b_room in ((first, second), (second, first)) for d in a_room.get("doors", [])
                          if d["other"] == b_room["id"]), None)
            if panel and not flight and height >= 2.3:
                width, height = 1, 2.3
                flight["panel"] = panel
            mid = (lo + hi) / 2
            negative, positive = (first, second) if direction > 0 else (second, first)
            doors.append(dict(negative=key(negative), positive=key(positive), axis=axis, edge=plane,
                              left=mid - width / 2, right=mid + width / 2, floor=floor, height=height, **flight))
    return doors


def layout_issues(items):
    rooms = [(i, item) for i, item in enumerate(items) if item["kind"] == "Room"]
    issues = []
    for row, (i, a) in enumerate(rooms):
        x0, z0, x1, z1, y0, y1 = bounds(a)
        for _, b in rooms[:row]:
            u0, v0, u1, v1, h0, h1 = bounds(b)
            if min(x1, u1) > max(x0, u0) + .01 and min(z1, v1) > max(z0, v0) + .01 and min(y1, h1) > max(y0, h0) + .01:
                issues.append(dict(index=i, point=-1, name=a["name"], message="Room interiors overlap with " + b["name"] + "."))
    doors = connections([r for _, r in rooms])
    fitted = {d["panel"]["id"] for d in doors if "panel" in d}
    for i, room in rooms:
        for panel in room.get("doors", []):
            if panel["id"] not in fitted:
                issues.append(dict(index=i, point=-1, name=room["name"],
                                   message="A fitted door needs two adjoining rooms on the same floor and 230 cm of headroom. Reconnect the rooms or remove the door."))
    flights_by_room = {door["upper"]: door for door in doors if "upper" in door}
    for i, room in rooms:
        if "entrance" in room and key(room) not in flights_by_room:
            issues.append(dict(index=i, point=-1, name=room["name"],
                               message="Align the raised room with its lower room. Allow 210 cm of headroom, a flight run of 35 cm plus 1.5 times the rise, and 70 cm of floor before the flight."))
        elif key(room) in flights_by_room:
            own = flights_by_room[key(room)]
            x0, z0, x1, z1 = flights.footprint(own)
            for other in flights_by_room.values():
                if other["lower"] != own["lower"] or own["upper"] <= other["upper"]:
                    continue
                u0, v0, u1, v1 = flights.footprint(other)
                if min(x1, u1) > max(x0, u0) + .01 and min(z1, v1) > max(z0, v0) + .01:
                    issues.append(dict(index=i, point=-1, name=room["name"], message="The two flights overlap in their lower room."))
    if len(rooms) > 1:
        adjacent = {key(r): [] for _, r in rooms}
        for door in doors:
            a, b = door["negative"], door["positive"]
            adjacent[a].append(b)
            adjacent[b].append(a)
        # Climbables (ladders, drainpipes, balconies) and Elevators connect stacked floors vertically.
        for item in items:
            if item.get("kind") not in ("Climbable", "Elevator"):
                continue
            cx, cz = item["x"] / 100, item["z"] / 100
            if item["kind"] == "Elevator":
                floors = [f / 100 for f in (item.get("floors") or [item["y"], item["y"] + 340])]
                touched = []
                for _, r in rooms:
                    x0, z0, x1, z1, y0, y1 = bounds(r)
                    if x0 - 1.0 <= cx <= x1 + 1.0 and z0 - 1.0 <= cz <= z1 + 1.0:
                        if any(y0 - 0.6 <= fy <= y1 + 0.6 for fy in floors):
                            touched.append(key(r))
            else:
                cy = item["y"] / 100
                top_y = (item["y"] + item.get("height", 340)) / 100
                touched = []
                for _, r in rooms:
                    x0, z0, x1, z1, y0, y1 = bounds(r)
                    if x0 - 0.6 <= cx <= x1 + 0.6 and z0 - 0.6 <= cz <= z1 + 0.6:
                        if (y0 - 0.5 <= cy <= y1 + 0.5) or (y0 - 0.5 <= top_y <= y1 + 0.5):
                            touched.append(key(r))
            for a in touched:
                for b in touched:
                    if a != b and b not in adjacent[a]:
                        adjacent[a].append(b)
        todo = [key(rooms[0][1])]
        seen = set(todo)
        while todo:
            for other in adjacent[todo.pop()]:
                if other not in seen:
                    seen.add(other)
                    todo.append(other)
        for i, r in rooms:
            if key(r) not in seen:
                issues.append(dict(index=i, point=-1, name=r["name"],
                                   message="Join a room edge on the same floor or connect stacked floors with a flight, climbable, or elevator."))
    return issues


def add_mesh(writer, name, mesh, materials, extras=None):
    primitives = [(materials.get(m), p, None, uv, tris) for m, (p, uv, tris) in mesh.parts.items()]
    writer.add_node(name, mesh=writer.add_mesh(name, primitives), extras=extras)


def make_model(file, project):
    rooms = [o for o in project["objects"] if o["kind"] == "Room"]
    if not rooms:
        raise ValueError("The level needs at least one room.")
    writer = glb.GltfWriter("Open Blood Money room editor")
    materials = {}
    colors = {"Limestone": (.72, .69, .59), "Brick": (.59, .32, .25), "Timber": (.54, .39, .24),
              "floor": (.64, .67, .66), "ceiling": (.84, .85, .82),
              "courtyard": (.44, .56, .39), "sky": (.45, .64, .84)}
    atmo = project.get("atmosphere") or {}
    tod = atmo.get("timeOfDay", "day")
    sky_tints = {"day": (.52, .72, .92), "sunset": (.86, .52, .34), "night": (.09, .13, .22), "overcast": (.58, .62, .66)}
    sun_tints = {"day": (1.0, .96, .88), "sunset": (1.0, .72, .48), "night": (.42, .54, .78), "overcast": (.82, .86, .90)}
    colors["sky"] = sky_tints.get(tod, sky_tints["day"])
    grid = bytearray()
    for v in range(64):
        for u in range(64):
            shade = 142 if u < 2 or v < 2 else 230
            grid.extend((shade, shade, shade, 255))
    texture = writer.add_texture("Metre tile", 64, 64, grid)
    for name, color in colors.items():
        materials[name] = writer.add_material(name, texture, (*color, 1), double_sided=False)
    materials["edge"] = writer.add_material("Door frame", texture, (.52, .50, .46, 1))
    openings = {key(r): [[], [], [], []] for r in rooms}
    bridges = {key(r): [] for r in rooms}
    doorways = connections(rooms)
    for door in doorways:
        a, b = door["negative"], door["positive"]
        axis, edge = door["axis"], door["edge"]
        lo, hi, y, height = door["left"], door["right"], door["floor"], door["height"]
        if axis == 0:
            quad = [(edge, lo, y), (edge, hi, y), (edge, hi, y + height), (edge, lo, y + height)]
            sides = (1, 3)
            bridge = (edge - .35, lo + .3, edge + .35, hi - .3)
        else:
            quad = [(lo, edge, y), (hi, edge, y), (hi, edge, y + height), (lo, edge, y + height)]
            sides = (2, 0)
            bridge = (lo + .3, edge - .35, hi - .3, edge + .35)
        for name, side in zip((a, b), sides):
            openings[name][side].append((lo, hi, y, height))
        if "style" in door:
            flights.write_flight(writer, door, materials)
        else:
            bridges[a].append(bridge)
        name = "portal_" + a + "_" + b
        writer.add_node(name, writer.add_mesh(name, [(None, [geometry.b2g(p) for p in quad], None, None, [(0, 1, 2), (0, 2, 3)])]))
    for room in rooms:
        name = key(room)
        x0, z0, x1, z1, y0, y1 = bounds(room)
        outdoor = bool(room.get("outdoor", False))
        shell = geometry.Mesh()
        finishes = room.get("finishes", {})
        face_keys = {face: (name, face) for face in finishes}
        for face, brush in finishes.items():
            materials[face_keys[face]] = surfaces.material(writer, materials, brush, project.get("surfaceSources", {}), face == "ceiling")
        default_floor = "courtyard" if outdoor else "floor"
        geometry.floor(shell, face_keys.get("floor", default_floor), x0, z0, x1, z1, y0, tile=1)
        if not outdoor:
            geometry.floor(shell, face_keys.get("ceiling", "ceiling"), x0, z0, x1, z1, y1, tile=1, down=True)
        else:
            # Open sky backdrop overhead for outdoor courtyards
            geometry.floor(shell, "sky", x0, z0, x1, z1, y1 + 2.5, tile=1, down=True)
        # Merge authored Room windows into the wall openings list
        room_openings = [list(s) for s in openings[name]]
        _side_map = {"south": 0, "east": 1, "north": 2, "west": 3}
        for win in room.get("windows", []):
            raw_side = win.get("side", 0)
            side = _side_map[raw_side.lower()] if isinstance(raw_side, str) and raw_side.lower() in _side_map else int(raw_side) % 4
            along_lo = x0 if side % 2 == 0 else z0
            along_hi = x1 if side % 2 == 0 else z1
            mid = (along_lo + along_hi) / 2.0 + float(win.get("offset", 0)) / 100.0
            hw = float(win.get("width", 140)) / 200.0
            wlo = max(along_lo + 0.25, mid - hw)
            whi = min(along_hi - 0.25, mid + hw)
            sill = y0 + float(win.get("sill", 95)) / 100.0
            wh = min(float(win.get("height", 130)) / 100.0, y1 - sill - 0.15)
            if whi - wlo >= 0.4 and wh >= 0.4:
                room_openings[side].append((wlo, whi, sill, wh))
        corners = [(x0 + .1, z0 + .1), (x1 - .1, z0 + .1), (x1 - .1, z1 - .1), (x0 + .1, z1 - .1)]
        wall_top = min(y1, y0 + 2.2) if outdoor and room.get("parapet") else y1
        for i, (a, b) in enumerate(zip(corners, corners[1:] + corners[:1])):
            along = 0 if i % 2 == 0 else 1
            spans = [(min(abs(lo - a[along]), abs(hi - a[along])), max(abs(lo - a[along]), abs(hi - a[along])), base - y0 + top)
                     for lo, hi, base, top in room_openings[i]]
            face_key = face_keys.get(surfaces.SIDES[i], room["material"])
            geometry.wall(shell, face_key, a, b, y0, wall_top, spans, tile=1)
            for lo, hi, base, top in room_openings[i]:
                edge = a[1 - along]
                other = edge + (-.1 if i in (0, 3) else .1)
                corners_at_door = [(lo, edge), (hi, edge), (hi, other), (lo, other)]
                if along == 1:
                    corners_at_door = [(v, u) for u, v in corners_at_door]
                near_l, near_r, far_r, far_l = corners_at_door
                if base > y0:
                    shell.quad(face_key, near_l + (y0,), near_r + (y0,), near_r + (base,), near_l + (base,),
                               ((0, 0), (hi - lo, 0), (hi - lo, base - y0), (0, base - y0)))
                    shell.quad("edge", near_l + (base,), near_r + (base,), far_r + (base,), far_l + (base,),
                               ((0, 0), (hi - lo, 0), (hi - lo, .1), (0, .1)))
                for q in ((near_l + (base,), far_l + (base,), far_l + (base + top,), near_l + (base + top,)),
                          (far_r + (base,), near_r + (base,), near_r + (base + top,), far_r + (base + top,)),
                          (near_l + (base + top,), far_l + (base + top,), far_r + (base + top,), near_r + (base + top,))):
                    shell.quad("edge", *q, ((0, 0), (.1, 0), (.1, 1), (0, 1)))
        for face, part in face_keys.items():
            if part in shell.parts:
                positions, _, triangles = shell.parts[part]
                points = [(x*100, y*100, -z*100) for x, y, z in positions]
                shell.parts[part] = positions, surfaces.face_uv(points, room, face, finishes[face]), triangles
        add_mesh(writer, "Shell_" + name, shell, materials, dict(room=name))
        volume = geometry.Mesh()
        volume.box("floor", (x0, z0, y0), (x1, z1, y1 + .1), cell=100)
        add_mesh(writer, "room_" + name, volume, {}, {"ambient": room["ambient"]} if "ambient" in room else None)
        excluded = [flights.footprint(d) for d in doorways if d.get("lower") == name]
        pos, tris = geometry.nav_mesh([(x0 + .35, z0 + .35, x1 - .35, z1 - .35)], excluded, height=lambda x, z: y0)
        writer.add_node("nav_" + name, writer.add_mesh("Floor walk area", [(None, pos, None, None, tris)]))
        for i, (u0, v0, u1, v1) in enumerate(bridges[name]):
            pos, tris = geometry.nav_mesh([(u0, v0, u1, v1)], height=lambda x, z: y0)
            writer.add_node(f"nav_{name}_Door{i}", writer.add_mesh("Door walk area", [(None, pos, None, None, tris)]))
        if room.get("ceilingLight", True):
            lcol = sun_tints.get(tod, sun_tints["day"]) if outdoor else (1, .94, .82)
            lint = 85 if outdoor else 58
            light = writer.add_light("Sky light" if outdoor else "Ceiling light", colour=lcol, intensity=lint, range_=max(x1 - x0, z1 - z0, 6) * (1.5 if outdoor else 1.0))
            writer.add_node("Light_" + name, translation=geometry.b2g(((x0 + x1) / 2, (z0 + z1) / 2, (y1 + 1.8) if outdoor else (y1 - .38))), light=light)
    origin = rooms[0]
    point = (origin["x"] / 100, origin["z"] / 100, origin["y"] / 100)
    for name in ("start", "view_LoadingDoor", "object_Quarters", "object_HallHum", "object_AlarmSpeaker"):
        writer.add_node(name, translation=geometry.b2g(point))
    writer.write(file)


def write_map(file, objects):
    rooms = sorted((bounds(o) for o in objects if o["kind"] == "Room"), key=lambda r: r[4])
    x0, z0 = min(r[0] for r in rooms), min(r[1] for r in rooms)
    x1, z1 = max(r[2] for r in rooms), max(r[3] for r in rooms)
    min_y = min(r[4] for r in rooms)
    max_y = max(r[4] for r in rooms)
    canvas = paint.Canvas(256, 256, (25, 31, 31, 255))
    scale = 232 / max(x1 - x0, z1 - z0)
    def xy(x, z):
        return round(128 + (x - (x0 + x1) / 2) * scale), round(128 - (z - (z0 + z1) / 2) * scale)
    for room in sorted((o for o in objects if o["kind"] == "Room"), key=lambda r: r["y"]):
        lo_x, lo_z, hi_x, hi_z, y0, _ = bounds(room)
        l, t = xy(lo_x, hi_z)
        r, b = xy(hi_x, lo_z)
        lift = int(20 * ((y0 - min_y) / max(max_y - min_y, 1.0))) if max_y > min_y else 0
        border = (145, 198, 152, 255) if room.get("outdoor") else (171, 185, 176, 255)
        fill = (52 + lift, 78 + lift, 58 + lift, 255) if room.get("outdoor") else (64 + lift, 82 + lift, 79 + lift, 255)
        if room.get("zone") in ("Restricted", "Forbidden"):
            fill = (94 + lift, 56 + lift, 56 + lift, 255)
        canvas.rect(l, t, r, b, border)
        canvas.rect(l + 2, t + 2, r - 2, b - 2, fill)
    for door in connections([o for o in objects if o["kind"] == "Room"]):
        edge, lo, hi = door["edge"], door["left"], door["right"]
        a, b = ((edge, lo), (edge, hi)) if door["axis"] == 0 else ((lo, edge), (hi, edge))
        canvas.line(*xy(*a), *xy(*b), (115, 179, 150, 255), 3)
        if "style" in door:
            count = 7 if door["style"] == "Steps" else 2
            for index in range(count):
                dist = -door["run"] * index / (count - 1)
                a = flights.point(door, dist, lo, 0)
                b = flights.point(door, dist, hi, 0)
                canvas.line(*xy(*a[:2]), *xy(*b[:2]), (214, 185, 127, 255))
    # Tactical Hitman-style pause map icons
    for obj in objects:
        k = obj["kind"]
        if k not in ("Start", "Exit", "Target", "SecurityCamera", "Device", "Disguise", "Climbable", "Elevator", "Accident"):
            continue
        x, y = xy(obj["x"] / 100, obj["z"] / 100)
        if k == "Exit":
            canvas.rect(x - 3, y - 3, x + 3, y + 3, (118, 224, 140, 255))
        elif k == "Start":
            canvas.rect(x - 2, y - 2, x + 2, y + 2, (238, 244, 246, 255))
        elif k == "Target":
            canvas.line(x - 4, y, x + 4, y, (236, 86, 86, 255), 1)
            canvas.line(x, y - 4, x, y + 4, (236, 86, 86, 255), 1)
            canvas.rect(x - 2, y - 2, x + 2, y + 2, (236, 86, 86, 255))
        elif k == "SecurityCamera":
            canvas.rect(x - 2, y - 2, x + 2, y + 2, (98, 226, 178, 255))
        elif k == "Device":
            canvas.rect(x - 2, y - 2, x + 2, y + 2, (235, 122, 114, 255))
        elif k == "Disguise":
            canvas.rect(x - 2, y - 2, x + 2, y + 2, (116, 198, 232, 255))
        elif k in ("Climbable", "Elevator"):
            canvas.rect(x - 2, y - 3, x + 2, y + 3, (232, 194, 96, 255))
        elif k == "Accident":
            canvas.rect(x - 3, y - 2, x + 3, y + 2, (244, 152, 66, 255))
    canvas.save(file)

