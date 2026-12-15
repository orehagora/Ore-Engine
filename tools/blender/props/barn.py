# Barn: plank walls under a gambrel roof (two slopes a side: steep lower, shallow upper) with a wide eave overhang,
# a pair of big cross-braced doors in the front gable with a hayloft door and a hoist beam above, a lean-to shed on
# the right side, white corner boards, a small louvred cupola on the ridge.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('barn', 'level_piece', tex=(128, 128), budget=(150, 320))
HX, HY, ZE, XK, ZK, ZR = 3.0, 4.0, 3.2, 2.1, 4.7, 5.7
END, SIDE = (0, 0, .5, 1), (.5, 0, 1, 1)
w = P.part('wall', 'planks', '#8a2a22', island=(120, 90), n=14, nails=False)
P.area('wall', END, 'planks', n=12, nails=False)
win = Sheet((-HY, 0, HY, ZE)); [win.rect(y - .45, 1.5, y + .45, 2.4, -.55).outline(y - .5, 1.45, y + .5, 2.45, .35, 1.4).line(y, 1.5, y, 2.4, .3, 1) for y in (-2, 2)]
P.area('wall', SIDE, 'planks', n=16, nails=False, ops=win.ops)
gab = [(-HX, 0), (HX, 0), (HX, ZE), (XK, ZK), (0, ZR), (-XK, ZK), (-HX, ZE)]
for y in (-HY, HY): proj(w, [(x, y, z) for x, z in gab], END, (-HX, 0, HX, ZR), (0, 2))
for sg in (-1, 1): proj(w, [(sg * HX, -HY, 0), (sg * HX, HY, 0), (sg * HX, HY, ZE), (sg * HX, -HY, ZE)], SIDE, (-HY, 0, HY, ZE), (1, 2))
r = P.part('roof', 'shingles', '#4a4a52', island=(110, 90), rows=10, cols=12)
O = .35; oy = .3
for sg in (-1, 1):
    xe = sg * (HX + O); ze = ZE - O * (ZK - ZE) / (HX - XK)
    for (xa, za), (xb, zb) in (((xe, ze), (sg * XK, ZK)), ((sg * XK, ZK), (0, ZR))):
        f = [(xa, -HY - oy, za), (xa, HY + oy, za), (xb, HY + oy, zb), (xb, -HY - oy, zb)]
        quad(r, f if sg < 0 else [f[1], f[0], f[3], f[2]], sub(FULL, 0, 0 if za < ZK - .01 else .55, 1, .55 if za < ZK - .01 else 1))
# lean-to shed on the right
LX = HX + 2.0; ZL = 2.0; LY = 2.4
proj(w, [(HX, -LY, 0), (LX, -LY, 0), (LX, -LY, ZL), (HX, -LY, ZE - .2)], END, (-HX, 0, HX, ZR), (0, 2))
proj(w, [(LX, LY, 0), (HX, LY, 0), (HX, LY, ZE - .2), (LX, LY, ZL)], END, (-HX, 0, HX, ZR), (0, 2))
proj(w, [(LX, -LY, 0), (LX, LY, 0), (LX, LY, ZL), (LX, -LY, ZL)], SIDE, (-HY, 0, HY, ZE), (1, 2))
quad(r, [(LX + .3, -LY - .2, ZL - .12), (LX + .3, LY + .2, ZL - .12), (HX, LY + .2, ZE - .1), (HX, -LY - .2, ZE - .1)], sub(FULL, 0, 0, 1, .5))
# doors, hayloft door, trim
d = P.part('door', Sheet((-1.4, 0, 1.4, 2.8), grad=.2, noise=.12).rect(-1.4, 0, 1.4, 2.8, .0).line(0, 0, 0, 2.8, -.35, 1.4)
           .line(-1.3, .1, -.1, 2.7, .12, 2.2).line(-1.3, 2.7, -.1, .1, .12, 2.2).line(.1, .1, 1.3, 2.7, .12, 2.2).line(.1, 2.7, 1.3, .1, .12, 2.2)
           .outline(-1.38, .02, -.02, 2.78, .16, 2.2).outline(.02, .02, 1.38, 2.78, .16, 2.2), '#8a2a22', island=(48, 48), edge=.2)
pane(d, [(-1.4, -HY, 0), (1.4, -HY, 0), (1.4, -HY, 2.8), (-1.4, -HY, 2.8)], FULL, 0, 0, 1, 1, off=.03, centre=(0, 0, 1))
pane(d, [(-.6, -HY, 3.55), (.6, -HY, 3.55), (.6, -HY, 4.55), (-.6, -HY, 4.55)], FULL, 0, 0, 1, 1, off=.03, centre=(0, 0, 1))
t = P.part('trim', 'plain', '#e8e4da', island=(40, 40))
for x in (-1.5, 1.5): beam(t, (x, -HY - .05, 0), (x, -HY - .05, 2.95), .16, .1)
beam(t, (-1.6, -HY - .05, 2.9), (1.6, -HY - .05, 2.9), .14, .1)
for sx in (-1, 1):
    for sy in (-1, 1): beam(t, (sx * (HX - .02), sy * (HY - .02), 0), (sx * (HX - .02), sy * (HY - .02), ZE), .14, .14, caps=(False, True))
beam(t, (0, -HY + .4, ZR - .35), (0, -HY - .7, ZR - .35), .16, .16)          # hoist beam
c = P.part('cupola', Sheet(grad=.3).grid(0, .15, 1, .85, 1, 4, -.35, .8, .5), '#e8e4da', island=(24, 18))
box(c, (-.45, -.45, ZR - .3), (.45, .45, ZR + .55), each=True)
cr = P.part('cupola_roof', 'shingles', '#4a4a52', island=(20, 14), rows=3, cols=4)
for q in range(4):
    a, b = [(-.6, -.6), (.6, -.6), (.6, .6), (-.6, .6)][q], [(-.6, -.6), (.6, -.6), (.6, .6), (-.6, .6)][(q + 1) % 4]
    tri(cr, [(a[0], a[1], ZR + .5), (b[0], b[1], ZR + .5), (0, 0, ZR + 1.05)])
P.centre()
P.finish(describe='barn, big plank building under a gambrel roof with steep lower and shallow upper slopes, wide double cross-braced doors in the gable end, hayloft door with a hoist beam above, lean-to shed on one side, corner boards, small louvred cupola on the ridge',
         tags=['barn', 'farm', 'farmhouse', 'shed', 'building', 'stable', 'cosy', 'countryside', 'ranch'], solid=True, offcentre=True,
         made_for='farm and cosy life-sim levels: the big building of the farmyard')
