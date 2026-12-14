#!/usr/bin/env python3
"""BBESTATE: a large bloodbath map for NotBlood Chosen, written as a Blood Map Maker project.

The map is painted on a 256-unit grid (each painted rectangle overwrites what was there), then every
area is cut into rectangles that become rooms (sectors). Cells nobody painted are solid wall.
Run:  python3 gen_bbestate.py  ->  BBESTATE.json (then build_map.js writes BBESTATE.MAP)

Layout (x east, y south; map units):
  centre   Great Garden (sky) 20480 x 16384: stepped dais with an obelisk, hedges, 4 small houses
           (door + 3 jump-through windows), 2 towers with lifts to a crenellated top.
  north    Manor: west/east foyers and libraries, stairs to a gallery and a long open balcony that
           overlooks the garden, a great hall with 3 lifts up to the gallery, hidden secret behind the dais.
  west     Cloister corridor, chapel with altar and 2 side galleries (4 lifts), catacombs, ossuary,
           outer corridor, a hidden secret behind the altar.
  east     Cloister corridor, courtyard (sky) with a tall watchtower, 2 barracks houses and a raised
           terrace (stairs + lift, secret behind it), storehouse with crates, roofless ruins.
  south    Graveyard (sky): sunken amphitheatre pit (stairs on two sides, 2 lifts), 2 mausoleums,
           2 bell towers with lifts, rows of headstones.
"""
import json
import os
import sys
from collections import defaultdict, deque

C = 256            # grid cell
SKY = 6144         # every sky area shares this ceiling (Build draws sky best that way)
DOOR_H = 1792      # door / porch opening height

# ---------------------------------------------------------------------------------------------
types = []         # index -> props
_type_key = {}


def T(floor, ceil=None, sky=False, fp=270, cp=568, wp=449, light=0, kind='room', secret=False,
      doorPic=302, speed=10, wait=30, key=0, rise=512, deco=False, name='', unique=False):
    if sky:
        ceil = SKY
    p = dict(floor=floor, ceil=ceil, sky=sky, floorPic=fp, ceilPic=cp, wallPic=wp, light=light,
             kind=kind, secret=secret, doorPic=doorPic, speed=speed, wait=wait, key=key, rise=rise,
             deco=deco, name=name)
    if kind != 'room' or secret:
        unique = True
    k = tuple(sorted((a, b) for a, b in p.items() if a != 'name'))
    if not unique and k in _type_key:
        return _type_key[k]
    types.append(p)
    _type_key[k] = len(types) - 1
    return len(types) - 1


def like(t, **over):
    p = dict(types[t])
    p.update(over)
    sky = p.pop('sky')
    return T(p.pop('floor'), None if sky else p.pop('ceil'), sky=sky,
             fp=p['floorPic'], cp=p['ceilPic'], wp=p['wallPic'], light=p['light'], deco=p['deco'],
             name=p['name'], kind=p['kind'], secret=p['secret'])


grid = {}


