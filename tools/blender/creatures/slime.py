# Slime: a wobbly drop with a wide sagging base that bulges out over the ground, rising to a soft pointed tip that
# leans back, a glossy highlight painted on its upper front, two big dark oval eyes with bright glints and a small
# open smile. One body (the game squashes it), eyes and mouth as discs just proud of the surface; faces -Y.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
from _rebuild_common import *
P = RProp('slime', 'enemy', tex=(128, 64), budget=(300, 600))
N = 16
# u runs back (0) -> +X -> front (.5) -> -X; the highlight sits up the front-left (viewer's right on the island = left)
S = Sheet(grad=.25, noise=.05, round_=0).ell(.5, .55, .68, .85, .32).ell(.54, .62, .6, .76, .25).rect(0, 0, 1, .08, -.2)
b = P.part('body', S, '#4ec04a', island=(70, 44))
# (z, radius x, radius y, lean back): flat underside, a bulge over the ground, then a cone-ish dome to the tip
prof = [(0.0, .30, .26, 0), (.03, .40, .35, 0), (.09, .44, .38, 0), (.16, .43, .37, .01), (.20, .41, .355, .015), (.24, .38, .33, .02), (.32, .30, .26, .04), (.36, .25, .22, .055),
        (.40, .2, .18, .07), (.47, .11, .1, .1), (.52, .04, .04, .13)]
rings = [hring((0, dy, z), rx, ry, N, mul=[1 + .04 * math.sin(k * 2.1 + j) for k in range(N)]) for j, (z, rx, ry, dy) in enumerate(prof)] + [[Vector((0, .15, .545))]]
skin(b, rings, FULL, cap0=(.02, .02, .2, .2))
# front surface: the ring at z .2 has the front (-Y) at about -.35 * .97
ey = P.part('eyes', Sheet(grad=.3, noise=.03).ell(.3, .55, .5, .8, .9), '#141c18', parent='body', island=(12, 12), edge=0)
for sg in (-1, 1): disc(ey, (sg * .11, -.318, .23), .05, (sg * .35, -1, .15), n=8, ry=.072)
mo = P.part('mouth', Sheet(grad=.3, noise=.03), '#3a141a', parent='body', island=(8, 8), edge=0)
mp = [(-.06, -.362, .13), (.06, -.362, .13), (.04, -.367, .095), (0, -.369, .085), (-.04, -.367, .095)]
mo.face(mp, [(0, 1), (1, 1), (.8, .3), (.5, 0), (.2, .3)])
gt = P.part('glint', Sheet(grad=.2, noise=.03), '#ffffff', parent='body', island=(6, 6), edge=0)
for sg in (-1, 1): disc(gt, (sg * .11 + .018, -.33, .255), .017, (sg * .35, -1, .15), n=5)
P.finish(describe='slime, wobbly drop with a wide sagging base bulging over the ground rising to a soft pointed tip leaning back, glossy highlight, two big oval eyes with glints, small open smile',
         tags=['slime', 'blob', 'jelly', 'goo', 'ooze', 'cute', 'dungeon', 'forest', 'monster', 'enemy'], solid=[.85, .5, .75],
         made_for='any level: the first easy enemy', rig='rigid_parts')
