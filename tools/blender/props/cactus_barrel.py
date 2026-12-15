# Barrel cactus cluster: three squat round ribbed barrels of different size huddled together, a crown of flowers on the biggest.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('cactus_barrel', 'prop', tex=(64, 64), budget=(90, 170))
c = P.part('cactus', Sheet(grad=.3, noise=.06).grid(0, 0, 1, 1, 10, 1, -.3, .3, 1), '#5a8a48', island=(50, 40))
for x, y, r in ((0, 0, .35), (.42, .15, .22), (-.3, .3, .18)):
    lathe(c, [(0, r * .8), (r * .6, r), (r * 1.3, r * .75), (r * 1.6, 0)], n=8, c=(x, y))
f = P.part('flower', 'petal', '#f0c030', island=(16, 16), edge=0)
for k in range(4):
    a = 2 * math.pi * k / 4; d = Vector((math.cos(a), math.sin(a), 0)) * .09
    blade(f, (d.x * .3, d.y * .3, .55), (d.x, d.y, .62), .08, facing=(0, 0, 1))
P.finish(describe='barrel cactus cluster, three squat round ribbed barrels of different size huddled together, a crown of flowers on the biggest',
         tags=['cactus', 'barrel cactus', 'desert', 'plant', 'succulent', 'western', 'dry'], solid=True, made_for='desert and western levels')
