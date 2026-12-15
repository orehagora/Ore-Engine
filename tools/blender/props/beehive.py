# Beehive: three stacked wooden hive boxes of slightly different depth with hand-hold slots, on a base board with a
# jutting landing board and entrance slot, a lid with an overhanging rim and a little gabled top, on a four-legged stand.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('beehive', 'prop', tex=(64, 64), budget=(90, 170))
HX, HY = .25, .22
bx = P.part('box', 'planks', '#e8c878', island=(50, 40), n=3, dir='h', nails=False, ops=Sheet().rect(.4, .62, .6, .72, -.35).ops)
z = .45
for k, h in enumerate((.26, .24, .16)):
    d = .012 * (k % 2)
    pbox(bx, (-HX - d, -HY - d, z), (HX + d, HY + d, z + h - .01), skip='t'); z += h
ZB = z
bs = P.part('base', 'planks', '#9a7048', island=(30, 20), n=2, nails=False, ops=Sheet().rect(.25, .1, .75, .3, -.6).ops)
pbox(bs, (-HX - .02, -HY - .02, .38), (HX + .02, HY + .02, .45))
slab(bs, [(-HX, -HY - .02, .4), (HX, -HY - .02, .4), (HX, -HY - .16, .37), (-HX, -HY - .16, .37)], (0, 0, .025))
l = P.part('lid', 'sheet', '#c8ccd0', island=(30, 30), grad=.2)
pbox(l, (-HX - .04, -HY - .04, ZB - .02), (HX + .04, HY + .04, ZB + .06))
gable(l, -HX - .04, HX + .04, -HY - .04, HY + .04, ZB + .06, ZB + .16, over=.02)
for y in (-HY - .04, HY + .04): tri(l, [(-HX - .04, y, ZB + .06), (HX + .04, y, ZB + .06), (0, y, ZB + .16)] if y < 0 else [(HX + .04, y, ZB + .06), (-HX - .04, y, ZB + .06), (0, y, ZB + .16)])
st = P.part('stand', 'bark', '#6a4a30', island=(20, 24), round_=.2)
for sx in (-1, 1):
    for sy in (-1, 1): beam(st, (sx * (HX + .02), sy * (HY + .02), 0), (sx * (HX - .04), sy * (HY - .04), .38), .05, .05, caps=(False, False))
    beam(st, (sx * (HX - .01), -HY, .2), (sx * (HX - .01), HY, .2), .04, .04, caps=(False, False))
P.finish(describe='beehive, three stacked wooden hive boxes with hand-hold slots, base board with a jutting landing board and entrance slot, lid with an overhanging rim and small gabled top, on a four-legged stand',
         tags=['beehive', 'hive', 'bees', 'honey', 'apiary', 'farm', 'garden', 'cosy', 'countryside'], solid=True,
         made_for='farms, orchards and cottage gardens')
