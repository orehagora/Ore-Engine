# Treasure map table: a heavy wooden table on four turned legs with a parchment map spread on it, pinned by a dagger,
# a candle and a brass compass on the corners.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('map_table', 'prop', tex=(64, 64), budget=(90, 200))
w = P.part('table', 'planks', '#6a4428', island=(40, 40), n=4, dir='h', nails=False)
pbox(w, (-.8, -.5, .8), (.8, .5, .88))
for x in (-.7, .7):
    for y in (-.4, .4): lathe(w, [(0, .06), (.3, .05), (.35, .08), (.4, .05), (.8, .05)], n=5, c=(x, y))
mp = P.part('map', Sheet(grad=.1, noise=.15).line(.15, .3, .3, .6, -.3, 1).line(.3, .6, .55, .5, -.3, 1).line(.55, .5, .75, .7, -.3, 1).line(.7, .65, .8, .75, -.45, 2.5).line(.8, .65, .7, .75, -.45, 2.5).ell(.1, .1, .45, .4, -.12).outline(.02, .02, .98, .98, -.25, 1.5), '#d8c08a', island=(40, 30))
flat(mp, [(-.55, -.38, .885), (.6, -.32, .885), (.55, .4, .885), (-.6, .36, .885)])
k = P.part('dagger', 'metal', '#c8ccd0', island=(14, 14), streak=.1)
tube(k, [((.45, .25, .89), .025, .006), ((.15, .2, .89), 0)], n=4); beam(k, (.45, .2, .9), (.45, .3, .9), .02, .02)
c = P.part('candle', 'bone', '#e8e0c8', island=(10, 10), cracks=0); f = P.part('glow_flame', 'flame', '#ffb040', island=(8, 8), edge=0)
lathe(c, [(.88, .04), (1.05, .035)], n=5, c=(-.65, .38), cap1=FULL)
for a in (0, math.pi / 2):
    d = Vector((math.cos(a), math.sin(a), 0)) * .03; b0 = Vector((-.65, .38, 1.06)); f.face([b0 - d, b0 + d, b0 + Vector((0, 0, .08))], [(0, 0), (1, 0), (.5, 1)])
P.finish(describe='treasure map table, heavy wooden table on turned legs with a parchment map spread on it, pinned by a dagger, a candle on the corner',
         tags=['map', 'treasure map', 'table', 'pirate', 'captain', 'cabin', 'quest', 'adventure'], solid=[1.6, 1.15, 1.0], made_for='pirate captain cabins and adventurer camps')
