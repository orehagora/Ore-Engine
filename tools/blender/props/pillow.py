# Pillow lying flat: a plump rectangle, thickest in the middle and thinning to pinched corners, a piped seam round
# its edge, a soft dent in the top and a few creases.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('pillow', 'prop', tex=(64, 64), budget=(90, 170))
HX, HY, T = .3, .2, .075
# cross-sections along X (xring: corner 0 at the bottom, the middle corner at the top): u .25 and .75 are the seam
S = Sheet(grad=0, noise=.08, round_=0).line(0, .25, 1, .25, -.3, 1.5).line(0, .75, 1, .75, -.3, 1.5).line(0, .24, 1, .24, .2, 1).line(0, .76, 1, .76, .2, 1)
S.line(.3, .4, .45, .6, -.15, 1).line(.6, .58, .72, .44, -.15, 1).ell(.38, .42, .62, .58, -.08)
f = P.part('fabric', S, '#e8e0f0', island=(60, 44))
N = 10
def sec(x):
    t = abs(x) / HX; w = HY * (1 - .16 * t ** 4); h = T * (1 - t ** 2.2) ** .6 + .004
    r = []
    for k in range(N):
        a = 2 * math.pi * k / N; s_, c_ = math.sin(a), -math.cos(a)
        r.append(Vector((x, w * math.copysign(abs(s_) ** .55, s_), h + h * math.copysign(abs(c_) ** .9, c_) * (1 - .25 * (abs(s_) > .9)))))
    return r
xs = [-HX, -.27, -.2, -.1, 0, .1, .2, .27, HX]
rings = [sec(x) for x in xs]
rings[0] = [Vector((-HX, q.y * .82, T * .2 + .004)) for q in rings[0]]; rings[-1] = [Vector((HX, q.y * .82, T * .2 + .004)) for q in rings[-1]]
skin(f, rings, (0, 0, 1, 1))
for r in (rings[0], rings[-1]): flat(f, r, (.4, .4, .6, .6))
P.finish(describe='plump pillow lying flat, thickest in the middle thinning to pinched corners, piped seam round the edge, soft dent and creases on top',
         tags=['pillow', 'cushion', 'bed', 'sofa', 'soft', 'bedroom', 'living room', 'decoration', 'surface'], solid=None, made_for='streamer room template')
