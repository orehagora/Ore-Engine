# Barrel: bulging stave body, sunken lid, two iron hoops standing proud.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _level_common import *
P = Prop('barrel', tex=(64, 32), budget=(30, 170))
w = P.part('wood', 'planks', '#8a5a30', island=(70, 50), n=8)
SIDE = (0, 0, 1, .72); LID = P.area('wood', (0, .72, .4, 1), 'endgrain')
prof = [(0, .3), (.22, .37), (.5, .4), (.78, .37), (1.0, .3)]
R = lathe(w, prof, n=8, rect=SIDE)
skin(w, [R[-1], hring((0, 0, 1.0), .26, n=8), hring((0, 0, .95), .26, n=8)], sub(SIDE, 0, .9, 1, 1), cap1=LID)   # rim and sunken lid
m = P.part('metal', 'metal', '#4a4d52', island=(60, 12), rivets=8, streak=.3)
rad = lambda z: .3 + .1 * math.sin(math.pi * z)       # the body's bulge
for z0, z1 in ((.17, .27), (.73, .83)):
    skin(m, [hring((0, 0, z), rad(z) + .012, n=8) for z in (z0, z1)])
P.finish(describe='wooden barrel cask, bulging stave body with two iron hoops and a sunken round lid', tags=['barrel', 'cask', 'keg', 'wood', 'storage', 'breakable', 'tavern', 'dock', 'cellar'],
         solid=[.75, 1.0, .75], made_for='any level: cover, loot, explosive barrel')
