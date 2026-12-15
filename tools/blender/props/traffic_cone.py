# Traffic cone: square chamfered foot, tall cone with two reflective bands (their own part) and a flat cut top.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('traffic_cone', tex=(64, 32), budget=(90, 170))
b = P.part('body', Sheet(grad=.45, round_=.1), '#f06414', island=(50, 30))
s = P.part('stripe', Sheet(grad=.3, noise=.12), '#f4f4f0', island=(30, 10))
rad = lambda z: .135 - (.135 - .028) * (z - .04) / .66
skin(b, [hring((0, 0, 0), .2, n=8, sq=.5), hring((0, 0, .03), .2, n=8, sq=.5), hring((0, 0, .04), .135, n=8)], cap0=FULL)   # foot
for z0, z1, p in ((.04, .26, b), (.26, .38, s), (.38, .47, b), (.47, .56, s), (.56, .7, b)):
    skin(p, [hring((0, 0, z0), rad(z0), n=8), hring((0, 0, z1), rad(z1), n=8)], cap1=FULL if z1 == .7 else None)
P.finish(describe='traffic cone, square foot with cut corners, tall tapered cone with two bands and a flat top',
         tags=['cone', 'traffic cone', 'pylon', 'roadworks', 'city', 'racing', 'track', 'marker', 'street'], solid=[.4, .7, .4],
         made_for='open world city roadworks; racing track markers')
