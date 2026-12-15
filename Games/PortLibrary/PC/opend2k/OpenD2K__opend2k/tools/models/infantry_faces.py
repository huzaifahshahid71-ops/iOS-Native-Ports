"""Fitted faces and headgear for the optional infantry field uniforms.

Head anatomy adapted from Dan Ulrich's CC0 "Head (Animation) - Realistic" in
Blender Studio's Human Base Meshes 1.4.1. See docs/3d-models.md for the source.
All construction here uses millimetres centred between the eyes, +Y forward,
then converts once to the kit's pixel coordinates at the head joint.
"""

from typing import NamedTuple

import numpy as np


class Portrait(NamedTuple):
    skin: str
    hair: str
    iris: str
    jaw: float       # width change per side in mm
    chin: float      # projection
    cheek: float
    bridge: float
    nostril: float
    brow: float      # height change
    length: float    # lower face
    beard: float     # density
    seed: int


FACES = {
    "LIGHT_INF": Portrait("c68c69", "443023", "5a6350",  3,  4,  1,  1,  0,  0,  -2, .30, 11),
    "TROOPER":   Portrait("996040", "221914", "523628",  7,  6,  4, -4,  4, -2,   2, .36, 22),
    "ENGINEER":  Portrait("d49c7a", "634028", "536374", -2,  2,  2,  0, -1,  2,  -3, .11, 33),
    "GRENADIER": Portrait("b27854", "291b14", "674322",  5,  7,  1,  4,  1, -1,   4, .82, 44),
    "SARDAUKAR": Portrait("bb8062", "372c22", "576060",  7,  7,  0,  3, -1, -3,   0, .18, 55),
    "THUMPER":   Portrait("be825c", "50382a", "564229",  2,  3, -1,  5,  1,  1,   4, .93, 66),
    "FREMEN":    Portrait("a56a45", "261912", "234676", -3,  5,  5,  4,  0, -1,   1, .61, 77),
    "SABOTEUR":  Portrait("bd8761", "28221d", "493c2e", -1,  3,  4, -1,  2,  0,  -5, .15, 88),
}

class Mouth(NamedTuple):
    width: float            # lateral change at each corner (mm)
    upper: float            # height ratios either side of the lip line
    lower: float
    bow: float              # cupid's bow and central tubercle
    corners: float          # lifted or downturned outer third
    skew: float             # resting asymmetry
    projection: float       # lower lip relative to upper
    warmth: float


MOUTHS = {
    #                  width  upper lower  bow  corners skew   depth   tint
    "LIGHT_INF": Mouth( 2.45, .68,  .90,  1.21,   .85,   .69,  -.27,   .89),
    "TROOPER":   Mouth( 4.70, .97, 1.10,  1.45, -1.12,  -.46,   .56,   .96),
    "ENGINEER":  Mouth(-.22,  .74,  .86,  1.14,  1.34,  -.54,  -.52,  1.04),
    "GRENADIER": Mouth( 3.18, .90,  .83,   .71,  -.55,   .86,  -.73,   .88),
    "SARDAUKAR": Mouth( 3.71, .58,  .71,   .64, -1.91,  -.23,  -.84,   .72),
    "THUMPER":   Mouth( 2.45, .68,  .86,   .54, -1.74,   .74,   .12,   .84),
    "FREMEN":    Mouth( 1.33, .86,  .81,  1.21,  -.81,  -.77,  -.59,   .91),
    "SABOTEUR":  Mouth( 1.03, .76,  .97,  1.39,   .66,  1.44,   .16,   .74),
}


def lip_shape(points, mouth):
    """Sculpt upper and lower volumes around one continuous line of contact."""
    x, y, z = points.T
    a = abs(x)
    h = z+71.93
    center = bell(x, 4.73)
    lobe = bell(a-7.5, 5.2)
    contact = bell(h, 9.5)
    corner = bell(a-22, 10.7)
    mask = smooth(y, 4, 16)*smooth(abs(h), 24, 11)
    # A shallow W, with two peaks above a softer, fuller lower lip.
    bow = mouth.bow*((.356*lobe-.223*center)*contact+.69*lobe*bell(h-8, 4))
    turn = (mouth.corners+mouth.skew*np.sign(x))*corner*bell(h, 14.5)
    compression = (np.where(h > 0, mouth.upper, mouth.lower)-1)*h*smooth(a, 29, 11)
    dx = mouth.width*(x/22)*smooth(a, 44, 23)
    dy = (.59*center + .43*lobe)*bell(h-3.1, 3.58)
    dy += (mouth.projection+.46*lobe-.29*center)*smooth(a, 22, 13)*bell(h+6, 6)
    dy -= (mouth.width*.14+.34)*bell(a-23, 6)*bell(h, 5.39)
    dy += 1.01*bell(a-4.8, 1.93)*bell(h-14, 6)*smooth(y, 22, 27)
    return np.stack((dx, dy, bow+turn+compression), axis=-1)*mask[:, None]


MM = .014
EYES = np.array([0., 1.11, 1.35])
LIFT = .18
TARGET = 2800


