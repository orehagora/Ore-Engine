# Castle dungeon shield plate: a small heater shield plate 1.2 cm thick with a raised rim, the room's eagle emblem
# proud of its face. Made to sit on the side of the CRT monitor. Front -Y, bottom at 0.
#   blender -b --factory-startup --python tools\blender\props\castle_dungeon_shield_plate.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _castle_dungeon_common import *

SH = [(-.1, .24), (.1, .24), (.1, .12), (.08, .06), (.04, .02), (0, 0), (-.04, .02), (-.08, .06), (-.1, .12)]


def build(R):
    p = R.part('plate', '#d8cfc0'); g = R.part('field', '#8a1c22')
    slab(p, SH, 0, .012, 'plate', caps=(True, False))
    slab(g, [(x * .84, .02 + z * .84) for x, z in SH], -.006, .0, 'field', caps=(True, False))


def paint(T):
    T('field', 'field').grad(1.05, .9)


prop('castle_dungeon_shield_plate', build, paint, tex=(64, 64), budget=(20, 140), mount='wall',
     describe='small heater shield plate with a raised rim and a coloured field',
     tags=['shield', 'crest', 'badge', 'heraldry', 'castle', 'plate', 'decal'])
made_for('castle_dungeon_shield_plate', 'castle dungeon streaming room')
