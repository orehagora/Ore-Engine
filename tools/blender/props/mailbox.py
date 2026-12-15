# Street mailbox: round-topped steel box on four short legs with cross braces, pull-down letter flap with a handle on
# the sloping front, a label plate below it. Front faces -Y.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('mailbox', tex=(64, 64), budget=(90, 170))
b = P.part('body', Sheet(grad=.3).line(0, .5, 1, .5, -.16, 1), '#2a4aa0', island=(60, 30))
END = P.area('body', (.7, 0, 1, 1), Sheet(grad=.4).outline(.08, .08, .92, .92, -.16, 1)); SIDE = (0, 0, .7, 1)
pr = [(-.26, .32), (.26, .32), (.26, 1.0), (.23, 1.13), (.13, 1.22), (0, 1.25), (-.13, 1.22), (-.23, 1.13), (-.26, 1.0)]
skin(b, [[(-.3, y, z) for y, z in pr], [(.3, y, z) for y, z in pr]], SIDE, cap0=END, cap1=END)
m = P.part('metal', 'metal', '#2a2e36', island=(30, 10), streak=.2)
for x in (-.25, .25):
    for y in (-.21, .21): beam(m, (x, y, 0), (x, y, .34), .05, .05, caps=(False, False))
    beam(m, (x, -.21, .12), (x, .21, .12), .03, .04, caps=(False, False))
f = P.part('flap', Sheet(grad=.3).outline(0, 0, 1, 1, -.25, 1).rect(.1, .1, .9, .22, -.3), '#8a94a8', island=(20, 10))
quad(f, [(-.24, -.28, .8), (.24, -.28, .8), (.24, -.28, 1.0), (-.24, -.28, 1.0)], (0, 0, 1, .6)); quad(f, [(-.24, -.28, 1.0), (.24, -.28, 1.0), (.24, -.25, 1.13), (-.24, -.25, 1.13)], (0, .6, 1, 1))
beam(m, (-.16, -.31, .86), (.16, -.31, .86), .03, .03)                                                        # flap handle
pl = P.part('plate', Sheet(grad=.2).outline(0, 0, 1, 1, -.3, 1).grid(.1, .12, .9, .88, 1, 4, -.3, 1, .4), '#e8e8e0', island=(12, 10))
quad(pl, [(-.17, -.275, .5), (.17, -.275, .5), (.17, -.275, .76), (-.17, -.275, .76)])
P.finish(describe='street mailbox, round-topped steel box on four short braced legs, pull-down letter flap with a handle, label plate on the front',
         tags=['mailbox', 'postbox', 'letterbox', 'mail', 'city', 'street', 'sidewalk', 'breakable'], solid=[.62, 1.25, .56],
         made_for='open world city sidewalks')