def load_head(bpy, path):
    """Append just the head collection. The eye centres define a stable origin."""
    name = "Head (Animation) - Realistic"
    with bpy.data.libraries.load(str(path), link=False) as (source, dest):
        if name not in source.collections:
            raise ValueError(f"{path} lacks {name}. Use Blender Studio Human Base Meshes v1.4.1.")
        dest.collections = [name]
    collection = dest.collections[0]
    bpy.context.scene.collection.children.link(collection)
    bpy.context.view_layer.update()
    base = "GEO-head_animation_realistic"

    def positions(suffix):
        obj = collection.all_objects[base + suffix]
        return np.array([obj.matrix_world @ v.co for v in obj.data.vertices]) * 1000

    try:
        l, r = positions(".sclera.L"), positions(".sclera.R")
        origin = (l.min(axis=0) + l.max(axis=0) + r.min(axis=0) + r.max(axis=0)) / 4
        points = (positions("") - origin) * (-1, -1, 1)
        polygons = [tuple(p.vertices) for p in collection.all_objects[base].data.polygons]
    finally:
        bpy.data.collections.remove(collection)
    return points, polygons


def bell(t, radius):
    return np.exp(-np.square(t / radius))


def smooth(t, start, end):
    a = np.clip((t-start)/(end-start), 0, 1)
    return a*a*(3-2*a)


def rgb(code):
    return np.array(list(bytes.fromhex(code)), dtype=float)/255


def sculpt(points, role_name):
    """Change bony landmarks without breaking the lid margins against the eyeball."""
    role = FACES[role_name]
    x, y, z = points.T
    a = np.abs(x)
    s = np.sign(x)
    front = smooth(y, -80, 5)
    jaw = smooth(y, -100, -23) * bell(z+80, 31) * smooth(a, 13, 49)
    chin = front * bell(z+101, 19) * bell(x, 31)
    cheek = front * bell(z+27, 21) * bell(a-48, 23)
    nose = bell(x, 13) * bell(z+27, 19) * smooth(y, 11, 33)
    ala = bell(a-13, 10) * bell(z+39, 13) * smooth(y, 11, 25)
    arch = front * bell(z-15, 10) * bell(a-28, 27)
    mouth = front * bell(z+70, 13) * bell(x, 29)
    age = role.beard
    dx = s*(role.jaw*jaw + .58*role.cheek*cheek + role.nostril*ala)
    dy = role.chin*chin + role.cheek*cheek + role.bridge*nose + (2.6-role.brow*.52)*arch
    dy -= (2+age*3)*bell(z+60, 19)*bell(a-43, 16)*front
    dy -= (4.38-role.nostril*.35)*mouth
    # Extra fullness along the chin and side of a short beard.
    beard = (max(0., role.beard-.56)*8 * smooth(y, -80, 5) * smooth(z, -58, -102))
    dy += beard
    dx += s*beard*smooth(a, 16, 50)
    # Deeper brow and a little less protrusion under the lower lid.
    dy -= 1.35*bell(a-32, 13)*bell(z+9, 3)*front
    dy += .65*bell(a-24, 21)*bell(z-10, 4)*front
    dz = role.brow*arch - role.length*smooth(-z, 27, 107)*front - beard
    # A little unevenness in the brows, septum, lip corners and jaw line.
    dx += np.sin(role.seed)*nose*1.6 + np.cos(role.seed)*chin*1.2
    dz += s*arch*np.sin(role.seed)*1.6
    # Vary the length of the nose, the width of the temples and the planes of
    # the cheeks. Two folds flank the mouth, strongest on the older faces.
    years = role.beard + .25*(role.seed in (22, 55))
    d = a-15-.43*(-z-43)
    dy += years*front*bell(z+60, 16)*(1.55*bell(d-7, 7) - 1.02*bell(d, 3.2))
    dx += s*bell(a-54, 18)*front*bell(z+9, 43)*np.cos(role.seed*.58)*2.65
    dy += role.bridge*.60*bell(x, 8)*bell(z+19, 13)*smooth(y, 17, 30)
    dz += bell(a, 17)*bell(z+37, 16)*smooth(y, 17, 30)*(-role.bridge*.56 + role.brow*.31)
    # Narrow the aperture and keep the lower lid seated on the cornea.
    socket = smooth(y, 3, 10)*bell(a-32, 13)
    lid = socket*((1.49+role.beard*.65)*bell(z+6, 5)-(.77-role.brow*.17)*bell(z-4, 3))
    # Vary the expression without exposing white above the iris.
    focus = bell(a-18, 12)*bell(z-10, 7)*front
    dz += lid - 1.68*focus
    dy += .85*focus
    dy += .68*lid*smooth(z, 0, -6)
    return points + np.stack((dx, dy, dz), axis=-1) + lip_shape(points, MOUTHS[role_name])


def brow_height(x, seed):
    t = np.clip((x-13)/41, 0, 1)
    return 10.1 + (3.8+1.15*np.sin(seed))*np.sin(t*np.pi) - 2.4*t**4 + np.sin(seed*.53)*1.3


def noise(x, y, seed):
    """Continuous value noise. Scale its inputs in millimetres, independent of UV islands."""
    def value(i, j):
        a = np.sin(i*133.123 + j*71.147 + seed*3.79)*83141.73
        return (a - np.floor(a))*2 - 1

    i, j = np.floor(x), np.floor(y)
    u, v = smooth(x-i, 0, 1), smooth(y-j, 0, 1)
    return ((1-u)*value(i, j)+u*value(i+1, j))*(1-v) + ((1-u)*value(i, j+1)+u*value(i+1, j+1))*v


