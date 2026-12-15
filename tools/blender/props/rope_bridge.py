# Rope bridge segment, tiling 2 m along X: wooden slats laid across with gaps between, two foot ropes under their ends,
# two hand ropes at waist height, and rope hangers tying hand ropes to foot ropes. Ropes run the full length (open ends).
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('rope_bridge', 'level_piece', tex=(64, 64), budget=(90, 220))
L, HW = 1.0, .6
w = P.part('slat', 'planks', '#8a6a48', island=(40, 30), n=1, dir='h', nails=True)
rnd = random.Random(5)
for k in range(6):
    x = -L + .17 + k * .333; dz = rnd.uniform(-.01, .01); a = rnd.uniform(-.04, .04)
    pbox(w, (x - .12, -HW + a, -.04 + dz), (x + .12, HW + a, 0 + dz))
r = P.part('rope', 'rope', '#c8a870', island=(30, 40))
for sg in (-1, 1):
    tube(r, [((-L, sg * (HW - .04), -.06), .03), ((L, sg * (HW - .04), -.06), .03)], n=4, up=(0, 1, 0))
    tube(r, [((-L, sg * (HW + .02), .95), .035), ((L, sg * (HW + .02), .95), .035)], n=4, up=(0, 1, 0))
    for x in (-.5, .5):
        a, b = Vector((x, sg * (HW + .02), .95)), Vector((x, sg * (HW - .04), -.06))
        quad(r, [b + Vector((-.02, 0, 0)), b + Vector((.02, 0, 0)), a + Vector((.02, 0, 0)), a + Vector((-.02, 0, 0))])
        quad(r, [b + Vector((.02, 0, 0)), b + Vector((-.02, 0, 0)), a + Vector((-.02, 0, 0)), a + Vector((.02, 0, 0))])
P.finish(describe='rope bridge segment, wooden slats laid across with gaps, two foot ropes under their ends, two hand ropes at waist height, rope hangers between them',
         tags=['rope bridge', 'bridge', 'walkway', 'survival', 'jungle', 'canyon', 'wilderness', 'adventure', 'tiling'], solid=[2.0, .1, 1.2], tile=2.0,
         made_for='survival, jungle and canyon levels: repeat along X across a gap')
