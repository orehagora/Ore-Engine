# Ice spire: a cluster of tall jagged ice crystals leaning out from a frozen base, the tallest in the middle, all faceted.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('ice_spire', 'level_piece', tex=(64, 64), budget=(90, 200))
ic = P.part('ice', 'ramp', '#a8d8f0', island=(50, 26), edge=0); rnd = random.Random(9)
for (x, y, h, r, lx, ly) in ((0, 0, 3.2, .4, .1, 0), (.5, .2, 1.8, .28, .5, .2), (-.45, .25, 2.2, .3, -.6, .1), (.1, -.45, 1.4, .25, .1, -.4)):
    lskin(ic, [hring((x, y, 0), r, n=5, phase=rnd.random()), hring((x + lx * .4, y + ly * .4, h * .7), r * .7, n=5, phase=rnd.random()), [Vector((x + lx, y + ly, h))]], (x, y, h * .3), 5)
b = P.part('base', 'ramp', '#d8eef8', island=(30, 14), edge=0)
lskin(b, [jring((0, 0, 0), .9, .8, 7, rnd, .15), jring((0, 0, .25), .6, .5, 7, rnd, .15)], (0, 0, -.2), 5, cap1=True)
P.finish(describe='ice spire, cluster of tall jagged faceted ice crystals leaning out from a frozen base, the tallest in the middle',
         tags=['ice', 'crystal', 'spire', 'frozen', 'snow', 'winter', 'arctic', 'cave'], solid=[1.8, 3.2, 1.6], made_for='snow, ice cave and arctic levels')
