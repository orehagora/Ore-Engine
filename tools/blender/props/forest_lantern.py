# The "forest" room's hanging wooden lantern (floor_lamp role): six glowing amber panes between dark wooden corner
# posts, a flared cap with an iron ring, a wide base plate, hung on a rope. Origin = footprint centre, bottom at 0:
# hang it by its top (the rope's end) from the treehouse beam.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *


def build(R): lantern(R, 1.0, rope=.05)


def paint(T): paint_lantern(T)


run('forest_lantern', build, paint, tex=(64, 64), budget=(60, 220),
    describe='hanging lantern, six-sided glowing pane body between thin corner posts, wide base plate with a knob, flared pointed cap, iron ring and a hanging rope',
    tags=['lantern', 'lamp', 'light', 'hanging', 'ceiling', 'treehouse', 'forest', 'rustic'], mount='ceiling')
