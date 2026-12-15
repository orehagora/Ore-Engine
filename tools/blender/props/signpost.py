# Signpost: a square post with a pointed top and two arrow boards pointing opposite ways at different heights.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _level_common import *
P = Prop('signpost', tex=(64, 32), budget=(30, 170))
w = P.part('post', 'planks', '#6b4c2c', island=(20, 60), n=2)
beam(w, (0, 0, 0), (.02, 0, 2.05), .13, .13, caps=(False, False), w1=.11)
skin(w, [[(.02 + i * .055, j * .055, 2.05) for i, j in ((1, 1), (1, -1), (-1, -1), (-1, 1))], [(.02, 0, 2.2)]], sub(FULL, 0, .9, 1, 1))
b = P.part('board', 'mark', '#9a7444', island=(70, 30), base='planks', n=2, dir='h', glyph='arrow')
def arrow(z, sg, tilt):   # a board cut to a point at one end, hung in front of the post
    pts = [(-.28, -.4), (.52, -.4), (.8, 0), (.52, .4), (-.28, .4)]
    slab(b, [(sg * x + .01, -.095, z + y * .34 + sg * x * tilt) for x, y in pts], (0, .045, 0))
arrow(1.75, 1, .06); arrow(1.33, -1, -.04)
P.finish(describe='wooden signpost, square post with a pointed top and two arrow shaped boards pointing left and right', tags=['sign', 'signpost', 'arrow', 'direction', 'crossroads', 'wood', 'road', 'town', 'garden'],
         solid=[.2, 2.2, .2], made_for='walled garden template')
