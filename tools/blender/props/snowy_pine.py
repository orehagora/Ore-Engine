# Snowy pine: a fir with three drooping, heavy tiers of branches, each tier capped with a thick snow load that hangs over
# its edge, a short trunk and a snow mound at the foot.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('snowy_pine', 'level_piece', tex=(64, 64), budget=(100, 220))
t = P.part('trunk', 'bark', '#5a3a28', island=(14, 30), round_=.3)
tube(t, [((0, 0, 0), .16), ((0, 0, 1.0), .12)], n=5)
lf = P.part('needles', 'leaf', '#2a5a3a', island=(50, 40))
sn = P.part('snow', 'plain', '#f0f4f8', island=(50, 40))
for k, (z, r, h) in enumerate(((.7, 1.5, 1.4), (1.8, 1.15, 1.3), (2.8, .8, 1.3))):
    rg = jring((0, 0, z), r, r, 8, random.Random(k), .1, .08); mid = [q * .55 + Vector((0, 0, z + h * .45)) * .45 + Vector((0, 0, 0)) for q in rg]
    mid = [Vector((q.x * .55, q.y * .55, z + h * .45)) for q in rg]
    skin(lf, [[q - Vector((0, 0, .25)) for q in rg], rg, mid])
    skin(sn, [[q * 1.02 + Vector((0, 0, .06)) for q in mid], [Vector((0, 0, z + h * .85))]] if k < 2 else [[Vector((q.x * 1.02, q.y * 1.02, q.z + .06)) for q in mid], [Vector((0, 0, z + h))]])
lathe(sn, [(0, 1.1), (.15, .6), (.2, 0)], n=8)
P.finish(describe='snowy pine, fir with three heavy drooping tiers of branches each capped with thick snow, short trunk and a snow mound at the foot',
         tags=['tree', 'pine', 'fir', 'snow', 'winter', 'christmas', 'forest', 'arctic', 'conifer'], solid=[.5, 4.1, .5], made_for='snow and winter forests')
