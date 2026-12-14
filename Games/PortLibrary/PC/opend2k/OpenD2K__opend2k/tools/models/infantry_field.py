"""Desert field uniforms for the eight infantry_kit rigs.

The existing character generators supply the skeleton, fitted dimensions, clips,
effects and carried objects. Use --field-gear to change the clothing. Adding
--head-base also fits headwear, gloves, carried props and wrist animation.
The character coordinates and bone frames are those of infantry_kit.py. The main
colour blocks and contrasting outer edges have to read at normal playing size.
"""

import numpy as np

import infantry_kit as K

# Display RGB, metal, roughness, surface. The shared atlas uses the project's
# weathering shaders. The small areas of glass and exposed skin stay separate.
MATERIALS = {
    "emerald":  ((0.027, 0.254, 0.149), 0.31, 0.17, "steel"),
    "polar":    ((0.082, 0.248, 0.314), 0.29, 0.19, "steel"),
    "smoke":    ((0.118, 0.106, 0.107), 0.25, 0.29, "steel"),
    "reflection": ((0.559, 0.577, 0.559), 0.17, 0.29, "steel"),
    "mint":     ((0.653, 1.0, 0.727), 0.12, 0.17, "steel"),
    "indigo":   ((0.126, 0.245, 0.332), 0, 0.88, "paint"),
    "bluecloth": ((0.215, 0.407, 0.548), 0, 0.89, "paint"),
    "denim":    ((0.31, 0.576, 0.678), 0, 0.88, "paint"),
    "pitch":    ((0.039, 0.051, 0.068), 0, 0.90, "dark"),
    "basalt":   ((0.153, 0.172, 0.196), 0.32, 0.52, "steel"),
    "iron":     ((0.31, 0.335, 0.355), 0.50, 0.44, "steel"),
    "tarnish":  ((0.61, 0.467, 0.294), 0.47, 0.52, "steel"),
    "suede":    ((0.36, 0.30, 0.24), 0, 0.84, "rubber"),
    "hide":     ((0.46, 0.37, 0.27), 0, 0.74, "rubber"),
    "weave":    ((0.18, 0.21, 0.23), 0, 0.91, "rubber"),
    "binding":  ((0.30, 0.27, 0.22), 0, 0.84, "rubber"),
    "webbing":  ((0.54, 0.44, 0.31), 0, 0.82, "paint"),
    "drill":    ((0.72, 0.61, 0.43), 0, 0.88, "paint"),
    "linen":    ((0.88, 0.78, 0.59), 0, 0.90, "paint"),
    "chalk":    ((0.86, 0.86, 0.79), 0, 0.75, "paint"),
    "ceramic":  ((0.23, 0.28, 0.30), 0.17, 0.51, "steel"),
    "burnish":  ((0.59, 0.62, 0.60), 0.53, 0.42, "steel"),
    "seal":     ((0.082, 0.096, 0.12), 0, 0.71, "dark"),
    "ochre":    ((0.92, 0.54, 0.21), 0.17, 0.56, "paint"),
    "umber":    ((0.39, 0.23, 0.14), 0, 0.77, "rubber"),
    "leather":  ((0.41, 0.275, 0.155), 0, 0.72, "rubber"),
    "hair":     ((0.22, 0.154, 0.112), 0, 0.86, "dark"),
    "sunlit":   ((0.82, 0.55, 0.37), 0, 0.76, "dark"),
    "stubble":  ((0.54, 0.34, 0.23), 0, 0.90, "dark"),
    "bronze":   ((0.95, 0.52, 0.14), 0.37, 0.23, "steel"),
    "glint":    ((1.00, 0.79, 0.40), 0.30, 0.25, "steel"),
    "blueglass": ((0.13, 0.72, 0.97), 0.30, 0.24, "steel"),
    "jade":     ((0.30, 0.88, 0.51), 0.20, 0.20, "steel"),
}
PLAIN = ("sunlit", "stubble", "bronze", "glint", "blueglass", "jade", "mint", "polar", "reflection", "smoke", "emerald")


