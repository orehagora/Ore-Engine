# Scroll: a rolled parchment lying on its side, thicker rolled-up ends with a spiral showing on each end face, a
# ribbon tied round the middle with two short tails, and a round wax seal on the ribbon.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
from _rebuild_common import *
P = RProp('scroll', 'pickup', tex=(64, 32), budget=(90, 170))
R = .045; Z = R + .005
S = Sheet(grad=.2, noise=.14, round_=.3).line(.12, 0, .12, 1, -.2, 1).line(.88, 0, .88, 1, -.2, 1)
s = P.part('scroll', S, '#e8d8a8', island=(44, 20))
P.area('scroll', (0, .8, .5, 1), 'endgrain'); P.paint['scroll'][0][0] = [0, 0, 1, .8]
xs = [(-.17, .9), (-.14, 1.0), (-.11, .86), (.11, .86), (.14, 1.0), (.17, .9)]
rings = [xring(x, (0, Z), R * k, None, 8) for x, k in xs]
skin(s, rings, (0, 0, 1, .8))
for r in (rings[0], rings[-1]): flat(s, r, (0, .8, .5, 1))
rb = P.part('ribbon', Sheet(grad=.3, noise=.06).line(0, .5, 1, .5, -.15, 1), '#b02a2a', island=(16, 12))
skin(rb, [xring(-.022, (0, Z), R * .9, None, 8), xring(.022, (0, Z), R * .9, None, 8)], (0, 0, 1, .6))
for sg in (-1, 1): quad(rb, [(sg * .01, -R * .85, .01), (sg * .03, -R * .85, .01), (sg * .07, -R * 1.6, .005), (sg * .04, -R * 1.7, .005)], (0, .6, 1, 1))
se = P.part('seal', Sheet(grad=.3, noise=.08).ell(.25, .25, .75, .75, -.25).ell(.38, .38, .62, .62, .15), '#801818', island=(10, 10), edge=0)
disc(se, (0, -R * .92, Z - .002), .028, (0, -1, .1), n=7)
P.finish(describe='scroll, rolled parchment lying on its side, thicker rolled ends with a spiral on each end face, ribbon tied round the middle with two tails, round wax seal',
         tags=['scroll', 'parchment', 'map', 'letter', 'spell', 'magic', 'quest item', 'fantasy', 'collectible'], solid=None, made_for='any game: a spell, map or quest note', rig='rigid_parts', offcentre=True)   # the ribbon tails lie in front
