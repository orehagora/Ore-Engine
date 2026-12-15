# Round hay bale lying on its side: a fat drum with rounded shoulders, two twine bands round it, rolled spiral ends.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('hay_bale', 'prop', tex=(64, 64), budget=(90, 170))
R, HW, n = .62, .6, 12
h = P.part('hay', 'thatch', '#d8b860', island=(64, 40), rows=6, ops=Sheet().line(.3, 0, .3, 1, -.35, 1.4).line(.7, 0, .7, 1, -.35, 1.4).ops)
rings = [xring(x, (0, R), r, n=n) for x, r in ((-HW, R * .82), (-HW + .08, R * .97), (0, R), (HW - .08, R * .97), (HW, R * .82))]
skin(h, rings)
e = P.part('ends', 'endgrain', '#c8a850', island=(26, 26))
for x in (-HW, HW):
    rg = xring(x, (0, R), R * .82, n=n); disc  # same corners as the drum's end ring
    e.face(rg, [(.5 + .5 * (q.y) / (R * .82), .5 + .5 * (q.z - R) / (R * .82)) for q in rg])
P.finish(describe='round hay bale lying on its side, fat drum with rounded shoulders, two twine bands, rolled spiral ends',
         tags=['hay', 'hay bale', 'straw', 'bale', 'farm', 'field', 'cosy', 'harvest', 'countryside'], solid=True, made_for='farm fields and barnyards')
