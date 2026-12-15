"""Role-specific headwear for the detailed infantry uniforms.

Work in the headgear basis used by infantry_faces. Each piece moves with
the head. Close-fitted parts allow for the animated jaw, lips and eyelids.
"""

import numpy as np

import infantry_kit as K


def cord(suit, mat, path, radius, sides=8):
    """Sweep a circular seam or hose along the cheek without a joint at every bend."""
    points = np.asarray(path)
    tangent = np.gradient(points, axis=0)
    angle = np.arange(sides) * (2*np.pi / sides)
    hint = (0, 0, 1)
    verts, faces = [], []
    for i, t in enumerate(tangent):
        axis = K.unit(t)
        x = K.unit(np.cross(hint, axis))
        hint = np.cross(axis, x)
        verts.extend(points[i] + radius*(np.cos(angle[:, None])*x + np.sin(angle[:, None])*hint))
        if i:
            for j in range(sides):
                a, b = sides*(i-1)+j, sides*(i-1)+(j+1) % sides
                faces.append((a, b, b+sides, a+sides))
    end = len(verts)
    faces += [tuple(range(sides-1, -1, -1)), tuple(range(end-sides, end))]
    suit.put(mat, mesh=(np.array(verts), faces), smooth=68)


def wrap(suit, mat, height, depth, width, drop, fold, phase=0):
    """Cloth rising at the sides of the face and turning over at the top."""
    profile = []
    for x in np.linspace(-1., 1., 21):
        a = abs(x)
        front = 1.48 - .22*x*x - .56*a**4
        ripple = .029*np.sin(7*x + phase) + .019*np.sin(11*x - .7*phase)
        z = height + a**1.84*drop + .47*ripple + .063*x*np.cos(phase)
        profile.append((x*width, front + depth + ripple, z, .147 + .053*a, fold*(1 + .26*a), 2.4))
    suit.loft(mat, profile, "x", n=10)


def stillsuit(suit):
    # The filter folds under the chin. Slate blue fabric catches the rim light
    # beneath the warm hood and the two thin lines meet a clip at one temple.
    wrap(suit, "indigo", -.103, -.047, 1.108, .71, .259)
    wrap(suit, "bluecloth", .019, .011, 1.081, .715, .153, 1.93)
    wrap(suit, "indigo", .159, .029, 1.022, .655, .132, 2.56)
    wrap(suit, "denim", .225, .033, 1.013, .627, .043, 2.71)
    # Small nasal seals. The asymmetric return crosses the cheek and disappears
    # between the hood folds. Keep the brow and the mouth free to move.
    for s in (-1, 1):
        suit.put("smoke", ball=((s*.126, 1.581, .728), (.068, .089, .052)), segs=10, rings=6)
    cord(suit, "seal", [(-.126, 1.578, .749), (-.123, 1.647, .69), (-.078, 1.668, .676),
                       (.058, 1.671, .677), (.128, 1.66, .692), (.129, 1.59, .756)], .032)
    cord(suit, "ceramic", [(.131, 1.628, .711), (.196, 1.61, .666), (.278, 1.527, .659),
                          (.368, 1.461, .686), (.534, 1.382, .742), (.715, 1.301, .822),
                          (.824, 1.229, .944), (.922, 1.145, 1.087), (1.066, .99, 1.172)], .046)
    suit.faceplate("binding", (.953, 1.183, 1.05), (.278, .21, .433), ry=19, rz=-36)
    suit.faceplate("tarnish", (.986, 1.294, 1.07), (.143, .095, .231), ry=19, rz=-36)


