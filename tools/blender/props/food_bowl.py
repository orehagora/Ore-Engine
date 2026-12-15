# Food bowl pickup: a round wooden bowl on a foot ring, heaped with steaming stew, a spoon resting across the rim.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('food_bowl', 'pickup', tex=(64, 64), budget=(40, 120))
b = P.part('bowl', 'planks', '#a8784a', island=(40, 30), n=6, nails=False)
lathe(b, [(0, .07), (.03, .1), (.14, .19), (.14, .17), (.06, .12)], n=8, cap0=FULL)
s = P.part('stew', Sheet(grad=0, noise=.14).ell(.2, .2, .4, .4, .25).ell(.55, .5, .75, .7, .25).ell(.4, .62, .52, .76, -.2), '#b85a28', island=(24, 24))
lathe(s, [(.12, .17), (.15, .1), (.17, 0)], n=8)
sp = P.part('spoon', 'metal', '#c8ccd0', island=(14, 14), streak=.1)
beam(sp, (-.05, 0, .17), (.26, .05, .2), .02, .012)
ball(sp, (-.06, 0, .17), .04, .03, .015, n=5, rows=2)
P.finish(describe='food bowl, round wooden bowl on a foot ring heaped with stew, a spoon resting across the rim',
         tags=['food', 'bowl', 'stew', 'soup', 'meal', 'health', 'pickup', 'survival', 'cooking'], solid=True, rig='none',
         made_for='food pickups in survival and RPG games')
