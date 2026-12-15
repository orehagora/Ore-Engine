# Plain two-button wired mouse for the "spaceship cockpit" desk, about twice real size so it reads at webcam size:
# a rounded body lofted from eight-corner sections (low tail, hump behind the middle, sloping nose), a painted split between
# the two buttons, and a cable leaving the nose. Buttons point to the model's front (-Y = Ore +z).
#   blender -b --factory-startup --python tools\blender\props\spaceship_cockpit_mouse.py
import sys, os, math; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _room_common import *


def section(y, hw, h):
    """Eight corners round a flat-bottomed rounded section at depth y: half width hw, height h."""
    pts = []
    for k in range(8):
        a = math.pi * k / 7                    # 0 .. pi: right foot over the top to the left foot
        pts.append((math.cos(a) * hw, y, max(0.0, math.sin(a)) * h if 0 < k < 7 else 0.0))
    return pts


def build(R):
    body = R.part('plastic', '#908c86'); cab = R.part('cable', '#202024', mat='rubber')
    st = [(.11, .035, .012), (.09, .052, .045), (.04, .06, .066), (-.02, .058, .06), (-.07, .05, .042), (-.1, .036, .02)]
    body.loft([section(y, hw, h) for y, hw, h in st], 'body', caps=('tail', 'nose'))
    cab.tube([((0, -.1, .012), .006, .006), ((0, -.16, .006), .006, .006), ((.02, -.24, .004), .006, .006)], 'cable', n=4, caps=(False, True))


def paint(T):
    b = T('plastic', 'body'); b.hline(.45, .7, hi=1.12); b.vline(.5, .55, .45, 1, px=1)   # button line across the hump, split between the buttons
    b.grad(1.1, .85)


prop('spaceship_cockpit_mouse', build, paint, tex=(64, 64), budget=(40, 140),
     describe='plain two-button computer mouse, rounded body with a hump behind the middle, split between the buttons, cable from the nose',
     tags=['mouse', 'computer', 'desk', 'peripheral'], mount='surface')