def paint(t, x0, y0, x1, y1):
    assert x0 < x1 and y0 < y1, (x0, y0, x1, y1)
    for v in (x0, y0, x1, y1):
        assert v % C == 0, (x0, y0, x1, y1)
    for cx in range(x0 // C, x1 // C):
        for cy in range(y0 // C, y1 // C):
            if t is None:
                grid.pop((cx, cy), None)
            else:
                grid[(cx, cy)] = t


def void(x0, y0, x1, y1):
    paint(None, x0, y0, x1, y1)


def mx(r):   # mirror east-west
    x0, y0, x1, y1 = r
    return (-x1, y0, -x0, y1)


def my(r):   # mirror north-south
    x0, y0, x1, y1 = r
    return (x0, -y1, x1, -y0)


def door(x0, y0, x1, y1, floor, pic=302, wait=40, speed=8):
    t = T(floor, floor + DOOR_H, kind='door', doorPic=pic, wait=wait, speed=speed, fp=274, cp=274, wp=pic)
    paint(t, x0, y0, x1, y1)
    return t


def lift(x0, y0, x1, y1, floor, rise, ceil=None, sky=False, fp=448, wp=448, speed=20, wait=30):
    t = T(floor, ceil, sky=sky, kind='lift', rise=rise, fp=fp, cp=448, wp=wp, speed=speed, wait=wait)
    paint(t, x0, y0, x1, y1)
    return t


def gap_door(rect, door_side, porch_type, floor, pic=302):
    """A doorway through a 512-thick wall: a 256 door on door_side ('n','s','w','e' half of the gap)
    and a 256 porch (roofed, as high as the door) on the other half, so the tall outdoor wall above
    keeps its own texture."""
    x0, y0, x1, y1 = rect
    if door_side in 'we':
        xm = (x0 + x1) // 2
        d = (x0, y0, xm, y1) if door_side == 'w' else (xm, y0, x1, y1)
        p = (xm, y0, x1, y1) if door_side == 'w' else (x0, y0, xm, y1)
    else:
        ym = (y0 + y1) // 2
        d = (x0, y0, x1, ym) if door_side == 'n' else (x0, ym, x1, y1)
        p = (x0, ym, x1, y1) if door_side == 'n' else (x0, y0, x1, ym)
    pt = like(porch_type, floor=floor, ceil=floor + DOOR_H, sky=False)
    paint(pt, *p)
    door(*d, floor, pic=pic)


def stairs(x0, y0, x1, y1, toward, f_from, f_to, base):
    """Steps across the rectangle; the floor climbs from f_from (beyond the start edge) to f_to on
    the last step. toward: direction of travel while climbing ('n','s','w','e')."""
    horiz = toward in 'we'
    length = (x1 - x0) if horiz else (y1 - y0)
    n = length // C
    for k in range(1, n + 1):
        f = f_from + (f_to - f_from) * k // n
        assert abs((f_to - f_from) // n) <= 192, 'steps too high'
        t = like(base, floor=f)
        if toward == 'e':
            paint(t, x0 + (k - 1) * C, y0, x0 + k * C, y1)
        elif toward == 'w':
            paint(t, x1 - k * C, y0, x1 - (k - 1) * C, y1)
        elif toward == 's':
            paint(t, x0, y0 + (k - 1) * C, x1, y0 + k * C)
        else:
            paint(t, x0, y1 - k * C, x1, y1 - (k - 1) * C)


def merlons(fp, top_t, lift_rect=None, step=512, h=512):
    """Battlements on the outer ring of a footprint: blocks h above the top, every other step."""
    x0, y0, x1, y1 = fp
    m = like(top_t, floor=types[top_t]['floor'] + h, deco=True, name='merlon')
    ring = []
    for x in range(x0, x1, C):
        ring.append((x, y0))
        ring.append((x, y1 - C))
    for y in range(y0 + C, y1 - C, C):
        ring.append((x0, y))
        ring.append((x1 - C, y))
    for (x, y) in ring:
        along = (x - x0) if (y == y0 or y == y1 - C) else (y - y0)
        corner = (x - x0 < 512 or x1 - x <= 512) and (y - y0 < 512 or y1 - y <= 512)
        if corner or (along // step) % 2 == 0:
            if lift_rect:
                lx0, ly0, lx1, ly1 = lift_rect
                if lx0 - C <= x < lx1 + C and ly0 - C <= y < ly1 + C:
                    continue
            paint(m, x, y, x + C, y + C)


def tower(fp, lift_rect, ground, top, wall=80, fl=255, light=-4):
    t_top = T(top, sky=True, fp=fl, wp=wall, light=light, name='tower top')
    paint(t_top, *fp)
    merlons(fp, t_top, lift_rect)
    lift(*lift_rect, ground, top - ground, sky=True, fp=fl, wp=wall)


def house(outer, door_wall, door_span, windows, floor, inside, porch_outdoor, wall_pic):
    """A small house: 512-thick walls, a door (porch outside), windows (sill 320, 1152 tall)."""
    x0, y0, x1, y1 = outer
    paint(inside, x0 + 512, y0 + 512, x1 - 512, y1 - 512)
    win = T(floor + 320, floor + 320 + 1152, fp=types[inside]['floorPic'], cp=types[inside]['ceilPic'],
            wp=wall_pic, light=types[inside]['light'], name='window')
    a, b = door_span
    if door_wall == 's':
        gap_door((a, y1 - 512, b, y1), 'n', porch_outdoor, floor, pic=5)
    elif door_wall == 'n':
        gap_door((a, y0, b, y0 + 512), 's', porch_outdoor, floor, pic=5)
    elif door_wall == 'e':
        gap_door((x1 - 512, a, x1, b), 'w', porch_outdoor, floor, pic=5)
    else:
        gap_door((x0, a, x0 + 512, b), 'e', porch_outdoor, floor, pic=5)
    for side, (a, b) in windows:
        if side == 'n':
            paint(win, a, y0, b, y0 + 512)
        elif side == 's':
            paint(win, a, y1 - 512, b, y1)
        elif side == 'w':
            paint(win, x0, a, x0 + 512, b)
        else:
            paint(win, x1 - 512, a, x1, b)


def flip_side(s, axis):
    if axis == 'x':
        return {'w': 'e', 'e': 'w'}.get(s, s)
    return {'n': 's', 's': 'n'}.get(s, s)


def house4(outer, door_wall, door_span, windows, floor, inside, porch, wall_pic):
    """The same house in all four corners (mirrored)."""
    for fx in (False, True):
        for fy in (False, True):
            o = outer
            dw, ds, ws = door_wall, door_span, list(windows)
            if fx:
                o = mx(o)
                dw = flip_side(dw, 'x')
                if dw in 'ns':
                    ds = (-ds[1], -ds[0])
                ws = [(flip_side(s, 'x'), (-b, -a) if s in 'ns' else (a, b)) for s, (a, b) in ws]
            if fy:
                o = my(o)
                dw = flip_side(dw, 'y')
                if dw in 'we':
                    ds = (-ds[1], -ds[0])
                ws = [(flip_side(s, 'y'), (-b, -a) if s in 'we' else (a, b)) for s, (a, b) in ws]
            house(o, dw, ds, ws, floor, inside, porch, wall_pic)


# =============================================================================================
# GREAT GARDEN  x -10240..10240, y -8192..8192
grass = T(0, sky=True, fp=253, wp=458, light=-4, name='garden')
paint(grass, -10240, -8192, 10240, 8192)
dais1 = T(128, sky=True, fp=255, wp=255, light=-4, name='dais')
dais2 = T(256, sky=True, fp=255, wp=255, light=-6, name='dais top')
paint(dais1, -3072, -3072, 3072, 3072)
paint(dais2, -2048, -2048, 2048, 2048)
void(-512, -512, 512, 512)                       # obelisk
hedge = T(640, sky=True, fp=253, wp=458, light=-4, deco=True, name='hedge')   # too high to climb
for sx in (-1, 1):                               # hedges
    for sy in (-1, 1):
        vr = (5120, 1024, 5632, 3584)
        if sx < 0:
            vr = mx(vr)
        if sy < 0:
            vr = my(vr)
        paint(hedge, *vr)
        hr = (1024, 5120, 3584, 5632)
        if sx < 0:
            hr = mx(hr)
        if sy < 0:
            hr = my(hr)
        paint(hedge, *hr)
# raised flower beds (cover you can hop onto) between the hedges and the dais
bed = T(192, sky=True, fp=287, wp=458, light=-4, name='flower bed')
for r in [(-7168, -3584, -6144, -1536), (-7168, 1536, -6144, 3584), (-1536, 6144, 1536, 6656), (-1536, -6656, 1536, -6144)]:
    paint(bed, *r)
    paint(bed, *mx(r))

# four little houses
h_in = T(0, 1792, fp=438, cp=448, wp=273, light=10, name='house')
void(-9216, -7168, -5632, -4096)
house4((-9216, -7168, -5632, -4096), 's', (-7936, -6912),
       [('n', (-7936, -6912)), ('w', (-6144, -5120)), ('e', (-6144, -5120))], 0, h_in, grass, 273)
# two garden towers (lift on the inner side, top at 1536)
for f in (lambda r: r, mx):
    void(*f((-9216, -1024, -7168, 1024)))
    tower(f((-9216, -1024, -7168, 1024)), f((-8192, -512, -7168, 512)), 0, 1536)

# =============================================================================================
# MANOR (north)  y -18432..-8192
m_hall = T(0, 3584, fp=568, cp=556, wp=556, light=6, name='great hall')
m_room = T(0, 2304, fp=287, cp=556, wp=556, light=4, name='manor room')
m_upper = T(1280, 3072, fp=287, cp=556, wp=556, light=2, name='gallery')
m_bal = T(1280, sky=True, fp=287, wp=556, light=-4, name='balcony')
m_stair = T(0, 3072, fp=287, cp=556, wp=556, light=6, name='manor stairs')
paint(m_hall, -6144, -16896, 6144, -11264)
for r in [(-5632, -15616, -5120, -15104), (-5632, -13056, -5120, -12544)]:   # hall pillars
    void(*r)
    void(*mx(r))
for r in [(-3328, -15616, -2816, -15104), (-3328, -13056, -2816, -12544)]:
    void(*r)
    void(*mx(r))
paint(like(m_hall, floor=128, fp=255), -2048, -16128, 2048, -15872)       # step
paint(like(m_hall, floor=256, fp=255), -2048, -16896, 2048, -16128)       # dais
# secret behind the hall's dais: a door that looks like the wall
sec_manor = T(256, 1792, fp=255, cp=255, wp=255, light=16, secret=True, name='manor secret')
paint(sec_manor, -1024, -18432, 1024, -17152)
door(-512, -17152, 512, -16896, 256, pic=556)
# gallery + pillars opening onto the balcony
paint(m_upper, -6144, -10752, 6144, -9472)
paint(m_upper, -6144, -9472, 6144, -9216)
for c in (-4096, -2048, 0, 2048, 4096):
    void(c - 256, -9472, c + 256, -9216)
paint(m_bal, -6144, -9216, 6144, -8192)
for c in (-5120, -3072, -1024, 1024, 3072, 5120):  # balustrade blocks, gaps to jump down
    paint(like(m_bal, floor=1280 + 512, deco=True, name='balustrade'), c - 512, -8448, c + 512, -8192)
# 3 lifts from the hall up to the gallery
for c in (-4096, 0, 4096):
    lift(c - 512, -11264, c + 512, -10752, 0, 1280, ceil=3072, fp=287, wp=556)
# west wing (and its mirror east)
for f in (lambda r: r, mx):
    paint(m_room, *f((-10240, -13824, -7936, -8704)))      # foyer
    paint(m_room, *f((-10240, -16896, -6656, -13824)))     # library
    paint(m_room, *f((-7936, -13824, -6656, -13312)))      # foot of the stairs
    r = f((-7680, -13312, -6656, -10752))
    stairs(*r, 's', 0, 1280, m_stair)
    paint(like(m_stair, floor=1280), *f((-7680, -10752, -6656, -8704)))   # landing
    paint(like(m_bal, name='ledge'), *f((-7680, -8704, -6656, -8192)))   # ledge over the garden
    paint(like(m_stair, floor=1280), *f((-6656, -10752, -6144, -9728)))   # to the gallery
    paint(like(m_stair, floor=1280), *f((-6656, -9216, -6144, -8704)))    # to the balcony
    gap_door(f((-9472, -8704, -8448, -8192)), 'n', grass, 0)               # foyer <-> garden
    ds = 'e' if f((0, 0, 1, 1))[0] == 0 else 'w'
    gap_door(f((-6656, -15360, -6144, -14336)), ds, m_room, 0)            # library <-> hall
# =============================================================================================
# WEST: cloister corridor, chapel, catacombs, ossuary
cor = T(0, 2304, fp=448, cp=255, wp=20, light=8, name='cloister')
paint(cor, -12288, -16384, -10752, 16384)
# corridor <-> library, garden, graveyard
gap_door((-10752, -15872, -10240, -14848), 'e', cor, 0)
for y in (-3584, 2560):
    gap_door((-10752, y, -10240, y + 1024), 'w', grass, 0, pic=2453)
paint(cor, -10752, -512, -10240, 512)                                   # open arch to the garden

chapel = T(0, 4096, fp=274, cp=568, wp=568, light=4, name='chapel')
paint(chapel, -20480, -6144, -12800, 6144)
for x in (-17664, -15616):
    for y in (-3840, 3328):
        void(x, y, x + 512, y + 512)
paint(like(chapel, floor=384, fp=255), -20480, -2048, -19200, 2048)      # altar
paint(like(chapel, floor=256, fp=255), -19200, -2048, -18944, 2048)
paint(like(chapel, floor=128, fp=255), -18944, -2048, -18688, 2048)
ch_gal = T(1024, 4096, fp=287, cp=568, wp=568, light=2, name='choir gallery')
for f in (lambda r: r, my):
    paint(ch_gal, *f((-19456, -6144, -13824, -5120)))
    lift(*f((-13824, -6144, -12800, -5120)), 0, 1024, ceil=4096, fp=287, wp=568)
    lift(*f((-20480, -6144, -19456, -5120)), 0, 1024, ceil=4096, fp=287, wp=568)
for y in (-3584, 2560):
    gap_door((-12800, y, -12288, y + 1024), 'w', cor, 0, pic=195)
paint(cor, -12800, -1024, -12288, 1024)                                 # wide arch
sec_chapel = T(384, 1920, fp=255, cp=255, wp=255, light=16, secret=True, name='chapel secret')
paint(sec_chapel, -22016, -1024, -20736, 1024)
door(-20736, -512, -20480, 512, 384, pic=568)

crypt = T(0, 2048, fp=270, cp=449, wp=449, light=12, name='catacombs')
paint(crypt, -23552, -12288, -12800, -6656)
for x in (-22016, -19968, -17920, -15872, -13824):
    for y in (-10752, -8704):
        void(x, y, x + 512, y + 512)
gap_door((-12800, -10240, -12288, -9216), 'w', cor, 0)
ring = T(0, 2048, fp=270, cp=449, wp=449, light=10, name='outer corridor')
paint(ring, -23552, -6656, -22528, 6656)

oss = T(0, 2048, fp=274, cp=449, wp=255, light=12, name='ossuary')
paint(oss, -23552, 6656, -12800, 12288)
paint(like(oss, floor=-256), -20480, 8192, -15872, 10752)               # sunken floor
for x in (-21504, -14848):
    for y in (7680, 11264):
        void(x, y, x + 512, y + 512)
gap_door((-12800, 9216, -12288, 10240), 'w', cor, 0)

# =============================================================================================
# EAST: cloister corridor, courtyard, storehouse, ruins
cor_e = T(0, 2304, fp=448, cp=255, wp=20, light=8, name='east cloister')
paint(cor_e, 10752, -16384, 12288, 16384)
gap_door((10240, -15872, 10752, -14848), 'w', cor_e, 0)
for y in (-3584, 2560):
    gap_door((10240, y, 10752, y + 1024), 'e', grass, 0, pic=2453)
paint(cor_e, 10240, -512, 10752, 512)

yard = T(0, sky=True, fp=438, wp=448, light=-4, name='courtyard')
paint(yard, 12800, -6144, 22528, 6144)
paint(cor_e, 12288, -1024, 12800, 1024)                                 # arch
for y in (-3584, 2560):
    gap_door((12288, y, 12800, y + 1024), 'w', yard, 0, pic=2453)
# watchtower (top 2048)
void(16384, -1024, 18432, 1024)
tower((16384, -1024, 18432, 1024), (16384, -512, 17408, 512), 0, 2048, wall=448, fl=255)
# barracks houses
b_in = T(0, 1792, fp=287, cp=448, wp=448, light=10, name='barracks')
void(14336, -5120, 17920, -2048)
void(14336, 2048, 17920, 5120)
house((14336, -5120, 17920, -2048), 's', (15616, 16640),
      [('n', (15616, 16640)), ('w', (-4096, -3072)), ('e', (-4096, -3072))], 0, b_in, yard, 448)
house((14336, 2048, 17920, 5120), 'n', (15616, 16640),
      [('s', (15616, 16640)), ('w', (3072, 4096)), ('e', (3072, 4096))], 0, b_in, yard, 448)
# raised terrace on the east side: stairs at the south end, lift at the north end
terr = T(1024, sky=True, fp=255, wp=80, light=-4, name='terrace')
paint(terr, 20480, -6144, 22528, 4096)
stairs(20480, 4096, 22528, 6144, 'n', 0, 1024, terr)
lift(19456, -6144, 20480, -5120, 0, 1024, sky=True, fp=255, wp=80)
for y0 in range(-4608, 3584, 1024):
    paint(like(terr, floor=1024 + 512, deco=True, name='merlon'), 20480, y0, 20736, y0 + 512)
sec_terr = T(1024, 2560, fp=255, cp=255, wp=255, light=16, secret=True, name='terrace secret')
paint(sec_terr, 22784, -1024, 24064, 1024)
door(22528, -512, 22784, 512, 1024, pic=80)

store = T(0, 2560, fp=448, cp=448, wp=448, light=8, name='storehouse')
paint(store, 12800, -12288, 23552, -6656)
crate1 = like(store, floor=320, fp=22, name='crate')
crate2 = like(store, floor=640, fp=22, name='crate high')
paint(crate1, 14336, -11264, 15360, -10240)
paint(crate2, 15360, -11264, 16384, -10240)
paint(crate1, 18432, -9216, 19456, -8192)
paint(crate2, 19456, -9216, 20480, -8192)
paint(crate1, 21504, -11264, 22528, -10240)
paint(crate1, 16896, -8704, 17920, -7680)
gap_door((12288, -10240, 12800, -9216), 'e', cor_e, 0)
for x in (13312, 16896):
    gap_door((x, -6656, x + 1024, -6144), 'n', yard, 0)

ruin = T(0, sky=True, fp=274, wp=80, light=0, name='ruins')
paint(ruin, 12800, 6656, 23552, 12288)
for r in [(14848, 7680, 15360, 10240), (15360, 9728, 17408, 10240), (19456, 8192, 19968, 11264),
          (19968, 8192, 21504, 8704)]:
    void(*r)
paint(like(ruin, floor=256, fp=270, name='rubble'), 21504, 10240, 23552, 12288)
gap_door((12288, 9216, 12800, 10240), 'w', ruin, 0)
for x in (13312, 16896):
    paint(yard, x, 6144, x + 1024, 6656)                               # open gates

# =============================================================================================
# GRAVEYARD (south)  y 8704..19456, floor -256
gy = T(-256, sky=True, fp=270, wp=80, light=2, name='graveyard')
paint(gy, -10240, 8704, 10240, 19456)
gate = T(-128, sky=True, fp=255, wp=80, light=0, name='gate')
for x0 in (-7168, -1024, 5120):
    paint(gate, x0, 8192, x0 + 2048, 8704)
pit = T(-1024, sky=True, fp=274, wp=255, light=4, name='pit')
paint(pit, -4096, 12800, 4096, 14848)
stairs(-4096, 11264, 4096, 12800, 's', -256, -1024, pit)        # down going south = climbing north
stairs(-4096, 14848, 4096, 16384, 'n', -256, -1024, pit)
paint(like(pit, floor=-768, fp=255), -512, 13312, 512, 14336)    # plinth in the middle
for x in (-2560, 2048):
    void(x, 13568, x + 512, 14080)
lift(3072, 13312, 4096, 14336, -1024, 768, sky=True, fp=255, wp=255)
lift(-4096, 13312, -3072, 14336, -1024, 768, sky=True, fp=255, wp=255)
# mausoleums
maus = T(-256, 1536, fp=270, cp=255, wp=255, light=12, name='mausoleum')
void(-9216, 10752, -5632, 13824)
house((-9216, 10752, -5632, 13824), 'e', (11776, 12800),
      [('n', (-7936, -6912)), ('s', (-7936, -6912)), ('w', (11776, 12800))], -256, maus, gy, 255)
void(5632, 10752, 9216, 13824)
house((5632, 10752, 9216, 13824), 'w', (11776, 12800),
      [('n', (6912, 7936)), ('s', (6912, 7936)), ('e', (11776, 12800))], -256, maus, gy, 255)
# bell towers (top 1280)
for f in (lambda r: r, mx):
    void(*f((-9216, 16384, -7168, 18432)))
    tower(f((-9216, 16384, -7168, 18432)), f((-8704, 16384, -7680, 17408)), -256, 1280)
# headstones (cover you can shoot over)
stone = T(-256 + 448, sky=True, fp=255, wp=255, light=2, deco=True, name='headstone')
for x0 in (512, 2048, 3584, 5376):
    for y0 in (9728, 17408):
        paint(stone, x0, y0, x0 + 256, y0 + 512)
        paint(stone, -x0 - 256, y0, -x0, y0 + 512)
# corridors <-> graveyard
for xs, side in ((-10752, 'w'), (10240, 'e')):
    r = (xs, 14848, xs + 512, 15872)
    # the corridor is at 0, the graveyard at -256: door and porch at 0, then a step of -128
    gap_door(r, side, gy, 0, pic=2453)
    st = (xs + 512, 14848, xs + 768, 15872) if side == 'w' else (xs - 256, 14848, xs, 15872)
    paint(like(gy, floor=-128, name='step'), *st)

# =============================================================================================
# THINGS
things = []


def th(t, x, y, ang=0):
    things.append({'type': t, 'x': x // C * C + C // 2, 'y': y // C * C + C // 2, 'ang': ang})


E, S, W, N = 0, 512, 1024, 1536
# single player start (garden, south of the dais, facing north)
th(1, 0, 4608, N)
# 8 bloodbath starts, one per area
for x, y, a in [(-1024, 4608, N),        # garden south
                (0, -13824, S),          # great hall
                (-16384, 0, E),          # chapel
                (-18944, -9728, E),      # catacombs
                (17408, -7424, S),       # storehouse
                (14080, 0, E),           # courtyard
                (0, 18688, N),           # graveyard south
                (-18432, 11520, E)]:     # ossuary
    th(2, x, y, a)

# weapons
th(41, -7424, -5632)     # shotgun, NW house
th(41, 7424, 5632)       # shotgun, SE house
th(41, 0, -12288)        # shotgun, great hall
th(41, -11520, 6400)     # shotgun, west cloister
th(41, 11520, -6400)     # shotgun, east cloister
th(41, 0, 18176)         # shotgun, graveyard
th(43, -7424, 5632)      # flare gun, SW house
th(43, 7424, -5632)      # flare gun, NE house
th(43, -8448, -15360)    # flare gun, west library
th(42, 1536, 0)          # tommy gun, dais top
th(42, 0, -9984)         # tommy gun, gallery
th(42, 15872, 0)         # tommy gun, courtyard
th(42, -16384, -9728)    # tommy gun, catacombs
th(46, -8704, 768)       # napalm, west garden tower top
th(46, 0, 14592)         # napalm, pit (south of the plinth)
th(45, 17920, 256)       # tesla, watchtower top
th(45, 8704, -768)       # tesla, east garden tower top
th(49, -8448, -9984)     # TNT, west landing
th(49, 8448, -9984)      # TNT, east landing
th(49, 18432, 9472)      # TNT, ruins
th(48, -7424, 12288)     # spray can, west mausoleum
th(48, 8448, -15360)     # spray can, east library
th(50, -19840, 0)        # life leech, chapel altar
th(44, 22016, 9472)      # voodoo doll, ruins (far corner)

# ammo
for x, y, t in [(-1536, 0, 68), (0, 1536, 72), (0, -1536, 69), (2304, 2304, 67), (-2304, -2304, 67),
                (-6656, -5632, 67), (6656, 5632, 67), (-6656, 5632, 76), (6656, -5632, 76),
                (-8704, -768, 79), (8704, 256, 73), (17920, -768, 73), (0, 14080, 79),
                (-512, 14080, 79), (-4864, -13824, 68), (4864, -13824, 72), (0, -10240, 72),
                (-3584, -9984, 69), (3584, -9984, 69), (-9216, -10240, 63), (9216, -10240, 62),
                (-8448, -14848, 76), (8448, -14848, 60), (-11520, -6400, 68), (11520, 6400, 72),
                (-11520, 12800, 69), (11520, -12800, 69), (-16384, -2304, 68), (-16384, 2304, 72),
                (-16384, -5632, 73), (-16384, 5632, 79), (-21248, -9728, 72), (-14336, -11520, 68),
                (-23040, 0, 67), (-18176, 9472, 79), (-13824, 9472, 69), (-21760, 9472, 63),
                (15104, -10752, 69), (15872, -10752, 73), (19968, -8704, 64), (22016, -10752, 65),
                (13824, -7424, 68), (13568, -1536, 67), (16128, -3584, 67), (16128, 3584, 76),
                (21504, -2048, 73), (21504, 2048, 72), (21504, -5376, 64), (14080, 8448, 72),
                (17920, 11264, 68), (22528, 11264, 63), (-7424, 12288 + 512, 60),
                (7424, 12288, 62), (-2304, 9216, 67), (2304, 9216, 68), (-6144, 17408, 69),
                (6144, 17408, 72), (-6144, 15872, 76), (6144, 15872, 79), (-3584, 12032, 64),
                (3584, 15616, 65), (-6400, -2048, 76), (6400, 2048, 67), (-4352, -6912, 69),
                (4352, 6912, 72)]:
    th(t, x, y)

# health
for x, y, t in [(0, 2048 + 256, 109), (0, -2048 - 512, 109), (-4352, 0, 109), (4352, 0, 109),
                (-7424, -6144, 107), (7424, 6144, 107), (-7424, 6144, 108), (7424, -6144, 108),
                (0, -14848, 107), (-5120, -11776, 109), (5120, -11776, 109), (-2048, -8704, 109),
                (2048, -8704, 109), (-11520, 0, 108), (11520, 0, 108), (-11520, -14080, 109),
                (11520, 14080, 109), (-14336, 0, 107), (-16384, 5632 - 1024, 109),
                (-16896, -7424, 109), (-21504, -11520, 107), (-18176, 10240, 107),
                (-23040, -4096, 109), (-23040, 4096, 109), (18176, -11520, 107),
                (20992, -9728, 109), (19200, 0, 109), (22016, 0, 108), (15104, 1280, 109),
                (13824, 11264, 107), (20480, 7424, 109), (0, 13312 + 256, 110), (-8192, 12288, 107),
                (8192, 12288, 107), (-4864, 9472, 109), (4864, 9472, 109), (-8192, 17920, 109),
                (8192, 17920, 109), (-2560, 18432, 108), (2560, 18432, 108)]:
    th(t, x, y)

# armor
th(141, 0, -16512)       # body armor, hall dais
th(140, -8448, -12288)   # basic, west foyer
th(140, 8448, -12288)    # basic, east foyer
th(142, -19456, 9472)    # fire armor, ossuary
th(143, 21504, -4096)    # spirit armor, terrace
th(140, 0, 10240)        # basic, graveyard north
th(140, -16384, -4608)   # basic, chapel north gallery
th(141, 15872, -10752)   # body armor, top of the high crate
th(144, 0, -17920)       # super armor: manor secret
# power-ups
th(117, 512, -17664)     # guns akimbo: manor secret
th(114, -21376, 0)       # death mask: chapel secret
th(124, 23424, 0)        # reflective shots: terrace secret
th(115, 0, 6400)         # jump boots, garden south bed
th(113, -18176, -8192 + 768)  # invisibility, catacombs
th(125, 20224, 11520)    # beast vision, ruins
th(121, -8704, 17920)    # crystal ball, SW bell tower top
th(109, 8704, 17920)     # life essence, SE bell tower top

# =============================================================================================
# CUT INTO RECTANGLES


def rects_of():
    by_type = defaultdict(set)
    for c, t in grid.items():
        by_type[t].add(c)
    out = []
    owner = {}
    for t, cells in by_type.items():
        best = None
        for order in ('row', 'col'):
            taken = set()
            rs = []
            seq = sorted(cells, key=(lambda c: (c[1], c[0])) if order == 'row' else (lambda c: (c[0], c[1])))
            for c in seq:
                if c in taken:
                    continue
                cx, cy = c
                if order == 'row':
                    w = 1
                    while (cx + w, cy) in cells and (cx + w, cy) not in taken:
                        w += 1
                    h = 1
                    while all((cx + i, cy + h) in cells and (cx + i, cy + h) not in taken for i in range(w)):
                        h += 1
                else:
                    h = 1
                    while (cx, cy + h) in cells and (cx, cy + h) not in taken:
                        h += 1
                    w = 1
                    while all((cx + w, cy + j) in cells and (cx + w, cy + j) not in taken for j in range(h)):
                        w += 1
                for i in range(w):
                    for j in range(h):
                        taken.add((cx + i, cy + j))
                rs.append((cx, cy, cx + w, cy + h))
            if best is None or len(rs) < len(best):
                best = rs
        if types[t]['kind'] != 'room' or types[t]['secret']:
            assert len(best) == 1, ('door/lift/secret is not one rectangle', types[t], best)
        for r in best:
            idx = len(out)
            out.append((t, r))
            for i in range(r[0], r[2]):
                for j in range(r[1], r[3]):
                    owner[(i, j)] = idx
    return out, owner


rects, owner = rects_of()

# ---- checks --------------------------------------------------------------------------------
problems = []
# shared edge length between rectangles
share = defaultdict(int)
for (cx, cy), a in owner.items():
    for d in ((1, 0), (0, 1)):
        b = owner.get((cx + d[0], cy + d[1]))
        if b is not None and b != a:
            share[(a, b)] += C
            share[(b, a)] += C
nbrs = defaultdict(set)
for (a, b) in share:
    nbrs[a].add(b)

# door heights from the rooms beside them
for i, (t, r) in enumerate(rects):
    p = types[t]
    if p['kind'] == 'door':
        side = [types[rects[b][0]] for b in nbrs[i]]
        if len(nbrs[i]) < 2:
            problems.append('door %d touches %d rooms' % (i, len(nbrs[i])))
        low = min(s['ceil'] for s in side)
        p['ceil'] = p['floor'] + min(2048, low - p['floor'])
        for s in side:
            if s['floor'] != p['floor']:
                problems.append('door floor %d != neighbour %d (%s)' % (p['floor'], s['floor'], s['name']))


def floors(p):
    return [p['floor'], p['floor'] + p['rise']] if p['kind'] == 'lift' else [p['floor']]


def can(a, b, jump=True):
    if share[(a, b)] < 512:
        return False
    pa, pb = types[rects[a][0]], types[rects[b][0]]
    for fa in floors(pa):
        for fb in floors(pb):
            up = fb - fa
            if up > (384 if jump else 256):
                continue
            if min(pa['ceil'], pb['ceil']) - max(fa, fb) < 800:
                continue
            return True
    return False


start_room = None
for i, (t, r) in enumerate(rects):
    p = types[t]
    if p['kind'] == 'lift' and p['ceil'] - p['floor'] <= p['rise'] + 800:
        problems.append('lift too low ' + str(r))
    if p['ceil'] - max(floors(p)) < 800 and p['kind'] != 'door' and not p['deco']:
        problems.append('room too low %s %s' % (p['name'], r))


def bfs(src, fwd=True):
    seen = {src}
    q = deque([src])
    while q:
        a = q.popleft()
        for b in nbrs[a]:
            ok = can(a, b) if fwd else can(b, a)
            if ok and b not in seen:
                seen.add(b)
                q.append(b)
    return seen


def cell_of(x, y):
    return (x // C, y // C)


sp = [t for t in things if t['type'] == 1][0]
start_room = owner[cell_of(sp['x'], sp['y'])]
reach = bfs(start_room)
back = bfs(start_room, False)
for i, (t, r) in enumerate(rects):
    p = types[t]
    if p['deco']:
        continue
    if i not in reach:
        problems.append('unreachable: %s %s' % (p['name'], [v * C for v in r]))
    elif i not in back:
        problems.append('no way back from: %s %s' % (p['name'], [v * C for v in r]))
for t in things:
    c = cell_of(t['x'], t['y'])
    if c not in owner:
        problems.append('thing %s at %d,%d is in a wall' % (t['type'], t['x'], t['y']))
        continue
    p0 = types[grid[c]]
    for dx in (-1, 0, 1):
        for dy in (-1, 0, 1):
            n = (c[0] + dx, c[1] + dy)
            if n not in grid:
                problems.append('thing %s at %d,%d is next to a wall' % (t['type'], t['x'], t['y']))
                break
            q = types[grid[n]]
            if q['kind'] != 'room':
                problems.append('thing %s at %d,%d is next to a %s/%s' % (t['type'], t['x'], t['y'], q['kind'], q['name']))
                break
        else:
            continue
        break
    if p0['kind'] != 'room':
        problems.append('thing %s at %d,%d is in a %s' % (t['type'], t['x'], t['y'], p0['kind']))
    if owner[c] not in reach:
        problems.append('thing %s at %d,%d unreachable' % (t['type'], t['x'], t['y']))

# ---- write the project ----------------------------------------------------------------------
rooms = []
for t, r in rects:
    p = types[t]
    x0, y0, x1, y1 = (v * C for v in r)
    rooms.append({
        'pts': [[x0, y0], [x1, y0], [x1, y1], [x0, y1]],
        'floor': p['floor'], 'height': p['ceil'] - p['floor'],
        'floorPic': p['floorPic'], 'ceilPic': p['ceilPic'], 'wallPic': p['wallPic'],
        'sky': p['sky'], 'light': p['light'], 'kind': p['kind'], 'secret': p['secret'],
        'doorPic': p['doorPic'], 'speed': p['speed'], 'wait': p['wait'], 'key': p['key'],
        'rise': p['rise'],
    })
prj = {'version': 2, 'name': 'BBESTATE', 'visibility': 500, 'skyPic': 3678, 'rooms': rooms, 'things': things}
here = os.path.dirname(os.path.abspath(__file__))
with open(os.path.join(here, 'BBESTATE.json'), 'w') as f:
    json.dump(prj, f, separators=(',', ':'))

xs = [v for rm in rooms for p in rm['pts'] for v in (p[0],)]
ys = [p[1] for rm in rooms for p in rm['pts']]
print('rooms %d (doors %d, lifts %d, secrets %d), things %d, size %d x %d' % (
    len(rooms), sum(r['kind'] == 'door' for r in rooms), sum(r['kind'] == 'lift' for r in rooms),
    sum(r['secret'] for r in rooms), len(things), max(xs) - min(xs), max(ys) - min(ys)))
for p in problems:
    print('PROBLEM:', p)
sys.exit(1 if problems else 0)
