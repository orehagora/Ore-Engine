# Cave mouth: a craggy rock hill with a tall arched opening in its face leading into a dark tunnel, overhanging brow
# above the arch, rubble stones at the threshold, grass on top. Rock facets are painted by the way they face the light.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('cave_mouth', 'level_piece', tex=(128, 64), budget=(150, 320))
rk = P.part('rock', 'ramp', '#7a7670', island=(110, 40), edge=0); g = P.part('grass', 'grass_top', '#5a8a3a', island=(30, 20))
rnd = random.Random(31); C = (0, .6, 1.6)
# the face: arch of the opening and the outline round it, bridged into a front wall
A = [(-1.1, 0), (-1.15, .9), (-.95, 1.7), (-.5, 2.25), (0, 2.4), (.5, 2.25), (.95, 1.7), (1.15, .9), (1.1, 0)]
O = [(-3.0, 0), (-3.2, 1.2), (-2.6, 2.6), (-1.4, 3.5), (0, 3.8), (1.4, 3.5), (2.6, 2.6), (3.2, 1.2), (3.0, 0)]
jy = lambda: rnd.uniform(-.15, .15)
Fa = [Vector((x, -1.2 + jy() * .5, z)) for x, z in A]; Fo = [Vector((x, -.8 + jy(), z)) for x, z in O]
for i in range(8): lit(rk, [Fa[i], Fa[i + 1], Fo[i + 1], Fo[i]], C, 5)
brow = [q + Vector((0, -.35, .15)) for q in Fa[2:7]]
for i in range(4): lit(rk, [Fa[2 + i], brow[i], brow[i + 1], Fa[3 + i]], C, 5)
# the hill behind: rings from the face outline back over the top
B1 = [Vector((x * 1.05, 1.0 + jy(), z * .95)) for x, z in O]; B2 = [Vector((x * .8, 2.6 + jy(), z * .5)) for x, z in O]
lskin(rk, [Fo, B1, B2], C, 5)
for i in range(8): flat(g, [B1[i], B1[i + 1], B2[i + 1], B2[i]]) if B1[i].z > 2.5 and B1[i + 1].z > 2.5 else None
d = P.part('dark', Sheet(grad=-.4, noise=.08).ell(.2, .0, .8, .8, -.3), '#1a1614', island=(30, 30), edge=0)
back = [Vector((x * .7, .9, z * .8)) for x, z in A]
skin(d, [Fa, back], closed=False); flat(d, back)
s = P.part('rubble', 'ramp', '#8a8680', island=(30, 14), edge=0)
for k in range(4):
    c = (rnd.uniform(-2, 2) + (1.6 if k % 2 else -1.6) * 0, -1.6 - rnd.uniform(0, .4), 0); c = (math.copysign(rnd.uniform(1.2, 2.2), k - 1.5), c[1], 0); r = rnd.uniform(.2, .35)
    lskin(s, [jring(c, r, r * .8, 5, rnd, .15), [Vector((c[0], c[1], r * .9))]], c, 5)
P.finish(describe='cave mouth, craggy rock hill with a tall arched opening leading into a dark tunnel, overhanging brow above the arch, rubble stones at the threshold, grass on top',
         tags=['cave', 'cave entrance', 'tunnel', 'rock', 'mountain', 'survival', 'wilderness', 'dungeon entrance', 'mine'], solid=None,
         made_for='survival and adventure levels: an entrance to a cave, mine or dungeon')
