# The smaller lantern of the same family (table_lamp role in the "forest" room): the hanging lantern at 0.72 scale
# with a carry loop and a short rope, hung from the right-hand bough.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *


def build(R): lantern(R, .72, rope=.2, handle=True)


def paint(T): paint_lantern(T)


run('forest_lantern_small', build, paint, tex=(64, 64), budget=(60, 220),
    describe='small hanging lantern, six-sided glowing pane body between thin corner posts, base plate, flared pointed cap with a bent carry loop and a short rope',
    tags=['lantern', 'lamp', 'light', 'hanging', 'small', 'treehouse', 'forest', 'rustic'], mount='ceiling')
