# Treehouse vista: the walls of leaves and dusk sky that close in the open sides of the treehouse room. Three flat
# glowing sky panels (left, back, right) painted with a purple-to-pink dusk gradient and layered blue hills, and in
# front of each a canopy strip of tree crowns with a bumpy top edge (geometry), high on the left where the big tree's
# leaves are, low at the back with one tall crown, rising again on the right. Ore room coordinates through O().
# Painted in colour (the forest room's vista method, _forest_room.run): the sky and hills cannot be one tint.
#   blender -b --factory-startup --python tools\blender\props\treehouse_vista.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *

XL, XR, ZB, ZF, Y0, Y1 = -2.75, 3.1, -4.3, 2.2, -1.0, 2.6


def build(R):
    import random
    rnd = random.Random(3)
    sky = R.part('glow_sky', '#bcbcbc'); trees = R.part('leaf', '#bcbcbc')
    # sky panels, seen from inside the room
    sky.quad([O(XL, Y0, ZB), O(XR, Y0, ZB), O(XR, Y1, ZB), O(XL, Y1, ZB)], 'sky_b', out=(0, 1, 0))
    sky.quad([O(XL, Y0, ZF), O(XL, Y0, ZB), O(XL, Y1, ZB), O(XL, Y1, ZF)], 'sky_l', out=(1, 0, 0))
    sky.quad([O(XR, Y0, ZB), O(XR, Y0, ZF), O(XR, Y1, ZF), O(XR, Y1, ZB)], 'sky_r', out=(-1, 0, 0))

    def canopy(p0, p1, n, top, name, inward):
        """A strip from p0 to p1 (Ore x, z) with n columns; top(f) gives the crown height at fraction f."""
        prev = None
        for k in range(n + 1):
            f = k / n; x = p0[0] + (p1[0] - p0[0]) * f; z = p0[1] + (p1[1] - p0[1]) * f
            h = top(f) + (rnd.uniform(.08, .2) if k % 2 else rnd.uniform(-.12, 0))
            ix, iz = inward[0] * (.06 if k % 2 else 0), inward[1] * (.06 if k % 2 else 0)
            col = (O(x, Y0, z), O(x + ix, h, z + iz))
            if prev:
                trees.poly([prev[0], col[0], col[1], prev[1]], name, uvs=[((k - 1) / n, 0), (k / n, 0), (k / n, 1), ((k - 1) / n, 1)],
                           out=(-inward[0], 0, inward[1]) if False else None)
            prev = col
        trees._panel(name, abs(p1[0] - p0[0]) + abs(p1[1] - p0[1]), 1.0)
    # back: low treeline behind the railing, one tall crown left of the middle (the tree beyond the deck)
    def top_b(f):
        x = XL + (XR - XL) * f
        return .75 + 1.25 * max(0.0, 1 - abs(x - 1.15) / .75) ** .7 + .55 * max(0.0, 1 - abs(x + .2) / 1.4)
    canopy((XL + .02, ZB + .06), (XR - .02, ZB + .06), 18, top_b, 'can_b', (0, 1))
    # left: the big tree's leaves, high (up to the roof)
    canopy((XL + .06, ZF), (XL + .06, ZB + .02), 12, lambda f: 1.55 + .7 * math.sin(math.pi * f), 'can_l', (1, 0))
    # right: crowns rising toward the front
    canopy((XR - .06, ZB + .02), (XR - .06, ZF), 12, lambda f: 1.0 + 1.1 * f, 'can_r', (-1, 0))
    placement(R)


def paint(T):
    np = T.np
    for part, pans in T.parts.items():
        for name in pans:
            c = T.cv(part, name)
            if part == 'glow_sky':
                # dusk: violet top to warm pink at the horizon (painted ~0.65x: glow renders about 1.5x brighter)
                c.vgrad((62, 50, 104), (150, 92, 118))
                yy, xx = np.mgrid[0:c.h, 0:c.w]; u = xx / max(c.w - 1, 1); v = yy / max(c.h - 1, 1)   # v: 0 top (y 2.6) .. 1 bottom (y -1)
                hor = (Y1 - .95) / (Y1 - Y0)    # horizon height y .95
                for k, (col, amp, base, fr) in enumerate((((96, 84, 136), .06, hor - .05, 3.0), ((70, 66, 112), .04, hor - .01, 5.0))):
                    edge = base - amp * (np.sin(u * fr * 6.28 + k * 2) * .6 + np.sin(u * fr * 15 + k) * .4)
                    m = v > edge; c.c[m] = col
                c.speckle([(84, 66, 120), (140, 90, 120)], .05, seed=len(name))
            elif part == 'leaf':
                c.rgb((40, 66, 34))
                c.blotch((66, 96, 44), n=26, r=(.04, .12), seed=len(name) + 1, where=lambda x, y: (x, y * .8))
                c.blotch((28, 46, 26), n=18, r=(.04, .1), seed=len(name) + 7)
                c.speckle([(30, 50, 28), (78, 104, 52)], .18, seed=5)


run('treehouse_vista', build, paint, tex=(128, 128), budget=(40, 200),
    describe='treehouse surroundings backdrop: three glowing dusk-sky walls (left, back, right) with layered hills on the horizon, each fronted by a strip of tree crowns with a bumpy top edge, high on the left, a tall crown at the back',
    tags=['backdrop', 'vista', 'view', 'forest', 'canopy', 'leaves', 'sky', 'dusk', 'hills', 'treehouse', 'wall'], mount='floor')
