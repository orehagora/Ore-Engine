# Wrought iron gate: two square stone piers with stepped caps and ball finials, a pair of iron gate leaves between them
# of spear-topped bars rising to an arch in the middle, two flat rails and a band of rings near the top.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('iron_gate', 'level_piece', tex=(64, 64), budget=(100, 260))
W, PW = 1.6, .3     # half width between piers, pier half width
s = P.part('pier', 'blocks', '#8a8680', island=(40, 64), rows=8, cols=2)
for sg in (-1, 1):
    x = sg * (W + PW)
    pbox(s, (x - PW, -PW, 0), (x + PW, PW, 2.6), skip='t')
    lathe(s, [(2.6, PW + .06, PW + .06), (2.72, PW + .06, PW + .06), (2.72, PW * .7), (2.8, PW * .7)], n=4, phase=.5, sq=.01, c=(x, 0), cap1=FULL)
    ball(s, (x, 0, 2.95), .16, n=6, rows=3)
m = P.part('iron', 'metal', '#2a2a2e', island=(50, 50), streak=.2)
for i in range(13):
    x = -W + .1 + i * (2 * W - .2) / 12; h = 2.0 + .55 * math.cos(x / W * math.pi / 2)
    tube(m, [((x, 0, 0), .025), ((x, 0, h), .025), ((x, 0, h + .14), 0)], n=3)
for z in (.25, 1.7): beam(m, (-W, 0, z), (W, 0, z), .05, .07, caps=(False, False))
for sg in (-1, 1): beam(m, (sg * W, 0, 0), (sg * W, 0, 2.2), .06, .06)
rg = P.part('rings', Sheet(grad=.1).rect(0, 0, 1, 1, -.5).grid(0, 0, 1, 1, 12, 1, .5, .55, .6), '#2a2a2e', island=(30, 6), edge=0)
for y in (-.03, .03): quad(rg, [(-W, y, 1.5), (W, y, 1.5), (W, y, 1.66), (-W, y, 1.66)] if y < 0 else [(W, y, 1.5), (-W, y, 1.5), (-W, y, 1.66), (W, y, 1.66)])
P.finish(describe='wrought iron gate between two square stone piers with stepped caps and ball finials, two gate leaves of spear-topped bars rising to an arch in the middle, flat rails and a band of rings',
         tags=['gate', 'iron gate', 'cemetery gate', 'entrance', 'fence', 'horror', 'gothic', 'graveyard', 'manor', 'dark fantasy'], solid=[3.8, 3.1, .6],
         made_for='graveyard and manor entrances in horror and dark fantasy levels')
