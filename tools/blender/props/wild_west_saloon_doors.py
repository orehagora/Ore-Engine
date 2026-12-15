# Wild west saloon entrance: swinging half doors in a plank doorway. Two louvered batwing leaves whose tops sweep up to
# the hinge posts, square jambs and a lintel, heavy curtains gathered back on each side under a swag valance. Origin =
# footprint centre, bottom at 0; the doorway's opening is 1.7 m wide x 2.55 m and the jambs' backs sit on the wall plane.
#   blender -b --factory-startup --python tools\blender\props\wild_west_saloon_doors.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *

LEAF = [(.02, .4), (.78, .4), (.78, 1.46), (.6, 1.44), (.3, 1.36), (.02, 1.27)]


def build(R):
    wood = R.part('wood', '#6a4026'); door = R.part('wood_door', '#5a3420'); cur = R.part('curtain', '#7a2420')
    for s in (-1, 1):
        wood.box(O(s * .85, 0, 0), O(s * .97, 2.55, .08), 'jamb', faces='lfrt')
        # the leaf: outline lofted through its thickness, mirrored for the right-hand one
        pts = [(s * x, y) for x, y in LEAF]
        if s > 0: pts = pts[::-1]
        door.loft([[O(x, y, .01) for x, y in pts], [O(x, y, .045) for x, y in pts]], 'leaf', caps=('leaf_b', 'leaf_f'))
        # curtain: a folded drape, wide at the top, gathered at the tie, spreading a little to the floor
        def ring(y, xi, z0=.1):
            xo = s * 1.0; xi = s * xi; a = xo + (xi - xo) / 3; b = xo + (xi - xo) * 2 / 3
            return [O(xo, y, z0 + .04), O(a, y, z0 + .11), O(b, y, z0 + .05), O(xi, y, z0 + .12), O(xi, y, z0), O(xo, y, z0)]
        cur.loft([ring(0, .66), ring(1.5, .8, .12), ring(2.45, .38)], 'drape', caps=(False, False))
    wood.box(O(-.97, 2.55, 0), O(.97, 2.7, .08), 'lintel', faces='lfrtu')
    cur.box(O(-1.02, 2.28, .12), O(1.02, 2.62, .24), 'swag', faces='lfrtu')
    placement(R)


def paint(T):
    for part, pans in T.parts.items():
        for name in pans:
            c = T(part, name)
            if part == 'wood_door':
                c.grad(1.08, .86)
                if name == 'leaf_f' or name == 'leaf_b':   # rails and a louvered middle
                    c.frame(.06, .12, .94, .62, .6, 1.12)
                    for k in range(7): c.hline(.16 + k * .065, .72, .1, .9, hi=1.15)
                    c.frame(.06, .68, .94, .94, .62, 1.1)
            elif part == 'curtain':
                c.grad(1.1, .85)
                if name == 'swag':
                    f = c.col('f')
                    for k in range(4): f.dot((k + .5) / 4, 1.0, max(2, f.w // 9), .7)   # scalloped hem shadow
            else: c.grad(1.06, .86)


prop('wild_west_saloon_doors', build, paint, tex=(64, 64), budget=(80, 200),
     describe='saloon entrance: swinging half doors (two louvered batwing leaves sweeping up to the hinge posts) in a doorway of square jambs and a lintel, heavy curtains gathered back on each side under a swag valance',
     tags=['door', 'doors', 'saloon', 'batwing', 'swinging', 'western', 'curtain', 'doorway', 'entrance', 'wall'], mount='wall')
