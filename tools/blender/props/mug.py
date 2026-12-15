# Mug: straight wall with a bevelled foot and a rounded lip, a real inside with the drink a little below the rim,
# a painted band round the middle and a big ear handle.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('mug', 'prop', tex=(64, 32), budget=(90, 170))
OUT, INS = (0, 0, .75, 1), (.75, 0, 1, 1)
c = P.part('ceramic', Sheet(grad=.25, noise=.06).rect(0, .38, 1, .62, -.22).line(0, .38, 1, .38, .2, 1).line(0, .62, 1, .62, .2, 1).ell(.4, .7, .47, .92, .3), '#e8e4dc', island=(60, 28))
P.paint['ceramic'][0][0] = list(OUT); P.area('ceramic', INS, Sheet(grad=-.4, noise=.06))
N = 10
lathe(c, [(0, .034), (.006, .04), (.094, .042), (.1, .04)], n=N, rect=OUT, cap0=sub(OUT, .4, 0, .6, .1)); lathe(c, [(.1, .04), (.099, .036), (.082, .035)], n=N, rect=INS)
d = P.part('drink', Sheet(grad=0, noise=.1).ell(.15, .15, .85, .85, .12).ell(.3, .55, .5, .75, .25), '#4a2c18', island=(14, 14), edge=0); disc(d, (0, 0, .083), .0355, (0, 0, 1), n=N)
tube(c, [((.04, 0, .082), .008, .011), ((.066, 0, .084), .008, .011), ((.08, 0, .058), .008, .011), ((.072, 0, .03), .008, .011), ((.04, 0, .022), .008, .011)], n=4, up=(0, 1, 0), rect=sub(OUT, .1, .7, .3, 1))
P.finish(describe='mug, straight wall with a bevelled foot and rounded lip, hollow inside with the drink a little below the rim, band round the middle, big ear handle',
         tags=['mug', 'cup', 'coffee', 'tea', 'drink', 'desk', 'kitchen', 'surface'], solid=None, made_for='streamer room template', offcentre=True)
