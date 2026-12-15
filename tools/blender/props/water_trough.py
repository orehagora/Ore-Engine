# Water trough: a long open plank box, wider at the top, two iron hoops round it, on two splayed trestle legs, full of
# water to just under the rim.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('water_trough', 'prop', tex=(64, 64), budget=(90, 170))
HX, Z0, Z1, B, T = .9, .25, .75, .22, .34   # half length, bottom, top, half width bottom / top
w = P.part('wood', 'planks', '#8a6a48', island=(60, 50), n=3, dir='h', nails=True)
ob = hring((0, 0, Z0), HX * .95, B, 4, sq=.01); ot = hring((0, 0, Z1), HX, T, 4, sq=.01)
ib = hring((0, 0, Z0 + .06), HX * .95 - .05, B - .05, 4, sq=.01); it = hring((0, 0, Z1), HX - .05, T - .05, 4, sq=.01)
skin(w, [ob, ot, it, ib]); flat(w, ob)
wa = P.part('water', 'water', '#4a8ab0', island=(40, 20), edge=0)
flat(wa, hring((0, 0, Z1 - .07), HX - .055, T - .06, 4, sq=.01))
h = P.part('hoop', 'metal', '#3a3c40', island=(30, 10), streak=.2)
for x in (-.55, .55):
    r0 = [Vector((x - .03, q.y * 1.02, q.z)) for q in (ob[0], ob[1])]
    pts = lambda dx: [Vector((x + dx, -B - .01, Z0 - .01)), Vector((x + dx, B + .01, Z0 - .01)), Vector((x + dx, T + .01, Z1 - .02)), Vector((x + dx, -T - .01, Z1 - .02))]
    a, b = pts(-.03), pts(.03)
    for i in range(4): quad(h, [a[i], a[(i + 1) % 4], b[(i + 1) % 4], b[i]])
l = P.part('legs', 'bark', '#6a4a30', island=(24, 30), round_=.3)
for x in (-.62, .62):
    for sg in (-1, 1): beam(l, (x, sg * .34, 0), (x, sg * .12, Z0), .07, .07)
    beam(l, (x, -.28, .1), (x, .28, .1), .05, .05, caps=(True, True))
P.finish(describe='water trough, long open plank box wider at the top, two iron hoops round it, on two splayed trestle legs, full of water',
         tags=['trough', 'water', 'farm', 'animals', 'horse', 'stable', 'cosy', 'ranch', 'western'], solid=True,
         made_for='farmyards, stables and ranches')