def pigment(points, role_name):
    """Layer sun, vascular colour, facial hair and fine variation on the unposed face."""
    role = FACES[role_name]
    x, y, z = points.T
    a = abs(x)
    front = smooth(y, -31, 8)
    skin, hair = rgb(role.skin), rgb(role.hair)
    seed = role.seed
    color = np.tile(skin, (len(points), 1))

    def glaze(mask, target):
        color[:] += (target-color)*np.clip(mask[:, None], 0, 1)

    # Break up the pigment around cheekbones, ears, the bridge and temples.
    u, v = np.arctan2(x, y+80)*89, z + .18*y
    flecks = noise(u*1.1, v*1.1, seed)
    pores = noise(u*2.35, v*2.35, seed)
    clouds = noise(u*.13, v*.13, seed)
    glaze(smooth(z, -77, -135)*.67, skin*.5)
    glaze((bell(a-45, 28)*bell(z+29, 22)*front + smooth(a, 68, 87))*.52, skin*(1.09, .90, .90))
    glaze(front*bell(x, 19)*bell(z+34, 20)*.69, skin*(1.08, .90, .91))
    glaze(front*bell(x, 16)*bell(z+5, 14)*.40, skin*1.13)
    glaze(front*bell(a-40, 19)*bell(z+25, 16)*smooth(flecks, .61, .93)*.73, skin*(.63, .49, .41))
    # Eye socket, lid rims, shallow folds and short hairs following the arch.
    gaze = smooth(y, -18, 1)*bell(a-32, 19)*smooth(a, 9, 21)
    glaze(gaze*bell(z, 17)*.68, skin*(.69, .66, .72))
    glaze(gaze*bell(z+9, 4)*.62, skin*(.76, .64, .67))
    arc = (a-32)/15
    glaze(gaze*bell(z-4.1+arc*arc*5, 1.5)*.99, hair*.56)
    glaze(gaze*bell(z-7.9+arc*arc*5, .82)*.65, skin*.45)
    glaze(gaze*bell(z+12.4-arc*arc*4.6-.41*clouds, .76)*.32, skin*.52)
    glaze(gaze*bell(z+14.2-arc*arc*4.6-.51*clouds, 1.1)*.32, skin*1.19)
    outer = smooth(a, 42, 59)
    dz = z-brow_height(a, seed)-.45*np.sin(x*.17+role.seed)+1.62*bell(a-14, 15)
    hairs = noise((a-dz*(.6+outer))*1.68, dz*.47, seed)
    brow = smooth(a+clouds, 8.5, 18)*smooth(a, 57, 43)*smooth(y, -23, 8)
    width = 3.1 + role.beard*.88 - outer*1.72
    edge = smooth(abs(dz+.6*clouds)+hairs*1.9, width+1.3, width-2.5)
    glaze(brow*bell(dz, 6)*.24, hair)
    glaze(brow*edge*(.79+.41*hairs), hair*.73)
    # Sun creases. Angular lines fade towards the temple. Keep the nose
    # bridge and the centre of the cheek free of dark marks.
    age = role.beard + .18*(seed in (22, 55))
    fan = smooth(a, 44, 49)*smooth(a, 66, 52)*smooth(y, -31, -8)
    for slope in (-.68, -.23, .2):
        line = z+3-(a-43)*slope + .43*clouds + .25*flecks
        glaze(fan*age*bell(line, .72)*.66, skin*.40)
        glaze(fan*age*bell(line-1.26, .9)*.71, skin*1.35)
    fade = smooth(z, 8, 17)*smooth(z, 34, 24)*front
    glaze(fade*bell(a-5-.16*(z-10)+clouds, 1.42)*(.39+.28*age), skin*.54)
    if seed in (55, 77):
        # A small healed nick, across a brow or high on the cheek.
        centre = 17 if seed == 55 else -28
        offset = x - (27 if seed == 55 else -43) - .36*(z-centre) + clouds*.29
        scar = bell(z-centre, 11)
        glaze(scar*bell(offset, 1.48)*.74*front, skin*(.76, .64, .62))
        glaze(scar*bell(offset-.81, .97)*.86*front, skin*1.31)
    # Nostrils, philtrum, folds of the lip, corners and lower-lip occlusion.
    glaze(front*bell(a-10, 5)*bell(z+42.6, 3.4), (.135, .068, .048))
    glaze(front*bell(x, 4)*bell(z+54, 6)*.42, skin*.65)
    glaze(front*bell(z+88, 4.8)*bell(x, 18)*.49, skin*.52)
    glaze(front*bell(z+71, 3.8)*bell(a-22, 6)*.67, skin*.37)
    # A cropped hairline, shaved temples and sideburns tapering in front of the ear.
    hairline = -55 + 69*smooth(z, 4, 76) - 24*smooth(z, -16, -52) + 12*smooth(y, -47, -58)
    cap = smooth(hairline-y+clouds*4+flecks*4, -10, 7)*smooth(z, -104, -82)
    ears = smooth(a, 52, 70)*smooth(y, -141, -106)*smooth(y, -54, -72)*smooth(z, 26, 13)*smooth(z, -76, -52)
    glaze(cap*(1-ears)*(.9 + flecks*.16 + pores*.19), hair)
    # Centre of the cheeks stays bare. Individual roles vary from a clean
    # shave to a much darker, salt and pepper beard on cheek, chin and neck.
    jawline = -66 + .41*np.maximum(0, 8-y) + 9*smooth(a, 40, 67) + 6*smooth(y, -32, -53)
    trim = smooth(a, 14, 28)
    beard = smooth(jawline+clouds*4-z, -10, 9)*smooth(z, -136, -101)
    beard *= trim+(1-trim)*smooth(z, -81, -91)
    moustache = bell(z+56+9*(a/25)**2, 6.4)*smooth(a, 30, 21)*front
    beard = np.maximum(beard, np.maximum(moustache, bell(a-24, 5)*bell(z+78, 20)))
    whisker = noise((u-.35*v*np.sign(u))*1.57, v*.75, seed)
    beard *= smooth(y, -83, -51)*(1-ears)
    density = np.clip(role.beard + whisker*.54 + pores*.36 + clouds*.16, 0, 1)
    glaze(beard*.28, skin*(.65, .71, .82))
    glaze(beard*smooth(density, 0, 1)*(.35+.55*role.beard), hair*.86)
    if seed == 66:
        glaze(moustache*.63, hair*.85)
    glaze(beard*smooth(-whisker, .45, 1)*role.beard*(.83 if seed == 66 else .37), skin*1.19)
    # Keep the contact line slim. The peaks and outer corners take less
    # colour than the centre. Texture lines run across the lip, not along it.
    tint = MOUTHS[role_name].warmth
    rim = smooth(a, 24.7, 15.3)*front
    vertical = noise((x-.07*z)*.89, z*.28, seed)
    edge = z+71.89+.19*vertical
    top = 7.3+1.6*bell(a-6.7, 4.8)-1.4*bell(x, 3.83)-4.5*smooth(a, 9, 23)
    bottom = 9.79-4.1*smooth(a, 9.5, 22)
    upper = smooth(edge, top+1, top-2.1)*smooth(edge, -1.9, .6)
    lower = smooth(edge, -bottom-1, -bottom+2.6)*smooth(edge, .8, -1.2)
    glaze(rim*upper*(.86+.12*vertical)*tint, skin*(.76, .59, .66))
    glaze(rim*lower*(.83+.14*vertical)*tint, skin*(.86, .71, .76))
    glaze(rim*bell(edge+5.1, 1.2)*bell(x, 9.47)*.33, skin*(1.17, .99, 1.02))
    glaze(rim*bell(edge, .94)*.62, skin*(.46, .22, .21))
    glaze(smooth(23-y, 0, 5)*bell(z+71, 16)*bell(a, 21)*smooth(y, 3, 10), skin*(.24, .085, .087))
    # The crease extending down from each nostril and its lit edge.
    fold = a - 15 - (.095*role.beard+.38)*(-z-43) - .7*clouds
    depth = (.25 + .22*role.beard)*bell(z+57, 16)*smooth(z, -34, -45)*front
    glaze(depth*bell(fold, 1.65), skin*.46)
    glaze(depth*bell(fold-3.1, 3.2), skin*1.16)
    color *= (1 + .067*clouds + .071*flecks + .104*pores)[:, None]
    return np.clip(color, 0, 1)


