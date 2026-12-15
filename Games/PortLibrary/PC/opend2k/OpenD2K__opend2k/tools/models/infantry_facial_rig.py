"""Local facial controls for the optional infantry head.

The eight controls all descend from the existing head. Joint positions are
millimetres in the sculpt's eye frame. The runtime reads the separation of
the eyes to recover the correct millimetre scale on every fitted uniform.
"""

import numpy as np

PIVOTS = {
    "eye.L": (-32.28, 0, 0),
    "eye.R": (32.28, 0, 0),
    "lid.upper": (0, 11, 3),
    "lid.lower": (0, 10, -6),
    "brow": (0, 18, 14),
    "jaw": (0, -57, -25),
    "lip.upper": (0, 28, -66),
    "lip.lower": (0, 26, -78),
}


def controls(arm_data, frame, px):
    """Add deform bones only. Existing actions continue to drive their parent."""
    from mathutils import Vector

    for name, pos in PIVOTS.items():
        bone = arm_data.edit_bones.new(name)
        bone.head = Vector((frame[:3, :3] @ pos + frame[:3, 3])*px)
        bone.tail = bone.head + Vector(frame[:3, 1])*(px*5)
        bone.parent = arm_data.edit_bones["head"]


def groups(obj, weights):
    for name, values in weights.items():
        group = obj.vertex_groups.new(name=name)
        for i in np.flatnonzero(values > 0):
            group.add([int(i)], float(values[i]), "REPLACE")


def bind(face, eyes, points, eye_x):
    """Build the weights after simplification and before the bodies are joined."""
    from infantry_faces import bell, smooth

    x, y, z = points.T
    a = abs(x)
    front = smooth(y, -6, 3)
    across = smooth(a, 14, 28)*smooth(a, 54, 39)*front
    upper = across*smooth(z, -1.9, .45)*smooth(z, 12, 4.5)
    lower = across*smooth(z, -1.4, -4.1)*smooth(z, -16, -7.5)
    brow = smooth(y, -17, 7)*bell(a-27, 24)*bell(z-14.4, 8)*(1-upper)
    # The upper and lower lips keep their own soft margins. The chin follows
    # a slow jaw hinge and the corners barely move during a quiet exhale.
    lip = smooth(a, 26, 13)*smooth(y, 7, 21)
    jaw = smooth(y, -64, 10)*smooth(z, -68, -88)*smooth(z, -145, -113)
    above = lip*smooth(z, -72.67, -70.93)*smooth(z, -54, -65)
    below = lip*smooth(z, -71.7, -73.18)*smooth(z, -93, -79)
    jaw *= 1-below
    weights = {"lid.upper": upper, "lid.lower": lower, "brow": brow,
               "jaw": jaw, "lip.upper": above, "lip.lower": below}
    # Leave room for the rigid head within the renderer's four byte weights.
    for values in weights.values():
        values[values < 1/255] = 0
    total = sum(weights.values())
    for values in weights.values():
        values /= np.maximum(1, total)
    weights["head"] = np.maximum(0, 1-sum(weights.values()))
    groups(face, weights)
    groups(eyes, {"eye.L": (eye_x < 0).astype(float), "eye.R": (eye_x >= 0).astype(float)})
