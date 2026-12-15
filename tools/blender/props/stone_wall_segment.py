# Stone wall, two metres, tiles end to end: a footing course, a wall of coursed blocks leaning in towards the top,
# and a row of uneven capstones that overhang it.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('stone_wall_segment', 'level_piece', tex=(64, 64), budget=(40, 200))
FR, TP, CP = (0, .3, 1, 1), (0, 0, .5, .3), (.5, 0, 1, .3)
s = P.part('stone', 'rock', '#8e8a82', island=(64, 64))
P.area('stone', FR, masonry(Sheet((-1, 0, 1, 1.3), grad=.3, noise=.16), -1, .22, 1, 1.3, 4, 5, 7).rect(-1, 0, 1, .2, .05).line(-1, .21, 1, .21, -.3, 1), tile=True)
P.area('stone', TP, Sheet(grad=0, noise=.2)); P.area('stone', CP, Sheet(grad=.4, noise=.18).outline(0, 0, 1, 1, -.25, 1))
B = (-1, 0, 1, 1.3)
for sy in (-1, 1):
    proj(s, [(-1, sy * .27, 0), (1, sy * .27, 0), (1, sy * .27, .2), (-1, sy * .27, .2)], FR, B)                 # footing
    quad(s, [(-1, sy * .27, .2), (1, sy * .27, .2), (1, sy * .235, .22), (-1, sy * .235, .22)], TP)
    proj(s, [(-1, sy * .235, .22), (1, sy * .235, .22), (1, sy * .19, 1.3), (-1, sy * .19, 1.3)], FR, B)         # wall, leaning in
for x0, x1, h in ((-1, -.46, .17), (-.46, .08, .24), (.08, .52, .15), (.52, 1, .21)): pbox(s, (x0, -.25, 1.3), (x1, .25, 1.3 + h), CP)
P.finish(describe='stone block wall segment, footing course, coursed masonry leaning in towards the top, row of uneven overhanging capstones, two metres, tiles end to end',
         tags=['wall', 'stone wall', 'masonry', 'castle', 'garden', 'ruin', 'boundary', 'tiling'], solid=[2, 1.5, .54], made_for='castle, village and garden levels: boundaries and mazes', tile=2)
