# Round leafy tree: trunk with a flared root foot and a slight lean, two forking boughs, a crown of four overlapping
# leaf lobes of different sizes (not one ball) with flat undersides.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('tree_round', 'level_piece', tex=(64, 64), budget=(150, 250))
t = P.part('trunk', 'bark', '#6e4a2a', island=(30, 44))
foot = [1.3, .8, 1.25, .85, 1.2, .8]
lathe(t, [(0, .32), (.14, .2), (.5, .16), (1.3, .14, .14, (.05, 0)), (2.0, .12, .12, (.02, .03))], n=6, mul=lambda j: foot if j == 0 else None)
tube(t, [((.03, 0, 1.45), .07), ((.5, .08, 2.0), .05), ((.72, .1, 2.3), .03)], n=4)
tube(t, [((.03, .02, 1.25), .07), ((-.48, -.06, 1.8), .05), ((-.74, -.1, 2.15), .03)], n=4)
l = P.part('leaf', 'leaf', '#3f8f3a', island=(60, 44), clumps=9)
rnd = random.Random(3)
for (c, r, n, rows) in (((0, .05, 2.85), (1.0, .95, .9), 8, 4), ((.78, .0, 2.45), (.68, .62, .55), 6, 3), ((-.8, -.1, 2.3), (.7, .66, .58), 6, 3), ((.0, .55, 2.35), (.6, .55, .5), 6, 3)):
    ball(l, c, *r, n=n, rows=rows, a0=-38, mul=lambda j: [1 + rnd.uniform(-.13, .13) for _ in range(n)], phase=rnd.uniform(0, 1), cap0=(.4, .0, .6, .12))
P.finish(describe='round leafy tree, trunk with a flared root foot and two forking boughs, wide crown of four overlapping leaf lobes with flat undersides',
         tags=['tree', 'round tree', 'oak', 'leafy', 'forest', 'park', 'village', 'nature'], solid=[.6, 2.0, .6], made_for='any outdoor level: forest, park, village green')
