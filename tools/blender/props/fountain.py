# Fountain: a wide round stone basin with a thick rolled rim, water filling it, a fluted pedestal rising from the
# middle to a smaller upper bowl, water spilling over the upper bowl's lip in four streams, a spout on top.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('fountain', 'level_piece', tex=(128, 64), budget=(90, 200))
N = 10
s = P.part('stone', masonry(Sheet(grad=.25, noise=.1), 0, 0, 1, .55, 8, 2, seed=3), '#b8b0a0', island=(70, 40))
R0 = 1.2
lathe(s, [(0, R0), (.44, R0 + .02), (.54, R0 - .06), (.54, R0 - .18), (.4, R0 - .2)], n=N)
lathe(s, [(.36, .3), (.7, .2), (1.0, .24)], n=6, rect=(0, .55, 1, 1))                     # pedestal
lathe(s, [(1.0, .16), (1.12, .52), (1.18, .56), (1.12, .44)], n=8, rect=(0, .55, 1, 1))      # upper bowl
w = P.part('water', 'water', '#4a90c8', island=(50, 40))
WT = (0, 0, 1, .5)
P.paint['water'][0][0] = list(WT); P.area('water', (0, .5, 1, 1), 'flame')
flat(w, hring((0, 0, .44), R0 - .2, None, N), WT)
flat(w, hring((0, 0, 1.15), .42, None, 8), WT)
for k in range(4):   # four streams spilling over the lip and falling into the basin
    a = 2 * math.pi * (k + .5) / 4; d = Vector((math.sin(a), math.cos(a), 0)); sd = Vector((d.y, -d.x, 0)) * .05
    pts = [d * .56 + Vector((0, 0, 1.17)), d * .66 + Vector((0, 0, 1.0)), d * .74 + Vector((0, 0, .44))]
    skin(w, [[pts[i] - sd, pts[i] + sd] for i in range(3)], (0, .5, 1, 1), closed=False)
lathe(w, [(1.15, .05), (1.32, .03), (1.42, 0)], n=5, rect=(0, .5, 1, 1))                              # the spout jet
P.finish(describe='round stone fountain, wide basin with a thick rolled rim full of water, pedestal rising to a smaller upper bowl, water spilling over its lip in four streams, spout on top',
         tags=['fountain', 'water', 'basin', 'stone', 'plaza', 'town square', 'garden', 'park', 'landmark'], solid=[2.4, .6, 2.4], made_for='town squares, gardens and parks: a centrepiece')
