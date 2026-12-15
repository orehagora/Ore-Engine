# Old town street lamp: stepped foot, slim post, a ladder bar under the head, a four-sided lantern
# wider at the top (glow part) under a peaked hood with a finial.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('street_lamp', 'level_piece', tex=(32, 64), budget=(90, 170))
m = P.part('metal', Sheet(grad=.25, round_=.35, noise=.1, streak=.2).line(0, .1, 1, .1, -.2, 1).line(0, .16, 1, .16, .15, 1), '#2e3238', island=(20, 64))
lathe(m, [(0, .2), (.08, .2), (.12, .13), (.42, .1), (.5, .055), (2.55, .04), (2.6, .08), (2.66, .08), (2.74, .13)], n=6)
beam(m, (-.3, 0, 2.42), (.3, 0, 2.42), .04, .04, (0, .9, 1, 1))
g = P.part('glow_glass', Sheet(grad=-.2, noise=.06).grid(0, 0, 1, 1, 4, 1, .12, .8, .86).line(0, .5, 1, .5, -.3, 1), '#ffd870', island=(24, 14))
lathe(g, [(2.74, .12), (3.12, .19)], n=4, sq=.3)
lathe(m, [(3.12, .25), (3.17, .25), (3.3, .08), (3.36, .08), (3.46, 0)], n=4, sq=.3, rect=(0, .9, 1, 1), cap0=(0, .9, 1, 1))
P.finish(describe='old town street lamp, stepped foot, slim post, ladder bar under the head, four-sided lantern wider at the top under a peaked hood with a finial',
         tags=['street lamp', 'lamp post', 'lantern', 'light', 'town', 'village', 'street', 'night'], solid=[.4, 3.4, .4], made_for='town and village streets, park paths')
