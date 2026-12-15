# A hanging leaf cluster for the "forest" room (replaces the wall clock): a lumpy clump of leaves hanging from the
# bough above the open view, ringed with lobed leaf cards, two vine tails with leaves trailing below it.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *


def build(R):
    import random
    rnd = random.Random(5); leaf = R.part('leaf', '#bcbcbc'); vine = R.part('vine', '#bcbcbc')
    lump(leaf, (0, 0, .56), .27, .15, .16, 'clump', n=7, lats=3, seed=21, amp=.26, droop=.04)
    lump(leaf, (.2, .02, .46), .17, .12, .12, 'clump2', n=6, lats=2, seed=22, amp=.26)
    lump(leaf, (-.2, .01, .47), .14, .1, .1, 'clump2', n=6, lats=2, seed=23, amp=.26)
    for k in range(11):   # leaves scattered over the front and the lower edge, all hanging down at mixed angles
        bx = rnd.uniform(-.3, .32); bz = rnd.uniform(.38, .62) - .12 * abs(bx); tilt = rnd.uniform(-.09, .09)
        leafcard(leaf, (bx, -.14, bz), (bx + tilt, -.16 - rnd.uniform(0, .03), bz - .15 - rnd.uniform(0, .05)), .15, 'card', out=(0, -1, 0), bend=.015)
    for x0, L in ((-.1, .42), (.14, .3)):   # two trailing vine tails with leaves
        pts = [(x0 + .02 * math.sin(i * 2.1), -.08, .38 - L * i / 4) for i in range(5)]
        vine.tube([(p, .01, .01) for p in pts], 'vine', n=3, caps=(False, True), grain='v')
        for i in (2, 4):
            p = pts[i]; side = 1 if i == 2 else -1
            leafcard(leaf, (p[0], -.1, p[2]), (p[0] + side * .08, -.11, p[2] - .08), .11, 'card', out=(0, -1, 0))


def paint(T):
    T.lit = 0.72
    for part, pans in T.parts.items():
        for name in pans:
            c = T.cv(part, name)
            if part == 'vine': c.rgb((70, 76, 34)).speckle([(48, 54, 24)], .3, seed=2)
            elif name == 'card':
                c.vgrad((150, 182, 62), (70, 118, 36)).speckle([(56, 96, 30), (164, 192, 70)], .15, seed=3)
                c.vline(.5, .62, 0, 1); c.line(.5, .35, .12, .22, .7); c.line(.5, .35, .88, .22, .7)
            else:
                c.rgb((64, 104, 34)).blotch((104, 148, 50), n=9, r=(.06, .14), seed=4).blotch((34, 62, 24), n=7, r=(.05, .12), seed=5).speckle([(40, 70, 26), (120, 160, 56)], .22, seed=6)


run('forest_leaf_cluster', build, paint, tex=(64, 64), budget=(80, 220),
    describe='hanging leaf cluster: a lumpy clump of leaves ringed with lobed pointed leaves, two thin vine tails with leaves trailing below',
    tags=['leaves', 'leaf', 'cluster', 'hanging', 'ivy', 'vine', 'canopy', 'forest', 'treehouse', 'ceiling'], mount='ceiling')
