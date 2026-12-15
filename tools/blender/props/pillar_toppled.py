# Toppled column: a square plinth with the stump of a round column still standing on it, broken at a slant, and the
# rest of the shaft lying on the ground beside it in two drums with jagged broken faces, a capital block at the far end.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('pillar_toppled', 'level_piece', tex=(64, 64), budget=(100, 240))
s = P.part('stone', Sheet(grad=.25, noise=.14).grid(0, 0, 1, 1, 8, 1, -.32, .22, 1).grid(.035, 0, 1.035, 1, 8, 1, .14, .12, 1), '#b0aa9c', island=(64, 50))
BR = P.part('broken', 'facets', '#8a8478', island=(24, 24), cells=3)
R = .38; rnd = random.Random(12)
pl = P.part('plinth', 'blocks', '#9a968e', island=(30, 20), rows=2, cols=2)
pbox(pl, (-1.9, -.55, 0), (-.8, .55, .35))
# the stump, slanted broken top
c0 = (-1.35, 0); stump = lathe(s, [(.35, R * 1.1), (.45, R)], n=8, c=c0)
top = [Vector((q.x, q.y, 1.05 + .3 * (q.x - c0[0]) / R + (.22 if k % 2 else -.04) + rnd.uniform(-.05, .05))) for k, q in enumerate(hring((c0[0], c0[1], 0), R, n=8))]   # jagged: teeth up and down
skin(s, [stump[-1], top]); mid = Vector((c0[0], c0[1], sum(q.z for q in top) / 8 - .08))
for i in range(8): lit(BR, [top[i], top[(i + 1) % 8], mid], (c0[0], c0[1], .5), 5)
# two fallen drums lying along X
for x0, x1, rot in ((-.55, .7, .2), (.85, 2.0, -.3)):
    A = xring(x0, (rot * .3, R), R, n=8); B = xring(x1, (rot * .3, R), R, n=8)
    skin(s, [A, B])
    lit(BR, [q + Vector((rnd.uniform(-.06, .02), 0, 0)) for q in A], (x0 + .5, 0, R), 5); lit(BR, [q + Vector((rnd.uniform(-.02, .06), 0, 0)) for q in B], (x1 - .5, 0, R), 5)
cap = P.part('capital', 'rock', '#b8b2a4', island=(30, 20))
pbox(cap, (2.05, -.5, 0), (2.85, .5, .55))
P.finish(describe='toppled column, square plinth with a slanted broken stump of a round column, the rest of the shaft lying beside it in two drums with jagged broken faces, square capital block at the far end',
         tags=['pillar', 'column', 'ruin', 'broken', 'fallen', 'ruins', 'temple', 'horror', 'dark fantasy', 'ancient'], solid=[4.75, 1.1, 1.1],
         made_for='ruined temples, graveyards and dark fantasy ruins')
