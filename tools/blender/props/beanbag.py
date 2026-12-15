# Beanbag: a slouched teardrop sack, wide and round at the bottom, its front sagging into a deep seat dent, the top
# folded over towards the back, panel seams running up to the top and a carry loop at the back.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('beanbag', 'prop', tex=(64, 64), budget=(150, 250))
N = 12
S = Sheet(grad=.15, noise=.08).ell(.28, .4, .72, .86, -.06).ell(.32, .46, .68, .8, -.11).ell(.36, .52, .64, .74, -.16).ell(.4, .57, .6, .69, -.2).ell(-.2, .6, .2, 1, .15).ell(.8, .6, 1.2, 1, .15)   # shadowed seat dent at the front, lit top at the back
for k in range(6): S.line(k / 6 + 1 / 12, .04, k / 6 + 1 / 12, .96, -.22, 1)   # panel seams between the corners
f = P.part('fabric', 'fabric', '#c8562c', island=(70, 60), flatness=.5, strength=.6, ops=S.ops)
# (z, radius, how far the ring sits back, front dent: share pushed in, how far the front sags down)
prof = [(.0, .4, 0, 0, 0), (.08, .47, 0, 0, 0), (.2, .48, .0, .03, 0), (.34, .43, .05, .3, .08), (.48, .36, .1, .5, .24), (.6, .28, .16, .55, .3), (.68, .16, .22, .25, .12)]
def ring(z, r, dy, dent, sag):
    out = []
    for k in range(N):
        a = 2 * math.pi * (k + .5) / N; fr = max(0.0, -math.cos(a)) ** 1.5    # 1 at the very front
        out.append(Vector((r * (1 - dent * fr) * math.sin(a), dy + r * (1 - dent * fr) * math.cos(a), z - sag * fr)))
    return out
rings = [ring(*p) for p in prof] + [[Vector((0, .24, .67))]]
skin(f, rings, FULL, cap0=(.3, .3, .7, .7))
lp = P.part('loop', Sheet(grad=.2, noise=.06).line(0, .5, 1, .5, -.2, 1), '#2a2a2e', island=(10, 6))
beam(lp, (-.07, .41, .44), (.07, .41, .44), .025, .05, up=(0, 1, 0), caps=(False, False))
beam(lp, (-.07, .4, .44), (-.07, .44, .38), .02, .05, caps=(False, False)); beam(lp, (.07, .4, .44), (.07, .44, .38), .02, .05, caps=(False, False))
P.finish(describe='beanbag chair, slouched teardrop sack, wide round bottom, front sagging into a deep seat dent, top folded towards the back, panel seams, carry loop at the back',
         tags=['beanbag', 'bean bag', 'chair', 'seat', 'cushion', 'lounge', 'bedroom', 'living room', 'floor'], solid=None, made_for='streamer room template')
