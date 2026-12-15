# Classical column: square plinth, rounded base mouldings, fluted shaft that narrows upward in three drums, flaring
# capital under a square top slab.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('pillar', 'level_piece', tex=(64, 64), budget=(60, 200))
SH, MO, BX = (0, 0, .55, 1), (.55, 0, 1, .5), (.55, .5, 1, 1)
sh = Sheet(grad=.25, round_=.2, noise=.14)
for i in range(10): sh.line((i + .5) / 10, 0, (i + .5) / 10, 1, -.2, 1.3); sh.line(i / 10, 0, i / 10, 1, .1, .8)
for z in (.34, .67): sh.line(0, z, 1, z, -.28, 1)
s = P.part('stone', 'rock', '#b8b4a6', island=(64, 64)); P.area('stone', SH, sh)
P.area('stone', MO, Sheet(grad=.5, noise=.14).line(0, .5, 1, .5, -.2, 1)); P.area('stone', BX, Sheet(grad=.3, noise=.16).outline(0, 0, 1, 1, -.2, 1))
N = 10
pbox(s, (-.42, -.42, 0), (.42, .42, .2), BX)
lathe(s, [(.2, .37), (.25, .39), (.31, .33), (.36, .3)], n=N, rect=MO)
lathe(s, [(.36, .29), (1.5, .275), (2.56, .235)], n=N, rect=SH)
lathe(s, [(2.56, .235), (2.6, .27), (2.67, .27), (2.8, .39)], n=N, rect=MO)
pbox(s, (-.42, -.42, 2.8), (.42, .42, 3.0), BX)
P.finish(describe='classical stone column, square plinth, rounded base mouldings, fluted shaft narrowing upward in three drums, flaring capital under a square top slab',
         tags=['pillar', 'column', 'stone', 'temple', 'ruin', 'castle', 'dungeon', 'support'], solid=[.85, 3.0, .85], made_for='temple, ruin, castle and dungeon levels')