def shaded_eyes(suit):
    # Distinct shield shapes. A pale rolled seal on the technician's hood,
    # separate dark lenses and a stitched leather edge on the field cap.
    tech = suit.tech
    rim = "chalk" if tech else "leather"
    buckle = "burnish" if tech else "tarnish"
    if tech:
        suit.loft(.78, [(-.43, 0, -.38, 1.28, 1.205), (.24, 0, -.419, 1.358, 1.27),
                        (1.37, 0, -.42, 1.299, 1.219), (2., 0, -.286, 1.3, 1.291)], n=16)
    for s in (-1, 1):
        if tech:
            suit.loft(.91, [(-.265, .849*s, .43, .409, .698), (.325, .968*s, .583, .382, .647),
                            (1.24, 1.035*s, .48, .317, .748), (1.931, 1.051*s, .291, .311, .686)], n=12)
            cord(suit, "chalk", [(.58*s, 1.188, .018), (.771*s, 1.177, .386),
                                 (.835*s, 1.202, .745), (.91*s, 1.105, 1.164)], .066)
        if tech:
            suit.faceplate("seal", (1.194*s, .886, 1.374), (1.334, .292, .279), rz=-s*65)
        else:
            suit.faceplate("seal", (1.016*s, .839, 1.374), (1.404, .255, .365), rz=-s*67)
        side = 1.256 if tech else 1.111
        suit.faceplate(buckle, (side*s, .981, 1.365), (.23, .216, .416), rz=-s*61)
        x = .555 if tech else .527
        pitch = -5 if tech else 4
        for mat, w, h, d, y in (("seal", 1.123, .694, .33, 1.29), (rim, 1.085, .631, .237, 1.405),
                                 ("seal", 1.008, .574, .224, 1.48),
                                 ("polar" if tech else "smoke", .916, .485, .212, 1.531)):
            suit.faceplate(mat, (s*x, y, 1.36), (w, d, h), ry=-s*pitch, rz=-s*19, n=16)
        # A cool reflection along the upper third, tapering to the temple.
        suit.faceplate("blueglass" if tech else "reflection", (.532*s, 1.653, 1.467),
                       (.558, .029, .044), ry=-s*pitch, rz=-s*19, n=8)
    suit.faceplate("seal", (0, 1.571, 1.437), (.341, .192, .277), rx=12)
    suit.faceplate(buckle, (0, 1.678, 1.471), (.187, .049, .133))


def chinstrap(suit):
    if suit.stealth:
        wrap(suit, "weave", -.046, -.052, 1.057, .903, .257, 1.34)
        wrap(suit, .42, .084, -.036, 1.06, .969, .089)
        return
    if suit.key == "THUMPER":
        wrap(suit, "binding", -.10, -.068, 1.038, .45, .123, 1.05)
        return
    heavy = suit.heavy
    for s in (-1, 1):
        cord(suit, "seal", [(1.251*s, .309, 1.073), (1.134*s, .562, 1.074),
                            (.982*s, .778, .989), (.876*s, .979, .784),
                            (.748*s, 1.03, .47), (.618*s, 1.054, .244), (.416*s, 1.267, .04),
                            (.258*s, 1.348, -.054)], .104 if heavy else .069)
        suit.faceplate("iron" if heavy else "binding", (s*.732, 1.083, .475),
                       (.244, .146, .389), ry=s*19, rz=-s*33)
    suit.faceplate(.68 if heavy else "weave", (0, 1.373, -.061), (.92 if heavy else .72, .293, .365), rx=-14)


