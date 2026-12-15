# Vine-covered pillar: a square ruined stone pillar with a cracked cap block, thick vines spiralling up it and hanging
# leaf clusters.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('vine_pillar', 'level_piece', tex=(64, 64), budget=(90, 220))
s = P.part('stone', 'blocks', '#9a9488', island=(40, 50), rows=6, cols=2)
pbox(s, (-.35, -.35, 0), (.35, .35, 3.0)); pbox(s, (-.45, -.45, 3.0), (.45, .45, 3.3))
v = P.part('vine', 'bark', '#4a5a2a', island=(20, 50), round_=.3)
pts = [((math.cos(a) * .42, math.sin(a) * .42, a * .32), .045) for a in (k * .7 for k in range(10))]
tube(v, pts, n=3)
lf = P.part('leaves', 'leaf', '#3a8a3a', island=(40, 40), edge=0)
rnd = random.Random(5)
for k in range(10):
    a = k * .7; base = Vector((math.cos(a) * .44, math.sin(a) * .44, a * .32)); d = Vector((math.cos(a), math.sin(a), 0))
    blade(lf, base, base + d * .3 + Vector((0, 0, -.2)), .2, facing=d)
    blade(lf, base, base + d * .2 + Vector((.15, 0, .1)), .16, facing=d)
P.finish(describe='vine-covered pillar, square ruined stone pillar with a cracked cap block, thick vines spiralling up it with leaf clusters',
         tags=['pillar', 'column', 'vines', 'jungle', 'temple', 'ruins', 'overgrown', 'ancient'], solid=[.9, 3.3, .9], made_for='jungle temples and overgrown ruins')
