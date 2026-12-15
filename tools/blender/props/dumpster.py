# Dumpster: big steel skip wider at the top with a reinforcing rim, lid in two flaps sloping to the front (one
# propped open a little), fork pockets on both ends, four castors. Front faces -Y.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('dumpster', tex=(64, 64), budget=(90, 170))
b = P.part('body', Sheet(grad=.35, streak=.1).grid(0, .08, 1, .92, 16, 1, -.14, .12, 1).rect(0, 0, 1, .08, -.2), '#2f6b4a', island=(70, 40))
lo = hring((0, 0, .16), .8, .46, n=4, sq=.01); mid = hring((0, 0, 1.05), .92, .56, n=4, sq=.01)
bk = [mid[0] + Vector((0, 0, .25)), mid[1] + Vector((0, 0, .25)), mid[2], mid[3]]                            # back edge higher: the lid slopes forward
skin(b, [lo, mid, bk], cap0=FULL)
l = P.part('lid', Sheet(grad=.3).grid(0, 0, 1, 1, 1, 5, -.16, 1, .85), '#1e2226', island=(40, 30))
slab(l, [(-.94, -.58, 1.06), (-.01, -.58, 1.06), (-.01, .58, 1.31), (-.94, .58, 1.31)], (0, 0, .04))
slab(l, [(.01, -.58, 1.2), (.94, -.58, 1.2), (.94, .58, 1.31), (.01, .58, 1.31)], (0, 0, .04))               # this flap is propped open
m = P.part('metal', 'metal', '#3a3d42', island=(30, 12), streak=.2)
for sg in (-1, 1):
    box(m, (sg * .98 - .06, -.3, .62), (sg * .98 + .06, .3, .78), top=FULL, bottom=FULL)                     # fork pockets
    for y in (-.36, .36): box(m, (sg * .66 - .05, y - .08, 0), (sg * .66 + .05, y + .08, .16))               # castors
skin(m, [hring((0, 0, 1.0), .94, .58, n=4, sq=.01), hring((0, 0, 1.06), .94, .58, n=4, sq=.01)])             # rim band
P.finish(describe='dumpster skip, big steel bin wider at the top with a rim band, two sloping lid flaps (one propped open), fork pockets on the ends, four castors',
         tags=['dumpster', 'skip', 'bin', 'trash', 'garbage', 'city', 'alley', 'street', 'cover', 'hide'], solid=[1.9, 1.3, 1.15],
         made_for='open world city alleys: cover and hiding spots')
