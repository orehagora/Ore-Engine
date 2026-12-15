# Hay wagon: a long four-wheeled farm wagon, flat plank bed with slatted rails flaring out at the sides, tall ladder
# racks at both ends, small front wheels and big back wheels, a long drawbar, a heap of loose hay in the bed.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('hay_wagon', 'level_piece', tex=(64, 64), budget=(150, 320))
HX, HY, Z = .7, 1.5, .85
bd = P.part('bed', 'planks', '#9a7048', island=(50, 50), n=6, dir='h', nails=True)
pbox(bd, (-HX, -HY, Z - .12), (HX, HY, Z))
rl = P.part('rails', Sheet(grad=.2, noise=.1).rect(0, 0, 1, 1, -.5).grid(0, 0, 1, 1, 1, 4, .55, 1, .6), '#8a6040', island=(40, 30))
for sg in (-1, 1):
    pts = [(sg * HX, -HY, Z), (sg * HX, HY, Z), (sg * (HX + .3), HY, Z + .55), (sg * (HX + .3), -HY, Z + .55)]
    quad(rl, pts if sg > 0 else [pts[1], pts[0], pts[3], pts[2]]); quad(rl, [pts[1], pts[0], pts[3], pts[2]] if sg > 0 else pts)
lr = P.part('rack', 'bark', '#7a5a3a', island=(20, 40), round_=.2)
for y in (-HY, HY):
    for x in (-HX - .1, HX + .1): beam(lr, (x, y, Z), (x * 1.25, y, Z + 1.3), .06, .06)
    for z in (Z + .45, Z + .9, Z + 1.25): beam(lr, (-(HX + .1) * (1 + .25 * (z - Z) / 1.3), y, z), ((HX + .1) * (1 + .25 * (z - Z) / 1.3), y, z), .04, .04, caps=(False, False))
tube(lr, [((0, -HY, Z - .2), .05), ((0, -HY - 1.3, .45), .04)], n=4, cap1=FULL)
h = P.part('hay', 'thatch', '#d8b860', island=(50, 40), rows=4)
blob(h, (0, 0, Z), HX + .15, HY * .92, .6, n=8, rows=2, seed=5, jit=.12, flat_bottom=1.0)
wheel(P, 'wheel_FL', -HX - .08, -HY + .45, .38, t=.1, n=10, tint='#6a4a30', spokes=8)
wheel(P, 'wheel_FR', HX + .08, -HY + .45, .38, t=.1, n=10, owner='wheel_FL', tint='#6a4a30')
wheel(P, 'wheel_RL', -HX - .08, HY - .5, .52, t=.1, n=10, owner='wheel_FL', tint='#6a4a30')
wheel(P, 'wheel_RR', HX + .08, HY - .5, .52, t=.1, n=10, owner='wheel_FL', tint='#6a4a30')
P.paint['wheel_FL'][0][1] = 'wheel'
P.finish(describe='hay wagon, long four-wheeled farm wagon, flat plank bed with slatted side rails flaring out, tall ladder racks at both ends, small front and big back spoked wheels, long drawbar, heaped with loose hay',
         tags=['wagon', 'hay wagon', 'cart', 'farm', 'hay', 'harvest', 'cosy', 'countryside', 'vehicle'], solid=[2.0, 2.2, 3.0],
         made_for='farmyards and harvest fields')
