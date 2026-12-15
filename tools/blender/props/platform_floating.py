# Floating platform: a chunk of earth and rock torn out of the ground, a flat round grassy top with a ragged grass
# lip hanging over the edge, a rough faceted rock underside tapering to a point, roots dangling from it.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('platform_floating', 'level_piece', tex=(64, 64), budget=(90, 200))
R, H, N = 1.2, 1.5, 10
rnd = random.Random(9)
g = P.part('grass', Sheet((-R, -R, R, R), grad=0, noise=.12).ell(-.6, -.2, .1, .5, .06).ell(.1, -.7, .7, -.1, -.06), '#4a9a3a', island=(50, 40))
GT, GL = (0, 0, 1, .7), (0, .7, 1, 1)
P.paint['grass'][0][0] = list(GT); P.area('grass', GL, 'blade')
top = jring((0, 0, H), R, R, N, rnd, jit=.08)
proj(g, top, GT, (-R * 1.1, -R * 1.1, R * 1.1, R * 1.1), (0, 1))
lip = [q + (q - Vector((0, 0, H))).normalized() * .05 + Vector((0, 0, -.22 - rnd.uniform(0, .1))) for q in top]
skin(g, [lip, top], GL)
rk = P.part('rock', 'ramp', '#8a7a68', island=(50, 30), base='rock', steps=5)
C = Vector((0, 0, H * .55))
r1 = [Vector((q.x * .98, q.y * .98, H - .2)) for q in top]
r2 = jring((0, 0, H * .62), R * .78, R * .78, N, rnd, jit=.15, zj=.06)
r3 = jring((.05, -.04, H * .3), R * .42, R * .42, N, rnd, jit=.2, zj=.05)
lskin(rk, [r1, r2, r3, [Vector((.08, .02, 0))]], C, steps=5)
ro = P.part('root', 'bark', '#5a4030', island=(10, 30), round_=.3)
for k in range(3):
    q = r2[k * 3]; a = q * .9 + Vector((0, 0, -.05)); bnd = Vector((rnd.uniform(-.1, .1), rnd.uniform(-.1, .1), 0))
    tube(ro, [(a, .04), (a + Vector((0, 0, -.3)) + bnd, .03), (a + Vector((0, 0, -.55)) - bnd, 0)], n=3)
P.finish(describe='floating platform, chunk of earth torn out of the ground, flat round grassy top with a ragged grass lip, rough faceted rock underside tapering to a point, dangling roots',
         tags=['platform', 'floating island', 'sky island', 'floating', 'rock', 'grass', 'platformer', 'jump', 'fantasy'], solid=True, made_for='platformer and sky levels: hang it in the air and land on the grassy top')
