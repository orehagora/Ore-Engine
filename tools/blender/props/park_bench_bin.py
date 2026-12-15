# Park bench with a litter bin beside it: slatted seat and leaning slatted back between two cast-iron ends with
# armrests; a tapered round bin with a rolled rim and dark opening at one end. Seat faces -Y.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('park_bench_bin', tex=(64, 64), budget=(90, 170))
O = -.35
w = P.part('wood', 'planks', '#7a5a36', island=(60, 24), n=4, dir='h')
box(w, (O - .9, -.25, .42), (O + .9, .2, .48), top=FULL, bottom=FULL)
slab(w, [(O - .9, .2, .52), (O + .9, .2, .52), (O + .9, .32, .95), (O - .9, .32, .95)], (0, .04, 0))
m = P.part('metal', 'metal', '#26282c', island=(40, 16), streak=.2)
for sg in (-1, 1):
    x = O + sg * .86
    beam(m, (x, -.2, 0), (x, -.2, .62), .06, .06, caps=(False, False)); beam(m, (x, .22, 0), (x, .34, .96), .06, .06, caps=(False, False))
    beam(m, (x, -.26, .62), (x, .3, .64), .07, .05)                                                          # armrest
b = P.part('bin', Sheet(grad=.4).grid(0, .1, 1, .9, 12, 1, -.2, .5, 1), '#2e5a3a', island=(50, 30))
R = lathe(b, [(0, .2), (.05, .22), (.78, .28), (.82, .3)], n=8, c=(1.15, 0))
h = P.part('hole', Sheet(grad=.1), '#0c0c0e', island=(8, 8))
skin(b, [R[-1], hring((1.15, 0, .82), .25, n=8)]); flat(h, hring((1.15, 0, .815), .25, n=8))
P.finish(describe='park bench with a litter bin beside it, slatted seat and leaning back between two iron ends with armrests, tapered round bin with rolled rim',
         tags=['bench', 'park bench', 'bin', 'litter bin', 'trash can', 'city', 'park', 'street', 'sidewalk', 'seat'], solid=[2.75, .95, .6],
         made_for='open world city parks and sidewalks')
