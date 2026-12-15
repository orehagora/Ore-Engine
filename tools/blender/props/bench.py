# Park bench: plank seat, two back planks leaning back, four legs (the back legs run up to hold the backrest).
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _level_common import *
P = Prop('bench', tex=(64, 32), budget=(30, 170))
w = P.part('wood', 'planks', '#7a5a36', island=(60, 30), n=4, dir='h')
beam(w, (-.85, -.04, .45), (.85, -.04, .45), .48, .06)                      # seat
for z, y in ((.68, .235), (.9, .265)): beam(w, (-.85, y, z), (.85, y, z), .045, .17)   # two back planks
for x in (-.68, .68):
    beam(w, (x, -.2, 0), (x, -.2, .42), .09, .09, caps=(False, False))      # front leg
    beam(w, (x, .17, 0), (x, .3, 1.0), .09, .09, caps=(False, True))        # back leg, leaning, up to the top plank
    beam(w, (x, -.2, .2), (x, .2, .2), .06, .07, caps=(False, False))       # stretcher
P.finish(describe='wooden park bench with a plank seat, a two plank backrest leaning back and four square legs', tags=['bench', 'seat', 'park', 'garden', 'wood', 'furniture', 'outdoor', 'town'],
         solid=[1.7, .5, .55], made_for='walled garden template')
