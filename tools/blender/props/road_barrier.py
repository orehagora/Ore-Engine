# Road barrier: a 2 m length of cast concrete crash barrier (wide foot, waisted wall, rounded top) with a reflector
# strip on each face and two warning beacons on top. Tiles end to end along X.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('road_barrier', tex=(64, 64), budget=(60, 170))
c = P.part('concrete', 'rock', '#9a9a94', island=(60, 44))
SIDE = (0, 0, 1, .7); END = P.area('concrete', (0, .7, .5, 1), 'dirt', tone=1.0)
pr = [(-.3, 0), (.3, 0), (.3, .1), (.15, .32), (.09, .8), (.05, .87), (-.05, .87), (-.09, .8), (-.15, .32), (-.3, .1)]
skin(c, [[(-1, y, z) for y, z in pr], [(0, y, z) for y, z in pr], [(1, y, z) for y, z in pr]], SIDE, cap0=END, cap1=END)
s = P.part('stripe', Sheet(grad=.2).check(0, 0, 1, 1, 8, 1, .3), '#e8c020', island=(40, 6))
for sg in (-1, 1): quad(s, [(-.9, sg * .125, .52), (.9, sg * .125, .52), (.9, sg * .105, .7), (-.9, sg * .105, .7)])
m = P.part('metal', 'metal', '#3a3d42', island=(12, 8))
for x in (-.6, .6):
    lathe(m, [(.87, .06), (.91, .06)], n=6, c=(x, 0))
    g = P.part('glow_lamp' if x < 0 else 'glow_lamp2', Sheet(grad=.4), '#ffa010', island=(10, 8), share=None if x < 0 else 'glow_lamp')
    lathe(g, [(.91, .05), (1.0, .055), (1.05, .035), (1.07, 0)], n=6, c=(x, 0))
P.finish(describe='concrete crash barrier segment, wide foot, waisted wall and rounded top, reflector strip on each face, two warning beacons on top',
         tags=['barrier', 'road barrier', 'crash barrier', 'concrete', 'roadblock', 'city', 'racing', 'track', 'wall', 'cover'], solid=[2.0, .9, .6],
         made_for='open world city roadblocks; racing track edges', tile=2)
