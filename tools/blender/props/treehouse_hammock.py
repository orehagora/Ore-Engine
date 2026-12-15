# Treehouse hammock: a striped cloth hammock slung between two posts. A cupped sling that sags in the middle and
# gathers to a narrow end at each wooden spreader, with a rope from each end up to its post. Built in Ore room
# coordinates between the two attachment points A and B (the room's centre post and right post).
#   blender -b --factory-startup --python tools\blender\props\treehouse_hammock.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *  # O, placement, prop

A, B, SAG = (1.25, 1.32, -3.25), (2.86, 1.32, -2.2), .8


def build(R):
    from mathutils import Vector
    cloth = R.part('cloth', '#bcbcbc'); stripe = R.part('stripe', '#bcbcbc', mat='cloth')
    rope = R.part('rope', '#bcbcbc', mat='wood'); wood = R.part('wood', '#bcbcbc')
    a, b = Vector(A), Vector(B); ax = b - a; side = Vector((-ax.z, 0, ax.x)).normalized()   # side: toward the camera

    def at(t, w):   # point on the sling at length t, across w in -1..1 (Ore); the near edge hangs lower so it faces the camera
        c = a + ax * t; c.y -= SAG * 4 * t * (1 - t); k = math.sin(math.pi * (t - .12) / .76)
        half = .1 + .38 * k
        q = c + side * half * w; q.y -= .08 * (1 - w * w) * k - .03 * abs(w) + .14 * w * k
        return O(q.x, q.y, q.z)
    ts = [.12, .37, .63, .88]; ws = [-1 + 2 * j / 6 for j in range(7)]
    for pt, nm in ((cloth, 'sling'), (stripe, 'band')): pt._panel(nm, .3, 1.9)
    for i in range(len(ts) - 1):
        for j in range(len(ws) - 1):   # six strips across: red and cream bands running along the length
            pt, nm = (cloth, 'sling') if j % 2 == 0 else (stripe, 'band')
            P = [at(ts[i], ws[j]), at(ts[i], ws[j + 1]), at(ts[i + 1], ws[j + 1]), at(ts[i + 1], ws[j])]
            uv = [(0, i / 3), (1, i / 3), (1, (i + 1) / 3), (0, (i + 1) / 3)]
            pt.poly(P, nm, uvs=uv, out=(0, -1, .3))
            pt.poly(P[::-1], nm, uvs=uv[::-1], out=(0, 1, -.3))   # the underside: the cloth is seen from both sides
    for t, end in ((.12, a), (.88, b)):
        l, r = Vector(at(t, -1.25)), Vector(at(t, 1.25))
        wood.tube([(l, .018, .018), (r, .018, .018)], 'spreader', n=4, caps=(True, True))
        mid = (l + r) / 2; e = Vector(O(end.x, end.y, end.z))
        rope.tube([(l, .009, .009), (e, .009, .009)], 'rope', n=3, caps=(False, False), grain='v')
        rope.tube([(r, .009, .009), (e, .009, .009)], 'rope', n=3, caps=(False, False), grain='v')
    placement(R)


def paint(T):
    for part, pans in T.parts.items():
        for name in pans:
            c = T(part, name)
            if part in ('cloth', 'stripe'):   # woven cloth: soft folds across, a thin line at each band edge
                c.stripes(4, .9, vertical=False, duty=.4); c.vline(0, .8); c.vline(.999, .8)
            elif part == 'wood': c.grad(1.08, .86)


prop('treehouse_hammock', build, paint, tex=(64, 64), budget=(30, 140),
     describe='striped cloth hammock slung between two posts: a cupped sling sagging in the middle, gathered at a wooden spreader bar at each end, ropes up to the posts',
     tags=['hammock', 'sling', 'cloth', 'striped', 'rope', 'treehouse', 'porch', 'relax'], mount='floor')
