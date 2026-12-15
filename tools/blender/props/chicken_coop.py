# Chicken coop: a small plank hen house raised on four short legs, a pitched shingle roof with overhang, a nest box
# bulging out of one side with its own sloped lid, a small arched pop hole in the front and a slatted ramp down to it.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('chicken_coop', 'prop', tex=(64, 64), budget=(90, 170))
HX, HY, Z0, Z1, ZR = .65, .5, .45, 1.1, 1.45
END, SIDE = (0, 0, .5, 1), (.5, 0, 1, 1)
w = P.part('wall', 'planks', '#b8885a', island=(60, 50), n=7, nails=False)
P.area('wall', END, 'planks', n=5, nails=False, ops=Sheet().ell(.38, .02, .62, .38, -.6).rect(.38, .02, .62, .2, -.6).ops)
for y in (-HY, HY): proj(w, [(-HX, y, Z0), (HX, y, Z0), (HX, y, Z1), (0, y, ZR), (-HX, y, Z1)] if False else [(-HY, y, Z0)][:0] + [(x, y, z) for x, z in ((-HX, Z0), (HX, Z0), (HX, Z1), (0, ZR), (-HX, Z1))], END, (-HX, Z0, HX, ZR), (0, 2))
for sg in (-1, 1): proj(w, [(sg * HX, -HY, Z0), (sg * HX, HY, Z0), (sg * HX, HY, Z1), (sg * HX, -HY, Z1)], SIDE, (-HY, Z0, HY, Z1), (1, 2))
flat(w, [(-HX, -HY, Z0), (HX, -HY, Z0), (HX, HY, Z0), (-HX, HY, Z0)], SIDE)
pbox(w, (HX, -.3, Z0 + .05), (HX + .3, .3, Z0 + .4), sides=SIDE, skip='lt')               # nest box
r = P.part('roof', 'shingles', '#5a4a48', island=(50, 40), rows=4, cols=5)
gable(r, -HX, HX, -HY - .15, HY + .15, Z1, ZR, over=.15)
quad(r, [(HX + .36, -.36, Z0 + .38), (HX + .36, .36, Z0 + .38), (HX - .01, .36, Z0 + .52), (HX - .01, -.36, Z0 + .52)])
l = P.part('legs', 'bark', '#6a4a30', island=(20, 24), round_=.2)
for sx in (-1, 1):
    for sy in (-1, 1): beam(l, (sx * (HX - .06), sy * (HY - .06), 0), (sx * (HX - .06), sy * (HY - .06), Z0), .08, .08, caps=(False, False))
rp = P.part('ramp', Sheet(grad=.2, noise=.1).grid(0, 0, 1, 1, 1, 6, .25, 1, .25).line(.5, 0, .5, 1, -.2, 1), '#9a7048', island=(16, 36))
slab(rp, [(-.15, -HY - .75, 0), (.15, -HY - .75, 0), (.15, -HY - .01, Z0 + .02), (-.15, -HY - .01, Z0 + .02)], (0, 0, -.03))
P.finish(describe='chicken coop, small plank hen house raised on four short legs, pitched shingle roof, nest box bulging from one side with a sloped lid, small arched pop hole in the front, slatted ramp down to it',
         tags=['chicken coop', 'hen house', 'coop', 'chickens', 'farm', 'cosy', 'barnyard', 'animals', 'countryside'], solid=True,
         made_for='farmyards and cosy life-sim levels')
