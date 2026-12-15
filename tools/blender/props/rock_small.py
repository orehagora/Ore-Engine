# Small rocks: three angular stones of different size huddled together and two pebbles, facets painted by facing.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('rock_small', 'level_piece', tex=(64, 32), budget=(90, 170))
s = P.part('stone', 'ramp', '#8c8a84', island=(60, 30), edge=0)
rnd = random.Random(8)
def rock(c, rx, ry, h, n, top=.45):
    R = [jring((c[0], c[1], h * z), rx * w, ry * w, n, rnd, .14, h * .06) for z, w in ((0, 1.0), (.5, 1.0), (1.0, top))]
    lskin(s, R, (c[0], c[1], h * .4), cap1=True)
rock((-.08, .05, 0), .22, .19, .3, 7); rock((.18, -.08, 0), .14, .13, .19, 6, .5); rock((-.02, -.2, 0), .1, .08, .11, 5)
for c in ((.26, .16), (-.27, -.14)): lskin(s, [jring((c[0], c[1], 0), .055, .05, 5, rnd, .1), [Vector((c[0], c[1], .05))]], (c[0], c[1], 0))
P.finish(describe='small rocks, three angular stones of different size huddled together with two pebbles beside them',
         tags=['rock', 'stone', 'small rock', 'pebbles', 'rubble', 'path', 'nature', 'throwable'], solid=[.6, .3, .5], made_for='any outdoor level: path edges, river beds, rubble')
