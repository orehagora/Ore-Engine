# The "forest" room shell: a treehouse deck walled by living tree trunks, boughs and leaf clumps, with a log railing
# across the open back (the view past it is forest_vista). Drawn in Ore room coordinates through O(x, y, z); the
# item stands at the printed PLACE point so the model lands where it was drawn.
#   blender -b --factory-startup --python tools\blender\props\forest_treehouse.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *

RAIL_Z = -2.0      # the back railing line (deck ends here right of the centre trunk)
ALCOVE_X = -0.3    # left of this the deck runs back to the bark wall at z -2.45 (bookshelf alcove)


def build(R):
    import random
    from mathutils import Vector
    bark = R.part('bark', '#bcbcbc'); wood = R.part('wood', '#bcbcbc'); leaf = R.part('leaf', '#bcbcbc'); ground = R.part('ground', '#bcbcbc')

    # ---------------- floor: one mossy earth deck (L-shaped: deeper on the left where the bookshelf stands)
    xs = [-2.3, -1.3, ALCOVE_X, 0.9, 2.3]; zs = [-2.45, RAIL_Z, -1.0, 0.0, 2.6]
    ground._panel('deck', 4.6, 2.45, grain='h')
    ground._panel('deck_far', 1.0, 1.0)
    for i in range(len(xs) - 1):
        for j in range(len(zs) - 1):
            x0, x1, z0, z1 = xs[i], xs[i + 1], zs[j], zs[j + 1]
            if x0 >= ALCOVE_X and z1 <= RAIL_Z: continue
            pts = [O(x0, 0, z1), O(x1, 0, z1), O(x1, 0, z0), O(x0, 0, z0)]
            if z1 <= 0.0:
                f = lambda x, z: ((x + 2.3) / 4.6, (z + 2.45) / 2.45)
                ground.poly(pts, 'deck', uvs=[f(x0, z1), f(x1, z1), f(x1, z0), f(x0, z0)])
            else:
                ground.poly(pts, 'deck_far', uvs=[((x0 + 2.3) / 4.6, (z0) / 2.6), ((x1 + 2.3) / 4.6, (z0) / 2.6), ((x1 + 2.3) / 4.6, z1 / 2.6), ((x0 + 2.3) / 4.6, z1 / 2.6)])
    # deck edge log under the railing (the deck's cut end, seen past the chair)
    wood.tube([(O(ALCOVE_X - .05, -.07, RAIL_Z - .02), .075, .075), (O(2.35, -.07, RAIL_Z - .02), .075, .075)], 'deck_edge', n=5, caps=(False, True), grain='v')

    # ---------------- trunks
    def trunk(name, x, z, stations, n, seed, buttress=1.3, flat_back=False):
        rings = []
        for k, (y, dx, dz, rx, rz) in enumerate(stations):
            bias = (lambda i, p, b=buttress: b if i % 2 == 0 else 1.0) if k == 0 else None
            rings.append(jring(O(x + dx, y, z + dz), rx, rz, n, seed + k, .1 if k else .06, bias=bias))
        bark.loft(rings, name, caps=(False, False), grain='v')

    # big trunk filling the back-left corner (the reference's left wall of bark)
    trunk('trunk_left', -1.95, -2.25, [(0, 0, 0, .78, .7), (.25, .02, 0, .64, .58), (.9, .06, .02, .58, .52), (1.6, .03, .0, .55, .5), (2.3, -.05, 0, .52, .48), (2.9, -.08, 0, .5, .46)], 9, 11, 1.32)
    # second trunk behind the bookshelf alcove (dark bark wall at the back)
    trunk('trunk_back', -1.05, -2.95, [(0, 0, 0, .8, .55), (1.2, .05, 0, .72, .5), (2.9, 0, 0, .66, .48)], 8, 31, 1.15)
    # centre trunk behind the chair: flared root foot, splits into boughs at the top
    trunk('trunk_mid', -.15, -2.08, [(0, 0, 0, .44, .36), (.22, 0, 0, .31, .27), (1.0, .02, 0, .27, .24), (1.65, .0, 0, .29, .25), (2.2, -.04, 0, .33, .27), (2.9, -.08, 0, .36, .3)], 8, 51, 1.45)
    # right trunk at the back-right corner
    trunk('trunk_right', 2.25, -2.05, [(0, 0, 0, .5, .44), (.22, 0, 0, .36, .33), (1.1, -.03, 0, .33, .3), (2.0, -.06, 0, .32, .3), (2.9, -.04, 0, .34, .31)], 8, 71, 1.4)
    # left side wall: a bark face from the corner trunk to behind the camera
    bark.poly([O(-2.32, 0, -1.5), O(-2.32, 0, 2.6), O(-2.32, 2.9, 2.6), O(-2.32, 2.9, -1.5)], 'side_wall', out=(1, 0, 0))

    # ---------------- boughs (tapering tubes out of the trunks)
    def bough(name, pts, r0, r1, n=5):
        k = len(pts) - 1
        bark.tube([(O(*p), r0 + (r1 - r0) * i / k, (r0 + (r1 - r0) * i / k) * .9) for i, p in enumerate(pts)], name, n=n, caps=(False, True), grain='v')
    bough('bough_l', [(-.2, 1.55, -2.08), (-.6, 1.98, -2.12), (-1.25, 2.3, -2.12), (-1.85, 2.55, -2.1)], .17, .1)
    bough('bough_r', [(-.05, 1.6, -2.08), (.45, 1.86, -2.06), (1.15, 1.9, -2.02), (1.85, 1.98, -1.98), (2.3, 2.1, -2.0)], .15, .1)
    bough('bough_rt', [(2.15, 1.55, -2.0), (1.75, 1.85, -1.9), (1.3, 2.25, -1.85)], .13, .08)
    bough('bough_lt', [(-1.7, 1.75, -1.85), (-1.3, 2.05, -1.65), (-.95, 2.4, -1.5)], .12, .07)

    # ---------------- framing: the lashed beam the lantern hangs from, and its diagonal brace
    wood.tube([(O(-2.05, 1.92, -1.75), .075, .07), (O(-1.0, 1.95, -1.75), .075, .07), (O(-.02, 1.93, -1.82), .07, .065)], 'beam', n=5, caps=(False, False), grain='v')
    wood.tube([(O(-1.72, 1.2, -1.72), .055, .055), (O(-1.25, 1.92, -1.76), .055, .055)], 'brace', n=5, caps=(False, False), grain='v')

    # ---------------- log railing across the open back (centre trunk -> right trunk) and down the right side
    def log(name, a, b, r, n=5, sag=0.0):
        m = [(a[i] + b[i]) / 2 for i in range(3)]; m[1] -= sag
        wood.tube([(O(*a), r, r), (O(*m), r * .95, r * .95), (O(*b), r, r)], name, n=n, caps=(True, True), grain='v')
    posts = [(.62, -2.0), (1.42, -2.0)]
    for i, (x, z) in enumerate(posts):
        wood.tube([(O(x, 0, z), .07, .07), (O(x + .01, .55, z), .065, .065), (O(x, 1.04, z), .062, .062)], 'post', n=6, caps=(False, True), grain='v')
    log('rail_top', (-.05, .97, -2.0), (2.1, .98, -2.0), .065, sag=.02)
    log('rail_mid', (-.05, .5, -2.0), (2.1, .5, -2.0), .05, sag=.015)
    # X braces in the two outer bays (the reference's crossed railing)
    for a, b in (((.68, .52, -2.0), (1.36, .93, -2.0)), ((.68, .93, -2.0), (1.36, .52, -2.0)), ((1.48, .52, -2.0), (2.0, .93, -2.0)), ((1.48, .93, -2.0), (2.0, .52, -2.0))):
        wood.tube([(O(*a), .04, .04), (O(*b), .04, .04)], 'xbrace', n=4, caps=(False, False), grain='v')
    # right side railing (closes the room on the right, out of the webcam's view)
    for z in (-.9, .4):
        wood.tube([(O(2.22, 0, z), .07, .07), (O(2.22, 1.04, z), .062, .062)], 'post', n=6, caps=(False, True), grain='v')
    log('rail_side', (2.22, .97, -1.75), (2.22, .97, .5), .06)

    # ---------------- leaf clumps: the canopy hanging into the top of the view
    clumps = [((-2.0, 2.08, -1.62), (.62, .32, .3), 3), ((-.9, 2.12, -2.18), (.62, .2, .3), 5), ((-.15, 2.28, -2.0), (.55, .3, .34), 7),
              ((.05, 2.16, -2.2), (.5, .12, .28), 9), ((2.0, 2.02, -1.8), (.5, .32, .32), 13), ((2.45, 2.2, -1.95), (.4, .2, .24), 15)]
    rnd = random.Random(4)
    for i, (c, (rx, rz, ry), seed) in enumerate(clumps):
        lump(leaf, O(*c), rx, rz, ry, 'clump%d' % i, n=7, lats=3, seed=seed, amp=.22, droop=.08)
        # leaf cards round the lower edge, hanging and pointing down/out
        for k in range(5):
            a = -math.pi * (.15 + .7 * k / 4) + rnd.uniform(-.1, .1)
            bx, by = c[0] + math.cos(a) * rx * .85, c[1] + math.sin(a) * ry * .7
            base = O(bx, by, c[2] - rz * .9); tip = O(bx + math.cos(a) * .12, by - .22 - rnd.uniform(0, .08), c[2] - rz * .95)
            leafcard(leaf, base, tip, .2, 'card', out=(0, -1, 0), bend=.02)
    placement(R)


