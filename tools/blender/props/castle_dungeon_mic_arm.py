# Castle dungeon mic arm: a heavy square desk base, a thick lower strut rising and leaning back, a hinge block, a
# thick upper boom reaching forward (-Y) and slightly down, and a capsule mic (6-sided body, grille cap) hanging
# from the boom end. The boom reaches towards -Y: turn the item so -Y points at the seat.
#   blender -b --factory-startup --python tools\blender\props\castle_dungeon_mic_arm.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _castle_dungeon_common import *


def build(R):
    m = R.part('metal', '#8a8486'); b = R.part('body', '#2a2426'); g = R.part('grille', '#c0bcb8')
    m.box((-.07, -.07, 0), (.07, .07, .04), 'base', faces='lfrbt')
    bar(m, (0, 0, .04), (0, .1, .42), .026, 'strut', caps=(False, False))
    m.box((-.03, .07, .4), (.03, .13, .46), 'hinge', faces='lfrbt')
    bar(m, (0, .1, .44), (0, -.42, .36), .024, 'boom', caps=(False, True))
    b.tube([((0, -.42, .35), .034, .034), ((0, -.42, .26), .036, .036)], 'mic', n=6, caps=(False, True))
    g.tube([((0, -.42, .26), .036, .036), ((0, -.42, .2), .032, .032), ((0, -.42, .19), 0, 0)], 'cap', n=6, caps=(False, False))


def paint(T):
    T('grille', 'cap').grid(3, 3, .6)


prop('castle_dungeon_mic_arm', build, paint, tex=(64, 64), budget=(30, 120),
     describe='microphone on a boom arm, heavy square desk base, thick rising strut, hinge block, long boom reaching forward, capsule mic with a grille hanging at its end',
     tags=['microphone', 'mic', 'boom arm', 'desk', 'streaming', 'castle', 'dungeon'])
made_for('castle_dungeon_mic_arm', 'castle dungeon streaming room')
