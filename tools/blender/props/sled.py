# Sled: a wooden slat deck on two bent runners curling up at the front, a crossbar and a pull rope.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('sled', 'prop', tex=(64, 64), budget=(60, 170))
d = P.part('deck', 'planks', '#b8885a', island=(40, 30), n=4, dir='h', nails=True)
pbox(d, (-.25, -.55, .2), (.25, .45, .24))
r = P.part('runner', 'metal', '#8a2a22', island=(20, 40), streak=.2)
for x in (-.22, .22):
    tube(r, [((x, .5, .02), .02), ((x, -.5, .02), .02), ((x, -.7, .1), .02), ((x, -.75, .28), .02), ((x, -.62, .34), .02)], n=4)
    for y in (-.4, 0, .35): beam(r, (x, y, .02), (x, y, .2), .03, .03, caps=(False, False))
beam(d, (-.3, -.7, .3), (.3, -.7, .3), .05, .05)
ro = P.part('rope', 'rope', '#c8a870', island=(14, 20))
tube(ro, [((-.2, -.7, .3), .012), ((0, -1.1, .05), .012), ((.2, -.7, .3), .012)], n=3)
P.finish(describe='sled, wooden slat deck on two bent runners curling up at the front, a crossbar and a pull rope',
         tags=['sled', 'sledge', 'toboggan', 'snow', 'winter', 'christmas', 'vehicle'], solid=True, made_for='snow and winter levels')
