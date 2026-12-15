# Motorbike: two wheels in line (wheel_F, wheel_R), tank and tail fairing, engine block, raked fork, handlebar,
# seat, exhaust, head and tail lamp. Nose at +Y.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('motorbike', tex=(128, 64), budget=(250, 450))
wheel(P, 'wheel_F', 0, .74, .33, .13, n=12, spokes=6); wheel(P, 'wheel_R', 0, -.72, .33, .16, n=12, owner='wheel_F')
b = P.part('body', Sheet(grad=.5, round_=.1).line(0, .5, 1, .5, .14, 1).line(.5, 0, .5, 1, -.2, 1), '#b82020', island=(50, 40))
skin(b, [yring(-1.02, (0, .86), .05, .03, 8), yring(-.75, (0, .82), .13, .07, 8), yring(-.3, (0, .76), .15, .08, 8), yring(-.05, (0, .82), .17, .16, 8),
         yring(.28, (0, .88), .18, .17, 8), yring(.5, (0, .86), .1, .11, 8)], cap0=FULL, cap1=FULL)             # tail, seat base, tank
box(b, (-.11, .62, .6), (.11, .86, .66), top=FULL)                                                          # front mudguard
s = P.part('seat', 'hide', '#1c1c20', island=(24, 12)); box(s, (-.13, -.72, .82), (.13, -.1, .9), top=FULL)
m = P.part('metal', 'metal', '#3a3c42', island=(60, 30), streak=.3)
EN = P.area('metal', (0, 0, .5, 1), Sheet(grad=.3).grid(0, 0, 1, 1, 1, 6, -.3, 1, .4)); MT = (.5, 0, 1, 1)
box(m, (-.16, -.3, .28), (.16, .32, .68), side=EN, top=EN, bottom=EN)                                       # engine
for sg in (-1, 1):
    beam(m, (sg * .1, .52, 1.02), (sg * .1, .74, .33), .05, .05, rect=MT)                                   # fork
    beam(m, (sg * .1, -.2, .42), (sg * .1, -.72, .33), .05, .07, rect=MT)                                   # swing arm
beam(m, (-.36, .5, 1.06), (.36, .5, 1.06), .05, .05, rect=MT)                                               # handlebar
beam(m, (.19, .1, .32), (.2, -.95, .44), .09, .09, rect=MT, w1=.12)                                         # exhaust
h = P.part('glow_head', lens_sheet(2), '#fff3c0', island=(10, 10))
an = [2 * math.pi * k / 6 for k in range(6)]
h.face([(.1 * math.sin(a), .612, .91 + .1 * math.cos(a)) for a in an], [(.5 + .5 * math.sin(a), .5 + .5 * math.cos(a)) for a in an])
box(m, (-.1, .5, .82), (.1, .6, 1.0), side=MT, top=MT)                                                      # lamp housing
t = P.part('glow_tail', lens_sheet(1), '#e02a1c', island=(8, 6)); quad(t, [(-.07, -1.03, .83), (.07, -1.03, .83), (.07, -1.03, .9), (-.07, -1.03, .9)])
P.finish(describe='motorbike, two spoked wheels in line, tank and tail fairing, engine block, raked front fork, wide handlebar, seat and side exhaust',
         tags=['motorbike', 'motorcycle', 'bike', 'vehicle', 'city', 'racing', 'drive', 'open world', 'two wheels'], solid=[.75, 1.1, 2.15],
         made_for='open world city: fast drivable bike', nose=True)
