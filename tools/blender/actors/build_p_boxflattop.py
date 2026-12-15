import sys, os, math; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _p_hair_donor import donor, finish
from mathutils import Vector

K = donor('p_boxflattop')
HAIR = '#2c1a14'
LINE = ((0, .68), (34, .68), (46, .5), (110, .46), (180, .26))
LIFT = float(os.environ.get('BF_LIFT', '.034'))
PAD = float(os.environ.get('BF_PAD', '.016'))
CH = float(os.environ.get('BF_CH', '.032'))

K.hair(front=.68, side=.46, back=.26, fringe=0, side_len=0, back_len=0, thick=.17, lift=.07, jitter=0, seed=3, color=HAIR)
K._commit_hair()

surf = K._hp['surf']
c = Vector(K._hp['c'])


def at(yaw, t, off):
    return Vector(surf(math.pi - math.radians(yaw), t, off, 0))


def hairline(yaw):
    d = abs(((yaw + 180) % 360) - 180)
    for (d0, v0), (d1, v1) in zip(LINE, LINE[1:]):
        if d <= d1:
            return v0 + (v1 - v0) * (d - d0) / (d1 - d0)
    return LINE[-1][1]


sgn = 1 if at(90, .75, 0).x > c.x else -1
crown = at(0, 1.0, 0).z
W = F = Bk = 0.0
for i in range(36):
    for t in (.5, .6, .7, .8, .9):
        p = at(i * 10, t, 0)
        W = max(W, abs(p.x - c.x))
        if p.y < c.y:
            F = max(F, c.y - p.y)
        else:
            Bk = max(Bk, p.y - c.y)
W, F, Bk = W + PAD, F + PAD + .004, Bk + PAD
KX, KF, KB = W * .42, F * .5, Bk * .55


def octagon(inset=0.0):
    w, f, b = W - inset, F - inset, Bk - inset
    kx, kf, kb = max(KX - inset * .4, .01), max(KF - inset * .4, .01), max(KB - inset * .4, .01)
    pts = [(0, -f), (-(w - kx), -f), (-w, -(f - kf)), (-w, 0), (-w, b - kb), (-(w - kx), b), (0, b),
           (w - kx, b), (w, b - kb), (w, 0), (w, -(f - kf)), (w - kx, -f)]
    return [Vector((c.x + sgn * -x, c.y + y, 0)) for x, y in pts]


base = octagon()
yaws = [math.degrees(math.atan2((p.x - c.x) * sgn, -(p.y - c.y))) for p in base]

TOP = crown + LIFT
r0 = [at(y, hairline(y), -.007) for y in yaws]
r1 = [at(y, hairline(y) + .025, .016) for y in yaws]
zmid = max(p.z for p, y in zip(r1, yaws) if abs(((y + 180) % 360) - 180) < 50) + .012
r2 = [Vector((q.x, q.y, max(zmid, p.z + .012))) for p, q in zip(r1, base)]
r3 = [Vector((q.x, q.y, TOP - CH)) for q in base]
r4 = [Vector((q.x, q.y, TOP)) for q in octagon(CH * .95)]

hr = K.parts['hair']; hr.verts, hr.faces, hr._key = [], [], {}
hr.loft([r4, r3, r2, r1, r0], caps=(True, False))
finish(K, line=LINE)
