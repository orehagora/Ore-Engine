# Plain two-button mouse for the "pirate ship captain's cabin" desk, built about twice real size so it reads in the
# webcam frame: an arched body lofted from six-corner sections (low nose, high back), the button split and the seam
# painted, a short cable leaving the nose. Front (nose) = -Y.
#   blender -b --factory-startup --python tools\blender\props\pirate_ship_captain_s_cabin_mouse.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_rough import *

NAME = 'pirate_ship_captain_s_cabin_mouse'


def build(R):
    b = R.part('plastic', '#8a7a64'); c = R.part('cable', '#2a2218')
    sec = lambda y, hw, h: [Vector((x * hw, y, z * h)) for x, z in ((-1, 0), (-1, .55), (-.55, 1), (.55, 1), (1, .55), (1, 0))]
    b.loft([[Vector((0, -.112, .012))], sec(-.1, .045, .032), sec(-.04, .06, .046), sec(.05, .062, .05), sec(.1, .045, .036), [Vector((0, .115, .012))]], 'body', caps=(False, False))
    c.tube([((0, -.11, .012), .006, .006), ((0, -.16, .006), .006, .006), ((.03, -.22, .006), .006, .006)], 'cable', n=3, caps=(False, False))


def paint(T):
    q = T('plastic', 'body'); q.grad(1.1, .85)
    q.vline(.5, .55, y0=0, y1=.45, px=1)      # the split between the two buttons
    q.hline(.42, .6, x0=.25, x1=.75)          # the buttons' back edge


prop(NAME, build, paint, tex=(64, 64), budget=(20, 120),
     describe='plain two-button computer mouse, arched body with a low nose and a high back, split buttons, short cable',
     tags=['mouse', 'computer', 'pc', 'desk', 'pirate', 'cabin', 'streamer', 'surface'], mount='surface')
made_for(NAME, "pirate ship captain's cabin streaming room")
