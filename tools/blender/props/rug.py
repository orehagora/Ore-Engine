# Rug: a flat rectangle with a wide border round a patterned field (a big diamond medallion and four corner
# diamonds), one corner curled up, and a fringe of separate tassels on the two short ends.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('rug', 'prop', tex=(64, 64), budget=(90, 170))
HX, HY, T, BD = .8, .5, .012, .09; B = (-HX, -HY, HX, HY)
tr = P.part('trim', Sheet(B, grad=0, noise=.16).outline(-HX + .02, -HY + .02, HX - .02, HY - .02, .2, 1).outline(-HX + .05, -HY + .05, HX - .05, HY - .05, -.2, 1), '#7a2430', island=(50, 32))
O = [Vector(q) for q in ((-HX, -HY, T), (HX, -HY, T), (HX, HY, T), (-HX, HY, T))]; I = [Vector(q) for q in ((-HX + BD, -HY + BD, T), (HX - BD, -HY + BD, T), (HX - BD, HY - BD, T), (-HX + BD, HY - BD, T))]
O[1] = Vector((HX - .05, -HY + .04, .09)); C1, C2 = Vector((HX - .22, -HY, T)), Vector((HX, -HY + .2, T))      # the front right corner curls up
for i in range(4): proj(tr, [O[i], O[(i + 1) % 4], I[(i + 1) % 4], I[i]], FULL, B, (0, 1))
proj(tr, [C1, O[1], C2], FULL, B, (0, 1)); skin(tr, [[q - Vector((0, 0, T)) for q in (O[0], C1, C2, O[2], O[3])], [O[0], C1, C2, O[2], O[3]]], (0, 0, 1, .06), vs=[0, 1])
fs = Sheet((-HX + BD, -HY + BD, HX - BD, HY - BD), grad=0, noise=.18).poly([(-.42, 0), (0, .3), (.42, 0), (0, -.3)], .25).poly([(-.27, 0), (0, .19), (.27, 0), (0, -.19)], -.22).poly([(-.1, 0), (0, .08), (.1, 0), (0, -.08)], .3)
for sx in (-1, 1):
    for sy in (-1, 1): fs.poly([(sx * .56, sy * .3), (sx * .62, sy * .24), (sx * .56, sy * .18), (sx * .5, sy * .24)], .25)
fa = P.part('fabric', fs, '#b8943a', island=(60, 36)); quad(fa, [q + Vector((0, 0, .001)) for q in I])
fr = P.part('fringe', Sheet(grad=0, noise=.1).line(.5, 0, .5, 1, -.25, 1), '#e8dcc0', island=(8, 16)); rnd = random.Random(3); n = 18
for sg in (-1, 1):
    for i in range(n): y = -HY + (i + .5) * 2 * HY / n; blade(fr, (sg * HX, y, .004), (sg * (HX + .09), y + rnd.uniform(-.02, .02), .002), .05, at=.3)
P.finish(describe='rug, flat rectangle with a wide border round a patterned field with a big diamond medallion and four corner diamonds, one corner curled up, fringe of tassels on the two short ends',
         tags=['rug', 'carpet', 'mat', 'floor covering', 'living room', 'bedroom', 'decoration', 'floor'], solid=None, made_for='streamer room template')
