# Football goal: two round posts and a crossbar, angled back stays and a ground bar holding a box of netting behind.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('goal_frame', 'level_piece', tex=(64, 64), budget=(90, 170))
W, H, DT, DB = 3.66, 2.44, 1.0, 2.0
p = P.part('post', 'sheet', '#f0f0f0', island=(16, 64), grad=.1, round_=.35)
for sg in (-1, 1): tube(p, [((sg * W, 0, 0), .08), ((sg * W, 0, H + .08), .08)], n=6)
tube(p, [((-W - .08, 0, H), .08), ((W + .08, 0, H), .08)], n=6, up=(0, 1, 0), cap0=FULL, cap1=FULL)
r = P.part('stay', 'metal', '#c8c8c8', island=(14, 50), streak=.1)
for sg in (-1, 1):
    tube(r, [((sg * W, .05, H), .03), ((sg * W, DT, H), .03), ((sg * W, DB, 0), .03)], n=4)
tube(r, [((-W, DB, .03), .03), ((W, DB, .03), .03)], n=4, up=(0, 1, 0))
tube(r, [((-W, DT, H), .03), ((W, DT, H), .03)], n=4, up=(0, 1, 0))
nt = P.part('net', 'rope', '#e8e8e8', island=(40, 40), cell=2, edge=0)
def strip(a, b, n, w=.025):
    """one cord of the net: a thin flat strip from a to b lying in the plane with normal n (the material is double-sided)"""
    a, b = Vector(a), Vector(b); sd = (b - a).cross(Vector(n)).normalized() * w
    quad(nt, [a - sd, a + sd, b + sd, b - sd])
bk = Vector((0, DB - DT, -H)).cross(Vector((1, 0, 0)))     # normal of the sloping back of the net
for k in range(15):                                         # back: cords down the slope and across it, 0.5 m apart
    x = -W + 2 * W * k / 14; strip((x, DB, 0), (x, DT, H), bk); strip((x, .12, H), (x, DT, H), (0, 0, 1))
for t in (.2, .4, .6, .8): strip((-W, DB + (DT - DB) * t, H * t), (W, DB + (DT - DB) * t, H * t), bk)
strip((-W, .12 + (DT - .12) * .5, H), (W, .12 + (DT - .12) * .5, H), (0, 0, 1))
for sg in (-1, 1):                                          # sides: a few cords across the triangle
    for t in (.3, .6): strip((sg * W, .12, H * t), (sg * W, DB + (DT - DB) * t, H * t), (1, 0, 0))
    strip((sg * W, .12 + (DB - .12) * .5, 0), (sg * W, .12 + (DT - .12) * .5, H), (1, 0, 0))
P.finish(describe='football soccer goal, two round posts and a crossbar, angled back stays and a ground bar holding a box of netting behind',
         tags=['goal', 'football', 'soccer', 'net', 'sports', 'arena', 'pitch', 'stadium', 'score'], solid=[7.44, 2.5, 2.05],
         made_for='sports pitches and arenas', offcentre=True)
