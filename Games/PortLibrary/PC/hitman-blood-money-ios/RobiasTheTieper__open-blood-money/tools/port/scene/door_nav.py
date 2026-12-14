import math


def split_floors(polygons, doorways):
    from tools.port.scene.navmesh import Polygon, _area2, _drop_collinear
    for door in doorways:
        x, y, z = door["center"]
        angle = math.radians(door["yaw"])
        dx, dz = math.cos(angle), math.sin(angle)
        result = []
        for polygon in polygons:
            if abs(polygon.height(x, z) - y) > 80 or not any(polygon.contains(x + t * dx, z + t * dz) for t in (-45, -20, 0, 20, 45)):
                result.append(polygon)
                continue
            points = polygon.points
            distances = [(p[2] - z) * dx - (p[0] - x) * dz for p in points]
            if min(distances) >= -.1 or max(distances) <= .1:
                result.append(polygon)
                continue
            sides = ([], [])
            for i, p in enumerate(points):
                q = points[(i + 1) % len(points)]
                a, b = distances[i], distances[(i + 1) % len(points)]
                if a <= .001:
                    sides[0].append(p)
                if a >= -.001:
                    sides[1].append(p)
                if a < -.001 and b > .001 or a > .001 and b < -.001:
                    cut = tuple(p[k] + (q[k] - p[k]) * a / (a - b) for k in range(3))
                    sides[0].append(cut)
                    sides[1].append(cut)
            if all(len(side) >= 3 and abs(_area2(side)) > 1 for side in sides):
                result.extend(Polygon(_drop_collinear(side), polygon.plane) for side in sides)
            else:
                result.append(polygon)
        polygons = result
    return polygons


def connect(arrays, doorways):
    from tools.port.scene.navmesh import NavError
    spans = {}
    for i, (node, divider, source, dest) in enumerate(arrays["sub_nodes"]):
        if divider < 0 or dest < 0:
            continue
        spans.setdefault(node, []).append(i)
    used = set()
    for door in doorways:
        x, y, z = door["center"]
        angle = math.radians(door["yaw"])
        dx, dz = math.cos(angle), math.sin(angle)
        matched = 0
        for node, refs in spans.items():
            px, pz, h = arrays["nodes"][node][:3]
            if (len(refs) != 2 or abs(h - y) > 80 or abs((px - x) * dx + (pz - z) * dz) > 50
                    or abs((pz - z) * dx - (px - x) * dz) > 1):
                continue
            sub, divider, source, dest = arrays["sub_nodes"][refs[0]]
            comp = arrays["components"][source]
            start = comp[6]
            indices = (divider, (divider + 1) % comp[0])
            edge = [arrays["vertices"][arrays["corners"][start + k][1]] for k in indices]
            if any(abs((p[1] - z) * dx - (p[0] - x) * dz) > 1 for p in edge):
                continue
            if node in used:
                raise NavError("Two doors share the same navigation crossing.")
            used.add(node)
            twin = len(arrays["nodes"])
            link = len(arrays["links"])
            arrays["nodes"][node] = (px, pz, h, link, link + 1, source, 0)
            arrays["nodes"].append((px, pz, h, link + 1, link + 2, dest, 0))
            arrays["sub_nodes"][refs[0]] = (node, -1, source, -1)
            arrays["sub_nodes"][refs[1]] = (twin, -1, dest, -1)
            for other in (twin, node):
                arrays["links"].append((0, other, 0, 2, 7, 1, 0, door["controller"]))
            matched += 1
        if not matched:
            raise NavError(f'{door["name"]} needs walkable floor across its opening for a patrol to use the door.')
