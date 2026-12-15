# Crew bunk: a sci-fi two-tier bunk set into a wall alcove frame, each berth with a thin mattress, a privacy curtain half
# drawn and a small reading light strip, a ladder at the end.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('crew_bunk', 'prop', tex=(64, 64), budget=(90, 200))
f = P.part('frame', Sheet(grad=.3, noise=.05).outline(.03, .03, .97, .97, -.2, 1).grid(0, .1, 1, .9, 4, 1, -.08, .9, .9), '#7a828c', island=(50, 50))
pbox(f, (-1.0, -.45, 0), (1.0, .45, 2.2), skip='f')
for z in (.35, 1.25): pbox(f, (-1.0, -.45, z), (1.0, .45, z + .08))
m = P.part('mattress', 'fabric', '#5a6a8a', island=(40, 30))
for z in (.43, 1.33): pbox(m, (-.95, -.4, z), (.95, .4, z + .1))
c = P.part('curtain', 'fabric', '#8a9aa8', island=(30, 30), stripes=0)
for z0 in (.43, 1.33): quad(c, [(.1, -.46, z0), (.95, -.46, z0), (.95, -.46, z0 + .8), (.1, -.46, z0 + .8)])
g = P.part('glow_light', Sheet(grad=.3, noise=.03).grid(0, 0, 1, 1, 6, 1, .2, .7, .7), '#c8e8ff', island=(16, 4), edge=0)
for z in (1.2, 2.1): quad(g, [(-.8, .44, z), (-.3, .44, z), (-.3, .44, z + .04), (-.8, .44, z + .04)][::-1])
l = P.part('ladder', 'metal', '#c8ccd0', island=(16, 30), streak=.1)
for y in (-.4, -.2): tube(l, [((1.02, y, 0), .02), ((1.02, y, 1.5), .02)], n=3)
for k in range(4): tube(l, [((1.02, -.4, .3 + k * .35), .015), ((1.02, -.2, .3 + k * .35), .015)], n=3, up=(1, 0, 0))
P.finish(describe='sci-fi crew bunk, two-tier bunk in a wall alcove frame, thin mattresses, privacy curtains half drawn, reading light strips, ladder at the end',
         tags=['bunk', 'bed', 'crew quarters', 'sci-fi', 'spaceship', 'station', 'sleep', 'barracks'], solid=[2.1, 2.2, .9], made_for='sci-fi crew quarters')
