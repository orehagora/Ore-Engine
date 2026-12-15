# Traffic light: pole with a flared foot, tall dark housing, three round lamps (each its own glowing part so the
# game can switch them) under little visors, a push-button box. Lamps face -Y.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('traffic_light', tex=(64, 64), budget=(90, 170))
m = P.part('metal', 'metal', '#3c4046', island=(16, 60), streak=.3)
lathe(m, [(0, .17), (.12, .17), (.2, .08), (2.5, .07)], n=8)
box(m, (-.08, -.15, 1.1), (.08, -.06, 1.32), top=FULL)
h = P.part('housing', Sheet(grad=.3).outline(0, 0, 1, 1, -.2, 1), '#1e2024', island=(30, 40))
box(h, (-.2, -.17, 2.45), (.2, .17, 3.62), top=FULL, bottom=FULL)
an = [2 * math.pi * k / 6 for k in range(6)]
for nm, z, tint in (('glow_red', 3.33, '#ff2a1a'), ('glow_amber', 3.04, '#ffb000'), ('glow_green', 2.75, '#20e060')):
    p = P.part(nm, Sheet(grad=.3, noise=.05).ell(.2, .5, .6, .9, .2), tint, island=(10, 10))
    p.face([(.11 * math.sin(a), -.185, z + .11 * math.cos(a)) for a in an], [(.5 + .5 * math.sin(a), .5 + .5 * math.cos(a)) for a in an])
    quad(h, [(-.13, -.17, z + .13), (.13, -.17, z + .13), (.13, -.34, z + .1), (-.13, -.34, z + .1)])       # visor
    for sg in (-1, 1): tri(h, [(sg * .13, -.17, z + .13), (sg * .13, -.34, z + .1), (sg * .13, -.17, z - .02)])
P.finish(describe='traffic light signal, pole with flared foot, tall housing with three round lamps stacked under small visors, push-button box',
         tags=['traffic light', 'signal', 'stoplight', 'city', 'road', 'crossing', 'junction', 'street'], solid=[.4, 3.6, .4],
         made_for='open world city junctions; start lights for street races', offcentre=True)
