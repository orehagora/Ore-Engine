# Antenna dish: a boxy equipment base, a stout column with a yoke, a big shallow dish tilted up at the sky, three
# struts holding a receiver horn at its focus, a small blinking light (glow) on the horn.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('antenna_dish', 'level_piece', tex=(64, 64), budget=(90, 220))
b = P.part('base', Sheet(grad=.3, noise=.05).grid(.1, .2, .9, .8, 3, 1, -.15, .7, .6).outline(.04, .04, .96, .96, -.2, 1), '#7a8290', island=(40, 30))
pbox(b, (-.6, -.6, 0), (.6, .6, .7))
c = P.part('column', 'metal', '#5a6270', island=(30, 30), streak=.2)
lathe(c, [(.7, .22), (1.8, .18), (1.9, .25)], n=6, cap1=FULL)
for sg in (-1, 1): beam(c, (sg * .25, 0, 1.85), (sg * .3, .0, 2.4), .08, .2)
C = Vector((0, -.1, 2.4)); ax = Vector((0, -.6, .8)).normalized()
dsh = P.part('dish', Sheet(grad=.0, noise=.05).ell(.05, .05, .95, .95, .1).ell(.45, .45, .55, .55, -.2), '#e0e2e4', island=(50, 50))
up = Vector((1, 0, 0))
rings = []
for t, r in ((0, .25), (.12, .9), (.3, 1.5), (.42, 1.85)):
    o = C + ax * t; sx = ax.cross(up).normalized(); sy = ax.cross(sx)
    rings.append([o + (sx * math.cos(a) + sy * math.sin(a)) * r for a in (2 * math.pi * k / 12 for k in range(12))])
skin(dsh, rings); dsh.face(rings[0][::-1], [(.5 + .1 * math.cos(2 * math.pi * k / 12), .5 + .1 * math.sin(2 * math.pi * k / 12)) for k in range(12)][::-1])
F = C + ax * 1.5
s = P.part('strut', 'metal', '#9a9ea2', island=(14, 30), streak=.1)
for k in (0, 4, 8): beam(s, rings[3][k], F, .04, .04)
tube(s, [(F - ax * .1, .07), (F + ax * .15, .12)], n=5, up=(1, 0, 0), cap1=FULL)
g = P.part('glow_light', Sheet(grad=.2), '#ff3020', island=(8, 8), edge=0)
ball(g, F + ax * .2 + Vector((0, 0, .05)), .05, n=4, rows=2)
P.finish(describe='antenna satellite dish, boxy equipment base, stout column with a yoke, big shallow dish tilted up at the sky, three struts holding a receiver horn at the focus with a small light',
         tags=['antenna', 'dish', 'satellite', 'radar', 'radio', 'sci-fi', 'base', 'station', 'communications', 'outpost'], solid=[1.2, 3.6, 1.2],
         made_for='sci-fi outposts and bases: a landmark or objective')
