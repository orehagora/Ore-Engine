# Go-kart: flat floor tray, wedge nose fairing, two side pods, bucket seat, steering wheel on a raked column, engine
# beside the seat, bumper bars, four small fat wheels. Nose at +Y.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('go_kart', tex=(128, 64), budget=(250, 450))
wheels4(P, .56, (-.62, .62), .15, .17, n=8, spokes=4)
b = P.part('body', Sheet(grad=.4, round_=.1).ell(.36, .5, .64, .9, .3).outline(0, 0, 1, 1, -.2, 1), '#e03a2a', island=(50, 40))
skin(b, [yring(.42, (0, .2), .25, .13, 4, sq=.01), yring(.82, (0, .17), .21, .09, 4, sq=.01), yring(1.0, (0, .13), .13, .05, 4, sq=.01)], cap0=FULL, cap1=FULL)   # nose
for sg in (-1, 1): box(b, (sg * .49 - .13, -.42, .06), (sg * .49 + .13, .36, .25), top=FULL)                # side pods
m = P.part('metal', 'metal', '#3a3c42', island=(60, 30), streak=.3)
EN = P.area('metal', (0, 0, .4, 1), Sheet(grad=.3).grid(0, 0, 1, 1, 1, 5, -.3, 1, .4)); MT = (.4, 0, 1, 1)
box(m, (-.34, -.8, .05), (.34, .5, .09), side=MT, top=MT, bottom=MT)                                        # floor tray
box(m, (.08, -.92, .1), (.36, -.6, .42), side=EN, top=EN)                                                   # engine
beam(m, (0, .44, .16), (0, .14, .5), .04, .04, rect=MT)                                                     # steering column
for y in (-.62, .62): beam(m, (-.5, y, .15), (.5, y, .15), .05, .05, rect=MT, caps=(False, False))          # axles
beam(m, (-.5, 1.04, .12), (.5, 1.04, .12), .05, .05, rect=MT); beam(m, (-.55, -.98, .14), (.55, -.98, .14), .05, .05, rect=MT)   # bumpers
s = P.part('seat', 'hide', '#1c1c20', island=(30, 24))
box(s, (-.2, -.48, .09), (.2, -.06, .15), top=FULL)
slab(s, [(-.22, -.44, .12), (.22, -.44, .12), (.25, -.6, .66), (-.25, -.6, .66)], (0, -.05, 0))             # seat back
for sg in (-1, 1): tri(s, [(sg * .22, -.44, .13), (sg * .22, -.1, .13), (sg * .24, -.52, .4)])              # side bolsters
C = Vector((0, .14, .5)); t = Vector((0, -.3, .34)).normalized(); v = t.cross(Vector((1, 0, 0)))
an = [2 * math.pi * k / 8 for k in range(8)]
s.face([C + .14 * (math.cos(a) * Vector((1, 0, 0)) + math.sin(a) * v) for a in an], [(.5 + .4 * math.cos(a), .5 + .4 * math.sin(a)) for a in an])   # steering wheel
P.finish(describe='go-kart, flat floor tray with wedge nose fairing and side pods, bucket seat, steering wheel, engine beside the seat, four small fat wheels',
         tags=['kart', 'go-kart', 'racing', 'vehicle', 'kart racer', 'race', 'drive', 'small car'], solid=[1.3, .6, 2.0],
         made_for='kart racer: the player and rival karts', nose=True)
