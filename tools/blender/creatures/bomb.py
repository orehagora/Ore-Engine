# Bomb: a round iron ball with a riveted seam band and a highlight, a metal collar on top, a curling fuse and a
# glowing star-shaped spark at its tip.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
from _rebuild_common import *
P = RProp('bomb', 'pickup', tex=(64, 64), budget=(90, 170))
R = .13
S = Sheet(grad=.3, noise=.06, round_=.25).rect(0, .48, 1, .56, -.18).grid(0, .48, 1, .56, 10, 1, .25, .2, .5).ell(.56, .62, .7, .82, .45).ell(.6, .68, .65, .76, .3)
b = P.part('bomb', S, '#30323a', island=(50, 36))
ball(b, (0, 0, R), R, n=9, rows=6)
c = P.part('cap', 'metal', '#a88a40', island=(16, 10), streak=.2)
lathe(c, [(2 * R - .02, .045), (2 * R + .025, .042), (2 * R + .03, .03)], n=8, cap1=FULL)
f = P.part('fuse', Sheet(grad=.2, noise=.1).grid(0, 0, 1, 1, 1, 8, -.2, 1, .5), '#d8c8a0', island=(6, 20))
pts = [(0, 0, 2 * R + .02), (0, .0, 2 * R + .07), (.025, .02, 2 * R + .11), (.06, .015, 2 * R + .13), (.08, -.01, 2 * R + .14)]
tube(f, [(q, .01) for q in pts], n=3)
g = P.part('glow_spark', Sheet(grad=0, noise=.04).ell(.25, .25, .75, .75, .35), '#ffc030', island=(10, 10), edge=0)
tip = Vector(pts[-1]) + Vector((.012, -.005, .01))
for k in range(3):   # three crossed four-point stars
    a = math.pi * k / 3; ax = Vector((math.cos(a), math.sin(a), 0)); up = Vector((0, 0, 1))
    pts4 = [tip + up * .05, tip + ax * .016, tip - up * .05, tip - ax * .016]; flat(g, pts4)
    pts4 = [tip + ax * .05, tip + up * .016, tip - ax * .05, tip - up * .016]; flat(g, pts4)
P.finish(describe='bomb, round iron ball with a riveted seam band, metal collar on top, curling fuse with a glowing star-shaped spark at the tip',
         tags=['bomb', 'explosive', 'grenade', 'fuse', 'weapon', 'cartoon', 'collectible', 'power-up'], solid=None, made_for='any game: a throwable bomb', rig='rigid_parts')
