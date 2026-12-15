# Floor candelabra: three clawed feet, a turned column with two knops, five arms (one straight up, two pairs curving
# out and up at two heights) each ending in a drip cup with a candle and a flame.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('candelabra', 'prop', tex=(64, 64), budget=(90, 170))
m = P.part('iron', 'metal', '#3a3430', island=(50, 64), streak=.3)
lathe(m, [(.12, .05), (.2, .09), (.26, .04), (.92, .035), (.98, .07), (1.04, .03), (1.32, .03)], n=4)
for k in range(3):
    a = 2 * math.pi * k / 3; d = Vector((math.cos(a), math.sin(a), 0))
    tube(m, [(d * .03 + Vector((0, 0, .2)), .035), (d * .26 + Vector((0, 0, .04)), .028), (d * .34 + Vector((0, 0, .02)), 0)], n=3)
C, F = P.part('candle', 'bone', '#e8e0c8', island=(24, 20), cracks=0), P.part('glow_flame', 'flame', '#ffb040', island=(14, 14), edge=0)
tops = [(0, 1.42)]
for x, z0, z1 in ((.32, 1.0, 1.3), (-.32, 1.0, 1.3)): tops.append((x, z1))
for x, z in tops[1:]:
    sg = 1 if x > 0 else -1; za = 1.05 if abs(x) > .25 else 1.22
    tube(m, [((sg * .03, 0, za), .018), ((x * .7, 0, za - .06), .018), ((x, 0, za + .05), .018), ((x, 0, z - .02), .018)], n=3)
for x, z in tops:
    lathe(m, [(z - .03, .02), (z + .01, .07)], n=4, c=(x, 0))
    lathe(C, [(z + .01, .03), (z + .2, .028)], n=4, c=(x, 0), cap1=FULL)
    for a in (0, math.pi / 2):
        d = Vector((math.cos(a), math.sin(a), 0)) * .035; b = Vector((x, 0, z + .21))
        F.face([b - d, b + d, b + Vector((0, 0, .09))], [(0, 0), (1, 0), (.5, 1)])
P.finish(describe='floor candelabra, three clawed feet, turned column with two knops, three candles, one on the column top and two on arms curving out and up, each in a drip cup, candle and flame',
         tags=['candelabra', 'candles', 'candlestick', 'light', 'horror', 'gothic', 'castle', 'haunted', 'dark fantasy', 'vampire'], solid=[.7, 1.72, .7],
         made_for='haunted halls, crypts and gothic castles: a light source')
