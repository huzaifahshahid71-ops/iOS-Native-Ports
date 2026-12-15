"""Shape a pair of field gloves from Blender Studio's CC0 realistic hand.

The source is the low-resolution cage by Dan Ulrich in Human Base Meshes
v1.4.1. Work in millimetres from the wrist of the right hand, X towards the
thumb and Z towards the palm. Mirror after bending so both sleeves fit alike.
"""

import numpy as np

MM = .01165


def load_hand(bpy, path):
    with bpy.data.libraries.load(str(path)) as (src, dest):
        names = [name for name in src.objects if name.split() == ["Hand", "-", "Realistic"]]
        if len(names) != 1:
            raise ValueError("Expected the realistic hand from Human Base Meshes v1.4.1.")
        dest.objects = names
    obj = dest.objects[0]
    try:
        # Keep the original cage. No armature, materials or modifiers from the library.
        vertices = np.array([v.co[:] for v in obj.data.vertices])[:, (0, 2, 1)] * (1000, -1000, 1000)
        faces = [tuple(p.vertices) for p in obj.data.polygons]
    finally:
        bpy.data.objects.remove(obj)
    keep = vertices[:, 1] > -20
    ix = np.cumsum(keep) - 1
    return vertices[keep], [tuple(int(ix[k]) for k in f) for f in faces if all(keep[k] for k in f)]


def ease(x, lo, hi):
    u = np.clip((x - lo) / (hi - lo), 0., 1.)
    return u*u*(3 - 2*u)


# The relaxed fingers fan out and curve slightly from knuckle to tip. Measure
# each centreline on the source cage to remove that curve before posing it.
LENGTH = (95, 116, 128, 140, 152, 164, 176, 188, 200)
FINGERS = (
    ((-32, -40, -44, -47, -49, -50, -50, -50, -50), (5, 9, 11, 14, 17, 20, 20, 20, 20)),
    ((-11, -12, -13, -13, -14, -13, -13, -12, -12), (1, 0, 0, 0, 3, 10, 16, 19, 19)),
    ((11, 12, 12, 13, 14, 16, 17, 18, 19), (-1, -3, -4, -3, -2, 1, 5, 10, 14)),
    ((32, 38, 42, 45, 48, 50, 52, 53, 53), (0, -1, -2, -2, 2, 5, 9, 12, 12)),
)


def thumb(points, style):
    # Local distance along the thumb and distances across the two pads.
    x, y, z = points.T
    along = .62*(x-39) + .785*(y-34)
    across = .785*(x-39) - .62*(y-34)
    d = (0, 23, 45, 67, 94)
    across -= np.interp(along, d, (0, 1, -2, -5, -6))
    h = z - np.interp(along, d, (16, 18, 21, 24, 25))
    far = style in ("cup", "round")
    # Open the saddle at the web. Fold the last joint back across the curve of the fingers.
    if style in ("loose", "resting"):
        path = ((39, 34, 16), (46, 52, 25), (49, 71, 33), (49, 91, 42), (43, 112, 55))
        if style == "resting":
            path = ((39, 34, 16), (43, 54, 25), (45, 70, 38), (44, 86, 51), (34, 105, 61))
    else:
        path = ((39, 34, 16), (47, 42, 35), (48, 47, 54),
                (42, 51 if far else 55, 75), (32 if far else 23, 65, 98 if far else 84))
    t = np.linspace(0, 94, 95)
    spine = np.array([np.interp(t, d, coord) for coord in zip(*path)]).T
    # Round off each change of direction and move the original cross-sections
    # in a continuous orthonormal frame. Keep the web attached to the palm.
    for _ in range(10):
        spine[1:-1] = (spine[:-2] + spine[2:] + 2*spine[1:-1]) * .25
    def unit(v):
        return v / np.maximum(np.linalg.norm(v, axis=1, keepdims=True), 1e-8)
    tangent = unit(np.gradient(spine, axis=0))
    u = unit(np.cross(tangent, (0, .35, 1)))
    v = np.cross(u, tangent)
    def sample(data):
        return np.array([np.interp(along, t, col) for col in data.T]).T
    return sample(spine) + 1.08*(sample(u)*across[:, None] + sample(v)*h[:, None])


def rest_fingers(y, lateral, thick, relaxed):
    # Three changes in curvature per finger, with the little finger closing
    # first. Integrate along the hand to keep the finger lengths constant.
    grid = np.arange(-21, 207)
    base = np.zeros_like(y)
    depth = np.zeros_like(y)
    angles = np.zeros_like(y)
    for k, length in enumerate((166, 193, 204, 189)):
        knuckle = (89, 99, 103, 99)[k]
        t = (grid - knuckle) / (length - knuckle)
        angle = (ease(t, -.16, .15)*(.43 - .044*k) +
                 ease(t, .29, .55)*(.94 - .103*k) + ease(t, .67, .86)*(.48 - .059*k))
        angle *= .82 if relaxed else 1.15
        middle = np.clip((lateral + 32) / 22., 0, 3)
        w = np.maximum(0., 1 - np.abs(middle - k))
        base += w * np.interp(y, grid, grid[0] - 1 + np.cumsum(np.cos(angle)))
        depth += w * np.interp(y, grid, np.cumsum(np.sin(angle)))
        angles += w * np.interp(y, grid, angle)
    return np.stack((lateral*1.074, base-thick*np.sin(angles), depth+thick*np.cos(angles)), axis=1)


