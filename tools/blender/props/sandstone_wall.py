# Sandstone ruin wall, tiling 3 m along X: a weathered wall of big sandstone blocks with a broken, stepped top edge,
# a crumbled gap at one end, fallen blocks at the foot. Wall runs the full length with open ends.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('sandstone_wall', 'level_piece', tex=(128, 64), budget=(60, 220))
L, T = 1.5, .3
w = P.part('wall', 'blocks', '#d8b880', island=(110, 50), rows=5, cols=5, jit=.2)
top = [(-L, 2.2), (-.9, 2.2), (-.9, 2.5), (-.2, 2.5), (-.2, 2.0), (.4, 2.0), (.4, 1.5), (.9, 1.5), (.9, 1.8), (L, 1.8)]
for y, sg in ((-T / 2, -1), (T / 2, 1)):
    for (x0, z0), (x1, z1) in zip(top, top[1:]):
        if x1 - x0 < 1e-4: continue
        pts = [(x0, y, 0), (x1, y, 0), (x1, y, z0), (x0, y, z0)]; proj(w, pts if sg < 0 else pts[::-1], FULL, (-L, 0, L, 2.5), (0, 2))
for (x0, z0), (x1, z1) in zip(top, top[1:]):
    if x1 - x0 < 1e-4:
        pts = [(x0, -T / 2, min(z0, z1)), (x0, T / 2, min(z0, z1)), (x0, T / 2, max(z0, z1)), (x0, -T / 2, max(z0, z1))]; quad(w, pts if z1 > z0 else pts[::-1], (0, 0, .1, .1))
    else: quad(w, [(x0, -T / 2, z0), (x1, -T / 2, z0), (x1, T / 2, z0), (x0, T / 2, z0)], (0, .9, 1, 1))
r = P.part('rubble', 'ramp', '#c8a870', island=(30, 14), edge=0); rnd = random.Random(4)
for x, y, s in ((.6, -.45, .22), (1.0, .4, .18), (-.5, -.4, .15)): lskin(r, [jring((x, y, 0), s, s * .8, 5, rnd, .15), jring((x, y, s * .9), s * .8, s * .6, 5, rnd, .15)], (x, y, s * .3), 5, cap1=True)
P.finish(describe='sandstone ruin wall segment, weathered wall of big sandstone blocks with a broken stepped top edge, fallen blocks at the foot',
         tags=['wall', 'ruin', 'sandstone', 'desert', 'ancient', 'temple', 'egypt-like', 'tiling'], solid=None, tile=3.0, made_for='desert ruins: repeat along X')
