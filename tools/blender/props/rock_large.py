# Large boulder: an angular slab-sided rock with a flat chipped top, a second rock leaning against it and a loose
# stone, every facet painted by the way it faces; moss on the flat tops, grass tufts at the foot.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('rock_large', 'level_piece', tex=(64, 64), budget=(150, 250))
s = P.part('stone', 'ramp', '#8a8a86', island=(60, 40), edge=0)
m = P.part('moss', 'grass_top', '#5a8a3a', island=(24, 24))
rnd = random.Random(5)
def rock(c, rx, ry, h, n, lean=(0, 0), top=.5):
    R = [jring((c[0] + lean[0] * k, c[1] + lean[1] * k, c[2] + h * z), rx * w, ry * w, n, rnd, .12, h * .05) for z, w, k in ((0, 1.0, 0), (.4, 1.08, .3), (.8, .78, .8), (1.0, top, 1))]
    lskin(s, R, (c[0], c[1], c[2] + h * .4), cap1=True, top=(m, .85))
rock((-.15, .05, 0), .8, .68, 1.25, 8, lean=(.12, 0), top=.5)
rock((.72, -.2, 0), .45, .42, .62, 6, lean=(-.1, .05), top=.55)
rock((-.72, -.48, 0), .26, .22, .3, 5, top=.5)
g = P.part('grass', 'blade', '#4f9a3c', island=(16, 20))
for x, y in ((.25, -.72), (-.95, .2), (1.0, .3), (-.3, .78)):
    for k in range(3): a = rnd.uniform(0, 6.28); blade(g, (x, y, 0), (x + math.sin(a) * .16, y + math.cos(a) * .16, rnd.uniform(.25, .4)), .12, at=.3)
P.finish(describe='large boulder, angular slab-sided rock with a flat chipped top, a second rock leaning against it and a loose stone, mossy tops, grass tufts at the foot',
         tags=['rock', 'boulder', 'stone', 'large rock', 'mossy', 'mountain', 'forest', 'cave', 'cover', 'nature'], solid=[2.0, 1.2, 1.5], made_for='any outdoor level: cover, path edge, cliff foot')
