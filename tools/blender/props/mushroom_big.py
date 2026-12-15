# Big mushroom: thick stem swelling at the foot, a wide domed cap with pale painted spots, gills underneath.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _level_common import *
P = Prop('mushroom_big', tex=(64, 64), budget=(30, 170))
st = P.part('stem', 'gills', '#e0d4b8', island=(40, 40))
lathe(st, [(0, .2), (.14, .25), (.45, .16), (.82, .14)], n=6, mul=[1.06, .95, 1.04, .94, 1.05, .96])
cp = P.part('cap', 'cap', '#b8281e', island=(80, 50), spots=10)
rim = hring((0, 0, .66), .68, .64, 8)
skin(cp, [rim, hring((0, 0, .8), .66, .62, 8), hring((.02, 0, 1.02), .46, .44, 8), hring((.03, 0, 1.15), .2, .19, 8), [(.03, 0, 1.19)]])
g = P.part('gills', 'gills', '#c8b890', island=(50, 24))
skin(g, [hring((0, 0, .8), .14, n=8), rim])
P.finish(describe='giant toadstool mushroom, thick stem swelling at the foot under a wide domed cap with spots and gills underneath', tags=['mushroom', 'toadstool', 'fungus', 'giant', 'forest', 'fairy', 'swamp', 'bounce pad'],
         solid=[.5, 1.1, .5], made_for='forest, swamp and fairy levels')
