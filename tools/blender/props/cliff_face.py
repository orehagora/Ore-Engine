# Cliff rock: a tall wide craggy rock slab, flat-ish front and back faces broken into angular facets, a jutting ledge
# a third of the way up, overhanging upper edge, a grassy top. Every facet is painted by the way it faces the light.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('cliff_face', 'level_piece', tex=(128, 64), budget=(100, 300))
rk = P.part('rock', 'ramp', '#8a8478', island=(110, 40), edge=0); g = P.part('grass', 'grass_top', '#5a8a3a', island=(40, 20))
rnd = random.Random(21); n = 10
rings = [jring((0, 0, 0), 2.6, .95, n, rnd, .1), jring((0, 0, 1.2), 2.45, .85, n, rnd, .14, .1), jring((0, -.1, 1.45), 2.6, 1.1, n, rnd, .12, .06),
         jring((0, 0, 2.4), 2.3, .8, n, rnd, .14, .15), jring((0, -.08, 3.4), 2.4, .85, n, rnd, .12, .12), jring((0, 0, 3.8), 2.1, .7, n, rnd, .1, .08)]
lskin(rk, rings, (0, 0, 1.9), steps=5, cap1=False)
lit(rk, rings[0], (0, 0, 1.9), 5)
top = rings[-1]; m = sum(top, Vector()) / n + Vector((0, 0, .12))
for i in range(n): flat(g, [top[i], top[(i + 1) % n], m])
P.finish(describe='cliff rock, tall wide craggy rock slab with angular faceted faces, a jutting ledge a third of the way up, overhanging upper edge and a grassy top',
         tags=['cliff', 'rock', 'crag', 'boulder', 'mountain', 'survival', 'wilderness', 'wall', 'canyon'], solid=[5.0, 3.9, 1.8],
         made_for='survival and wilderness levels: walls of a valley or canyon, set several side by side')
