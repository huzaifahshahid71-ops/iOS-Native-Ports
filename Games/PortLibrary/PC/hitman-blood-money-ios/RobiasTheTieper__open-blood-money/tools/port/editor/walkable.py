import math


def split_polygon(points, plane):
    normal, offset = plane
    inside, outside = [], []
    a = points[-1]
    da = sum(v * n for v, n in zip(a, normal)) - offset
    for b in points:
        db = sum(v * n for v, n in zip(b, normal)) - offset
        if (da > 0) != (db > 0):
            t = da / (da - db)
            cross = tuple(x + t * (y - x) for x, y in zip(a, b))
            inside.append(cross)
            outside.append(cross)
        (outside if db > 0 else inside).append(b)
        a, da = b, db
    return inside, outside


def planes_for(item):
    a = math.radians(item["yaw"])
    cos, sin = math.cos(a), math.sin(a)
    u = item["x"] * cos + item["z"] * sin
    v = -item["x"] * sin + item["z"] * cos
    x = item["length"] / 2 + 30
    z = item["width"] / 2 + 30
    return [((cos, 0, sin), u + x), ((-cos, 0, -sin), x - u),
            ((-sin, 0, cos), v + z), ((sin, 0, -cos), z - v),
            ((0, -1, 0), 175 - item["y"]), ((0, 1, 0), item["y"] + item["height"] - 1)]


def subtract_solid(polygon, planes):
    inside = polygon
    pieces = []
    for plane in planes:
        inside, outside = split_polygon(inside, plane)
        if len(inside) < 3:
            return [polygon]
        if len(outside) >= 3:
            pieces.append(outside)
    return pieces


def cut_floors(triangles, solids):
    polygons = triangles
    for solid in solids:
        planes = planes_for(solid)
        polygons = [piece for poly in polygons for piece in subtract_solid(poly, planes)]
    return [(p[0], p[i], p[i + 1]) for p in polygons for i in range(1, len(p) - 1)]
