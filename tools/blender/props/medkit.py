# Medkit pickup: a chunky first-aid case with rounded edges, a big plus on the lid, a carry handle on top and two clasps.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('medkit', 'pickup', tex=(64, 64), budget=(40, 120))
c = P.part('case', Sheet(grad=.3, noise=.05).rect(.38, .2, .62, .8, .35).rect(.22, .38, .78, .62, .35).line(0, .2, 1, .2, -.25, 1), '#e8e8e8', island=(50, 40))
rr = lambda z, k=1: hring((0, 0, z), .26 * k, .12 * k, 8, sq=.35)
skin(c, [rr(0, .94), rr(.02), rr(.36), rr(.38, .94)], cap0=FULL, cap1=FULL)
cr = P.part('cross', Sheet(grad=.2, noise=.04), '#d82a2a', island=(16, 16))
for y in (-.125, .125):
    sg = 1 if y > 0 else -1
    for a in (((-.04, .08), (.04, .3)), ((-.11, .15), (.11, .23))):
        (x0, z0), (x1, z1) = a; pts = [(x0, y + sg * .004, z0), (x1, y + sg * .004, z0), (x1, y + sg * .004, z1), (x0, y + sg * .004, z1)]
        quad(cr, pts if sg < 0 else [pts[1], pts[0], pts[3], pts[2]])
h = P.part('handle', 'metal', '#3a3c40', island=(14, 14), streak=.2)
tube(h, [((-.1, 0, .37), .02), ((-.08, 0, .45), .02), ((.08, 0, .45), .02), ((.1, 0, .37), .02)], n=4, up=(0, 1, 0))
P.finish(describe='medkit, chunky rounded first-aid case with a big plus on the sides, carry handle on top',
         tags=['medkit', 'health', 'first aid', 'heal', 'pickup', 'shooter', 'survival', 'hospital'], solid=True, rig='none',
         made_for='health pickups in shooters and survival games')
