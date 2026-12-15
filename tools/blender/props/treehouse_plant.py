# Treehouse plant: a small square clay pot with a leafy clump and a few big pointed leaves trailing over its rim,
# for the top of the bookshelf. Ore coordinates (front = +z).
#   blender -b --factory-startup --python tools\blender\props\treehouse_plant.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *  # O, lump, leafcard, prop


def build(R):
    pot = R.part('pot', '#bcbcbc'); leaf = R.part('leaf', '#bcbcbc')
    pot.tube([(O(0, 0, 0), .1, .1), (O(0, .16, 0), .13, .13)], 'pot', n=4, rect=True, caps=(True, True))
    lump(leaf, O(0, .27, 0), .2, .17, .13, 'clump', n=6, lats=2, seed=4, amp=.2)
    for k, (x, z) in enumerate(((-.17, .06), (.18, .04), (.04, .17), (-.08, -.1))):   # leaves trailing over the rim
        leafcard(leaf, O(x * .7, .2, z * .7), O(x * 1.5, .02, z * 1.5), .12, 'trail', out=(x, -z, .2))


def paint(T):
    for part, pans in T.parts.items():
        for name in pans:
            c = T(part, name)
            if part == 'pot': c.hline(.18, .7, hi=1.12); c.grad(1.08, .85)
            elif name == 'trail': c.line(.5, 0, .5, 1, .72)


prop('treehouse_plant', build, paint, tex=(64, 64), budget=(24, 90),
     describe='small potted plant: square clay pot, a leafy clump on top and big pointed leaves trailing over the rim',
     tags=['plant', 'pot', 'potted', 'leaves', 'shelf', 'ivy', 'treehouse'], mount='surface')
