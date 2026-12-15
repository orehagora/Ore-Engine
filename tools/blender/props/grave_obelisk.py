# Obelisk grave: a tall tapering four-sided obelisk with a pointed pyramid top on a moulded die block and a stepped
# base, an inscription panel on the front, inside a low railing of iron posts with spear-point finials.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('grave_obelisk', 'prop', tex=(64, 64), budget=(90, 170))
s = P.part('stone', 'rock', '#a8a49c', island=(64, 50))
sq = lambda z, r: hring((0, 0, z), r, r, 4, sq=.01)
skin(s, [sq(0, .42), sq(.12, .42), sq(.12, .32), sq(.22, .32), sq(.22, .24), sq(.62, .24), sq(.7, .17), sq(1.95, .1), [Vector((0, 0, 2.15))]])
pl = P.part('panel', Sheet(grad=.2, noise=.08).outline(.08, .08, .92, .92, -.3, 1).line(.25, .7, .75, .7, -.3, 1).line(.3, .5, .7, .5, -.3, 1).line(.25, .3, .75, .3, -.3, 1), '#c8c4bc', island=(20, 20))
quad(pl, [(-.18, -.255, .28), (.18, -.255, .28), (.18, -.255, .56), (-.18, -.255, .56)])
r = P.part('railing', 'metal', '#2a2c30', island=(30, 30), streak=.2)
R = .62
for k in range(8):
    a = 2 * math.pi * (k + .5) / 8; x, y = R * 1.15 * math.copysign(min(1, abs(math.sin(a)) * 1.5), math.sin(a)), R * 1.15 * math.copysign(min(1, abs(math.cos(a)) * 1.5), math.cos(a))
    tube(r, [((x, y, 0), .025), ((x, y, .5), .025), ((x, y, .62), 0)], n=3)
c = [(-R * 1.15, -R * 1.15), (R * 1.15, -R * 1.15), (R * 1.15, R * 1.15), (-R * 1.15, R * 1.15)]
for i in range(4): beam(r, (c[i][0], c[i][1], .42), (c[(i + 1) % 4][0], c[(i + 1) % 4][1], .42), .03, .03, caps=(False, False))
P.finish(describe='obelisk grave, tall tapering four-sided obelisk with a pyramid point on a moulded die block and stepped base, inscription panel on the front, low iron railing of spear-point posts round it',
         tags=['grave', 'gravestone', 'obelisk', 'monument', 'tomb', 'graveyard', 'cemetery', 'horror', 'dark fantasy'], solid=[1.45, 2.15, 1.45],
         made_for='graveyards and old cemeteries')
