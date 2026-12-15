# Checkered flag on a pole: weighted round foot, slim pole with a ball finial, a waving checkered flag near the top.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('checkered_flag', tex=(64, 64), budget=(90, 170))
m = P.part('metal', 'metal', '#b0b4ba', island=(16, 70), streak=.3)
lathe(m, [(0, .22), (.05, .22), (.09, .06), (.14, .03), (2.9, .025)], n=6)
lathe(m, [(2.88, 0), (2.92, .05), (2.98, .05), (3.02, 0)], n=6)
f = P.part('flag', Sheet(grad=.15, noise=.05).check(0, 0, 1, 1, 6, 4, .34), '#f4f4f4', island=(60, 40), edge=0)
rows = []
for j in range(4):
    z = 2.0 + j * .28
    rows.append([Vector((.03 + i * .3, .13 * math.sin(i * 1.3 + j * .35) * (i / 4) ** .6, z - .05 * i * (1 - j / 3) * .5)) for i in range(5)])
skin(f, rows, closed=False, us=[i / 4 for i in range(5)], vs=[j / 3 for j in range(4)])
P.finish(describe='checkered flag on a pole, weighted round foot, slim pole with a ball finial, waving checkered flag near the top',
         tags=['flag', 'checkered flag', 'finish', 'finish line', 'racing', 'race', 'kart', 'track', 'goal', 'pole'], solid=[.44, 3.0, .44],
         made_for='racing and kart tracks: finish line marker, goal', offcentre=True)
