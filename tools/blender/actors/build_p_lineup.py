import sys, os, math; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _p_hair_donor import donor, finish
from mathutils import Vector

K = donor('p_lineup')
HAIR = '#2a1a12'
surf = K._hp['surf']
c = Vector(K._hp['c'])
YAWS = [i * 15 for i in range(24)]
LINE = {0: .74, 15: .74, 30: .73, 45: .58, 60: .42, 75: .41, 90: .5, 105: .52, 120: .46, 135: .38, 150: .3, 165: .25, 180: .23}
SCALP = ((0, .72), (35, .7), (50, .5), (65, .42), (85, .46), (110, .5), (130, .4), (180, .24))


def at(yaw, t, off): return Vector(surf(math.pi - math.radians(yaw), t, off, 0))


def line(yaw): return LINE[abs(((yaw + 180) % 360) - 180)]


def off(yaw):
    f = max(0.0, math.cos(math.radians(yaw)))
    b = max(0.0, -math.cos(math.radians(yaw)))
    return .013 + .003 * f + .006 * b


side = 1 if at(90, .75, 0).x > c.x else -1


def octagon(pts, k=1.0):
    dx = [(p.x - c.x) * side for p in pts]
    dy = [p.y - c.y for p in pts]
    A = max(abs(v) for v in dx) * k
    BF = max(-v for v in dy) * k
    BB = max(v for v in dy) * k
    out = []
    for p, x, y in zip(pts, dx, dy):
        B = BF if y < 0 else BB
        th = math.atan2(y / B, x / A)
        r = 1 / math.cos(((th + math.pi / 8) % (math.pi / 4)) - math.pi / 8)
        out.append(Vector((c.x + side * A * r * math.cos(th), c.y + B * r * math.sin(th), p.z)))
    return out


TOP = at(0, 1.0, .018).z - .01
r0 = octagon([at(y, .93, off(y)) for y in YAWS], .52)
for p in r0: p.z = TOP
r1 = octagon([at(y, .86, off(y) + .004) for y in YAWS], .97)
for p in r1: p.z = min(p.z, TOP - .012)
r2 = octagon([at(y, max(.76, line(y) + .05), off(y)) for y in YAWS])
r3 = [at(y, (line(y) + max(.76, line(y) + .05)) / 2, off(y) * .9) for y in YAWS]
r4 = [at(y, line(y) + .012, off(y) * .75) for y in YAWS]
r5 = [at(y, line(y), -.008) for y in YAWS]

K.hair(front=.74, side=.46, back=.24, fringe=0, side_len=0, back_len=0, thick=.17, lift=.07, jitter=0, seed=3, color=HAIR)
K._commit_hair()
hr = K.parts['hair']; hr.verts, hr.faces, hr._key = [], [], {}
hr.loft([r0, r1, r2, r3, r4, r5], caps=(True, False))
finish(K, line=SCALP)
