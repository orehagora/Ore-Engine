# Frozen pond edge piece, tiling 3 m along X: a sheet of cracked ice meeting a bank of snow-covered stones and a low snow
# drift, the ice and the bank running the full length.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('frozen_pond_edge', 'level_piece', tex=(64, 64), budget=(60, 200))
L = 1.5
ic = P.part('ice', Sheet(grad=0, noise=.1).line(.1, .2, .4, .5, .3, 1).line(.4, .5, .35, .9, .3, 1).line(.4, .5, .8, .6, .3, 1).line(.6, .1, .8, .6, .25, 1), '#a8d0e8', island=(50, 40))
quad(ic, [(-L, -1.5, .02), (L, -1.5, .02), (L, 0, .02), (-L, 0, .02)])
sn = P.part('snow', 'plain', '#f0f4f8', island=(50, 30))
prof = [(0, 0), (.15, .18), (.6, .3), (1.2, .2), (1.5, .05)]
skin(sn, [[Vector((-L, y, z)) for y, z in prof], [Vector((L, y, z)) for y, z in prof]], closed=False)
st = P.part('stones', 'ramp', '#7a7a80', island=(30, 14), edge=0); rnd = random.Random(3)
for k in range(5):
    x = -1.2 + k * .6 + rnd.uniform(-.1, .1); s = rnd.uniform(.12, .2)
    lskin(st, [jring((x, .05, 0), s, s * .8, 5, rnd, .15), jring((x, .05, s * .8), s * .6, s * .5, 5, rnd, .15)], (x, .05, 0), 5, cap1=True, top=(sn, .6))
P.finish(describe='frozen pond edge piece, a sheet of cracked ice meeting a bank of snow-covered stones and a low drift',
         tags=['ice', 'frozen', 'pond', 'lake', 'shore', 'snow', 'winter', 'edge', 'tiling'], solid=None, tile=3.0, made_for='winter lakes and ponds: repeat along X round the edge')
