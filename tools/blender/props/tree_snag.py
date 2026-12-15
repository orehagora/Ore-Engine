# Snag: a standing dead conifer, tall tapering trunk snapped off in a jagged splintered top, many short downward-angled
# branch stubs spiralling up it, a flared root foot with three roots, pale patches where the bark has fallen away.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('tree_snag', 'level_piece', tex=(64, 64), budget=(90, 200))
b = P.part('bark', 'bark', '#5a5048', island=(30, 64), round_=.4,
           ops=Sheet().ell(.2, .3, .45, .45, .3).ell(.6, .6, .8, .72, .3).ell(.1, .75, .3, .85, .28).ops)
rnd = random.Random(4); H = 6.0
tube(b, [((0, 0, 0), .46), ((0, 0, .35), .32), ((.05, 0, 2.5), .26), ((.1, .05, 4.6), .18), ((.12, .06, H - .4), .14)], n=7)
top = hring((.12, .06, H - .4), .14, n=7)
sp = P.part('splinter', 'bone', '#c8b8a0', island=(24, 24))
for i in range(7):
    a, c = top[i], top[(i + 1) % 7]; tip = (a + c) / 2 + Vector((0, 0, rnd.choice([.1, .5, .25, .7, .15, .35, .2])))
    tri(sp, [a, c, tip])
for k in range(9):
    z = 1.4 + k * .48; a = k * 2.4; r = .26 - k * .012; d = Vector((math.cos(a), math.sin(a), 0)); o = Vector((.05 + k * .008, k * .006, z))
    tube(b, [(o + d * r * .7, .06), (o + d * (r + .6 + rnd.uniform(0, .35)) + Vector((0, 0, -.25)), 0)], n=3)
for k in range(3):
    a = k * 2.1 + .4; d = Vector((math.cos(a), math.sin(a), 0))
    tube(b, [(d * .2 + Vector((0, 0, .3)), .1), (d * .55 + Vector((0, 0, .08)), .07), (d * .85, 0)], n=4)
P.finish(describe='snag, standing dead conifer, tall tapering trunk snapped off in a jagged splintered top, many short downward branch stubs spiralling up, flared root foot with three roots',
         tags=['tree', 'dead tree', 'snag', 'dead', 'survival', 'wilderness', 'burnt forest', 'swamp', 'bare'], solid=[.8, 6.3, .8],
         made_for='survival forests, burnt woods and swamps')