def sample_surface(mesh, local, size):
    """Sample the procedural material in model space at texel centres on the head."""
    mesh.calc_loop_triangles()
    uv = np.array([d.uv[:] for d in mesh.uv_layers.active.data])*size-.5
    faces = np.array([t.loops[:] for t in mesh.loop_triangles])
    corners = uv[faces]
    ix = np.array([l.vertex_index for l in mesh.loops])[faces]
    # Vectorise each triangle's bounding box. Keep the closest triangle in the
    # gutter so texture filtering never pulls an unrelated colour into a seam.
    low = np.maximum(0, np.floor(corners.min(axis=1)-1)).astype(int)
    high = np.minimum(size, np.ceil(corners.max(axis=1)+2)).astype(int)
    dims = high-low
    areas = np.prod(dims, axis=1)
    k = np.repeat(np.arange(len(faces)), areas)
    steps = np.arange(len(k))-np.repeat(np.cumsum(areas)-areas, areas)
    i = low[k, 0]+steps % dims[k, 0]
    j = low[k, 1]+steps // dims[k, 0]
    origin, ab, ac = corners.transpose(1, 0, 2)
    ab, ac = ab-origin, ac-origin
    det = ab[:, 0]*ac[:, 1]-ab[:, 1]*ac[:, 0]
    base = np.stack((i, j), axis=-1)-origin[k]
    safe = np.where(abs(det) < 1e-10, 1., det)
    s = (ac[k, 1]*base[:, 0]-ac[k, 0]*base[:, 1])/safe[k]
    t = (ab[k, 0]*base[:, 1]-ab[k, 1]*base[:, 0])/safe[k]
    weights = np.stack((1-s-t, s, t), axis=1)
    clipped = weights.clip(0, 1)
    clipped /= clipped.sum(axis=1)[:, None]
    delta = base-clipped[:, 1:2]*ab[k]-clipped[:, 2:3]*ac[k]
    dist = np.square(delta).sum(axis=1)
    order = np.argsort(dist)
    order = order[dist[order] < 4]
    idx, use = np.unique((j*size+i)[order], return_index=True)
    mask = order[use]
    pts = np.einsum("ni,nij->nj", clipped[mask], local[ix[k[mask]]])
    return idx, pts


