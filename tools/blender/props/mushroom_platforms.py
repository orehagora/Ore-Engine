# Mushroom platforms: a cluster of three giant mushrooms of different heights with broad FLAT-topped caps to jump
# between (not the domed toadstool of mushroom_big), thick curving stems, a frill ring under the tallest cap.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('mushroom_platforms', 'level_piece', tex=(64, 64), budget=(120, 300))
st = P.part('stem', Sheet(grad=.3, noise=.1, round_=.35).grid(0, 0, 1, 1, 8, 1, -.06, .2, 1), '#e8dcc8', island=(40, 50))
cp = P.part('cap', 'cap', '#d84a30', island=(60, 40), spots=6)
gl = P.part('gills', 'gills', '#c8b8a0', island=(40, 20))
for (x, y, h, r, lean) in ((-.9, .2, 2.6, 1.0, .25), (.7, -.3, 1.6, .85, -.2), (.3, .9, 1.0, .65, .1)):
    tube(st, [((x, y, 0), .32 * r + .05), ((x + lean * .3, y, h * .5), .2 * r + .03), ((x + lean, y, h), .18 * r + .03)], n=6)
    c = (x + lean, y, h)
    lathe(cp, [(h - .05, r * .95), (h + .12, r), (h + .2, r * .85)], n=8, c=c[:2], cap1=FULL)
    lathe(gl, [(h - .05, r * .95), (h - .02, .2 * r)], n=8, c=c[:2])
P.finish(describe='mushroom platforms, cluster of three giant mushrooms of different heights with broad flat-topped spotted caps to jump between, thick curving stems',
         tags=['mushroom', 'platform', 'platformer', 'jump', 'fantasy', 'forest', 'giant mushroom', 'steps'], solid=None,
         made_for='platformer forests: stepping platforms at three heights')