def imperial(suit):
    # Dark, fully enclosed cowl, with the swept brow distinct from the shoulder plates.
    suit.loft("basalt", [(-.54, 0, .051, 1.126, 1.26, 2.3), (-.24, 0, -.04, 1.391, 1.62, 2.24),
                         (.373, 0, -.021, 1.477, 1.688, 2.35), (1.157, 0, .012, 1.534, 1.689, 2.4),
                         (1.966, 0, -.093, 1.576, 1.762, 2.5), (2.31, 0, -.096, 1.455, 1.537)], n=20)
    suit.loft("iron", [(1.74, 0, -.109, 1.627, 1.896, 2.5), (1.9, 0, -.094, 1.684, 1.988, 2.5),
                       (2.41, 0, -.11, 1.54, 1.791, 2.5), (2.897, 0, -.17, 1.162, 1.293),
                       (3.119, 0, -.214, .718, .947), (3.185, 0, -.292, .382, .612)], n=20)
    suit.loft("basalt", [(1.783, 0, -.076, 1.688, 1.995, 2.66), (1.961, 0, -.073, 1.727, 2.013, 2.53),
                         (2.413, 0, -.105, 1.587, 1.82, 2.52), (2.79, 0, -.125, 1.29, 1.49, 2.23)], n=20)
    suit.loft(.46, [(-1.782, 2.129, 0, .173, .244), (-1.196, 2.951, 0, .124, .206),
                    (-.61, 3.147, 0, .126, .187), (.509, 3.095, 0, .165, .165),
                    (1.278, 2.705, 0, .134, .242), (1.947, 1.919, 0, .118, .257)], "y", 10)
    # Laminate a single curved visor over a dark socket. Stand-off increases
    # above the bridge of the nose, with a bright edge under the brow.
    for mat, lift, depth, thick, height in (("pitch", .02, 0., .261, .364), ("iron", .012, .145, .156, .276),
                                          ("seal", .007, .203, .139, .239), ("emerald", 0, .261, .115, .188),
                                          ("jade", -.016, .323, .073, .109), ("mint", .056, .373, .031, .017)):
        rings = [(x, y+depth, z+lift, thick*k, height*k, 3.2)
                 for x, y, z, k in [(-1.45, .703, 1.558, .33), (-1.27, 1.162, 1.511, .74),
                                    (-.92, 1.463, 1.463, 1.), (-.351, 1.709, 1.394, 1.),
                                    (0, 1.767, 1.375, .97), (.351, 1.709, 1.394, 1.),
                                    (.92, 1.463, 1.463, 1.), (1.27, 1.162, 1.511, .74),
                                    (1.45, .703, 1.558, .33)]]
        suit.loft(mat, rings, "x", 12)
    suit.loft("iron", [(-.244, 0, 1.078, .627, .673, 2.86), (.023, 0, 1.16, .866, .773, 2.73),
                       (.879, 0, 1.213, 1.061, .731, 2.41), (1.167, 0, 1.328, .711, .584, 2.65)], n=14)
    suit.loft("basalt", [(-.193, 0, 1.541, .438, .247, 3.21), (.03, 0, 1.604, .558, .42, 3.18),
                         (.822, 0, 1.676, .445, .433, 2.8), (1.128, 0, 1.706, .211, .314)], n=10)
    for s in (-1, 1):
        suit.faceplate("iron", (1.46*s, -.064, .916), (1.694, .485, 1.729), rz=-s*90, n=12)
        suit.faceplate("basalt", (1.617*s, -.052, .937), (1.45, .337, 1.54), rz=-s*90, n=12)
        suit.faceplate(.47, (1.731*s, -.273, .97), (.83, .212, 1.068), rz=-s*90)
        suit.box("glint", (1.839*s, -.213, .949), (.044, .115, .689), rx=-21)
        suit.faceplate("ceramic", (1.072*s, 1.075, .676), (1.103, .34, 1.112), ry=-s*19, rz=-s*43)
        for k in range(3):
            suit.faceplate("pitch", (s*.726, 1.751, .285+.193*k),
                           (.592, .134, .109), ry=-s*14, rz=-s*33)
        suit.faceplate("tarnish", (s*1.105, 1.526, 2.145), (.26, .086, .091), rx=21, rz=-s*33)
        for k in range(2):
            suit.faceplate("pitch", (1.394*s, .777+.184*k, 2.169), (.134, .126, .411),
                           rx=18, ry=-s*16, rz=-s*59)
    suit.faceplate("glint", (0, 1.873, 2.18), (.31, .128, .394), rx=29)