def shape(hand, style, side):
    points, faces = hand
    x, y, z = points.T
    # A thumb point can overlap the index in a frontal projection near the web.
    web = ease(x + .22*z, 32, 53) * ease(y, 17, 42)
    web *= 1 - ease(y, 71, 85) * (1 - ease(x, 47, 54))
    # The index fingertip fans back into the thumb's X range beyond the web.
    web[y > 115] = 0
    finger = np.digitize(x, (-27, 0, 27))
    splay = (.62, .60, .52, .41) if style in ("loose", "resting") else (0., 0., 0., 0.)
    # Each fingertip finishes on a slightly different arc. Leave room for
    # the leather on the inside and for the raised knuckles on the back.
    width = np.interp(y, (-20, 0, 36, 80), (1.33, 1.19, 1.09, 1.06))
    lateral = x * width
    thick = z * np.interp(y, (-20, 0, 45, 95), (1.41, 1.25, 1.12, 1.04))
    for k, (xs, zs) in enumerate(FINGERS):
        weight = (finger == k) * ease(y, 91, 127)
        offset = x - np.interp(y, LENGTH, xs)
        closed = (-32.4, -12.8, 9.5, 33.4)[k] + offset * 1.067
        lateral += (closed - lateral) * weight * (1 - splay[k]*.31)
        thick += ((z - np.interp(y, LENGTH, zs))*1.13 - thick)*weight
    start, radius = {"closed": (76., 44.), "cup": (76., 63.5),
                     "round": (73., 61.), "loose": (79., 105.), "resting": (79., 105.)}[style]
    r = radius * np.choose(finger, (1., 1., 1., 1.035))
    if style == "round":
        r = r - .004 * lateral**2
    # Small changes of curvature over the joints keep the finger pads visible.
    arc = np.maximum(0., y-start)
    theta = arc / r
    theta += .055*np.sin(arc * .127)*ease(y, 99, 123)
    bent = np.stack((lateral, y - arc + (r - thick)*np.sin(theta),
                     r - (r - thick)*np.cos(theta)), axis=1)
    if style in ("loose", "resting"):
        bent = rest_fingers(y, lateral, thick*1.1, style == "loose")
    result = (bent + (thumb(points, style) - bent)*web[:, None])*MM
    # Roll the cuff inward where the glove enters the sleeve.
    result[:, 2] += .041*(1 - ease(y, 0, 35))
    # Remove tiny nail and skin creases under the glove material.
    edges = np.array([(a, b) for f in faces for a, b in zip(f, f[1:] + f[:1])])
    for _ in range(2):
        neighbours = np.zeros_like(result)
        np.add.at(neighbours, edges[:, 0], result[edges[:, 1]])
        count = np.bincount(edges[:, 0], minlength=len(points))
        result += .28 * (neighbours / np.maximum(count[:, None], 1) - result)
    centre = np.array([points[list(f)].mean(axis=0) for f in faces])
    u, v, h = centre.T
    panels = np.zeros(len(faces), dtype=np.int32)
    panels[(v < 13) | (v > 133) | ((v > 67) & (u > 61))] = 1
    panels[((u/34)**4 + ((v-69)/39)**4 < 1) & (h < 0)] = 2
    if side < 0:
        result[:, 0] *= -1
        faces = [f[::-1] for f in faces]
    return result, faces, panels


def gloves(suit, hand):
    from infantry_actor import SIDES, grasp
    leather = "webbing" if suit.tech or suit.desert else "suede"
    palm = "binding" if suit.tech or suit.desert else "weave"
    patch = "drill" if suit.tech or suit.desert else "hide"
    for suffix, side in SIDES:
        vertices, faces, patches = shape(hand, grasp(suit.key, side), side)
        suit.on("wrist"+suffix)
        suit.put(leather, mesh=(vertices, faces), panels=((palm, patch), patches), smooth=94)
        # A soft, tapered gusset between the leather and the rigid outer cuff.
        suit.loft(leather, [(-.33, 0, 0, .38, .44), (-.09, 0, 0, .43, .52),
                            (.14, .016, 0, .415, .48), (.29, .021, 0, .327, .455),
                            (.46, .038, 0, .28, .424)], "y", 12)
        suit.loft(palm, [(.05, 0, 0, .454, .523), (.13, .006, 0, .46, .512),
                         (.19, .013, 0, .413, .495)], "y", 12)
