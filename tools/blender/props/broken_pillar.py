# Broken column: the plinth and fluted stump still standing with a jagged snapped top, one fallen drum lying beside
# it and two rubble chunks.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('broken_pillar', 'level_piece', tex=(64, 64), budget=(60, 200))
SH, MO, BX, RK = (0, 0, .5, 1), (.5, 0, 1, .3), (.5, .3, 1, .6), (.5, .6, 1, 1)
sh = Sheet(grad=.25, round_=.2, noise=.14)
for i in range(10): sh.line((i + .5) / 10, 0, (i + .5) / 10, 1, -.2, 1.3); sh.line(i / 10, 0, i / 10, 1, .1, .8)
s = P.part('stone', 'rock', '#b8b4a6', island=(64, 64)); P.area('stone', SH, sh); P.area('stone', RK, 'ramp', edge=0)
P.area('stone', MO, Sheet(grad=.5, noise=.14).line(0, .5, 1, .5, -.2, 1)); P.area('stone', BX, Sheet(grad=.3, noise=.16).outline(0, 0, 1, 1, -.2, 1))
N = 10; X = -.5; rnd = random.Random(4)
pbox(s, (X - .42, -.42, 0), (X + .42, .42, .2), BX)
lathe(s, [(.2, .37), (.25, .39), (.31, .33), (.36, .3)], n=N, c=(X, 0), rect=MO)
R0 = hring((X, 0, .36), .29, n=N); hs = [.78, .95, .9, .66, .58, .7, .55, .6, .8, .7]
R1 = [Vector((X + (q.x - X) * .97, q.y * .97, h)) for q, h in zip(R0, hs)]
skin(s, [R0, R1], sub(SH, 0, 0, 1, .4)); lskin(s, [R1, [Vector((X + .04, .03, .56))]], (X, 0, 0), rect=RK)
A = [q + Vector((0, 0, 0)) for q in xring(.28, (.08, .27), .27, n=8)]; B = [Vector((1.0, q.y + .12, q.z)) for q in xring(1.0, (.08, .27), .255, n=8)]
skin(s, [A, B], sub(SH, 0, .45, 1, .85), cap0=MO, cap1=MO)
for c, r, h in (((.5, -.38, 0), .17, .2), ((.12, .5, 0), .12, .14)):
    lskin(s, [jring(c, r, r * .8, 5, rnd, .15), jring((c[0], c[1], h * .6), r, r * .8, 5, rnd, .15), [Vector((c[0], c[1], h))]], (c[0], c[1], 0), rect=RK)
P.finish(describe='broken stone column, plinth and fluted stump with a jagged snapped top, one fallen drum lying beside it, two rubble chunks',
         tags=['pillar', 'column', 'broken', 'ruin', 'rubble', 'stone', 'temple', 'cover'], solid=[1.9, 1.0, 1.0], made_for='ruin and temple levels: cover, scenery')
