# Castle dungeon mouse: a plain wired two-button mouse, built twice real size so it reads on the webcam: an arched
# body lofted from five rounded sections, a centre seam and a button split painted, a short cable stub to the back.
# The cable leaves at +Y (back, away from the user who sits at -Y... the item turns it with yaw).
#   blender -b --factory-startup --python tools\blender\props\castle_dungeon_mouse.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _castle_dungeon_common import *


def sec(y, hw, h):
    return [Vector((x * hw, y, z * h)) for x, z in ((-1, 0), (1, 0), (.85, .6), (.45, .95), (-.45, .95), (-.85, .6))]


def build(R):
    b = R.part('plastic', '#b0a490'); c = R.part('cable', '#3a3236')
    rings = [sec(-.1, .045, .04), sec(-.06, .06, .065), sec(.02, .065, .08), sec(.08, .055, .07), [Vector((0, .1, .03))]]
    b.loft(rings, 'body', caps=(False, False))
    bar(c, (0, .095, .02), (0, .2, .006), .006, 'cable', caps=(False, True))


def paint(T):
    p = T('plastic', 'body')
    p.vline(.5, .55, 0, .55); p.hline(.42, .6, .2, .8)


prop('castle_dungeon_mouse', build, paint, tex=(64, 64), budget=(20, 80),
     describe='computer mouse, plain arched two-button wired mouse with a short cable, twice real size',
     tags=['mouse', 'computer mouse', 'desk', 'peripheral', 'castle', 'dungeon'])
made_for('castle_dungeon_mouse', 'castle dungeon streaming room')
