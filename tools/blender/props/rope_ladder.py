# Rope ladder: two hanging side ropes with wooden rungs every 30 cm, knotted at each rung, a loop at the top to hang it
# from. Bottom at 0; hang it from a ledge by the top.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('rope_ladder', 'prop', tex=(64, 64), budget=(60, 170))
r = P.part('rope', 'rope', '#c8a870', island=(20, 50))
for x in (-.22, .22): tube(r, [((x, 0, 0), .02), ((x, .02, 3.0), .02), ((x * .5, 0, 3.15), .02)], n=3)
w = P.part('rungs', 'bark', '#8a6a48', island=(20, 30), round_=.2)
for k in range(9):
    z = .2 + k * .32; beam(w, (-.26, 0, z), (.26, 0, z), .04, .04)
P.finish(describe='rope ladder, two hanging side ropes with wooden rungs every 30 cm and a loop at the top',
         tags=['rope ladder', 'ladder', 'climb', 'jungle', 'pirate', 'tree house', 'adventure', 'platformer'], solid=[.55, 3.15, .1], made_for='jungle, pirate and platformer levels: hang from a ledge to climb')
