import sys, os, math; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _p_hair_donor import donor, finish
from mathutils import Vector

K = donor('p_squarecrop')
HAIR = '#2a1a12'
surf = K._hp['surf']
c = Vector(K._hp['c'])
HALF = [0, 20, 36, 46, 58, 68, 78, 92, 110, 135, 158, 180]
YAWS = HALF + [360 - y for y in reversed(HALF[1:-1])]
LINE = ((0, .66), (36, .66), (46, .5), (58, .4), (68, .36), (78, .48), (92, .5), (110, .46), (135, .32), (158, .21), (180, .18))


def at(yaw, t, off): return Vector(surf(math.pi - math.radians(yaw), t, off, 0))


def hairline(yaw):
    d = abs(((yaw + 180) % 360) - 180)
    for (d0, v0), (d1, v1) in zip(LINE, LINE[1:]):
        if d <= d1: return v0 + (v1 - v0) * (d - d0) / (d1 - d0)
    return LINE[-1][1]


def off(yaw):
    co = math.cos(math.radians(yaw))
    return .021 + .004 * max(0.0, co) + .01 * max(0.0, -co)


TOP = at(0, 1.0, 0).z + .03


def shrink(p, k, z): return Vector((c.x + (p.x - c.x) * k, c.y + (p.y - c.y) * k, z))


rings = [
    [shrink(at(y, .95, off(y)), .62, TOP) for y in YAWS],
    [shrink(at(y, .88, off(y) + .006), .94, TOP - .007) for y in YAWS],
]
r2 = [at(y, .8, off(y) + .004) for y in YAWS]
rings.append([Vector((p.x, p.y, min(p.z, TOP - .024))) for p in r2])
rings.append([at(y, (hairline(y) + .8) / 2, off(y)) for y in YAWS])
rings.append([at(y, hairline(y) + .016, off(y) * .85) for y in YAWS])
rings.append([at(y, hairline(y), -.008) for y in YAWS])

K.hair(front=.66, side=.46, back=.2, fringe=0, side_len=0, back_len=0, thick=.15, lift=.07, jitter=0, seed=3, color=HAIR)
K._commit_hair()
hr = K.parts['hair']; hr.verts, hr.faces, hr._key = [], [], {}
hr.loft(rings, caps=(True, False))
finish(K, line=((0, .66), (36, .66), (46, .5), (92, .48), (135, .32), (180, .2)))
