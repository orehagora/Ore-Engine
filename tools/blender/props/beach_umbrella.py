# Beach umbrella with towel: a striped eight-panel parasol on a slanted pole stuck in the sand, a scalloped edge, a
# striped towel spread on the ground beside it.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('beach_umbrella', 'prop', tex=(64, 64), budget=(60, 170))
po = P.part('pole', 'metal', '#e8e8e8', island=(10, 40), streak=.1)
T = Vector((.25, 0, 2.1)); tube(po, [((0, 0, 0), .025), (T, .025)], n=4)
c = P.part('canopy', Sheet(grad=.2, noise=.06).check(0, 0, 1, 1, 8, 1, .25), '#e83a3a', island=(60, 30))
ax = T.normalized(); sx = ax.cross(Vector((0, 1, 0))).normalized(); sy = ax.cross(sx)
rim = [T - ax * .35 + (sx * math.cos(a) + sy * math.sin(a)) * 1.1 for a in (2 * math.pi * k / 8 for k in range(8))]
skin(c, [rim, [T + ax * .05]])
for i in range(8): tri(c, [rim[i], rim[(i + 1) % 8], (rim[i] + rim[(i + 1) % 8]) / 2 - ax * .1])
t = P.part('towel', Sheet(grad=.1, noise=.1).grid(0, 0, 1, 1, 1, 5, .3, 1, .45).rect(0, 0, 1, .06, -.2).rect(0, .94, 1, 1, -.2), '#3a8ad8', island=(30, 50))
flat(t, [(.3, -1.0, .01), (1.0, -1.05, .01), (1.05, .7, .01), (.35, .75, .01)])
P.finish(describe='beach umbrella with towel, striped eight-panel parasol with a scalloped edge on a slanted pole in the sand, striped towel spread beside it',
         tags=['beach', 'umbrella', 'parasol', 'towel', 'summer', 'holiday', 'resort', 'sand'], solid=[.2, 2.2, .2], made_for='beaches and resorts')