def skin_material(bpy, face, key, size=640):
    """Generate the temporary head material for the standard single-atlas bake."""
    import combat_tank_v3 as V3
    me = face.data
    V3.uv_unwrap([face], margin=.007)
    local = np.array([d.vector[:] for d in me.attributes["anatomy"].data])
    index, xyz = sample_surface(me, local, size)
    c = pigment(xyz, key)
    diffuse = np.ones((size*size, 4), dtype=np.float32)
    diffuse[index, :3] = np.where(c > .04045, ((c+.055)/1.055)**2.4, c/12.92)
    img = bpy.data.images.new("Pigment", size, size, alpha=False, float_buffer=True)
    img.pixels.foreach_set(diffuse.ravel())
    img.update()
    # Keep these coordinates independent of the final atlas UV unwrap.
    coords = np.array([d.uv[:] for d in me.uv_layers.active.data])
    me.uv_layers.remove(me.uv_layers.active)
    me.attributes.remove(me.attributes["anatomy"])
    mapping = me.attributes.new("portrait", "FLOAT_VECTOR", "CORNER")
    xyz = np.column_stack((coords, np.zeros(len(coords)))).astype(np.float32)
    mapping.data.foreach_set("vector", xyz.ravel())
    mat = me.materials[0]
    nt = mat.node_tree
    uv = nt.nodes.new("ShaderNodeAttribute")
    uv.attribute_name = "portrait"
    tex = nt.nodes.new("ShaderNodeTexImage")
    tex.image = img
    nt.links.new(uv.outputs["Vector"], tex.inputs["Vector"])
    b = nt.nodes["Principled BSDF"]
    r = nt.nodes.new("ShaderNodeValue")
    r.outputs[0].default_value = .68
    metal = nt.nodes.new("ShaderNodeValue")
    metal.outputs[0].default_value = 0
    nt.links.new(tex.outputs["Color"], b.inputs["Base Color"])
    nt.links.new(r.outputs[0], b.inputs["Roughness"])
    nt.links.new(metal.outputs[0], b.inputs["Metallic"])
    # The face gets much more of the final atlas than the neck and scalp.
    # Both use this one source, so no change in pigment at the boundary.
    nape = mat.copy()
    nape.name = "nape"
    me.materials.append(nape)
    for p in me.polygons:
        centre = local[list(p.vertices)].mean(axis=0)
        if centre[1] < -32 or centre[2] > 35 or centre[2] < -119:
            p.material_index = 1
    V3.UV_SCALE.update(complexion=7.65, nape=.85)
    result = {}
    for surface in (mat, nape):
        nt = surface.node_tree
        sockets = nt.nodes["Principled BSDF"].inputs
        props = tuple(sockets[k].links[0].from_socket for k in ("Base Color", "Roughness", "Metallic"))
        result[surface.name] = dict(mat=surface, sockets=props, emit=nt.nodes.new("ShaderNodeEmission"))
    return result


def eyes(role):
    """Two shaded corneal caps, with a dark limbus, recessed iris and warm sclera."""
    verts, polys, colors = [], [], []
    iris = rgb(role.iris)
    sclera = np.array([.265, .388, .544] if role is FACES["FREMEN"] else [.61, .545, .5])
    count = 16
    angles = np.arange(count)*2*np.pi/count
    for side in (-1, 1):
        cx = side*32.28
        for ri, (radius, pigment) in enumerate(((0, iris*.21), (2.63, iris*.14), (3.01, iris*.88),
                                                (5.11, iris*1.01), (5.84, iris*.45), (6.22, sclera),
                                                (9.1, sclera*.82), (11.85, sclera*.51))):
            start = len(verts)
            for i, angle in enumerate(angles):
                u = radius*np.cos(angle) - side*.27
                h = radius*np.sin(angle) - 1.40
                d = np.sqrt(max(.25, 12.02**2-u*u-h*h))
                verts.append((cx+u, d, h))
                shade = .99 - .3*smooth(h, .1, 4.1)
                if ri in (2, 3):
                    shade *= 1 + .21*np.sin(5.3*angle)
                colors.append(np.clip(pigment*shade, 0, 1))
                if ri == 0:
                    break
                j = (i+1) % count
                if ri == 1:
                    polys.append((start-1, start+j, start+i))
                else:
                    polys.append((start-count+i, start-count+j, start+j, start+i))
    return np.asarray(verts), polys, np.asarray(colors)


def eye_frame(frame):
    import infantry_kit as K

    return frame @ K.translate((0, 0, LIFT)) @ K.rot_x(-3) @ K.translate(EYES) @ np.diag((MM, MM, MM, 1))


