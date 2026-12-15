# Saguaro cactus: a tall ribbed column with two arms that bend out and turn straight up, rounded tops, spine dots.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('cactus_saguaro', 'prop', tex=(64, 64), budget=(90, 170))
c = P.part('cactus', Sheet(grad=.3, noise=.06).grid(0, 0, 1, 1, 8, 1, -.25, .3, 1).grid(.06, .05, 1.06, .95, 8, 8, .25, .05, .05), '#4a8a40', island=(50, 60))
tube(c, [((0, 0, 0), .2), ((0, 0, 2.4), .19), ((0, 0, 2.62), .12), ((0, 0, 2.7), 0)], n=8)
for sg, z0, h in ((1, .9, 1.9), (-1, 1.3, 2.2)):
    tube(c, [((sg * .15, 0, z0), .12), ((sg * .45, 0, z0 + .05), .12), ((sg * .55, 0, z0 + .3), .12), ((sg * .55, 0, h), .11), ((sg * .55, 0, h + .12), 0)], n=6)
P.finish(describe='saguaro cactus, tall ribbed column with two arms bending out and turning straight up, rounded tops',
         tags=['cactus', 'saguaro', 'desert', 'western', 'plant', 'dry', 'canyon'], solid=[.5, 2.7, .5], made_for='desert and western levels')
