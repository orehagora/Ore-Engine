# The view past the treehouse railing (the "forest" room's window_frame role): dusk sky, a lone mountain peak, a far
# treeline, purple-grey cliffs with a waterfall into a pool, tree crowns on the cliff tops and a near forest canopy
# below the deck. Built as layered relief in Ore room coordinates (a forced-perspective diorama 0.3 m deep that
# stands just behind the railing), drawn through O(x, y, z).
#   blender -b --factory-startup --python tools\blender\props\forest_vista.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *

X0, X1 = -.4, 2.6          # covered width (centre trunk to past the right trunk)


def build(R):
    import random
    rnd = random.Random(7)
    sky = R.part('glow_sky', '#bcbcbc'); rock = R.part('rock', '#bcbcbc'); trees = R.part('leaf', '#bcbcbc'); water = R.part('glow_water', '#bcbcbc')

    # ---------------- sky: a shallow curved plate (sides 4 cm nearer than the middle)
    xs = [X0, .45, 1.25, 1.95, X1]; ys = [.3, 1.2, 1.65, 2.05, 2.45]
    sky._panel('sky', 3.0, 2.15)
    zs = lambda x: -2.34 + .04 * ((x - 1.1) / 1.5) ** 2
    for i in range(4):
        for j in range(4):
            a, b, c, d = (xs[i], ys[j]), (xs[i + 1], ys[j]), (xs[i + 1], ys[j + 1]), (xs[i], ys[j + 1])
            uv = lambda p: ((p[0] - X0) / (X1 - X0), (p[1] - .3) / 2.15)
            sky.poly([O(p[0], p[1], zs(p[0])) for p in (a, b, c, d)], 'sky', uvs=[uv(p) for p in (a, b, c, d)], out=(0, -1, 0))

    # ---------------- mountain: one faceted peak with a forward ridge (lit left face, shaded right face)
    pk, rg = (1.02, 1.99, -2.3), (1.0, 1.58, -2.255)
    base = [(.18, 1.3, -2.3), (.6, 1.36, -2.28), (1.05, 1.3, -2.25), (1.5, 1.34, -2.28), (1.92, 1.3, -2.3)]
    sh_l, sh_r = (.55, 1.62, -2.29), (1.5, 1.66, -2.29)
    for tri, nm in (((base[0], base[1], sh_l), 'mtn_l'), ((sh_l, base[1], rg), 'mtn_l'), ((sh_l, rg, pk), 'mtn_l'), ((base[1], base[2], rg), 'mtn_l'),
                    ((base[2], base[3], rg), 'mtn_r'), ((rg, base[3], sh_r), 'mtn_r'), ((rg, sh_r, pk), 'mtn_r'), ((base[3], base[4], sh_r), 'mtn_r')):
        rock.poly([O(*p) for p in tri], nm, out=(0, -1, 0))

    # ---------------- far treeline: a strip with a bumpy crown edge, bumps pushed forward
    n = 17; prev = None
    for k in range(n + 1):
        x = X0 + (X1 - X0) * k / n; top = 1.47 + rnd.uniform(-.05, .12) * (1 if k % 2 else .4); zf = -2.27 + (.025 if k % 2 else 0)
        col = (O(x, 1.15, -2.29), O(x, top, zf))
        if prev:
            u0, u1 = (k - 1) / n, k / n
            trees.poly([prev[0], col[0], col[1], prev[1]], 'far', uvs=[(u0, 0), (u1, 0), (u1, 1), (u0, 1)], out=(0, -1, 0))
        prev = col
    trees._panel('far', 3.0, .6)

    # ---------------- cliffs either side of the falls: a grid of vertical facets, top edge ragged
    rock._panel('cliff', 3.0, 1.0)
    def cliff(xs_, seed):
        r2 = random.Random(seed); ys_ = [.42, .78, 1.08, 1.36]
        grid = [[(x, y + (r2.uniform(-.03, .05) if j == 3 else r2.uniform(-.03, .03)), -2.2 + (.035 if i % 2 else -.01) + r2.uniform(-.015, .015) - (.02 if j == 3 else 0))
                 for j, y in enumerate(ys_)] for i, x in enumerate(xs_)]
        for i in range(len(xs_) - 1):
            for j in range(3):
                q = [grid[i][j], grid[i + 1][j], grid[i + 1][j + 1], grid[i][j + 1]]
                rock.poly([O(*p) for p in q], 'cliff', uvs=[((p[0] - X0) / (X1 - X0), (p[1] - .42) / 1.0) for p in q], out=(0, -1, 0))
        # cliff top ledge (a thin slanted top so the edge has a lit lip)
        for i in range(len(xs_) - 1):
            a, b = grid[i][3], grid[i + 1][3]
            rock.poly([O(*a), O(*b), O(b[0], b[1] + .01, -2.3), O(a[0], a[1] + .01, -2.3)], 'ledge', out=(0, 0, 1))
    cliff([X0, -.12, .15, .4, .64, .86, 1.07], 3)
    cliff([1.33, 1.56, 1.8, 2.06, 2.32, X1], 4)

    # ---------------- waterfall: a strip falling from the notch, bowed out at the foot; foam lump; pool
    wx = [1.05, 1.13, 1.27, 1.35]; wy = [1.37, 1.0, .7, .46]; wz = [-2.235, -2.22, -2.2, -2.175]
    for i in range(3):
        for j in range(3):
            q = [(wx[i], wy[j + 1], wz[j + 1]), (wx[i + 1], wy[j + 1], wz[j + 1]), (wx[i + 1], wy[j], wz[j]), (wx[i], wy[j], wz[j])]
            water.poly([O(*p) for p in q], 'falls', uvs=[((p[0] - 1.05) / .3, (p[1] - .46) / .91) for p in q], out=(0, -1, 0))
    water._panel('falls', .5, 1.0)
    lump(water, O(1.2, .47, -2.15), .2, .05, .07, 'foam', n=6, lats=2, seed=5, amp=.25)
    pool = [(.7, .44, -2.13), (.95, .43, -2.1), (1.45, .43, -2.1), (1.72, .44, -2.13), (1.6, .46, -2.2), (1.2, .46, -2.22), (.8, .46, -2.2)]
    water.poly([O(*p) for p in pool], 'pool', out=(0, 0, 1))

    # ---------------- tree crowns on the cliff tops, and the near forest canopy below the deck
    for i, (x, y, rx, ry) in enumerate([(-.2, 1.4, .26, .12), (.3, 1.42, .3, .14), (.82, 1.39, .24, .11), (1.6, 1.42, .28, .13), (2.1, 1.44, .3, .14), (2.5, 1.4, .2, .1)]):
        lump(trees, O(x, y, -2.235), rx, .045, ry, 'top%d' % i, n=6, lats=2, seed=30 + i, amp=.25)
    trees._panel('near', 3.0, .9)
    n = 15; prev = None
    for k in range(n + 1):
        x = X0 + (X1 - X0) * k / n; top = .42 + rnd.uniform(-.06, .14) * (1 if k % 2 else .35); zf = -2.1 + (.03 if k % 2 else 0)
        col = (O(x, -.45, -2.12), O(x, (top + -.45) / 2, zf + .01), O(x, top, zf))
        if prev:
            u0, u1 = (k - 1) / n, k / n
            trees.poly([prev[0], col[0], col[1], prev[1]], 'near', uvs=[(u0, 0), (u1, 0), (u1, .5), (u0, .5)], out=(0, -1, 0))
            trees.poly([prev[1], col[1], col[2], prev[2]], 'near', uvs=[(u0, .5), (u1, .5), (u1, 1), (u0, 1)], out=(0, -1, 0))
        prev = col
    for i, (x, y, rx, ry) in enumerate([(.3, .5, .32, .2), (.8, .5, .22, .15), (1.75, .52, .26, .17), (2.25, .5, .3, .2)]):
        lump(trees, O(x, y, -2.1), rx, .06, ry, 'crown%d' % i, n=6, lats=2, seed=50 + i, amp=.22)
    placement(R)


