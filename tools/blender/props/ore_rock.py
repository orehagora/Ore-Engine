# Ore rock: a lumpy angular boulder with veins of glinting ore crystals breaking out of its sides and top in three
# clusters (mine it for resources).
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('ore_rock', 'prop', tex=(64, 64), budget=(90, 170))
rk = P.part('rock', 'ramp', '#6a6660', island=(50, 26), edge=0); rnd = random.Random(41)
C = (0, 0, .4)
lskin(rk, [jring((0, 0, 0), .62, .5, 7, rnd, .15), jring((0, 0, .35), .66, .54, 7, rnd, .15, .05), jring((0, 0, .7), .42, .36, 7, rnd, .18, .06), [Vector((.05, 0, .88))]], C, 5)
o = P.part('glow_ore', 'crystal', '#40c8ff', island=(30, 30), edge=0)
for (x, y, z), dirn in (((.45, -.3, .4), (1, -.6, .5)), ((-.3, -.4, .55), (-.5, -1, .8)), ((.1, .1, .8), (.2, .1, 1))):
    for k in range(3):
        d = (Vector(dirn) + Vector((rnd.uniform(-.4, .4), rnd.uniform(-.4, .4), rnd.uniform(0, .4)))).normalized(); b = Vector((x, y, z)) + Vector((rnd.uniform(-.06, .06), rnd.uniform(-.06, .06), 0))
        tube(o, [(b - d * .05, .045), (b + d * rnd.uniform(.14, .24), .04), (b + d * rnd.uniform(.28, .36), 0)], n=4)
P.finish(describe='ore rock, lumpy angular boulder with veins of glinting crystal ore breaking out of its sides and top in three clusters',
         tags=['ore', 'rock', 'mining', 'mineral', 'crystal', 'resource', 'sandbox', 'survival', 'crafting'], solid=[1.3, .9, 1.1],
         made_for='sandbox and survival levels: a node to mine; tint the ore per material')
