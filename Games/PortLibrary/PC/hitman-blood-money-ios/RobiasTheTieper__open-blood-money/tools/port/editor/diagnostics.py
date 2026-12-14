from tools.port.editor.architecture import blocks_navigation, wall_parts
from tools.port.editor.patrol import cuts, detour, floor_hit
from tools.port.editor.stock import rug_bounds


def room_at(boxes, item):
    x, y, z = item["x"], item["y"] + 10, item["z"]
    for size, ref, lo, hi in boxes:
        if lo[0] <= x <= hi[0] and lo[1] <= y <= hi[1] and lo[2] <= z <= hi[2]:
            return ref
    return None


def check_placements(project, mission, cancelled=None):
    issues = []
    routes = {}
    sound_rooms = {}
    route_stops = {}
    graph_changes = {}
    if project.get("base") and mission.get("signature") and project["base"]["sha256"] != mission["signature"]:
        issues.append(dict(index=-1, point=-1, name="Base mission",
                           message="Open the disc revision this project was created for. Its vineyard archive differs."))
    if "furnishings" in mission:
        available = {o["source"]: {slot["id"] for slot in o["slots"]} for o in mission["furnishings"]}
        for source, slots in project.get("stockFinishes", {}).items():
            if source not in available or set(slots) - available[source]:
                issues.append(dict(index=-1, point=-1, name="Vineyard furniture", message="Missing object or texture slot on " + source))
    items = project["objects"]
    if project.get("template") == "rooms-v1":
        from tools.port.editor.blockout import layout_issues
        issues.extend(layout_issues(items))
    solids = [part for item in items if blocks_navigation(item) for _, part in wall_parts(item)]
    rugs = {p["source"]: p for p in (*mission.get("editableProps", []), *mission["props"])}
    guards = {a[2] for a in mission["actors"]}
    from tools.port.editor.triggers import action_link, prerequisite_issue, volumes
    from tools.port.editor import cameras, sandbox, sound
    sounds = {o["id"] for o in sound.emitters(project)}
    shots = {o["id"] for o in cameras.shots(project)}
    auto_shots = [o["id"] for o in cameras.shots(project) if o.get("autoplay")]
    door_ids = {o.get("id") for o in items if o.get("door")}
    door_ids.update(d["id"] for room in items for d in room.get("doors", []))
    actor_ids = {o.get("id") for o in items if o["kind"] in ("Guard", "Worker", "Target")}
    lights = {o["id"] for o in items if o.get("kind") == "Light" and o.get("lighting") == "dynamic"}
    device_ids = {o.get("id") for o in items if o.get("kind") == "Device"}
    stock_doors = {d["source"] for d in mission.get("missionDoors", [])}
    for source in project.get("doorOverrides", {}):
        if source not in stock_doors:
            issues.append(dict(index=-1, point=-1, name="Mission door", message="This disc has no matching door: " + source))
    mission_room_paths = {r["source"].lower() for r in mission.get("rooms", [])}
    if mission_room_paths:
        for room_path in project.get("roomZones", {}):
            if room_path.lower() not in mission_room_paths:
                issues.append(dict(index=-1, point=-1, name="Room security zone", message="This mission has no room at " + room_path))
    trigger_ids = {o["id"]: o for o in volumes(project)}
    for i, item in enumerate(items):
        if cancelled and cancelled.is_set():
            raise InterruptedError
        name = item["name"]
        kind = item["kind"]
        pos = [item["x"], item["y"], item["z"]]
        point = -1
        try:
            if kind == "Room":
                continue
            if kind == "Mission prop":
                stock = rugs.get(item["source"])
                if stock is None:
                    raise ValueError("This disc has no matching editable prop.")
                rug_bounds(item, stock)
                continue
            if kind == "Mission door":
                if item["source"] not in stock_doors:
                    raise ValueError("This disc has no matching campaign door.")
                continue
            if kind == "Trigger" and item.get("subject", "player") != "player" and item["subject"] not in actor_ids:
                raise ValueError("The linked actor was removed. Choose the player or another actor.")
            if kind == "Trigger":
                issue = prerequisite_issue(item, trigger_ids)
                if issue:
                    raise ValueError(issue)
                action_link(item, door_ids, lights, sounds, shots, stock_doors)
                for slot, output in enumerate(item.get("outputs", []), 1):
                    try:
                        action_link(output, door_ids, lights, sounds, shots, stock_doors)
                    except ValueError as exc:
                        raise ValueError(f"Output {slot}: {exc}") from exc
            if kind == "Camera":
                if item.get("autoplay") and len(auto_shots) > 1:
                    raise ValueError("Only one camera can play at mission start.")
                if item.get("track") and item["track"] != "player" and item["track"] not in actor_ids:
                    raise ValueError("Choose the player or a placed actor for camera tracking.")
                for j, key in enumerate(item["keys"], 1):
                    if room_at(mission["roomBoxes"], cameras.world_key(item, key)) is None:
                        raise ValueError(f"Camera key {j} is outside the mission rooms.")
                continue
            if kind == "Sound":
                room = room_at(mission["roomBoxes"], item)
                if room is None:
                    raise ValueError("Move the sound emitter inside a mission room.")
                sound_rooms[item["id"]] = room
                continue
            if kind == "Light" and item.get("lamp") == "sun":
                continue
            if kind in sandbox.SANDBOX_KINDS:
                if kind == "SecurityCamera" and item.get("recorderId") and item["recorderId"] not in device_ids:
                    raise ValueError("The linked security recorder or fuse box was removed.")
                if kind == "Device" and item.get("targetDoorId") and item["targetDoorId"] not in door_ids:
                    raise ValueError("The linked door was removed.")
                if kind == "Accident":
                    if item.get("linkedTargetId") and item["linkedTargetId"] not in actor_ids:
                        raise ValueError("The linked target actor was removed.")
                    if item.get("triggerDeviceId") and item["triggerDeviceId"] not in device_ids:
                        raise ValueError("The linked trigger device was removed.")
                if kind not in ("Climbable", "Elevator") and room_at(mission["roomBoxes"], item) is None:
                    raise ValueError("Move the object inside a mission room.")
                continue
            if kind in ("Wall", "Crate", "Prop", "Pickup", "Trigger", "Light"):
                if room_at(mission["roomBoxes"], item) is None:
                    raise ValueError("Move the object inside a mission room.")
                continue
            if kind == "Mission guard" and item["source"] not in guards:
                raise ValueError("This disc has no matching campaign actor.")
            if kind in ("Guard", "Worker", "Target"):
                if item.get("escortTargetId") and item["escortTargetId"] not in actor_ids:
                    raise ValueError("The escorted actor was removed.")
                if item.get("partnerId") and item["partnerId"] not in actor_ids:
                    raise ValueError("The conversation partner was removed.")
            stops = [pos, *item.get("route", [])] if kind in ("Guard", "Worker", "Target") else [pos]
            valid = []
            graphs = []
            for point, stop in enumerate(stops, -1):
                label = "Start" if point < 0 else f"Patrol point {point + 1}"
                hit = floor_hit(mission, *stop)
                graphs.append(hit[1] if hit else None)
                message = ""
                if hit is None or abs(hit[0] - stop[1]) > 90:
                    message = f"{label} is off the walkable floor."
                else:
                    solid = next((s for s in solids if cuts(s, stop, stop)), None)
                    if solid:
                        message = f'{label} is inside or too close to {solid["name"]}.'
                valid.append(not message)
                if message:
                    issues.append(dict(index=i, point=point, name=name, message=message))
            route = [pos]
            stop_indices = [0]
            for point, (start, end) in enumerate(zip(stops, stops[1:])):
                if valid[point] and valid[point + 1]:
                    try:
                        route.extend(detour(mission, start, end, solids, cancelled))
                        stop_indices.append(len(route) - 1)
                    except ValueError:
                        valid[point + 1] = False
                        issues.append(dict(index=i, point=point, name=name,
                                           message=f"Patrol leg to point {point + 1} is blocked. Move the point or open a passage."))
            if len(stops) > 1 and all(valid):
                if item.get("patrolMode") == "loop":
                    try:
                        route.extend(detour(mission, stops[-1], pos, solids, cancelled))
                    except ValueError:
                        issues.append(dict(index=i, point=len(stops) - 2, name=name,
                                           message="The return leg to the patrol start is blocked."))
                        continue
                routes[str(i)] = route
                route_stops[str(i)] = stop_indices
                legs = list(zip(graphs, graphs[1:]))
                if item.get("patrolMode") == "loop":
                    legs.append((graphs[-1], graphs[0]))
                changes = [[j, a, b] for j, (a, b) in enumerate(legs) if a != b]
                if changes:
                    graph_changes[str(i)] = changes
        except ValueError as exc:
            issues.append(dict(index=i, point=point, name=name, message=str(exc)))
    return dict(issues=issues, routes=routes, routeStops=route_stops, graphChanges=graph_changes, soundRooms=sound_rooms)