def H(n): return sum(ord(ch) * (i + 1) for i, ch in enumerate(n))


def paint(T):
    T.lit = .72
    for part, pans in T.parts.items():
        for name in pans:
            c = T.cv(part, name)
            if name == 'sky':   # dusk: deep violet-blue at the top to a pale lavender-pink glow at the horizon (v = 1 at the bottom)
                c.vgrad((58, 56, 124), (84, 76, 136)); c.sub(0, .55, 1, 1).vgrad((82, 74, 134), (112, 92, 132))
                c.blotch((96, 88, 140), n=4, r=(.05, .1), seed=3, where=lambda u, v: (u, .3 + .3 * v))  # thin clouds
                c.speckle([(70, 66, 130), (104, 94, 146)], .06, seed=4)
            elif name.startswith('mtn'):
                c.rgb((124, 116, 150) if name == 'mtn_l' else (92, 86, 116)).speckle([(100, 94, 124), (146, 138, 168)], .2, seed=H(name))
            elif name == 'cliff':
                c.rgb((56, 52, 66)).speckle([(40, 37, 50), (74, 68, 86)], .25, seed=8)
                for i in range(22): x = (i + .5) / 22; c.vline(x + (i % 3) * .007, .66, .05 + (i % 4) * .1, .95, px=1)
                c.blotch((44, 66, 34), n=22, r=(.03, .08), seed=9, where=lambda u, v: (u, .02 + .3 * v)).blotch((40, 60, 32), n=10, r=(.03, .06), seed=19, where=lambda u, v: (u, .55 + .4 * v))     # vines over the top edge
                c.blotch((58, 84, 40), n=8, r=(.02, .05), seed=10, where=lambda u, v: (u, .1 + .4 * v))
            elif name == 'ledge': c.rgb((60, 86, 40)).speckle([(60, 92, 40), (110, 146, 60)], .3, seed=11)
            elif name == 'falls':
                c.rgb((98, 128, 166)).speckle([(150, 164, 172), (64, 92, 142)], .2, seed=12)
                for i in range(9): c.vline((i + .5) / 9, 1.25 if i % 2 else .8, 0, 1, px=max(1, c.w // 18))
                c.sub(0, .85, 1, 1).rgb((156, 166, 172))
            elif name in ('foam', 'foam_c'): c.rgb((156, 164, 172)).speckle([(120, 140, 166)], .3, seed=13)
            elif name == 'pool': c.rgb((58, 86, 132)).speckle([(100, 126, 156), (44, 66, 110)], .25, seed=14)
            elif name == 'far': c.rgb((36, 60, 56)).vgrad((28, 48, 48), (44, 74, 60)).speckle([(36, 60, 56), (76, 112, 88)], .25, seed=15)
            elif name.startswith('top'): c.rgb((54, 86, 38)).blotch((80, 116, 48), n=5, r=(.1, .2), seed=H(name)).speckle([(52, 84, 40), (120, 156, 70)], .25, seed=H(name) + 1)
            elif name == 'near': c.vgrad((16, 30, 16), (44, 74, 32)).blotch((78, 116, 52), n=12, r=(.04, .09), seed=16, where=lambda u, v: (u, .5 + .5 * v)).speckle([(34, 60, 30), (86, 126, 56)], .25, seed=17)
            elif name.startswith('crown'): c.rgb((44, 74, 32)).blotch((70, 104, 44), n=5, r=(.1, .2), seed=H(name)).speckle([(40, 70, 32), (110, 150, 66)], .25, seed=H(name) + 2)


run('forest_vista', build, paint, tex=(256, 256), budget=(250, 700),
    describe='forest view backdrop: layered relief of a dusk sky, a lone faceted mountain peak, a far treeline, two cliff faces either side of a tall waterfall falling into a pool, tree crowns on the cliff tops and a near forest canopy',
    tags=['backdrop', 'vista', 'view', 'forest', 'waterfall', 'cliff', 'mountain', 'sky', 'dusk', 'window', 'wall'], mount='wall')
