# Dune rock arch: a wind-carved sandstone arch, two thick leaning legs with layered banding joined by a sagging span,
# standing on a low sand mound.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('dune_arch', 'level_piece', tex=(128, 64), budget=(120, 300))
rk = P.part('rock', 'ramp', '#c8905a', island=(100, 40), edge=0); rnd = random.Random(12)
path = [(-2.4, 0, 0), (-2.2, 0, 1.4), (-1.6, 0, 2.6), (-.6, 0, 3.2), (.5, 0, 3.15), (1.5, 0, 2.7), (2.1, 0, 1.6), (2.3, 0, 0)]
rad = [(.9, .8), (.75, .7), (.6, .6), (.45, .55), (.45, .55), (.6, .6), (.75, .7), (.9, .8)]
rings = []
for i, (p, (rx, ry)) in enumerate(zip(path, rad)):
    t = (Vector(path[min(i + 1, 7)]) - Vector(path[max(i - 1, 0)])).normalized(); sx = Vector((0, 1, 0)); sy = t.cross(sx).normalized()
    rings.append([Vector(p) + (sx * math.cos(a) * ry + sy * math.sin(a) * rx) * (1 + rnd.uniform(-.12, .12)) for a in (2 * math.pi * k / 7 for k in range(7))])
lskin(rk, rings, (0, 0, 1.2), 5, jit=1)
s = P.part('sand', 'dirt', '#e0c890', island=(40, 20))
lathe(s, [(0, 3.2, 1.4), (.25, 2.0, .9), (.3, 0)], n=8)
P.finish(describe='dune rock arch, wind-carved sandstone arch with two thick leaning legs joined by a sagging span, on a low sand mound',
         tags=['arch', 'rock arch', 'desert', 'canyon', 'dune', 'landmark', 'sandstone', 'beach'], solid=None, made_for='desert and canyon levels: a landmark to walk under')
