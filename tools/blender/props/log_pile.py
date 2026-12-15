# Log pile: six cut logs stacked three, two, one between two pairs of stakes driven into the ground, cut ends showing.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('log_pile', 'prop', tex=(64, 64), budget=(90, 170))
w = P.part('wood', 'bark', '#6a4a30', island=(50, 50), round_=.3); EN = (0, .78, 1, 1); P.area('wood', EN, 'endgrain'); SD = (0, 0, 1, .78)
r = .15; L = .8; rnd = random.Random(3)
for row, k in ((0, 3), (1, 2), (2, 1)):
    for i in range(k):
        y = (i - (k - 1) / 2) * 2 * r * 1.02; z = r + row * r * 1.72; dx = rnd.uniform(-.06, .06); rr = r * rnd.uniform(.9, 1.05)
        rings = [xring(x, (y, z), rr, n=6) for x in (-L + dx, L + dx)]
        skin(w, rings, SD); [w.face(rg, [uvmap(EN, .5 + .5 * (q.y - y) / rr, .5 + .5 * (q.z - z) / rr) for q in rg]) for rg in rings]
s = P.part('stake', 'bark', '#7a5a3a', island=(14, 30))
for x in (-.55, .55):
    for sg in (-1, 1): tube(s, [((x, sg * .5, 0), .045), ((x, sg * .52, .8), .04), ((x, sg * .52, .88), 0)], n=4)
P.finish(describe='log pile, six cut logs stacked three two one between pairs of upright stakes, round cut ends with growth rings',
         tags=['logs', 'log pile', 'firewood', 'woodpile', 'wood', 'survival', 'camp', 'lumber', 'resource'], solid=True, made_for='survival camps, lumber yards and farms')
