import math

from tools.port.scene import make_showcase_glb as geometry


def point(flight, distance, span, height):
    along = flight["edge"] + flight["direction"] * distance
    return (along, span, height) if flight["axis"] == 0 else (span, along, height)


def footprint(flight):
    a = point(flight, -flight["run"], flight["left"], 0)
    b = point(flight, 0, flight["right"], 0)
    return (min(a[0], b[0]), min(a[1], b[1]), max(a[0], b[0]), max(a[1], b[1]))


def quad(flight, dist1, dist2, left, right, y1, y2):
    points = [point(flight, dist1, left, y1), point(flight, dist2, left, y2),
              point(flight, dist2, right, y2), point(flight, dist1, right, y1)]
    if (flight["axis"] == 0) != (flight["direction"] > 0):
        points.reverse()
    return points


def write_flight(writer, flight, materials):
    low, high = flight["bottom"], flight["floor"]
    run = flight["run"]
    left, right = flight["left"], flight["right"]
    slope_end = -.35
    uv = ((0, 0), (1, 0), (1, 1), (0, 1))
    faces = geometry.Mesh()
    collision = geometry.Mesh()
    slope = quad(flight, -run, slope_end, left, right, low, high)
    landing = quad(flight, slope_end, 0, left, right, high, high)
    for q in (slope, landing):
        collision.quad("edge", *q, uv)
    faces.quad("floor", *landing, uv)
    if flight["style"] == "Ramp":
        faces.quad("floor", *slope, uv)
    else:
        steps = max(1, math.ceil((high - low) / .18))
        for i in range(steps):
            s = -run + (run + slope_end) * i / steps
            t = -run + (run + slope_end) * (i + 1) / steps
            y0 = low + (high - low) * i / steps
            y1 = low + (high - low) * (i + 1) / steps
            faces.quad("floor", *quad(flight, s, t, left, right, y1, y1), uv)
            faces.quad("edge", *quad(flight, s, s, left, right, y0, y1), uv)
    for span in (left, right):
        side = [point(flight, -run, span, low), point(flight, slope_end, span, high),
                point(flight, 0, span, high), point(flight, 0, span, low)]
        faces.quad("edge", *side, uv)
        collision.quad("edge", *side, uv)
    for label, mesh in (("Flight", faces), ("col_Flight", collision)):
        name = label + "_" + flight["upper"]
        primitives = [(materials.get(m), p, None, uvs, tris) for m, (p, uvs, tris) in mesh.parts.items()]
        writer.add_node(name, writer.add_mesh(name, primitives), extras=dict(room=flight["lower"], collide=False))
    for name, q in (("Slope", quad(flight, -run, slope_end, left + .3, right - .3, low, high)),
                    ("Landing", quad(flight, slope_end, .35, left + .3, right - .3, high, high))):
        vertices = [geometry.b2g(p) for p in q]
        writer.add_node("nav_" + name + "_" + flight["upper"],
                        writer.add_mesh(name, [(None, vertices, None, None, [(0, 1, 2), (0, 2, 3)])]))
