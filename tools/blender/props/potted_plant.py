# Potted plant: a tapering clay pot with a thick rolled rim on a saucer, dark soil, and a rosette of eleven long
# folded leaves: an outer ring arching down over the rim, an inner ring standing up.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('potted_plant', 'prop', tex=(64, 64), budget=(150, 250))
p = P.part('pot', Sheet(grad=.35, noise=.12).line(0, .78, 1, .78, -.3, 1).line(0, .12, 1, .12, -.25, 1), '#b8623a', island=(50, 26))
lathe(p, [(0, .17), (.02, .17), (.02, .11), (.26, .16), (.26, .185), (.32, .185), (.32, .155)], n=8)
so = P.part('soil', 'dirt', '#3a2a1c', island=(14, 14)); disc(so, (0, 0, .3), .156, (0, 0, 1), n=8)
ls = Sheet(grad=0, noise=.1).line(.5, 0, .5, 1, .25, 1.5)
for i in range(7): ls.line(.5, i / 7, 0, i / 7 + .14, -.25, 1); ls.line(.5, i / 7, 1, i / 7 + .14, -.25, 1)
l = P.part('leaf', ls, '#2f8a3c', island=(24, 60)); rnd = random.Random(9); O = Vector((0, 0, .3))
def leaf(a, sp):
    d = Vector((math.sin(a), math.cos(a), 0)); sd = Vector((d.y, -d.x, 0))
    rows = [[O + d * o + Vector((0, 0, u)) - sd * w + Vector((0, 0, .03 * (w > 0))), O + d * o + Vector((0, 0, u)), O + d * o + Vector((0, 0, u)) + sd * w + Vector((0, 0, .03 * (w > 0)))] for o, u, w in sp]
    skin(l, rows, closed=False, us=[0, .5, 1], vs=[0, .35, .75, 1])
for k in range(7): a = 2 * math.pi * (k + rnd.uniform(-.2, .2)) / 7; L = rnd.uniform(.34, .44); leaf(a, [(.03, 0, .03), (.4 * L, .22, .075), (.8 * L, .2, .06), (L, .02 + rnd.uniform(-.06, .06), 0)])
for k in range(4): a = 2 * math.pi * (k + .4) / 4; H = rnd.uniform(.42, .56); leaf(a, [(.01, 0, .025), (.07, .5 * H, .06), (.13, .85 * H, .045), (.2, H, 0)])
P.finish(describe='potted plant, tapering clay pot with a thick rolled rim on a saucer, soil, rosette of eleven long folded leaves, an outer ring arching down and an inner ring standing up',
         tags=['plant', 'potted plant', 'houseplant', 'pot', 'leaves', 'decoration', 'room', 'floor'], solid=None, made_for='streamer room template')
