# Hedge segment, two metres, tiles end to end along X: a clipped hedge with straight sides bulging a little, a round
# top edge, lumpy along its length, dark twiggy shade at the foot, single leaves sticking out of the top and sides.
# The two end profiles are identical and open, so segments join without a seam.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('hedge_segment', 'level_piece', tex=(64, 64), budget=(60, 200))
L = 1.0
l = P.part('leaf', 'leaf', '#2e7a32', island=(60, 50), clumps=12, tile=True)
PROF = [(-.36, 0), (-.39, .45), (-.37, .9), (-.27, 1.12), (0, 1.2), (.27, 1.12), (.37, .9), (.39, .45), (.36, 0)]
rnd = random.Random(7)
def station(x, bump):
    return [Vector((x, y * (1 + bump * b), z * (1 + bump * b * .5))) for (y, z), b in zip(PROF, [0, .9, 1, .8, .6, .8, 1, .9, 0])]
xs = [-L, -.6, -.2, .2, .6, L]
rings = [station(x, 0 if abs(x) == L else rnd.uniform(-.06, .08)) for x in xs]
for half in ((0, 1, 2, 3, 4), (8, 7, 6, 5, 4)):   # each side from the foot (dark) up over to the crown (lit)
    skin(l, [[r[i] for r in rings] for i in half], FULL, closed=False)
for k in range(10):   # leaves poking out of the outline
    x = rnd.uniform(-.85, .85); i = rnd.choice([2, 3, 4, 5, 6]); y, z = PROF[i]
    n = Vector((0, y, z - .6)).normalized(); base = Vector((x, y * .97, z * .97))
    blade(l, base, base + n * .2 + Vector((rnd.uniform(-.05, .05), 0, .03)), .14, sub(FULL, .2, .6, .5, .95), facing=(1, 0, 0))
P.finish(describe='clipped hedge segment, straight sides bulging a little, round top edge, lumpy along its length, single leaves sticking out, two metres, tiles end to end',
         tags=['hedge', 'hedgerow', 'bush', 'wall', 'garden', 'maze', 'park', 'boundary', 'tiling', 'nature'], solid=[2, 1.2, .8], made_for='garden, park and maze levels: tile along X', tile=2.0)