def make_head(bpy, path, key, frame, px):
    """Fit the head, keeping the colour and expression controls on the same surface."""
    import infantry_facial_rig as rig
    role = FACES[key]
    base, faces = load_head(bpy, path)
    sculpted = sculpt(base, key)
    # Discard the bust below the collar.
    faces = [f for f in faces if min(base[list(f), 2]) >= -149 and min(base[list(f), 2]) < 58]

    m = eye_frame(frame)

    def mesh(name, points, polys, colors, roughness):
        me = bpy.data.meshes.new(name)
        v = points @ m[:3, :3].T + m[:3, 3]
        me.from_pydata((v*px).tolist(), [], polys)
        me.update()
        for p in me.polygons:
            p.use_smooth = True
        o = bpy.data.objects.new(name, me)
        bpy.context.scene.collection.objects.link(o)
        attr = me.color_attributes.new("Col", "FLOAT_COLOR", "CORNER")
        ids = np.array([l.vertex_index for l in me.loops])
        srgb = colors[ids]
        rgba = np.ones((len(ids), 4), dtype=np.float32)
        rgba[:, :3] = np.where(srgb > .04045, ((srgb+.055)/1.055)**2.4, srgb/12.92)
        attr.data.foreach_set("color", rgba.ravel())
        mat = bpy.data.materials.new(name)
        mat.use_nodes = True
        nodes = mat.node_tree.nodes
        shader = nodes["Principled BSDF"]
        shader.inputs["Roughness"].default_value = roughness
        color = nodes.new("ShaderNodeVertexColor")
        color.layer_name = "Col"
        mat.node_tree.links.new(color.outputs["Color"], shader.inputs["Base Color"])
        me.materials.append(mat)
        return o

    face = mesh("complexion", sculpted, faces, pigment(base, key), .68)
    coords = face.data.attributes.new("anatomy", "FLOAT_VECTOR", "POINT")
    coords.data.foreach_set("vector", base.astype(np.float32).ravel())
    cornea = eyes(role)
    eye = mesh("cornea", *cornea, .31)
    bpy.context.view_layer.objects.active = face
    mod = face.modifiers.new("Portrait", "DECIMATE")
    mod.ratio = min(1., TARGET / sum(len(f)-2 for f in faces))
    mod.use_collapse_triangulate = True
    bpy.ops.object.modifier_apply(modifier=mod.name)
    coords = np.array([d.vector[:] for d in face.data.attributes["anatomy"].data])
    rig.bind(face, eye, coords, cornea[0][:, 0])
    return [face, eye]


def goggles(suit, h, glass):
    """Fold the goggles back against the crown, clear of the eyebrows."""
    suit.faceplate("seal", (0, 1.27, h), (2.18, .44, .54), rx=20, n=12)
    if suit.key == "LIGHT_INF":
        suit.loft("binding", [(h-.114, 0, -.029, 1.449, 1.72, 2.19),
                              (h+.106, 0, -.052, 1.355, 1.607, 2.1)], n=16)
    else:
        suit.loft("binding", [(h-.103, 0, -.058, 1.386, 1.689),
                              (h+.119, .009, -.061, 1.336, 1.614)], n=16)
    for s in (-1, 1):
        suit.faceplate("ceramic", (1.13*s, 1.003, h), (.236, .22, .294), rx=20, rz=-s*51)
        suit.faceplate("binding", (.54*s, 1.37, h), (1.14, .33, .54), rx=16, rz=-s*17, n=12)
        suit.faceplate(glass, (.54*s, 1.48, h), (.94, .31, .398), rx=17, rz=-s*17, n=12)
        suit.box("glint" if glass == "bronze" else "chalk", (.51*s, 1.662, h+.062),
                 (.465, .049, .045), rx=19, rz=-s*17)


def comms(suit, outer):
    for s in (-1, 1):
        suit.faceplate("seal", (s*1.135, -.034, 1.027), (1.11, .38, 1.117), rz=-s*90, n=12)
        suit.faceplate(outer, (s*1.305, -.033, 1.044), (.941, .213, .902), rz=-s*90, n=12)
        suit.loft("seal", sorted([(s*1.397, -.063, 1.052, .291, .288),
                                  (s*1.455, -.063, 1.052, .263, .26)]), axis="x", n=10)
        suit.loft("burnish", sorted([(s*1.436, -.063, 1.052, .186, .182),
                                     (s*1.49, -.063, 1.052, .161, .16)]), axis="x", n=10)
        suit.box(outer, (s*1.502, -.065, 1.052), (.053, .16, .089))
        suit.tube("binding", (s*1.045, .41, 1.08), (s*.79, .58, -.16), .079)


