# Holo table: a round command table on a fluted pedestal, a raised rim, a glowing disc top and a floating hologram planet
# with a ring above it.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('holo_table', 'prop', tex=(64, 64), budget=(90, 200))
b = P.part('body', Sheet(grad=.3, noise=.05).grid(0, 0, 1, 1, 8, 1, -.15, .4, 1), '#4a525c', island=(50, 40))
lathe(b, [(0, .5), (.08, .45), (.15, .3), (.7, .25), (.85, .7), (.95, .75), (.98, .68)], n=8)
g = P.part('glow_top', Sheet(grad=0, noise=.06).ell(0, 0, 1, 1, .15).ell(.15, .15, .85, .85, -.1).grid(0, .45, 1, .55, 8, 1, .25, .4, 1), '#40d8ff', island=(30, 30), edge=0)
disc(g, (0, 0, .92), .66, (0, 0, 1), n=8)
ball(g, (0, 0, 1.45), .22, n=6, rows=3)
rg = [Vector((math.cos(a) * .4, math.sin(a) * .4, 1.45 + .12 * math.cos(a))) for a in (2 * math.pi * k / 8 for k in range(8))]
rg2 = [Vector((q.x * .78, q.y * .78, 1.45 + (q.z - 1.45) * .78)) for q in rg]
skin(g, [rg, rg2])
P.finish(describe='holo table, round command table on a fluted pedestal with a raised rim, glowing disc top and a floating hologram planet with a ring',
         tags=['hologram', 'holo table', 'map table', 'command', 'sci-fi', 'bridge', 'briefing', 'console'], solid=[1.5, 1.7, 1.5], made_for='sci-fi bridges and briefing rooms')
