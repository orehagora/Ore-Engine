# p_bigafro: hair donor (body and bare head from _p_hair_donor.py; only the hair is modelled), 26 Nov 2026.
# A VERY LARGE CHUNKY AFRO: a big ball built ring by ring round the skull (as s_afro, but much wider than the head:
# about as wide as the shoulders), coming down low over the brow and to the jaw at the sides, its surface covered in
# fat blunt four-sided lumps of mixed sizes pointing outwards (the faceted chunky look), and a ragged fringe of lumps
# hanging over the forehead down to the eyes.
import sys, os, math, random; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _p_hair_donor import donor, tube, finish
from mathutils import Vector

K = donor('p_bigafro')
HAIR = '#2a1a1e'
H = .235
C = Vector(K._hp['c']) + Vector((0, .02, .06))
RX, RY, RZ = .23, .2, .19
surf = K._hp['surf']
YAWS = [i * 36 for i in range(10)]


def hairline(yaw):  # where the ball meets the skull: low on the brow, below the ears at the sides, the nape at the back
    c = math.cos(math.radians(yaw)); return .42 + .3 * max(c, 0) - .22 * max(-c, 0)


def ball(yaw, f, k=1.0):
    y = math.radians(yaw); c = math.cos(y)
    pm = math.radians(78 + 40 * (1 - c) / 2 + 12 * max(-c, 0))   # how far down the ball goes: front 78, sides ~98, back ~130
    ph = pm * f
    return C + Vector((math.sin(y) * math.sin(ph) * RX * k, -math.cos(y) * math.sin(ph) * RY * k, math.cos(ph) * RZ * k))


def foot(yaw):
    return Vector(surf(math.pi - math.radians(yaw), hairline(yaw), .006, 0))


hr = K.part('hair', 'head', tuple(C), uv='tube', color=HAIR, density=1.3)
rings = [[ball(a, f, 1.0 + (.05 if (i + j) % 2 else -.03)) for i, a in enumerate(YAWS)] for j, f in enumerate((.25, .55, .82))]
rings.append([ball(a, 1.0, 1.0) for a in YAWS])
rings.append([ball(a, 1.0) * .45 + foot(a) * .55 for a in YAWS])
rings.append([foot(a) for a in YAWS])
hr.loft(rings, caps=(True, False))


def lump(name, yaw, f, length, r, droop=0.0):
    """A fat blunt four-sided lump rooted inside the ball at (yaw, f), pointing outwards (droop moves its end down)."""
    root = ball(yaw, f, .86); d = (ball(yaw, f) - C).normalized()
    end = ball(yaw, f) + d * length + Vector((0, 0, -droop))
    mid = root + (end - root) * .55
    tube(K, name, [(tuple(root), r, r), (tuple(mid), r * 1.05, r), (tuple(end), r * .72, r * .72)], n=4, caps=(False, True))  # try 2: a blunt end, so the outline itself is bumpy


rnd = random.Random(5)
i = 0
for f, yaws, ln, r in ((.12, (0, 120, 240), .04, .07), (.4, range(15, 360, 60), .05, .075), (.7, range(0, 360, 45), .055, .07),
                       (.93, range(20, 360, 72), .045, .068)):
    for yaw in yaws:
        if f > .6 and abs(((yaw + 180) % 360) - 180) < 30: continue  # the front low on the ball is the fringe's
        lump('hair_lump_%02d' % i, yaw + rnd.uniform(-8, 8), f + rnd.uniform(-.05, .05), 1.35 * ln * rnd.uniform(.8, 1.25), 1.2 * r * rnd.uniform(.85, 1.15), droop=.01 * f)
        i += 1
# the ragged fringe (try 2): six blunt lumps across the whole brow, down to just above the eyes, uneven lengths
for k, yaw in enumerate((-45, -27, -9, 9, 27, 45)):
    root = ball(yaw, .78, .92); h = .66 + (.03, -.01, .02, 0, .025, -.005)[k]
    end = Vector(surf(math.pi - math.radians(yaw), h, .035, 0)) + Vector((0, -.012, 0))
    tube(K, 'hair_fringe_%d' % k, [(tuple(root), .04, .034), (tuple(root * .5 + end * .5 + Vector((0, -.022, 0))), .036, .026), (tuple(end), .012, .01)],
         n=4, caps=(False, True))
finish(K, line=None)  # the ball itself comes down to the brow and the nape: no scalp cap needed
