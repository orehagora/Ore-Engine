# Volcano lair desk: a rough stone slab with a chipped, uneven outline and a lighter rim, on two squat stone legs.
# (The iron bands were removed: from the facecam the left one read as a dark bar up the picture.) Ore coordinates through O() (front = +z, the camera side).
#   blender -b --factory-startup --python tools\blender\props\volcano_lair_desk.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *  # O, placement, prop

TOP, THK = 0.74, 0.16
DZ = 0.6   # slab depth factor: a shallow slab (0.5 m) so it stays a band across the bottom of the facecam picture
# chipped outline in plan (x, z), counter-clockwise from the back-left: convex, corners knocked off unevenly
PLAN = [(-.86, -.4), (-.3, -.42), (.35, -.39), (.86, -.4), (.92, -.3), (.9, .1), (.93, .33), (.85, .41),
        (.3, .39), (-.25, .42), (-.84, .4), (-.92, .3), (-.9, -.05), (-.93, -.32)]


def build(R):
    stone = R.part('stone', '#6c6266')
    ring = lambda y, k: [O(x * k, y, z * k * DZ) for x, z in PLAN]
    stone.loft([ring(TOP - THK, .97), ring(TOP - .03, 1.0), ring(TOP, .985)], 'slab', caps=('under', 'top'))
    for s in (-1, 1):
        stone.box(O(s * .62 - .1, 0, -.17), O(s * .62 + .1, TOP - THK + .005, .17), 'leg', faces='lfrb')
    placement(R)


def facets(c, cell, seed, lo=.8, hi=1.15):
    np = c.T.np; rs = np.random.RandomState(seed); h, w = c.h, c.w; n = max(4, int(w * h / cell ** 2))
    px, py = rs.rand(n) * w, rs.rand(n) * h; yy, xx = np.mgrid[0:h, 0:w]
    i0 = np.argmin((xx[..., None] - px) ** 2 + (yy[..., None] - py) ** 2, -1)
    c.a[...] = c.a * rs.uniform(lo, hi, n)[i0]; return c


def paint(T):
    for part, pans in T.parts.items():
        for name in pans:
            c = T(part, name); s = sum(map(ord, name))
            if part == 'stone':
                facets(c, 8 if name == 'top' else 6, s, .62, 1.3)   # rough: strong facet contrast
                if name == 'slab': c.mul(1.45); c.hline(.02, 1.15)   # the chipped front rim reads lighter than the top
                if name == 'top':
                    for k, (a, b, e, f) in enumerate(((.1, .3, .3, .45), (.6, .7, .85, .55), (.4, .2, .5, .1))): c.line(a, b, e, f, .7)  # hairline cracks
            elif part == 'metal':
                c.grad(1.08, .9)
                for col in ('f',) if name == 'band' else ():
                    q = c.col(col)
                    for y in (.25, .75): q.dot(.5, y, 1.3, .5, hi=1.6)
                if name == 'band_c':
                    for y in (.1, .5, .9): c.dot(.5, y, 1.2, .5, hi=1.6)


prop('volcano_lair_desk', build, paint, tex=(128, 128), budget=(60, 200),
     describe='desk of a rough stone slab with a chipped uneven outline and a lighter rim, on two squat stone legs',
     tags=['desk', 'table', 'stone', 'slab', 'lair', 'volcano'], mount='floor')
