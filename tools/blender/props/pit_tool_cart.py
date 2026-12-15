# Pit-stop tool cart: a drawer cabinet on four castors, a tray top with a raised lip, a push handle on one end, an
# air bottle and a wheel gun lying in the tray. Drawers face -Y.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('pit_tool_cart', tex=(64, 64), budget=(90, 170))
D = Sheet(grad=.3)
for i in range(4): D.outline(.04, .04 + i * .24, .96, .24 + i * .24, -.26, 1); D.rect(.3, .17 + i * .24, .7, .2 + i * .24, .25)
b = P.part('body', Sheet(grad=.35).outline(0, 0, 1, 1, -.12, 1), '#c82820', island=(50, 40))
FR = P.area('body', (0, 0, .5, 1), D); PLN = (.5, 0, 1, 1)
box(b, (-.5, -.3, .16), (.5, .3, .95), side=PLN, skip='f', bottom=PLN); quad(b, [(-.5, -.3, .16), (.5, -.3, .16), (.5, -.3, .95), (-.5, -.3, .95)], FR)
t = P.part('tray', 'metal', '#3a3d42', island=(40, 30), streak=.2)
skin(t, [hring((0, 0, .95), .54, .34, n=4, sq=.01), hring((0, 0, 1.03), .54, .34, n=4, sq=.01), hring((0, 0, 1.03), .5, .3, n=4, sq=.01), hring((0, 0, .97), .5, .3, n=4, sq=.01)], cap1=FULL)
for sg in (-1, 1):
    beam(t, (.5, sg * .24, .8), (.72, sg * .24, 1.05), .03, .03, caps=(False, False))                       # handle arms
    for y in (-.22, .22): box(t, (sg * .4 - .04, y - .07, 0), (sg * .4 + .04, y + .07, .16))                # castors
beam(t, (.72, -.26, 1.05), (.72, .26, 1.05), .04, .04)
g = P.part('bottle', Sheet(grad=.5, round_=.2).line(0, .7, 1, .7, -.2, 1), '#e8c020', island=(24, 24))
lathe(g, [(.97, .1), (1.3, .1), (1.38, .04), (1.44, .04)], n=6, c=(-.3, .08), cap1=FULL)                    # air bottle
beam(t, (.25, -.12, 1.02), (-.02, -.12, 1.02), .09, .09); beam(t, (.2, -.12, 1.0), (.26, -.12, .99), .05, .14)   # wheel gun body
P.finish(describe='pit-stop tool cart, drawer cabinet on four castors with a lipped tray top, push handle on one end, air bottle and wheel gun in the tray',
         tags=['tool cart', 'pit stop', 'toolbox', 'trolley', 'garage', 'racing', 'pit lane', 'mechanic', 'workshop'], solid=[1.1, 1.05, .7],
         made_for='racing pit lanes and garages', offcentre=True)
