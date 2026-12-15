# Farm produce stand: a stepped display of three tilted crates on an A-frame trestle, each heaped with a mound of produce, a
# painted chalk board leaning against the front, and a small gable shade roof on two posts at the back.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('farm_stand', 'prop', tex=(64, 64), budget=(90, 200))
HX = .9
w = P.part('crate', 'crate', '#b8885a', island=(40, 40))
for k, (y, z) in enumerate(((-.35, .45), (0, .7), (.35, .95))):
    pbox(w, (-HX, y - .17, z - .22), (HX, y + .17, z), skip='t')
pr = P.part('produce', 'leaf', '#d84a30', island=(40, 30))
rnd = random.Random(2)
for k, (y, z) in enumerate(((-.35, .45), (0, .7), (.35, .95))):
    blob(pr, (rnd.uniform(-.05, .05), y, z - .04), HX - .06, .15, .13, n=8, rows=1, seed=k + 3, jit=.15, flat_bottom=1.0)   # one heap per crate
t = P.part('trestle', 'bark', '#7a5a3a', island=(20, 40), round_=.2)
for x in (-HX + .1, HX - .1):
    beam(t, (x, -.55, 0), (x, -.4, .45), .06, .06); beam(t, (x, .55, 0), (x, .4, .95), .06, .06)
    tube(t, [((x, .5, 0), .04), ((x, .5, 1.9), .035)], n=4)
r = P.part('roof', Sheet(grad=.3, noise=.1).grid(0, 0, 1, 1, 6, 1, -.15, .5, 1), '#2a7a5a', island=(40, 30))
quad(r, [(-HX - .15, -.4, 1.75), (HX + .15, -.4, 1.75), (HX + .15, .5, 2.05), (-HX - .15, .5, 2.05)])
quad(r, [(HX + .15, -.4, 1.75), (-HX - .15, -.4, 1.75), (-HX - .15, .5, 2.05), (HX + .15, .5, 2.05)])
b = P.part('sign', Sheet(grad=.1, noise=.06).rect(0, 0, 1, 1, -.45).outline(0, 0, 1, 1, .3, 2.5).line(.2, .7, .8, .7, .35, 1.4).line(.25, .5, .7, .5, .35, 1.4).ell(.35, .15, .5, .35, .3).ell(.55, .15, .7, .35, .3), '#3a4a40', island=(20, 24))
slab(b, [(-.3, -.62, 0), (.3, -.62, 0), (.3, -.5, .55), (-.3, -.5, .55)], (0, .03, 0))
P.finish(describe='farm produce stand, three tilted crates stepped up on trestles each heaped with a mound of produce, chalk board leaning at the front, small sloping shade roof on two posts at the back',
         tags=['farm stand', 'produce', 'stall', 'shop', 'vegetables', 'fruit', 'farm', 'market', 'cosy', 'harvest'], solid=True,
         made_for='farm gates, village squares and cosy life-sim markets')
