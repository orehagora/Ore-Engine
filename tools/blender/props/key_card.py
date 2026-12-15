# Key card pickup: a thick rounded-corner card standing on edge, a coloured stripe band, a chip square and a hole for a
# clip at the top, on a short spinning stand of light.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('key_card', 'pickup', tex=(64, 64), budget=(40, 120))
FACE = Sheet(grad=.2, noise=.04).rect(0, .55, 1, .75, -.35).rect(.12, .18, .32, .38, .35).outline(.12, .18, .32, .38, -.2, 1).grid(.45, .2, .9, .4, 1, 3, -.25, .9, .4).ell(.45, .85, .55, .93, -.6)
c = P.part('card', FACE, '#e8b030', island=(40, 50))
out = [(x, z) for x, z in ((-.13, .1), (.13, .1), (.16, .13), (.16, .47), (.13, .5), (-.13, .5), (-.16, .47), (-.16, .13))]
F = [Vector((x, -.015, z)) for x, z in out]; B = [Vector((x, .015, z)) for x, z in out]
c.face(F, [(.5 + x / .32, (z - .1) / .4) for x, z in out]); c.face(B[::-1], [(.5 - x / .32, (z - .1) / .4) for x, z in out][::-1])
e = P.part('edge', 'plain', '#3a3c40', island=(20, 6))
skin(e, [F, B])
g = P.part('glow_stand', Sheet(grad=-.4, noise=.04), '#60d0ff', island=(16, 16), edge=0)
lathe(g, [(0, .14), (.03, .12), (.06, 0)], n=8)
P.finish(describe='key card, thick rounded-corner card standing on edge with a colour band, chip square and clip hole, on a small glowing stand',
         tags=['key card', 'keycard', 'access card', 'key', 'pickup', 'sci-fi', 'security', 'door key'], solid=True, rig='none',
         made_for='locked doors in sci-fi and shooter levels; tint the card per door colour')
