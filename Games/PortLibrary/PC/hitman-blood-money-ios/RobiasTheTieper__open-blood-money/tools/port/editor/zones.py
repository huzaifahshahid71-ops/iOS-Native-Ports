from tools.port.scene import build_scene as scene, rooms

CELLAR = ("ROOT\\M01/M01_CHARACTERS.zip\\M01/M01_LOCATIONS.zip\\M01/M01_LOC_Inside.zip"
          "\\M01/M01_LOC_Ins_WineCellar.zip\\M01_WineCellar_MainRoom_01a")
ACCESS = {"Public": "eZone1_PATCH", "Cellar": "eZone2_PATCH", "Guarded": "eZone3_PATCH"}
ROOM_ZONES = ("Public", "Staff", "Guarded", "Restricted", "Forbidden")


def _zone_controllers(nodes):
    control = nodes.get("root\\zonecontrol")
    if not control:
        return {}
    lists = {}
    for event in control.geom.controllers:
        if event.name != "ZoneControl":
            continue
        zone = event.object.get("Zone")
        links = event.object.get("m_Rooms")
        if isinstance(links, list) and zone and zone not in lists:
            lists[zone] = event.object
    return lists


def cellar_membership(nodes):
    room = nodes.get(CELLAR.lower())
    control = nodes.get("root\\zonecontrol")
    if not room or room.geom_type != scene.GEOMCLASS_ROOM or not control:
        raise ValueError("The cellar room or its campaign zone controller is missing.")
    if any(c.name == "SecurityZone" for c in room.geom.controllers):
        raise ValueError("The cellar has a separate room security controller.")
    lists = {}
    matches = []
    for event in control.geom.controllers:
        if event.name != "ZoneControl":
            continue
        zone = event.object.get("Zone")
        links = event.object.get("m_Rooms")
        if not isinstance(links, list) or zone in lists:
            raise ValueError("The vineyard's zone table has changed.")
        lists[zone] = event.object
        for path in links:
            target = nodes.get(path.lower())
            if target is None:
                raise ValueError(f"Could not resolve the room group {path}.")
            if target is room or (target.geom_type != scene.GEOMCLASS_ROOM and
                                  any(child is room for _, child in target.walk())):
                matches.append((zone, path, target))
    if len(matches) != 1 or matches[0][0] != ACCESS["Cellar"] or not set(ACCESS.values()) <= lists.keys():
        raise ValueError("Expected one stock cellar group in vineyard zone 2.")
    return room, lists, matches[0]


def cellar_info(builder, nodes):
    if CELLAR.lower() not in nodes:
        return None
    room, _, _ = cellar_membership(nodes)
    ref = builder.old_ref_of[id(room.compiled)]
    return dict(name="Wine cellar · Main room", room=room.name, source=CELLAR, position=[1350, -900, -1345],
                stock="Cellar", options=list(ACCESS),
                bounds=[rooms.box_world_bounds(box) for box in builder.old_rmi.boxes if box.room == ref])


def set_access(builder, override):
    nodes = scene.path_index(builder.root)
    room, lists, (stock, group_path, group) = cellar_membership(nodes)
    target = ACCESS[override["access"]]
    if target == stock:
        return False
    paths = scene.node_paths(builder.root)
    links = []
    for path in lists[stock].get("m_Rooms"):
        if path != group_path:
            links.append(path)
        elif group is not room:
            for _, child in group.walk():
                if child is not room and child.geom_type == scene.GEOMCLASS_ROOM:
                    links.append(paths[id(child)])
    scene.set_prop(lists[stock], "m_Rooms", links)
    scene.set_prop(lists[target], "m_Rooms", [*lists[target].get("m_Rooms"), CELLAR])
    return True


def validate_room_zones(project):
    zones = project.get("roomZones")
    if zones is None:
        return
    if not isinstance(zones, dict) or len(zones) > 256:
        raise ValueError("Room security zones must map up to 256 room paths to zone names.")
    for path, zone_value in zones.items():
        if not isinstance(path, str) or not path.strip() or len(path) > 1024:
            raise ValueError("Choose a valid room path for each security zone override.")
        if not isinstance(zone_value, str) or not zone_value.strip() or len(zone_value) > 64:
            raise ValueError(f"Choose a valid security zone for {path}.")


def set_room_zones(builder, overrides):
    """Reassign ANY campaign room(s) to target ZoneControl enum(s) cleanly."""
    if not overrides:
        return False
    nodes = scene.path_index(builder.root)
    lists = _zone_controllers(nodes)
    if not lists:
        return False
    paths = scene.node_paths(builder.root)
    changed = False
    for room_path, target_zone in overrides.items():
        room = nodes.get(room_path.lower())
        if room is None or room.geom_type != scene.GEOMCLASS_ROOM:
            raise ValueError(f"This mission has no room at {room_path}.")
        # Resolve exact enum name or friendly zone tier across any mission's ZoneControl controllers
        zone_aliases = {
            "Public": ("eZone1_PATCH", "eZone1"),
            "Staff": ("eZone2_PATCH", "eZone2A_PATCH", "eZone2", "eZone2A"),
            "Guarded": ("eZone3_PATCH", "eZone2B_PATCH", "eZone3A_PATCH", "eZone3"),
            "Restricted": ("eZone3A_PATCH", "eZone3_PATCH", "eZone3B_PATCH", "eZone3A"),
            "Forbidden": ("eZoneMegaForbidden_PATCH", "eZone3B_PATCH", "eZone3A_PATCH", "eZone3_PATCH", "eZoneMegaForbidden"),
        }
        resolved = target_zone
        if resolved not in lists and resolved in ACCESS and ACCESS[resolved] in lists:
            resolved = ACCESS[resolved]
        if resolved not in lists:
            for candidate in zone_aliases.get(target_zone, ()):
                if candidate in lists:
                    resolved = candidate
                    break
        if resolved not in lists:
            raise ValueError(f"Security zone {target_zone!r} does not exist in this mission (available: {', '.join(sorted(lists))}).")
        canonical = paths[id(room)]
        # Remove room from any current ZoneControl group(s), expanding parent groups if needed
        for zone_name, obj in lists.items():
            cur = obj.get("m_Rooms") or []
            new_links = []
            touched = False
            for entry in cur:
                target = nodes.get(entry.lower())
                if target is room:
                    touched = True
                    continue
                if target is not None and target.geom_type != scene.GEOMCLASS_ROOM and any(c is room for _, c in target.walk()):
                    touched = True
                    for _, child in target.walk():
                        if child is not room and child.geom_type == scene.GEOMCLASS_ROOM:
                            new_links.append(paths[id(child)])
                else:
                    new_links.append(entry)
            if touched:
                scene.set_prop(obj, "m_Rooms", new_links)
                changed = True
        dest_links = list(lists[resolved].get("m_Rooms") or [])
        if canonical not in dest_links:
            dest_links.append(canonical)
            scene.set_prop(lists[resolved], "m_Rooms", dest_links)
            changed = True
    return changed