class Uniform:
    def __init__(self, key, dims, bones):
        self.key = key
        self.d = dims
        self.b = bones
        self.heavy = key in ("SARDAUKAR", "TROOPER")
        self.guard = key == "SARDAUKAR"
        self.desert = key == "FREMEN"
        self.tech = key == "ENGINEER"
        self.stealth = key == "SABOTEUR"
        self.parts = []

    def on(self, bone, x=1., y=1., z=1.):
        self.bone = bone
        self.basis = np.diag((x, y, z, 1.))

    def put(self, mat, shade=1., tm=None, **shape):
        # A number is the brightness of this panel in the player's house ramp.
        if isinstance(mat, (float, int)):
            mat, shade = "HOUSE", mat
        self.parts.append(dict(bone=self.bone, mat=mat, shade=shade,
                               tm=self.basis if tm is None else self.basis @ tm, **shape))

    def loft(self, mat, rings, axis="z", n=10, tm=None):
        self.put(mat, loft=rings, axis=axis, segs=n, tm=tm)

    def box(self, mat, at, size, ry=0, rx=0, rz=0):
        self.put(mat, box=((0, 0, 0), size), tm=K.translate(at) @ K.rot_z(rz) @ K.rot_y(ry) @ K.rot_x(rx))

    def faceplate(self, mat, at, size, ry=0, rx=0, rz=0, n=8):
        """A plate facing forward, with the outer edge bevelled."""
        w, d, h = (s / 2 for s in size)
        r = min(w * .3, h * .33, d * .68)
        self.loft(mat, [(-d, 0, 0, h, w, 4), (d-r, 0, 0, h, w, 4),
                        (d, 0, 0, h-r, w-r, 4)], "y", n,
                  K.translate(at) @ K.rot_z(rz) @ K.rot_y(ry) @ K.rot_x(rx))

    def tube(self, mat, a, b, r, n=6):
        """Cord, rolled piping or a stitch along a seam."""
        d = np.array(b) - a
        hint = (0, 0, 1) if abs(d[2]) < .95 * np.linalg.norm(d) else (1, 0, 0)
        self.loft(mat, [(0, 0, 0, r, r), (np.linalg.norm(d), 0, 0, r, r)], "y", n, K.frame(a, d, hint))

    def head(self):
        scale = self.d["head"]
        self.on("head", scale, scale, scale)
        self.loft("seal", [(-.55, 0, .14, .79, .86), (.56, 0, .22, .89, .93)])
        if self.key == "THUMPER":
            self.scout()
            return
        if self.desert:
            self.hood()
            return
        if self.guard:
            self.imperial_helm()
            return

        # A tapered jaw, cheekbones, brow and bridge. The lower face of the
        # technicians stays exposed. Other troops wear a sand wrap or a half mask.
        hidden = self.heavy or self.stealth
        self.loft("weave" if hidden else "sunlit",
                  [(.48, 0, .54, .99, 1.18, 2.8), (.82, 0, .47, 1.13, 1.29, 2.55),
                   (1.21, 0, .41, 1.23, 1.32, 2.4), (1.58, 0, .31, 1.2, 1.43),
                   (2.18, 0, .14, 1.07, 1.16), (2.43, 0, .1, .6, .75)], n=16)
        if not hidden:
            self.loft("sunlit", [(.69, 0, 1.73, .23, .13), (.81, 0, 1.76, .23, .29, 2.7),
                                 (1.38, 0, 1.56, .12, .17)], n=8)
            self.loft("stubble", [(-.08, 0, .94, .58, .69, 3), (.19, 0, .78, .82, .93, 3),
                                  (.51, 0, .53, 1.04, 1.24, 2.8)], n=16)
            self.faceplate("binding", (0, 1.756, .415), (.66, .065, .097))
        else:
            self.faceplate("ceramic", (0, 1.52, .48), (1.63, .68, 1.14), rx=-11)
            for x in (-.38, 0, .38):
                self.box("seal", (x, 1.86, .47), (.16, .08, .53), rx=-11)
            self.box("burnish", (0, 1.84, .83), (.78, .09, .11))

        cap = self.key in ("ENGINEER", "GRENADIER", "SABOTEUR")
        if cap:
            textile = {"ENGINEER": .99, "GRENADIER": "umber", "SABOTEUR": .47}[self.key]
            self.loft(textile, [(1.26, 0, -.02, 1.4, 1.75, 2.6), (1.94, 0, .03, 1.49, 1.83),
                                (2.54, .08, -.12, 1.12, 1.34), (2.69, .14, -.11, .59, .87)], n=12)
            self.loft("weave", [(1.36, 0, 0, 1.46, 1.79), (1.58, 0, 0, 1.49, 1.83)], n=12)
            if not self.stealth:
                self.faceplate(textile, (0, 1.72, 1.69), (2.44, 1.07, .19), rx=-8)
                self.box("chalk" if self.tech else "ochre", (0, 1.805, 2.02), (.56, .07, .25), rx=20)
            else:
                self.loft(textile, [(-.33, 0, -.65, 1.33, 1.14), (1.5, 0, -.46, 1.45, 1.28)])
                self.box("seal", (0, 1.832, 1.65), (1.68, .12, .21))
                self.loft(.26, [(1.26, 0, -.01, 1.53, 1.84), (1.71, 0, .03, 1.55, 1.87)], n=12)
            if self.tech:
                self.box("chalk", (0, -1.72, 1.93), (.72, .12, .26), rx=-11)
                self.tube(.59, (0, 1.58, 1.99), (0, .54, 2.56), .116)
                self.tube(.59, (0, .54, 2.56), (0, -.96, 2.61), .116)
            if self.key == "GRENADIER":
                self.loft("leather", [(1.41, 0, .01, 1.51, 1.87), (1.69, 0, .07, 1.52, 1.89)], n=12)
                self.tube("binding", (-1.38, .32, 1.57), (-1.11, .13, 2.51), .18)
        else:
            # A double shell. The lip throws a shadow over the goggles.
            self.loft(.49, [(-.16, 0, -.42, 1.47, 1.3, 3), (.78, 0, -.35, 1.62, 1.59, 3),
                            (1.85, 0, -.24, 1.48, 1.57, 2.5)], n=12)
            self.loft("seal", [(1.35, 0, .07, 1.6, 1.96, 2.3), (1.65, 0, .09, 1.72, 2.06, 2.3)], n=12)
            self.loft(1., [(1.54, 0, .11, 1.71, 2.13, 2.4), (1.84, 0, .10, 1.71, 2.07, 2.3),
                           (2.39, 0, -.01, 1.42, 1.66), (2.79, 0, -.14, .88, 1.01),
                           (2.86, 0, -.14, .52, .67)], n=12)
            self.faceplate(.63, (0, 2.09, 1.63), (2.14, .42, .24), rx=-9)
            # Raised centre rib with a small unit marker.
            self.loft(.61, [(-1.89, 1.75, 0, .19, .29, 3), (-1.31, 2.14, 0, .51, .28, 3),
                            (-.74, 2.4, 0, .61, .26, 3), (.48, 2.43, 0, .58, .26, 3),
                            (1.39, 2.16, 0, .53, .24, 3), (2.15, 1.79, 0, .15, .23, 3)], "y", 8)
            self.faceplate("ochre" if self.heavy else "chalk", (0, 1.88, 2.23),
                           (.36, .12, .72), rx=43)
            if self.heavy:
                for s in (-1, 1):
                    self.loft(.78, [(-1.88, 1.44, s*.89, .26, .48, 3), (-1.18, 1.78, s*.89, .72, .6, 3),
                                    (.09, 1.91, s*.91, .86, .59, 3), (1.66, 1.8, s*.96, .37, .44, 3)],
                              "y", 8)
                    self.faceplate("ochre", (1.25*s, 1.39, 1.87), (.43, .28, .34), rz=-s*41)
            self.loft("webbing", [(-.56, 0, -1.26, 1.42, .84), (.09, 0, -1.08, 1.49, .97),
                                  (.99, 0, -.84, 1.47, 1.06)])

        # Matte gasket around two angled lenses, with an upper sky reflection.
        self.faceplate("seal", (0, 1.48, 1.22), (2.57, .81, .87), n=12)
        for side in (-1, 1):
            lens = "blueglass" if self.tech or self.stealth else "bronze"
            self.faceplate(lens, (side*.604, 1.86, 1.21), (1.12, .34, .61), -side*5, 0, -side*16)
            self.box("chalk" if self.tech else "glint", (side*.584, 2.029, 1.34), (.76, .07, .107),
                     -side*4, rz=-side*16)
            self.faceplate("seal", (side*1.35, .29, .86), (1.22, .45, 1.26), rz=-side*90)
            self.faceplate(.82 if not cap else "ceramic", (side*1.56, .28, .89), (.96, .25, 1.03), rz=-side*90)
            self.box("burnish", (side*1.69, .47, .83), (.07, .35, .14))
            for y in (.04, .23, .42):
                self.box("seal", (side*1.686, y, 1.08), (.06, .09, .18), rx=14)
        if self.key in ("LIGHT_INF", "GRENADIER"):
            self.loft("drill" if self.key == "LIGHT_INF" else "webbing",
                      [(-.68, 0, .09, 1.38, 1.46), (-.11, 0, .34, 1.57, 1.62),
                       (.28, 0, .4, 1.47, 1.66), (.59, 0, .56, 1.19, 1.33)], n=12, tm=K.rot_y(8))
            self.loft("binding", [(-.47, 0, .23, 1.56, 1.77), (-.15, 0, .34, 1.61, 1.72)],
                      n=12, tm=K.rot_y(-10))

    def scout(self):
        # The scout wears his goggles high. Keep the brow and jaw as separate
        # planes of colour so his face reads in the small Enhanced views too.
        self.loft("stubble", [(-.17, 0, .87, .59, .66, 3.2), (.14, 0, .69, .86, 1.04, 3.1),
                              (.57, 0, .43, 1.13, 1.34, 2.65)], n=16)
        self.loft("sunlit", [(.54, 0, .44, 1.12, 1.31, 2.65), (.93, 0, .4, 1.26, 1.39, 2.55),
                             (1.14, 0, .37, 1.3, 1.35, 2.8), (1.28, 0, .31, 1.29, 1.37, 2.9),
                             (1.58, 0, .29, 1.34, 1.44, 2.6), (1.71, 0, .24, 1.31, 1.51, 2.6),
                             (2.18, 0, .13, 1.23, 1.38), (2.6, 0, .06, .91, 1.29)], n=16)
        self.loft("sunlit", [(.64, 0, 1.71, .21, .19), (.81, 0, 1.81, .26, .32, 2.5),
                             (1.56, 0, 1.57, .15, .22)], n=8)
        self.faceplate("hair", (0, 1.764, .406), (.71, .12, .074))
        self.faceplate("sunlit", (0, 1.735, .274), (.62, .08, .111))
        self.loft("hair", [(-.07, 0, -.57, 1.06, 1.01), (.48, 0, -.51, 1.36, 1.21),
                           (1.77, 0, -.32, 1.48, 1.5), (2.57, .02, -.09, 1.31, 1.55),
                           (2.87, .18, -.07, .88, 1.1)], n=12)
        for s in (-1, 1):
            self.faceplate("stubble", (s*.597, 1.61, 1.261), (.76, .209, .26), -s*7, rz=-s*17)
            self.faceplate("linen", (s*.544, 1.714, 1.257), (.51, .072, .111), -s*6, rz=-s*16)
            self.faceplate("hair", (s*.532, 1.744, 1.276), (.174, .056, .147), rz=-s*16)
            self.tube("hair", (s*.23, 1.766, 1.389), (s*.76, 1.655, 1.506), .087)
            self.tube("hair", (s*.76, 1.655, 1.506), (s*.971, 1.54, 1.453), .064)
            self.faceplate("sunlit", (s*1.263, .17, .92), (.68, .38, .95), rz=-s*90)
            self.faceplate("hair", (s*1.25, .75, .99), (.44, .25, 1.54), rz=-s*90)
        self.loft("leather", [(1.79, 0, .03, 1.55, 1.83), (2.29, 0, .03, 1.49, 1.82)], n=12)
        self.faceplate("binding", (0, 1.51, 2.07), (2.73, .67, .81), rx=14)
        for s in (-1, 1):
            self.faceplate("bronze", (.65*s, 1.77, 2.12), (1.09, .34, .56), rz=-s*21, rx=16)
            self.box("glint", (.62*s, 1.93, 2.19), (.79, .08, .13), rz=-s*21)
        self.loft("webbing", [(-.78, 0, 0, 1.4, 1.66), (-.34, 0, .09, 1.52, 1.67),
                              (.04, 0, 0, 1.48, 1.56)], n=12, tm=K.rot_y(-8))

    def hood(self):
        # The hood flares at the shoulders. Wraps cross the mouth at different
        # angles so both the blue eyes and the dark opening read from above.
        self.loft("drill", [(-.73, 0, -.33, 2., 1.88), (.27, 0, -.41, 1.91, 1.86),
                            (1.51, 0, -.28, 1.83, 1.92), (2.34, -.02, -.14, 1.55, 1.77),
                            (2.94, -.12, -.18, 1.11, 1.29), (3.17, -.11, -.23, .54, .72)], n=16)
        self.loft("webbing", [(.08, 0, -.14, 1.77, 1.76), (1.2, 0, .08, 1.81, 1.94),
                              (2.12, .02, .05, 1.72, 1.97)], n=16)
        self.loft("seal", [(1.09, 1.29, 0, .78, 1.43, 2.7), (1.69, 1.29, 0, .76, 1.51, 2.6),
                           (2.09, 1.3, 0, .62, 1.32, 3), (2.21, 1.3, 0, .54, 1.19, 3)], "y", 12)
        self.loft("linen", [(1.72, 0, -.02, 1.98, 2.49, 2.7), (1.94, .01, -.03, 2.01, 2.51, 2.7),
                            (2.51, .04, -.11, 1.77, 2.21), (2.78, .02, -.12, 1.54, 1.96)],
                  n=16, tm=K.translate((.12, 0, 0)) @ K.rot_y(-3))
        self.loft("drill", [(2.47, .03, -.09, 1.81, 2.29), (2.66, 0, -.11, 1.69, 2.18),
                            (2.97, -.06, -.19, 1.34, 1.65), (3.26, -.12, -.21, .71, .86)],
                  n=16, tm=K.translate((-.16, 0, 0)) @ K.rot_y(4))
        for s in (-1, 1):
            self.faceplate("blueglass", (.63*s, 2.18, 1.31), (.98, .24, .26), -s*9, rz=-s*13)
            self.box("chalk", (.56*s, 2.315, 1.335), (.24, .063, .121))
            self.tube("drill", (s*1.38, 1.17, .12), (s*1.4, 1.49, 1.91), .32)
        self.loft("binding", [(-.71, 0, .38, 1.72, 1.78), (.39, 0, .41, 1.79, 2.01),
                              (.97, 0, .76, 1.56, 1.6)], n=16)
        self.loft("drill", [(-.38, 0, .47, 1.81, 1.97), (.04, 0, .51, 1.89, 2.1),
                            (.65, 0, .56, 1.77, 1.94)], n=16, tm=K.rot_y(-13))
        self.loft("linen", [(-.87, 0, .06, 1.79, 2.), (-.54, 0, .06, 2.02, 2.34),
                            (.02, 0, .29, 1.91, 2.36)], n=16, tm=K.rot_y(12))

    def imperial_helm(self):
        # Broad brow and flared neck guard above a faceted jaw.
        self.loft(.49, [(-.43, 0, -.03, 1.82, 1.77, 3), (.25, 0, .01, 1.73, 1.91, 3),
                        (1.97, 0, .04, 1.56, 1.93, 2.65), (2.57, 0, .05, .96, 1.43)], n=12)
        self.loft("seal", [(.64, 0, .31, 1.61, 2.04, 3), (1.86, 0, .25, 1.63, 2.15, 3)], n=12)
        self.loft(1., [(1.54, 0, .18, 1.85, 2.33, 2.6), (1.9, 0, .18, 1.84, 2.28, 2.6),
                       (2.68, 0, -.12, 1.32, 1.72, 2.5), (2.89, 0, -.11, .86, 1.14)], n=12)
        self.loft(.65, [(-1.91, 1.69, 0, .25, .48), (-1.12, 2.39, 0, .72, .42),
                        (.58, 2.63, 0, .53, .42), (2.05, 2.08, 0, .4, .36),
                        (2.53, 1.71, 0, .21, .29)], "y", 8)
        self.faceplate("glint", (0, 2.36, 2.04), (.42, .15, .66), rx=39)
        self.faceplate("ceramic", (0, 1.78, .35), (1.61, 1.11, 1.52), rx=-11)
        for s in (-1, 1):
            self.faceplate("jade", (.72*s, 2.26, 1.25), (1.47, .24, .31), -s*7, rz=-s*15)
            self.faceplate(.89, (s*1.12, 1.58, .4), (.97, .92, 1.66), s*17, rz=-s*25)
            self.faceplate("seal", (s*1.53, .05, .53), (2.23, .67, 1.79), rz=-s*90)
            self.faceplate(.81, (s*1.75, .02, .56), (2.09, .49, 1.53), rz=-s*90)
            self.box("ochre", (s*2., .46, .71), (.09, .24, .95), rx=-19)
        for x in (-.43, -.15, .15, .43):
            self.box("seal", (x, 2.331, .38), (.15, .14, .75), rx=-11)
        self.box("burnish", (0, 2.22, -.13), (.87, .16, .15))

    def waist(self):
        self.on("pelvis", self.d["torso_w"], self.d["torso_d"])
        base = "drill" if self.desert else "chalk" if self.tech else .56
        self.loft(base, [(-1.11, 0, -.04, 1.79, 1.16), (-.49, 0, 0, 2.26, 1.51, 2.8),
                         (.84, 0, 0, 2.31, 1.41, 2.85), (1.48, 0, 0, 2.02, 1.27, 3)], n=12)
        self.loft("seal", [(.53, 0, 0, 2.42, 1.55, 3.1), (1.42, 0, 0, 2.35, 1.52, 3.1)], n=12)
        self.loft("binding", [(.66, 0, 0, 2.46, 1.58, 3.1), (1.27, 0, 0, 2.42, 1.57, 3.1)], n=12)
        if self.key != "GRENADIER":
            self.faceplate("burnish", (0, 1.58, .98), (1.08, .28, .74))
            self.box("red" if self.stealth else "ceramic", (0, 1.735, .99), (.67, .075, .37))
        for s in (-1, 1):
            self.box("webbing", (s*.79, 1.54, .92), (.22, .16, .9))
            if self.key != "GRENADIER":
                self.faceplate("weave" if self.guard or self.stealth else "webbing",
                               (s*1.57, 1.36, .51), (1.08, .79, 1.36), rz=-s*21)
                self.faceplate(.9 if self.guard else "binding", (s*1.63, 1.54, .89),
                               (1.12, .69, .62), rz=-s*21)
                self.box("burnish", (s*1.75, 1.837, .69), (.22, .12, .24), rz=-s*21)
            self.box("weave", (s*1.06, -1.51, 1.), (.34, .27, .93), rz=s*16)
        if self.desert:
            self.loft("drill", [(-1.8, 0, -.06, 2.64, 1.55, 2.5), (-.16, 0, -.02, 2.48, 1.55),
                                (.65, 0, -.08, 2.22, 1.33)], n=16)
            self.loft("webbing", [(-.28, 0, -.05, 2.55, 1.65), (.48, 0, -.06, 2.46, 1.56)],
                      n=16, tm=K.rot_y(7))
            self.loft("drill", [(-2.25, -.19, 1.39, 1.08, .39, 3), (-1.59, -.1, 1.41, 1.16, .43),
                                (.56, .26, 1.21, 1.02, .38)], n=12)
            self.tube("webbing", (-.66, 1.775, -2.13), (.09, 1.6, .33), .112)

    def tunic(self, collar=None):
        self.on("chest", self.d["torso_w"], self.d["torso_d"], self.d["neck_z"]/5.55)
        self.loft(.49 if self.stealth else .71,
                  [(-.38, 0, -.05, 2.03, 1.31, 2.5), (.89, 0, .04, 2.01, 1.35, 2.6),
                   (2.98, 0, .06, 2.45, 1.59, 2.5), (4.38, 0, .01, 2.69, 1.54, 2.7),
                   (5.16, 0, -.04, 2.29, 1.13), (5.58, 0, .03, 1.18, 1.)], n=12)
        # Neck seal and overlapping collar. Leave room for tilted faces.
        if collar:
            collar(self)
        else:
            self.loft("seal", [(4.44, 0, 0, 1.69, 1.46), (5.41, 0, -.11, 1.67, 1.33),
                               (5.98, 0, -.03, 1.09, 1.13)], n=12)
        if self.desert:
            # Pleated mantle drawn across both shoulders and pinned to one side.
            self.loft("webbing", [(3.69, 0, -.06, 2.36, 1.89, 2.5), (4.21, 0, .03, 2.58, 2.02, 2.7),
                                  (5.26, 0, 0, 1.84, 1.74)], n=16, tm=K.translate((.33, 0, 0)) @ K.rot_y(-4))
            self.loft("drill", [(4.14, 0, .03, 2.45, 2.21, 2.5), (4.51, 0, .12, 2.51, 2.2, 2.4),
                                (5.37, 0, .03, 1.96, 1.98)], n=16, tm=K.translate((-.46, 0, 0)) @ K.rot_y(6))
            if not collar:
                self.loft("linen", [(4.69, 0, .13, 2.49, 2.29), (5.03, 0, .11, 2.36, 2.31),
                                    (5.52, 0, .04, 1.92, 2.12)], n=16, tm=K.translate((.35, 0, 0)) @ K.rot_y(-4))
            self.faceplate("binding", (-1.56, 1.91, 4.33), (.76, .46, .71), ry=45, rz=23)
            self.faceplate("burnish", (-1.65, 2.09, 4.31), (.49, .24, .45), ry=45, rz=23)
            self.loft("webbing", [(-.76, -.3, -1.4, 1.76, .64, 2.7), (2., -.16, -1.35, 1.87, .87),
                                  (4.43, .22, -1.27, 1.55, .81)], n=12)
            for s in (-1, 1):
                self.loft("drill", [(-.68, -.3+s*1.04, -1.91, .21, .18), (1.84, -.23+s*.85, -2.11, .26, .21),
                                    (4.11, .21+s*.62, -1.97, .16, .15)], n=8)
        else:
            self.loft(.86, [(4.36, 0, .06, 1.84, 1.69), (4.73, 0, -.04, 1.97, 1.81),
                            (5.33, 0, -.22, 1.7, 1.59)], n=12)
            self.loft("binding" if self.key == "THUMPER" else .51,
                      [(5.22, 0, -.18, 1.77, 1.69), (5.47, 0, -.21, 1.7, 1.62)], n=12)
        if self.tech:
            self.faceplate(.94, (0, 1.44, 2.51), (2.19, .43, 3.24))
            self.box("ceramic", (0, 1.67, 2.55), (.14, .09, 3.02))
            for s in (-1, 1):
                self.loft("chalk", [(-.07, 1.16*s, 1.18, .27, .18, 4), (2.29, 1.35*s, 1.55, .28, .2, 4),
                                    (4.46, 1.51*s, 1.41, .29, .22, 4), (5.16, 1.54*s, .91, .27, .21, 4)], n=8)
                self.box("chalk", (s*1.37, -1.27, 2.53), (.44, .42, 5.04), ry=s*8, rz=s*16)
                self.box("burnish", (s*1.47, 1.64, 3.48), (.66, .22, .58), ry=s*6, rz=-s*17)
                self.box("weave", (s*1.49, 1.74, 3.49), (.37, .1, .32), ry=s*6, rz=-s*17)
            self.faceplate("ochre", (0, -1.47, 3.28), (1.72, .29, .72), rz=180)
            self.faceplate("weave", (-.53, 1.74, 3.43), (.84, .19, .97))
            self.faceplate("ochre", (-.53, 1.83, 3.43), (.75, .13, .78))
            self.box("chalk", (-.53, 1.89, 3.43), (.18, .11, .57), ry=-36)
            self.box("chalk", (-.34, 1.89, 3.45), (.13, .11, .24), ry=-36)
        elif self.stealth:
            for z in (1.31, 2.52, 3.73):
                self.faceplate(.64, (0, 1.38, z), (3.12, .65, 1.15))
            # A continuous diagonal harness curves round the chest at both ends.
            for s in (-1, 1):
                self.loft("strap", [(-2.13, s*1.13, 3.76, .23, .41, 4),
                                    (-1.54, s*1.58, 3.49, .19, .42, 4),
                                    (-.74, s*1.78, 3.09, .18, .43, 4),
                                    (.74, s*1.78, 2.22, .18, .43, 4),
                                    (1.53, s*1.54, 1.74, .19, .43, 4),
                                    (2.12, s*.78, 1.34, .21, .41, 4)], "x", 8)
                self.box("weave", (0, s*1.96, 2.67), (1.27, .33, .92), ry=31)
                self.box("burnish", (0, s*2.08, 2.68), (.84, .19, .68), ry=31)
            self.loft("strap", [(-.98, 1.39, 2.1, .41, .18, 4), (-.12, 1.15, 2.22, .4, .18, 4),
                                (.98, 1.39, 2.1, .41, .18, 4)], "y", 8)
            self.faceplate("red", (0, 2.19, 2.68), (.59, .15, .41), ry=31)
        elif not self.desert:
            self.vest()
        self.shoulders()
        if self.key in ("LIGHT_INF", "TROOPER", "GRENADIER", "THUMPER"):
            self.pack()

    def vest(self):
        # Cuirass. The abdominal plates and slack side straps overlap the waistband.
        soft = self.key == "THUMPER"
        edge = "glint" if self.guard else "ceramic" if self.heavy else "binding"
        self.faceplate("weave", (0, 1.42, 2.77), (4.04, .72, 4.04), n=12)
        for z in (1.11, 2.02):
            self.faceplate("umber" if soft else .78, (0, 1.69, z), (3.44, .51, .87), rx=-6)
        for s in (-1, 1):
            self.faceplate("webbing" if soft else 1., (s*.89, 1.76, 3.58), (1.81, .81, 2.11),
                           -s*6, 6, -s*12)
            self.loft("weave", [(.75, 1.47*s, 1.43, .29, .23, 4), (2.77, 1.65*s, 1.81, .29, .26, 4),
                                (4.44, 1.74*s, 1.74, .29, .23, 4), (5.26, 1.72*s, 1.04, .27, .22, 4)], n=8)
            self.loft(edge, [(1., 1.49*s, 1.62, .18, .14, 4), (2.77, 1.68*s, 2., .18, .16, 4),
                             (4.4, 1.76*s, 1.92, .18, .16, 4), (5.34, 1.74*s, .98, .18, .17, 4)], n=8)
            self.box("burnish", (1.76*s, 1.94, 3.56), (.61, .41, .47), ry=s*6, rz=-s*21)
            self.box("seal", (1.85*s, 2.14, 3.56), (.39, .07, .19), ry=s*6, rz=-s*21)
        self.box("ceramic", (0, 2.14, 3.64), (.17, .18, 1.85))
        if self.guard:
            self.faceplate(.94, (0, -1.38, 2.87), (3.6, .65, 3.92), rz=180)
            for s in (-1, 1):
                self.box("glint", (s*.81, -1.75, 3.38), (1.91, .21, .29), ry=-s*29)
                self.box("glint", (s*.74, 2.19, 3.81), (1.62, .15, .31), ry=-s*23, rz=-s*12)
                for k in range(3):
                    self.box("ceramic", (.69*s, -1.75, 1.66+k*.37), (.95, .18, .18))
        elif self.heavy:
            self.faceplate("ceramic", (0, 2.16, 3.2), (1.48, .54, 1.09))
            for x in (-.41, 0, .41):
                self.box("ochre", (x, 2.439, 3.25), (.17, .05, .61), ry=19)
        else:
            self.box("chalk" if not soft else "linen", (-.88, 2.17, 3.66), (.79, .13, .22), rz=12)
            self.faceplate("binding", (.81, 2.01, 2.68), (1.09, .59, 1.31), rz=-12)
            self.faceplate("webbing", (.87, 2.13, 3.05), (1.13, .52, .61), rz=-12)
            self.box("burnish", (.91, 2.4, 2.87), (.25, .08, .27), rz=-12)

    def shoulders(self):
        radius = 1.11 if self.heavy else .8 if self.stealth or self.tech else .91
        for s in (-1, 1):
            tm = K.translate((s*self.d["sh_w"]/self.d["torso_w"], 0, 4.45)) @ K.rot_y(s*17)
            tm = tm @ np.diag((radius, radius, radius, 1))
            self.loft(.48, [(-1.07, s*.28, 0, 1.08, 1.37, 2.5), (-.45, s*.24, 0, 1.17, 1.56, 2.5),
                            (.46, s*.07, 0, .98, 1.29)], n=12, tm=tm)
            self.loft(.82, [(-.69, s*.32, 0, 1.08, 1.52, 2.5), (-.43, s*.29, 0, 1.21, 1.67, 2.6),
                            (.19, s*.22, -.02, 1.17, 1.71, 2.6), (.79, .04*s, 0, 1., 1.41),
                            (.97, 0, .04, .71, 1.02)], n=12, tm=tm)
            trim = "glint" if self.guard else "ochre" if self.heavy else "chalk" if self.tech else .52
            self.loft(trim, [(-.54, s*.32, 0, 1.24, 1.72, 2.68), (-.33, s*.29, 0, 1.26, 1.76, 2.68)],
                      n=12, tm=tm)
            if self.desert:
                self.loft(.99, [(-.21, .29*s, 0, 1.23, 1.79, 2.65), (.41, .19*s, 0, 1.27, 1.76),
                                (1.02, .17*s, 0, 1.01, 1.31), (1.25, .26*s, 0, .73, 1.03)], n=12, tm=tm)
                self.loft(.66, [(-.22, .29*s, 0, 1.26, 1.81, 2.65), (-.05, .27*s, 0, 1.3, 1.83, 2.61)],
                          n=12, tm=tm)
                continue
            # A flat chamfer interrupts the curve below the coloured crown.
            extra = .21 if self.heavy else 0
            self.loft(1., [(-.04, .24*s, -.02, 1.31, 1.81, 2.85), (.18, .22*s, -.02, 1.29, 1.79, 2.85),
                           (.87+extra, .04*s, 0, 1.02, 1.53, 2.85), (1.04+extra, 0, 0, .86, 1.21, 2.65)],
                      n=12, tm=tm)
            # Rank marks follow the sloping facet. A single mark stays visible at play size.
            for k in ((-.29, .29) if self.guard or self.tech else (0.,)):
                self.put("glint" if self.guard else "chalk" if not self.stealth else "ceramic",
                         box=((0, 0, 0), (.19, .29, .87)),
                         tm=tm @ K.translate((s*1.3, k, .52+extra*.5)) @ K.rot_y(-s*29))
            self.put(.61, box=((0, .02, 1.03+extra), (.43, 1.86, .09)), tm=tm)

    def pack(self):
        self.on("chest", self.d["pack_w"], self.d["pack_d"], self.d["pack_h"])
        self.loft("webbing", [(-1.23, 0, -3.1, 1.94, 1.27, 3), (-.72, 0, -3.19, 2.51, 1.54, 4),
                              (3.61, 0, -3.21, 2.52, 1.59, 4), (4.73, 0, -3.16, 2.41, 1.46, 3.5),
                              (5.13, 0, -3.14, 1.88, 1.13, 3)], n=12)
        self.faceplate("drill", (0, -4.59, 3.63), (4.86, .86, 2.33), rz=180)
        self.faceplate("binding", (0, -4.63, .81), (3.92, 1., 2.52), rz=180)
        self.tube("binding", (-1.84, -5., 2.63), (1.84, -5., 2.63), .102)
        self.tube("binding", (-1.81, -4.93, 4.57), (1.81, -4.93, 4.57), .091)
        self.faceplate("drill", (0, -4.98, 1.41), (4., .65, 1.24), rz=180)
        self.box("weave", (0, -5.34, 1.16), (2.17, .16, .51))
        self.box(.92, (0, -5.44, 1.18), (1.93, .12, .38))
        self.box("binding", (0, -5.08, .11), (.38, .32, 1.41))
        # Bedroll and the bound selvage at the ends. Distinct from the square pack.
        self.loft("linen", [(-2.87, -3.12, 5.86, .86, .78), (-2.46, -3.13, 5.93, 1.12, .96),
                            (-1.84, -3.13, 5.91, 1.01, .87), (-.24, -3.1, 5.95, 1.19, .97),
                            (1.8, -3.13, 5.92, 1.03, .86), (2.41, -3.13, 5.91, 1.15, .96),
                            (2.86, -3.15, 5.88, .89, .78)], "x")
        self.tube("drill", (-2.78, -4., 5.69), (2.79, -4., 5.69), .17)
        for s in (-1, 1):
            rings = [(-.18, -3.13, 5.91, 1.17, .97), (.18, -3.13, 5.91, 1.17, .97)]
            self.loft("weave", rings, "x", tm=K.translate((s*1.74, 0, 0)))
            self.tube("binding", (s*2.85, -3.1, 5.89), (s*2.91, -3.1, 5.89), .54, 10)
            self.tube("drill", (s*2.9, -3.11, 5.89), (s*2.98, -3.11, 5.89), .32, 8)
            self.box("binding", (s*1.54, -4.97, 3.28), (.41, .27, 3.07))
            self.box("binding", (s*1.62, -4.46, 5.1), (.4, .26, 1.49), rx=-43)
            self.box("webbing", (s*1.54, -5.15, 3.91), (.22, .12, .84))
            self.box("burnish", (s*1.54, -5.09, 3.14), (.59, .24, .59))
            self.box("weave", (s*1.54, -5.21, 3.14), (.32, .12, .31))
            self.faceplate("binding", (s*2.58, -3.05, 1.11), (2.18, 1.12, 2.67), rz=-s*90)
            self.faceplate("webbing", (s*2.67, -3.07, 1.93), (2.28, 1.08, .93), rz=-s*90)
        self.box(.89, (0, -5.07, 3.84), (1.94, .17, .64))
        if self.heavy:
            for x in (-.43, 0, .43):
                self.box("ochre", (x, -5.18, 3.84), (.18, .09, .52), ry=-23)
        elif self.key == "GRENADIER":
            self.box("leather", (0, -5.17, 3.83), (1.19, .12, .21))
        else:
            self.box("chalk", (0, -5.17, 3.84), (.32, .09, .52))

    def thumper_straps(self):
        # The scout's portable marker shares the rig's carry node. Canvas windings,
        # two painted rings and a worn service badge break up the black silhouette.
        self.on("rifle")
        for y in (-2.47, -.29, 2.88):
            self.loft("binding", [(y-.28, 0, .95, 1.21, 1.21, 4), (y+.28, 0, .95, 1.21, 1.21, 4)], "y")
            self.loft("webbing", [(y-.16, 0, .95, 1.24, 1.24, 4), (y+.16, 0, .95, 1.24, 1.24, 4)], "y")
        self.loft("ceramic", [(-3.94, .27, .65, 1.3, 1.51, 3.5), (-3.46, 0, .95, 1.27, 1.27, 4)], "y")
        for y in (3.77, 4.13):
            self.loft("ochre", [(y-.08, 0, .95, 1.15, 1.15, 4), (y+.08, 0, .95, 1.15, 1.15, 4)], "y")
        self.faceplate("ceramic", (0, -6.13, .95), (2.52, .31, 2.28), rz=180)
        self.faceplate(.83, (0, -6.29, .95), (1.63, .21, 1.69), rz=180)
        self.faceplate("ceramic", (.95, 5.13, 0), (2.92, .23, 3.24))
        self.faceplate("seal", (.95, 5.28, 0), (2.26, .21, 2.58), ry=45)
        for k in (-1, 0, 1):
            self.box("webbing", (.95+k*.47, 5.37, 0), (.19, .09, 1.1), ry=17)
        for s in (-1, 1):
            self.faceplate("ceramic", (s*1.71, -5.03, .95), (1.67, .23, 2.02), rz=-s*90)
            self.box("ochre", (s*1.86, -5.06, .95), (.17, .42, 1.42), rx=20)


    def arm(self, suffix, s, wrist=False):
        r = self.d["arm"]
        self.on("upper_arm"+suffix, r, 1, r)
        self.loft(.78, [(-.48, 0, 0, .66, .7), (.34, 0, 0, .95, .89),
                        (1.51, 0, .026*s, .87, .84), (1.94, .03, -.05*s, .79, .76),
                        (2.31, -.07, 0, .92, .85), (2.55, .08, .02*s, .76, .77),
                        (2.89, -.01, 0, .8, .8), (3.45, 0, 0, .65, .63)], "y", 8)
        self.loft(.55, [(1.13, 0, 0, .95, .92), (1.56, 0, 0, .9, .88)], "y", 8)
        self.faceplate("weave" if not self.tech else "chalk", (.85*s, 1.52, -.02),
                       (.94, .24, .93), rz=-s*90)
        if not self.tech:
            self.box(1., (s*.99, 1.54, 0), (.1, .52, .26), rx=20)
        self.loft("weave", [(2.63, -.14, 0, .74, .83), (3.17, -.21, 0, .76, .81),
                            (3.58, -.21, 0, .53, .59)], "y", 8)
        self.on("forearm"+suffix, r, 1, r)
        fabric = "chalk" if self.tech else "drill" if self.desert else .65
        self.loft(fabric, [(-.26, 0, 0, .68, .69), (.6, 0, 0, .81, .78),
                           (1.43, 0, 0, .79, .75), (2.23, .04, 0, .68, .64),
                           (2.69, 0, 0, .62, .62)], "y", 8)
        self.loft("binding" if self.desert else "weave", [(.38, 0, 0, .86, .84), (.73, 0, 0, .87, .85)], "y", 8)
        self.loft("webbing" if self.desert else .96,
                  [(.64, .29, 0, .54, .77, 3), (1., .32, 0, .61, .8, 3),
                   (2.03, .32, 0, .52, .68, 3), (2.24, .32, 0, .42, .61, 3)], "y", 8)
        if s == -1 and not self.stealth:
            self.box("ceramic", (0, 1.43, .9), (.89, .74, .19), rx=-5)
            self.box("ochre" if not self.guard else "jade", (0, 1.52, .99), (.59, .25, .07), rx=-5)
        self.loft("seal", [(2.22, .02, 0, .72, .71), (2.46, 0, 0, .71, .71),
                           (2.73, 0, 0, .61, .62)], "y", 8)
        self.loft("burnish" if self.heavy else "webbing",
                  [(2.26, .02, 0, .74, .73), (2.43, 0, 0, .73, .72)], "y", 8)
        if not wrist:
            self.mitten(s)
        if self.tech:
            self.case(suffix, s, wrist)

    def mitten(self, s):
        glove = "webbing" if self.tech or self.desert else "weave"
        self.loft(glove, [(2.58, 0, 0, .58, .54), (3.09, -.02, .08*s, .71, .71, 3),
                          (3.65, .01, .06*s, .75, .73, 3), (4.11, .13, 0, .56, .61, 3),
                          (4.21, .17, -.04*s, .36, .44)], "y", 8)
        self.loft(glove, [(2.97, .17, -.42*s, .24, .29), (3.54, .4, -.57*s, .31, .32),
                          (3.84, .28, -.49*s, .2, .19)], "y", 6)
        tips = "drill" if self.desert else "binding" if self.tech else "seal"
        for x in (-.39, 0, .39):
            self.box(tips, (x, 3.78, .65), (.31, .56, .19), rx=-12)
        for z in (-.36, -.04, .28):
            self.box(tips, (0, 4.11, z), (.96, .13, .21), rx=9)

    def case(self, suffix, s, wrist):
        self.on("forearm"+suffix)
        if wrist:
            from infantry_actor import wrist_bind
            self.on("wrist"+suffix)
            self.basis = np.linalg.inv(wrist_bind(s)) @ K.translate((-.53*s, .61, 0))
        for y in (3.77, 5.72):
            self.loft("case_dark", [(y-.12, 0, 0, 1.28, .71, 5), (y+.12, 0, 0, 1.28, .71, 5)], "y", 12)
        for z in (-.81, .81):
            self.box("binding", (0, 4.73, z), (1.43, 2.34, .27))
            self.box("burnish", (.71*s, 4.24, z), (.16, .43, .37))
            self.box("ceramic", (.79*s, 4.25, z), (.08, .23, .18))
        for end in (-1, 1):
            self.box("case_dark", (0, 4.8, end*1.21), (.18, 1.92, .13))
            self.box("burnish", (0, 4.31, end*1.24), (.58, .26, .178))
        self.faceplate("ochre", (s*.69, 4.74, 0), (.81, .14, .91), rz=-s*90)
        self.box("chalk", (.775*s, 4.75, 0), (.075, .49, .19))

    def leg(self, suffix, s):
        r = self.d["leg"]
        self.on("thigh"+suffix, r, self.b["thigh"]/4.5, r)
        trouser = "chalk" if self.tech else "drill" if self.desert else .4 if self.stealth else .61
        self.loft(trouser, [(-.38, -.03, 0, .98, .93), (.51, -.06, 0, 1.19, 1.12),
                             (1.54, -.02, .03*s, 1.21, 1.1), (2.71, .04, 0, 1.08, .99),
                             (3.22, .11, -.07*s, .93, .93), (3.59, -.08, 0, 1.02, .94),
                             (3.87, .05, .01*s, .93, .87), (4.65, 0, 0, .81, .82)], "y")
        if self.desert:
            # The two coat tails follow the upper legs independently in long strides
            # and when prone. No rigid panel hangs down from the waist in a crawl.
            self.loft("drill", [(-.41, -.07, .01*s, 1.21, 1.13), (1.63, -.14, .04*s, 1.43, 1.34),
                                (3.87, -.28, .03*s, 1.61, 1.49), (4.72, -.31, .06*s, 1.66, 1.54)], "y", 12)
            self.loft("linen", [(3.94, -.28, .04*s, 1.65, 1.53), (4.38, -.31, .05*s, 1.69, 1.58)], "y", 12)
            self.tube("webbing", (1.12*s, .04, .33), (1.54*s, 4.69, .3), .16)
            self.tube("drill", (.54*s, .13, 1.02), (.44*s, 4.65, 1.23), .22)
            self.tube("drill", (.56*s, .73, -.98), (.71*s, 4.67, -1.71), .25)
        else:
            # Side pocket with a flap, reinforced seam and thigh band.
            self.tube("binding" if self.tech else .42, (1.02*s, .33, .36), (s*.86, 3.33, .39), .083)
            self.loft(.94 if self.tech else .49, [(2.58, .04, 0, 1.16, 1.09),
                                                  (2.92, .06, -.02*s, 1.12, 1.07)], "y")
            self.faceplate(.73 if not self.tech else "webbing", (s*1.04, 1.98, 0),
                           (1.58, .56, 1.43), rz=-s*90)
            self.box(.95 if not self.tech else "drill", (s*1.28, 1.47, 0), (.25, .59, 1.42))
            self.box("weave", (s*1.42, 1.68, 0), (.12, .26, .2))
            self.box("binding" if self.tech else .44, (s*1.31, 2.18, .37), (.14, .64, .1))
            if self.heavy:
                self.loft(.91, [(.62, .81, 0, .49, .88), (1.09, .87, 0, .54, .91, 3),
                                (2.64, .78, 0, .48, .79, 3), (2.97, .73, 0, .4, .67)], "y", 8)

        self.on("shin"+suffix, r, self.b["shin"]/4.1, r)
        self.loft(trouser, [(-.35, 0, 0, .83, .78), (.14, 0, 0, .97, .92),
                             (1.18, -.12, .04*s, .93, .87), (1.94, -.14, 0, .8, .79),
                             (2.21, -.02, 0, .87, .84), (2.67, .04, 0, .81, .78),
                             (3., -.02, 0, .69, .65)], "y", 8)
        if not self.desert:
            self.loft("weave", [(.48, -.07, 0, .99, .96), (.85, -.09, 0, .99, .92)], "y", 8)
            # Knee and shin protection. Local +Z points away from the flexing knee.
            self.loft("ceramic", [(-.7, .52, 0, .37, .49), (-.34, .58, 0, .59, .77, 3),
                                  (.39, .54, 0, .64, .77, 3), (.88, .53, 0, .51, .59)], "y", 8)
            self.loft(.99, [(-.47, .83, 0, .29, .46), (-.16, .86, 0, .41, .66, 3),
                            (.42, .84, 0, .38, .62, 3), (.73, .82, 0, .25, .5)], "y", 8)
            if self.heavy:
                self.loft(.81, [(.61, .57, 0, .42, .69), (1.24, .59, 0, .45, .74, 3),
                                (2.47, .51, 0, .4, .59)], "y", 8)
        else:
            self.loft("webbing", [(-.48, -.21, 0, 1.25, 1.27), (.35, -.26, 0, 1.56, 1.49),
                                  (2.51, -.32, 0, 1.72, 1.56)], "y", 12)
            self.loft("drill", [(-.22, -.26, 0, 1.58, 1.52), (.83, -.28, 0, 1.68, 1.58),
                                (2.19, -.31, 0, 1.77, 1.62)], "y", 12)
            self.loft("linen", [(1.74, -.31, 0, 1.82, 1.67), (2.22, -.32, 0, 1.84, 1.68)], "y", 12)
            self.tube("drill", (.52*s, -.27, 1.06), (.42*s, 2.17, 1.4), .21)
            self.tube("webbing", (.71*s, -.12, -1.6), (.76*s, 2.48, -1.78), .32)
        self.loft(.49 if self.tech else "weave",
                  [(2.51, 0, 0, .93, .89), (3.01, 0, 0, .9, .85), (3.79, 0, 0, .72, .68),
                   (4.21, 0, 0, .72, .69)], "y", 8)
        self.loft("seal", [(2.47, 0, 0, .95, .93), (2.86, 0, 0, .95, .92)], "y", 8)
        self.box("burnish", (s*.92, 2.66, 0), (.13, .31, .54))
        self.boot(suffix)

    def boot(self, suffix):
        r = self.d["boot"]
        self.on("foot"+suffix, r, r, r)
        self.loft("seal", [(-1.25, 0, .46, .89, 1.68, 3.6), (-1.09, 0, .46, .95, 1.75, 3.6),
                           (-.83, 0, .46, .91, 1.72, 3.6)], n=12)
        self.loft(.49 if self.tech else "weave", [(-.87, 0, .41, .9, 1.69, 3.6),
                                                   (-.49, 0, .47, .87, 1.6, 3.4),
                                                   (-.15, 0, .28, .81, 1.31, 3),
                                                   (.32, 0, 0, .81, 1., 2.5)],
                  n=12)
        self.loft("ceramic", [(-.95, 0, 1.3, .92, .91, 3.4), (-.48, 0, 1.32, .89, .88, 3),
                              (-.25, 0, 1.28, .74, .74, 3)], n=12)
        self.loft("weave", [(.46, .14, 0, .22, .58, 3), (.92, .23, 0, .23, .57, 3),
                            (1.46, -.24, 0, .24, .61, 3)], "y", 8)
        for y in (.91, 1.13, 1.35):
            self.box("binding", (0, y, .456-(y-.91)*.85), (1.12, .17, .124), rx=-34)

        for y in (-.79, -.23, 1.11, 1.71):
            self.box("seal", (0, y, -1.14), (1.83, .31, .22))


def outfit(key, dims, bones, base, portrait=None):
    suit = Uniform(key, dims, bones)
    suit.waist()
    if portrait:
        suit.tunic(portrait.collar)
        portrait.headgear(suit)
    else:
        suit.tunic()
        suit.head()
    for suffix, side in ((".L", -1), (".R", 1)):
        suit.arm(suffix, side, wrist=portrait is not None)
        suit.leg(suffix, side)
    if key == "THUMPER" and not portrait:
        suit.thumper_straps()
    retained = set(bones["fx"]) | {"rifle", "flash"}
    props = [p for p in base if p.get("fx") or p["bone"] in retained
             or p["mat"] in ("case", "case_dark", "lamp", "gren")]
    if portrait:
        import infantry_props
        props = list(infantry_props.dress(suit, props))
        if suit.guard:
            # The Imperial uniform uses the deep end of the team ramp.
            for part in suit.parts:
                if part["mat"] == "HOUSE":
                    part["shade"] *= .59 if part["bone"] == "chest" else .48
    return suit.parts + props
