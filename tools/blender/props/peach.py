# Peach pickup: from fruit_apple, a rounder fruit drawn up to a soft point at the top, with the deep vertical crease
# (suture) running down the front from the point to the bottom. No leaf, no stalk.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('peach', 'pickup', tex=(64, 64), budget=(40, 170))
# corner 5 of 10 (phase 0) faces -Y (front): pulled in a little on every ring for a soft crease
crease = [1, 1, 1, 1, .97, .88, .97, 1, 1, 1]
PROF = [(0, 0), (.03, .11), (.09, .158), (.16, .165), (.23, .14), (.28, .09), (.31, .04), (.33, 0)]
R = [[Vector((0, 0, z))] if r == 0 else hring((0, 0, z), r, r, 10, 0, 1.0, crease if 0 < j < 6 else None) for j, (z, r) in enumerate(PROF)]
# the blush is its own part (another tint): the middle bands of the -X side; every quad keeps its cell of one picture
a = P.part('skin', Sheet(grad=.35, noise=.1, round_=.3).ell(.15, .55, .3, .75, .1).line(.5, .12, .5, .9, -.15, 1), '#f2b07a', island=(40, 40))
bl = P.part('blush', Sheet(grad=.3, noise=.1).ell(.25, .25, .75, .8, .1), '#f0946a', island=(20, 24))
for j in range(len(R) - 1):
    for k in range(10):
        A, B = R[j], R[j + 1]; pt = lambda r, i: r[0] if len(r) == 1 else r[i % 10]
        f = [(pt(A, k), (0, 0)), (pt(A, k + 1), (1, 0)), (pt(B, k + 1), (1, 1)), (pt(B, k), (0, 1))]
        f = [e for i, e in enumerate(f) if all((e[0] - g[0]).length > 1e-6 for g in f[:i])]   # tips: drop the doubled corner
        if 6 <= k < 9 and 1 <= j <= 4: p, cell = bl, sub(FULL, (k - 6) / 3, (j - 1) / 4, (k - 5) / 3, j / 4)
        else: p, cell = a, sub(FULL, k / 10, j / (len(R) - 1), (k + 1) / 10, (j + 1) / (len(R) - 1))
        p.face([q for q, _ in f], [uvmap(cell, *uv) for _, uv in f])
st = P.part('stem', 'bark', '#5a3a20', island=(8, 14))
tube(st, [((0, 0, .32), .014), ((.008, 0, .365), .011), ((.02, 0, .392), .008)], n=4)
lf = P.part('leaf', 'blade', '#4a9a30', island=(16, 16), edge=0)
blade(lf, (.012, 0, .372), (.14, -.04, .415), .075, facing=(0, -.35, 1))
P.finish(describe='peach fruit, round fuzzy fruit drawn up to a soft point at the top with a soft vertical crease down one side, a blushed side, short stem and one leaf',
         tags=['fruit', 'peach', 'apricot', 'food', 'health', 'pickup', 'farm', 'snack', 'heal', 'desert', 'oasis', 'market'], solid=True, rig='none',
         made_for='food and health pickups; market and oasis produce')
