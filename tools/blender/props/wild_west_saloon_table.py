# Wild west saloon card table: a round plank top with a thick edge on a square post, a crossed foot.
# Origin = footprint centre, bottom at 0. Ore coordinates, front = +z.
#   blender -b --factory-startup --python tools\blender\props\wild_west_saloon_table.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *


def build(R):
    wood = R.part('wood', '#6a4026')
    wood.tube([(O(0, .7, 0), .42, .42), (O(0, .76, 0), .42, .42)], 'top', n=8, caps=(True, True))
    wood.tube([(O(0, 0, 0), .05, .05), (O(0, .7, 0), .045, .045)], 'post', n=4, caps=(False, False))
    wood.box(O(-.32, 0, -.05), O(.32, .07, .05), 'foot', faces='lfrbt')
    wood.box(O(-.05, 0, -.32), O(.05, .07, .32), 'foot', faces='lfrbt')
    placement(R)


def paint(T):
    for n in T.parts['wood']: T('wood', n).grad(1.08, .86)
    t = T('wood', 'top_c')
    for k in range(6): t.vline(min(k / 6 + .08, .99), .75)   # planks across the top


prop('wild_west_saloon_table', build, paint, tex=(32, 32), budget=(30, 90),
     describe='round card table: round plank top with a thick edge on a square post, crossed foot',
     tags=['table', 'round', 'saloon', 'western', 'card', 'wood'], mount='floor')
