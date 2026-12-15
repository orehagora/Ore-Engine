# Fishing dock segment, tiling 2 m along X: a plank deck on two cross beams carried by four round piles driven into the
# water bed, a rope tied between two of the piles and a mooring post with a coil of rope.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('fishing_dock', 'level_piece', tex=(64, 64), budget=(90, 200))
L, HW, Z = 1.0, .9, .6
d = P.part('deck', 'planks', '#9a7a58', island=(50, 40), n=8, dir='v', nails=True)
quad(d, [(-L, -HW, Z), (L, -HW, Z), (L, HW, Z), (-L, HW, Z)])
for y in (-HW, HW): quad(d, [(-L, y, Z - .06), (L, y, Z - .06), (L, y, Z), (-L, y, Z)] if y < 0 else [(L, y, Z - .06), (-L, y, Z - .06), (-L, y, Z), (L, y, Z)], (0, 0, 1, .1))
b = P.part('beam', 'bark', '#6a4a30', island=(30, 20), round_=.2)
for x in (-.5, .5): beam(b, (x, -HW, Z - .14), (x, HW, Z - .14), .14, .16)
p = P.part('pile', 'bark', '#5a4030', island=(20, 40), round_=.3)
for x in (-.5, .5):
    for y in (-HW + .05, HW - .05): tube(p, [((x, y, 0), .1), ((x, y, Z + (.45 if y < 0 else .02)), .09)], n=6, cap1=FULL)
r = P.part('rope', 'rope', '#c8a870', island=(24, 16))
tube(r, [((-.5, -HW + .05, Z + .35), .02), ((0, -HW + .05, Z + .22), .02), ((.5, -HW + .05, Z + .35), .02)], n=3)
lathe(r, [(Z + .05, .14), (Z + .1, .14), (Z + .1, .07)], n=7, c=(.15, .3))
P.finish(describe='fishing dock segment, plank deck on cross beams carried by four round piles standing in the water, a rope slung between two piles and a coil of rope on the deck',
         tags=['dock', 'pier', 'jetty', 'wharf', 'fishing', 'water', 'lake', 'sandbox', 'harbour', 'tiling'], solid=None, tile=2.0,
         made_for='lake and harbour shores: repeat along X out over the water')