def field_helmet(suit):
    heavy = suit.heavy
    span = 1.48 if heavy else 1.37
    # Neck guard, padded lining, rolled lower lip and separate fitted crown.
    suit.loft(.49, [(-.09, 0, -.77, span, .96, 3.1), (.31, 0, -.66, span, 1.11, 3.1),
                    (1.81, 0, -.53, span*.93, 1.12, 2.8)], n=16)
    suit.loft("seal", [(1.736, 0, -.012, span, 1.61, 2.3), (2.01, 0, 0, span*1.064, 1.72, 2.3)], n=16)
    suit.loft(1., [(1.842, 0, .03, span*1.096, 1.775, 2.35), (2.044, 0, -.004, span*1.071, 1.78, 2.25),
                   (2.55, 0, -.064, span*.91, 1.49), (2.914, 0, -.073, span*.61, 1.08),
                   (3.104, 0, -.063, span*.293, .62)], n=16)
    # A rib seated along the crown with a captive fastener at the rear.
    suit.loft(.75, [(-1.677, 2.073, 0, .14, .143), (-1.428, 2.501, 0, .23, .169),
                    (-.967, 2.878, 0, .16, .177), (-.641, 3.015, 0, .16, .179),
                    (.412, 3.044, 0, .15, .175), (.892, 2.878, 0, .157, .182),
                    (1.42, 2.504, 0, .174, .169), (1.779, 2.056, 0, .136, .154)], "y", 8)
    if not heavy:
        suit.faceplate(.64, (0, 1.758, 2.047), (.293, .182, .295), rx=20)
    suit.faceplate("ceramic", (0, -1.705, 1.548), (.763, .168, .412), n=8)
    suit.box("burnish", (0, -1.796, 1.536), (.481, .037, .103))
    if heavy:
        for s in (-1, 1):
            suit.faceplate("seal", (s*1.312, .003, .921), (1.701, .504, 1.603), rz=-s*90)
            suit.faceplate(.83, (s*1.501, -.022, .932), (1.577, .448, 1.397), rz=-s*90)
            suit.box("ochre", (s*1.727, .357, 1.096), (.073, .125, .743), rx=-11)
            for k in range(3):
                suit.box("ceramic", (s*1.735, -.204, .703+.188*k), (.07, .479, .076), rx=-7)
            suit.faceplate(.69, (s*1.164, .724, .73), (.528, .409, 1.277), ry=-s*8, rz=-s*33)
            suit.loft(.78, [(-1.49, 1.991, s*1.06, .212, .4), (-.81, 2.374, s*1.07, .385, .406),
                                (.48, 2.45, s*1.117, .37, .369), (1.379, 2.012, s*1.068, .154, .287)], "y", 8)
            suit.faceplate("ochre", (1.104*s, 1.449, 2.157), (.313, .19, .23), rz=-s*36)
    else:
        comms(suit, .78)
        goggles(suit, 2.345, "bronze")
    if heavy:
        suit.faceplate("ochre", (0, 1.515, 2.423), (.341, .198, .46), rx=41)


def cap(suit):
    scout = suit.key == "THUMPER"
    color = "binding" if scout else .98 if suit.tech else .51 if suit.stealth else "umber"
    if suit.stealth:
        suit.loft(.41, [(-.42, 0, -.517, 1.362, 1.053), (.67, 0, -.471, 1.364, 1.029),
                        (1.96, 0, -.45, 1.297, 1.106)], n=16)
    suit.loft(color, [(1.759, 0, -.055, 1.275, 1.55), (2.061, 0, -.046, 1.326, 1.623),
                      (2.598, .047, -.065, 1.061, 1.334), (2.93, .108, -.132, .784, .918),
                      (3.054, .081, -.084, .473, .571)], n=16)
    suit.loft("leather" if suit.key == "GRENADIER" else "weave",
              [(1.75, 0, -.015, 1.313, 1.592), (1.921, 0, -.015, 1.339, 1.645)], n=16)
    if scout or suit.stealth:
        goggles(suit, 2.114, "bronze" if scout else "blueglass")
    else:
        suit.loft(color, [(1.041, 1.879, 0, .103, 1.103, 4), (1.481, 1.889, 0, .088, 1.127, 3.5),
                          (1.859, 1.867, 0, .071, .776, 3), (2.013, 1.835, 0, .059, .303, 3)], "y", 12)
        suit.faceplate("chalk" if suit.tech else "ochre", (0, 1.536, 2.187), (.39, .142, .25), rx=24)
        suit.box(color, (.025, 1.621, 2.185), (.058, .042, .242), rx=24)
        if suit.tech:
            suit.box("chalk", (0, -1.584, 2.11), (.591, .094, .231), rx=-11)
        # Pressed cloth panel seams run into the covered crown button.
        seam = .79 if suit.tech else "leather"
        for s in (-1, 1):
            curve = [(.864*s, 1.143, 1.939), (.916*s, 1.116, 2.075), (.768*s, .907, 2.593),
                     (.582*s, .61, 2.912), (.086, -.036, 3.062)]
            for a, b in zip(curve, curve[1:]):
                suit.tube(seam, a, b, .036)
        suit.loft(seam, [(3.013, .081, -.084, .205, .192), (3.119, .081, -.084, .159, .156)], n=10)
    comms(suit, "leather" if scout else "ceramic")


def drape(suit, bands, *, drop=.0, roll=.0, offset=.0, n=24):
    """Continuous folds. A band shares its last ring with the next fabric.

    Profiles from bottom to top give height, radii and slope across the chest.
    Varying the slope gathers the folds at one end. Let them hang lower at
    the front and break up the outline slightly where the material bunches.
    """
    t = np.arange(n) * (2*np.pi/n)
    x, y = -np.sin(t), np.cos(t)
    previous = None
    for bi, (mat, profile) in enumerate(bands):
        verts = [] if previous is None else [previous]
        faces = []
        if not verts:
            faces.append(tuple(range(n-1, -1, -1)))
        for z, w, depth, slope in profile:
            ripple = .027*np.sin(3*t+z) + .014*np.sin(6*t-1.6*z) + .011*np.sin(8*t+.7*z)
            h = z+slope*x-drop*np.maximum(0, y)**2 + roll*(.65*np.sin(3*t-.6*z)+.35*np.cos(5*t))
            ring = np.stack((w*x*(1+ripple), depth*y*(1+ripple)+offset, h), axis=-1)
            if verts:
                start = (len(verts)-1)*n
                for a in range(n):
                    i, j = start+a, start+(a+1) % n
                    faces.append((i, j, j+n, i+n))
            verts.append(ring)
        if bi == len(bands)-1:
            end = n*len(verts)
            faces.append(tuple(range(end-n, end)))
        suit.put(mat, mesh=(np.concatenate(verts), faces))
        previous = verts[-1]


