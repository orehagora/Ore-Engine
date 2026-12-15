# Wooden fence segment, 2 m: two posts and two rails. The rails run the full 2 m so segments join end to end.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _level_common import *
P = Prop('fence_segment', tex=(32, 64), budget=(30, 170))
w = P.part('wood', 'planks', '#7a5a36', island=(30, 60), n=2)
for x in (-.75, .75):
    beam(w, (x, 0, 0), (x, 0, 1.05), .14, .14, caps=(False, False))
    skin(w, [[(x + i * .07, j * .07, 1.05) for i, j in ((1, 1), (1, -1), (-1, -1), (-1, 1))], [(x, 0, 1.16)]], sub(FULL, 0, .9, 1, 1))  # pointed post top
for z in (.42, .82):
    beam(w, (-1, -.09, z), (1, -.09, z), .05, .14, caps=(False, False))
P.finish(describe='wooden rail fence segment, two square posts with pointed tops and two horizontal rails, two metres, tiles end to end', tags=['fence', 'wood', 'rail', 'border', 'farm', 'garden', 'modular', 'outdoor'], solid=[2, 1.15, .2], made_for='walled garden template', tile=2)
