# Palm tree: tall ringed trunk leaning in a gentle curve, swollen foot, a crown of eight drooping folded fronds and a
# few coconuts under it.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('palm_tree', tex=(64, 64), budget=(90, 170))
t = P.part('bark', Sheet(grad=.3, round_=.3, streak=.2).grid(0, 0, 1, 1, 1, 14, -.2, 1, .35), '#8a6a48', island=(24, 80))
TOP = (.5, .3, 6.0)
lathe(t, [(0, .3), (.3, .2), (1.8, .16, .16, (.22, .12)), (3.8, .14, .14, (.45, .26)), (6.0, .12, .12, (.5, .3))], n=6)
lf = Sheet(grad=0, noise=.1).line(.5, 0, .5, 1, .25, 1.5)
for i in range(9): lf.line(.5, i / 9, 0, i / 9 + .12, -.3, 1); lf.line(.5, i / 9, 1, i / 9 + .12, -.3, 1)
l = P.part('leaf', lf, '#3f8a3a', island=(24, 60))
rnd = random.Random(4)
for k in range(8):
    a = 2 * math.pi * (k + rnd.uniform(-.2, .2)) / 8; d = Vector((math.sin(a), math.cos(a), 0)); sd = Vector((d.y, -d.x, 0)); L = rnd.uniform(2.0, 2.5); dr = rnd.uniform(.8, 1.4)
    sp = [(0, .0, .16), (.42 * L, .55, .34), (.78 * L, .2, .26), (L, -dr, .0)]                               # (out, up, half width) along the frond
    rows = [[Vector(TOP) + d * o + Vector((0, 0, u)) - sd * w + Vector((0, 0, -.12 * (w > 0))), Vector(TOP) + d * o + Vector((0, 0, u)), Vector(TOP) + d * o + Vector((0, 0, u)) + sd * w + Vector((0, 0, -.12 * (w > 0)))] for o, u, w in sp]
    skin(l, rows, closed=False, us=[0, .5, 1], vs=[0, .4, .75, 1])
n = P.part('nut', Sheet(grad=.5), '#5a4028', island=(12, 10))
for dx, dy in ((.16, .05), (-.12, -.1)): lathe(n, [(5.62, 0), (5.7, .11), (5.84, .11), (5.92, 0)], n=4, c=(TOP[0] + dx, TOP[1] + dy))
P.finish(describe='palm tree, tall ringed trunk in a gentle leaning curve with a swollen foot, crown of eight drooping folded fronds, coconuts under the crown',
         tags=['palm', 'palm tree', 'tree', 'tropical', 'beach', 'city', 'boulevard', 'racing', 'coast'], solid=[.5, 6.0, .5],
         made_for='open world coastal city boulevards; beach race tracks', offcentre=True)
