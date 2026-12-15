# Cannon: a long iron barrel with reinforcing rings and a knob at the back on a wooden carriage with four small
# solid wheels, a stack of three cannonballs beside it.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('cannon', 'prop', tex=(64, 64), budget=(90, 200))
b = P.part('barrel', 'metal', '#3a3634', island=(40, 30), streak=.3)
tube(b, [((0, .6, .55), .03), ((0, .55, .55), .15), ((0, .35, .55), .17), ((0, -.6, .6), .11), ((0, -.65, .6), .13), ((0, -.72, .6), .12)], n=6, cap1=(0, 0, .2, .2))
c = P.part('carriage', 'planks', '#7a5030', island=(40, 30), n=2, dir='h', nails=True)
for x in (-.2, .2): slab(c, [(x, .5, .2), (x, -.4, .2), (x, -.3, .45), (x, .2, .6), (x, .5, .5)], (.06 if x > 0 else -.06, 0, 0))
pbox(c, (-.2, -.35, .2), (.2, .45, .26))
wh = P.part('wheels', 'endgrain', '#5a3a20', island=(20, 20))
for x in (-.3, .3):
    for y in (-.25, .35): skin(wh, [xring(x - .04, (y, .14), .14, n=6), xring(x + .04, (y, .14), .14, n=6)], cap0=FULL, cap1=FULL)
cb = P.part('balls', 'metal', '#2a2a2e', island=(16, 16), streak=.1)
for x, y, z in ((.55, -.1, .08), (.68, .04, .08), (.6, -.03, .2)): ball(cb, (x, y, z - .08), .08, n=4, rows=2)
P.finish(describe='cannon, long iron barrel with reinforcing rings and a knob on a wooden carriage with four small wheels, three cannonballs stacked beside it',
         tags=['cannon', 'pirate', 'ship', 'artillery', 'fort', 'weapon', 'naval', 'medieval'], solid=[.8, .8, 1.4], made_for='pirate ships, forts and harbour walls')
