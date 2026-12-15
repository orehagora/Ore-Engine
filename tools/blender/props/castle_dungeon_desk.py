# Castle dungeon desk top: one thick plank slab (only the top and its front edge show from the facecam), boards
# painted along its length. Origin at the footprint centre, bottom at 0: stand it at y = 0.70 for a 0.74 m top.
#   blender -b --factory-startup --python tools\blender\props\castle_dungeon_desk.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _castle_dungeon_common import *


def build(R):
    w = R.part('wood', '#6a3c22')
    w.box((-.75, -.36, 0), (.75, .36, .04), 'top', faces='lfrbt')


def paint(T):
    c = T('wood', 'top_c')
    for y in (.25, .5, .75): c.hline(y, .7, hi=1.08)
    c.vline(.3, .8, 0, .25); c.vline(.7, .8, .25, .5); c.vline(.45, .8, .5, .75); c.vline(.2, .8, .75, 1)


prop('castle_dungeon_desk', build, paint, tex=(128, 64), budget=(6, 40),
     describe='desk top, one thick rectangular plank slab of four boards, no legs (only the top is seen)',
     tags=['desk', 'desk top', 'table top', 'plank', 'wood', 'castle', 'dungeon'])
made_for('castle_dungeon_desk', 'castle dungeon streaming room')
