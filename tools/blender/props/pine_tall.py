# Tall pine: a long straight bare trunk with a slight lean, a few dead branch stubs low down, and a high crown of three
# flat-topped clouds of needles stepped sideways at different heights (not the stacked cones of tree_pine).
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('pine_tall', 'level_piece', tex=(64, 64), budget=(100, 220))
t = P.part('trunk', 'bark', '#7a5038', island=(20, 64), round_=.4)
tube(t, [((0, 0, 0), .26), ((.02, 0, .3), .19), ((.15, .04, 3.0), .15), ((.32, .08, 5.6), .1), ((.4, .1, 7.2), .05)], n=6)
for (a, b), r in ((((.1, 0, 2.2), (-.55, -.1, 2.0)), .04), (((.2, .05, 3.4), (.7, .3, 3.5)), .035), (((.28, .07, 4.8), (-.5, .2, 4.9)), .04), (((.36, .09, 5.9), (1.0, -.2, 6.0)), .04)):
    tube(t, [(a, r), (b, r * .6), (Vector(b) + (Vector(b) - Vector(a)) * .15, 0)], n=3)
lf = P.part('needles', 'leaf', '#2e5a36', island=(64, 48))
for i, ((x, y, z), rx, ry) in enumerate((((-.4, -.05, 4.9), 1.0, .9), ((.9, .1, 5.9), 1.1, 1.0), ((.3, .1, 6.9), 1.3, 1.1))):
    blob(lf, (x, y, z), rx, ry, .45, n=7, rows=2, seed=11 + i, jit=.2, flat_bottom=.55)
P.finish(describe='tall pine tree, long straight bare trunk with a slight lean, dead branch stubs low down, high crown of three flat-topped clouds of needles stepped sideways',
         tags=['tree', 'pine', 'scots pine', 'conifer', 'forest', 'survival', 'wilderness', 'woods', 'nature'], solid=[.6, 7.5, .6],
         made_for='survival forests and wilderness levels')
