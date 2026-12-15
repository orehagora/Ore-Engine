# Asteroid chunk: a lumpy potato-shaped space rock with flat chipped facets and two shallow craters.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('asteroid_chunk', 'prop', tex=(64, 64), budget=(60, 170))
rk = P.part('rock', 'ramp', '#7a7068', island=(50, 26), edge=0); rnd = random.Random(23)
rings = [[Vector((0, 0, 0))]] + [jring((0, 0, .9 + .9 * math.sin(math.radians(-90 + 180 * j / 5))), 1.3 * math.cos(math.radians(-90 + 180 * j / 5)), .9 * math.cos(math.radians(-90 + 180 * j / 5)), 8, rnd, .14, .06) for j in range(1, 5)] + [[Vector((.1, 0, 1.8))]]
lskin(rk, rings, (0, 0, .9), 5, jit=1)
cr = P.part('crater', Sheet(grad=0, noise=.08).ell(.1, .1, .9, .9, -.35).ell(.25, .25, .75, .75, -.15), '#5a524c', island=(16, 16), edge=0)
for c, nrm in (((0, -.86, 1.0), (0, -1, .1)), ((.95, -.3, 1.3), (1, -.3, .3))): disc(cr, Vector(c) + Vector(nrm).normalized() * .03, .25, nrm, n=6)
P.finish(describe='asteroid chunk, lumpy potato-shaped space rock with flat chipped facets and two shallow craters',
         tags=['asteroid', 'rock', 'space', 'meteor', 'sci-fi', 'debris', 'mining'], solid=[2.6, 1.8, 1.8], made_for='space levels: floating debris or a landed meteor')
