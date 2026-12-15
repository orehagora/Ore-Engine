# Ladder: two upright rails and eight rungs, 3 m tall. Stands upright so it can be put against any wall.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _level_common import *
P = Prop('ladder', tex=(32, 64), budget=(30, 170))
w = P.part('wood', 'planks', '#8a6238', island=(30, 60), n=2)
for x in (-.26, .26): beam(w, (x, 0, 0), (x, 0, 3.0), .07, .05, caps=(False, True))
for i in range(8): beam(w, (-.26, 0, .3 + i * .35), (.26, 0, .3 + i * .35), .04, .045, caps=(False, False))
P.finish(describe='wooden ladder, two upright rails with eight rungs, three metres tall', tags=['ladder', 'climb', 'wood', 'rungs', 'vertical', 'dungeon', 'platformer', 'mine'],
         solid=None, made_for='any level with climbing')
