# Cardboard box: an open shipping box, corrugated walls with printed arrows and a label, four top flaps folded out at
# different angles, a strip of parcel tape down the front, the dark inside showing between the flaps.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('cardboard_box', 'prop', tex=(64, 64), budget=(90, 170))
HX, HY, H = .25, .2, .36
S = Sheet(grad=.25, noise=.1, streak=.1).rect(.12, .62, .42, .86, .3).outline(.12, .62, .42, .86, -.2, 1)
S.poly([(.7, .55), (.78, .7), (.74, .7), (.74, .8), (.66, .8), (.66, .7), (.62, .7)], -.3).poly([(.82, .55), (.9, .7), (.86, .7), (.86, .8), (.78, .8), (.78, .7), (.74, .7)], -.3)
c = P.part('cardboard', S, '#b88a52', island=(50, 40))
pbox(c, (-HX, -HY, 0), (HX, HY, H), skip='t')
ins = P.part('inside', Sheet(grad=-.6, noise=.1), '#6a4c2c', island=(30, 24))
box(ins, (-HX + .006, -HY + .006, .01), (HX - .006, HY - .006, H), side=(0, 0, 1, .7), top=None, bottom=(0, .7, 1, 1))
FL = Sheet(grad=.2, noise=.1, streak=.1).line(0, .1, 1, .1, -.15, 1)
fl = P.part('flaps', FL, '#c09458', island=(40, 30))
def flap(a, b, out, ang, depth):
    """a flap hinged on the top edge a-b, folded `ang` degrees out from upright towards `out`"""
    a, b = Vector(a), Vector(b); t = math.radians(ang); d = Vector(out) * math.sin(t) * depth + Vector((0, 0, math.cos(t) * depth))
    slab(fl, [a, b, b + d, a + d], Vector(out) * -.005)
for a, b, out, ang, dp in (((-HX, -HY, H), (HX, -HY, H), (0, -1, 0), 120, HY * .95), ((HX, HY, H), (-HX, HY, H), (0, 1, 0), 75, HY * .95),
                           ((-HX, HY, H), (-HX, -HY, H), (-1, 0, 0), 140, HX * .9), ((HX, -HY, H), (HX, HY, H), (1, 0, 0), 100, HX * .9)):
    flap(a, b, out, ang, dp)
pa = P.part('paper', 'facets', '#e8e6e0', island=(20, 20), cells=4, contrast=.25)   # crumpled packing paper inside
rnd = random.Random(5)
for c, r in (((-.08, .02, H - .04), .08), ((.07, -.04, H - .05), .075), ((.02, .08, H - .03), .07)):
    ball(pa, c, r, n=5, rows=3, mul=lambda j: [1 + rnd.uniform(-.22, .22) for _ in range(5)], phase=rnd.uniform(0, 1))
tp = P.part('tape', Sheet(grad=.1, noise=.04).rect(0, .45, 1, .55, .1), '#d8c89a', island=(10, 20))
quad(tp, [(-.05, -HY - .003, .12), (.05, -HY - .003, .12), (.05, -HY - .003, H), (-.05, -HY - .003, H)])
P.finish(describe='open cardboard shipping box, corrugated walls with printed arrows and a label, four top flaps folded out at different angles, parcel tape down the front, dark inside',
         tags=['cardboard box', 'box', 'parcel', 'package', 'delivery', 'moving box', 'storage', 'clutter', 'floor'], solid=None, made_for='streamer room template', offcentre=True)