def H(n): return sum(ord(ch) * (i + 1) for i, ch in enumerate(n))


def paint(T):
    T.lit = 0.68
    BARK, BARK_D, BARK_L, MOSS, MOSS_L = (104, 72, 44), (62, 42, 26), (140, 100, 62), (78, 104, 40), (112, 140, 52)
    WOOD, WOOD_D, WOOD_END = (110, 68, 38), (70, 44, 24), (160, 118, 74)
    LEAF, LEAF_D, LEAF_L, LEAF_Y = (58, 96, 32), (30, 56, 22), (96, 140, 44), (136, 164, 52)
    EARTH, EARTH_D, GRASS = (76, 58, 36), (50, 38, 24), (66, 86, 34)
    for part, pans in T.parts.items():
        for name in pans:
            c = T.cv(part, name)
            if part == 'bark':
                c.rgb(BARK).speckle([BARK_D, BARK_L], .18, seed=H(name) % 99)
                for i in range(14):   # vertical bark fissures (along the trunk = down the panel)
                    x = (i + .5) / 14 + (i % 3) * .01
                    c.vline(x, .62, 0, 1, hi=1.12, px=max(1, c.w // 48))
                if name.startswith('trunk'):
                    c.blotch(MOSS, n=6, r=(.06, .16), seed=len(name) * 7, where=lambda u, v: (u, .75 + .25 * v))  # moss at the root foot
                    c.blotch(MOSS_L, n=3, r=(.04, .1), seed=len(name) * 3)
            elif part == 'wood':
                c.rgb(WOOD).speckle([WOOD_D, (170, 112, 64)], .12, seed=5)
                for i in range(5): c.hline((i + .5) / 5, .82)
                if name.endswith('_c'): c.rgb(WOOD_END); c.ring(.5, .5, min(c.w, c.h) * .3, .75)
                c.blotch(MOSS, n=2, r=(.05, .12), seed=17)
            elif part == 'leaf':
                if name == 'card':
                    c.rgb(LEAF_L).vgrad(LEAF_Y, LEAF); c.vline(.5, .7, 0, 1); c.line(.5, .35, .15, .2, .75); c.line(.5, .35, .85, .2, .75); c.line(.5, .65, .2, .5, .78); c.line(.5, .65, .8, .5, .78)
                else:
                    c.rgb(LEAF).blotch(LEAF_L, n=10, r=(.05, .14), seed=H(name) % 97).blotch(LEAF_D, n=8, r=(.05, .12), seed=H(name) % 89 + 1)
                    c.speckle([LEAF_D, LEAF_L, LEAF_Y], .22, seed=H(name) % 83)
            elif part == 'ground':
                c.rgb(EARTH).blotch(GRASS, n=7, r=(.03, .09), seed=21).blotch(MOSS_L, n=4, r=(.02, .05), seed=22).speckle([EARTH_D, (120, 96, 60), MOSS], .2, seed=23)


run('forest_treehouse', build, paint, tex=(256, 256), budget=(500, 1100),
    describe='treehouse room shell: deck floor walled by three thick tree trunks with flared roots, boughs arching overhead, a lashed beam with a diagonal brace, leaf clumps hanging from the canopy, a log railing with crossed braces across the open back',
    tags=['treehouse', 'tree house', 'forest', 'room', 'shell', 'trunk', 'branch', 'canopy', 'railing', 'deck', 'moss'], mount='floor')
