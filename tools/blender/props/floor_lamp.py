# Floor lamp: weighted round foot, slim pole with a collar, a tapered drum shade wider at the bottom on three
# spider arms (glow part), a small finial above it and a pull cord with a bead.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('floor_lamp', 'prop', tex=(32, 64), budget=(90, 170))
m = P.part('metal', Sheet(grad=.2, round_=.4, noise=.08, streak=.2).line(0, .06, 1, .06, .2, 1), '#3a3c42', island=(16, 64))
lathe(m, [(0, .17), (.025, .17), (.05, .06), (.08, .02), (1.0, .018), (1.03, .03), (1.06, .018), (1.5, .016), (1.6, .016), (1.63, .03), (1.67, 0)], n=6)
for k in range(3): a = 2 * math.pi * k / 3; beam(m, (0, 0, 1.5), (math.sin(a) * .15, math.cos(a) * .15, 1.56), .012, .012, caps=(False, False))
quad(m, [(.1, -.105, 1.12), (.112, -.105, 1.12), (.112, -.105, 1.3), (.1, -.105, 1.3)], (.4, .3, .6, .7)); ball(m, (.106, -.105, 1.1), .02, n=4, rows=2, rect=(.3, 0, .7, .08))
g = P.part('glow_shade', Sheet(grad=-.35, noise=.08).line(0, .06, 1, .06, -.25, 1).line(0, .95, 1, .95, -.25, 1).grid(0, .08, 1, .93, 8, 1, .06, .9, 1), '#ffe4a8', island=(40, 20))
lathe(g, [(1.25, .23), (1.57, .15)], n=8)
P.finish(describe='floor lamp, weighted round foot, slim pole with a collar, tapered drum shade wider at the bottom on three spider arms, small finial, pull cord with a bead',
         tags=['floor lamp', 'standing lamp', 'lamp', 'light', 'shade', 'living room', 'bedroom', 'floor'], solid=None, made_for='streamer room template')
