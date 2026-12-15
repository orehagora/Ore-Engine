import sys, os, math; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _p_hair_donor import donor, finish
from mathutils import Vector

K = donor('p_blocktop')
HAIR = '#2c1a14'
surf = K._hp['surf']
c = Vector(K._hp['c'])
YAWS = [i * 30 for i in range(12)]
LINE = ((0, .74), (38, .73), (52, .5), (110, .47), (180, .27))


def at(yaw, t, off): return Vector(surf(math.pi - math.radians(yaw), t, off, 0))


def hairline(yaw):
    d = abs(((yaw + 180) % 360) - 180)
    for (d0, v0), (d1, v1) in zip(LINE, LINE[1:]):
        if d <= d1: return v0 + (v1 - v0) * (d - d0) / (d1 - d0)
    return LINE[-1][1]


crown = at(0, 1.0, 0).z
side = 1 if at(90, .75, 0).x > c.x else -1
HX = abs(at(90, .78, 0).x - c.x)
YF = abs(at(0, .78, 0).y - c.y)
YB = abs(at(180, .78, 0).y - c.y)


def section(yaw, z, grow, lean=0.0, k=1.0, n=4.0):
    a = math.radians(yaw)
    A, B = (HX + grow) * k, ((YF + grow - lean) if math.cos(a) > 0 else (YB + grow)) * k
    s, co = math.sin(a), math.cos(a)
    r = (abs(s / A) ** n + abs(co / B) ** n) ** (-1 / n)
    return Vector((c.x + side * r * s, c.y - r * co, z))


ZT = crown + .056
rings = [
    [section(y, ZT, .024, lean=.034, k=.58, n=3.0) for y in YAWS],
    [section(y, ZT - .022, .026, lean=.028, k=.8, n=3.4) for y in YAWS],
    [section(y, ZT - .046, .026, lean=.02) for y in YAWS],
    [section(y, crown - .035, .02, lean=.008) for y in YAWS],
    [at(y, (hairline(y) + .84) / 2, .019) for y in YAWS],
    [at(y, hairline(y) + .02, .016) for y in YAWS],
    [at(y, hairline(y), -.008) for y in YAWS],
]
K.hair(front=.74, side=.5, back=.27, fringe=0, side_len=0, back_len=0, thick=.17, lift=.07, jitter=0, seed=3, color=HAIR)
K._commit_hair()
hr = K.parts['hair']; hr.verts, hr.faces, hr._key = [], [], {}
hr.loft(rings, caps=(True, False))
finish(K, line=LINE)
