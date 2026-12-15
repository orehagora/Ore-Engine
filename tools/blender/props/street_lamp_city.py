# Modern street light: flanged base, tall tapered steel pole, arm reaching out over the road (-Y), flat lamp head
# with a glowing panel underneath. Origin at the pole.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('street_lamp_city', tex=(64, 64), budget=(90, 170))
m = P.part('metal', 'metal', '#5a6068', island=(16, 80), streak=.3)
lathe(m, [(0, .2), (.1, .2), (.16, .11), (1.0, .09), (6.0, .055)], n=6)
pts = [(0, 0, 5.9), (0, -.45, 6.35), (0, -1.2, 6.5), (0, -1.9, 6.45)]
for a, b in zip(pts, pts[1:]): beam(m, a, b, .08, .08, caps=(False, False))
skin(m, [[(-.08, -1.85, 6.4), (.08, -1.85, 6.4), (.08, -1.85, 6.5), (-.08, -1.85, 6.5)], [(-.18, -2.1, 6.36), (.18, -2.1, 6.36), (.18, -2.1, 6.5), (-.18, -2.1, 6.5)],
         [(-.18, -2.75, 6.36), (.18, -2.75, 6.36), (.14, -2.75, 6.46), (-.14, -2.75, 6.46)]], cap1=FULL)        # lamp head
g = P.part('glow_light', lens_sheet(4), '#fff2c8', island=(20, 8))
box(g, (-.14, -2.7, 6.32), (.14, -2.12, 6.36), bottom=FULL)
P.finish(describe='modern street light, flanged base, tall tapered pole, curved arm reaching out to one side, flat lamp head with a light panel underneath',
         tags=['street lamp', 'street light', 'lamp post', 'light', 'city', 'road', 'night', 'pole', 'highway'], solid=[.4, 6.5, .4],
         made_for='open world city streets', offcentre=True)