def hood(suit):
    suit.loft("drill", [(-.74, 0, -.401, 1.614, 1.512), (.24, .034, -.414, 1.526, 1.487),
                        (.843, -.021, -.419, 1.496, 1.312), (1.871, -.03, -.29, 1.456, 1.295),
                        (2.415, -.049, -.21, 1.291, 1.209)], n=20)
    for s in (-1, 1):
        suit.loft("webbing", [(-.584, 1.209*s, .46, .453, .856), (.373, 1.217*s, .431, .36, .827),
                              (1.218, 1.248*s, .361, .361, .725), (2.18, 1.027*s, .28, .263, .593)], n=14)
        suit.loft("linen", [(-.578, .91*s, .89, .302, .352), (-.169, .977*s, 1.104, .305, .383),
                            (.457, 1.115*s, 1.012, .286, .358), (1.288, 1.186*s, .974, .296, .426),
                            (1.635, 1.154*s, .891, .326, .398), (2.093, .944*s, .641, .266, .279)], n=12)
    # A strip tucks under itself across the forehead. The top has a softer
    # roll in the opposite direction. No rim intersects the opening at the sides.
    drape(suit, [
        ("linen", [(1.905, 1.54, 1.622, .075), (1.977, 1.638, 1.779, .121),
                   (2.101, 1.649, 1.799, .081), (2.213, 1.613, 1.759, .031),
                   (2.274, 1.522, 1.658, -.018)]),
        ("drill", [(2.361, 1.614, 1.791, -.086), (2.451, 1.597, 1.76, -.119),
                   (2.619, 1.49, 1.637, -.161), (2.689, 1.412, 1.537, -.126)]),
        ("linen", [(2.769, 1.457, 1.567, -.076), (2.852, 1.397, 1.507, -.052),
                   (3.034, 1.171, 1.272, .011), (3.183, .804, 1.046, .042),
                   (3.241, .434, .623, .031), (3.249, .153, .239, .011)])],
          drop=.054, roll=.066, offset=-.071)


def collar(suit):
    """The neck lining, mantle and fabric all follow the shoulders."""
    suit.loft("seal", [(4.83, 0, 0, 1.36, 1.233), (5.551, 0, -.072, 1.106, .957),
                       (5.801, 0, -.11, .934, .747)], n=14)
    if suit.desert:
        drape(suit, [
            ("linen", [(4.928, 2.273, 2.098, -.069), (5.078, 2.406, 2.284, .032),
                       (5.241, 2.409, 2.316, .149), (5.493, 2.288, 2.238, .174),
                       (5.606, 2.106, 2.153, .121), (5.643, 1.942, 2.001, .06)]),
            ("drill", [(5.773, 1.99, 2.063, -.065), (5.872, 1.892, 1.94, -.106),
                       (5.954, 1.665, 1.718, -.122), (5.923, 1.452, 1.49, -.088),
                       (5.723, 1.177, 1.177, .004)])], drop=.40, roll=.098, offset=.095)
    else:
        bright = suit.key in ("LIGHT_INF", "GRENADIER", "THUMPER")
        cloth = ("drill" if suit.key == "LIGHT_INF" else "webbing" if bright else
                 .53 if suit.stealth else "weave")
        drape(suit, [
            ("binding" if bright else "seal",
             [(5.057, 1.672, 1.672, -.071), (5.224, 1.84, 1.923, -.104),
              (5.416, 1.857, 1.911, .013), (5.537, 1.838, 1.84, .096), (5.589, 1.697, 1.721, .123)]),
            (cloth, [(5.692, 1.801, 1.873, .064), (5.779, 1.763, 1.821, -.014),
                     (5.876, 1.661, 1.702, -.089), (5.894, 1.526, 1.578, -.117),
                     (5.821, 1.272, 1.304, -.114), (5.667, 1.103, 1.054, -.062)])],
              drop=.373, roll=.055, offset=.062, n=20)


def headgear(suit):
    import infantry_kit as K
    import infantry_headwear as wear

    h = suit.d["head"]
    suit.on("head", h, h, h)
    suit.basis = suit.basis @ K.translate((0, 0, LIFT)) @ K.rot_x(-3)
    if suit.desert:
        hood(suit)
        wear.stillsuit(suit)
    elif suit.guard:
        wear.imperial(suit)
    elif suit.heavy or suit.key == "LIGHT_INF":
        field_helmet(suit)
        wear.chinstrap(suit)
    else:
        cap(suit)
        if suit.tech or suit.key == "GRENADIER":
            wear.shaded_eyes(suit)
        else:
            wear.chinstrap(suit)
