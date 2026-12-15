# Scroll case pickup: a leather tube lying on its side with metal end caps and two bands, a carry strap looped over it,
# one cap pulled open with the rolled scroll edge showing.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('scroll_case', 'pickup', tex=(64, 64), budget=(40, 120))
R, L = .07, .25
t = P.part('tube', 'hide', '#7a4a28', island=(30, 30))
skin(t, [xring(-L, (0, R), R, n=7), xring(L - .04, (0, R), R, n=7)])
m = P.part('metal', 'metal', '#c8a050', island=(24, 20), streak=.1)
for x0, x1 in ((-L - .03, -L + .03), (-.08, -.05), (.06, .09)): skin(m, [xring(x0, (0, R), R * 1.08, n=7), xring(x1, (0, R), R * 1.08, n=7)])
rg = xring(-L - .03, (0, R), R * 1.08, n=7); m.face(rg[::-1], [(.5, .5)] * 7)
c = P.part('scroll', 'endgrain', '#e8dcb8', island=(14, 14))
rg2 = xring(L - .04, (0, R), R * .85, n=7); c.face(rg2, [(.5 + .5 * (q.y) / (R * .85), .5 + .5 * (q.z - R) / (R * .85)) for q in rg2])
st = P.part('strap', 'hide', '#3a2418', island=(16, 10))
pts = [Vector((-.15, 0, R)) + Vector((0, R * 1.1 * math.sin(a), R * 1.1 * math.cos(a))) for a in (2 * math.pi * k / 7 for k in range(7))]
tube(st, [(q, .012) for q in pts + pts[:1]], n=3)
P.finish(describe='scroll case, leather tube lying on its side with metal end caps and bands, carry strap round it, one end open showing the rolled scroll',
         tags=['scroll case', 'scroll', 'map', 'document', 'quest item', 'pickup', 'rpg', 'tube'], solid=True, rig='none',
         made_for='quest item and map pickups in RPGs')
