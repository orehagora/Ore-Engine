# Wild west saloon roof post: a square timber post with four diagonal braces rising to the ceiling beams (two along the
# cross beam, two along the long beam). Drawn in Ore ROOM coordinates (post at x 0.75, z -3.5), so placement() prints
# where the item goes.
#   blender -b --factory-startup --python tools\blender\props\wild_west_saloon_braces.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *


def build(R):
    wood = R.part('wood', '#3a2216'); x, z = .75, -3.5
    wood.box(O(x - .12, 0, z - .12), O(x + .12, 3.04, z + .12), 'post', faces='lfrb')
    for dx, dz in ((-1, 0), (1, 0), (0, -1), (0, 1)):
        a = O(x + dx * .12, 2.3, z + dz * .12); b = O(x + dx * .8, 3.04, z + dz * .8)
        wood.tube([(a, .06, .05), (b, .06, .05)], 'brace', n=4, rect=True, caps=(False, False))
    placement(R)


def paint(T):
    for n in T.parts['wood']:
        c = T('wood', n); c.grad(1.1, .85)
        for k in range(3): c.vline((k + .5) / 3, .82)


prop('wild_west_saloon_braces', build, paint, tex=(32, 32), budget=(20, 60),
     describe='square timber roof post with four diagonal braces rising to the ceiling beams',
     tags=['post', 'beam', 'brace', 'timber', 'roof', 'saloon', 'western', 'floor'], mount='floor')
